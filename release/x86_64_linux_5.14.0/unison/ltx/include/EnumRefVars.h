#pragma once

#include "BasicEnumRefVars.h"




namespace UTL
{
    template <typename EN>
    class EnumSRef : public EnumS<EN>
    {
    public:
        // Constructors

        EnumSRef(EnumS<EN> &);
        EnumSRef(EnumSRef &);
        EnumSRef(BasicEnumS &);
        EnumSRef(BasicEnumSRef &);
        EnumSRef(EnumSRef const &);
        EnumSRef(BasicEnumSRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(EnumSRef<EN>, EnumS<EN>);
    protected:
        friend class EnumM<EN>;
        friend class EnumS1D<EN>;
        explicit EnumSRef(const UTL_NO_ARGS &) : EnumS<EN>(UTL_NO_ARGS())
        {
        }
    };

    template <typename EN>
    class EnumS1DRef : public EnumS1D<EN>
    {
    public:
        // Constructors

        EnumS1DRef(EnumS1D<EN> &);
        EnumS1DRef(EnumS1DRef &);
        EnumS1DRef(BasicEnumS1D &);
        EnumS1DRef(BasicEnumS1DRef &);
        EnumS1DRef(EnumS1DRef const &);
        EnumS1DRef(BasicEnumS1DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(EnumS1DRef<EN>, EnumS1D<EN>);
    protected:
        friend class EnumS1D<EN>;
        friend class EnumM1D<EN>;
        friend class EnumS2D<EN>;
        explicit EnumS1DRef(const UTL_NO_ARGS &) : EnumS1D<EN>(UTL_NO_ARGS())
        {
        }
    };

    template <typename EN>
    class EnumS2DRef : public EnumS2D<EN>
    {
    public:
        // Constructors

        EnumS2DRef(EnumS2D<EN> &);
        EnumS2DRef(EnumS2DRef &);
        EnumS2DRef(BasicEnumS2D &);
        EnumS2DRef(BasicEnumS2DRef &);
        EnumS2DRef(EnumS2DRef const &);
        EnumS2DRef(BasicEnumS2DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(EnumS2DRef<EN>, EnumS2D<EN>);
    protected:
        friend class EnumS2D<EN>;
        friend class EnumM2D<EN>;
        friend class EnumS3D<EN>;
        explicit EnumS2DRef(const UTL_NO_ARGS &) : EnumS2D<EN>(UTL_NO_ARGS())
        {
        }
    };

    template <typename EN>
    class EnumS3DRef : public EnumS3D<EN>
    {
    public:
        // Constructors

        EnumS3DRef(EnumS3D<EN> &);
        EnumS3DRef(EnumS3DRef &);
        EnumS3DRef(BasicEnumS3D &);
        EnumS3DRef(BasicEnumS3DRef &);
        EnumS3DRef(EnumS3DRef const &);
        EnumS3DRef(BasicEnumS3DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(EnumS3DRef<EN>, EnumS3D<EN>);
    protected:
        friend class EnumS3D<EN>;
        friend class EnumM3D<EN>;
        explicit EnumS3DRef(const UTL_NO_ARGS &) : EnumS3D<EN>(UTL_NO_ARGS())
        {
        }
    };

    template <typename EN>
    class EnumSLRef : public EnumSL<EN>
    {
    public:
        // Constructors

        EnumSLRef(EnumSL<EN> &);
        EnumSLRef(EnumSLRef &);
        EnumSLRef(BasicEnumSL &);
        EnumSLRef(BasicEnumSLRef &);
        EnumSLRef(EnumSLRef const &);
        EnumSLRef(BasicEnumSLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(EnumSLRef<EN>, EnumSL<EN>);
    protected:
        friend class EnumSL<EN>;
        friend class EnumML<EN>;
        explicit EnumSLRef(const UTL_NO_ARGS &) : EnumSL<EN>(UTL_NO_ARGS())
        {
        }
    };


    // END S

    // BEGIN M

    template <typename EN>
    class EnumMRef : public EnumM<EN>
    {
    public:
        // Constructors

        EnumMRef(EnumM<EN> &);
        EnumMRef(EnumMRef &);
        EnumMRef(BasicEnumM &);
        EnumMRef(BasicEnumMRef &);
        EnumMRef(EnumMRef const &);
        EnumMRef(BasicEnumMRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(EnumMRef<EN>, EnumM<EN>);
    protected:
        friend class EnumM1D<EN>;
        explicit EnumMRef(const UTL_NO_ARGS &) : EnumM<EN>(UTL_NO_ARGS())
        {
        }
    };

    template <typename EN>
    class EnumM1DRef : public EnumM1D<EN>
    {
    public:
        // Constructors

        EnumM1DRef(EnumM1D<EN> &);
        EnumM1DRef(EnumM1DRef &);
        EnumM1DRef(BasicEnumM1D &);
        EnumM1DRef(BasicEnumM1DRef &);
        EnumM1DRef(EnumM1DRef const &);
        EnumM1DRef(BasicEnumM1DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(EnumM1DRef<EN>, EnumM1D<EN>);
    protected:
        friend class EnumM2D<EN>;
        explicit EnumM1DRef(const UTL_NO_ARGS &) : EnumM1D<EN>(UTL_NO_ARGS())
        {
        }
    };

    template <typename EN>
    class EnumM2DRef : public EnumM2D<EN>
    {
    public:
        // Constructors

        EnumM2DRef(EnumM2D<EN> &);
        EnumM2DRef(EnumM2DRef &);
        EnumM2DRef(BasicEnumM2D &);
        EnumM2DRef(BasicEnumM2DRef &);
        EnumM2DRef(EnumM2DRef const &);
        EnumM2DRef(BasicEnumM2DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(EnumM2DRef<EN>, EnumM2D<EN>);
    protected:
        explicit EnumM2DRef(const UTL_NO_ARGS &) : EnumM2D<EN>(UTL_NO_ARGS())
        {
        }
    };

    template <typename EN>
    class EnumM3DRef : public EnumM3D<EN>
    {
    public:
        // Constructors

        EnumM3DRef(EnumM3D<EN> &);
        EnumM3DRef(EnumM3DRef &);
        EnumM3DRef(BasicEnumM3D &);
        EnumM3DRef(BasicEnumM3DRef &);
        EnumM3DRef(EnumM3DRef const &);
        EnumM3DRef(BasicEnumM3DRef const &);
    public:
        SV_REF_INHERIT_ASSIGN(EnumM3DRef<EN>, EnumM3D<EN>);
    protected:
        explicit EnumM3DRef(const UTL_NO_ARGS &) : EnumM3D<EN>(UTL_NO_ARGS())
        {
        }
    };

    template <typename EN>
    class EnumMLRef : public EnumML<EN>
    {
    public:
        // Constructors

        EnumMLRef(EnumML<EN> &);
        EnumMLRef(EnumMLRef &);
        EnumMLRef(BasicEnumML &);
        EnumMLRef(BasicEnumMLRef &);
        EnumMLRef(EnumMLRef const &);
        EnumMLRef(BasicEnumMLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(EnumMLRef<EN>, EnumML<EN>);
    protected:
        friend class EnumML<EN>;
        explicit EnumMLRef(const UTL_NO_ARGS &) : BasicEnumMLRef(UTL_NO_ARGS()),EnumML<EN>(UTL_NO_ARGS())
        {
        }
    };

    template <typename EN> inline EnumMRef<EN>::EnumMRef(EnumM<EN> & ot)                    : EnumM<EN>(UTL_NO_ARGS()) { BasicEnumMRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumMRef<EN>::EnumMRef(EnumMRef & ot)                     : EnumM<EN>(UTL_NO_ARGS()) { BasicEnumMRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumMRef<EN>::EnumMRef(EnumMRef const & ot)               : EnumM<EN>(UTL_NO_ARGS()) { BasicEnumMRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumMRef<EN>::EnumMRef(BasicEnumM & ot)                   : EnumM<EN>(UTL_NO_ARGS()) { BasicEnumMRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumMRef<EN>::EnumMRef(BasicEnumMRef & ot)                : EnumM<EN>(UTL_NO_ARGS()) { BasicEnumMRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumMRef<EN>::EnumMRef(BasicEnumMRef const & ot)          : EnumM<EN>(UTL_NO_ARGS()) { BasicEnumMRef::Setup(this, typeid(EN), ot); }

    template <typename EN> inline EnumM1DRef<EN>::EnumM1DRef(EnumM1D<EN> & ot)              : EnumM1D<EN>(UTL_NO_ARGS()) { BasicEnumM1DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumM1DRef<EN>::EnumM1DRef(EnumM1DRef & ot)               : EnumM1D<EN>(UTL_NO_ARGS()) { BasicEnumM1DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumM1DRef<EN>::EnumM1DRef(EnumM1DRef const & ot)         : EnumM1D<EN>(UTL_NO_ARGS()) { BasicEnumM1DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumM1DRef<EN>::EnumM1DRef(BasicEnumM1D & ot)             : EnumM1D<EN>(UTL_NO_ARGS()) { BasicEnumM1DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumM1DRef<EN>::EnumM1DRef(BasicEnumM1DRef & ot)          : EnumM1D<EN>(UTL_NO_ARGS()) { BasicEnumM1DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumM1DRef<EN>::EnumM1DRef(BasicEnumM1DRef const & ot)    : EnumM1D<EN>(UTL_NO_ARGS()) { BasicEnumM1DRef::Setup(this, typeid(EN), ot); }

    template <typename EN> inline EnumM2DRef<EN>::EnumM2DRef(EnumM2D<EN> & ot)              : EnumM2D<EN>(UTL_NO_ARGS()) { BasicEnumM2DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumM2DRef<EN>::EnumM2DRef(EnumM2DRef & ot)               : EnumM2D<EN>(UTL_NO_ARGS()) { BasicEnumM2DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumM2DRef<EN>::EnumM2DRef(EnumM2DRef const & ot)         : EnumM2D<EN>(UTL_NO_ARGS()) { BasicEnumM2DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumM2DRef<EN>::EnumM2DRef(BasicEnumM2D & ot)             : EnumM2D<EN>(UTL_NO_ARGS()) { BasicEnumM2DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumM2DRef<EN>::EnumM2DRef(BasicEnumM2DRef & ot)          : EnumM2D<EN>(UTL_NO_ARGS()) { BasicEnumM2DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumM2DRef<EN>::EnumM2DRef(BasicEnumM2DRef const & ot)    : EnumM2D<EN>(UTL_NO_ARGS()) { BasicEnumM2DRef::Setup(this, typeid(EN), ot); }

    template <typename EN> inline EnumM3DRef<EN>::EnumM3DRef(EnumM3D<EN> & ot)              : EnumM3D<EN>(UTL_NO_ARGS()) { BasicEnumM3DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumM3DRef<EN>::EnumM3DRef(EnumM3DRef & ot)               : EnumM3D<EN>(UTL_NO_ARGS()) { BasicEnumM3DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumM3DRef<EN>::EnumM3DRef(EnumM3DRef const & ot)         : EnumM3D<EN>(UTL_NO_ARGS()) { BasicEnumM3DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumM3DRef<EN>::EnumM3DRef(BasicEnumM3D & ot)             : EnumM3D<EN>(UTL_NO_ARGS()) { BasicEnumM3DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumM3DRef<EN>::EnumM3DRef(BasicEnumM3DRef & ot)          : EnumM3D<EN>(UTL_NO_ARGS()) { BasicEnumM3DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumM3DRef<EN>::EnumM3DRef(BasicEnumM3DRef const & ot)    : EnumM3D<EN>(UTL_NO_ARGS()) { BasicEnumM3DRef::Setup(this, typeid(EN), ot); }

    template <typename EN> inline EnumMLRef<EN>::EnumMLRef(EnumML<EN> & ot)                 : EnumML<EN>(UTL_NO_ARGS()) { BasicEnumMLRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumMLRef<EN>::EnumMLRef(EnumMLRef & ot)                  : EnumML<EN>(UTL_NO_ARGS()) { BasicEnumMLRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumMLRef<EN>::EnumMLRef(EnumMLRef const & ot)            : EnumML<EN>(UTL_NO_ARGS()) { BasicEnumMLRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumMLRef<EN>::EnumMLRef(BasicEnumML & ot)                : EnumML<EN>(UTL_NO_ARGS()) { BasicEnumMLRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumMLRef<EN>::EnumMLRef(BasicEnumMLRef & ot)             : EnumML<EN>(UTL_NO_ARGS()) { BasicEnumMLRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumMLRef<EN>::EnumMLRef(BasicEnumMLRef const & ot)       : EnumML<EN>(UTL_NO_ARGS()) { BasicEnumMLRef::Setup(this, typeid(EN), ot); }

    template <typename EN> inline EnumSRef<EN>::EnumSRef(EnumS<EN> & ot)                    : EnumS<EN>(UTL_NO_ARGS()) { BasicEnumSRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumSRef<EN>::EnumSRef(EnumSRef & ot)                     : EnumS<EN>(UTL_NO_ARGS()) { BasicEnumSRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumSRef<EN>::EnumSRef(EnumSRef const & ot)               : EnumS<EN>(UTL_NO_ARGS()) { BasicEnumSRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumSRef<EN>::EnumSRef(BasicEnumS & ot)                   : EnumS<EN>(UTL_NO_ARGS()) { BasicEnumSRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumSRef<EN>::EnumSRef(BasicEnumSRef & ot)                : EnumS<EN>(UTL_NO_ARGS()) { BasicEnumSRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumSRef<EN>::EnumSRef(BasicEnumSRef const & ot)          : EnumS<EN>(UTL_NO_ARGS()) { BasicEnumSRef::Setup(this, typeid(EN), ot); }

    template <typename EN> inline EnumS1DRef<EN>::EnumS1DRef(EnumS1D<EN> & ot)              : EnumS1D<EN>(UTL_NO_ARGS()) { BasicEnumS1DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumS1DRef<EN>::EnumS1DRef(EnumS1DRef & ot)               : EnumS1D<EN>(UTL_NO_ARGS()) { BasicEnumS1DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumS1DRef<EN>::EnumS1DRef(EnumS1DRef const & ot)         : EnumS1D<EN>(UTL_NO_ARGS()) { BasicEnumS1DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumS1DRef<EN>::EnumS1DRef(BasicEnumS1D & ot)             : EnumS1D<EN>(UTL_NO_ARGS()) { BasicEnumS1DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumS1DRef<EN>::EnumS1DRef(BasicEnumS1DRef & ot)          : EnumS1D<EN>(UTL_NO_ARGS()) { BasicEnumS1DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumS1DRef<EN>::EnumS1DRef(BasicEnumS1DRef const & ot)    : EnumS1D<EN>(UTL_NO_ARGS()) { BasicEnumS1DRef::Setup(this, typeid(EN), ot); }

    template <typename EN> inline EnumS2DRef<EN>::EnumS2DRef(EnumS2D<EN> & ot)              : EnumS2D<EN>(UTL_NO_ARGS()) { BasicEnumS2DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumS2DRef<EN>::EnumS2DRef(EnumS2DRef & ot)               : EnumS2D<EN>(UTL_NO_ARGS()) { BasicEnumS2DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumS2DRef<EN>::EnumS2DRef(EnumS2DRef const & ot)         : EnumS2D<EN>(UTL_NO_ARGS()) { BasicEnumS2DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumS2DRef<EN>::EnumS2DRef(BasicEnumS2D & ot)             : EnumS2D<EN>(UTL_NO_ARGS()) { BasicEnumS2DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumS2DRef<EN>::EnumS2DRef(BasicEnumS2DRef & ot)          : EnumS2D<EN>(UTL_NO_ARGS()) { BasicEnumS2DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumS2DRef<EN>::EnumS2DRef(BasicEnumS2DRef const & ot)    : EnumS2D<EN>(UTL_NO_ARGS()) { BasicEnumS2DRef::Setup(this, typeid(EN), ot); }

    template <typename EN> inline EnumS3DRef<EN>::EnumS3DRef(EnumS3D<EN> & ot)              : EnumS3D<EN>(UTL_NO_ARGS()) { BasicEnumS3DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumS3DRef<EN>::EnumS3DRef(EnumS3DRef & ot)               : EnumS3D<EN>(UTL_NO_ARGS()) { BasicEnumS3DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumS3DRef<EN>::EnumS3DRef(EnumS3DRef const & ot)         : EnumS3D<EN>(UTL_NO_ARGS()) { BasicEnumS3DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumS3DRef<EN>::EnumS3DRef(BasicEnumS3D & ot)             : EnumS3D<EN>(UTL_NO_ARGS()) { BasicEnumS3DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumS3DRef<EN>::EnumS3DRef(BasicEnumS3DRef & ot)          : EnumS3D<EN>(UTL_NO_ARGS()) { BasicEnumS3DRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumS3DRef<EN>::EnumS3DRef(BasicEnumS3DRef const & ot)    : EnumS3D<EN>(UTL_NO_ARGS()) { BasicEnumS3DRef::Setup(this, typeid(EN), ot); }

    template <typename EN> inline EnumSLRef<EN>::EnumSLRef(EnumSL<EN> & ot)                 : EnumSL<EN>(UTL_NO_ARGS()) { BasicEnumSLRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumSLRef<EN>::EnumSLRef(EnumSLRef & ot)                  : EnumSL<EN>(UTL_NO_ARGS()) { BasicEnumSLRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumSLRef<EN>::EnumSLRef(EnumSLRef const & ot)            : EnumSL<EN>(UTL_NO_ARGS()) { BasicEnumSLRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumSLRef<EN>::EnumSLRef(BasicEnumSL & ot)                : EnumSL<EN>(UTL_NO_ARGS()) { BasicEnumSLRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumSLRef<EN>::EnumSLRef(BasicEnumSLRef & ot)             : EnumSL<EN>(UTL_NO_ARGS()) { BasicEnumSLRef::Setup(this, typeid(EN), ot); }
    template <typename EN> inline EnumSLRef<EN>::EnumSLRef(BasicEnumSLRef const & ot)       : EnumSL<EN>(UTL_NO_ARGS()) { BasicEnumSLRef::Setup(this, typeid(EN), ot); }

}


