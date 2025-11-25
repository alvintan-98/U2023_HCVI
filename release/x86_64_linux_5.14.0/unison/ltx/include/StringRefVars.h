#pragma once

#include "StringVars.h"




namespace UTL
{
    class StringSRef : public StringS
    {

    public:
        // Constructors

        StringSRef(StringS &);
        StringSRef(StringSRef &);
        StringSRef(StringSRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(StringSRef, StringS);
    protected:
        friend class StringM;
        friend class StringS1D;
        explicit StringSRef(const UTL_NO_ARGS &) : StringS(UTL_NO_ARGS())
        {
        }
    };

    class StringS1DRef : public StringS1D
    {
    public:
        // Constructors

        StringS1DRef(StringS1D &);
        StringS1DRef(StringS1DRef &);
        StringS1DRef(StringS1DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(StringS1DRef, StringS1D);
    protected:
        friend class StringS1D;
        friend class StringM1D;
        friend class StringS2D;
        explicit StringS1DRef(const UTL_NO_ARGS &) : StringS1D(UTL_NO_ARGS())
        {
        }
    };

    class StringS2DRef : public StringS2D
    {
    public:
        // Constructors

        StringS2DRef(StringS2D &);
        StringS2DRef(StringS2DRef &);
        StringS2DRef(StringS2DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(StringS2DRef, StringS2D);
    protected:
        friend class StringS2D;
        friend class StringM2D;
        friend class StringS3D;
        explicit StringS2DRef(const UTL_NO_ARGS &) : StringS2D(UTL_NO_ARGS())
        {
        }
    };

    class StringS3DRef : public StringS3D
    {
    public:
        // Constructors

        StringS3DRef(StringS3D &);
        StringS3DRef(StringS3DRef &);
        StringS3DRef(StringS3DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(StringS3DRef, StringS3D);
    protected:
        friend class StringS3D;
        friend class StringM3D;
        explicit StringS3DRef(const UTL_NO_ARGS &) : StringS3D(UTL_NO_ARGS())
        {
        }
    };

    class StringSLRef : public StringSL
    {
    public:
        // Constructors

        StringSLRef(StringSL &);
        StringSLRef(StringSLRef &);
        StringSLRef(StringSLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(StringSLRef, StringSL);
    protected:
        friend class StringSL;
        friend class StringML;
        explicit StringSLRef(const UTL_NO_ARGS &) : StringSL(UTL_NO_ARGS())
        {
        }
    };


    // END S

    // BEGIN M

    class StringMRef : public StringM
    {
    public:
        // Constructors

        StringMRef(StringM &);
        StringMRef(StringMRef &);
        StringMRef(StringMRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(StringMRef, StringM);
    protected:
        friend class StringM1D;
        explicit StringMRef(const UTL_NO_ARGS &) : StringM(UTL_NO_ARGS())
        {
        }
    };

    class StringM1DRef : public StringM1D
    {
    public:
        // Constructors

        StringM1DRef(StringM1D &);
        StringM1DRef(StringM1DRef &);
        StringM1DRef(StringM1DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(StringM1DRef, StringM1D);
    protected:
        friend class StringM1D;
        friend class StringM2D;
        explicit StringM1DRef(const UTL_NO_ARGS &) : StringM1D(UTL_NO_ARGS())
        {
        }
    };

    class StringM2DRef : public StringM2D
    {
    public:
        // Constructors

        StringM2DRef(StringM2D &);
        StringM2DRef(StringM2DRef &);
        StringM2DRef(StringM2DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(StringM2DRef, StringM2D);
    protected:
        friend class StringM2D;
        explicit StringM2DRef(const UTL_NO_ARGS &) : StringM2D(UTL_NO_ARGS())
        {
        }
    };

    class StringM3DRef : public StringM3D
    {
    public:
        // Constructors

        StringM3DRef(StringM3D &);
        StringM3DRef(StringM3DRef &);
        StringM3DRef(StringM3DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(StringM3DRef, StringM3D);
    protected:
        friend class StringM3D;
        explicit StringM3DRef(const UTL_NO_ARGS &) : StringM3D(UTL_NO_ARGS())
        {
        }
    };

    class StringMLRef : public StringML
    {
    public:
        // Constructors

        StringMLRef(StringML &);
        StringMLRef(StringMLRef &);
        StringMLRef(StringMLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(StringMLRef, StringML);
    protected:
        friend class StringML;
        explicit StringMLRef(const UTL_NO_ARGS &) : StringML(UTL_NO_ARGS())
        {
        }
    };
}

