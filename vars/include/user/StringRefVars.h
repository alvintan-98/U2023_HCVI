#pragma once

#include "StringVars.h"


/** @file
@brief Defines @ref StringRef "StringRef" structured variables */
/** @defgroup StringRef StringRef
@{
@ingroup StructuredVariables
*/
namespace UTL
{
    /** @brief Class for StringSRef */
    class StringSRef : public StringS
    {
    /** @defgroup StringSRef Site-Less StringRef
    @{
    @ingroup StringRef
    */
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ StringSRef(StringS&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type StringS.  }
          @endrow
          @startrow
             @cell{ StringSRef(StringSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ StringSRef(const StringSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        StringSRef(StringS &);
        /** See @ref StringSRef() */
        StringSRef(StringSRef &);
        /** See @ref StringSRef() */
        StringSRef(StringSRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(StringSRef, StringS);
        /** @endcond */
    protected:
        friend class StringM;
        friend class StringS1D;
        explicit StringSRef(const UTL_NO_ARGS &) : StringS(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for StringS1DRef */
    class StringS1DRef : public StringS1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ StringS1DRef(StringS1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type StringS1D.  }
          @endrow
          @startrow
             @cell{ StringS1DRef(StringS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ StringS1DRef(const StringS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        StringS1DRef(StringS1D &);
        /** See @ref StringS1DRef() */
        StringS1DRef(StringS1DRef &);
        /** See @ref StringS1DRef() */
        StringS1DRef(StringS1DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(StringS1DRef, StringS1D);
        /** @endcond */
    protected:
        friend class StringS1D;
        friend class StringM1D;
        friend class StringS2D;
        explicit StringS1DRef(const UTL_NO_ARGS &) : StringS1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for StringS2DRef */
    class StringS2DRef : public StringS2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ StringS2DRef(StringS2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type StringS2D.  }
          @endrow
          @startrow
             @cell{ StringS2DRef(StringS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ StringS2DRef(const StringS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        StringS2DRef(StringS2D &);
        /** See @ref StringS2DRef() */
        StringS2DRef(StringS2DRef &);
        /** See @ref StringS2DRef() */
        StringS2DRef(StringS2DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(StringS2DRef, StringS2D);
        /** @endcond */
    protected:
        friend class StringS2D;
        friend class StringM2D;
        friend class StringS3D;
        explicit StringS2DRef(const UTL_NO_ARGS &) : StringS2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for StringS3DRef */
    class StringS3DRef : public StringS3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ StringS3DRef(StringS3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type StringS3D.  }
          @endrow
          @startrow
             @cell{ StringS3DRef(StringS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ StringS3DRef(const StringS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        StringS3DRef(StringS3D &);
        /** See @ref StringS3DRef() */
        StringS3DRef(StringS3DRef &);
        /** See @ref StringS3DRef() */
        StringS3DRef(StringS3DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(StringS3DRef, StringS3D);
        /** @endcond */
    protected:
        friend class StringS3D;
        friend class StringM3D;
        explicit StringS3DRef(const UTL_NO_ARGS &) : StringS3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for StringSLRef */
    class StringSLRef : public StringSL
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ StringSLRef(StringSL&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type StringSL.  }
          @endrow
          @startrow
             @cell{ StringSLRef(StringSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ StringSLRef(const StringSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        StringSLRef(StringSL &);
        /** See @ref StringSLRef() */
        StringSLRef(StringSLRef &);
        /** See @ref StringSLRef() */
        StringSLRef(StringSLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(StringSLRef, StringSL);
        /** @endcond */
    protected:
        friend class StringSL;
        friend class StringML;
        explicit StringSLRef(const UTL_NO_ARGS &) : StringSL(UTL_NO_ARGS())
        {
        }
    };


    // END S

    // BEGIN M

    /** @brief Class for StringMRef */
    class StringMRef : public StringM
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ StringMRef(StringM&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type StringM.  }
          @endrow
          @startrow
             @cell{ StringMRef(StringMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ StringMRef(const StringMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        StringMRef(StringM &);
        /** See @ref StringMRef() */
        StringMRef(StringMRef &);
        /** See @ref StringMRef() */
        StringMRef(StringMRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(StringMRef, StringM);
        /** @endcond */
    protected:
        friend class StringM1D;
        explicit StringMRef(const UTL_NO_ARGS &) : StringM(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for StringM1DRef */
    class StringM1DRef : public StringM1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ StringM1DRef(StringM1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type StringM1D.  }
          @endrow
          @startrow
             @cell{ StringM1DRef(StringM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ StringM1DRef(const StringM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        StringM1DRef(StringM1D &);
        /** See @ref StringM1DRef() */
        StringM1DRef(StringM1DRef &);
        /** See @ref StringM1DRef() */
        StringM1DRef(StringM1DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(StringM1DRef, StringM1D);
        /** @endcond */
    protected:
        friend class StringM1D;
        friend class StringM2D;
        explicit StringM1DRef(const UTL_NO_ARGS &) : StringM1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for StringM2DRef */
    class StringM2DRef : public StringM2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ StringM2DRef(StringM2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type StringM2D.  }
          @endrow
          @startrow
             @cell{ StringM2DRef(StringM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ StringM2DRef(const StringM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        StringM2DRef(StringM2D &);
        /** See @ref StringM2DRef() */
        StringM2DRef(StringM2DRef &);
        /** See @ref StringM2DRef() */
        StringM2DRef(StringM2DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(StringM2DRef, StringM2D);
        /** @endcond */
    protected:
        friend class StringM2D;
        explicit StringM2DRef(const UTL_NO_ARGS &) : StringM2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for StringM3DRef */
    class StringM3DRef : public StringM3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ StringM3DRef(StringM3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type StringM3D.  }
          @endrow
          @startrow
             @cell{ StringM3DRef(StringM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ StringM3DRef(const StringM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        StringM3DRef(StringM3D &);
        /** See @ref StringM3DRef() */
        StringM3DRef(StringM3DRef &);
        /** See @ref StringM3DRef() */
        StringM3DRef(StringM3DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(StringM3DRef, StringM3D);
        /** @endcond */
    protected:
        friend class StringM3D;
        explicit StringM3DRef(const UTL_NO_ARGS &) : StringM3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for StringMLRef */
    class StringMLRef : public StringML
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ StringM3DRef(StringM3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type StringM3D.  }
          @endrow
          @startrow
             @cell{ StringM3DRef(StringM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ StringM3DRef(const StringM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        StringMLRef(StringML &);
        /** See @ref StringMLRef() */
        StringMLRef(StringMLRef &);
        /** See @ref StringMLRef() */
        StringMLRef(StringMLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(StringMLRef, StringML);
        /** @endcond */
    protected:
        friend class StringML;
        explicit StringMLRef(const UTL_NO_ARGS &) : StringML(UTL_NO_ARGS())
        {
        }
    };
}

/** @} */
