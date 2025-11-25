#pragma once

#include "BoolVars.h"


/** @file
@brief Defines @ref BoolSRef "BoolSRef" structured variables */
/** @defgroup BoolSRef BoolSRef
@{
@ingroup StructuredVariables
*/
namespace UTL
{
    /** @brief Class for BoolSRef */
    class BoolSRef : public BoolS
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ BoolSRef(BoolS&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BoolS.  }
          @endrow
          @startrow
             @cell{ BoolSRef(BoolSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ BoolSRef(const BoolSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        BoolSRef(BoolS &);
        /** See @ref BoolSRef() */
        BoolSRef(BoolSRef &);
        /** See @ref BoolSRef() */
        BoolSRef(BoolSRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(BoolSRef, BoolS);
        /** @endcond */
    protected:
        friend class BoolM;
        friend class BoolS1D;
        explicit BoolSRef(const UTL_NO_ARGS &) : BoolS(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for BoolS1DRef */
    class BoolS1DRef : public BoolS1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ BoolS1DRef(BoolS1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BoolS1D.  }
          @endrow
          @startrow
             @cell{ BoolS1DRef(BoolS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ BoolS1DRef(const BoolS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        BoolS1DRef(BoolS1D &);
        /** See @ref BoolS1DRef() */
        BoolS1DRef(BoolS1DRef &);
        /** See @ref BoolS1DRef() */
        BoolS1DRef(BoolS1DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(BoolS1DRef, BoolS1D);
        /** @endcond */
    protected:
        friend class BoolS1D;
        friend class BoolM1D;
        friend class BoolS2D;
        explicit BoolS1DRef(const UTL_NO_ARGS &) : BoolS1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for BoolS1DRef */
    class BoolS2DRef : public BoolS2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ BoolS2DRef(BoolS2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BoolS2D.  }
          @endrow
          @startrow
             @cell{ BoolS2DRef(BoolS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ BoolS2DRef(const BoolS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        BoolS2DRef(BoolS2D &);
        /** See @ref BoolS2DRef() */
        BoolS2DRef(BoolS2DRef &);
        /** See @ref BoolS2DRef() */
        BoolS2DRef(BoolS2DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(BoolS2DRef, BoolS2D);
        /** @endcond */
    protected:
        friend class BoolS2D;
        friend class BoolM2D;
        friend class BoolS3D;
        explicit BoolS2DRef(const UTL_NO_ARGS &) : BoolS2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for BoolS3DRef */
    class BoolS3DRef : public BoolS3D
    {
    public:
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ BoolS3DRef(BoolS3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BoolS3D.  }
          @endrow
          @startrow
             @cell{ BoolS3DRef(BoolS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ BoolS3DRef(const BoolS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        // Constructors
        BoolS3DRef(BoolS3D &);
        /** See @ref BoolS3DRef() */
        BoolS3DRef(BoolS3DRef &);
        /** See @ref BoolS3DRef() */
        BoolS3DRef(BoolS3DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(BoolS3DRef, BoolS3D);
        /** @endcond */
    protected:
        friend class BoolS3D;
        friend class BoolM3D;
        explicit BoolS3DRef(const UTL_NO_ARGS &) : BoolS3D(UTL_NO_ARGS())
        {
        }
    };


    // END S

    // BEGIN M

    /** @brief Class for BoolMRef */
    class BoolMRef : public BoolM
    {
    public:
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ BoolMRef(BoolM&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BoolM.  }
          @endrow
          @startrow
             @cell{ BoolMRef(BoolMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ BoolMRef(const BoolMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        // Constructors
        BoolMRef(BoolM &);
        /** See @ref BoolMRef() */
        BoolMRef(BoolMRef &);
        /** See @ref BoolMRef() */
        BoolMRef(BoolMRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(BoolMRef, BoolM);
        /** @endcond */
    protected:
        friend class BoolM1D;
        explicit BoolMRef(const UTL_NO_ARGS &) : BoolM(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for BoolM1DRef */
    class BoolM1DRef : public BoolM1D
    {
    public:
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ BoolM1DRef(BoolM1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BoolM1D.  }
          @endrow
          @startrow
             @cell{ BoolM1DRef(BoolM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ BoolM1DRef(const BoolM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        // Constructors
        BoolM1DRef(BoolM1D &);
        /** See @ref BoolM1DRef() */
        BoolM1DRef(BoolM1DRef &);
        /** See @ref BoolM1DRef() */
        BoolM1DRef(BoolM1DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(BoolM1DRef, BoolM1D);
        /** @endcond */
    protected:
        friend class BoolM1D;
        friend class BoolM2D;
        explicit BoolM1DRef(const UTL_NO_ARGS &) : BoolM1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for BoolM2DRef */
    class BoolM2DRef : public BoolM2D
    {
    public:
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ BoolM2DRef(BoolM2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BoolM2D.  }
          @endrow
          @startrow
             @cell{ BoolM2DRef(BoolM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ BoolM2DRef(const BoolM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        // Constructors
        BoolM2DRef(BoolM2D &);
        /** See @ref BoolM2DRef() */
        BoolM2DRef(BoolM2DRef &);
        /** See @ref BoolM2DRef() */
        BoolM2DRef(BoolM2DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(BoolM2DRef, BoolM2D);
        /** @endcond */
    protected:
        friend class BoolM2D;
        explicit BoolM2DRef(const UTL_NO_ARGS &) : BoolM2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for BoolM3DRef */
    class BoolM3DRef : public BoolM3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ BoolM3DRef(BoolM3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type BoolM3D.  }
          @endrow
          @startrow
             @cell{ BoolM3DRef(BoolM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ BoolM3DRef(const BoolM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        BoolM3DRef(BoolM3D &);
        /** See @ref BoolM3DRef() */
        BoolM3DRef(BoolM3DRef &);
        /** See @ref BoolM3DRef() */
        BoolM3DRef(BoolM3DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(BoolM3DRef, BoolM3D);
        /** @endcond */
    protected:
        friend class BoolM3D;
        explicit BoolM3DRef(const UTL_NO_ARGS &) : BoolM3D(UTL_NO_ARGS())
        {
        }
    };

}

/** @} */
