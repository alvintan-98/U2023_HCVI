#pragma once

#include "BoolVars.h"




namespace UTL
{
    class BoolSRef : public BoolS
    {
    public:
        // Constructors

        BoolSRef(BoolS &);
        BoolSRef(BoolSRef &);
        BoolSRef(BoolSRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(BoolSRef, BoolS);
    protected:
        friend class BoolM;
        friend class BoolS1D;
        explicit BoolSRef(const UTL_NO_ARGS &) : BoolS(UTL_NO_ARGS())
        {
        }
    };

    class BoolS1DRef : public BoolS1D
    {
    public:
        // Constructors

        BoolS1DRef(BoolS1D &);
        BoolS1DRef(BoolS1DRef &);
        BoolS1DRef(BoolS1DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(BoolS1DRef, BoolS1D);
    protected:
        friend class BoolS1D;
        friend class BoolM1D;
        friend class BoolS2D;
        explicit BoolS1DRef(const UTL_NO_ARGS &) : BoolS1D(UTL_NO_ARGS())
        {
        }
    };

    class BoolS2DRef : public BoolS2D
    {
    public:
        // Constructors

        BoolS2DRef(BoolS2D &);
        BoolS2DRef(BoolS2DRef &);
        BoolS2DRef(BoolS2DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(BoolS2DRef, BoolS2D);
    protected:
        friend class BoolS2D;
        friend class BoolM2D;
        friend class BoolS3D;
        explicit BoolS2DRef(const UTL_NO_ARGS &) : BoolS2D(UTL_NO_ARGS())
        {
        }
    };

    class BoolS3DRef : public BoolS3D
    {
    public:

        // Constructors
        BoolS3DRef(BoolS3D &);
        BoolS3DRef(BoolS3DRef &);
        BoolS3DRef(BoolS3DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(BoolS3DRef, BoolS3D);
    protected:
        friend class BoolS3D;
        friend class BoolM3D;
        explicit BoolS3DRef(const UTL_NO_ARGS &) : BoolS3D(UTL_NO_ARGS())
        {
        }
    };


    // END S

    // BEGIN M

    class BoolMRef : public BoolM
    {
    public:

        // Constructors
        BoolMRef(BoolM &);
        BoolMRef(BoolMRef &);
        BoolMRef(BoolMRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(BoolMRef, BoolM);
    protected:
        friend class BoolM1D;
        explicit BoolMRef(const UTL_NO_ARGS &) : BoolM(UTL_NO_ARGS())
        {
        }
    };

    class BoolM1DRef : public BoolM1D
    {
    public:

        // Constructors
        BoolM1DRef(BoolM1D &);
        BoolM1DRef(BoolM1DRef &);
        BoolM1DRef(BoolM1DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(BoolM1DRef, BoolM1D);
    protected:
        friend class BoolM1D;
        friend class BoolM2D;
        explicit BoolM1DRef(const UTL_NO_ARGS &) : BoolM1D(UTL_NO_ARGS())
        {
        }
    };

    class BoolM2DRef : public BoolM2D
    {
    public:

        // Constructors
        BoolM2DRef(BoolM2D &);
        BoolM2DRef(BoolM2DRef &);
        BoolM2DRef(BoolM2DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(BoolM2DRef, BoolM2D);
    protected:
        friend class BoolM2D;
        explicit BoolM2DRef(const UTL_NO_ARGS &) : BoolM2D(UTL_NO_ARGS())
        {
        }
    };

    class BoolM3DRef : public BoolM3D
    {
    public:
        // Constructors

        BoolM3DRef(BoolM3D &);
        BoolM3DRef(BoolM3DRef &);
        BoolM3DRef(BoolM3DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(BoolM3DRef, BoolM3D);
    protected:
        friend class BoolM3D;
        explicit BoolM3DRef(const UTL_NO_ARGS &) : BoolM3D(UTL_NO_ARGS())
        {
        }
    };

}

