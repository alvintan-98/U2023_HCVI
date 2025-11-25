#pragma once

#include "BasicVars.h"
#include "IterVars.h"


// ****************************** Unison ***************************************
// ObjectVars.h
// Structured variable definitions for Object reference classes.
// ****************************** Unison ***************************************

// ***************************************************************************** 
// ObjectS class





namespace UTL { 

    class ObjectS : public BasicVar
    {
    public:

                                                // Administration
        ObjectS();                                      // default and initialization constructor
        explicit ObjectS(const MagicVar &);                      // initialize with UTL_VOID, etc.
        ObjectS(const ObjectS &);                       // copy constructor
        ObjectS(const UTL::Object &);                   // constructor from object
        ObjectS(const char *);                          // constructor from object name
        ~ObjectS();                                     // destructor

                                                // Conditional operators

        bool operator == (const MagicVar &) const;      // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;      // compare for UTL_VOID, etc.
        bool operator == (const ObjectS &) const;       // logical equal
        bool operator != (const ObjectS &) const;       // logical not equal
        bool operator == (const UTL::Object &) const;        // logical equal
        bool operator != (const UTL::Object &) const;        // logical not equal
        bool operator == (const char *) const;
        bool operator != (const char *) const;
                                                // Assignment operators

        ObjectS &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
        ObjectS &operator = (const ObjectS &);          // equal
        ObjectS &operator = (const UTL::Object &);      // equal
        ObjectS &operator = (const char *);             // equal
                                                // Casting operators

        operator UTL::Object () const;                  // Get an Object back
                                                // Services


        typedef UTL::Object type;
        static const SV_TYPE  TYPE = SV_OBJECT;
        static const SV_CONFIG CFG = SV_SCALAR_S;
    protected:
        explicit ObjectS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// ObjectM class


    class ObjectM : public BasicVar
    {
    public:

                                                // Administration
        ObjectM();                                      // default constructor
        ObjectM(const ObjectS &);              // initialization constructor
        ObjectM(const ObjectM &);                       // copy constructor
        explicit ObjectM(const MagicVar &);             // initialize with UTL_VOID, etc.
        ObjectM(const UTL::Object &);          // constructor from object
        ObjectM(const char *);                 // constructor from object name
        ~ObjectM();                                     // destructor

                                                // Special operators

        ObjectSRef operator [] (SITE);                    // access to data on specified site
        const ObjectS operator [] (SITE) const;         // safe access version for reading
                                                // Conditional operators

        bool operator == (const MagicVar &) const;      // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;      // compare for UTL_VOID, etc.
        bool operator == (const ObjectS &) const;       // logical equal
        bool operator == (const ObjectM &) const;       // logical equal
        bool operator != (const ObjectS &) const;       // logical not equal
        bool operator != (const ObjectM &) const;       // logical not equal
        bool operator == (const UTL::Object &) const;   // logical equal
        bool operator != (const UTL::Object &) const;   // logical not equal
        bool operator == (const char *) const;
        bool operator != (const char *) const;
                                                // Assignment operators

        ObjectM &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
        ObjectM &operator = (const ObjectS &);          // equal
        ObjectM &operator = (const ObjectM &);          // equal
        ObjectM &operator = (const UTL::Object &);      // equal
        ObjectM &operator = (const char *);             // equal
                                                // Casting operators
                                                // Services


                                                        // returns true if value in any site is equal to same
                                                        // site on the specified variable.
        bool AnyEqual(const ObjectM &) const;
                                                        // returns true if value in any site is not equal to 
                                                        // same site on the specified variable.
        bool AllNotEqual(const ObjectM &) const;

                                                        // returns multisite bool representing the test
                                                        // for equal on each site.
        const BoolM Equal(const ObjectM &) const;
                                                        // returns multisite bool representing the test
                                                        // for not equal on each site.
        const BoolM NotEqual(const ObjectM &) const;


                                                        // assigns all loaded site values of the specified
                                                        // variable to this variable. Normal operation is
                                                        // on active sites.
        void LoadedSitesAssign(const ObjectM &);

        typedef UTL::Object type;
        static const SV_TYPE  TYPE = SV_OBJECT;
        static const SV_CONFIG CFG = SV_SCALAR_M;
    protected:
        explicit ObjectM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// RWObjectS1DIter class - Read / Write data iterator class for ObjectS1D class.

class ObjectS1D;                                        // forward reference


    class RWObjectS1DIter : public RWIterBase<Object>
    {
    public:
        RWObjectS1DIter() : RWIterBase<Object>() {}
        RWObjectS1DIter(const RWObjectS1DIter & ot) : RWIterBase<Object>(ot) {}
        // Assignment operators
        SV_ITER_INHERIT_ASSIGN(RWObjectS1DIter, RWIterBase<Object>);
        RWObjectS1DIter &operator = (ObjectS1D &);          // iterator for read / write
    };

// ***************************************************************************** 
// RObjectS1DIter class - Read only data iterator class for ObjectS1D class.

    class RObjectS1DIter : public RIterBase<Object>
    {
    public:
        RObjectS1DIter() : RIterBase<Object>() {}
        RObjectS1DIter(const RObjectS1DIter & ot) : RIterBase<Object>(ot) {}
        RObjectS1DIter(const RWObjectS1DIter & ot) : RIterBase<Object>(ot) {}
        // Assignment operators
        SV_ITER_INHERIT_ASSIGN(RObjectS1DIter, RIterBase<Object>);
        RObjectS1DIter &operator = (const ObjectS1D &);           // iterator for read
};

// ***************************************************************************** 
// ObjectS1D class

    class ObjectS1D : public BasicVar
    {
    public:
                                                // Administration
        explicit ObjectS1D(int size = 0);                       // default and initialization constructor, size only
        explicit ObjectS1D(int size, const UTL::Object & val);          // initialization constructor, size and default
        explicit ObjectS1D(int size, const char * val);          // initialization constructor, size and default
        explicit ObjectS1D(const MagicVar &);                    // initialize with UTL_VOID, etc.
        ObjectS1D(const ObjectS1D &);                   // copy constructor
        ~ObjectS1D();                                   // destructor
                                                // Special operators
        UTL::Object &operator [] (int);                 // read or write a location
        const UTL::Object operator [] (int) const;              // read a location
                                                // Unary operators
        const ObjectS1D operator ! () const;            // not operation
                                                // Conditional operators
        bool operator == (const MagicVar &) const;      // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;      // compare for UTL_VOID, etc.
        bool operator == (const UTL::Object &) const;                           // logical equal
        bool operator == (const char *) const;                           // logical equal
        bool operator == (const ObjectS1D &) const;             // logical equal
        bool operator != (const UTL::Object &) const;                           // logical not equal
        bool operator != (const char *) const;                           // logical not equal
        bool operator != (const ObjectS1D &) const;             // logical not equal
                                                // Assignment operators
        ObjectS1D &operator = (const MagicVar &);                       // assign to UTL_VOID, etc.
        ObjectS1D &operator = (const UTL::Object &);                            // assign each element in array
        ObjectS1D &operator = (const char *);                            // assign each element in array
        ObjectS1D &operator = (const ObjectS1D &);                      // equal
                                                // Services
                                                        // get a slice of the major dimension
        ObjectS1D Slice(int start, int end) const;        // readable version
        ObjectS1DRef Slice(int start, int end);            // read - write version
                                                        // get the size of the array
        int GetSize(int dim = 0) const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        void Resize(int size, const ObjectS &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        const RWObjectS1DIter Begin();                  // read / write version
        const RObjectS1DIter Begin() const;             // read only version
                                                        // Get an instance of a reverse iterator for this array
        const RWObjectS1DIter RBegin();                 // read / write version
        const RObjectS1DIter RBegin() const;            // read only version
                                                        // returns true if value is equal in any element.
        bool AnyEqual(const UTL::Object &) const;
        bool AnyEqual(const char *) const;
        bool AnyEqual(const ObjectS1D &) const;
                                                        // returns true if value is not equal in any element.
        bool AllNotEqual(const UTL::Object &) const;
        bool AllNotEqual(const char *) const;
        bool AllNotEqual(const ObjectS1D &) const;
                            // returns array of bool representing the test 
                            // for equal per index
    const BoolS1D Equal(const UTL::Object &) const;
    const BoolS1D Equal(const char *) const;
    const BoolS1D Equal(const ObjectS1D &) const;
                            // returns array of bool representing the test 
                            // for not equal per index
    const BoolS1D NotEqual(const UTL::Object &) const;
    const BoolS1D NotEqual(const char *) const;
    const BoolS1D NotEqual(const ObjectS1D &) const;

    friend class RWObjectS1DIter;
    friend class RObjectS1DIter;
    typedef UTL::Object type;
    static const SV_TYPE  TYPE = SV_OBJECT;
    static const SV_CONFIG CFG = SV_ARRAY_S1D;
    protected:
        explicit ObjectS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// ObjectM1D class


    class ObjectM1D : public BasicVar
    {
    public:
                                                // Administration
        explicit ObjectM1D(int size = 0);                       // default and initialization constructor, size only
        explicit ObjectM1D(int size, const UTL::Object & val);          // initialization constructor, size and default
        explicit ObjectM1D(int size, const char * val);          // initialization constructor, size and default
        explicit ObjectM1D(int size, const ObjectM &);  // initialization constructor, size and default
        ObjectM1D(const ObjectS1D &);                   // initialization constructor from S1D
        explicit ObjectM1D(const MagicVar &);                    // initialize with UTL_VOID, etc.
        ObjectM1D(const ObjectM1D &);                   // copy constructor
        ~ObjectM1D();                                   // destructor
                                                // Special operators
        const ObjectM operator [] (int) const;          // read a location
        ObjectS1DRef operator [] (SITE);                  // access to data on specified site
        const ObjectS1D operator [] (SITE) const;               // safe access version for reading
                                                // Conditional operators
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator == (const UTL::Object &) const;           // logical equal
        bool operator == (const char *) const;                  // logical equal
        bool operator == (const ObjectM &) const;               // logical equal
        bool operator == (const ObjectS1D &) const;             // logical equal
        bool operator == (const ObjectM1D &) const;             // logical equal
        bool operator != (const UTL::Object &) const;           // logical not equal
        bool operator != (const char *) const;                  // logical not equal
        bool operator != (const ObjectM &) const;               // logical not equal
        bool operator != (const ObjectS1D &) const;             // logical not equal
        bool operator != (const ObjectM1D &) const;             // logical not equal
                                                // Assignment operators
        ObjectM1D &operator = (const MagicVar &);               // assign to UTL_VOID, etc.
        ObjectM1D &operator = (const UTL::Object &);                    // assign each element
        ObjectM1D &operator = (const char *);                    // assign each element
        ObjectM1D &operator = (const ObjectM &);                        // assign each element
        ObjectM1D &operator = (const ObjectS1D &);              // equal
        ObjectM1D &operator = (const ObjectM1D &);              // equal
                                                // Services
                                                        // get a slice of the major dimension
                                                            // readable version
    ObjectM1D Slice(int start, int end) const;
    ObjectM1D Slice(const IntM & start, const IntM & end) const;
                                                            // read - write version
    ObjectM1DRef Slice(int start, int end);
    ObjectM1DRef Slice(const IntM & start, const IntM & end);
                                                        // get the size of the array
        int GetSize(int dim = 0) const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        void Resize(int size, const UTL::Object & val, SV_CONTENT content = SV_CONTENT_KEEP);
        void Resize(int size, const char * val, SV_CONTENT content = SV_CONTENT_KEEP);
        void Resize(int size, const ObjectS &val, SV_CONTENT content = SV_CONTENT_KEEP);
        void Resize(int size, const ObjectM &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // write all sites at specified index
        void SetValue(int index, const ObjectM &val);
                                                        // returns true if value is equal in any element.
        bool AnyEqual(const UTL::Object &) const;
        bool AnyEqual(const char *) const;
        bool AnyEqual(const ObjectM &) const;
        bool AnyEqual(const ObjectS1D &) const;
        bool AnyEqual(const ObjectM1D &) const;
                                                        // returns true if value is not equal in any element.
        bool AllNotEqual(const UTL::Object &) const;
        bool AllNotEqual(const char *) const;
        bool AllNotEqual(const ObjectM &) const;
        bool AllNotEqual(const ObjectS1D &) const;
        bool AllNotEqual(const ObjectM1D &) const;
                                                        // assigns all loaded site values of the specified
                                                        // variable to this variable. Normal operation is
                                                        // on active sites.
        void LoadedSitesAssign(const ObjectM1D &);

        typedef UTL::Object type;
        static const SV_TYPE  TYPE = SV_OBJECT;
        static const SV_CONFIG CFG = SV_ARRAY_M1D;
    protected:
        explicit ObjectM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// RWObjectS2DIter class - Read / Write data iterator class for ObjectS2D class.

class ObjectS2D;                    // forward reference


    class RWObjectS2DIter
    {
    public:
    RWObjectS2DIter();
    RWObjectS2DIter(const RWObjectS2DIter &);
    ~RWObjectS2DIter();
                        // Traversal operators
    RWObjectS2DIter &operator ++ ();
    RWObjectS2DIter &operator += (int);
    RWObjectS2DIter &operator -- ();
    RWObjectS2DIter &operator -= (int);
                        // Comparison operators
    bool operator == (const RWObjectS2DIter &) const;
    bool operator != (const RWObjectS2DIter &) const;
                        // Assignment operators
    RWObjectS2DIter &operator = (const RWObjectS2DIter &);    // copy another iterator
    RWObjectS2DIter &operator = (ObjectS2D &);            // iterator for read / write
                        // Dref operator
    ObjectS1DRef operator * ();                // access for read / write
    const ObjectS1D &operator * () const;        // access for read only
                        // Traversal
    void Begin();                    // start at beginning
    void RBegin();                    // start at end
    bool End() const;                // have we reached the end?
    bool REnd() const;                // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// RObjectS2DIter class - Read only data iterator class for ObjectS2D class.

    class RObjectS2DIter
    {
    public:
    RObjectS2DIter();
    RObjectS2DIter(const RObjectS2DIter &);
    RObjectS2DIter(const RWObjectS2DIter &);
    ~RObjectS2DIter();
                        // Traversal operators
    RObjectS2DIter &operator ++ ();
    RObjectS2DIter &operator += (int);
    RObjectS2DIter &operator -- ();
    RObjectS2DIter &operator -= (int);
                        // Comparison operators
    bool operator == (const RObjectS2DIter &) const;
    bool operator != (const RObjectS2DIter &) const;
                        // Assignment operators
    RObjectS2DIter &operator = (const RObjectS2DIter &);    // copy another iterator
    RObjectS2DIter &operator = (const RWObjectS2DIter &);    // copy RW iterator
    RObjectS2DIter &operator = (const ObjectS2D &);    // iterator for read / write
                        // Dref operator
    const ObjectS1D &operator * () const;    // access for read only
                        // Traversal
    void Begin();                    // start at beginning
    void RBegin();                    // start at end
    bool End() const;                // have we reached the end?
    bool REnd() const;                // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// ObjectS2D class

    class ObjectS2D : public BasicVar
    {
    public:
                        // Administration
    explicit ObjectS2D(int dim2 = 0, int dim1 = 0);    // default and initialization constructor, size only
    explicit ObjectS2D(int dim2, int dim1, const UTL::Object & val);    // initialization constructor, size and default
    explicit ObjectS2D(int dim2, int dim1, const char * val);            // initialization constructor, size and default
    explicit ObjectS2D(const MagicVar &);            // initialize with UTL_VOID, etc.
    ObjectS2D(const ObjectS2D &);            // copy constructor
    ~ObjectS2D();                    // destructor
                        // Special operators
    ObjectS1DRef operator [] (int);            // read or write a location
    const ObjectS1D operator [] (int) const;        // read a location
                        // Conditional operators
    bool operator == (const MagicVar &) const;    // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;    // compare for UTL_VOID, etc.
    bool operator == (const char *) const;        // logical equal
    bool operator == (const UTL::Object &) const;    // logical equal
    bool operator == (const ObjectS2D &) const;    // logical equal
    bool operator != (const char *) const;        // logical not equal
    bool operator != (const UTL::Object &) const;    // logical not equal
    bool operator != (const ObjectS2D &) const;    // logical not equal
                        // Assignment operators
    ObjectS2D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    ObjectS2D &operator = (const char *);            // equal
    ObjectS2D &operator = (const UTL::Object &);        // equal
    ObjectS2D &operator = (const ObjectS2D &);        // equal
                        // Services
                            // get a slice of the major dimension
    ObjectS2D Slice(int start, int end) const;    // readable version
    ObjectS2DRef Slice(int start, int end);        // read - write version
                            // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
                            // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
                            // resize or realloc, initialize with val on resie or
                            // initialize new cells with val on realloc.
    void Resize(int dim2, int dim1, const UTL::Object &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize a specific dimension, 1 or 2. This is an 
                                                        // incrementalservice and will fault if called on an 
                                                        // unitialized array.
        void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize and initialize new cells with val on realloc.
        void ResizeDimension(int dim, int size, const UTL::Object &val, SV_CONTENT content = SV_CONTENT_KEEP);
                            // Get an instance of a data iterator for this array
        const RWObjectS2DIter Begin();            // read / write version
        const RObjectS2DIter Begin() const;        // read only version
                                                        // Get an instance of a reverse iterator for this array
        const RWObjectS2DIter RBegin();            // read / write version
        const RObjectS2DIter RBegin() const;        // read only version

                            // returns true if value is equal in any element.
    bool AnyEqual(const char *) const;
    bool AnyEqual(const UTL::Object &) const;
    bool AnyEqual(const ObjectS2D &) const;
                            // returns true if value is not equal in any element.
    bool AllNotEqual(const char *) const;
    bool AllNotEqual(const UTL::Object &) const;
    bool AllNotEqual(const ObjectS2D &) const;
                            // returns array of const char * representing the test 
                            // for equal per index
    const BoolS2D Equal(const char *) const;
    const BoolS2D Equal(const UTL::Object &) const;
    const BoolS2D Equal(const ObjectS2D &) const;
                            // returns array of const char * representing the test 
                            // for not equal per index
    const BoolS2D NotEqual(const char *) const;
    const BoolS2D NotEqual(const UTL::Object &) const;
    const BoolS2D NotEqual(const ObjectS2D &) const;

    friend class RWObjectS2DIter;
    friend class RObjectS2DIter;
    typedef UTL::Object type;
    static const SV_TYPE  TYPE = SV_OBJECT;
    static const SV_CONFIG CFG = SV_ARRAY_S2D;
    protected:
        explicit ObjectS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// ObjectM2D class


    class ObjectM2D : public BasicVar
    {
    public:
                        // Administration
    explicit ObjectM2D(int dim2 = 0, int dim1 = 0);    // default and initialization constructor, size only
    explicit ObjectM2D(int dim2, int dim1, const char * val);    // initialization constructor, size and default
    explicit ObjectM2D(int dim2, int dim1, const UTL::Object &);    // initialization constructor, size and default
    explicit ObjectM2D(int dim2, int dim1, const ObjectM &);    // initialization constructor, size and default
        ObjectM2D(const ObjectS2D &);                   // initialization constructor from S2D
    explicit ObjectM2D(const MagicVar &);            // initialize with UTL_VOID, etc.
    ObjectM2D(const ObjectM2D &);            // copy constructor
    ObjectM2D(const ObjectM1D &);            // construct from M1D
    ~ObjectM2D();                    // destructor

                        // Special operators
//    ObjectM1D &operator [] (int);                // read/write a location
    const ObjectM1D operator [] (int) const;        // read a location
    ObjectS2DRef operator [] (SITE);            // access to data on specified site
    const ObjectS2D operator [] (SITE) const;        // safe access version for reading

                        // Conditional operators
    bool operator == (const MagicVar &) const;    // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;    // compare for UTL_VOID, etc.
    bool operator == (const char *) const;        // logical equal
    bool operator == (const ObjectM &) const;    // logical equal
    bool operator == (const ObjectS2D &) const;    // logical equal
    bool operator == (const ObjectM2D &) const;    // logical equal
    bool operator != (const char *) const;        // logical not equal
    bool operator != (const ObjectM &) const;    // logical not equal
    bool operator != (const ObjectS2D &) const;    // logical not equal
    bool operator != (const ObjectM2D &) const;    // logical not equal
                        // Assignment operators
    ObjectM2D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    ObjectM2D &operator = (const char *);            // assign to every string in array
    ObjectM2D &operator = (const Object &);        // assign to every string in array
    ObjectM2D &operator = (const ObjectM &);        // assign to every string in array
    ObjectM2D &operator = (const ObjectS2D &);        // assign to every site
    ObjectM2D &operator = (const ObjectM2D &);        // equal
    ObjectM2D &operator = (const ObjectM1D &);        // equal
                        // Services
                            // get a slice of the major dimension
    ObjectM2D Slice(int start, int end) const;    // readable version
    ObjectM2D Slice(const IntM & start, const IntM & end) const;    // readable version
    ObjectM2DRef Slice(int start, int end);        // read - write version
    ObjectM2DRef Slice(const IntM & start, const IntM & end);        // read - write version
                            // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
                            // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
                            // resize or realloc, initialize with val on resie or
                            // initialize new cells with val on realloc.
    void Resize(int dim2, int dim1, const char *val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim2, int dim1, const UTL::Object &val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim2, int dim1, const ObjectM &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize a specific dimension, 1 or 2. This is an 
                                                        // incrementalservice and will fault if called on an 
                                                        // unitialized array.
        void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize and initialize new cells with val on realloc.
        void ResizeDimension(int dim, int size, const UTL::Object &val, SV_CONTENT content = SV_CONTENT_KEEP);
                            // write all sites at specified index
    void SetValue(int index2, const ObjectM1D &val);
    void SetValue(int index2, int index1, const ObjectM &val);
                            // returns true if value is equal in any element.
    bool AnyEqual(const char *) const;
    bool AnyEqual(const ObjectM &) const;
    bool AnyEqual(const ObjectS2D &) const;
    bool AnyEqual(const ObjectM2D &) const;
                            // returns true if value is not equal in any element.
    bool AllNotEqual(const char *) const;
    bool AllNotEqual(const ObjectM &) const;
    bool AllNotEqual(const ObjectS2D &) const;
    bool AllNotEqual(const ObjectM2D &) const;

                            // returns array of const char * representing the test 
                            // for equal
    const BoolM2D Equal(const char *) const;
    const BoolM2D Equal(const ObjectM &) const;
    const BoolM2D Equal(const ObjectS2D &) const;
    const BoolM2D Equal(const ObjectM2D &) const;
                            // returns array of const char * representing the test 
                            // for not equal
    const BoolM2D NotEqual(const char *) const;
    const BoolM2D NotEqual(const ObjectM &) const;
    const BoolM2D NotEqual(const ObjectS2D &) const;
    const BoolM2D NotEqual(const ObjectM2D &) const;
                            // assigns all loaded site values of the specified
                            // variable to this variable. Normal operation is
                            // on active sites.
    void LoadedSitesAssign(const ObjectM2D &);

        typedef UTL::Object type;
    static const SV_TYPE  TYPE = SV_OBJECT;
    static const SV_CONFIG CFG = SV_ARRAY_M2D;
    protected:
        explicit ObjectM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// RWObjectS3DIter class - Read / Write data iterator class for ObjectS3D class.

class ObjectS3D;                    // forward reference


    class RWObjectS3DIter
    {
    public:
    RWObjectS3DIter();
    RWObjectS3DIter(const RWObjectS3DIter &);
    ~RWObjectS3DIter();
                        // Traversal operators
    RWObjectS3DIter &operator ++ ();
    RWObjectS3DIter &operator += (int);
    RWObjectS3DIter &operator -- ();
    RWObjectS3DIter &operator -= (int);
                        // Comparison operators
    bool operator == (const RWObjectS3DIter &) const;
    bool operator != (const RWObjectS3DIter &) const;
                        // Assignment operators
    RWObjectS3DIter &operator = (const RWObjectS3DIter &);    // copy another iterator
    RWObjectS3DIter &operator = (ObjectS3D &);            // iterator for read / write
                        // Dref operator
    ObjectS2DRef operator * ();                // access for read / write
    const ObjectS2D &operator * () const;        // access for read only
                        // Traversal
    void Begin();                    // start at beginning
    void RBegin();                    // start at end
    bool End() const;                // have we reached the end?
    bool REnd() const;                // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// RObjectS3DIter class - Read only data iterator class for ObjectS3D class.

    class RObjectS3DIter
    {
    public:
    RObjectS3DIter();
    RObjectS3DIter(const RObjectS3DIter &);
    RObjectS3DIter(const RWObjectS3DIter &);
    ~RObjectS3DIter();
                        // Traversal operators
    RObjectS3DIter &operator ++ ();
    RObjectS3DIter &operator += (int);
    RObjectS3DIter &operator -- ();
    RObjectS3DIter &operator -= (int);
                        // Comparison operators
    bool operator == (const RObjectS3DIter &) const;
    bool operator != (const RObjectS3DIter &) const;
                        // Assignment operators
    RObjectS3DIter &operator = (const RObjectS3DIter &);    // copy another iterator
    RObjectS3DIter &operator = (const RWObjectS3DIter &);    // copy RW iterator
    RObjectS3DIter &operator = (const ObjectS3D &);    // iterator for read / write
                        // Dref operator
    const ObjectS2D &operator * () const;    // access for read only
                        // Traversal
    void Begin();                    // start at beginning
    void RBegin();                    // start at end
    bool End() const;                // have we reached the end?
    bool REnd() const;                // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// ObjectS3D class

    class ObjectS3D : public BasicVar
    {
    public:
                        // Administration
    explicit ObjectS3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);    // default and initialization constructor, size only
    explicit ObjectS3D(int dim3, int dim2, int dim1, const UTL::Object & val);    // initialization constructor, size and default
    explicit ObjectS3D(int dim3, int dim2, int dim1, const char * val);            // initialization constructor, size and default
    explicit ObjectS3D(const MagicVar &);            // initialize with UTL_VOID, etc.
    ObjectS3D(const ObjectS3D &);            // copy constructor
    ~ObjectS3D();                    // destructor
                        // Special operators
    ObjectS2DRef operator [] (int);            // read or write a location
    const ObjectS2D operator [] (int) const;        // read a location
                        // Conditional operators
    bool operator == (const MagicVar &) const;    // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;    // compare for UTL_VOID, etc.
    bool operator == (const char *) const;        // logical equal
    bool operator == (const UTL::Object &) const;    // logical equal
    bool operator == (const ObjectS3D &) const;    // logical equal
    bool operator != (const char *) const;        // logical not equal
    bool operator != (const UTL::Object &) const;    // logical not equal
    bool operator != (const ObjectS3D &) const;    // logical not equal
                        // Assignment operators
    ObjectS3D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    ObjectS3D &operator = (const char *);            // equal
    ObjectS3D &operator = (const UTL::Object &);        // equal
    ObjectS3D &operator = (const ObjectS3D &);        // equal
                        // Services
                            // get a slice of the major dimension
    ObjectS3D Slice(int start, int end) const;    // readable version
    ObjectS3DRef Slice(int start, int end);        // read - write version
                            // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
                            // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
                            // resize or realloc, initialize with val on resie or
                            // initialize new cells with val on realloc.
    void Resize(int dim3, int dim2, int dim1, const UTL::Object &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize a specific dimension, 1 or 2. This is an 
                                                        // incrementalservice and will fault if called on an 
                                                        // unitialized array.
        void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize and initialize new cells with val on realloc.
        void ResizeDimension(int dim, int size, const UTL::Object &val, SV_CONTENT content = SV_CONTENT_KEEP);
                            // Get an instance of a data iterator for this array
        const RWObjectS3DIter Begin();            // read / write version
        const RObjectS3DIter Begin() const;        // read only version
                                                        // Get an instance of a reverse iterator for this array
        const RWObjectS3DIter RBegin();            // read / write version
        const RObjectS3DIter RBegin() const;        // read only version

                            // returns true if value is equal in any element.
    bool AnyEqual(const char *) const;
    bool AnyEqual(const UTL::Object &) const;
    bool AnyEqual(const ObjectS3D &) const;
                            // returns true if value is not equal in any element.
    bool AllNotEqual(const char *) const;
    bool AllNotEqual(const UTL::Object &) const;
    bool AllNotEqual(const ObjectS3D &) const;
                            // returns array of const char * representing the test 
                            // for equal per index
    const BoolS3D Equal(const char *) const;
    const BoolS3D Equal(const UTL::Object &) const;
    const BoolS3D Equal(const ObjectS3D &) const;
                            // returns array of const char * representing the test 
                            // for not equal per index
    const BoolS3D NotEqual(const char *) const;
    const BoolS3D NotEqual(const UTL::Object &) const;
    const BoolS3D NotEqual(const ObjectS3D &) const;

    friend class RWObjectS3DIter;
    friend class RObjectS3DIter;

    typedef UTL::Object type;
    static const SV_TYPE  TYPE = SV_OBJECT;
    static const SV_CONFIG CFG = SV_ARRAY_S3D;
    protected:
        explicit ObjectS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// ObjectM3D class


    class ObjectM3D : public BasicVar
    {
    public:
                        // Administration
    explicit ObjectM3D(int dim3 = 0, int dim2 = 0, int dim1 = 0);    // default and initialization constructor, size only
    explicit ObjectM3D(int dim3, int dim2, int dim1, const char * val);    // initialization constructor, size and default
    explicit ObjectM3D(int dim3, int dim2, int dim1, const UTL::Object &);    // initialization constructor, size and default
    explicit ObjectM3D(int dim3, int dim2, int dim1, const ObjectM &);    // initialization constructor, size and default
        ObjectM3D(const ObjectS3D &);                   // initialization constructor from S3D
    explicit ObjectM3D(const MagicVar &);            // initialize with UTL_VOID, etc.
    ObjectM3D(const ObjectM3D &);            // copy constructor
    ObjectM3D(const ObjectM2D &);            // construct from M2D
    ~ObjectM3D();                    // destructor

                        // Special operators
//    ObjectM2D &operator [] (int);                // read/write a location
    const ObjectM2D operator [] (int) const;        // read a location
    ObjectS3DRef operator [] (SITE);            // access to data on specified site
    const ObjectS3D operator [] (SITE) const;        // safe access version for reading

                        // Conditional operators
    bool operator == (const MagicVar &) const;    // compare for UTL_VOID, etc.
    bool operator != (const MagicVar &) const;    // compare for UTL_VOID, etc.
    bool operator == (const char *) const;        // logical equal
    bool operator == (const ObjectM &) const;    // logical equal
    bool operator == (const ObjectS3D &) const;    // logical equal
    bool operator == (const ObjectM3D &) const;    // logical equal
    bool operator != (const char *) const;        // logical not equal
    bool operator != (const ObjectM &) const;    // logical not equal
    bool operator != (const ObjectS3D &) const;    // logical not equal
    bool operator != (const ObjectM3D &) const;    // logical not equal
                        // Assignment operators
    ObjectM3D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    ObjectM3D &operator = (const char *);            // assign to every string in array
    ObjectM3D &operator = (const Object &);        // assign to every string in array
    ObjectM3D &operator = (const ObjectM &);        // assign to every string in array
    ObjectM3D &operator = (const ObjectS3D &);        // assign to every site
    ObjectM3D &operator = (const ObjectM3D &);        // equal
    ObjectM3D &operator = (const ObjectM2D &);        // equal
                        // Services
                            // get a slice of the major dimension
    ObjectM3D Slice(int start, int end) const;    // readable version
    ObjectM3D Slice(const IntM & start, const IntM & end) const;    // readable version
    ObjectM3DRef Slice(int start, int end);        // read - write version
    ObjectM3DRef Slice(const IntM & start, const IntM & end);        // read - write version
                            // get the size of a specified dimension, 1 or 2 or 0 for the total size
    int GetSize(int dim = 0) const;
                            // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    void Resize(int dim3, int dim2, int dim1, SV_CONTENT content = SV_CONTENT_KEEP);
                            // resize or realloc, initialize with val on resie or
                            // initialize new cells with val on realloc.
    void Resize(int dim3, int dim2, int dim1, const char *val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim3, int dim2, int dim1, const UTL::Object &val, SV_CONTENT content = SV_CONTENT_KEEP);
    void Resize(int dim3, int dim2, int dim1, const ObjectM &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize a specific dimension, 1 or 2. This is an 
                                                        // incrementalservice and will fault if called on an 
                                                        // unitialized array.
        void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize and initialize new cells with val on realloc.
        void ResizeDimension(int dim, int size, const UTL::Object &val, SV_CONTENT content = SV_CONTENT_KEEP);
                            // write all sites at specified index
    void SetValue(int index3, const ObjectM2D &val);
    void SetValue(int index3, int index2, const ObjectM1D &val);
    void SetValue(int index3, int index2, int index1, const ObjectM &val);
                            // returns true if value is equal in any element.
    bool AnyEqual(const char *) const;
    bool AnyEqual(const ObjectM &) const;
    bool AnyEqual(const ObjectS3D &) const;
    bool AnyEqual(const ObjectM3D &) const;
                            // returns true if value is not equal in any element.
    bool AllNotEqual(const char *) const;
    bool AllNotEqual(const ObjectM &) const;
    bool AllNotEqual(const ObjectS3D &) const;
    bool AllNotEqual(const ObjectM3D &) const;

                            // returns array of const char * representing the test 
                            // for equal
    const BoolM3D Equal(const char *) const;
    const BoolM3D Equal(const ObjectM &) const;
    const BoolM3D Equal(const ObjectS3D &) const;
    const BoolM3D Equal(const ObjectM3D &) const;
                            // returns array of const char * representing the test 
                            // for not equal
    const BoolM3D NotEqual(const char *) const;
    const BoolM3D NotEqual(const ObjectM &) const;
    const BoolM3D NotEqual(const ObjectS3D &) const;
    const BoolM3D NotEqual(const ObjectM3D &) const;
                            // assigns all loaded site values of the specified
                            // variable to this variable. Normal operation is
                            // on active sites.
    void LoadedSitesAssign(const ObjectM3D &);

    typedef UTL::Object type;
    static const SV_TYPE  TYPE = SV_OBJECT;
    static const SV_CONFIG CFG = SV_ARRAY_M3D;
    protected:
        explicit ObjectM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// ObjectSLIter class - iterator class for ObjectSL class

class ObjectSL;                                 // forward reference


    class ObjectSLIter
    {
    public:
        ObjectSLIter();
        ObjectSLIter(const ObjectSLIter &);
        ~ObjectSLIter();
                                                // Traversal operators
        ObjectSLIter &operator ++ ();
        ObjectSLIter &operator += (int);
        ObjectSLIter &operator -- ();
        ObjectSLIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const ObjectSLIter &) const;
        bool operator != (const ObjectSLIter &) const;
                                                // Assignment operators
        ObjectSLIter &operator = (const ObjectSLIter &);        // copy another iterator
        ObjectSLIter &operator = (ObjectSL &);                  // iterator for read / write
        ObjectSLIter &operator = (const ObjectSL &);            // iterator for read only
                                                // Dref operator
        UTL::Object &operator * ();                          // access for read / write
        UTL::Object operator * () const;                     // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// ***************************************************************************** 
// ObjectSL class

    class ObjectSL : public BasicVar
    {
    public:
                                                // Administration
        explicit ObjectSL(int size = 0);                // default and initialization constructor, size only
        explicit ObjectSL(int size, const UTL::Object & val);   // initialization constructor, size and default
        explicit ObjectSL(int size, const char * val);   // initialization constructor, size and default
        explicit ObjectSL(const MagicVar &);                     // initialize with UTL_VOID, etc.
        ObjectSL(const ObjectSL &);                     // copy constructor
        ~ObjectSL();                                    // destructor
                                                // Special operators
        UTL::Object &operator [] (int index);           // read write access
        const UTL::Object operator [] (int index) const;      // read only
                                                // List operators
        const ObjectSL operator + (const UTL::Object &) const;          // add number to end of copied list
        const ObjectSL operator + (const char *) const;          // add number to end of copied list
        const ObjectSL operator + (const ObjectSL &) const;     // add specified list to end copied of list
        const ObjectSL operator - (const UTL::Object &) const;          // remove number from list
        const ObjectSL operator - (const char *) const;          // remove number from list
        const ObjectSL operator - (const ObjectSL &) const;     // remove specified list from list
                                                // Conditional operators
        bool operator == (const MagicVar &) const;      // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;      // compare for UTL_VOID, etc.
        bool operator == (const UTL::Object &) const;           // logical equal, all values equal
        bool operator == (const char *) const;           // logical equal, all values equal
        bool operator == (const ObjectSL &) const;      // logical equal
        bool operator != (const UTL::Object &) const;           // logical not equal, all values not equal
        bool operator != (const char *) const;           // logical not equal, all values not equal
        bool operator != (const ObjectSL &) const;      // logical not equal
                                                // Assignment operators
        ObjectSL &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
        ObjectSL &operator = (const UTL::Object &);             // all elements equal
        ObjectSL &operator = (const char *);             // all elements equal
        ObjectSL &operator = (const ObjectSL &);        // equal
        ObjectSL &operator += (const UTL::Object &);            // add number to end of list
        ObjectSL &operator += (const char *);            // add number to end of list
        ObjectSL &operator += (const ObjectSL &);       // add specified list to end of list
        ObjectSL &operator -= (const UTL::Object &);            // remove number from list
        ObjectSL &operator -= (const char *);            // remove number from list
        ObjectSL &operator -= (const ObjectSL &);       // remove specified list from list
                                                // Casting operators
                                                // Services
                                                        // returns true if list is empty
        bool Empty() const;
                                                        // get the number of elements in list
        int GetSize(int dim = 0) const;
                                                        // find location of a number in the list starting
                                                        // at a specified offset. Will return -1 when number
                                                        // is not found.
        const IntS Find(const ObjectS &val, int position = 0) const;
                                                        // reverse find, search from end toward beginning.
        const IntS RFind(const ObjectS &val, int position = -1) const;
                                                        // count the number of instances found
        const IntS Count(const ObjectS &val) const;
                                                        // push a number or list to the front of the list
        void PushFront(const UTL::Object &);
        void PushFront(const char *);
        void PushFront(const ObjectSL &);
                                                        // pop a number from the front of the list
        const ObjectS PopFront();
                                                        // access the first element in list
        const ObjectS Front() const;
                                                        // push a number or list to the end of the list
        void PushBack(const UTL::Object &);
        void PushBack(const char *);
        void PushBack(const ObjectSL &);
                                                        // pop a number from the end of the list
        const ObjectS PopBack();
                                                        // access the last element in list
        const ObjectS Back() const;
                                                        // erase all the elements in the list
        void Erase();
                                                        // resize the list, optionally initialize new elements
        void Resize(int size, SV_CONTENT content = SV_CONTENT_LOSE);
        void Resize(int size, const UTL::Object & val, SV_CONTENT content = SV_CONTENT_LOSE);
        void Resize(int size, const char * val, SV_CONTENT content = SV_CONTENT_LOSE);
                                                        // Get an instance of an iterator for this array
        const ObjectSLIter Begin();                     // read / write version
        const ObjectSLIter Begin() const;               // read only version
                                                        // Get an instance of a reverse iterator for this array
        const ObjectSLIter RBegin();                    // read / write version
        const ObjectSLIter RBegin() const;              // read only version

                            // returns true if value is equal in any element.
    bool AnyEqual(const UTL::Object &) const;
    bool AnyEqual(const ObjectSL &) const;
                            // returns true if value is not contained within the elements.
    bool AllNotEqual(const UTL::Object &) const;
    bool AllNotEqual(const ObjectSL &) const;

    friend class ObjectSLIter;
    typedef UTL::Object type;
    static const SV_TYPE  TYPE = SV_OBJECT;
    static const SV_CONFIG CFG = SV_LIST_S;
    protected:
        explicit ObjectSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// ***************************************************************************** 
// ObjectML class


    class ObjectML : public BasicVar
    {
    public:
                                                // Administration
        explicit ObjectML(int size = 0);                        // default and initialization constructor, size only
        explicit ObjectML(int size, const UTL::Object & val);           // initialization constructor, size and default
        explicit ObjectML(int size, const char * val);           // initialization constructor, size and default
        explicit ObjectML(int size, const ObjectM &val);        // initialization constructor, size and default
        ObjectML(const ObjectSL &);                             // initialization constructor
        explicit ObjectML(const MagicVar &);                             // initialize with UTL_VOID, etc.
        ObjectML(const ObjectML &);                             // copy constructor
        ~ObjectML();                                    // destructor

                                                // Special operators
        ObjectSLRef operator [] (SITE);                           // access to data on specified site
        const ObjectSL operator [] (SITE) const;                // safe access version for reading
        const ObjectM operator [] (int) const;                  // multisite data read, can't be used to write
                                                // List operators
        const ObjectML operator + (const UTL::Object &) const;          // add number to end of list on each site
        const ObjectML operator + (const char *) const;         // add number to end of list on each site
        const ObjectML operator + (const ObjectM &) const;      // add number to end of list on each site
        const ObjectML operator + (const ObjectSL &) const;     // add specified list to end of list on each site
        const ObjectML operator + (const ObjectML &) const;     // add per site lists to end
        const ObjectML operator - (const UTL::Object &) const;          // remove number from list on each site
        const ObjectML operator - (const char *) const;         // remove number from list on each site
        const ObjectML operator - (const ObjectM &) const;      // remove number from list on each site
        const ObjectML operator - (const ObjectSL &) const;     // remove specified list from list on each site
        const ObjectML operator - (const ObjectML &) const;     // remove per site lists from list
                                                // Conditional operators
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator == (const UTL::Object &) const;                   // all sites equal to specified value
        bool operator == (const char *) const;                  // all sites equal to specified value
        bool operator == (const ObjectSL &) const;              // all sites equal to specified list
        bool operator == (const ObjectML &) const;              // each site equal to specified list
        bool operator != (const UTL::Object &) const;                   // all sites equal to specified value
        bool operator != (const char *) const;                  // all sites equal to specified value
        bool operator != (const ObjectSL &) const;              // all sites equal to specified list
        bool operator != (const ObjectML &) const;              // each site equal to specified list
                                                // Assignment operators
        ObjectML &operator = (const MagicVar &);                // assign to UTL_VOID, etc.
        ObjectML &operator = (const UTL::Object &);                     // equal
        ObjectML &operator = (const char *);                    // equal
        ObjectML &operator = (const ObjectM &);                 // equal
        ObjectML &operator = (const ObjectSL &);                // equal
        ObjectML &operator = (const ObjectML &);                // equal
        ObjectML &operator += (const UTL::Object &);                    // plus equal
        ObjectML &operator += (const char *);                   // plus equal
        ObjectML &operator += (const ObjectM &);                // plus equal
        ObjectML &operator += (const ObjectSL &);               // plus equal
        ObjectML &operator += (const ObjectML &);               // plus equal
        ObjectML &operator -= (const UTL::Object &);                    // minus equal
        ObjectML &operator -= (const char *);                   // minus equal
        ObjectML &operator -= (const ObjectM &);                // minus equal
        ObjectML &operator -= (const ObjectSL &);               // minus equal
        ObjectML &operator -= (const ObjectML &);               // minus equal
                                                // Casting operators
                                                // Services
                                                        // returns true if list is empty
        const BoolM Empty() const;
                                                        // get the number of elements in list
        const IntM GetSize(int dim = 0) const;
                                                        // find location of a number in the list starting
                                                        // at a specified offset. Will return -1 when number
                                                        // is not found.
        const IntM Find(const ObjectM &val) const;
        const IntM Find(const ObjectM &val, const IntM &position) const;
                                                        // reverse find, search from end toward beginning.
        const IntM RFind(const ObjectM &val) const;
        const IntM RFind(const ObjectM &val, const IntM &position) const;
                                                        // count the number of instances found
        const IntM Count(const ObjectM &val) const;

                                                        // push a number or list to the front of the list
        void PushFront(const UTL::Object &);
        void PushFront(const char *);
        void PushFront(const ObjectM &);
        void PushFront(const ObjectSL &);
        void PushFront(const ObjectML &);
                                                        // pop a number from the front of the list
        const ObjectM PopFront();
                                                        // access the first element in list
        const ObjectM Front() const;
                                                        // push a number or list to the end of the list
        void PushBack(const UTL::Object &);
        void PushBack(const char *);
        void PushBack(const ObjectM &);
        void PushBack(const ObjectSL &);
        void PushBack(const ObjectML &);
                                                        // pop a number from the end of the list
        const ObjectM PopBack();
                                                        // access the last element in list
        const ObjectM Back() const;
                                                        // erase all the elements in the list
        void Erase();
                                                        // resize the list, optionally initialize new elements
        void Resize(int size, SV_CONTENT content = SV_CONTENT_LOSE);
        void Resize(int size, const UTL::Object & val, SV_CONTENT content = SV_CONTENT_LOSE);
        void Resize(int size, const char * val, SV_CONTENT content = SV_CONTENT_LOSE);
        void Resize(int size, const ObjectM &val, SV_CONTENT content = SV_CONTENT_LOSE);

                                                        // returns true if value is equal in any element.
        bool AnyEqual(const UTL::Object &) const;
                                                        // returns true if value is not equal in any element.
        bool AllNotEqual(const UTL::Object &) const;

                                                        // returns true if value is equal in any element.
        bool AnyEqual(const ObjectSL &) const;
                                                        // returns true if value is not equal in any element.
        bool AllNotEqual(const ObjectSL &) const;
                                                        // returns true if value in any site is equal to same
                                                        // site on the specified variable.
        bool AnyEqual(const ObjectML &) const;
                                                        // returns true if value in any site is not equal to 
                                                        // same site on the specified variable.
        bool AllNotEqual(const ObjectML &) const;

                                                        // returns multisite bool representing the test
                                                        // for equal on each site.
        const BoolM Equal(const ObjectSL &) const;
        const BoolM Equal(const ObjectML &) const;
                                                        // returns multisite bool representing the test
                                                        // for not equal on each site.
        const BoolM NotEqual(const ObjectSL &) const;
        const BoolM NotEqual(const ObjectML &) const;
                                                        // assigns all loaded site values of the specified
                                                        // variable to this variable. Normal operation is
                                                        // on active sites.
        void LoadedSitesAssign(const ObjectML &);

    typedef UTL::Object type;
    static const SV_TYPE  TYPE = SV_OBJECT;
    static const SV_CONFIG CFG = SV_LIST_M;
    protected:
        explicit ObjectML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfObjectSIter class - Read / Write data iterator class for ArrayOfObjectS class.

class ArrayOfObjectS;                                   // forward reference


    class RWArrayOfObjectSIter
    {
    public:
        RWArrayOfObjectSIter();
        RWArrayOfObjectSIter(const RWArrayOfObjectSIter &);
        ~RWArrayOfObjectSIter();
                                                       // Traversal operators
        RWArrayOfObjectSIter &operator ++ ();
        RWArrayOfObjectSIter &operator += (int);
        RWArrayOfObjectSIter &operator -- ();
        RWArrayOfObjectSIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RWArrayOfObjectSIter &) const;
        bool operator != (const RWArrayOfObjectSIter &) const;
                                                // Assignment operators
        RWArrayOfObjectSIter &operator = (const RWArrayOfObjectSIter &);      // copy another iterator
        RWArrayOfObjectSIter &operator = (ArrayOfObjectS &);                    // iterator for read / write
                                                // Dref operator
        ObjectS &operator * ();                         // access for read / write
        const ObjectS operator * () const;              // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectSIter class - Read only data iterator class for ArrayOfObjectS class.

    class RArrayOfObjectSIter
    {
    public:
        RArrayOfObjectSIter();
        RArrayOfObjectSIter(const RArrayOfObjectSIter &);
        RArrayOfObjectSIter(const RWArrayOfObjectSIter &);
        ~RArrayOfObjectSIter();
                                                // Traversal operators
        RArrayOfObjectSIter &operator ++ ();
        RArrayOfObjectSIter &operator += (int);
        RArrayOfObjectSIter &operator -- ();
        RArrayOfObjectSIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RArrayOfObjectSIter &) const;
        bool operator != (const RArrayOfObjectSIter &) const;
                                                // Assignment operators
        RArrayOfObjectSIter &operator = (const RArrayOfObjectSIter &);          // copy another iterator
        RArrayOfObjectSIter &operator = (const RWArrayOfObjectSIter &);       // copy RW iterator
        RArrayOfObjectSIter &operator = (const ArrayOfObjectS &);     // iterator for read / write
                                                // Dref operator
        const ObjectS operator * () const;                      // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectS class

    class ArrayOfObjectS : public BasicVar
    {
    public:
                                                // Administration
        explicit ArrayOfObjectS(int size = 0);                  // default and initialization constructor, size only
        explicit ArrayOfObjectS(int size, const ObjectS &val);          // initialization constructor, size and default
        explicit ArrayOfObjectS(const MagicVar &);                       // initialize with UTL_VOID, etc.
        explicit ArrayOfObjectS(ArrayOfObjectS &);              // non const copy constructor
        ArrayOfObjectS(const ArrayOfObjectS &);                 // copy constructor
        ~ArrayOfObjectS();                                      // destructor
                                                // Special operators
        ObjectS &operator [] (int);                             // read or write a location
        const ObjectS operator [] (int) const;                  // read a location
                                                // Conditional operators
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator == (const ObjectS &) const;               // logical equal
        bool operator == (const ArrayOfObjectS &) const;       // logical equal
        bool operator != (const ObjectS &) const;               // logical not equal
        bool operator != (const ArrayOfObjectS &) const;       // logical not equal
                                                // Assignment operators
        ArrayOfObjectS &operator = (const MagicVar &);          // assign to UTL_VOID, etc.
        ArrayOfObjectS &operator = (const ObjectS &);           // equal
        ArrayOfObjectS &operator = (const ArrayOfObjectS &);  // equal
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
        const ArrayOfObjectS Slice(int start, int end) const;  // readable version
        ArrayOfObjectS Slice(int start, int end);               // read - write version
                                                        // get the size of the array
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        void Resize(int size, const ObjectS &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        const RWArrayOfObjectSIter Begin();                     // read / write version
        const RArrayOfObjectSIter Begin() const;                // read only version
                                                        // Get an instance of a reverse iterator for this array
        const RWArrayOfObjectSIter RBegin();                    // read / write version
        const RArrayOfObjectSIter RBegin() const;               // read only version

                                                        // returns true if value is equal in any element.
        bool AnyEqual(const ObjectS &) const;
        bool AnyEqual(const ArrayOfObjectS &) const;
                                                        // returns true if value is not equal in any element.
        bool AllNotEqual(const ObjectS &) const;
        bool AllNotEqual(const ArrayOfObjectS &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
            const BoolS1D Equal(const ObjectS &) const;
        const BoolS1D Equal(const ArrayOfObjectS &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        const BoolS1D NotEqual(const ObjectS &) const;
        const BoolS1D NotEqual(const ArrayOfObjectS &) const;

        friend class RWArrayOfObjectSIter;
        friend class RArrayOfObjectSIter;
    protected:
        explicit ArrayOfObjectS(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfObjectMIter class - Read / Write data iterator class for ArrayOfObjectM class.

class ArrayOfObjectM;                                   // forward reference


    class RWArrayOfObjectMIter
    {
    public:
        RWArrayOfObjectMIter();
        RWArrayOfObjectMIter(const RWArrayOfObjectMIter &);
        ~RWArrayOfObjectMIter();
                                                       // Traversal operators
        RWArrayOfObjectMIter &operator ++ ();
        RWArrayOfObjectMIter &operator += (int);
        RWArrayOfObjectMIter &operator -- ();
        RWArrayOfObjectMIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RWArrayOfObjectMIter &) const;
        bool operator != (const RWArrayOfObjectMIter &) const;
                                                // Assignment operators
        RWArrayOfObjectMIter &operator = (const RWArrayOfObjectMIter &);      // copy another iterator
        RWArrayOfObjectMIter &operator = (ArrayOfObjectM &);                    // iterator for read / write
                                                // Dref operator
        ObjectM &operator * ();                         // access for read / write
        const ObjectM operator * () const;              // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectMIter class - Read only data iterator class for ArrayOfObjectM class.

    class RArrayOfObjectMIter
    {
    public:
        RArrayOfObjectMIter();
        RArrayOfObjectMIter(const RArrayOfObjectMIter &);
        RArrayOfObjectMIter(const RWArrayOfObjectMIter &);
        ~RArrayOfObjectMIter();
                                                // Traversal operators
        RArrayOfObjectMIter &operator ++ ();
        RArrayOfObjectMIter &operator += (int);
        RArrayOfObjectMIter &operator -- ();
        RArrayOfObjectMIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RArrayOfObjectMIter &) const;
        bool operator != (const RArrayOfObjectMIter &) const;
                                                // Assignment operators
        RArrayOfObjectMIter &operator = (const RArrayOfObjectMIter &);          // copy another iterator
        RArrayOfObjectMIter &operator = (const RWArrayOfObjectMIter &);       // copy RW iterator
        RArrayOfObjectMIter &operator = (const ArrayOfObjectM &);     // iterator for read / write
                                                // Dref operator
        const ObjectM operator * () const;                      // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectM class

    class ArrayOfObjectM : public BasicVar
    {
    public:
                                                // Administration
        explicit ArrayOfObjectM(int size = 0);                  // default and initialization constructor, size only
        explicit ArrayOfObjectM(int size, const ObjectM &val);          // initialization constructor, size and default
        explicit ArrayOfObjectM(const MagicVar &);                       // initialize with UTL_VOID, etc.
        explicit ArrayOfObjectM(ArrayOfObjectM &);              // non const copy constructor
        ArrayOfObjectM(const ArrayOfObjectM &);                 // copy constructor
        ~ArrayOfObjectM();                                      // destructor
                                                // Special operators
        ObjectM &operator [] (int);                             // read or write a location
        const ObjectM operator [] (int) const;                  // read a location
                                                // Conditional operators
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator == (const ObjectM &) const;               // logical equal
        bool operator == (const ArrayOfObjectM &) const;       // logical equal
        bool operator != (const ObjectM &) const;               // logical not equal
        bool operator != (const ArrayOfObjectM &) const;       // logical not equal
                                                // Assignment operators
        ArrayOfObjectM &operator = (const MagicVar &);          // assign to UTL_VOID, etc.
        ArrayOfObjectM &operator = (const ObjectM &);           // equal
        ArrayOfObjectM &operator = (const ArrayOfObjectM &);  // equal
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
        const ArrayOfObjectM Slice(int start, int end) const;  // readable version
        ArrayOfObjectM Slice(int start, int end);               // read - write version
                                                        // get the size of the array
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        void Resize(int size, const ObjectM &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        const RWArrayOfObjectMIter Begin();                     // read / write version
        const RArrayOfObjectMIter Begin() const;                // read only version
                                                        // Get an instance of a reverse iterator for this array
        const RWArrayOfObjectMIter RBegin();                    // read / write version
        const RArrayOfObjectMIter RBegin() const;               // read only version

                                                        // returns true if value is equal in any element.
        bool AnyEqual(const ObjectM &) const;
        bool AnyEqual(const ArrayOfObjectM &) const;
                                                        // returns true if value is not equal in any element.
        bool AllNotEqual(const ObjectM &) const;
        bool AllNotEqual(const ArrayOfObjectM &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
            const BoolS1D Equal(const ObjectM &) const;
        const BoolS1D Equal(const ArrayOfObjectM &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        const BoolS1D NotEqual(const ObjectM &) const;
        const BoolS1D NotEqual(const ArrayOfObjectM &) const;

        friend class RWArrayOfObjectMIter;
        friend class RArrayOfObjectMIter;
    protected:
        explicit ArrayOfObjectM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfObjectS1DIter class - Read / Write data iterator class for ArrayOfObjectS1D class.

class ArrayOfObjectS1D;                                 // forward reference


    class RWArrayOfObjectS1DIter
    {
    public:
        RWArrayOfObjectS1DIter();
        RWArrayOfObjectS1DIter(const RWArrayOfObjectS1DIter &);
        ~RWArrayOfObjectS1DIter();
                                                       // Traversal operators
        RWArrayOfObjectS1DIter &operator ++ ();
        RWArrayOfObjectS1DIter &operator += (int);
        RWArrayOfObjectS1DIter &operator -- ();
        RWArrayOfObjectS1DIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RWArrayOfObjectS1DIter &) const;
        bool operator != (const RWArrayOfObjectS1DIter &) const;
                                                // Assignment operators
        RWArrayOfObjectS1DIter &operator = (const RWArrayOfObjectS1DIter &);      // copy another iterator
        RWArrayOfObjectS1DIter &operator = (ArrayOfObjectS1D &);                // iterator for read / write
                                                // Dref operator
        ObjectS1D &operator * ();                       // access for read / write
        const ObjectS1D operator * () const;            // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectS1DIter class - Read only data iterator class for ArrayOfObjectS1D class.

    class RArrayOfObjectS1DIter
    {
    public:
        RArrayOfObjectS1DIter();
        RArrayOfObjectS1DIter(const RArrayOfObjectS1DIter &);
        RArrayOfObjectS1DIter(const RWArrayOfObjectS1DIter &);
        ~RArrayOfObjectS1DIter();
                                                // Traversal operators
        RArrayOfObjectS1DIter &operator ++ ();
        RArrayOfObjectS1DIter &operator += (int);
        RArrayOfObjectS1DIter &operator -- ();
        RArrayOfObjectS1DIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RArrayOfObjectS1DIter &) const;
        bool operator != (const RArrayOfObjectS1DIter &) const;
                                                // Assignment operators
        RArrayOfObjectS1DIter &operator = (const RArrayOfObjectS1DIter &);      // copy another iterator
        RArrayOfObjectS1DIter &operator = (const RWArrayOfObjectS1DIter &);       // copy RW iterator
        RArrayOfObjectS1DIter &operator = (const ArrayOfObjectS1D &);     // iterator for read / write
                                                // Dref operator
        const ObjectS1D operator * () const;                    // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectS1D class

    class ArrayOfObjectS1D : public BasicVar
    {
    public:
                                                // Administration
        explicit ArrayOfObjectS1D(int size = 0);                // default and initialization constructor, size only
        explicit ArrayOfObjectS1D(int size, const ObjectS1D &val);      // initialization constructor, size and default
        explicit ArrayOfObjectS1D(const MagicVar &);                     // initialize with UTL_VOID, etc.
        explicit ArrayOfObjectS1D(ArrayOfObjectS1D &);          // non const copy constructor
        ArrayOfObjectS1D(const ArrayOfObjectS1D &);             // copy constructor
        ~ArrayOfObjectS1D();                                    // destructor
                                                // Special operators
        ObjectS1D &operator [] (int);                           // read or write a location
        const ObjectS1D operator [] (int) const;                // read a location
                                                // Conditional operators
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator == (const ObjectS1D &) const;             // logical equal
        bool operator == (const ArrayOfObjectS1D &) const;       // logical equal
        bool operator != (const ObjectS1D &) const;             // logical not equal
        bool operator != (const ArrayOfObjectS1D &) const;       // logical not equal
                                                // Assignment operators
        ArrayOfObjectS1D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
        ArrayOfObjectS1D &operator = (const ObjectS1D &);       // equal
        ArrayOfObjectS1D &operator = (const ArrayOfObjectS1D &);  // equal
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
        const ArrayOfObjectS1D Slice(int start, int end) const;  // readable version
        ArrayOfObjectS1D Slice(int start, int end);             // read - write version
                                                        // get the size of the array
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        void Resize(int size, const ObjectS1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        const RWArrayOfObjectS1DIter Begin();                   // read / write version
        const RArrayOfObjectS1DIter Begin() const;              // read only version
                                                        // Get an instance of a reverse iterator for this array
        const RWArrayOfObjectS1DIter RBegin();                  // read / write version
        const RArrayOfObjectS1DIter RBegin() const;             // read only version

                                                        // returns true if value is equal in any element.
        bool AnyEqual(const ObjectS1D &) const;
        bool AnyEqual(const ArrayOfObjectS1D &) const;
                                                        // returns true if value is not equal in any element.
        bool AllNotEqual(const ObjectS1D &) const;
        bool AllNotEqual(const ArrayOfObjectS1D &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
            const BoolS1D Equal(const ObjectS1D &) const;
        const BoolS1D Equal(const ArrayOfObjectS1D &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        const BoolS1D NotEqual(const ObjectS1D &) const;
        const BoolS1D NotEqual(const ArrayOfObjectS1D &) const;

        friend class RWArrayOfObjectS1DIter;
        friend class RArrayOfObjectS1DIter;
    protected:
        explicit ArrayOfObjectS1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfObjectM1DIter class - Read / Write data iterator class for ArrayOfObjectM1D class.

class ArrayOfObjectM1D;                                 // forward reference


    class RWArrayOfObjectM1DIter
    {
    public:
        RWArrayOfObjectM1DIter();
        RWArrayOfObjectM1DIter(const RWArrayOfObjectM1DIter &);
        ~RWArrayOfObjectM1DIter();
                                                       // Traversal operators
        RWArrayOfObjectM1DIter &operator ++ ();
        RWArrayOfObjectM1DIter &operator += (int);
        RWArrayOfObjectM1DIter &operator -- ();
        RWArrayOfObjectM1DIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RWArrayOfObjectM1DIter &) const;
        bool operator != (const RWArrayOfObjectM1DIter &) const;
                                                // Assignment operators
        RWArrayOfObjectM1DIter &operator = (const RWArrayOfObjectM1DIter &);      // copy another iterator
        RWArrayOfObjectM1DIter &operator = (ArrayOfObjectM1D &);                // iterator for read / write
                                                // Dref operator
        ObjectM1D &operator * ();                       // access for read / write
        const ObjectM1D operator * () const;            // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectM1DIter class - Read only data iterator class for ArrayOfObjectM1D class.

    class RArrayOfObjectM1DIter
    {
    public:
        RArrayOfObjectM1DIter();
        RArrayOfObjectM1DIter(const RArrayOfObjectM1DIter &);
        RArrayOfObjectM1DIter(const RWArrayOfObjectM1DIter &);
        ~RArrayOfObjectM1DIter();
                                                // Traversal operators
        RArrayOfObjectM1DIter &operator ++ ();
        RArrayOfObjectM1DIter &operator += (int);
        RArrayOfObjectM1DIter &operator -- ();
        RArrayOfObjectM1DIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RArrayOfObjectM1DIter &) const;
        bool operator != (const RArrayOfObjectM1DIter &) const;
                                                // Assignment operators
        RArrayOfObjectM1DIter &operator = (const RArrayOfObjectM1DIter &);      // copy another iterator
        RArrayOfObjectM1DIter &operator = (const RWArrayOfObjectM1DIter &);       // copy RW iterator
        RArrayOfObjectM1DIter &operator = (const ArrayOfObjectM1D &);     // iterator for read / write
                                                // Dref operator
        const ObjectM1D operator * () const;                    // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectM1D class

    class ArrayOfObjectM1D : public BasicVar
    {
    public:
                                                // Administration
        explicit ArrayOfObjectM1D(int size = 0);                // default and initialization constructor, size only
        explicit ArrayOfObjectM1D(int size, const ObjectM1D &val);      // initialization constructor, size and default
        explicit ArrayOfObjectM1D(const MagicVar &);                     // initialize with UTL_VOID, etc.
        explicit ArrayOfObjectM1D(ArrayOfObjectM1D &);          // non const copy constructor
        ArrayOfObjectM1D(const ArrayOfObjectM1D &);             // copy constructor
        ~ArrayOfObjectM1D();                                    // destructor
                                                // Special operators
        ObjectM1D &operator [] (int);                           // read or write a location
        const ObjectM1D operator [] (int) const;                // read a location
                                                // Conditional operators
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator == (const ObjectM1D &) const;             // logical equal
        bool operator == (const ArrayOfObjectM1D &) const;       // logical equal
        bool operator != (const ObjectM1D &) const;             // logical not equal
        bool operator != (const ArrayOfObjectM1D &) const;       // logical not equal
                                                // Assignment operators
        ArrayOfObjectM1D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
        ArrayOfObjectM1D &operator = (const ObjectM1D &);       // equal
        ArrayOfObjectM1D &operator = (const ArrayOfObjectM1D &);  // equal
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
        const ArrayOfObjectM1D Slice(int start, int end) const;  // readable version
        ArrayOfObjectM1D Slice(int start, int end);             // read - write version
                                                        // get the size of the array
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        void Resize(int size, const ObjectM1D &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        const RWArrayOfObjectM1DIter Begin();                   // read / write version
        const RArrayOfObjectM1DIter Begin() const;              // read only version
                                                        // Get an instance of a reverse iterator for this array
        const RWArrayOfObjectM1DIter RBegin();                  // read / write version
        const RArrayOfObjectM1DIter RBegin() const;             // read only version

                                                        // returns true if value is equal in any element.
        bool AnyEqual(const ObjectM1D &) const;
        bool AnyEqual(const ArrayOfObjectM1D &) const;
                                                        // returns true if value is not equal in any element.
        bool AllNotEqual(const ObjectM1D &) const;
        bool AllNotEqual(const ArrayOfObjectM1D &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
        const BoolS1D Equal(const ObjectM1D &) const;
        const BoolS1D Equal(const ArrayOfObjectM1D &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        const BoolS1D NotEqual(const ObjectM1D &) const;
        const BoolS1D NotEqual(const ArrayOfObjectM1D &) const;

        friend class RWArrayOfObjectM1DIter;
        friend class RArrayOfObjectM1DIter;
    protected:
        explicit ArrayOfObjectM1D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfObjectS2DIter class - Read / Write data iterator class for ArrayOfObjectS2D class.

class ArrayOfObjectS2D;                                 // forward reference


    class RWArrayOfObjectS2DIter
    {
    public:
        RWArrayOfObjectS2DIter();
        RWArrayOfObjectS2DIter(const RWArrayOfObjectS2DIter &);
        ~RWArrayOfObjectS2DIter();
                                                       // Traversal operators
        RWArrayOfObjectS2DIter &operator ++ ();
        RWArrayOfObjectS2DIter &operator += (int);
        RWArrayOfObjectS2DIter &operator -- ();
        RWArrayOfObjectS2DIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RWArrayOfObjectS2DIter &) const;
        bool operator != (const RWArrayOfObjectS2DIter &) const;
                                                // Assignment operators
        RWArrayOfObjectS2DIter &operator = (const RWArrayOfObjectS2DIter &);      // copy another iterator
        RWArrayOfObjectS2DIter &operator = (ArrayOfObjectS2D &);                // iterator for read / write
                                                // Dref operator
        ObjectS2D &operator * ();                       // access for read / write
        const ObjectS2D operator * () const;            // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectS2DIter class - Read only data iterator class for ArrayOfObjectS2D class.

    class RArrayOfObjectS2DIter
    {
    public:
        RArrayOfObjectS2DIter();
        RArrayOfObjectS2DIter(const RArrayOfObjectS2DIter &);
        RArrayOfObjectS2DIter(const RWArrayOfObjectS2DIter &);
        ~RArrayOfObjectS2DIter();
                                                // Traversal operators
        RArrayOfObjectS2DIter &operator ++ ();
        RArrayOfObjectS2DIter &operator += (int);
        RArrayOfObjectS2DIter &operator -- ();
        RArrayOfObjectS2DIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RArrayOfObjectS2DIter &) const;
        bool operator != (const RArrayOfObjectS2DIter &) const;
                                                // Assignment operators
        RArrayOfObjectS2DIter &operator = (const RArrayOfObjectS2DIter &);      // copy another iterator
        RArrayOfObjectS2DIter &operator = (const RWArrayOfObjectS2DIter &);       // copy RW iterator
        RArrayOfObjectS2DIter &operator = (const ArrayOfObjectS2D &);     // iterator for read / write
                                                // Dref operator
        const ObjectS2D operator * () const;                    // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectS2D class

    class ArrayOfObjectS2D : public BasicVar
    {
    public:
                                                // Administration
        explicit ArrayOfObjectS2D(int size = 0);                // default and initialization constructor, size only
        explicit ArrayOfObjectS2D(int size, const ObjectS2D &val);      // initialization constructor, size and default
        explicit ArrayOfObjectS2D(const MagicVar &);                     // initialize with UTL_VOID, etc.
        explicit ArrayOfObjectS2D(ArrayOfObjectS2D &);          // non const copy constructor
        ArrayOfObjectS2D(const ArrayOfObjectS2D &);             // copy constructor
        ~ArrayOfObjectS2D();                                    // destructor
                                                // Special operators
        ObjectS2D &operator [] (int);                           // read or write a location
        const ObjectS2D operator [] (int) const;                // read a location
                                                // Conditional operators
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator == (const ObjectS2D &) const;             // logical equal
        bool operator == (const ArrayOfObjectS2D &) const;       // logical equal
        bool operator != (const ObjectS2D &) const;             // logical not equal
        bool operator != (const ArrayOfObjectS2D &) const;       // logical not equal
                                                // Assignment operators
        ArrayOfObjectS2D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
        ArrayOfObjectS2D &operator = (const ObjectS2D &);       // equal
        ArrayOfObjectS2D &operator = (const ArrayOfObjectS2D &);  // equal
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
        const ArrayOfObjectS2D Slice(int start, int end) const;  // readable version
        ArrayOfObjectS2D Slice(int start, int end);             // read - write version
                                                        // get the size of the array
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        void Resize(int size, const ObjectS2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        const RWArrayOfObjectS2DIter Begin();                   // read / write version
        const RArrayOfObjectS2DIter Begin() const;              // read only version
                                                        // Get an instance of a reverse iterator for this array
        const RWArrayOfObjectS2DIter RBegin();                  // read / write version
        const RArrayOfObjectS2DIter RBegin() const;             // read only version

                                                        // returns true if value is equal in any element.
        bool AnyEqual(const ObjectS2D &) const;
        bool AnyEqual(const ArrayOfObjectS2D &) const;
                                                        // returns true if value is not equal in any element.
        bool AllNotEqual(const ObjectS2D &) const;
        bool AllNotEqual(const ArrayOfObjectS2D &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
        const BoolS1D Equal(const ObjectS2D &) const;
        const BoolS1D Equal(const ArrayOfObjectS2D &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        const BoolS1D NotEqual(const ObjectS2D &) const;
        const BoolS1D NotEqual(const ArrayOfObjectS2D &) const;

        friend class RWArrayOfObjectS2DIter;
        friend class RArrayOfObjectS2DIter;
    protected:
        explicit ArrayOfObjectS2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfObjectM2DIter class - Read / Write data iterator class for ArrayOfObjectM2D class.

class ArrayOfObjectM2D;                                 // forward reference


    class RWArrayOfObjectM2DIter
    {
    public:
        RWArrayOfObjectM2DIter();
        RWArrayOfObjectM2DIter(const RWArrayOfObjectM2DIter &);
        ~RWArrayOfObjectM2DIter();
                                                       // Traversal operators
        RWArrayOfObjectM2DIter &operator ++ ();
        RWArrayOfObjectM2DIter &operator += (int);
        RWArrayOfObjectM2DIter &operator -- ();
        RWArrayOfObjectM2DIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RWArrayOfObjectM2DIter &) const;
        bool operator != (const RWArrayOfObjectM2DIter &) const;
                                                // Assignment operators
        RWArrayOfObjectM2DIter &operator = (const RWArrayOfObjectM2DIter &);      // copy another iterator
        RWArrayOfObjectM2DIter &operator = (ArrayOfObjectM2D &);                // iterator for read / write
                                                // Dref operator
        ObjectM2D &operator * ();                       // access for read / write
        const ObjectM2D operator * () const;            // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectM2DIter class - Read only data iterator class for ArrayOfObjectM2D class.

    class RArrayOfObjectM2DIter
    {
    public:
        RArrayOfObjectM2DIter();
        RArrayOfObjectM2DIter(const RArrayOfObjectM2DIter &);
        RArrayOfObjectM2DIter(const RWArrayOfObjectM2DIter &);
        ~RArrayOfObjectM2DIter();
                                                // Traversal operators
        RArrayOfObjectM2DIter &operator ++ ();
        RArrayOfObjectM2DIter &operator += (int);
        RArrayOfObjectM2DIter &operator -- ();
        RArrayOfObjectM2DIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RArrayOfObjectM2DIter &) const;
        bool operator != (const RArrayOfObjectM2DIter &) const;
                                                // Assignment operators
        RArrayOfObjectM2DIter &operator = (const RArrayOfObjectM2DIter &);      // copy another iterator
        RArrayOfObjectM2DIter &operator = (const RWArrayOfObjectM2DIter &);       // copy RW iterator
        RArrayOfObjectM2DIter &operator = (const ArrayOfObjectM2D &);     // iterator for read / write
                                                // Dref operator
        const ObjectM2D operator * () const;                    // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectM2D class

    class ArrayOfObjectM2D : public BasicVar
    {
    public:
                                                // Administration
        explicit ArrayOfObjectM2D(int size = 0);                // default and initialization constructor, size only
        explicit ArrayOfObjectM2D(int size, const ObjectM2D &val);      // initialization constructor, size and default
        explicit ArrayOfObjectM2D(const MagicVar &);                     // initialize with UTL_VOID, etc.
        explicit ArrayOfObjectM2D(ArrayOfObjectM2D &);          // non const copy constructor
        ArrayOfObjectM2D(const ArrayOfObjectM2D &);             // copy constructor
        ~ArrayOfObjectM2D();                                    // destructor
                                                // Special operators
        ObjectM2D &operator [] (int);                           // read or write a location
        const ObjectM2D operator [] (int) const;                // read a location
                                                // Conditional operators
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator == (const ObjectM2D &) const;             // logical equal
        bool operator == (const ArrayOfObjectM2D &) const;       // logical equal
        bool operator != (const ObjectM2D &) const;             // logical not equal
        bool operator != (const ArrayOfObjectM2D &) const;       // logical not equal
                                                // Assignment operators
        ArrayOfObjectM2D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
        ArrayOfObjectM2D &operator = (const ObjectM2D &);       // equal
        ArrayOfObjectM2D &operator = (const ArrayOfObjectM2D &);  // equal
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
        const ArrayOfObjectM2D Slice(int start, int end) const;  // readable version
        ArrayOfObjectM2D Slice(int start, int end);             // read - write version
                                                        // get the size of the array
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        void Resize(int size, const ObjectM2D &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        const RWArrayOfObjectM2DIter Begin();                   // read / write version
        const RArrayOfObjectM2DIter Begin() const;              // read only version
                                                        // Get an instance of a reverse iterator for this array
        const RWArrayOfObjectM2DIter RBegin();                  // read / write version
        const RArrayOfObjectM2DIter RBegin() const;             // read only version

                                                        // returns true if value is equal in any element.
        bool AnyEqual(const ObjectM2D &) const;
        bool AnyEqual(const ArrayOfObjectM2D &) const;
                                                        // returns true if value is not equal in any element.
        bool AllNotEqual(const ObjectM2D &) const;
        bool AllNotEqual(const ArrayOfObjectM2D &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
        const BoolS1D Equal(const ObjectM2D &) const;
        const BoolS1D Equal(const ArrayOfObjectM2D &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        const BoolS1D NotEqual(const ObjectM2D &) const;
        const BoolS1D NotEqual(const ArrayOfObjectM2D &) const;

        friend class RWArrayOfObjectM2DIter;
        friend class RArrayOfObjectM2DIter;
    protected:
        explicit ArrayOfObjectM2D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfObjectSLIter class - Read / Write data iterator class for ArrayOfObjectSL class.

class ArrayOfObjectSL;                                  // forward reference


    class RWArrayOfObjectSLIter
    {
    public:
        RWArrayOfObjectSLIter();
        RWArrayOfObjectSLIter(const RWArrayOfObjectSLIter &);
        ~RWArrayOfObjectSLIter();
                                                       // Traversal operators
        RWArrayOfObjectSLIter &operator ++ ();
        RWArrayOfObjectSLIter &operator += (int);
        RWArrayOfObjectSLIter &operator -- ();
        RWArrayOfObjectSLIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RWArrayOfObjectSLIter &) const;
        bool operator != (const RWArrayOfObjectSLIter &) const;
                                                // Assignment operators
        RWArrayOfObjectSLIter &operator = (const RWArrayOfObjectSLIter &);      // copy another iterator
        RWArrayOfObjectSLIter &operator = (ArrayOfObjectSL &);                  // iterator for read / write
                                                // Dref operator
        ObjectSL &operator * ();                        // access for read / write
        const ObjectSL operator * () const;             // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectSLIter class - Read only data iterator class for ArrayOfObjectSL class.

    class RArrayOfObjectSLIter
    {
    public:
        RArrayOfObjectSLIter();
        RArrayOfObjectSLIter(const RArrayOfObjectSLIter &);
        RArrayOfObjectSLIter(const RWArrayOfObjectSLIter &);
        ~RArrayOfObjectSLIter();
                                                // Traversal operators
        RArrayOfObjectSLIter &operator ++ ();
        RArrayOfObjectSLIter &operator += (int);
        RArrayOfObjectSLIter &operator -- ();
        RArrayOfObjectSLIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RArrayOfObjectSLIter &) const;
        bool operator != (const RArrayOfObjectSLIter &) const;
                                                // Assignment operators
        RArrayOfObjectSLIter &operator = (const RArrayOfObjectSLIter &);        // copy another iterator
        RArrayOfObjectSLIter &operator = (const RWArrayOfObjectSLIter &);       // copy RW iterator
        RArrayOfObjectSLIter &operator = (const ArrayOfObjectSL &);     // iterator for read / write
                                                // Dref operator
        const ObjectSL operator * () const;                     // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectSL class

    class ArrayOfObjectSL : public BasicVar
    {
    public:
                                                // Administration
        explicit ArrayOfObjectSL(int size = 0);                 // default and initialization constructor, size only
        explicit ArrayOfObjectSL(int size, const ObjectSL &val);        // initialization constructor, size and default
        explicit ArrayOfObjectSL(const MagicVar &);                      // initialize with UTL_VOID, etc.
        explicit ArrayOfObjectSL(ArrayOfObjectSL &);            // non const copy constructor
        ArrayOfObjectSL(const ArrayOfObjectSL &);               // copy constructor
        ~ArrayOfObjectSL();                                     // destructor
                                                // Special operators
        ObjectSL &operator [] (int);                            // read or write a location
        const ObjectSL operator [] (int) const;                 // read a location
                                                // Conditional operators
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator == (const ObjectSL &) const;              // logical equal
        bool operator == (const ArrayOfObjectSL &) const;       // logical equal
        bool operator != (const ObjectSL &) const;              // logical not equal
        bool operator != (const ArrayOfObjectSL &) const;       // logical not equal
                                                // Assignment operators
        ArrayOfObjectSL &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
        ArrayOfObjectSL &operator = (const ObjectSL &);         // equal
        ArrayOfObjectSL &operator = (const ArrayOfObjectSL &);  // equal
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
        const ArrayOfObjectSL Slice(int start, int end) const;  // readable version
        ArrayOfObjectSL Slice(int start, int end);              // read - write version
                                                        // get the size of the array
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        void Resize(int size, const ObjectSL &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        const RWArrayOfObjectSLIter Begin();                    // read / write version
        const RArrayOfObjectSLIter Begin() const;               // read only version
                                                        // Get an instance of a reverse iterator for this array
        const RWArrayOfObjectSLIter RBegin();                   // read / write version
        const RArrayOfObjectSLIter RBegin() const;              // read only version

                                                        // returns true if value is equal in any element.
        bool AnyEqual(const ObjectSL &) const;
        bool AnyEqual(const ArrayOfObjectSL &) const;
                                                        // returns true if value is not equal in any element.
        bool AllNotEqual(const ObjectSL &) const;
        bool AllNotEqual(const ArrayOfObjectSL &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
        const BoolS1D Equal(const ObjectSL &) const;
        const BoolS1D Equal(const ArrayOfObjectSL &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        const BoolS1D NotEqual(const ObjectSL &) const;
        const BoolS1D NotEqual(const ArrayOfObjectSL &) const;

        friend class RWArrayOfObjectSLIter;
        friend class RArrayOfObjectSLIter;
    protected:
        explicit ArrayOfObjectSL(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfObjectMLIter class - Read / Write data iterator class for ArrayOfObjectML class.

class ArrayOfObjectML;                                  // forward reference


    class RWArrayOfObjectMLIter
    {
    public:
        RWArrayOfObjectMLIter();
        RWArrayOfObjectMLIter(const RWArrayOfObjectMLIter &);
        ~RWArrayOfObjectMLIter();
                                                       // Traversal operators
        RWArrayOfObjectMLIter &operator ++ ();
        RWArrayOfObjectMLIter &operator += (int);
        RWArrayOfObjectMLIter &operator -- ();
        RWArrayOfObjectMLIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RWArrayOfObjectMLIter &) const;
        bool operator != (const RWArrayOfObjectMLIter &) const;
                                                // Assignment operators
        RWArrayOfObjectMLIter &operator = (const RWArrayOfObjectMLIter &);      // copy another iterator
        RWArrayOfObjectMLIter &operator = (ArrayOfObjectML &);                  // iterator for read / write
                                                // Dref operator
        ObjectML &operator * ();                        // access for read / write
        const ObjectML operator * () const;             // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectMLIter class - Read only data iterator class for ArrayOfObjectML class.

    class RArrayOfObjectMLIter
    {
    public:
        RArrayOfObjectMLIter();
        RArrayOfObjectMLIter(const RArrayOfObjectMLIter &);
        RArrayOfObjectMLIter(const RWArrayOfObjectMLIter &);
        ~RArrayOfObjectMLIter();
                                                // Traversal operators
        RArrayOfObjectMLIter &operator ++ ();
        RArrayOfObjectMLIter &operator += (int);
        RArrayOfObjectMLIter &operator -- ();
        RArrayOfObjectMLIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RArrayOfObjectMLIter &) const;
        bool operator != (const RArrayOfObjectMLIter &) const;
                                                // Assignment operators
        RArrayOfObjectMLIter &operator = (const RArrayOfObjectMLIter &);        // copy another iterator
        RArrayOfObjectMLIter &operator = (const RWArrayOfObjectMLIter &);       // copy RW iterator
        RArrayOfObjectMLIter &operator = (const ArrayOfObjectML &);     // iterator for read / write
                                                // Dref operator
        const ObjectML operator * () const;                     // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectML class

    class ArrayOfObjectML : public BasicVar
    {
    public:
                                                // Administration
        explicit ArrayOfObjectML(int size = 0);                 // default and initialization constructor, size only
        explicit ArrayOfObjectML(int size, const ObjectML &val);        // initialization constructor, size and default
        explicit ArrayOfObjectML(const MagicVar &);                      // initialize with UTL_VOID, etc.
        explicit ArrayOfObjectML(ArrayOfObjectML &);            // non const copy constructor
        ArrayOfObjectML(const ArrayOfObjectML &);               // copy constructor
        ~ArrayOfObjectML();                                     // destructor
                                                // Special operators
        ObjectML &operator [] (int);                            // read or write a location
        const ObjectML operator [] (int) const;                 // read a location
                                                // Conditional operators
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator == (const ObjectML &) const;              // logical equal
        bool operator == (const ArrayOfObjectML &) const;       // logical equal
        bool operator != (const ObjectML &) const;              // logical not equal
        bool operator != (const ArrayOfObjectML &) const;       // logical not equal
                                                // Assignment operators
        ArrayOfObjectML &operator = (const MagicVar &);         // assign to UTL_VOID, etc.
        ArrayOfObjectML &operator = (const ObjectML &);         // equal
        ArrayOfObjectML &operator = (const ArrayOfObjectML &);  // equal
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
        const ArrayOfObjectML Slice(int start, int end) const;  // readable version
        ArrayOfObjectML Slice(int start, int end);              // read - write version
                                                        // get the size of the array
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        void Resize(int size, const ObjectML &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        const RWArrayOfObjectMLIter Begin();                    // read / write version
        const RArrayOfObjectMLIter Begin() const;               // read only version
                                                        // Get an instance of a reverse iterator for this array
        const RWArrayOfObjectMLIter RBegin();                   // read / write version
        const RArrayOfObjectMLIter RBegin() const;              // read only version

                                                        // returns true if value is equal in any element.
        bool AnyEqual(const ObjectML &) const;
        bool AnyEqual(const ArrayOfObjectML &) const;
                                                        // returns true if value is not equal in any element.
        bool AllNotEqual(const ObjectML &) const;
        bool AllNotEqual(const ArrayOfObjectML &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
            const BoolS1D Equal(const ObjectML &) const;
        const BoolS1D Equal(const ArrayOfObjectML &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        const BoolS1D NotEqual(const ObjectML &) const;
        const BoolS1D NotEqual(const ArrayOfObjectML &) const;

        friend class RWArrayOfObjectMLIter;
        friend class RArrayOfObjectMLIter;
    protected:
        explicit ArrayOfObjectML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfObjectS3DIter class - Read / Write data iterator class for ArrayOfObjectS3D class.

class ArrayOfObjectS3D;                                 // forward reference


    class RWArrayOfObjectS3DIter
    {
    public:
        RWArrayOfObjectS3DIter();
        RWArrayOfObjectS3DIter(const RWArrayOfObjectS3DIter &);
        ~RWArrayOfObjectS3DIter();
                                                       // Traversal operators
        RWArrayOfObjectS3DIter &operator ++ ();
        RWArrayOfObjectS3DIter &operator += (int);
        RWArrayOfObjectS3DIter &operator -- ();
        RWArrayOfObjectS3DIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RWArrayOfObjectS3DIter &) const;
        bool operator != (const RWArrayOfObjectS3DIter &) const;
                                                // Assignment operators
        RWArrayOfObjectS3DIter &operator = (const RWArrayOfObjectS3DIter &);      // copy another iterator
        RWArrayOfObjectS3DIter &operator = (ArrayOfObjectS3D &);                // iterator for read / write
                                                // Dref operator
        ObjectS3D &operator * ();                       // access for read / write
        const ObjectS3D operator * () const;            // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectS3DIter class - Read only data iterator class for ArrayOfObjectS3D class.

    class RArrayOfObjectS3DIter
    {
    public:
        RArrayOfObjectS3DIter();
        RArrayOfObjectS3DIter(const RArrayOfObjectS3DIter &);
        RArrayOfObjectS3DIter(const RWArrayOfObjectS3DIter &);
        ~RArrayOfObjectS3DIter();
                                                // Traversal operators
        RArrayOfObjectS3DIter &operator ++ ();
        RArrayOfObjectS3DIter &operator += (int);
        RArrayOfObjectS3DIter &operator -- ();
        RArrayOfObjectS3DIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RArrayOfObjectS3DIter &) const;
        bool operator != (const RArrayOfObjectS3DIter &) const;
                                                // Assignment operators
        RArrayOfObjectS3DIter &operator = (const RArrayOfObjectS3DIter &);      // copy another iterator
        RArrayOfObjectS3DIter &operator = (const RWArrayOfObjectS3DIter &);       // copy RW iterator
        RArrayOfObjectS3DIter &operator = (const ArrayOfObjectS3D &);     // iterator for read / write
                                                // Dref operator
        const ObjectS3D operator * () const;                    // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectS3D class

    class ArrayOfObjectS3D : public BasicVar
    {
    public:
                                                // Administration
        explicit ArrayOfObjectS3D(int size = 0);                // default and initialization constructor, size only
        explicit ArrayOfObjectS3D(int size, const ObjectS3D &val);      // initialization constructor, size and default
        explicit ArrayOfObjectS3D(const MagicVar &);                     // initialize with UTL_VOID, etc.
        explicit ArrayOfObjectS3D(ArrayOfObjectS3D &);          // non const copy constructor
        ArrayOfObjectS3D(const ArrayOfObjectS3D &);             // copy constructor
        ~ArrayOfObjectS3D();                                    // destructor
                                                // Special operators
        ObjectS3D &operator [] (int);                           // read or write a location
        const ObjectS3D operator [] (int) const;                // read a location
                                                // Conditional operators
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator == (const ObjectS3D &) const;             // logical equal
        bool operator == (const ArrayOfObjectS3D &) const;       // logical equal
        bool operator != (const ObjectS3D &) const;             // logical not equal
        bool operator != (const ArrayOfObjectS3D &) const;       // logical not equal
                                                // Assignment operators
        ArrayOfObjectS3D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
        ArrayOfObjectS3D &operator = (const ObjectS3D &);       // equal
        ArrayOfObjectS3D &operator = (const ArrayOfObjectS3D &);  // equal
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
        const ArrayOfObjectS3D Slice(int start, int end) const;  // readable version
        ArrayOfObjectS3D Slice(int start, int end);             // read - write version
                                                        // get the size of the array
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        void Resize(int size, const ObjectS3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        const RWArrayOfObjectS3DIter Begin();                   // read / write version
        const RArrayOfObjectS3DIter Begin() const;              // read only version
                                                        // Get an instance of a reverse iterator for this array
        const RWArrayOfObjectS3DIter RBegin();                  // read / write version
        const RArrayOfObjectS3DIter RBegin() const;             // read only version

                                                        // returns true if value is equal in any element.
        bool AnyEqual(const ObjectS3D &) const;
        bool AnyEqual(const ArrayOfObjectS3D &) const;
                                                        // returns true if value is not equal in any element.
        bool AllNotEqual(const ObjectS3D &) const;
        bool AllNotEqual(const ArrayOfObjectS3D &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
        const BoolS1D Equal(const ObjectS3D &) const;
        const BoolS1D Equal(const ArrayOfObjectS3D &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        const BoolS1D NotEqual(const ObjectS3D &) const;
        const BoolS1D NotEqual(const ArrayOfObjectS3D &) const;

        friend class RWArrayOfObjectS3DIter;
        friend class RArrayOfObjectS3DIter;
    protected:
        explicit ArrayOfObjectS3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

// *****************************************************************************
// RWArrayOfObjectM3DIter class - Read / Write data iterator class for ArrayOfObjectM3D class.

class ArrayOfObjectM3D;                                 // forward reference


    class RWArrayOfObjectM3DIter
    {
    public:
        RWArrayOfObjectM3DIter();
        RWArrayOfObjectM3DIter(const RWArrayOfObjectM3DIter &);
        ~RWArrayOfObjectM3DIter();
                                                       // Traversal operators
        RWArrayOfObjectM3DIter &operator ++ ();
        RWArrayOfObjectM3DIter &operator += (int);
        RWArrayOfObjectM3DIter &operator -- ();
        RWArrayOfObjectM3DIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RWArrayOfObjectM3DIter &) const;
        bool operator != (const RWArrayOfObjectM3DIter &) const;
                                                // Assignment operators
        RWArrayOfObjectM3DIter &operator = (const RWArrayOfObjectM3DIter &);      // copy another iterator
        RWArrayOfObjectM3DIter &operator = (ArrayOfObjectM3D &);                // iterator for read / write
                                                // Dref operator
        ObjectM3D &operator * ();                       // access for read / write
        const ObjectM3D operator * () const;            // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfObjectM3DIter class - Read only data iterator class for ArrayOfObjectM3D class.

    class RArrayOfObjectM3DIter
    {
    public:
        RArrayOfObjectM3DIter();
        RArrayOfObjectM3DIter(const RArrayOfObjectM3DIter &);
        RArrayOfObjectM3DIter(const RWArrayOfObjectM3DIter &);
        ~RArrayOfObjectM3DIter();
                                                // Traversal operators
        RArrayOfObjectM3DIter &operator ++ ();
        RArrayOfObjectM3DIter &operator += (int);
        RArrayOfObjectM3DIter &operator -- ();
        RArrayOfObjectM3DIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RArrayOfObjectM3DIter &) const;
        bool operator != (const RArrayOfObjectM3DIter &) const;
                                                // Assignment operators
        RArrayOfObjectM3DIter &operator = (const RArrayOfObjectM3DIter &);      // copy another iterator
        RArrayOfObjectM3DIter &operator = (const RWArrayOfObjectM3DIter &);       // copy RW iterator
        RArrayOfObjectM3DIter &operator = (const ArrayOfObjectM3D &);     // iterator for read / write
                                                // Dref operator
        const ObjectM3D operator * () const;                    // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfObjectM3D class

    class ArrayOfObjectM3D : public BasicVar
    {
    public:
                                                // Administration
        explicit ArrayOfObjectM3D(int size = 0);                // default and initialization constructor, size only
        explicit ArrayOfObjectM3D(int size, const ObjectM3D &val);      // initialization constructor, size and default
        explicit ArrayOfObjectM3D(const MagicVar &);                     // initialize with UTL_VOID, etc.
        explicit ArrayOfObjectM3D(ArrayOfObjectM3D &);          // non const copy constructor
        ArrayOfObjectM3D(const ArrayOfObjectM3D &);             // copy constructor
        ~ArrayOfObjectM3D();                                    // destructor
                                                // Special operators
        ObjectM3D &operator [] (int);                           // read or write a location
        const ObjectM3D operator [] (int) const;                // read a location
                                                // Conditional operators
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator == (const ObjectM3D &) const;             // logical equal
        bool operator == (const ArrayOfObjectM3D &) const;       // logical equal
        bool operator != (const ObjectM3D &) const;             // logical not equal
        bool operator != (const ArrayOfObjectM3D &) const;       // logical not equal
                                                // Assignment operators
        ArrayOfObjectM3D &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
        ArrayOfObjectM3D &operator = (const ObjectM3D &);       // equal
        ArrayOfObjectM3D &operator = (const ArrayOfObjectM3D &);  // equal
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
        const ArrayOfObjectM3D Slice(int start, int end) const;  // readable version
        ArrayOfObjectM3D Slice(int start, int end);             // read - write version
                                                        // get the size of the array
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        void Resize(int size, const ObjectM3D &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        const RWArrayOfObjectM3DIter Begin();                   // read / write version
        const RArrayOfObjectM3DIter Begin() const;              // read only version
                                                        // Get an instance of a reverse iterator for this array
        const RWArrayOfObjectM3DIter RBegin();                  // read / write version
        const RArrayOfObjectM3DIter RBegin() const;             // read only version

                                                        // returns true if value is equal in any element.
        bool AnyEqual(const ObjectM3D &) const;
        bool AnyEqual(const ArrayOfObjectM3D &) const;
                                                        // returns true if value is not equal in any element.
        bool AllNotEqual(const ObjectM3D &) const;
        bool AllNotEqual(const ArrayOfObjectM3D &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
        const BoolS1D Equal(const ObjectM3D &) const;
        const BoolS1D Equal(const ArrayOfObjectM3D &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        const BoolS1D NotEqual(const ObjectM3D &) const;
        const BoolS1D NotEqual(const ArrayOfObjectM3D &) const;

        friend class RWArrayOfObjectM3DIter;
        friend class RArrayOfObjectM3DIter;
    protected:
        explicit ArrayOfObjectM3D(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

} // namespace UTL

