#pragma once

#include "ObjectVars.h"




namespace UTL
{
    class ObjectSRef : public ObjectS
    {
    public:
        // Constructors

        ObjectSRef(ObjectS &);
        ObjectSRef(ObjectSRef &);
        ObjectSRef(ObjectSRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ObjectSRef, ObjectS);
    protected:
        friend class ObjectM;
        friend class ObjectS1D;
        explicit ObjectSRef(const UTL_NO_ARGS &) : ObjectS(UTL_NO_ARGS())
        {
        }
    };

    class ObjectS1DRef : public ObjectS1D
    {
    public:
        // Constructors

        ObjectS1DRef(ObjectS1D &);
        ObjectS1DRef(ObjectS1DRef &);
        ObjectS1DRef(ObjectS1DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(ObjectS1DRef, ObjectS1D);
    protected:
        friend class ObjectS1D;
        friend class ObjectM1D;
        friend class ObjectS2D;
        explicit ObjectS1DRef(const UTL_NO_ARGS &) : ObjectS1D(UTL_NO_ARGS())
        {
        }
    };

    class ObjectS2DRef : public ObjectS2D
    {
    public:
        // Constructors

        ObjectS2DRef(ObjectS2D &);
        ObjectS2DRef(ObjectS2DRef &);
        ObjectS2DRef(ObjectS2DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(ObjectS2DRef, ObjectS2D);
    protected:
        friend class ObjectS2D;
        friend class ObjectM2D;
        friend class ObjectS3D;
        explicit ObjectS2DRef(const UTL_NO_ARGS &) : ObjectS2D(UTL_NO_ARGS())
        {
        }
    };

    class ObjectS3DRef : public ObjectS3D
    {
    public:
        // Constructors

        ObjectS3DRef(ObjectS3D &);
        ObjectS3DRef(ObjectS3DRef &);
        ObjectS3DRef(ObjectS3DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(ObjectS3DRef, ObjectS3D);
    protected:
        friend class ObjectS3D;
        friend class ObjectM3D;
        explicit ObjectS3DRef(const UTL_NO_ARGS &) : ObjectS3D(UTL_NO_ARGS())
        {
        }
    };

    class ObjectSLRef : public ObjectSL
    {
    public:
        // Constructors

        ObjectSLRef(ObjectSL &);
        ObjectSLRef(ObjectSLRef &);
        ObjectSLRef(ObjectSLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ObjectSLRef, ObjectSL);
    protected:
        friend class ObjectSL;
        friend class ObjectML;
        explicit ObjectSLRef(const UTL_NO_ARGS &) : ObjectSL(UTL_NO_ARGS())
        {
        }
    };


    // END S

    // BEGIN M

    class ObjectMRef : public ObjectM
    {
    public:
        // Constructors

        ObjectMRef(ObjectM &);
        ObjectMRef(ObjectMRef &);
        ObjectMRef(ObjectMRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(ObjectMRef, ObjectM);
    protected:
        friend class ObjectM1D;
        explicit ObjectMRef(const UTL_NO_ARGS &) : ObjectM(UTL_NO_ARGS())
        {
        }
    };

    class ObjectM1DRef : public ObjectM1D
    {
    public:
        // Constructors

        ObjectM1DRef(ObjectM1D &);
        ObjectM1DRef(ObjectM1DRef &);
        ObjectM1DRef(ObjectM1DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(ObjectM1DRef, ObjectM1D);
    protected:
        friend class ObjectM1D;
        friend class ObjectM2D;
        explicit ObjectM1DRef(const UTL_NO_ARGS &) : ObjectM1D(UTL_NO_ARGS())
        {
        }
    };

    class ObjectM2DRef : public ObjectM2D
    {
    public:
        // Constructors

        ObjectM2DRef(ObjectM2D &);
        ObjectM2DRef(ObjectM2DRef &);
        ObjectM2DRef(ObjectM2DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(ObjectM2DRef, ObjectM2D);
    protected:
        friend class ObjectM2D;
        explicit ObjectM2DRef(const UTL_NO_ARGS &) : ObjectM2D(UTL_NO_ARGS())
        {
        }
    };

    class ObjectM3DRef : public ObjectM3D
    {
    public:
        // Constructors

        ObjectM3DRef(ObjectM3D &);
        ObjectM3DRef(ObjectM3DRef &);
        ObjectM3DRef(ObjectM3DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(ObjectM3DRef, ObjectM3D);
    protected:
        friend class ObjectM3D;
        explicit ObjectM3DRef(const UTL_NO_ARGS &) : ObjectM3D(UTL_NO_ARGS())
        {
        }
    };

    class ObjectMLRef : public ObjectML
    {
    public:
        // Constructors

        ObjectMLRef(ObjectML &);
        ObjectMLRef(ObjectMLRef &);
        ObjectMLRef(ObjectMLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ObjectMLRef, ObjectML);
    protected:
        friend class ObjectML;
        explicit ObjectMLRef(const UTL_NO_ARGS &) : ObjectML(UTL_NO_ARGS())
        {
        }
    };
}


