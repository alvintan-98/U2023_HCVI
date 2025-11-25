#pragma once

#include "BoolVars.h"
#include "EnumVars.h"
#include "FloatVars.h"
#include "ObjectVars.h"
#include "PinVars.h"
#include "UnsignedVars.h"

 
/** @file
@brief Defines @ref ArrayOfRef "ArrayOfRef" structured variables */
/** @defgroup ArrayOfRef ArrayOfRef
@{
@ingroup StructuredVariables
*/ 
namespace UTL
{
    /** @brief Class for ArrayOfBasicVarRef */
    class ArrayOfBasicVarRef : public ArrayOfBasicVar
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfBasicVarRef(ArrayOfBasicVar&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicVar.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicVarRef(ArrayOfBasicVarRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicVarRef(const ArrayOfBasicVarRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfBasicVarRef(ArrayOfBasicVar &);
        /** See @ref ArrayOfBasicVarRef() */
        ArrayOfBasicVarRef(ArrayOfBasicVarRef &);
        /** See @ref ArrayOfBasicVarRef() */
        ArrayOfBasicVarRef(ArrayOfBasicVarRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicVarRef, ArrayOfBasicVar);
        /** @endcond */
    protected:
        friend class ArrayOfBasicVar;
        explicit ArrayOfBasicVarRef(const UTL_NO_ARGS &) : ArrayOfBasicVar(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfBoolMRef */
    class ArrayOfBoolMRef : public ArrayOfBoolM
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfBoolMRef(ArrayOfBoolM&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBoolM.  }
          @endrow
          @startrow
             @cell{ ArrayOfBoolMRef(ArrayOfBoolMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfBoolMRef(const ArrayOfBoolMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfBoolMRef(ArrayOfBoolM &);
        /** See @ref ArrayOfBoolMRef() */
        ArrayOfBoolMRef(ArrayOfBoolMRef &);
        /** See @ref ArrayOfBoolMRef() */
        ArrayOfBoolMRef(ArrayOfBoolMRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfBoolMRef, ArrayOfBoolM);
        /** @endcond */
    protected:
        friend class ArrayOfBoolM;
        explicit ArrayOfBoolMRef(const UTL_NO_ARGS &) : ArrayOfBoolM(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfBoolM1DRef */
    class ArrayOfBoolM1DRef : public ArrayOfBoolM1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfBoolM1DRef(ArrayOfBoolM1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBoolM1D.  }
          @endrow
          @startrow
             @cell{ ArrayOfBoolM1DRef(ArrayOfBoolM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfBoolM1DRef(const ArrayOfBoolM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfBoolM1DRef(ArrayOfBoolM1D &);
        /** See @ref ArrayOfBoolM1DRef() */
        ArrayOfBoolM1DRef(ArrayOfBoolM1DRef &);
        /** See @ref ArrayOfBoolM1DRef() */
        ArrayOfBoolM1DRef(ArrayOfBoolM1DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfBoolM1DRef, ArrayOfBoolM1D);
        /** @endcond */
    protected:
        friend class ArrayOfBoolM1D;
        explicit ArrayOfBoolM1DRef(const UTL_NO_ARGS &) : ArrayOfBoolM1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfBoolM2DRef */
    class ArrayOfBoolM2DRef : public ArrayOfBoolM2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfBoolM2DRef(ArrayOfBoolM2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBoolM2D.  }
          @endrow
          @startrow
             @cell{ ArrayOfBoolM2DRef(ArrayOfBoolM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfBoolM2DRef(const ArrayOfBoolM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfBoolM2DRef(ArrayOfBoolM2D &);
        /** See @ref ArrayOfBoolM2DRef() */
        ArrayOfBoolM2DRef(ArrayOfBoolM2DRef &);
        /** See @ref ArrayOfBoolM2DRef() */
        ArrayOfBoolM2DRef(ArrayOfBoolM2DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfBoolM2DRef, ArrayOfBoolM2D);
        /** @endcond */
    protected:
        friend class ArrayOfBoolM2D;
        explicit ArrayOfBoolM2DRef(const UTL_NO_ARGS &) : ArrayOfBoolM2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfBoolM3DRef */
    class ArrayOfBoolM3DRef : public ArrayOfBoolM3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfBoolM3DRef(ArrayOfBoolM3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBoolM3D.  }
          @endrow
          @startrow
             @cell{ ArrayOfBoolM3DRef(ArrayOfBoolM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfBoolM3DRef(const ArrayOfBoolM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfBoolM3DRef(ArrayOfBoolM3D &);
        /** See @ref ArrayOfBoolM3DRef() */
        ArrayOfBoolM3DRef(ArrayOfBoolM3DRef &);
        /** See @ref ArrayOfBoolM3DRef() */
        ArrayOfBoolM3DRef(ArrayOfBoolM3DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfBoolM3DRef, ArrayOfBoolM3D);
        /** @endcond */
    protected:
        friend class ArrayOfBoolM3D;
        explicit ArrayOfBoolM3DRef(const UTL_NO_ARGS &) : ArrayOfBoolM3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfBoolSRef */
    class ArrayOfBoolSRef : public ArrayOfBoolS
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfBoolSRef(ArrayOfBoolS&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBoolS.  }
          @endrow
          @startrow
             @cell{ ArrayOfBoolSRef(ArrayOfBoolSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfBoolSRef(const ArrayOfBoolSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfBoolSRef(ArrayOfBoolS &);
        /** See @ref ArrayOfBoolSRef() */
        ArrayOfBoolSRef(ArrayOfBoolSRef &);
        /** See @ref ArrayOfBoolSRef() */
        ArrayOfBoolSRef(ArrayOfBoolSRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfBoolSRef, ArrayOfBoolS);
        /** @endcond */
    protected:
        friend class ArrayOfBoolS;
        explicit ArrayOfBoolSRef(const UTL_NO_ARGS &) : ArrayOfBoolS(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfBoolS1DRef */
    class ArrayOfBoolS1DRef : public ArrayOfBoolS1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfBoolS1DRef(ArrayOfBoolS1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBoolS1D.  }
          @endrow
          @startrow
             @cell{ ArrayOfBoolS1DRef(ArrayOfBoolS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfBoolS1DRef(const ArrayOfBoolS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfBoolS1DRef(ArrayOfBoolS1D &);
        /** See @ref ArrayOfBoolS1DRef() */
        ArrayOfBoolS1DRef(ArrayOfBoolS1DRef &);
        /** See @ref ArrayOfBoolS1DRef() */
        ArrayOfBoolS1DRef(ArrayOfBoolS1DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfBoolS1DRef, ArrayOfBoolS1D);
        /** @endcond */
    protected:
        friend class ArrayOfBoolS1D;
        explicit ArrayOfBoolS1DRef(const UTL_NO_ARGS &) : ArrayOfBoolS1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfBoolS2DRef */
    class ArrayOfBoolS2DRef : public ArrayOfBoolS2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfBoolS2DRef(ArrayOfBoolS2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBoolS2D.  }
          @endrow
          @startrow
             @cell{ ArrayOfBoolS2DRef(ArrayOfBoolS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfBoolS2DRef(const ArrayOfBoolS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfBoolS2DRef(ArrayOfBoolS2D &);
        /** See @ref ArrayOfBoolS2DRef() */
        ArrayOfBoolS2DRef(ArrayOfBoolS2DRef &);
        /** See @ref ArrayOfBoolS2DRef() */
        ArrayOfBoolS2DRef(ArrayOfBoolS2DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfBoolS2DRef, ArrayOfBoolS2D);
        /** @endcond */
    protected:
        friend class ArrayOfBoolS2D;
        explicit ArrayOfBoolS2DRef(const UTL_NO_ARGS &) : ArrayOfBoolS2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfBasicEnumMRef */
    class ArrayOfBasicEnumMRef : public ArrayOfBasicEnumM
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfBasicEnumMRef(ArrayOfBasicEnumM&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumM.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumMRef(ArrayOfBasicEnumMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumMRef(const ArrayOfBasicEnumMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfBasicEnumMRef(const std::type_info &, ArrayOfBasicEnumM &);
        /** See @ref ArrayOfBasicEnumMRef() */
        ArrayOfBasicEnumMRef(const std::type_info &, ArrayOfBasicEnumMRef &);
        /** See @ref ArrayOfBasicEnumMRef() */
        ArrayOfBasicEnumMRef(ArrayOfBasicEnumMRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumMRef, ArrayOfBasicEnumM);
        /** @endcond */
    protected:
        friend class ArrayOfBasicEnumM;
        explicit ArrayOfBasicEnumMRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumM(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfBasicEnumM1DRef */
    class ArrayOfBasicEnumM1DRef : public ArrayOfBasicEnumM1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfBasicEnumM1DRef(ArrayOfBasicEnumM1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumM1D.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumM1DRef(ArrayOfBasicEnumM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumM1DRef(const ArrayOfBasicEnumM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfBasicEnumM1DRef(const std::type_info &, ArrayOfBasicEnumM1D &);
        /** See @ref ArrayOfBasicEnumM1DRef() */
        ArrayOfBasicEnumM1DRef(const std::type_info &, ArrayOfBasicEnumM1DRef &);
        /** See @ref ArrayOfBasicEnumM1DRef() */
        ArrayOfBasicEnumM1DRef(ArrayOfBasicEnumM1DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumM1DRef, ArrayOfBasicEnumM1D);
        /** @endcond */
    protected:
        friend class ArrayOfBasicEnumM1D;
        explicit ArrayOfBasicEnumM1DRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumM1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfBasicEnumM2DRef */
    class ArrayOfBasicEnumM2DRef : public ArrayOfBasicEnumM2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfBasicEnumM2DRef(ArrayOfBasicEnumM2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumM2D.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumM2DRef(ArrayOfBasicEnumM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumM2DRef(const ArrayOfBasicEnumM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfBasicEnumM2DRef(const std::type_info &, ArrayOfBasicEnumM2D &);
        /** See @ref ArrayOfBasicEnumM2DRef() */
        ArrayOfBasicEnumM2DRef(const std::type_info &, ArrayOfBasicEnumM2DRef &);
        /** See @ref ArrayOfBasicEnumM2DRef() */
        ArrayOfBasicEnumM2DRef(ArrayOfBasicEnumM2DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumM2DRef, ArrayOfBasicEnumM2D);
        /** @endcond */
    protected:
        friend class ArrayOfBasicEnumM2D;
        explicit ArrayOfBasicEnumM2DRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumM2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfBasicEnumM3DRef */
    class ArrayOfBasicEnumM3DRef : public ArrayOfBasicEnumM3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfBasicEnumM3DRef(ArrayOfBasicEnumM3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumM3D.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumM3DRef(ArrayOfBasicEnumM3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumM3D(const ArrayOfBasicEnumM3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfBasicEnumM3DRef(const std::type_info &, ArrayOfBasicEnumM3D &);
        /** See @ref ArrayOfBasicEnumM3DRef() */
        ArrayOfBasicEnumM3DRef(const std::type_info &, ArrayOfBasicEnumM3DRef &);
        /** See @ref ArrayOfBasicEnumM3DRef() */
        ArrayOfBasicEnumM3DRef(ArrayOfBasicEnumM3DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumM3DRef, ArrayOfBasicEnumM3D);
        /** @endcond */
    protected:
        friend class ArrayOfBasicEnumM3D;
        explicit ArrayOfBasicEnumM3DRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumM3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfBasicEnumMLRef */
    class ArrayOfBasicEnumMLRef : public ArrayOfBasicEnumML
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfBasicEnumMLRef(ArrayOfBasicEnumML&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumML.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumMLRef(ArrayOfBasicEnumMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumMLRef(const ArrayOfBasicEnumMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfBasicEnumMLRef(const std::type_info &, ArrayOfBasicEnumML &);
        /** See @ref ArrayOfBasicEnumMLRef() */
        ArrayOfBasicEnumMLRef(const std::type_info &, ArrayOfBasicEnumMLRef &);
        /** See @ref ArrayOfBasicEnumMLRef() */
        ArrayOfBasicEnumMLRef(ArrayOfBasicEnumMLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumMLRef, ArrayOfBasicEnumML);
        /** @endcond */
    protected:
        friend class ArrayOfBasicEnumML;
        explicit ArrayOfBasicEnumMLRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumML(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfBasicEnumSRef */
    class ArrayOfBasicEnumSRef : public ArrayOfBasicEnumS
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfBasicEnumSRef(ArrayOfBasicEnumS&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumS.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumSRef(ArrayOfBasicEnumSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumSRef(const ArrayOfBasicEnumSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfBasicEnumSRef(const std::type_info &, ArrayOfBasicEnumS &);
        /** See @ref ArrayOfBasicEnumSRef() */
        ArrayOfBasicEnumSRef(const std::type_info &, ArrayOfBasicEnumSRef &);
        /** See @ref ArrayOfBasicEnumSRef() */
        ArrayOfBasicEnumSRef(ArrayOfBasicEnumSRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumSRef, ArrayOfBasicEnumS);
        /** @endcond */
    protected:
        friend class ArrayOfBasicEnumS;
        explicit ArrayOfBasicEnumSRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumS(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfBasicEnumS1DRef */
    class ArrayOfBasicEnumS1DRef : public ArrayOfBasicEnumS1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfBasicEnumS1DRef(ArrayOfBasicEnumS1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumS1D.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumS1DRef(ArrayOfBasicEnumS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumS1DRef(const ArrayOfBasicEnumS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfBasicEnumS1DRef(const std::type_info &, ArrayOfBasicEnumS1D &);
        /** See @ref ArrayOfBasicEnumS1DRef() */
        ArrayOfBasicEnumS1DRef(const std::type_info &, ArrayOfBasicEnumS1DRef &);
        /** See @ref ArrayOfBasicEnumS1DRef() */
        ArrayOfBasicEnumS1DRef(ArrayOfBasicEnumS1DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumS1DRef, ArrayOfBasicEnumS1D);
        /** @endcond */
    protected:
        friend class ArrayOfBasicEnumS1D;
        explicit ArrayOfBasicEnumS1DRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumS1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfBasicEnumS2DRef */
    class ArrayOfBasicEnumS2DRef : public ArrayOfBasicEnumS2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfBasicEnumS2DRef(ArrayOfBasicEnumS2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumS2D.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumS2DRef(ArrayOfBasicEnumS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumS2DRef(const ArrayOfBasicEnumS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfBasicEnumS2DRef(const std::type_info &, ArrayOfBasicEnumS2D &);
        /** See @ref ArrayOfBasicEnumS2DRef() */
        ArrayOfBasicEnumS2DRef(const std::type_info &, ArrayOfBasicEnumS2DRef &);
        /** See @ref ArrayOfBasicEnumS2DRef() */
        ArrayOfBasicEnumS2DRef(ArrayOfBasicEnumS2DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumS2DRef, ArrayOfBasicEnumS2D);
        /** @endcond */
    protected:
        friend class ArrayOfBasicEnumS2D;
        explicit ArrayOfBasicEnumS2DRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumS2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfBasicEnumS3DRef */
    class ArrayOfBasicEnumS3DRef : public ArrayOfBasicEnumS3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfBasicEnumS3DRef(ArrayOfBasicEnumS3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumS3D.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumS3DRef(ArrayOfBasicEnumS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumS3DRef(const ArrayOfBasicEnumS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfBasicEnumS3DRef(const std::type_info &, ArrayOfBasicEnumS3D &);
        /** See @ref ArrayOfBasicEnumS3DRef() */
        ArrayOfBasicEnumS3DRef(const std::type_info &, ArrayOfBasicEnumS3DRef &);
        /** See @ref ArrayOfBasicEnumS3DRef() */
        ArrayOfBasicEnumS3DRef(ArrayOfBasicEnumS3DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumS3DRef, ArrayOfBasicEnumS3D);
        /** @endcond */
    protected:
        friend class ArrayOfBasicEnumS3D;
        explicit ArrayOfBasicEnumS3DRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumS3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfBasicEnumSLRef */
    class ArrayOfBasicEnumSLRef : public ArrayOfBasicEnumSL
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfBasicEnumSLRef(ArrayOfBasicEnumSL&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumSL.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumSLRef(ArrayOfBasicEnumSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfBasicEnumSLRef(const ArrayOfBasicEnumSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfBasicEnumSLRef(const std::type_info &, ArrayOfBasicEnumSL &);
        /** See @ref ArrayOfBasicEnumSLRef() */
        ArrayOfBasicEnumSLRef(const std::type_info &, ArrayOfBasicEnumSLRef &);
        /** See @ref ArrayOfBasicEnumSLRef() */
        ArrayOfBasicEnumSLRef(ArrayOfBasicEnumSLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumSLRef, ArrayOfBasicEnumSL);
        /** @endcond */
    protected:
        friend class ArrayOfBasicEnumSL;
        explicit ArrayOfBasicEnumSLRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumSL(UTL_NO_ARGS())
        {
        }
    };



    /** @brief Class for ArrayOfEnumMRef */
    template<typename EN>
    class ArrayOfEnumMRef : public ArrayOfEnumM<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfEnumMRef(ArrayOfEnumM<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfEnumM<EN>.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumMRef(ArrayOfEnumMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumMRef(ArrayOfBasicEnumM&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumM.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumMRef(ArrayOfBasicEnumMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumMRef.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumMRef(const ArrayOfEnumMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfEnumMRef(ArrayOfEnumM<EN> &);
        /** See @ref ArrayOfEnumMRef() */
        ArrayOfEnumMRef(ArrayOfEnumMRef &);
        /** See @ref ArrayOfEnumMRef() */
        ArrayOfEnumMRef(ArrayOfBasicEnumM &);
        /** See @ref ArrayOfEnumMRef() */
        ArrayOfEnumMRef(ArrayOfBasicEnumMRef &);
        /** See @ref ArrayOfEnumMRef() */
        ArrayOfEnumMRef(ArrayOfEnumMRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumMRef<EN>, ArrayOfEnumM<EN>);
        /** @endcond */
    protected:
        friend class ArrayOfEnumM<EN>;
        explicit ArrayOfEnumMRef(const UTL_NO_ARGS &) : ArrayOfEnumM<EN>(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfEnumM1DRef */
    template<typename EN>
    class ArrayOfEnumM1DRef : public ArrayOfEnumM1D<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfEnumM1DRef(ArrayOfEnumM1D<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfEnumM1D<EN>.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumM1DRef(ArrayOfEnumM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumM1DRef(ArrayOfBasicEnumM1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumM1D.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumM1DRef(ArrayOfBasicEnumM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumM1DRef.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumM1DRef(const ArrayOfEnumM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfEnumM1DRef(ArrayOfEnumM1D<EN> &);
        /** See @ref ArrayOfEnumM1DRef() */
        ArrayOfEnumM1DRef(ArrayOfEnumM1DRef &);
        /** See @ref ArrayOfEnumM1DRef() */
        ArrayOfEnumM1DRef(ArrayOfBasicEnumM1D &);
        /** See @ref ArrayOfEnumM1DRef() */
        ArrayOfEnumM1DRef(ArrayOfBasicEnumM1DRef &);
        /** See @ref ArrayOfEnumM1DRef() */
        ArrayOfEnumM1DRef(ArrayOfEnumM1DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumM1DRef<EN>, ArrayOfEnumM1D<EN>);
        /** @endcond */
    protected:
        friend class ArrayOfEnumM1D<EN>;
        explicit ArrayOfEnumM1DRef(const UTL_NO_ARGS &) : ArrayOfEnumM1D<EN>(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfEnumM2DRef */
    template<typename EN>
    class ArrayOfEnumM2DRef : public ArrayOfEnumM2D<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfEnumM2DRef(ArrayOfEnumM2D<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfEnumM2D<EN>.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumM2DRef(ArrayOfEnumM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumM2DRef(ArrayOfEnumM2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfEnumM2D.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumM2DRef(ArrayOfBasicEnumM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumM2DRef.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumM2DRef(const ArrayOfEnumM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfEnumM2DRef(ArrayOfEnumM2D<EN> &);
        /** See @ref ArrayOfEnumM2DRef() */
        ArrayOfEnumM2DRef(ArrayOfEnumM2DRef &);
        /** See @ref ArrayOfEnumM2DRef() */
        ArrayOfEnumM2DRef(ArrayOfBasicEnumM2D &);
        /** See @ref ArrayOfEnumM2DRef() */
        ArrayOfEnumM2DRef(ArrayOfBasicEnumM2DRef &);
        /** See @ref ArrayOfEnumM2DRef() */
        ArrayOfEnumM2DRef(ArrayOfEnumM2DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumM2DRef<EN>, ArrayOfEnumM2D<EN>);
        /** @endcond */
    protected:
        friend class ArrayOfEnumM2D<EN>;
        explicit ArrayOfEnumM2DRef(const UTL_NO_ARGS &) : ArrayOfEnumM2D<EN>(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfEnumM3DRef */
    template<typename EN>
    class ArrayOfEnumM3DRef : public ArrayOfEnumM3D<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfEnumM3DRef(ArrayOfEnumM3<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfEnumM3D<EN>.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumM3DRef(ArrayOfEnumM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumM3DRef(ArrayOfBasicEnumM3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumM3D.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumM3DRef(ArrayOfBasicEnumM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumM3DRef.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumM3DRef(const ArrayOfEnumM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfEnumM3DRef(ArrayOfEnumM3D<EN> &);
        /** See @ref ArrayOfEnumM3DRef() */
        ArrayOfEnumM3DRef(ArrayOfEnumM3DRef &);
        /** See @ref ArrayOfEnumM3DRef() */
        ArrayOfEnumM3DRef(ArrayOfBasicEnumM3D &);
        /** See @ref ArrayOfEnumM3DRef() */
        ArrayOfEnumM3DRef(ArrayOfBasicEnumM3DRef &);
        /** See @ref ArrayOfEnumM3DRef() */
        ArrayOfEnumM3DRef(ArrayOfEnumM3DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumM3DRef<EN>, ArrayOfEnumM3D<EN>);
        /** @endcond */
    protected:
        friend class ArrayOfEnumM3D<EN>;
        explicit ArrayOfEnumM3DRef(const UTL_NO_ARGS &) : ArrayOfEnumM3D<EN>(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfEnumMLRef */
    template<typename EN>
    class ArrayOfEnumMLRef : public ArrayOfEnumML<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfEnumMLRef(ArrayOfEnumML<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfEnumML<EN>.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumMLRef(ArrayOfEnumMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumMLRef(ArrayOfBasicEnumML&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumML.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumMLRef(ArrayOfBasicEnumMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumMLRef.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumMLRef(const ArrayOfEnumMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfEnumMLRef(ArrayOfEnumML<EN> &);
        /** See @ref ArrayOfEnumMLRef() */
        ArrayOfEnumMLRef(ArrayOfEnumMLRef &);
        /** See @ref ArrayOfEnumMLRef() */
        ArrayOfEnumMLRef(ArrayOfBasicEnumML &);
        /** See @ref ArrayOfEnumMLRef() */
        ArrayOfEnumMLRef(ArrayOfBasicEnumMLRef &);
        /** See @ref ArrayOfEnumMLRef() */
        ArrayOfEnumMLRef(ArrayOfEnumMLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumMLRef<EN>, ArrayOfEnumML<EN>);
        /** @endcond */
    protected:
        friend class ArrayOfEnumML<EN>;
        explicit ArrayOfEnumMLRef(const UTL_NO_ARGS &) : ArrayOfEnumML<EN>(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfEnumSRef */
    template<typename EN>
    class ArrayOfEnumSRef : public ArrayOfEnumS<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfEnumSRef(ArrayOfEnumS<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfEnumS<EN>.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumSRef(ArrayOfEnumSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumSRef(ArrayOfBasicEnumS&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumS.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumSRef(ArrayOfBasicEnumSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumSRef.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumSRef(const ArrayOfEnumSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfEnumSRef(ArrayOfEnumS<EN> &);
        /** See @ref ArrayOfEnumSRef() */
        ArrayOfEnumSRef(ArrayOfEnumSRef &);
        /** See @ref ArrayOfEnumSRef() */
        ArrayOfEnumSRef(ArrayOfBasicEnumS &);
        /** See @ref ArrayOfEnumSRef() */
        ArrayOfEnumSRef(ArrayOfBasicEnumSRef &);
        /** See @ref ArrayOfEnumSRef() */
        ArrayOfEnumSRef(ArrayOfEnumSRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumSRef<EN>, ArrayOfEnumS<EN>);
        /** @endcond */
    protected:
        friend class ArrayOfEnumS<EN>;
        explicit ArrayOfEnumSRef(const UTL_NO_ARGS &) : ArrayOfEnumS<EN>(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfEnumS1DRef */
    template<typename EN>
    class ArrayOfEnumS1DRef : public ArrayOfEnumS1D<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfEnumS1DRef(ArrayOfEnumS1<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfEnumS1<EN>.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumS1DRef(ArrayOfEnumS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumS1DRef(ArrayOfBasicEnumS1&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumS1.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumS1DRef(ArrayOfBasicEnumS1Ref&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumS1Ref.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumS1DRef(const ArrayOfEnumS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfEnumS1DRef(ArrayOfEnumS1D<EN> &);
        /** See @ref ArrayOfEnumS1DRef() */
        ArrayOfEnumS1DRef(ArrayOfEnumS1DRef &);
        /** See @ref ArrayOfEnumS1DRef() */
        ArrayOfEnumS1DRef(ArrayOfBasicEnumS1D &);
        /** See @ref ArrayOfEnumS1DRef() */
        ArrayOfEnumS1DRef(ArrayOfBasicEnumS1DRef &);
        /** See @ref ArrayOfEnumS1DRef() */
        ArrayOfEnumS1DRef(ArrayOfEnumS1DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumS1DRef<EN>, ArrayOfEnumS1D<EN>);
        /** @endcond */
    protected:
        friend class ArrayOfEnumS1D<EN>;
        explicit ArrayOfEnumS1DRef(const UTL_NO_ARGS &) : ArrayOfEnumS1D<EN>(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfEnumS2DRef */
    template<typename EN>
    class ArrayOfEnumS2DRef : public ArrayOfEnumS2D<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfEnumS2DRef(ArrayOfEnumS2D<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfEnumS2D<EN>.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumS2DRef(ArrayOfEnumS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumS2DRef(ArrayOfBasicEnumS2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumS2D.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumS2DRef(ArrayOfBasicEnumS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumS2DRef.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumS2DRef(const ArrayOfEnumS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfEnumS2DRef(ArrayOfEnumS2D<EN> &);
        /** See @ref ArrayOfEnumS2DRef() */
        ArrayOfEnumS2DRef(ArrayOfEnumS2DRef &);
        /** See @ref ArrayOfEnumS2DRef() */
        ArrayOfEnumS2DRef(ArrayOfBasicEnumS2D &);
        /** See @ref ArrayOfEnumS2DRef() */
        ArrayOfEnumS2DRef(ArrayOfBasicEnumS2DRef &);
        /** See @ref ArrayOfEnumS2DRef() */
        ArrayOfEnumS2DRef(ArrayOfEnumS2DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumS2DRef<EN>, ArrayOfEnumS2D<EN>);
        /** @endcond */
    protected:
        friend class ArrayOfEnumS2D<EN>;
        explicit ArrayOfEnumS2DRef(const UTL_NO_ARGS &) : ArrayOfEnumS2D<EN>(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfEnumS3DRef */
    template<typename EN>
    class ArrayOfEnumS3DRef : public ArrayOfEnumS3D<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfEnumS3DRef(ArrayOfEnumS3D<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfEnumS3D<EN>.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumS3DRef(ArrayOfEnumS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumS3DRef(ArrayOfBasicEnumS3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumS3D.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumS3DRef(ArrayOfBasicEnumS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumS3DRef.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumS3DRef(const ArrayOfEnumS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfEnumS3DRef(ArrayOfEnumS3D<EN> &);
        /** See @ref ArrayOfEnumS3DRef() */
        ArrayOfEnumS3DRef(ArrayOfEnumS3DRef &);
        /** See @ref ArrayOfEnumS3DRef() */
        ArrayOfEnumS3DRef(ArrayOfBasicEnumS3D &);
        /** See @ref ArrayOfEnumS3DRef() */
        ArrayOfEnumS3DRef(ArrayOfBasicEnumS3DRef &);
        /** See @ref ArrayOfEnumS3DRef() */
        ArrayOfEnumS3DRef(ArrayOfEnumS3DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumS3DRef<EN>, ArrayOfEnumS3D<EN>);
        /** @endcond */
    protected:
        friend class ArrayOfEnumS3D<EN>;
        explicit ArrayOfEnumS3DRef(const UTL_NO_ARGS &) : ArrayOfEnumS3D<EN>(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfEnumSLRef */
    template<typename EN>
    class ArrayOfEnumSLRef : public ArrayOfEnumSL<EN>
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfEnumSLRef(ArrayOfEnumSL<EN>&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfEnumSL<EN>.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumSLRef(ArrayOfEnumSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumSLRef(ArrayOfBasicEnumSL&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumSL.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumSLRef(ArrayOfBasicEnumSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfBasicEnumSLRef.  }
          @endrow
          @startrow
             @cell{ ArrayOfEnumSLRef(const ArrayOfEnumSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfEnumSLRef(ArrayOfEnumSL<EN> &);
        /** See @ref ArrayOfEnumSLRef() */
        ArrayOfEnumSLRef(ArrayOfEnumSLRef &);
        /** See @ref ArrayOfEnumSLRef() */
        ArrayOfEnumSLRef(ArrayOfBasicEnumSL &);
        /** See @ref ArrayOfEnumSLRef() */
        ArrayOfEnumSLRef(ArrayOfBasicEnumSLRef &);
        /** See @ref ArrayOfEnumSLRef() */
        ArrayOfEnumSLRef(ArrayOfEnumSLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumSLRef<EN>, ArrayOfEnumSL<EN>);
        /** @endcond */
    protected:
        friend class ArrayOfEnumSL<EN>;
        explicit ArrayOfEnumSLRef(const UTL_NO_ARGS &) : ArrayOfEnumSL<EN>(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfFloatMRef */
    class ArrayOfFloatMRef : public ArrayOfFloatM
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfFloatMRef(ArrayOfFloatM&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfFloatM.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatMRef(ArrayOfFloatMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatMRef(const ArrayOfFloatMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfFloatMRef(ArrayOfFloatM &);
        /** See @ref ArrayOfFloatMRef() */
        ArrayOfFloatMRef(ArrayOfFloatMRef &);
        /** See @ref ArrayOfFloatMRef() */
        ArrayOfFloatMRef(ArrayOfFloatMRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatMRef, ArrayOfFloatM);
        /** @endcond */
    protected:
        friend class ArrayOfFloatM;
        explicit ArrayOfFloatMRef(const UTL_NO_ARGS &) : ArrayOfFloatM(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfFloatM1DRef */
    class ArrayOfFloatM1DRef : public ArrayOfFloatM1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfFloatM1DRef(ArrayOfFloatM1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfFloatM1D.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatM1DRef(ArrayOfFloatM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatM1DRef(const ArrayOfFloatM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfFloatM1DRef(ArrayOfFloatM1D &);
        /** See @ref ArrayOfFloatM1DRef() */
        ArrayOfFloatM1DRef(ArrayOfFloatM1DRef &);
        /** See @ref ArrayOfFloatM1DRef() */
        ArrayOfFloatM1DRef(ArrayOfFloatM1DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatM1DRef, ArrayOfFloatM1D);
        /** @endcond */
    protected:
        friend class ArrayOfFloatM1D;
        explicit ArrayOfFloatM1DRef(const UTL_NO_ARGS &) : ArrayOfFloatM1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfFloatM2DRef */
    class ArrayOfFloatM2DRef : public ArrayOfFloatM2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfFloatM2DRef(ArrayOfFloatM2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfFloatM2D.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatM2DRef(ArrayOfFloatM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatM2DRef(const ArrayOfFloatM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfFloatM2DRef(ArrayOfFloatM2D &);
        /** See @ref ArrayOfFloatM2DRef() */
        ArrayOfFloatM2DRef(ArrayOfFloatM2DRef &);
        /** See @ref ArrayOfFloatM2DRef() */
        ArrayOfFloatM2DRef(ArrayOfFloatM2DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatM2DRef, ArrayOfFloatM2D);
        /** @endcond */
    protected:
        friend class ArrayOfFloatM2D;
        explicit ArrayOfFloatM2DRef(const UTL_NO_ARGS &) : ArrayOfFloatM2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfFloatM3DRef */
    class ArrayOfFloatM3DRef : public ArrayOfFloatM3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfFloatM3DRef(ArrayOfFloatM3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfFloatM3D.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatM3DRef(ArrayOfFloatM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatM3DRef(const ArrayOfFloatM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfFloatM3DRef(ArrayOfFloatM3D &);
        /** See @ref ArrayOfFloatM3DRef() */
        ArrayOfFloatM3DRef(ArrayOfFloatM3DRef &);
        /** See @ref ArrayOfFloatM3DRef() */
        ArrayOfFloatM3DRef(ArrayOfFloatM3DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatM3DRef, ArrayOfFloatM3D);
        /** @endcond */
    protected:
        friend class ArrayOfFloatM3D;
        explicit ArrayOfFloatM3DRef(const UTL_NO_ARGS &) : ArrayOfFloatM3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfFloatMLRef */
    class ArrayOfFloatMLRef : public ArrayOfFloatML
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfFloatMLRef(ArrayOfFloatML&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfFloatML.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatMLRef(ArrayOfFloatMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatMLRef(const ArrayOfFloatMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfFloatMLRef(ArrayOfFloatML &);
        /** See @ref ArrayOfFloatMLRef() */
        ArrayOfFloatMLRef(ArrayOfFloatMLRef &);
        /** See @ref ArrayOfFloatMLRef() */
        ArrayOfFloatMLRef(ArrayOfFloatMLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatMLRef, ArrayOfFloatML);
        /** @endcond */
    protected:
        friend class ArrayOfFloatML;
        explicit ArrayOfFloatMLRef(const UTL_NO_ARGS &) : ArrayOfFloatML(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfFloatSRef */
    class ArrayOfFloatSRef : public ArrayOfFloatS
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfFloatSRef(ArrayOfFloatS&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfFloatS.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatSRef(ArrayOfFloatSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatSRef(const ArrayOfFloatSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfFloatSRef(ArrayOfFloatS &);
        /** See @ref ArrayOfFloatSRef() */
        ArrayOfFloatSRef(ArrayOfFloatSRef &);
        /** See @ref ArrayOfFloatSRef() */
        ArrayOfFloatSRef(ArrayOfFloatSRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatSRef, ArrayOfFloatS);
        /** @endcond */
    protected:
        friend class ArrayOfFloatS;
        explicit ArrayOfFloatSRef(const UTL_NO_ARGS &) : ArrayOfFloatS(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfFloatS1DRef */
    class ArrayOfFloatS1DRef : public ArrayOfFloatS1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfFloatS1DRef(ArrayOfFloatS1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfFloatS1D.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatS1DRef(ArrayOfFloatS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatS1DRef(const ArrayOfFloatS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfFloatS1DRef(ArrayOfFloatS1D &);
        /** See @ref ArrayOfFloatS1DRef() */
        ArrayOfFloatS1DRef(ArrayOfFloatS1DRef &);
        /** See @ref ArrayOfFloatS1DRef() */
        ArrayOfFloatS1DRef(ArrayOfFloatS1DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatS1DRef, ArrayOfFloatS1D);
        /** @endcond */
    protected:
        friend class ArrayOfFloatS1D;
        explicit ArrayOfFloatS1DRef(const UTL_NO_ARGS &) : ArrayOfFloatS1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfFloatS2DRef */
    class ArrayOfFloatS2DRef : public ArrayOfFloatS2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfFloatS2DRef(ArrayOfFloatS2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfFloatS2D.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatS2DRef(ArrayOfFloatS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatS2DRef(const ArrayOfFloatS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfFloatS2DRef(ArrayOfFloatS2D &);
        /** See @ref ArrayOfFloatS2DRef() */
        ArrayOfFloatS2DRef(ArrayOfFloatS2DRef &);
        /** See @ref ArrayOfFloatS2DRef() */
        ArrayOfFloatS2DRef(ArrayOfFloatS2DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatS2DRef, ArrayOfFloatS2D);
        /** @endcond */
    protected:
        friend class ArrayOfFloatS2D;
        explicit ArrayOfFloatS2DRef(const UTL_NO_ARGS &) : ArrayOfFloatS2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfFloatS3DRef */
    class ArrayOfFloatS3DRef : public ArrayOfFloatS3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfFloatS3DRef(ArrayOfFloatS3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfFloatS3DRef.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatS3DRef(ArrayOfFloatS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatS3DRef(const ArrayOfFloatS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfFloatS3DRef(ArrayOfFloatS3D &);
        /** See @ref ArrayOfFloatS3DRef() */
        ArrayOfFloatS3DRef(ArrayOfFloatS3DRef &);
        /** See @ref ArrayOfFloatS3DRef() */
        ArrayOfFloatS3DRef(ArrayOfFloatS3DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatS3DRef, ArrayOfFloatS3D);
        /** @endcond */
    protected:
        friend class ArrayOfFloatS3D;
        explicit ArrayOfFloatS3DRef(const UTL_NO_ARGS &) : ArrayOfFloatS3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfFloatSLRef */
    class ArrayOfFloatSLRef : public ArrayOfFloatSL
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfFloatSLRef(ArrayOfFloatSL&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfFloatSL.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatSLRef(ArrayOfFloatSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfFloatSLRef(const ArrayOfFloatSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfFloatSLRef(ArrayOfFloatSL &);
        /** See @ref ArrayOfFloatSLRef() */
        ArrayOfFloatSLRef(ArrayOfFloatSLRef &);
        /** See @ref ArrayOfFloatSLRef() */
        ArrayOfFloatSLRef(ArrayOfFloatSLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatSLRef, ArrayOfFloatSL);
        /** @endcond */
    protected:
        friend class ArrayOfFloatSL;
        explicit ArrayOfFloatSLRef(const UTL_NO_ARGS &) : ArrayOfFloatSL(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfIntMRef */
    class ArrayOfIntMRef : public ArrayOfIntM
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfIntMRef(ArrayOfIntM&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfIntM.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntMRef(ArrayOfIntMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntMRef(const ArrayOfIntMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfIntMRef(ArrayOfIntM &);
        /** See @ref ArrayOfIntMRef() */
        ArrayOfIntMRef(ArrayOfIntMRef &);
        /** See @ref ArrayOfIntMRef() */
        ArrayOfIntMRef(ArrayOfIntMRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfIntMRef, ArrayOfIntM);
        /** @endcond */
    protected:
        friend class ArrayOfIntM;
        explicit ArrayOfIntMRef(const UTL_NO_ARGS &) : ArrayOfIntM(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfIntM1DRef */
    class ArrayOfIntM1DRef : public ArrayOfIntM1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfIntM1DRef(ArrayOfIntM1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfIntM1D.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntM1DRef(ArrayOfIntM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntM1DRef(const ArrayOfIntM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfIntM1DRef(ArrayOfIntM1D &);
        /** See @ref ArrayOfIntM1DRef() */
        ArrayOfIntM1DRef(ArrayOfIntM1DRef &);
        /** See @ref ArrayOfIntM1DRef() */
        ArrayOfIntM1DRef(ArrayOfIntM1DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfIntM1DRef, ArrayOfIntM1D);
        /** @endcond */
    protected:
        friend class ArrayOfIntM1D;
        explicit ArrayOfIntM1DRef(const UTL_NO_ARGS &) : ArrayOfIntM1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfIntM2DRef */
    class ArrayOfIntM2DRef : public ArrayOfIntM2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfIntM2DRef(ArrayOfIntM2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfIntM2D.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntM2DRef(ArrayOfIntM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntM2DRef(const ArrayOfIntM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfIntM2DRef(ArrayOfIntM2D &);
        /** See @ref ArrayOfIntM2DRef() */
        ArrayOfIntM2DRef(ArrayOfIntM2DRef &);
        /** See @ref ArrayOfIntM2DRef() */
        ArrayOfIntM2DRef(ArrayOfIntM2DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfIntM2DRef, ArrayOfIntM2D);
        /** @endcond */
    protected:
        friend class ArrayOfIntM2D;
        explicit ArrayOfIntM2DRef(const UTL_NO_ARGS &) : ArrayOfIntM2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfIntM3DRef */
    class ArrayOfIntM3DRef : public ArrayOfIntM3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfIntM3DRef(ArrayOfIntM3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfIntM3D.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntM3DRef(ArrayOfIntM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntM3DRef(const ArrayOfIntM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfIntM3DRef(ArrayOfIntM3D &);
        /** See @ref ArrayOfIntM3DRef() */
        ArrayOfIntM3DRef(ArrayOfIntM3DRef &);
        /** See @ref ArrayOfIntM3DRef() */
        ArrayOfIntM3DRef(ArrayOfIntM3DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfIntM3DRef, ArrayOfIntM3D);
        /** @endcond */
    protected:
        friend class ArrayOfIntM3D;
        explicit ArrayOfIntM3DRef(const UTL_NO_ARGS &) : ArrayOfIntM3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfIntMLRef */
    class ArrayOfIntMLRef : public ArrayOfIntML
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfIntMLRef(ArrayOfIntML&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfIntML.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntMLRef(ArrayOfIntMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntMLRef(const ArrayOfIntMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfIntMLRef(ArrayOfIntML &);
        /** See @ref ArrayOfIntMLRef() */
        ArrayOfIntMLRef(ArrayOfIntMLRef &);
        /** See @ref ArrayOfIntMLRef() */
        ArrayOfIntMLRef(ArrayOfIntMLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfIntMLRef, ArrayOfIntML);
        /** @endcond */
    protected:
        friend class ArrayOfIntML;
        explicit ArrayOfIntMLRef(const UTL_NO_ARGS &) : ArrayOfIntML(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfIntSRef */
    class ArrayOfIntSRef : public ArrayOfIntS
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfIntSRef(ArrayOfIntS&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfIntS.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntSRef(ArrayOfIntSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntSRef(const ArrayOfIntSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfIntSRef(ArrayOfIntS &);
        /** See @ref ArrayOfIntSRef() */
        ArrayOfIntSRef(ArrayOfIntSRef &);
        /** See @ref ArrayOfIntSRef() */
        ArrayOfIntSRef(ArrayOfIntSRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfIntSRef, ArrayOfIntS);
        /** @endcond */
    protected:
        friend class ArrayOfIntS;
        explicit ArrayOfIntSRef(const UTL_NO_ARGS &) : ArrayOfIntS(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfIntS1DRef */
    class ArrayOfIntS1DRef : public ArrayOfIntS1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfIntS1DRef(ArrayOfIntS1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfIntS1D.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntS1DRef(ArrayOfIntS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntS1DRef(const ArrayOfIntS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfIntS1DRef(ArrayOfIntS1D &);
        /** See @ref ArrayOfIntS1DRef() */
        ArrayOfIntS1DRef(ArrayOfIntS1DRef &);
        /** See @ref ArrayOfIntS1DRef() */
        ArrayOfIntS1DRef(ArrayOfIntS1DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfIntS1DRef, ArrayOfIntS1D);
        /** @endcond */
    protected:
        friend class ArrayOfIntS1D;
        explicit ArrayOfIntS1DRef(const UTL_NO_ARGS &) : ArrayOfIntS1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfIntS2DRef */
    class ArrayOfIntS2DRef : public ArrayOfIntS2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfIntS2DRef(ArrayOfIntS2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfIntS2D.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntS2DRef(ArrayOfIntS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntS2DRef(const ArrayOfIntS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfIntS2DRef(ArrayOfIntS2D &);
        /** See @ref ArrayOfIntS2DRef() */
        ArrayOfIntS2DRef(ArrayOfIntS2DRef &);
        /** See @ref ArrayOfIntS2DRef() */
        ArrayOfIntS2DRef(ArrayOfIntS2DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfIntS2DRef, ArrayOfIntS2D);
        /** @endcond */
    protected:
        friend class ArrayOfIntS2D;
        explicit ArrayOfIntS2DRef(const UTL_NO_ARGS &) : ArrayOfIntS2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfIntS3DRef */
    class ArrayOfIntS3DRef : public ArrayOfIntS3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfIntS3DRef(ArrayOfIntS3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfIntS3D.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntS3DRef(ArrayOfIntS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntS3DRef(const ArrayOfIntS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfIntS3DRef(ArrayOfIntS3D &);
        /** See @ref ArrayOfIntS3DRef() */
        ArrayOfIntS3DRef(ArrayOfIntS3DRef &);
        /** See @ref ArrayOfIntS3DRef() */
        ArrayOfIntS3DRef(ArrayOfIntS3DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfIntS3DRef, ArrayOfIntS3D);
        /** @endcond */
    protected:
        friend class ArrayOfIntS3D;
        explicit ArrayOfIntS3DRef(const UTL_NO_ARGS &) : ArrayOfIntS3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfIntSLRef */
    class ArrayOfIntSLRef : public ArrayOfIntSL
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfIntSLRef(ArrayOfIntSL&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfIntSL.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntSLRef(ArrayOfIntSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfIntSLRef(const ArrayOfIntSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfIntSLRef(ArrayOfIntSL &);
        /** See @ref ArrayOfIntSLRef() */
        ArrayOfIntSLRef(ArrayOfIntSLRef &);
        /** See @ref ArrayOfIntSLRef() */
        ArrayOfIntSLRef(ArrayOfIntSLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfIntSLRef, ArrayOfIntSL);
        /** @endcond */
    protected:
        friend class ArrayOfIntSL;
        explicit ArrayOfIntSLRef(const UTL_NO_ARGS &) : ArrayOfIntSL(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfObjectMRef */
    class ArrayOfObjectMRef : public ArrayOfObjectM
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfObjectMRef(ArrayOfObjectM&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfObjectM.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectMRef(ArrayOfObjectMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectMRef(const ArrayOfObjectMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfObjectMRef(ArrayOfObjectM &);
        /** See @ref ArrayOfObjectMRef() */
        ArrayOfObjectMRef(ArrayOfObjectMRef &);
        /** See @ref ArrayOfObjectMRef() */
        ArrayOfObjectMRef(ArrayOfObjectMRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectMRef, ArrayOfObjectM);
        /** @endcond */
    protected:
        friend class ArrayOfObjectM;
        explicit ArrayOfObjectMRef(const UTL_NO_ARGS &) : ArrayOfObjectM(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfObjectM1DRef */
    class ArrayOfObjectM1DRef : public ArrayOfObjectM1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfObjectM1DRef(ArrayOfObjectM1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfObjectM1D.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectM1DRef(ArrayOfObjectM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectM1DRef(const ArrayOfObjectM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfObjectM1DRef(ArrayOfObjectM1D &);
        /** See @ref ArrayOfObjectM1DRef() */
        ArrayOfObjectM1DRef(ArrayOfObjectM1DRef &);
        /** See @ref ArrayOfObjectM1DRef() */
        ArrayOfObjectM1DRef(ArrayOfObjectM1DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectM1DRef, ArrayOfObjectM1D);
        /** @endcond */
    protected:
        friend class ArrayOfObjectM1D;
        explicit ArrayOfObjectM1DRef(const UTL_NO_ARGS &) : ArrayOfObjectM1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfObjectM2DRef */
    class ArrayOfObjectM2DRef : public ArrayOfObjectM2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfObjectM2DRef(ArrayOfObjectM2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfObjectM2D.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectM2DRef(ArrayOfObjectM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectM2DRef(const ArrayOfObjectM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfObjectM2DRef(ArrayOfObjectM2D &);
        /** See @ref ArrayOfObjectM2DRef() */
        ArrayOfObjectM2DRef(ArrayOfObjectM2DRef &);
        /** See @ref ArrayOfObjectM2DRef() */
        ArrayOfObjectM2DRef(ArrayOfObjectM2DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectM2DRef, ArrayOfObjectM2D);
        /** @endcond */
    protected:
        friend class ArrayOfObjectM2D;
        explicit ArrayOfObjectM2DRef(const UTL_NO_ARGS &) : ArrayOfObjectM2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfObjectM3DRef */
    class ArrayOfObjectM3DRef : public ArrayOfObjectM3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfObjectM3DRef(ArrayOfObjectM3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfObjectM3D.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectM3DRef(ArrayOfObjectM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectM3DRef(const ArrayOfObjectM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfObjectM3DRef(ArrayOfObjectM3D &);
        /** See @ref ArrayOfObjectM3DRef() */
        ArrayOfObjectM3DRef(ArrayOfObjectM3DRef &);
        /** See @ref ArrayOfObjectM3DRef() */
        ArrayOfObjectM3DRef(ArrayOfObjectM3DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectM3DRef, ArrayOfObjectM3D);
        /** @endcond */
    protected:
        friend class ArrayOfObjectM3D;
        explicit ArrayOfObjectM3DRef(const UTL_NO_ARGS &) : ArrayOfObjectM3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfObjectMLRef */
    class ArrayOfObjectMLRef : public ArrayOfObjectML
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfObjectMLRef(ArrayOfObjectML&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfObjectML.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectMLRef(ArrayOfObjectMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectMLRef(const ArrayOfObjectMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfObjectMLRef(ArrayOfObjectML &);
        /** See @ref ArrayOfObjectMLRef() */
        ArrayOfObjectMLRef(ArrayOfObjectMLRef &);
        /** See @ref ArrayOfObjectMLRef() */
        ArrayOfObjectMLRef(ArrayOfObjectMLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectMLRef, ArrayOfObjectML);
        /** @endcond */
    protected:
        friend class ArrayOfObjectML;
        explicit ArrayOfObjectMLRef(const UTL_NO_ARGS &) : ArrayOfObjectML(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfObjectSRef */
    class ArrayOfObjectSRef : public ArrayOfObjectS
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfObjectSRef(ArrayOfObjectS&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfObjectS.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectSRef(ArrayOfObjectSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectSRef(const ArrayOfObjectSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfObjectSRef(ArrayOfObjectS &);
        /** See @ref ArrayOfObjectSRef() */
        ArrayOfObjectSRef(ArrayOfObjectSRef &);
        /** See @ref ArrayOfObjectSRef() */
        ArrayOfObjectSRef(ArrayOfObjectSRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectSRef, ArrayOfObjectS);
        /** @endcond */
    protected:
        friend class ArrayOfObjectS;
        explicit ArrayOfObjectSRef(const UTL_NO_ARGS &) : ArrayOfObjectS(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfObjectS1DRef */
    class ArrayOfObjectS1DRef : public ArrayOfObjectS1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfObjectS1DRef(ArrayOfObjectS1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfObjectS1D.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectS1DRef(ArrayOfObjectS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectS1DRef(const ArrayOfObjectS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfObjectS1DRef(ArrayOfObjectS1D &);
        /** See @ref ArrayOfObjectS1DRef() */
        ArrayOfObjectS1DRef(ArrayOfObjectS1DRef &);
        /** See @ref ArrayOfObjectS1DRef() */
        ArrayOfObjectS1DRef(ArrayOfObjectS1DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectS1DRef, ArrayOfObjectS1D);
        /** @endcond */
    protected:
        friend class ArrayOfObjectS1D;
        explicit ArrayOfObjectS1DRef(const UTL_NO_ARGS &) : ArrayOfObjectS1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfObjectS2DRef */
    class ArrayOfObjectS2DRef : public ArrayOfObjectS2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfObjectS2DRef(ArrayOfObjectS2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfObjectS2D.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectS2DRef(ArrayOfObjectS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectS2DRef(const ArrayOfObjectS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfObjectS2DRef(ArrayOfObjectS2D &);
        /** See @ref ArrayOfObjectS2DRef() */
        ArrayOfObjectS2DRef(ArrayOfObjectS2DRef &);
        /** See @ref ArrayOfObjectS2DRef() */
        ArrayOfObjectS2DRef(ArrayOfObjectS2DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectS2DRef, ArrayOfObjectS2D);
        /** @endcond */
    protected:
        friend class ArrayOfObjectS2D;
        explicit ArrayOfObjectS2DRef(const UTL_NO_ARGS &) : ArrayOfObjectS2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfObjectS3DRef */
    class ArrayOfObjectS3DRef : public ArrayOfObjectS3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfObjectS3DRef(ArrayOfObjectS3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfObjectS3D.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectS3DRef(ArrayOfObjectS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectS3DRef(const ArrayOfObjectS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfObjectS3DRef(ArrayOfObjectS3D &);
        /** See @ref ArrayOfObjectS3DRef() */
        ArrayOfObjectS3DRef(ArrayOfObjectS3DRef &);
        /** See @ref ArrayOfObjectS3DRef() */
        ArrayOfObjectS3DRef(ArrayOfObjectS3DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectS3DRef, ArrayOfObjectS3D);
        /** @endcond */
    protected:
        friend class ArrayOfObjectS3D;
        explicit ArrayOfObjectS3DRef(const UTL_NO_ARGS &) : ArrayOfObjectS3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfObjectSLRef */
    class ArrayOfObjectSLRef : public ArrayOfObjectSL
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfObjectSLRef(ArrayOfObjectSL&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfObjectSL.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectSLRef(ArrayOfObjectSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfObjectSLRef(const ArrayOfObjectSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfObjectSLRef(ArrayOfObjectSL &);
        /** See @ref ArrayOfObjectSLRef() */
        ArrayOfObjectSLRef(ArrayOfObjectSLRef &);
        /** See @ref ArrayOfObjectSLRef() */
        ArrayOfObjectSLRef(ArrayOfObjectSLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectSLRef, ArrayOfObjectSL);
        /** @endcond */
    protected:
        friend class ArrayOfObjectSL;
        explicit ArrayOfObjectSLRef(const UTL_NO_ARGS &) : ArrayOfObjectSL(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfPinMRef */
    class ArrayOfPinMRef : public ArrayOfPinM
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfPinMRef(ArrayOfPinM&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfPinM.  }
          @endrow
          @startrow
             @cell{ ArrayOfPinMRef(ArrayOfPinMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfPinMRef(const ArrayOfPinMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfPinMRef(ArrayOfPinM &);
        /** See @ref ArrayOfPinMRef() */
        ArrayOfPinMRef(ArrayOfPinMRef &);
        /** See @ref ArrayOfPinMRef() */
        ArrayOfPinMRef(ArrayOfPinMRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfPinMRef, ArrayOfPinM);
        /** @endcond */
    protected:
        friend class ArrayOfPinM;
        explicit ArrayOfPinMRef(const UTL_NO_ARGS &) : ArrayOfPinM(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfPinMLRef */
    class ArrayOfPinMLRef : public ArrayOfPinML
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfPinMLRef(ArrayOfPinML&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfPinML.  }
          @endrow
          @startrow
             @cell{ ArrayOfPinMLRef(ArrayOfPinMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfPinMLRef(const ArrayOfPinMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfPinMLRef(ArrayOfPinML &);
        /** See @ref ArrayOfPinMLRef() */
        ArrayOfPinMLRef(ArrayOfPinMLRef &);
        /** See @ref ArrayOfPinMLRef() */
        ArrayOfPinMLRef(ArrayOfPinMLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfPinMLRef, ArrayOfPinML);
        /** @endcond */
    protected:
        friend class ArrayOfPinML;
        explicit ArrayOfPinMLRef(const UTL_NO_ARGS &) : ArrayOfPinML(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfStringMRef */
    class ArrayOfStringMRef : public ArrayOfStringM
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfStringMRef(ArrayOfStringM&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfStringM.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringMRef(ArrayOfStringMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringMRef(const ArrayOfStringMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfStringMRef(ArrayOfStringM &);
        /** See @ref ArrayOfStringMRef() */
        ArrayOfStringMRef(ArrayOfStringMRef &);
        /** See @ref ArrayOfStringMRef() */
        ArrayOfStringMRef(ArrayOfStringMRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfStringMRef, ArrayOfStringM);
        /** @endcond */
    protected:
        friend class ArrayOfStringM;
        explicit ArrayOfStringMRef(const UTL_NO_ARGS &) : ArrayOfStringM(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfStringM1DRef */
    class ArrayOfStringM1DRef : public ArrayOfStringM1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfStringM1DRef(ArrayOfStringM1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfStringM1D.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringM1DRef(ArrayOfStringM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringM1DRef(const ArrayOfStringM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfStringM1DRef(ArrayOfStringM1D &);
        /** See @ref ArrayOfStringM1DRef() */
        ArrayOfStringM1DRef(ArrayOfStringM1DRef &);
        /** See @ref ArrayOfStringM1DRef() */
        ArrayOfStringM1DRef(ArrayOfStringM1DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfStringM1DRef, ArrayOfStringM1D);
        /** @endcond */
    protected:
        friend class ArrayOfStringM1D;
        explicit ArrayOfStringM1DRef(const UTL_NO_ARGS &) : ArrayOfStringM1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfStringM2DRef */
    class ArrayOfStringM2DRef : public ArrayOfStringM2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfStringM2DRef(ArrayOfStringM2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfStringM2D.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringM2DRef(ArrayOfStringM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringM2DRef(const ArrayOfStringM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfStringM2DRef(ArrayOfStringM2D &);
        /** See @ref ArrayOfStringM2DRef() */
        ArrayOfStringM2DRef(ArrayOfStringM2DRef &);
        /** See @ref ArrayOfStringM2DRef() */
        ArrayOfStringM2DRef(ArrayOfStringM2DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfStringM2DRef, ArrayOfStringM2D);
        /** @endcond */
    protected:
        friend class ArrayOfStringM2D;
        explicit ArrayOfStringM2DRef(const UTL_NO_ARGS &) : ArrayOfStringM2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfStringM3DRef */
    class ArrayOfStringM3DRef : public ArrayOfStringM3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfStringM3DRef(ArrayOfStringM3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfStringM3D.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringM3DRef(ArrayOfStringM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringM3DRef(const ArrayOfStringM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfStringM3DRef(ArrayOfStringM3D &);
        /** See @ref ArrayOfStringM3DRef() */
        ArrayOfStringM3DRef(ArrayOfStringM3DRef &);
        /** See @ref ArrayOfStringM3DRef() */
        ArrayOfStringM3DRef(ArrayOfStringM3DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfStringM3DRef, ArrayOfStringM3D);
        /** @endcond */
    protected:
        friend class ArrayOfStringM3D;
        explicit ArrayOfStringM3DRef(const UTL_NO_ARGS &) : ArrayOfStringM3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfStringMLRef */
    class ArrayOfStringMLRef : public ArrayOfStringML
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfStringMLRef(ArrayOfStringML&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfStringML.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringMLRef(ArrayOfStringMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringMLRef(const ArrayOfStringMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfStringMLRef(ArrayOfStringML &);
        /** See @ref ArrayOfStringMLRef() */
        ArrayOfStringMLRef(ArrayOfStringMLRef &);
        /** See @ref ArrayOfStringMLRef() */
        ArrayOfStringMLRef(ArrayOfStringMLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfStringMLRef, ArrayOfStringML);
        /** @endcond */
    protected:
        friend class ArrayOfStringML;
        explicit ArrayOfStringMLRef(const UTL_NO_ARGS &) : ArrayOfStringML(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfStringSRef */
    class ArrayOfStringSRef : public ArrayOfStringS
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfStringSRef(ArrayOfStringS&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfStringS.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringSRef(ArrayOfStringS&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringSRef(const ArrayOfStringSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfStringSRef(ArrayOfStringS &);
        /** See @ref ArrayOfStringSRef() */
        ArrayOfStringSRef(ArrayOfStringSRef &);
        /** See @ref ArrayOfStringSRef() */
        ArrayOfStringSRef(ArrayOfStringSRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfStringSRef, ArrayOfStringS);
        /** @endcond */
    protected:
        friend class ArrayOfStringS;
        explicit ArrayOfStringSRef(const UTL_NO_ARGS &) : ArrayOfStringS(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfStringS1DRef */
    class ArrayOfStringS1DRef : public ArrayOfStringS1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfStringS1DRef(ArrayOfStringS1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfStringS1D.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringS1DRef(ArrayOfStringS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringS1DRef(const ArrayOfStringS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfStringS1DRef(ArrayOfStringS1D &);
        /** See @ref ArrayOfStringS1DRef() */
        ArrayOfStringS1DRef(ArrayOfStringS1DRef &);
        /** See @ref ArrayOfStringS1DRef() */
        ArrayOfStringS1DRef(ArrayOfStringS1DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfStringS1DRef, ArrayOfStringS1D);
        /** @endcond */
    protected:
        friend class ArrayOfStringS1D;
        explicit ArrayOfStringS1DRef(const UTL_NO_ARGS &) : ArrayOfStringS1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfStringS2DRef */
    class ArrayOfStringS2DRef : public ArrayOfStringS2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfStringS2DRef(ArrayOfStringS2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfStringS2D.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringS2DRef(ArrayOfStringS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringS2DRef(const ArrayOfStringS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfStringS2DRef(ArrayOfStringS2D &);
        /** See @ref ArrayOfStringS2DRef() */
        ArrayOfStringS2DRef(ArrayOfStringS2DRef &);
        /** See @ref ArrayOfStringS2DRef() */
        ArrayOfStringS2DRef(ArrayOfStringS2DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfStringS2DRef, ArrayOfStringS2D);
        /** @endcond */
    protected:
        friend class ArrayOfStringS2D;
        explicit ArrayOfStringS2DRef(const UTL_NO_ARGS &) : ArrayOfStringS2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfStringS3DRef */
    class ArrayOfStringS3DRef : public ArrayOfStringS3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfStringS3DRef(ArrayOfStringS3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfStringS3D.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringS3DRef(ArrayOfStringS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringS3DRef(const ArrayOfStringS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfStringS3DRef(ArrayOfStringS3D &);
        /** See @ref ArrayOfStringS3DRef() */
        ArrayOfStringS3DRef(ArrayOfStringS3DRef &);
        /** See @ref ArrayOfStringS3DRef() */
        ArrayOfStringS3DRef(ArrayOfStringS3DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfStringS3DRef, ArrayOfStringS3D);
        /** @endcond */
    protected:
        friend class ArrayOfStringS3D;
        explicit ArrayOfStringS3DRef(const UTL_NO_ARGS &) : ArrayOfStringS3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfStringSLRef */
    class ArrayOfStringSLRef : public ArrayOfStringSL
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfStringSLRef(ArrayOfStringSL&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfStringSL.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringSLRef(ArrayOfStringSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfStringSLRef(const ArrayOfStringSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfStringSLRef(ArrayOfStringSL &);
        /** See @ref ArrayOfStringSLRef() */
        ArrayOfStringSLRef(ArrayOfStringSLRef &);
        /** See @ref ArrayOfStringSLRef() */
        ArrayOfStringSLRef(ArrayOfStringSLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfStringSLRef, ArrayOfStringSL);
        /** @endcond */
    protected:
        friend class ArrayOfStringSL;
        explicit ArrayOfStringSLRef(const UTL_NO_ARGS &) : ArrayOfStringSL(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfUnsignedMRef */
    class ArrayOfUnsignedMRef : public ArrayOfUnsignedM
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfUnsignedMRef(ArrayOfUnsignedM&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfUnsignedM.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedMRef(ArrayOfUnsignedMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedMRef(const ArrayOfUnsignedMRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfUnsignedMRef(ArrayOfUnsignedM &);
        /** See @ref ArrayOfUnsignedMRef() */
        ArrayOfUnsignedMRef(ArrayOfUnsignedMRef &);
        /** See @ref ArrayOfUnsignedMRef() */
        ArrayOfUnsignedMRef(ArrayOfUnsignedMRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedMRef, ArrayOfUnsignedM);
        /** @endcond */
    protected:
        friend class ArrayOfUnsignedM;
        explicit ArrayOfUnsignedMRef(const UTL_NO_ARGS &) : ArrayOfUnsignedM(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfUnsignedM1DRef */
    class ArrayOfUnsignedM1DRef : public ArrayOfUnsignedM1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfUnsignedM1DRef(ArrayOfUnsignedM1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfUnsignedM1D.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedM1DRef(ArrayOfUnsignedM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedM1DRef(const ArrayOfUnsignedM1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfUnsignedM1DRef(ArrayOfUnsignedM1D &);
        /** See @ref ArrayOfUnsignedM1DRef() */
        ArrayOfUnsignedM1DRef(ArrayOfUnsignedM1DRef &);
        /** See @ref ArrayOfUnsignedM1DRef() */
        ArrayOfUnsignedM1DRef(ArrayOfUnsignedM1DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedM1DRef, ArrayOfUnsignedM1D);
        /** @endcond */
    protected:
        friend class ArrayOfUnsignedM1D;
        explicit ArrayOfUnsignedM1DRef(const UTL_NO_ARGS &) : ArrayOfUnsignedM1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfUnsignedM2DRef */
    class ArrayOfUnsignedM2DRef : public ArrayOfUnsignedM2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfUnsignedM2DRef(ArrayOfUnsignedM2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfUnsignedM2D.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedM2DRef(ArrayOfUnsignedM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedM2DRef(const ArrayOfUnsignedM2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfUnsignedM2DRef(ArrayOfUnsignedM2D &);
        /** See @ref ArrayOfUnsignedM2DRef() */
        ArrayOfUnsignedM2DRef(ArrayOfUnsignedM2DRef &);
        /** See @ref ArrayOfUnsignedM2DRef() */
        ArrayOfUnsignedM2DRef(ArrayOfUnsignedM2DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedM2DRef, ArrayOfUnsignedM2D);
        /** @endcond */
    protected:
        friend class ArrayOfUnsignedM2D;
        explicit ArrayOfUnsignedM2DRef(const UTL_NO_ARGS &) : ArrayOfUnsignedM2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfUnsignedM3DRef */
    class ArrayOfUnsignedM3DRef : public ArrayOfUnsignedM3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfUnsignedM3DRef(ArrayOfUnsignedM3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfUnsignedM3D.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedM3DRef(ArrayOfUnsignedM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedM3DRef(const ArrayOfUnsignedM3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfUnsignedM3DRef(ArrayOfUnsignedM3D &);
        /** See @ref ArrayOfUnsignedM3DRef() */
        ArrayOfUnsignedM3DRef(ArrayOfUnsignedM3DRef &);
        /** See @ref ArrayOfUnsignedM3DRef() */
        ArrayOfUnsignedM3DRef(ArrayOfUnsignedM3DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedM3DRef, ArrayOfUnsignedM3D);
        /** @endcond */
    protected:
        friend class ArrayOfUnsignedM3D;
        explicit ArrayOfUnsignedM3DRef(const UTL_NO_ARGS &) : ArrayOfUnsignedM3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfUnsignedMLRef */
    class ArrayOfUnsignedMLRef : public ArrayOfUnsignedML
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfUnsignedMLRef(ArrayOfUnsignedML&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfUnsignedML.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedMLRef(ArrayOfUnsignedMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedMLRef(const ArrayOfUnsignedMLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfUnsignedMLRef(ArrayOfUnsignedML &);
        /** See @ref ArrayOfUnsignedMLRef() */
        ArrayOfUnsignedMLRef(ArrayOfUnsignedMLRef &);
        /** See @ref ArrayOfUnsignedMLRef() */
        ArrayOfUnsignedMLRef(ArrayOfUnsignedMLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedMLRef, ArrayOfUnsignedML);
        /** @endcond */
    protected:
        friend class ArrayOfUnsignedML;
        explicit ArrayOfUnsignedMLRef(const UTL_NO_ARGS &) : ArrayOfUnsignedML(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfUnsignedSRef */
    class ArrayOfUnsignedSRef : public ArrayOfUnsignedS
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfUnsignedSRef(ArrayOfUnsignedS&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfUnsignedS.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedSRef(ArrayOfUnsignedSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedSRef(const ArrayOfUnsignedSRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfUnsignedSRef(ArrayOfUnsignedS &);
        /** See @ref ArrayOfUnsignedSRef() */
        ArrayOfUnsignedSRef(ArrayOfUnsignedSRef &);
        /** See @ref ArrayOfUnsignedSRef() */
        ArrayOfUnsignedSRef(ArrayOfUnsignedSRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedSRef, ArrayOfUnsignedS);
        /** @endcond */
    protected:
        friend class ArrayOfUnsignedS;
        explicit ArrayOfUnsignedSRef(const UTL_NO_ARGS &) : ArrayOfUnsignedS(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfUnsignedS1DRef */
    class ArrayOfUnsignedS1DRef : public ArrayOfUnsignedS1D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfUnsignedS1DRef(ArrayOfUnsignedS1D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfUnsignedS1D.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedS1DRef(ArrayOfUnsignedS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedS1DRef(const ArrayOfUnsignedS1DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfUnsignedS1DRef(ArrayOfUnsignedS1D &);
        /** See @ref ArrayOfUnsignedS1DRef() */
        ArrayOfUnsignedS1DRef(ArrayOfUnsignedS1DRef &);
        /** See @ref ArrayOfUnsignedS1DRef() */
        ArrayOfUnsignedS1DRef(ArrayOfUnsignedS1DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedS1DRef, ArrayOfUnsignedS1D);
        /** @endcond */
    protected:
        friend class ArrayOfUnsignedS1D;
        explicit ArrayOfUnsignedS1DRef(const UTL_NO_ARGS &) : ArrayOfUnsignedS1D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfUnsignedS2DRef */
    class ArrayOfUnsignedS2DRef : public ArrayOfUnsignedS2D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfUnsignedS2DRef(ArrayOfUnsignedS2D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfUnsignedS2D.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedS2DRef(ArrayOfUnsignedS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedS2DRef(const ArrayOfUnsignedS2DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfUnsignedS2DRef(ArrayOfUnsignedS2D &);
        /** See @ref ArrayOfUnsignedS2DRef() */
        ArrayOfUnsignedS2DRef(ArrayOfUnsignedS2DRef &);
        /** See @ref ArrayOfUnsignedS2DRef() */
        ArrayOfUnsignedS2DRef(ArrayOfUnsignedS2DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedS2DRef, ArrayOfUnsignedS2D);
        /** @endcond */
    protected:
        friend class ArrayOfUnsignedS2D;
        explicit ArrayOfUnsignedS2DRef(const UTL_NO_ARGS &) : ArrayOfUnsignedS2D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfUnsignedS3DRef */
    class ArrayOfUnsignedS3DRef : public ArrayOfUnsignedS3D
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfUnsignedS3DRef(ArrayOfUnsignedS3D&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfUnsignedS3D.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedS3DRef(ArrayOfUnsignedS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedS3DRef(const ArrayOfUnsignedS3DRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfUnsignedS3DRef(ArrayOfUnsignedS3D &);
        /** See @ref ArrayOfUnsignedS3DRef() */
        ArrayOfUnsignedS3DRef(ArrayOfUnsignedS3DRef &);
        /** See @ref ArrayOfUnsignedS3DRef() */
        ArrayOfUnsignedS3DRef(ArrayOfUnsignedS3DRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedS3DRef, ArrayOfUnsignedS3D);
        /** @endcond */
    protected:
        friend class ArrayOfUnsignedS3D;
        explicit ArrayOfUnsignedS3DRef(const UTL_NO_ARGS &) : ArrayOfUnsignedS3D(UTL_NO_ARGS())
        {
        }
    };

    /** @brief Class for ArrayOfUnsignedSLRef */
    class ArrayOfUnsignedSLRef : public ArrayOfUnsignedSL
    {
    public:
        // Constructors
        /**
        @par Constructors
        
        @starttable
          @startrow
             @cell{ ArrayOfUnsignedSLRef(ArrayOfUnsignedSL&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of type ArrayOfUnsignedSL.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedSLRef(ArrayOfUnsignedSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
          @startrow
             @cell{ ArrayOfUnsignedSLRef(const ArrayOfUnsignedSLRef&amp; val); }
             @cell{ Instantiates the variable and initializes it from a variable of the same type.  }
          @endrow
        @endtable
        */
        ArrayOfUnsignedSLRef(ArrayOfUnsignedSL &);
        /** See @ref ArrayOfUnsignedSLRef() */
        ArrayOfUnsignedSLRef(ArrayOfUnsignedSLRef &);
        /** See @ref ArrayOfUnsignedSLRef() */
        ArrayOfUnsignedSLRef(ArrayOfUnsignedSLRef const &);
    public:
        // Operators
        /** @cond OMIT */
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedSLRef, ArrayOfUnsignedSL);
        /** @endcond */
    protected:
        friend class ArrayOfUnsignedSL;
        explicit ArrayOfUnsignedSLRef(const UTL_NO_ARGS &) : ArrayOfUnsignedSL(UTL_NO_ARGS())
        {
        }
    };


    template <typename EN> inline ArrayOfEnumMRef<EN>::ArrayOfEnumMRef(ArrayOfEnumM<EN> & ot)           : ArrayOfBasicEnumMRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumMRef<EN>::ArrayOfEnumMRef(ArrayOfEnumMRef & ot)            : ArrayOfBasicEnumMRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumMRef<EN>::ArrayOfEnumMRef(ArrayOfBasicEnumM & ot)          : ArrayOfBasicEnumMRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumMRef<EN>::ArrayOfEnumMRef(ArrayOfBasicEnumMRef & ot)       : ArrayOfBasicEnumMRef(typeid(EN), ot) {}

    template <typename EN> inline ArrayOfEnumM1DRef<EN>::ArrayOfEnumM1DRef(ArrayOfEnumM1D<EN> & ot)     : ArrayOfBasicEnumM1DRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumM1DRef<EN>::ArrayOfEnumM1DRef(ArrayOfEnumM1DRef & ot)      : ArrayOfBasicEnumM1DRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumM1DRef<EN>::ArrayOfEnumM1DRef(ArrayOfBasicEnumM1D & ot)    : ArrayOfBasicEnumM1DRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumM1DRef<EN>::ArrayOfEnumM1DRef(ArrayOfBasicEnumM1DRef & ot) : ArrayOfBasicEnumM1DRef(typeid(EN), ot) {}

    template <typename EN> inline ArrayOfEnumM2DRef<EN>::ArrayOfEnumM2DRef(ArrayOfEnumM2D<EN> & ot)     : ArrayOfBasicEnumM2DRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumM2DRef<EN>::ArrayOfEnumM2DRef(ArrayOfEnumM2DRef & ot)      : ArrayOfBasicEnumM2DRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumM2DRef<EN>::ArrayOfEnumM2DRef(ArrayOfBasicEnumM2D & ot)    : ArrayOfBasicEnumM2DRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumM2DRef<EN>::ArrayOfEnumM2DRef(ArrayOfBasicEnumM2DRef & ot) : ArrayOfBasicEnumM2DRef(typeid(EN), ot) {}

    template <typename EN> inline ArrayOfEnumM3DRef<EN>::ArrayOfEnumM3DRef(ArrayOfEnumM3D<EN> & ot)     : ArrayOfBasicEnumM3DRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumM3DRef<EN>::ArrayOfEnumM3DRef(ArrayOfEnumM3DRef & ot)      : ArrayOfBasicEnumM3DRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumM3DRef<EN>::ArrayOfEnumM3DRef(ArrayOfBasicEnumM3D & ot)    : ArrayOfBasicEnumM3DRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumM3DRef<EN>::ArrayOfEnumM3DRef(ArrayOfBasicEnumM3DRef & ot) : ArrayOfBasicEnumM3DRef(typeid(EN), ot) {}

    template <typename EN> inline ArrayOfEnumMLRef<EN>::ArrayOfEnumMLRef(ArrayOfEnumML<EN> & ot)        : ArrayOfBasicEnumMLRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumMLRef<EN>::ArrayOfEnumMLRef(ArrayOfEnumMLRef & ot)         : ArrayOfBasicEnumMLRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumMLRef<EN>::ArrayOfEnumMLRef(ArrayOfBasicEnumML & ot)       : ArrayOfBasicEnumMLRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumMLRef<EN>::ArrayOfEnumMLRef(ArrayOfBasicEnumMLRef & ot)    : ArrayOfBasicEnumMLRef(typeid(EN), ot) {}

    template <typename EN> inline ArrayOfEnumSRef<EN>::ArrayOfEnumSRef(ArrayOfEnumS<EN> & ot)           : ArrayOfBasicEnumSRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumSRef<EN>::ArrayOfEnumSRef(ArrayOfEnumSRef & ot)            : ArrayOfBasicEnumSRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumSRef<EN>::ArrayOfEnumSRef(ArrayOfBasicEnumS & ot)          : ArrayOfBasicEnumSRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumSRef<EN>::ArrayOfEnumSRef(ArrayOfBasicEnumSRef & ot)       : ArrayOfBasicEnumSRef(typeid(EN), ot) {}

    template <typename EN> inline ArrayOfEnumS1DRef<EN>::ArrayOfEnumS1DRef(ArrayOfEnumS1D<EN> & ot)     : ArrayOfBasicEnumS1DRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumS1DRef<EN>::ArrayOfEnumS1DRef(ArrayOfEnumS1DRef & ot)      : ArrayOfBasicEnumS1DRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumS1DRef<EN>::ArrayOfEnumS1DRef(ArrayOfBasicEnumS1D & ot)    : ArrayOfBasicEnumS1DRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumS1DRef<EN>::ArrayOfEnumS1DRef(ArrayOfBasicEnumS1DRef & ot) : ArrayOfBasicEnumS1DRef(typeid(EN), ot) {}

    template <typename EN> inline ArrayOfEnumS2DRef<EN>::ArrayOfEnumS2DRef(ArrayOfEnumS2D<EN> & ot)     : ArrayOfBasicEnumS2DRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumS2DRef<EN>::ArrayOfEnumS2DRef(ArrayOfEnumS2DRef & ot)      : ArrayOfBasicEnumS2DRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumS2DRef<EN>::ArrayOfEnumS2DRef(ArrayOfBasicEnumS2D & ot)    : ArrayOfBasicEnumS2DRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumS2DRef<EN>::ArrayOfEnumS2DRef(ArrayOfBasicEnumS2DRef & ot) : ArrayOfBasicEnumS2DRef(typeid(EN), ot) {}

    template <typename EN> inline ArrayOfEnumS3DRef<EN>::ArrayOfEnumS3DRef(ArrayOfEnumS3D<EN> & ot)     : ArrayOfBasicEnumS3DRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumS3DRef<EN>::ArrayOfEnumS3DRef(ArrayOfEnumS3DRef & ot)      : ArrayOfBasicEnumS3DRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumS3DRef<EN>::ArrayOfEnumS3DRef(ArrayOfBasicEnumS3D & ot)    : ArrayOfBasicEnumS3DRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumS3DRef<EN>::ArrayOfEnumS3DRef(ArrayOfBasicEnumS3DRef & ot) : ArrayOfBasicEnumS3DRef(typeid(EN), ot) {}

    template <typename EN> inline ArrayOfEnumSLRef<EN>::ArrayOfEnumSLRef(ArrayOfEnumSL<EN> & ot)        : ArrayOfBasicEnumSLRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumSLRef<EN>::ArrayOfEnumSLRef(ArrayOfEnumSLRef & ot)         : ArrayOfBasicEnumSLRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumSLRef<EN>::ArrayOfEnumSLRef(ArrayOfBasicEnumSL & ot)       : ArrayOfBasicEnumSLRef(typeid(EN), ot) {}
    template <typename EN> inline ArrayOfEnumSLRef<EN>::ArrayOfEnumSLRef(ArrayOfBasicEnumSLRef & ot)    : ArrayOfBasicEnumSLRef(typeid(EN), ot) {}
}

/** @} */
