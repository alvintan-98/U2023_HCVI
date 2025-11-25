#pragma once

#include "IntVars.h"

/** @file
@brief Defines @ref IntRef "IntRef" structured variables */
/** @defgroup IntRef IntRef
@{
@ingroup StructuredVariables
*/
namespace UTL
{
    /** @brief Class for IntSRef */
    class IntSRef : public IntS
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ IntSRef(IntS&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type IntS.  }
          @endrow
          @startrow
             @cell{ IntSRef(IntSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ IntSRef(const IntSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        IntSRef(IntS &);
        /** See @ref IntSRef() */
        IntSRef(IntSRef &);
        /** See @ref IntSRef() */
        IntSRef(IntSRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(IntSRef, IntS);
        /** @endcond */
    protected:
        friend class IntM;
        friend class IntS1D;
        explicit IntSRef(const UTL_NO_ARGS &) : IntS(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for IntS1DRef */
    class IntS1DRef : public IntS1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ IntS1DRef(IntS1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type IntS1D.  }
          @endrow
          @startrow
             @cell{ IntS1DRef(IntS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ IntS1DRef(const IntS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        IntS1DRef(IntS1D &);
        /** See @ref IntS1DRef() */
        IntS1DRef(IntS1DRef &);
        /** See @ref IntS1DRef() */
        IntS1DRef(IntS1DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(IntS1DRef, IntS1D);
        /** @endcond */
    protected:
        friend class IntS1D;
        friend class IntM1D;
        friend class IntS2D;
        explicit IntS1DRef(const UTL_NO_ARGS &) : IntS1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for IntS2DRef */
    class IntS2DRef : public IntS2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ IntS2DRef(IntS2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type IntS2D.  }
          @endrow
          @startrow
             @cell{ IntS2DRef(IntS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ IntS2DRef(const IntS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        IntS2DRef(IntS2D &);
        /** See @ref IntS2DRef() */
        IntS2DRef(IntS2DRef &);
        /** See @ref IntS2DRef() */
        IntS2DRef(IntS2DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(IntS2DRef, IntS2D);
        /** @endcond */
    protected:
        friend class IntS2D;
        friend class IntM2D;
        friend class IntS3D;
        explicit IntS2DRef(const UTL_NO_ARGS &) : IntS2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for IntS3DRef */
    class IntS3DRef : public IntS3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ IntS3DRef(IntS3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type IntS3D.  }
          @endrow
          @startrow
             @cell{ IntS3DRef(IntS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ IntS3DRef(const IntS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        IntS3DRef(IntS3D &);
        /** See @ref IntS3DRef() */
        IntS3DRef(IntS3DRef &);
        /** See @ref IntS3DRef() */
        IntS3DRef(IntS3DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(IntS3DRef, IntS3D);
        /** @endcond */
    protected:
        friend class IntS3D;
        friend class IntM3D;
        explicit IntS3DRef(const UTL_NO_ARGS &) : IntS3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for IntSLRef */
    class IntSLRef : public IntSL
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ IntSLRef(IntSL&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type IntSL.  }
          @endrow
          @startrow
             @cell{ IntSLRef(IntS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ IntSLRef(const IntS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        IntSLRef(IntSL &);
        /** See @ref IntSLRef() */
        IntSLRef(IntSLRef &);
        /** See @ref IntSLRef() */
        IntSLRef(IntSLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(IntSLRef, IntSL);
        /** @endcond */
    protected:
        friend class IntSL;
        friend class IntML;
        explicit IntSLRef(const UTL_NO_ARGS &) : IntSL(UTL_NO_ARGS())
        {
        }
    };


    // END S

    // BEGIN M

    /** @brief Class for IntMRef */
    class IntMRef : public IntM
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ IntMRef(IntM&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type IntM.  }
          @endrow
          @startrow
             @cell{ IntMRef(IntMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ IntMRef(const v&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        IntMRef(IntM &);
        /** See @ref IntMRef() */
        IntMRef(IntMRef &);
        /** See @ref IntMRef() */
        IntMRef(IntMRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(IntMRef, IntM);
        /** @endcond */
    protected:
        friend class IntM1D;
        explicit IntMRef(const UTL_NO_ARGS &) : IntM(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for IntM1DRef */
    class IntM1DRef : public IntM1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ IntM1DRef(IntM1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type IntM1D.  }
          @endrow
          @startrow
             @cell{ IntM1DRe(IntM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ IntM1DRef(const IntM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        IntM1DRef(IntM1D &);
        /** See @ref IntM1DRef() */
        IntM1DRef(IntM1DRef &);
        /** See @ref IntM1DRef() */
        IntM1DRef(IntM1DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(IntM1DRef, IntM1D);
        /** @endcond */
    protected:
        friend class IntM1D;
        friend class IntM2D;
        explicit IntM1DRef(const UTL_NO_ARGS &) : IntM1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for IntM2DRef */
    class IntM2DRef : public IntM2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ IntM2DRef(IntM2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type IntM2D.  }
          @endrow
          @startrow
             @cell{ IntM2DRef(IntM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ IntM2DRef(const IntM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        IntM2DRef(IntM2D &);
        /** See @ref IntM2DRef() */
        IntM2DRef(IntM2DRef &);
        /** See @ref IntM2DRef() */
        IntM2DRef(IntM2DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(IntM2DRef, IntM2D);
        /** @endcond */
    protected:
        friend class IntM2D;
        explicit IntM2DRef(const UTL_NO_ARGS &) : IntM2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for IntM3DRef */
    class IntM3DRef : public IntM3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ IntM3DRef(IntM3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type IntM3D.  }
          @endrow
          @startrow
             @cell{ IntM3DRef(IntM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ IntM3DRef(const IntM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        IntM3DRef(IntM3D &);
        /** See @ref IntM3DRef() */
        IntM3DRef(IntM3DRef &);
        /** See @ref IntM3DRef() */
        IntM3DRef(IntM3DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(IntM3DRef, IntM3D);
        /** @endcond */
    protected:
        friend class IntM3D;
        explicit IntM3DRef(const UTL_NO_ARGS &) : IntM3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for IntMLRef */
    class IntMLRef : public IntML
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ IntMLRef(IntML&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type IntML.  }
          @endrow
          @startrow
             @cell{ IntMLRef(IntMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ IntMLRef(const IntMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        IntMLRef(IntML &);
        /** See @ref IntMLRef() */
        IntMLRef(IntMLRef &);
        /** See @ref IntMLRef() */
        IntMLRef(IntMLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(IntMLRef, IntML);
        /** @endcond */
    protected:
        friend class IntML;
        explicit IntMLRef(const UTL_NO_ARGS &) : IntML(UTL_NO_ARGS())
        {
        }
    };
}

/** @} */
