#pragma once

#include "UnsignedVars.h"


/** @file
@brief Defines @ref UnsignedRef "UnsignedRef" structured variables */
/** @defgroup UnsignedRef UnsignedRef
@{
@ingroup StructuredVariables
*/
namespace UTL
{
    /** @brief Class for UnsignedSRef */
    class UnsignedSRef : public UnsignedS
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ UnsignedSRef(UnsignedS&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type UnsignedS.  }
          @endrow
          @startrow
             @cell{ UnsignedSRef(UnsignedSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ UnsignedSRef(const UnsignedSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        UnsignedSRef(UnsignedS &);
        /** See @ref UnsignedSRef() */
        UnsignedSRef(UnsignedSRef &);
        /** See @ref UnsignedSRef() */
        UnsignedSRef(UnsignedSRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(UnsignedSRef, UnsignedS);
        /** @endcond */
    protected:
        friend class UnsignedM;
        friend class UnsignedS1D;
        explicit UnsignedSRef(const UTL_NO_ARGS &) : UnsignedS(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for UnsignedS1DRef */
    class UnsignedS1DRef : public UnsignedS1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ UnsignedS1DRef(UnsignedS1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type UnsignedS1D.  }
          @endrow
          @startrow
             @cell{ UnsignedS1DRef(UnsignedS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ UnsignedS1DRef(const UnsignedS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        UnsignedS1DRef(UnsignedS1D &);
        /** See @ref UnsignedS1DRef() */
        UnsignedS1DRef(UnsignedS1DRef &);
        /** See @ref UnsignedS1DRef() */
        UnsignedS1DRef(UnsignedS1DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(UnsignedS1DRef, UnsignedS1D);
        /** @endcond */
    protected:
        friend class UnsignedS1D;
        friend class UnsignedM1D;
        friend class UnsignedS2D;
        explicit UnsignedS1DRef(const UTL_NO_ARGS &) : UnsignedS1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for UnsignedS2DRef */
    class UnsignedS2DRef : public UnsignedS2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ UnsignedS2DRef(UnsignedS2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type UnsignedS2D.  }
          @endrow
          @startrow
             @cell{ UnsignedS2DRef(UnsignedS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ UnsignedS2DRef(const UnsignedS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        UnsignedS2DRef(UnsignedS2D &);
        /** See @ref UnsignedS2DRef() */
        UnsignedS2DRef(UnsignedS2DRef &);
        /** See @ref UnsignedS2DRef() */
        UnsignedS2DRef(UnsignedS2DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(UnsignedS2DRef, UnsignedS2D);
        /** @endcond */
    protected:
        friend class UnsignedS2D;
        friend class UnsignedM2D;
        friend class UnsignedS3D;
        explicit UnsignedS2DRef(const UTL_NO_ARGS &) : UnsignedS2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for UnsignedS3DRef */
    class UnsignedS3DRef : public UnsignedS3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ UnsignedS3DRef(UnsignedS3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type UnsignedS3D.  }
          @endrow
          @startrow
             @cell{ UnsignedS3DRef(UnsignedS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ UnsignedS3DRef(const UnsignedS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        UnsignedS3DRef(UnsignedS3D &);
        /** See @ref UnsignedS3DRef() */
        UnsignedS3DRef(UnsignedS3DRef &);
        /** See @ref UnsignedS3DRef() */
        UnsignedS3DRef(UnsignedS3DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(UnsignedS3DRef, UnsignedS3D);
        /** @endcond */
    protected:
        friend class UnsignedS3D;
        friend class UnsignedM3D;
        explicit UnsignedS3DRef(const UTL_NO_ARGS &) : UnsignedS3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for UnsignedSLRef */
    class UnsignedSLRef : public UnsignedSL
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ UnsignedSLRef(UnsignedSL&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type UnsignedSL.  }
          @endrow
          @startrow
             @cell{ UnsignedSLRef(UnsignedSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ UnsignedSLRef(const UnsignedSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        UnsignedSLRef(UnsignedSL &);
        /** See @ref UnsignedSLRef() */
        UnsignedSLRef(UnsignedSLRef &);
        /** See @ref UnsignedSLRef() */
        UnsignedSLRef(UnsignedSLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(UnsignedSLRef, UnsignedSL);
        /** @endcond */
    protected:
        friend class UnsignedSL;
        friend class UnsignedML;
        explicit UnsignedSLRef(const UTL_NO_ARGS &) : UnsignedSL(UTL_NO_ARGS())
        {
        }
    };


    // END S

    // BEGIN M

    /** @brief Class for UnsignedMRef */
    class UnsignedMRef : public UnsignedM
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ UnsignedMRef(UnsignedM&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type UnsignedM.  }
          @endrow
          @startrow
             @cell{ UnsignedMRef(UnsignedMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ UnsignedMRef(const UnsignedMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        UnsignedMRef(UnsignedM &);
        /** See @ref UnsignedMRef() */
        UnsignedMRef(UnsignedMRef &);
        /** See @ref UnsignedMRef() */
        UnsignedMRef(UnsignedMRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(UnsignedMRef, UnsignedM);
        /** @endcond */
    protected:
        friend class UnsignedM1D;
        explicit UnsignedMRef(const UTL_NO_ARGS &) : UnsignedM(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for UnsignedM1DRef */
    class UnsignedM1DRef : public UnsignedM1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ UnsignedM1DRef(UnsignedM1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type UnsignedM1D.  }
          @endrow
          @startrow
             @cell{ UnsignedM1DRef(UnsignedM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ UnsignedM1DRef(const UnsignedM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        UnsignedM1DRef(UnsignedM1D &);
        /** See @ref UnsignedM1DRef() */
        UnsignedM1DRef(UnsignedM1DRef &);
        /** See @ref UnsignedM1DRef() */
        UnsignedM1DRef(UnsignedM1DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(UnsignedM1DRef, UnsignedM1D);
        /** @endcond */
    protected:
        friend class UnsignedM1D;
        friend class UnsignedM2D;
        explicit UnsignedM1DRef(const UTL_NO_ARGS &) : UnsignedM1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for UnsignedM2DRef */
    class UnsignedM2DRef : public UnsignedM2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ UnsignedM2DRef(UnsignedM2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type UnsignedM2D.  }
          @endrow
          @startrow
             @cell{ UnsignedM2DRef(UnsignedM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ UnsignedM2DRef(const UnsignedM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        UnsignedM2DRef(UnsignedM2D &);
        /** See @ref UnsignedM2DRef() */
        UnsignedM2DRef(UnsignedM2DRef &);
        /** See @ref UnsignedM2DRef() */
        UnsignedM2DRef(UnsignedM2DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(UnsignedM2DRef, UnsignedM2D);
        /** @endcond */
    protected:
        friend class UnsignedM2D;
        explicit UnsignedM2DRef(const UTL_NO_ARGS &) : UnsignedM2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for UnsignedM3DRef */
    class UnsignedM3DRef : public UnsignedM3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ UnsignedM3DRef(UnsignedM3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type UnsignedM3D.  }
          @endrow
          @startrow
             @cell{ UnsignedM3DRef(UnsignedM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ UnsignedM3DRef(const UnsignedM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        UnsignedM3DRef(UnsignedM3D &);
        /** See @ref UnsignedM3DRef() */
        UnsignedM3DRef(UnsignedM3DRef &);
        /** See @ref UnsignedM3DRef() */
        UnsignedM3DRef(UnsignedM3DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(UnsignedM3DRef, UnsignedM3D);
        /** @endcond */
    protected:
        friend class UnsignedM3D;
        explicit UnsignedM3DRef(const UTL_NO_ARGS &) : UnsignedM3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for UnsignedMLRef */
    class UnsignedMLRef : public UnsignedML
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ UnsignedMLRef(UnsignedML&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type UnsignedML.  }
          @endrow
          @startrow
             @cell{ UnsignedMLRef(UnsignedMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ UnsignedMLRef(const UnsignedMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        UnsignedMLRef(UnsignedML &);
        /** See @ref UnsignedMLRef() */
        UnsignedMLRef(UnsignedMLRef &);
        /** See @ref UnsignedMLRef() */
        UnsignedMLRef(UnsignedMLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(UnsignedMLRef, UnsignedML);
        /** @endcond */
    protected:
        friend class UnsignedML;
        explicit UnsignedMLRef(const UTL_NO_ARGS &) : UnsignedML(UTL_NO_ARGS())
        {
        }
    };
}

/** @} */
