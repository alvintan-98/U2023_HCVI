#pragma once

#include "BasicEnumRefVars.h"


/** @file
@brief Defines @ref EnumRef "EnumRef" structured variables */
/** @defgroup EnumRef EnumRef
@{
@ingroup StructuredVariables
*/
namespace UTL
{
    template <typename EN>
    /** @brief Class for EnumSRef */
    class EnumSRef : public EnumS<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ EnumSRef(EnumS<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type EnumS<EN>.  }
          @endrow
          @startrow
             @cell{ EnumSRef(EnumSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumSRef(BasicEnumS&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumS.  }
          @endrow
          @startrow
             @cell{ EnumSRef(BasicEnumSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumSRef.  }
          @endrow
          @startrow
             @cell{ EnumSRef(EnumSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumSRef(const BasicEnumSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumSRef.  }
          @endrow
        @endtable
        */
        EnumSRef(EnumS<EN> &);
        /** See @ref EnumSRef() */
        EnumSRef(EnumSRef &);
        /** See @ref EnumSRef() */
        EnumSRef(BasicEnumS &);
        /** See @ref EnumSRef() */
        EnumSRef(BasicEnumSRef &);
        /** See @ref EnumSRef() */
        EnumSRef(EnumSRef const &);
        /** See @ref EnumSRef() */
        EnumSRef(BasicEnumSRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(EnumSRef<EN>, EnumS<EN>);
        /** @endcond */
    protected:
        friend class EnumM<EN>;
        friend class EnumS1D<EN>;
        explicit EnumSRef(const UTL_NO_ARGS &) : EnumS<EN>(UTL_NO_ARGS())
        {
        }
    };

    template <typename EN>
    /** @brief Class for EnumS1DRef */
    class EnumS1DRef : public EnumS1D<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ EnumS1DRef(EnumS1D<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type EnumS1D<EN>.  }
          @endrow
          @startrow
             @cell{ EnumS1DRef(EnumS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumS1DRef(BasicEnumS1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumS1D.  }
          @endrow
          @startrow
             @cell{ EnumS1DRef(BasicEnumS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumS1DRef.  }
          @endrow
          @startrow
             @cell{ EnumS1DRef(EnumS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumS1DRef(const BasicEnumS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumS1DRef.  }
          @endrow
        @endtable
        */
        EnumS1DRef(EnumS1D<EN> &);
        /** See @ref EnumS1DRef() */
        EnumS1DRef(EnumS1DRef &);
        /** See @ref EnumS1DRef() */
        EnumS1DRef(BasicEnumS1D &);
        /** See @ref EnumS1DRef() */
        EnumS1DRef(BasicEnumS1DRef &);
        /** See @ref EnumS1DRef() */
        EnumS1DRef(EnumS1DRef const &);
        /** See @ref EnumS1DRef() */
        EnumS1DRef(BasicEnumS1DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(EnumS1DRef<EN>, EnumS1D<EN>);
        /** @endcond */
    protected:
        friend class EnumS1D<EN>;
        friend class EnumM1D<EN>;
        friend class EnumS2D<EN>;
        explicit EnumS1DRef(const UTL_NO_ARGS &) : EnumS1D<EN>(UTL_NO_ARGS())
        {
        }
    };

    template <typename EN>
    /** @brief Class for EnumS2DRef */
    class EnumS2DRef : public EnumS2D<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ EnumS2DRef(EnumS2D<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type EnumS2D<EN>.  }
          @endrow
          @startrow
             @cell{ EnumS2DRef(EnumS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumS2DRef(BasicEnumS2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumS2D.  }
          @endrow
          @startrow
             @cell{ EnumS2DRef(BasicEnumS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumS2DRef.  }
          @endrow
          @startrow
             @cell{ EnumS2DRef(EnumS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumS2DRef(const BasicEnumS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumS2DRef.  }
          @endrow
        @endtable
        */
        EnumS2DRef(EnumS2D<EN> &);
        /** See @ref EnumS2DRef() */
        EnumS2DRef(EnumS2DRef &);
        /** See @ref EnumS2DRef() */
        EnumS2DRef(BasicEnumS2D &);
        /** See @ref EnumS2DRef() */
        EnumS2DRef(BasicEnumS2DRef &);
        /** See @ref EnumS2DRef() */
        EnumS2DRef(EnumS2DRef const &);
        /** See @ref EnumS2DRef() */
        EnumS2DRef(BasicEnumS2DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(EnumS2DRef<EN>, EnumS2D<EN>);
        /** @endcond */
    protected:
        friend class EnumS2D<EN>;
        friend class EnumM2D<EN>;
        friend class EnumS3D<EN>;
        explicit EnumS2DRef(const UTL_NO_ARGS &) : EnumS2D<EN>(UTL_NO_ARGS())
        {
        }
    };

    template <typename EN>
    /** @brief Class for EnumS3DRef */
    class EnumS3DRef : public EnumS3D<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ EnumS3DRef(EnumS3D<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type EnumS3D<EN>.  }
          @endrow
          @startrow
             @cell{ EnumS3DRef(EnumS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumS3DRef(BasicEnumS3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumS3D.  }
          @endrow
          @startrow
             @cell{ EnumS3DRef(BasicEnumS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumS3DRef.  }
          @endrow
          @startrow
             @cell{ EnumS3DRef(EnumS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumS3DRef(const BasicEnumS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumS3DRef.  }
          @endrow
        @endtable
        */
        EnumS3DRef(EnumS3D<EN> &);
        /** See @ref EnumS3DRef() */
        EnumS3DRef(EnumS3DRef &);
        /** See @ref EnumS3DRef() */
        EnumS3DRef(BasicEnumS3D &);
        /** See @ref EnumS3DRef() */
        EnumS3DRef(BasicEnumS3DRef &);
        /** See @ref EnumS3DRef() */
        EnumS3DRef(EnumS3DRef const &);
        /** See @ref EnumS3DRef() */
        EnumS3DRef(BasicEnumS3DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(EnumS3DRef<EN>, EnumS3D<EN>);
        /** @endcond */
    protected:
        friend class EnumS3D<EN>;
        friend class EnumM3D<EN>;
        explicit EnumS3DRef(const UTL_NO_ARGS &) : EnumS3D<EN>(UTL_NO_ARGS())
        {
        }
    };

    template <typename EN>
    /** @brief Class for EnumSLRef */
    class EnumSLRef : public EnumSL<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ EnumSLRef(EnumSL<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type EnumSL<EN>.  }
          @endrow
          @startrow
             @cell{ EnumSLRef(EnumSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumSLRef(BasicEnumSL&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumSL.  }
          @endrow
          @startrow
             @cell{ EnumSLRef(BasicEnumSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumSLRef.  }
          @endrow
          @startrow
             @cell{ EnumSLRef(EnumSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumSLRef(const BasicEnumSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumSLRef.  }
          @endrow
        @endtable
        */
        EnumSLRef(EnumSL<EN> &);
        /** See @ref EnumSLRef() */
        EnumSLRef(EnumSLRef &);
        /** See @ref EnumSLRef() */
        EnumSLRef(BasicEnumSL &);
        /** See @ref EnumSLRef() */
        EnumSLRef(BasicEnumSLRef &);
        /** See @ref EnumSLRef() */
        EnumSLRef(EnumSLRef const &);
        /** See @ref EnumSLRef() */
        EnumSLRef(BasicEnumSLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(EnumSLRef<EN>, EnumSL<EN>);
        /** @endcond */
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
    /** @brief Class for EnumMRef */
    class EnumMRef : public EnumM<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ EnumMRef(EnumM<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type EnumM<EN>.  }
          @endrow
          @startrow
             @cell{ EnumMRef(EnumMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumMRef(BasicEnumM&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumM.  }
          @endrow
          @startrow
             @cell{ EnumMRef(BasicEnumMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumMRef.  }
          @endrow
          @startrow
             @cell{ EnumMRef(EnumMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumMRef(const BasicEnumMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumMRef.  }
          @endrow
        @endtable
        */
        EnumMRef(EnumM<EN> &);
        /** See @ref EnumMRef() */
        EnumMRef(EnumMRef &);
        /** See @ref EnumMRef() */
        EnumMRef(BasicEnumM &);
        /** See @ref EnumMRef() */
        EnumMRef(BasicEnumMRef &);
        /** See @ref EnumMRef() */
        EnumMRef(EnumMRef const &);
        /** See @ref EnumMRef() */
        EnumMRef(BasicEnumMRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(EnumMRef<EN>, EnumM<EN>);
        /** @endcond */
    protected:
        friend class EnumM1D<EN>;
        explicit EnumMRef(const UTL_NO_ARGS &) : EnumM<EN>(UTL_NO_ARGS())
        {
        }
    };

    template <typename EN>
    /** @brief Class for EnumM1DRef */
    class EnumM1DRef : public EnumM1D<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ EnumM1DRef(EnumM1D<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type EnumM1D<EN>.  }
          @endrow
          @startrow
             @cell{ EnumM1DRef(EnumM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumM1DRef(BasicEnumM1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumM1D.  }
          @endrow
          @startrow
             @cell{ EnumM1DRef(BasicEnumM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumM1DRef.  }
          @endrow
          @startrow
             @cell{ EnumM1DRef(EnumM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumM1DRef(const BasicEnumM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumM1DRef.  }
          @endrow
        @endtable
        */
        EnumM1DRef(EnumM1D<EN> &);
        /** See @ref EnumM1DRef() */
        EnumM1DRef(EnumM1DRef &);
        /** See @ref EnumM1DRef() */
        EnumM1DRef(BasicEnumM1D &);
        /** See @ref EnumM1DRef() */
        EnumM1DRef(BasicEnumM1DRef &);
        /** See @ref EnumM1DRef() */
        EnumM1DRef(EnumM1DRef const &);
        /** See @ref EnumM1DRef() */
        EnumM1DRef(BasicEnumM1DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(EnumM1DRef<EN>, EnumM1D<EN>);
        /** @endcond */
    protected:
        friend class EnumM2D<EN>;
        explicit EnumM1DRef(const UTL_NO_ARGS &) : EnumM1D<EN>(UTL_NO_ARGS())
        {
        }
    };

    template <typename EN>
    /** @brief Class for EnumM2DRef */
    class EnumM2DRef : public EnumM2D<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ EnumM2DRef(EnumM2D<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type EnumM2D<EN>.  }
          @endrow
          @startrow
             @cell{ EnumM2DRef(EnumM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumM2DRef(BasicEnumM2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumM2D.  }
          @endrow
          @startrow
             @cell{ EnumM2DRef(BasicEnumM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumM2DRef.  }
          @endrow
          @startrow
             @cell{ EnumM2DRef(EnumM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumM2DRef(const BasicEnumM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumM2DRef.  }
          @endrow
        @endtable
        */
        EnumM2DRef(EnumM2D<EN> &);
        /** See @ref EnumM2DRef() */
        EnumM2DRef(EnumM2DRef &);
        /** See @ref EnumM2DRef() */
        EnumM2DRef(BasicEnumM2D &);
        /** See @ref EnumM2DRef() */
        EnumM2DRef(BasicEnumM2DRef &);
        /** See @ref EnumM2DRef() */
        EnumM2DRef(EnumM2DRef const &);
        /** See @ref EnumM2DRef() */
        EnumM2DRef(BasicEnumM2DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(EnumM2DRef<EN>, EnumM2D<EN>);
        /** @endcond */
    protected:
        explicit EnumM2DRef(const UTL_NO_ARGS &) : EnumM2D<EN>(UTL_NO_ARGS())
        {
        }
    };

    template <typename EN>
    /** @brief Class for EnumM3DRef */
    class EnumM3DRef : public EnumM3D<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ EnumM3DRef(EnumM3D<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type EnumM3D<EN>.  }
          @endrow
          @startrow
             @cell{ EnumM3DRef(EnumM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumM3DRef(BasicEnumM3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumM3D.  }
          @endrow
          @startrow
             @cell{ EnumM3DRef(BasicEnumM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumM3DRef.  }
          @endrow
          @startrow
             @cell{ EnumM3DRef(EnumM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumM3DRef(const BasicEnumM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumM3DRef.  }
          @endrow
        @endtable
        */
        EnumM3DRef(EnumM3D<EN> &);
        /** See @ref EnumM3DRef() */
        EnumM3DRef(EnumM3DRef &);
        /** See @ref EnumM3DRef() */
        EnumM3DRef(BasicEnumM3D &);
        /** See @ref EnumM3DRef() */
        EnumM3DRef(BasicEnumM3DRef &);
        /** See @ref EnumM3DRef() */
        EnumM3DRef(EnumM3DRef const &);
        /** See @ref EnumM3DRef() */
        EnumM3DRef(BasicEnumM3DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(EnumM3DRef<EN>, EnumM3D<EN>);
        /** @endcond */
    protected:
        explicit EnumM3DRef(const UTL_NO_ARGS &) : EnumM3D<EN>(UTL_NO_ARGS())
        {
        }
    };

    template <typename EN>
    /** @brief Class for EnumMLRef */
    class EnumMLRef : public EnumML<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ EnumMLRef(EnumML<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type EnumML<EN>.  }
          @endrow
          @startrow
             @cell{ EnumMLRef(EnumMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumMLRef(BasicEnumMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumMLRef.  }
          @endrow
          @startrow
             @cell{ EnumMLRef(BasicEnumMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumMLRef.  }
          @endrow
          @startrow
             @cell{ EnumMLRef(EnumMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ EnumMLRef(const BasicEnumMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BasicEnumMLRef.  }
          @endrow
        @endtable
        */
        EnumMLRef(EnumML<EN> &);
        /** See @ref EnumMLRef() */
        EnumMLRef(EnumMLRef &);
        /** See @ref EnumMLRef() */
        EnumMLRef(BasicEnumML &);
        /** See @ref EnumMLRef() */
        EnumMLRef(BasicEnumMLRef &);
        /** See @ref EnumMLRef() */
        EnumMLRef(EnumMLRef const &);
        /** See @ref EnumMLRef() */
        EnumMLRef(BasicEnumMLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(EnumMLRef<EN>, EnumML<EN>);
        /** @endcond */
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

/** @} */

