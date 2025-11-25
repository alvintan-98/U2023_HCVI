#pragma once

#include "ObjectVars.h"


/** @file
@brief Defines @ref ObjectRef "ObjectRef" structured variables */
/** @defgroup ObjectRef ObjectRef
@{
@ingroup StructuredVariables
*/
namespace UTL
{
    /** @brief Class for ObjectSRef */
    class ObjectSRef : public ObjectS
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ObjectSRef(ObjectS&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ObjectS.  }
          @endrow
          @startrow
             @cell{ ObjectSRef(ObjectSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ObjectSRef(const ObjectSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ObjectSRef(ObjectS &);
        /** See @ref ObjectSRef() */
        ObjectSRef(ObjectSRef &);
        /** See @ref ObjectSRef() */
        ObjectSRef(ObjectSRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ObjectSRef, ObjectS);
        /** @endcond */
    protected:
        friend class ObjectM;
        friend class ObjectS1D;
        explicit ObjectSRef(const UTL_NO_ARGS &) : ObjectS(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ObjectS1DRef */
    class ObjectS1DRef : public ObjectS1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ObjectS1DRef(ObjectS1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ObjectS1D.  }
          @endrow
          @startrow
             @cell{ ObjectS1DRef(ObjectS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ObjectS1DRef(const ObjectS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ObjectS1DRef(ObjectS1D &);
        /** See @ref ObjectS1DRef() */
        ObjectS1DRef(ObjectS1DRef &);
        /** See @ref ObjectS1DRef() */
        ObjectS1DRef(ObjectS1DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ObjectS1DRef, ObjectS1D);
        /** @endcond */
    protected:
        friend class ObjectS1D;
        friend class ObjectM1D;
        friend class ObjectS2D;
        explicit ObjectS1DRef(const UTL_NO_ARGS &) : ObjectS1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ObjectS2DRef */
    class ObjectS2DRef : public ObjectS2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ObjectS2DRef(ObjectS2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ObjectS2D.  }
          @endrow
          @startrow
             @cell{ ObjectS2DRef(ObjectS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ObjectS2DRef(const ObjectS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ObjectS2DRef(ObjectS2D &);
        /** See @ref ObjectS2DRef() */
        ObjectS2DRef(ObjectS2DRef &);
        /** See @ref ObjectS2DRef() */
        ObjectS2DRef(ObjectS2DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ObjectS2DRef, ObjectS2D);
        /** @endcond */
    protected:
        friend class ObjectS2D;
        friend class ObjectM2D;
        friend class ObjectS3D;
        explicit ObjectS2DRef(const UTL_NO_ARGS &) : ObjectS2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ObjectS3DRef */
    class ObjectS3DRef : public ObjectS3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ObjectS3DRef(ObjectS3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ObjectS3D.  }
          @endrow
          @startrow
             @cell{ ObjectS3DRef(ObjectS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ObjectS3DRef(const ObjectS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ObjectS3DRef(ObjectS3D &);
        /** See @ref ObjectS3DRef() */
        ObjectS3DRef(ObjectS3DRef &);
        /** See @ref ObjectS3DRef() */
        ObjectS3DRef(ObjectS3DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ObjectS3DRef, ObjectS3D);
        /** @endcond */
    protected:
        friend class ObjectS3D;
        friend class ObjectM3D;
        explicit ObjectS3DRef(const UTL_NO_ARGS &) : ObjectS3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ObjectSLRef */
    class ObjectSLRef : public ObjectSL
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ObjectSLRef(ObjectSL&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ObjectSL.  }
          @endrow
          @startrow
             @cell{ ObjectSLRef(ObjectSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ObjectSLRef(const ObjectSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ObjectSLRef(ObjectSL &);
        /** See @ref ObjectSLRef() */
        ObjectSLRef(ObjectSLRef &);
        /** See @ref ObjectSLRef() */
        ObjectSLRef(ObjectSLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ObjectSLRef, ObjectSL);
        /** @endcond */
    protected:
        friend class ObjectSL;
        friend class ObjectML;
        explicit ObjectSLRef(const UTL_NO_ARGS &) : ObjectSL(UTL_NO_ARGS())
        {
        }
    };


    // END S

    // BEGIN M

    /** @brief Class for ObjectMRef */
    class ObjectMRef : public ObjectM
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ObjectMRef(ObjectM&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ObjectM.  }
          @endrow
          @startrow
             @cell{ ObjectMRef(ObjectMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ObjectMRef(const ObjectMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ObjectMRef(ObjectM &);
        /** See @ref ObjectMRef() */
        ObjectMRef(ObjectMRef &);
        /** See @ref ObjectMRef() */
        ObjectMRef(ObjectMRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ObjectMRef, ObjectM);
        /** @endcond */
    protected:
        friend class ObjectM1D;
        explicit ObjectMRef(const UTL_NO_ARGS &) : ObjectM(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ObjectM1DRef */
    class ObjectM1DRef : public ObjectM1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ObjectM1DRef(ObjectM1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ObjectM1D.  }
          @endrow
          @startrow
             @cell{ ObjectM1DRef(ObjectM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ObjectM1DRef(const ObjectM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ObjectM1DRef(ObjectM1D &);
        /** See @ref ObjectM1DRef() */
        ObjectM1DRef(ObjectM1DRef &);
        /** See @ref ObjectM1DRef() */
        ObjectM1DRef(ObjectM1DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ObjectM1DRef, ObjectM1D);
        /** @endcond */
    protected:
        friend class ObjectM1D;
        friend class ObjectM2D;
        explicit ObjectM1DRef(const UTL_NO_ARGS &) : ObjectM1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ObjectM2DRef */
    class ObjectM2DRef : public ObjectM2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ObjectM2DRef(ObjectM2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ObjectM2D.  }
          @endrow
          @startrow
             @cell{ ObjectM2DRef(ObjectM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ObjectM2DRef(const ObjectM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ObjectM2DRef(ObjectM2D &);
        /** See @ref ObjectM2DRef() */
        ObjectM2DRef(ObjectM2DRef &);
        /** See @ref ObjectM2DRef() */
        ObjectM2DRef(ObjectM2DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ObjectM2DRef, ObjectM2D);
        /** @endcond */
    protected:
        friend class ObjectM2D;
        explicit ObjectM2DRef(const UTL_NO_ARGS &) : ObjectM2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ObjectM3DRef */
    class ObjectM3DRef : public ObjectM3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ObjectM3DRef(ObjectM3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ObjectM3D.  }
          @endrow
          @startrow
             @cell{ ObjectM3DRef(ObjectM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ObjectM3DRef(const ObjectM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ObjectM3DRef(ObjectM3D &);
        /** See @ref ObjectM3DRef() */
        ObjectM3DRef(ObjectM3DRef &);
        /** See @ref ObjectM3DRef() */
        ObjectM3DRef(ObjectM3DRef const &);
    public:
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ObjectM3DRef, ObjectM3D);
        /** @endcond */
    protected:
        friend class ObjectM3D;
        explicit ObjectM3DRef(const UTL_NO_ARGS &) : ObjectM3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ObjectMLRef */
    class ObjectMLRef : public ObjectML
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ObjectMLRef(ObjectML&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ObjectML.  }
          @endrow
          @startrow
             @cell{ ObjectMLRef(ObjectMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ObjectMLRef(const ObjectMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ObjectMLRef(ObjectML &);
        /** See @ref ObjectMLRef() */
        ObjectMLRef(ObjectMLRef &);
        /** See @ref ObjectMLRef() */
        ObjectMLRef(ObjectMLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ObjectMLRef, ObjectML);
        /** @endcond */
    protected:
        friend class ObjectML;
        explicit ObjectMLRef(const UTL_NO_ARGS &) : ObjectML(UTL_NO_ARGS())
        {
        }
    };
}

/** @} */

