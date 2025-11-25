#pragma once

#include "FloatVars.h"




namespace UTL
{
    class FloatSRef : public FloatS
    {
    public:
        // Constructors

        FloatSRef(FloatS &);
        FloatSRef(FloatSRef &);
        FloatSRef(FloatSRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(FloatSRef, FloatS);
    protected:
        friend class FloatM;
        friend class FloatS1D;
        explicit FloatSRef(const UTL_NO_ARGS &) : FloatS(UTL_NO_ARGS())
        {
        }
    };

    class FloatS1DRef : public FloatS1D
    {
    public:
        // Constructors

        FloatS1DRef(FloatS1D &);
        FloatS1DRef(FloatS1DRef &);
        FloatS1DRef(FloatS1DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(FloatS1DRef, FloatS1D);
    protected:
        friend class FloatS1D;
        friend class FloatM1D;
        friend class FloatS2D;
        explicit FloatS1DRef(const UTL_NO_ARGS &) : FloatS1D(UTL_NO_ARGS())
        {
        }
    };

    class FloatS2DRef : public FloatS2D
    {
    public:
        // Constructors

        FloatS2DRef(FloatS2D &);
        FloatS2DRef(FloatS2DRef &);
        FloatS2DRef(FloatS2DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(FloatS2DRef, FloatS2D);
    protected:
        friend class FloatS2D;
        friend class FloatM2D;
        friend class FloatS3D;
        explicit FloatS2DRef(const UTL_NO_ARGS &) : FloatS2D(UTL_NO_ARGS())
        {
        }
    };

    class FloatS3DRef : public FloatS3D
    {
    public:
        // Constructors

        FloatS3DRef(FloatS3D &);
        FloatS3DRef(FloatS3DRef &);
        FloatS3DRef(FloatS3DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(FloatS3DRef, FloatS3D);
    protected:
        friend class FloatS3D;
        friend class FloatM3D;
        explicit FloatS3DRef(const UTL_NO_ARGS &) : FloatS3D(UTL_NO_ARGS())
        {
        }
    };

    class FloatSLRef : public FloatSL
    {
    public:
        // Constructors

        FloatSLRef(FloatSL &);
        FloatSLRef(FloatSLRef &);
        FloatSLRef(FloatSLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(FloatSLRef, FloatSL);
    protected:
        friend class FloatSL;
        friend class FloatML;
        explicit FloatSLRef(const UTL_NO_ARGS &) : FloatSL(UTL_NO_ARGS())
        {
        }
    };


    // END S

    // BEGIN M

    class FloatMRef : public FloatM
    {
    public:
        // Constructors

        FloatMRef(FloatM &);
        FloatMRef(FloatMRef &);
        FloatMRef(FloatMRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(FloatMRef, FloatM);
    protected:
        friend class FloatM1D;
        explicit FloatMRef(const UTL_NO_ARGS &) : FloatM(UTL_NO_ARGS())
        {
        }
    };

    class FloatM1DRef : public FloatM1D
    {
    public:
        // Constructors

        FloatM1DRef(FloatM1D &);
        FloatM1DRef(FloatM1DRef &);
        FloatM1DRef(FloatM1DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(FloatM1DRef, FloatM1D);
    protected:
        friend class FloatM1D;
        friend class FloatM2D;
        explicit FloatM1DRef(const UTL_NO_ARGS &) : FloatM1D(UTL_NO_ARGS())
        {
        }
    };

    class FloatM2DRef : public FloatM2D
    {
    public:
        // Constructors

        FloatM2DRef(FloatM2D &);
        FloatM2DRef(FloatM2DRef &);
        FloatM2DRef(FloatM2DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(FloatM2DRef, FloatM2D);
    protected:
        friend class FloatM2D;
        explicit FloatM2DRef(const UTL_NO_ARGS &) : FloatM2D(UTL_NO_ARGS())
        {
        }
    };

    class FloatM3DRef : public FloatM3D
    {
    public:
        // Constructors

        FloatM3DRef(FloatM3D &);
        FloatM3DRef(FloatM3DRef &);
        FloatM3DRef(FloatM3DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(FloatM3DRef, FloatM3D);
    protected:
        friend class FloatM3D;
        explicit FloatM3DRef(const UTL_NO_ARGS &) : FloatM3D(UTL_NO_ARGS())
        {
        }
    };

    class FloatMLRef : public FloatML
    {
    public:
        // Constructors

        FloatMLRef(FloatML &);
        FloatMLRef(FloatMLRef &);
        FloatMLRef(FloatMLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(FloatMLRef, FloatML);
    protected:
        friend class FloatML;
        explicit FloatMLRef(const UTL_NO_ARGS &) : FloatML(UTL_NO_ARGS())
        {
        }
    };
}

