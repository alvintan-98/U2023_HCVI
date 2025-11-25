#pragma once

#include "IntVars.h"



namespace UTL
{
    class IntSRef : public IntS
    {
    public:
        // Constructors

        IntSRef(IntS &);
        IntSRef(IntSRef &);
        IntSRef(IntSRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(IntSRef, IntS);
    protected:
        friend class IntM;
        friend class IntS1D;
        explicit IntSRef(const UTL_NO_ARGS &) : IntS(UTL_NO_ARGS())
        {
        }
    };

    class IntS1DRef : public IntS1D
    {
    public:
        // Constructors

        IntS1DRef(IntS1D &);
        IntS1DRef(IntS1DRef &);
        IntS1DRef(IntS1DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(IntS1DRef, IntS1D);
    protected:
        friend class IntS1D;
        friend class IntM1D;
        friend class IntS2D;
        explicit IntS1DRef(const UTL_NO_ARGS &) : IntS1D(UTL_NO_ARGS())
        {
        }
    };

    class IntS2DRef : public IntS2D
    {
    public:
        // Constructors

        IntS2DRef(IntS2D &);
        IntS2DRef(IntS2DRef &);
        IntS2DRef(IntS2DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(IntS2DRef, IntS2D);
    protected:
        friend class IntS2D;
        friend class IntM2D;
        friend class IntS3D;
        explicit IntS2DRef(const UTL_NO_ARGS &) : IntS2D(UTL_NO_ARGS())
        {
        }
    };

    class IntS3DRef : public IntS3D
    {
    public:
        // Constructors

        IntS3DRef(IntS3D &);
        IntS3DRef(IntS3DRef &);
        IntS3DRef(IntS3DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(IntS3DRef, IntS3D);
    protected:
        friend class IntS3D;
        friend class IntM3D;
        explicit IntS3DRef(const UTL_NO_ARGS &) : IntS3D(UTL_NO_ARGS())
        {
        }
    };

    class IntSLRef : public IntSL
    {
    public:
        // Constructors

        IntSLRef(IntSL &);
        IntSLRef(IntSLRef &);
        IntSLRef(IntSLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(IntSLRef, IntSL);
    protected:
        friend class IntSL;
        friend class IntML;
        explicit IntSLRef(const UTL_NO_ARGS &) : IntSL(UTL_NO_ARGS())
        {
        }
    };


    // END S

    // BEGIN M

    class IntMRef : public IntM
    {
    public:
        // Constructors

        IntMRef(IntM &);
        IntMRef(IntMRef &);
        IntMRef(IntMRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(IntMRef, IntM);
    protected:
        friend class IntM1D;
        explicit IntMRef(const UTL_NO_ARGS &) : IntM(UTL_NO_ARGS())
        {
        }
    };

    class IntM1DRef : public IntM1D
    {
    public:
        // Constructors

        IntM1DRef(IntM1D &);
        IntM1DRef(IntM1DRef &);
        IntM1DRef(IntM1DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(IntM1DRef, IntM1D);
    protected:
        friend class IntM1D;
        friend class IntM2D;
        explicit IntM1DRef(const UTL_NO_ARGS &) : IntM1D(UTL_NO_ARGS())
        {
        }
    };

    class IntM2DRef : public IntM2D
    {
    public:
        // Constructors

        IntM2DRef(IntM2D &);
        IntM2DRef(IntM2DRef &);
        IntM2DRef(IntM2DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(IntM2DRef, IntM2D);
    protected:
        friend class IntM2D;
        explicit IntM2DRef(const UTL_NO_ARGS &) : IntM2D(UTL_NO_ARGS())
        {
        }
    };

    class IntM3DRef : public IntM3D
    {
    public:
        // Constructors

        IntM3DRef(IntM3D &);
        IntM3DRef(IntM3DRef &);
        IntM3DRef(IntM3DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(IntM3DRef, IntM3D);
    protected:
        friend class IntM3D;
        explicit IntM3DRef(const UTL_NO_ARGS &) : IntM3D(UTL_NO_ARGS())
        {
        }
    };

    class IntMLRef : public IntML
    {
    public:
        // Constructors

        IntMLRef(IntML &);
        IntMLRef(IntMLRef &);
        IntMLRef(IntMLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(IntMLRef, IntML);
    protected:
        friend class IntML;
        explicit IntMLRef(const UTL_NO_ARGS &) : IntML(UTL_NO_ARGS())
        {
        }
    };
}

