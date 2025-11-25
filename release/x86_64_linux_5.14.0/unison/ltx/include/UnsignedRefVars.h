#pragma once

#include "UnsignedVars.h"




namespace UTL
{
    class UnsignedSRef : public UnsignedS
    {
    public:
        // Constructors

        UnsignedSRef(UnsignedS &);
        UnsignedSRef(UnsignedSRef &);
        UnsignedSRef(UnsignedSRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(UnsignedSRef, UnsignedS);
    protected:
        friend class UnsignedM;
        friend class UnsignedS1D;
        explicit UnsignedSRef(const UTL_NO_ARGS &) : UnsignedS(UTL_NO_ARGS())
        {
        }
    };

    class UnsignedS1DRef : public UnsignedS1D
    {
    public:
        // Constructors

        UnsignedS1DRef(UnsignedS1D &);
        UnsignedS1DRef(UnsignedS1DRef &);
        UnsignedS1DRef(UnsignedS1DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(UnsignedS1DRef, UnsignedS1D);
    protected:
        friend class UnsignedS1D;
        friend class UnsignedM1D;
        friend class UnsignedS2D;
        explicit UnsignedS1DRef(const UTL_NO_ARGS &) : UnsignedS1D(UTL_NO_ARGS())
        {
        }
    };

    class UnsignedS2DRef : public UnsignedS2D
    {
    public:
        // Constructors

        UnsignedS2DRef(UnsignedS2D &);
        UnsignedS2DRef(UnsignedS2DRef &);
        UnsignedS2DRef(UnsignedS2DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(UnsignedS2DRef, UnsignedS2D);
    protected:
        friend class UnsignedS2D;
        friend class UnsignedM2D;
        friend class UnsignedS3D;
        explicit UnsignedS2DRef(const UTL_NO_ARGS &) : UnsignedS2D(UTL_NO_ARGS())
        {
        }
    };

    class UnsignedS3DRef : public UnsignedS3D
    {
    public:
        // Constructors

        UnsignedS3DRef(UnsignedS3D &);
        UnsignedS3DRef(UnsignedS3DRef &);
        UnsignedS3DRef(UnsignedS3DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(UnsignedS3DRef, UnsignedS3D);
    protected:
        friend class UnsignedS3D;
        friend class UnsignedM3D;
        explicit UnsignedS3DRef(const UTL_NO_ARGS &) : UnsignedS3D(UTL_NO_ARGS())
        {
        }
    };

    class UnsignedSLRef : public UnsignedSL
    {
    public:
        // Constructors

        UnsignedSLRef(UnsignedSL &);
        UnsignedSLRef(UnsignedSLRef &);
        UnsignedSLRef(UnsignedSLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(UnsignedSLRef, UnsignedSL);
    protected:
        friend class UnsignedSL;
        friend class UnsignedML;
        explicit UnsignedSLRef(const UTL_NO_ARGS &) : UnsignedSL(UTL_NO_ARGS())
        {
        }
    };


    // END S

    // BEGIN M

    class UnsignedMRef : public UnsignedM
    {
    public:
        // Constructors

        UnsignedMRef(UnsignedM &);
        UnsignedMRef(UnsignedMRef &);
        UnsignedMRef(UnsignedMRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(UnsignedMRef, UnsignedM);
    protected:
        friend class UnsignedM1D;
        explicit UnsignedMRef(const UTL_NO_ARGS &) : UnsignedM(UTL_NO_ARGS())
        {
        }
    };

    class UnsignedM1DRef : public UnsignedM1D
    {
    public:
        // Constructors

        UnsignedM1DRef(UnsignedM1D &);
        UnsignedM1DRef(UnsignedM1DRef &);
        UnsignedM1DRef(UnsignedM1DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(UnsignedM1DRef, UnsignedM1D);
    protected:
        friend class UnsignedM1D;
        friend class UnsignedM2D;
        explicit UnsignedM1DRef(const UTL_NO_ARGS &) : UnsignedM1D(UTL_NO_ARGS())
        {
        }
    };

    class UnsignedM2DRef : public UnsignedM2D
    {
    public:
        // Constructors

        UnsignedM2DRef(UnsignedM2D &);
        UnsignedM2DRef(UnsignedM2DRef &);
        UnsignedM2DRef(UnsignedM2DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(UnsignedM2DRef, UnsignedM2D);
    protected:
        friend class UnsignedM2D;
        explicit UnsignedM2DRef(const UTL_NO_ARGS &) : UnsignedM2D(UTL_NO_ARGS())
        {
        }
    };

    class UnsignedM3DRef : public UnsignedM3D
    {
    public:
        // Constructors

        UnsignedM3DRef(UnsignedM3D &);
        UnsignedM3DRef(UnsignedM3DRef &);
        UnsignedM3DRef(UnsignedM3DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(UnsignedM3DRef, UnsignedM3D);
    protected:
        friend class UnsignedM3D;
        explicit UnsignedM3DRef(const UTL_NO_ARGS &) : UnsignedM3D(UTL_NO_ARGS())
        {
        }
    };

    class UnsignedMLRef : public UnsignedML
    {
    public:
        // Constructors

        UnsignedMLRef(UnsignedML &);
        UnsignedMLRef(UnsignedMLRef &);
        UnsignedMLRef(UnsignedMLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(UnsignedMLRef, UnsignedML);
    protected:
        friend class UnsignedML;
        explicit UnsignedMLRef(const UTL_NO_ARGS &) : UnsignedML(UTL_NO_ARGS())
        {
        }
    };
}

