#pragma once

#include "FloatVars.h"


/** @file
@brief Defines @ref FloatRef "FloatRef" structured variables */
/** @defgroup FloatRef FloatRef
@{
@ingroup StructuredVariables
*/
namespace UTL
{
    /** @brief Class for FloatSRef */
    class FloatSRef : public FloatS
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ FloatSRef(FloatS&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type FloatS.  }
          @endrow
          @startrow
             @cell{ FloatSRef(FloatSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ FloatSRef(const FloatSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        FloatSRef(FloatS &);
        /** See @ref FloatSRef() */
        FloatSRef(FloatSRef &);
        /** See @ref FloatSRef() */
        FloatSRef(FloatSRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(FloatSRef, FloatS);
        /** @endcond */
    protected:
        friend class FloatM;
        friend class FloatS1D;
        explicit FloatSRef(const UTL_NO_ARGS &) : FloatS(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for FloatS1DRef */
    class FloatS1DRef : public FloatS1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ FloatS1DRef(FloatS1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type FloatS1D.  }
          @endrow
          @startrow
             @cell{ FloatS1DRef(FloatS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ FloatS1DRef(const FloatS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        FloatS1DRef(FloatS1D &);
        /** See @ref FloatS1DRef() */
        FloatS1DRef(FloatS1DRef &);
        /** See @ref FloatS1DRef() */
        FloatS1DRef(FloatS1DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(FloatS1DRef, FloatS1D);
        /** @endcond */
    protected:
        friend class FloatS1D;
        friend class FloatM1D;
        friend class FloatS2D;
        explicit FloatS1DRef(const UTL_NO_ARGS &) : FloatS1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for FloatS2DRef */
    class FloatS2DRef : public FloatS2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ FloatS2DRef(FloatS2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type FloatS2D.  }
          @endrow
          @startrow
             @cell{ FloatS2DRef(FloatS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ FloatS2DRef(const FloatS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        FloatS2DRef(FloatS2D &);
        /** See @ref FloatS2DRef() */
        FloatS2DRef(FloatS2DRef &);
        /** See @ref FloatS2DRef() */
        FloatS2DRef(FloatS2DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(FloatS2DRef, FloatS2D);
        /** @endcond */
    protected:
        friend class FloatS2D;
        friend class FloatM2D;
        friend class FloatS3D;
        explicit FloatS2DRef(const UTL_NO_ARGS &) : FloatS2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for FloatS3DRef */
    class FloatS3DRef : public FloatS3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ FloatS3DRef(FloatS3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type FloatS3D.  }
          @endrow
          @startrow
             @cell{ FloatS3DRef(FloatS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ FloatS3DRef(const FloatS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        FloatS3DRef(FloatS3D &);
        /** See @ref FloatS3DRef() */
        FloatS3DRef(FloatS3DRef &);
        /** See @ref FloatS3DRef() */
        FloatS3DRef(FloatS3DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(FloatS3DRef, FloatS3D);
        /** @endcond */
    protected:
        friend class FloatS3D;
        friend class FloatM3D;
        explicit FloatS3DRef(const UTL_NO_ARGS &) : FloatS3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for FloatSLRef */
    class FloatSLRef : public FloatSL
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ FloatSLRef(FloatSL&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type FloatSL.  }
          @endrow
          @startrow
             @cell{ FloatSLRef(FloatSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ FloatSLRef(const FloatSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        FloatSLRef(FloatSL &);
        /** See @ref FloatSLRef() */
        FloatSLRef(FloatSLRef &);
        /** See @ref FloatSLRef() */
        FloatSLRef(FloatSLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(FloatSLRef, FloatSL);
        /** @endcond */
    protected:
        friend class FloatSL;
        friend class FloatML;
        explicit FloatSLRef(const UTL_NO_ARGS &) : FloatSL(UTL_NO_ARGS())
        {
        }
    };


    // END S

    // BEGIN M

    /** @brief Class for FloatMRef */
    class FloatMRef : public FloatM
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ FloatMRef(FloatM&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type FloatM.  }
          @endrow
          @startrow
             @cell{ FloatMRef(FloatMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ FloatMRef(const FloatMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        FloatMRef(FloatM &);
        /** See @ref FloatMRef() */
        FloatMRef(FloatMRef &);
        /** See @ref FloatMRef() */
        FloatMRef(FloatMRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(FloatMRef, FloatM);
        /** @endcond */
    protected:
        friend class FloatM1D;
        explicit FloatMRef(const UTL_NO_ARGS &) : FloatM(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for FloatM1DRef */
    class FloatM1DRef : public FloatM1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ FloatM1DRef(FloatM1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type FloatM1D.  }
          @endrow
          @startrow
             @cell{ FloatM1DRef(FloatM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ FloatM1DRef(const FloatM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        FloatM1DRef(FloatM1D &);
        /** See @ref FloatM1DRef() */
        FloatM1DRef(FloatM1DRef &);
        /** See @ref FloatM1DRef() */
        FloatM1DRef(FloatM1DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(FloatM1DRef, FloatM1D);
        /** @endcond */
    protected:
        friend class FloatM1D;
        friend class FloatM2D;
        explicit FloatM1DRef(const UTL_NO_ARGS &) : FloatM1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for FloatM2DRef */
    class FloatM2DRef : public FloatM2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ FloatM2DRef(FloatM2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type FloatM2D.  }
          @endrow
          @startrow
             @cell{ FloatM2DRef(FloatM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ FloatM2DRef(const FloatM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        FloatM2DRef(FloatM2D &);
        /** See @ref FloatM2DRef() */
        FloatM2DRef(FloatM2DRef &);
        /** See @ref FloatM2DRef() */
        FloatM2DRef(FloatM2DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(FloatM2DRef, FloatM2D);
        /** @endcond */
    protected:
        friend class FloatM2D;
        explicit FloatM2DRef(const UTL_NO_ARGS &) : FloatM2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for FloatM3DRef */
    class FloatM3DRef : public FloatM3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ FloatM3DRef(FloatM3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type FloatM3D.  }
          @endrow
          @startrow
             @cell{ FloatM3DRef(FloatM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ FloatM3DRef(const FloatM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        FloatM3DRef(FloatM3D &);
        /** See @ref FloatM3DRef() */
        FloatM3DRef(FloatM3DRef &);
        /** See @ref FloatM3DRef() */
        FloatM3DRef(FloatM3DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(FloatM3DRef, FloatM3D);
        /** @endcond */
    protected:
        friend class FloatM3D;
        explicit FloatM3DRef(const UTL_NO_ARGS &) : FloatM3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for FloatMLRef */
    class FloatMLRef : public FloatML
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ FloatMLRef(FloatML&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type FloatML.  }
          @endrow
          @startrow
             @cell{ FloatMLRef(FloatMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ FloatMLRef(const FloatMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        FloatMLRef(FloatML &);
        /** See @ref FloatMLRef() */
        FloatMLRef(FloatMLRef &);
        /** See @ref FloatMLRef() */
        FloatMLRef(FloatMLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(FloatMLRef, FloatML);
        /** @endcond */
    protected:
        friend class FloatML;
        explicit FloatMLRef(const UTL_NO_ARGS &) : FloatML(UTL_NO_ARGS())
        {
        }
    };
}

/** @} */
