#pragma once

#include "BasicEnumVars.h"


namespace UTL
{
    class BasicEnumSRef : public BasicEnumS
    {
    public:
        // Constructors
        BasicEnumSRef(const std::type_info &, BasicEnumS &);
        BasicEnumSRef(const std::type_info &, BasicEnumSRef &);
        BasicEnumSRef(BasicEnumSRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(BasicEnumSRef, BasicEnumS);
    protected:
        BasicEnumSRef(BasicEnumS &);
        BasicEnumSRef(BasicEnumSRef &);
        friend class BasicEnumM;
        friend class BasicEnumS1D;
        template<typename> friend class EnumSRef;
        static void Setup(BasicVar *, const std::type_info &, BasicEnumS &);
        static void Setup(BasicVar *, const std::type_info &, BasicEnumS const &);
        explicit BasicEnumSRef(const UTL_NO_ARGS &) : BasicEnumS(UTL_NO_ARGS())
        {
        }
    };

    class BasicEnumS1DRef : public BasicEnumS1D
    {
    public:
        // Constructors
        BasicEnumS1DRef(const std::type_info &, BasicEnumS1D &);
        BasicEnumS1DRef(const std::type_info &, BasicEnumS1DRef &);
        BasicEnumS1DRef(BasicEnumS1DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(BasicEnumS1DRef, BasicEnumS1D);
    protected:
        BasicEnumS1DRef(BasicEnumS1D &);
        BasicEnumS1DRef(BasicEnumS1DRef &);
        friend class BasicEnumS1D;
        friend class BasicEnumM1D;
        friend class BasicEnumS2D;
        template<typename> friend class EnumS1DRef;
        static void Setup(BasicVar *, const std::type_info &, BasicEnumS1D &);
        static void Setup(BasicVar *, const std::type_info &, BasicEnumS1D const &);
        explicit BasicEnumS1DRef(const UTL_NO_ARGS &) : BasicEnumS1D(UTL_NO_ARGS())
        {
        }
    };

    class BasicEnumS2DRef : public BasicEnumS2D
    {
    public:
        // Constructors
        BasicEnumS2DRef(const std::type_info &, BasicEnumS2D &);
        BasicEnumS2DRef(const std::type_info &, BasicEnumS2DRef &);
        BasicEnumS2DRef(BasicEnumS2DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(BasicEnumS2DRef, BasicEnumS2D);
    protected:
        BasicEnumS2DRef(BasicEnumS2D &);
        BasicEnumS2DRef(BasicEnumS2DRef &);
        friend class BasicEnumS2D;
        friend class BasicEnumM2D;
        friend class BasicEnumS3D;
        template<typename> friend class EnumS2DRef;
        static void Setup(BasicVar *, const std::type_info &, BasicEnumS2D &);
        static void Setup(BasicVar *, const std::type_info &, BasicEnumS2D const &);
        explicit BasicEnumS2DRef(const UTL_NO_ARGS &) : BasicEnumS2D(UTL_NO_ARGS())
        {
        }
    };

    class BasicEnumS3DRef : public BasicEnumS3D
    {
    public:
        // Constructors
        BasicEnumS3DRef(const std::type_info &, BasicEnumS3D &);
        BasicEnumS3DRef(const std::type_info &, BasicEnumS3DRef &);
        BasicEnumS3DRef(BasicEnumS3DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(BasicEnumS3DRef, BasicEnumS3D);
    protected:
        BasicEnumS3DRef(BasicEnumS3D &);
        BasicEnumS3DRef(BasicEnumS3DRef &);
        friend class BasicEnumS3D;
        friend class BasicEnumM3D;
        template<typename> friend class EnumS3DRef;
        static void Setup(BasicVar *, const std::type_info &, BasicEnumS3D &);
        static void Setup(BasicVar *, const std::type_info &, BasicEnumS3D const &);
        explicit BasicEnumS3DRef(const UTL_NO_ARGS &) : BasicEnumS3D(UTL_NO_ARGS())
        {
        }
    };

    class BasicEnumSLRef : public BasicEnumSL
    {
    public:
        // Constructors
        BasicEnumSLRef(const std::type_info &, BasicEnumSL &);
        BasicEnumSLRef(const std::type_info &, BasicEnumSLRef &);
        BasicEnumSLRef(BasicEnumSLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(BasicEnumSLRef, BasicEnumSL);
    protected:
        BasicEnumSLRef(BasicEnumSL &);
        BasicEnumSLRef(BasicEnumSLRef &);
        friend class BasicEnumSL;
        friend class BasicEnumML;
        template<typename> friend class EnumSLRef;
        static void Setup(BasicVar *, const std::type_info &, BasicEnumSL &);
        static void Setup(BasicVar *, const std::type_info &, BasicEnumSL const &);
        explicit BasicEnumSLRef(const UTL_NO_ARGS &) : BasicEnumSL(UTL_NO_ARGS())
        {
        }
    };


    // END S

    // BEGIN M

    class BasicEnumMRef : public BasicEnumM
    {
    public:
        // Constructors
        BasicEnumMRef(const std::type_info &, BasicEnumM &);
        BasicEnumMRef(const std::type_info &, BasicEnumMRef &);
        BasicEnumMRef(BasicEnumMRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(BasicEnumMRef, BasicEnumM);
    protected:
        BasicEnumMRef(BasicEnumM &);
        BasicEnumMRef(BasicEnumMRef &);
        friend class BasicEnumM1D;
        template<typename> friend class EnumMRef;
        static void Setup(BasicVar *, const std::type_info &, BasicEnumM &);
        static void Setup(BasicVar *, const std::type_info &, BasicEnumM const &);
        explicit BasicEnumMRef(const UTL_NO_ARGS &) : BasicEnumM(UTL_NO_ARGS())
        {
        }
    };

    class BasicEnumM1DRef : public BasicEnumM1D
    {
    public:
        // Constructors
        BasicEnumM1DRef(const std::type_info &, BasicEnumM1D &);
        BasicEnumM1DRef(const std::type_info &, BasicEnumM1DRef &);
        BasicEnumM1DRef(BasicEnumM1DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(BasicEnumM1DRef, BasicEnumM1D);
    protected:
        BasicEnumM1DRef(BasicEnumM1D &);
        BasicEnumM1DRef(BasicEnumM1DRef &);
        friend class BasicEnumM1D;
        friend class BasicEnumM2D;
        template<typename> friend class EnumM1DRef;
        static void Setup(BasicVar *, const std::type_info &, BasicEnumM1D &);
        static void Setup(BasicVar *, const std::type_info &, BasicEnumM1D const &);
        explicit BasicEnumM1DRef(const UTL_NO_ARGS &) : BasicEnumM1D(UTL_NO_ARGS())
        {
        }
    };

    class BasicEnumM2DRef : public BasicEnumM2D
    {
    public:
        // Constructors
        BasicEnumM2DRef(const std::type_info &, BasicEnumM2D &);
        BasicEnumM2DRef(const std::type_info &, BasicEnumM2DRef &);
        BasicEnumM2DRef(BasicEnumM2DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(BasicEnumM2DRef, BasicEnumM2D);
    protected:
        BasicEnumM2DRef(BasicEnumM2D &);
        BasicEnumM2DRef(BasicEnumM2DRef &);
        friend class BasicEnumM2D;
        template<typename> friend class EnumM2DRef;
        static void Setup(BasicVar *, const std::type_info &, BasicEnumM2D &);
        static void Setup(BasicVar *, const std::type_info &, BasicEnumM2D const &);
        explicit BasicEnumM2DRef(const UTL_NO_ARGS &) : BasicEnumM2D(UTL_NO_ARGS())
        {
        }
    };

    class BasicEnumM3DRef : public BasicEnumM3D
    {
    public:
        // Constructors
        BasicEnumM3DRef(const std::type_info &, BasicEnumM3D &);
        BasicEnumM3DRef(const std::type_info &, BasicEnumM3DRef &);
        BasicEnumM3DRef(BasicEnumM3DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(BasicEnumM3DRef, BasicEnumM3D);
    protected:
        BasicEnumM3DRef(BasicEnumM3D &);
        BasicEnumM3DRef(BasicEnumM3DRef &);
        friend class BasicEnumM3D;
        template<typename> friend class EnumM3DRef;
        static void Setup(BasicVar *, const std::type_info &, BasicEnumM3D &);
        static void Setup(BasicVar *, const std::type_info &, BasicEnumM3D const &);
        explicit BasicEnumM3DRef(const UTL_NO_ARGS &) : BasicEnumM3D(UTL_NO_ARGS())
        {
        }
    };

    class BasicEnumMLRef : public BasicEnumML
    {
    public:
        // Constructors
        BasicEnumMLRef(const std::type_info &, BasicEnumML &);
        BasicEnumMLRef(const std::type_info &, BasicEnumMLRef &);
        BasicEnumMLRef(BasicEnumMLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(BasicEnumMLRef, BasicEnumML);
    protected:
        BasicEnumMLRef(BasicEnumML &);
        BasicEnumMLRef(BasicEnumMLRef &);
        friend class BasicEnumML;
        template<typename> friend class EnumMLRef;
        static void Setup(BasicVar *, const std::type_info &, BasicEnumML &);
        static void Setup(BasicVar *, const std::type_info &, BasicEnumML const &);
        explicit BasicEnumMLRef(const UTL_NO_ARGS &) : BasicEnumML(UTL_NO_ARGS())
        {
        }
    };
}

