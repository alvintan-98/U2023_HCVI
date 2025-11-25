#pragma once

#include "BoolVars.h"
#include "EnumVars.h"
#include "FloatVars.h"
#include "ObjectVars.h"
#include "PinVars.h"
#include "UnsignedVars.h"

 

 
namespace UTL
{
    class ArrayOfBasicVarRef : public ArrayOfBasicVar
    {
    public:
        // Constructors

        ArrayOfBasicVarRef(ArrayOfBasicVar &);
        ArrayOfBasicVarRef(ArrayOfBasicVarRef &);
        ArrayOfBasicVarRef(ArrayOfBasicVarRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicVarRef, ArrayOfBasicVar);
    protected:
        friend class ArrayOfBasicVar;
        explicit ArrayOfBasicVarRef(const UTL_NO_ARGS &) : ArrayOfBasicVar(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfBoolMRef : public ArrayOfBoolM
    {
    public:
        // Constructors

        ArrayOfBoolMRef(ArrayOfBoolM &);
        ArrayOfBoolMRef(ArrayOfBoolMRef &);
        ArrayOfBoolMRef(ArrayOfBoolMRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfBoolMRef, ArrayOfBoolM);
    protected:
        friend class ArrayOfBoolM;
        explicit ArrayOfBoolMRef(const UTL_NO_ARGS &) : ArrayOfBoolM(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfBoolM1DRef : public ArrayOfBoolM1D
    {
    public:
        // Constructors

        ArrayOfBoolM1DRef(ArrayOfBoolM1D &);
        ArrayOfBoolM1DRef(ArrayOfBoolM1DRef &);
        ArrayOfBoolM1DRef(ArrayOfBoolM1DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfBoolM1DRef, ArrayOfBoolM1D);
    protected:
        friend class ArrayOfBoolM1D;
        explicit ArrayOfBoolM1DRef(const UTL_NO_ARGS &) : ArrayOfBoolM1D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfBoolM2DRef : public ArrayOfBoolM2D
    {
    public:
        // Constructors

        ArrayOfBoolM2DRef(ArrayOfBoolM2D &);
        ArrayOfBoolM2DRef(ArrayOfBoolM2DRef &);
        ArrayOfBoolM2DRef(ArrayOfBoolM2DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfBoolM2DRef, ArrayOfBoolM2D);
    protected:
        friend class ArrayOfBoolM2D;
        explicit ArrayOfBoolM2DRef(const UTL_NO_ARGS &) : ArrayOfBoolM2D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfBoolM3DRef : public ArrayOfBoolM3D
    {
    public:
        // Constructors

        ArrayOfBoolM3DRef(ArrayOfBoolM3D &);
        ArrayOfBoolM3DRef(ArrayOfBoolM3DRef &);
        ArrayOfBoolM3DRef(ArrayOfBoolM3DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfBoolM3DRef, ArrayOfBoolM3D);
    protected:
        friend class ArrayOfBoolM3D;
        explicit ArrayOfBoolM3DRef(const UTL_NO_ARGS &) : ArrayOfBoolM3D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfBoolSRef : public ArrayOfBoolS
    {
    public:
        // Constructors

        ArrayOfBoolSRef(ArrayOfBoolS &);
        ArrayOfBoolSRef(ArrayOfBoolSRef &);
        ArrayOfBoolSRef(ArrayOfBoolSRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfBoolSRef, ArrayOfBoolS);
    protected:
        friend class ArrayOfBoolS;
        explicit ArrayOfBoolSRef(const UTL_NO_ARGS &) : ArrayOfBoolS(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfBoolS1DRef : public ArrayOfBoolS1D
    {
    public:
        // Constructors

        ArrayOfBoolS1DRef(ArrayOfBoolS1D &);
        ArrayOfBoolS1DRef(ArrayOfBoolS1DRef &);
        ArrayOfBoolS1DRef(ArrayOfBoolS1DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfBoolS1DRef, ArrayOfBoolS1D);
    protected:
        friend class ArrayOfBoolS1D;
        explicit ArrayOfBoolS1DRef(const UTL_NO_ARGS &) : ArrayOfBoolS1D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfBoolS2DRef : public ArrayOfBoolS2D
    {
    public:
        // Constructors

        ArrayOfBoolS2DRef(ArrayOfBoolS2D &);
        ArrayOfBoolS2DRef(ArrayOfBoolS2DRef &);
        ArrayOfBoolS2DRef(ArrayOfBoolS2DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfBoolS2DRef, ArrayOfBoolS2D);
    protected:
        friend class ArrayOfBoolS2D;
        explicit ArrayOfBoolS2DRef(const UTL_NO_ARGS &) : ArrayOfBoolS2D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfBasicEnumMRef : public ArrayOfBasicEnumM
    {
    public:
        // Constructors

        ArrayOfBasicEnumMRef(const std::type_info &, ArrayOfBasicEnumM &);
        ArrayOfBasicEnumMRef(const std::type_info &, ArrayOfBasicEnumMRef &);
        ArrayOfBasicEnumMRef(ArrayOfBasicEnumMRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumMRef, ArrayOfBasicEnumM);
    protected:
        friend class ArrayOfBasicEnumM;
        explicit ArrayOfBasicEnumMRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumM(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfBasicEnumM1DRef : public ArrayOfBasicEnumM1D
    {
    public:
        // Constructors

        ArrayOfBasicEnumM1DRef(const std::type_info &, ArrayOfBasicEnumM1D &);
        ArrayOfBasicEnumM1DRef(const std::type_info &, ArrayOfBasicEnumM1DRef &);
        ArrayOfBasicEnumM1DRef(ArrayOfBasicEnumM1DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumM1DRef, ArrayOfBasicEnumM1D);
    protected:
        friend class ArrayOfBasicEnumM1D;
        explicit ArrayOfBasicEnumM1DRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumM1D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfBasicEnumM2DRef : public ArrayOfBasicEnumM2D
    {
    public:
        // Constructors

        ArrayOfBasicEnumM2DRef(const std::type_info &, ArrayOfBasicEnumM2D &);
        ArrayOfBasicEnumM2DRef(const std::type_info &, ArrayOfBasicEnumM2DRef &);
        ArrayOfBasicEnumM2DRef(ArrayOfBasicEnumM2DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumM2DRef, ArrayOfBasicEnumM2D);
    protected:
        friend class ArrayOfBasicEnumM2D;
        explicit ArrayOfBasicEnumM2DRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumM2D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfBasicEnumM3DRef : public ArrayOfBasicEnumM3D
    {
    public:
        // Constructors

        ArrayOfBasicEnumM3DRef(const std::type_info &, ArrayOfBasicEnumM3D &);
        ArrayOfBasicEnumM3DRef(const std::type_info &, ArrayOfBasicEnumM3DRef &);
        ArrayOfBasicEnumM3DRef(ArrayOfBasicEnumM3DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumM3DRef, ArrayOfBasicEnumM3D);
    protected:
        friend class ArrayOfBasicEnumM3D;
        explicit ArrayOfBasicEnumM3DRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumM3D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfBasicEnumMLRef : public ArrayOfBasicEnumML
    {
    public:
        // Constructors

        ArrayOfBasicEnumMLRef(const std::type_info &, ArrayOfBasicEnumML &);
        ArrayOfBasicEnumMLRef(const std::type_info &, ArrayOfBasicEnumMLRef &);
        ArrayOfBasicEnumMLRef(ArrayOfBasicEnumMLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumMLRef, ArrayOfBasicEnumML);
    protected:
        friend class ArrayOfBasicEnumML;
        explicit ArrayOfBasicEnumMLRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumML(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfBasicEnumSRef : public ArrayOfBasicEnumS
    {
    public:
        // Constructors

        ArrayOfBasicEnumSRef(const std::type_info &, ArrayOfBasicEnumS &);
        ArrayOfBasicEnumSRef(const std::type_info &, ArrayOfBasicEnumSRef &);
        ArrayOfBasicEnumSRef(ArrayOfBasicEnumSRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumSRef, ArrayOfBasicEnumS);
    protected:
        friend class ArrayOfBasicEnumS;
        explicit ArrayOfBasicEnumSRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumS(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfBasicEnumS1DRef : public ArrayOfBasicEnumS1D
    {
    public:
        // Constructors

        ArrayOfBasicEnumS1DRef(const std::type_info &, ArrayOfBasicEnumS1D &);
        ArrayOfBasicEnumS1DRef(const std::type_info &, ArrayOfBasicEnumS1DRef &);
        ArrayOfBasicEnumS1DRef(ArrayOfBasicEnumS1DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumS1DRef, ArrayOfBasicEnumS1D);
    protected:
        friend class ArrayOfBasicEnumS1D;
        explicit ArrayOfBasicEnumS1DRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumS1D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfBasicEnumS2DRef : public ArrayOfBasicEnumS2D
    {
    public:
        // Constructors

        ArrayOfBasicEnumS2DRef(const std::type_info &, ArrayOfBasicEnumS2D &);
        ArrayOfBasicEnumS2DRef(const std::type_info &, ArrayOfBasicEnumS2DRef &);
        ArrayOfBasicEnumS2DRef(ArrayOfBasicEnumS2DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumS2DRef, ArrayOfBasicEnumS2D);
    protected:
        friend class ArrayOfBasicEnumS2D;
        explicit ArrayOfBasicEnumS2DRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumS2D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfBasicEnumS3DRef : public ArrayOfBasicEnumS3D
    {
    public:
        // Constructors

        ArrayOfBasicEnumS3DRef(const std::type_info &, ArrayOfBasicEnumS3D &);
        ArrayOfBasicEnumS3DRef(const std::type_info &, ArrayOfBasicEnumS3DRef &);
        ArrayOfBasicEnumS3DRef(ArrayOfBasicEnumS3DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumS3DRef, ArrayOfBasicEnumS3D);
    protected:
        friend class ArrayOfBasicEnumS3D;
        explicit ArrayOfBasicEnumS3DRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumS3D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfBasicEnumSLRef : public ArrayOfBasicEnumSL
    {
    public:
        // Constructors

        ArrayOfBasicEnumSLRef(const std::type_info &, ArrayOfBasicEnumSL &);
        ArrayOfBasicEnumSLRef(const std::type_info &, ArrayOfBasicEnumSLRef &);
        ArrayOfBasicEnumSLRef(ArrayOfBasicEnumSLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfBasicEnumSLRef, ArrayOfBasicEnumSL);
    protected:
        friend class ArrayOfBasicEnumSL;
        explicit ArrayOfBasicEnumSLRef(const UTL_NO_ARGS &) : ArrayOfBasicEnumSL(UTL_NO_ARGS())
        {
        }
    };



    template<typename EN>
    class ArrayOfEnumMRef : public ArrayOfEnumM<EN>
    {
    public:
        // Constructors

        ArrayOfEnumMRef(ArrayOfEnumM<EN> &);
        ArrayOfEnumMRef(ArrayOfEnumMRef &);
        ArrayOfEnumMRef(ArrayOfBasicEnumM &);
        ArrayOfEnumMRef(ArrayOfBasicEnumMRef &);
        ArrayOfEnumMRef(ArrayOfEnumMRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumMRef<EN>, ArrayOfEnumM<EN>);
    protected:
        friend class ArrayOfEnumM<EN>;
        explicit ArrayOfEnumMRef(const UTL_NO_ARGS &) : ArrayOfEnumM<EN>(UTL_NO_ARGS())
        {
        }
    };

    template<typename EN>
    class ArrayOfEnumM1DRef : public ArrayOfEnumM1D<EN>
    {
    public:
        // Constructors

        ArrayOfEnumM1DRef(ArrayOfEnumM1D<EN> &);
        ArrayOfEnumM1DRef(ArrayOfEnumM1DRef &);
        ArrayOfEnumM1DRef(ArrayOfBasicEnumM1D &);
        ArrayOfEnumM1DRef(ArrayOfBasicEnumM1DRef &);
        ArrayOfEnumM1DRef(ArrayOfEnumM1DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumM1DRef<EN>, ArrayOfEnumM1D<EN>);
    protected:
        friend class ArrayOfEnumM1D<EN>;
        explicit ArrayOfEnumM1DRef(const UTL_NO_ARGS &) : ArrayOfEnumM1D<EN>(UTL_NO_ARGS())
        {
        }
    };

    template<typename EN>
    class ArrayOfEnumM2DRef : public ArrayOfEnumM2D<EN>
    {
    public:
        // Constructors

        ArrayOfEnumM2DRef(ArrayOfEnumM2D<EN> &);
        ArrayOfEnumM2DRef(ArrayOfEnumM2DRef &);
        ArrayOfEnumM2DRef(ArrayOfBasicEnumM2D &);
        ArrayOfEnumM2DRef(ArrayOfBasicEnumM2DRef &);
        ArrayOfEnumM2DRef(ArrayOfEnumM2DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumM2DRef<EN>, ArrayOfEnumM2D<EN>);
    protected:
        friend class ArrayOfEnumM2D<EN>;
        explicit ArrayOfEnumM2DRef(const UTL_NO_ARGS &) : ArrayOfEnumM2D<EN>(UTL_NO_ARGS())
        {
        }
    };

    template<typename EN>
    class ArrayOfEnumM3DRef : public ArrayOfEnumM3D<EN>
    {
    public:
        // Constructors

        ArrayOfEnumM3DRef(ArrayOfEnumM3D<EN> &);
        ArrayOfEnumM3DRef(ArrayOfEnumM3DRef &);
        ArrayOfEnumM3DRef(ArrayOfBasicEnumM3D &);
        ArrayOfEnumM3DRef(ArrayOfBasicEnumM3DRef &);
        ArrayOfEnumM3DRef(ArrayOfEnumM3DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumM3DRef<EN>, ArrayOfEnumM3D<EN>);
    protected:
        friend class ArrayOfEnumM3D<EN>;
        explicit ArrayOfEnumM3DRef(const UTL_NO_ARGS &) : ArrayOfEnumM3D<EN>(UTL_NO_ARGS())
        {
        }
    };

    template<typename EN>
    class ArrayOfEnumMLRef : public ArrayOfEnumML<EN>
    {
    public:
        // Constructors

        ArrayOfEnumMLRef(ArrayOfEnumML<EN> &);
        ArrayOfEnumMLRef(ArrayOfEnumMLRef &);
        ArrayOfEnumMLRef(ArrayOfBasicEnumML &);
        ArrayOfEnumMLRef(ArrayOfBasicEnumMLRef &);
        ArrayOfEnumMLRef(ArrayOfEnumMLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumMLRef<EN>, ArrayOfEnumML<EN>);
    protected:
        friend class ArrayOfEnumML<EN>;
        explicit ArrayOfEnumMLRef(const UTL_NO_ARGS &) : ArrayOfEnumML<EN>(UTL_NO_ARGS())
        {
        }
    };

    template<typename EN>
    class ArrayOfEnumSRef : public ArrayOfEnumS<EN>
    {
    public:
        // Constructors

        ArrayOfEnumSRef(ArrayOfEnumS<EN> &);
        ArrayOfEnumSRef(ArrayOfEnumSRef &);
        ArrayOfEnumSRef(ArrayOfBasicEnumS &);
        ArrayOfEnumSRef(ArrayOfBasicEnumSRef &);
        ArrayOfEnumSRef(ArrayOfEnumSRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumSRef<EN>, ArrayOfEnumS<EN>);
    protected:
        friend class ArrayOfEnumS<EN>;
        explicit ArrayOfEnumSRef(const UTL_NO_ARGS &) : ArrayOfEnumS<EN>(UTL_NO_ARGS())
        {
        }
    };

    template<typename EN>
    class ArrayOfEnumS1DRef : public ArrayOfEnumS1D<EN>
    {
    public:
        // Constructors

        ArrayOfEnumS1DRef(ArrayOfEnumS1D<EN> &);
        ArrayOfEnumS1DRef(ArrayOfEnumS1DRef &);
        ArrayOfEnumS1DRef(ArrayOfBasicEnumS1D &);
        ArrayOfEnumS1DRef(ArrayOfBasicEnumS1DRef &);
        ArrayOfEnumS1DRef(ArrayOfEnumS1DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumS1DRef<EN>, ArrayOfEnumS1D<EN>);
    protected:
        friend class ArrayOfEnumS1D<EN>;
        explicit ArrayOfEnumS1DRef(const UTL_NO_ARGS &) : ArrayOfEnumS1D<EN>(UTL_NO_ARGS())
        {
        }
    };

    template<typename EN>
    class ArrayOfEnumS2DRef : public ArrayOfEnumS2D<EN>
    {
    public:
        // Constructors

        ArrayOfEnumS2DRef(ArrayOfEnumS2D<EN> &);
        ArrayOfEnumS2DRef(ArrayOfEnumS2DRef &);
        ArrayOfEnumS2DRef(ArrayOfBasicEnumS2D &);
        ArrayOfEnumS2DRef(ArrayOfBasicEnumS2DRef &);
        ArrayOfEnumS2DRef(ArrayOfEnumS2DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumS2DRef<EN>, ArrayOfEnumS2D<EN>);
    protected:
        friend class ArrayOfEnumS2D<EN>;
        explicit ArrayOfEnumS2DRef(const UTL_NO_ARGS &) : ArrayOfEnumS2D<EN>(UTL_NO_ARGS())
        {
        }
    };

    template<typename EN>
    class ArrayOfEnumS3DRef : public ArrayOfEnumS3D<EN>
    {
    public:
        // Constructors

        ArrayOfEnumS3DRef(ArrayOfEnumS3D<EN> &);
        ArrayOfEnumS3DRef(ArrayOfEnumS3DRef &);
        ArrayOfEnumS3DRef(ArrayOfBasicEnumS3D &);
        ArrayOfEnumS3DRef(ArrayOfBasicEnumS3DRef &);
        ArrayOfEnumS3DRef(ArrayOfEnumS3DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumS3DRef<EN>, ArrayOfEnumS3D<EN>);
    protected:
        friend class ArrayOfEnumS3D<EN>;
        explicit ArrayOfEnumS3DRef(const UTL_NO_ARGS &) : ArrayOfEnumS3D<EN>(UTL_NO_ARGS())
        {
        }
    };

    template<typename EN>
    class ArrayOfEnumSLRef : public ArrayOfEnumSL<EN>
    {
    public:
        // Constructors

        ArrayOfEnumSLRef(ArrayOfEnumSL<EN> &);
        ArrayOfEnumSLRef(ArrayOfEnumSLRef &);
        ArrayOfEnumSLRef(ArrayOfBasicEnumSL &);
        ArrayOfEnumSLRef(ArrayOfBasicEnumSLRef &);
        ArrayOfEnumSLRef(ArrayOfEnumSLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfEnumSLRef<EN>, ArrayOfEnumSL<EN>);
    protected:
        friend class ArrayOfEnumSL<EN>;
        explicit ArrayOfEnumSLRef(const UTL_NO_ARGS &) : ArrayOfEnumSL<EN>(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfFloatMRef : public ArrayOfFloatM
    {
    public:
        // Constructors

        ArrayOfFloatMRef(ArrayOfFloatM &);
        ArrayOfFloatMRef(ArrayOfFloatMRef &);
        ArrayOfFloatMRef(ArrayOfFloatMRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatMRef, ArrayOfFloatM);
    protected:
        friend class ArrayOfFloatM;
        explicit ArrayOfFloatMRef(const UTL_NO_ARGS &) : ArrayOfFloatM(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfFloatM1DRef : public ArrayOfFloatM1D
    {
    public:
        // Constructors

        ArrayOfFloatM1DRef(ArrayOfFloatM1D &);
        ArrayOfFloatM1DRef(ArrayOfFloatM1DRef &);
        ArrayOfFloatM1DRef(ArrayOfFloatM1DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatM1DRef, ArrayOfFloatM1D);
    protected:
        friend class ArrayOfFloatM1D;
        explicit ArrayOfFloatM1DRef(const UTL_NO_ARGS &) : ArrayOfFloatM1D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfFloatM2DRef : public ArrayOfFloatM2D
    {
    public:
        // Constructors

        ArrayOfFloatM2DRef(ArrayOfFloatM2D &);
        ArrayOfFloatM2DRef(ArrayOfFloatM2DRef &);
        ArrayOfFloatM2DRef(ArrayOfFloatM2DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatM2DRef, ArrayOfFloatM2D);
    protected:
        friend class ArrayOfFloatM2D;
        explicit ArrayOfFloatM2DRef(const UTL_NO_ARGS &) : ArrayOfFloatM2D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfFloatM3DRef : public ArrayOfFloatM3D
    {
    public:
        // Constructors

        ArrayOfFloatM3DRef(ArrayOfFloatM3D &);
        ArrayOfFloatM3DRef(ArrayOfFloatM3DRef &);
        ArrayOfFloatM3DRef(ArrayOfFloatM3DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatM3DRef, ArrayOfFloatM3D);
    protected:
        friend class ArrayOfFloatM3D;
        explicit ArrayOfFloatM3DRef(const UTL_NO_ARGS &) : ArrayOfFloatM3D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfFloatMLRef : public ArrayOfFloatML
    {
    public:
        // Constructors

        ArrayOfFloatMLRef(ArrayOfFloatML &);
        ArrayOfFloatMLRef(ArrayOfFloatMLRef &);
        ArrayOfFloatMLRef(ArrayOfFloatMLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatMLRef, ArrayOfFloatML);
    protected:
        friend class ArrayOfFloatML;
        explicit ArrayOfFloatMLRef(const UTL_NO_ARGS &) : ArrayOfFloatML(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfFloatSRef : public ArrayOfFloatS
    {
    public:
        // Constructors

        ArrayOfFloatSRef(ArrayOfFloatS &);
        ArrayOfFloatSRef(ArrayOfFloatSRef &);
        ArrayOfFloatSRef(ArrayOfFloatSRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatSRef, ArrayOfFloatS);
    protected:
        friend class ArrayOfFloatS;
        explicit ArrayOfFloatSRef(const UTL_NO_ARGS &) : ArrayOfFloatS(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfFloatS1DRef : public ArrayOfFloatS1D
    {
    public:
        // Constructors

        ArrayOfFloatS1DRef(ArrayOfFloatS1D &);
        ArrayOfFloatS1DRef(ArrayOfFloatS1DRef &);
        ArrayOfFloatS1DRef(ArrayOfFloatS1DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatS1DRef, ArrayOfFloatS1D);
    protected:
        friend class ArrayOfFloatS1D;
        explicit ArrayOfFloatS1DRef(const UTL_NO_ARGS &) : ArrayOfFloatS1D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfFloatS2DRef : public ArrayOfFloatS2D
    {
    public:
        // Constructors

        ArrayOfFloatS2DRef(ArrayOfFloatS2D &);
        ArrayOfFloatS2DRef(ArrayOfFloatS2DRef &);
        ArrayOfFloatS2DRef(ArrayOfFloatS2DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatS2DRef, ArrayOfFloatS2D);
    protected:
        friend class ArrayOfFloatS2D;
        explicit ArrayOfFloatS2DRef(const UTL_NO_ARGS &) : ArrayOfFloatS2D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfFloatS3DRef : public ArrayOfFloatS3D
    {
    public:
        // Constructors

        ArrayOfFloatS3DRef(ArrayOfFloatS3D &);
        ArrayOfFloatS3DRef(ArrayOfFloatS3DRef &);
        ArrayOfFloatS3DRef(ArrayOfFloatS3DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatS3DRef, ArrayOfFloatS3D);
    protected:
        friend class ArrayOfFloatS3D;
        explicit ArrayOfFloatS3DRef(const UTL_NO_ARGS &) : ArrayOfFloatS3D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfFloatSLRef : public ArrayOfFloatSL
    {
    public:
        // Constructors

        ArrayOfFloatSLRef(ArrayOfFloatSL &);
        ArrayOfFloatSLRef(ArrayOfFloatSLRef &);
        ArrayOfFloatSLRef(ArrayOfFloatSLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfFloatSLRef, ArrayOfFloatSL);
    protected:
        friend class ArrayOfFloatSL;
        explicit ArrayOfFloatSLRef(const UTL_NO_ARGS &) : ArrayOfFloatSL(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfIntMRef : public ArrayOfIntM
    {
    public:
        // Constructors

        ArrayOfIntMRef(ArrayOfIntM &);
        ArrayOfIntMRef(ArrayOfIntMRef &);
        ArrayOfIntMRef(ArrayOfIntMRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfIntMRef, ArrayOfIntM);
    protected:
        friend class ArrayOfIntM;
        explicit ArrayOfIntMRef(const UTL_NO_ARGS &) : ArrayOfIntM(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfIntM1DRef : public ArrayOfIntM1D
    {
    public:
        // Constructors

        ArrayOfIntM1DRef(ArrayOfIntM1D &);
        ArrayOfIntM1DRef(ArrayOfIntM1DRef &);
        ArrayOfIntM1DRef(ArrayOfIntM1DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfIntM1DRef, ArrayOfIntM1D);
    protected:
        friend class ArrayOfIntM1D;
        explicit ArrayOfIntM1DRef(const UTL_NO_ARGS &) : ArrayOfIntM1D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfIntM2DRef : public ArrayOfIntM2D
    {
    public:
        // Constructors

        ArrayOfIntM2DRef(ArrayOfIntM2D &);
        ArrayOfIntM2DRef(ArrayOfIntM2DRef &);
        ArrayOfIntM2DRef(ArrayOfIntM2DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfIntM2DRef, ArrayOfIntM2D);
    protected:
        friend class ArrayOfIntM2D;
        explicit ArrayOfIntM2DRef(const UTL_NO_ARGS &) : ArrayOfIntM2D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfIntM3DRef : public ArrayOfIntM3D
    {
    public:
        // Constructors

        ArrayOfIntM3DRef(ArrayOfIntM3D &);
        ArrayOfIntM3DRef(ArrayOfIntM3DRef &);
        ArrayOfIntM3DRef(ArrayOfIntM3DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfIntM3DRef, ArrayOfIntM3D);
    protected:
        friend class ArrayOfIntM3D;
        explicit ArrayOfIntM3DRef(const UTL_NO_ARGS &) : ArrayOfIntM3D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfIntMLRef : public ArrayOfIntML
    {
    public:
        // Constructors

        ArrayOfIntMLRef(ArrayOfIntML &);
        ArrayOfIntMLRef(ArrayOfIntMLRef &);
        ArrayOfIntMLRef(ArrayOfIntMLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfIntMLRef, ArrayOfIntML);
    protected:
        friend class ArrayOfIntML;
        explicit ArrayOfIntMLRef(const UTL_NO_ARGS &) : ArrayOfIntML(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfIntSRef : public ArrayOfIntS
    {
    public:
        // Constructors

        ArrayOfIntSRef(ArrayOfIntS &);
        ArrayOfIntSRef(ArrayOfIntSRef &);
        ArrayOfIntSRef(ArrayOfIntSRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfIntSRef, ArrayOfIntS);
    protected:
        friend class ArrayOfIntS;
        explicit ArrayOfIntSRef(const UTL_NO_ARGS &) : ArrayOfIntS(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfIntS1DRef : public ArrayOfIntS1D
    {
    public:
        // Constructors

        ArrayOfIntS1DRef(ArrayOfIntS1D &);
        ArrayOfIntS1DRef(ArrayOfIntS1DRef &);
        ArrayOfIntS1DRef(ArrayOfIntS1DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfIntS1DRef, ArrayOfIntS1D);
    protected:
        friend class ArrayOfIntS1D;
        explicit ArrayOfIntS1DRef(const UTL_NO_ARGS &) : ArrayOfIntS1D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfIntS2DRef : public ArrayOfIntS2D
    {
    public:
        // Constructors

        ArrayOfIntS2DRef(ArrayOfIntS2D &);
        ArrayOfIntS2DRef(ArrayOfIntS2DRef &);
        ArrayOfIntS2DRef(ArrayOfIntS2DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfIntS2DRef, ArrayOfIntS2D);
    protected:
        friend class ArrayOfIntS2D;
        explicit ArrayOfIntS2DRef(const UTL_NO_ARGS &) : ArrayOfIntS2D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfIntS3DRef : public ArrayOfIntS3D
    {
    public:
        // Constructors

        ArrayOfIntS3DRef(ArrayOfIntS3D &);
        ArrayOfIntS3DRef(ArrayOfIntS3DRef &);
        ArrayOfIntS3DRef(ArrayOfIntS3DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfIntS3DRef, ArrayOfIntS3D);
    protected:
        friend class ArrayOfIntS3D;
        explicit ArrayOfIntS3DRef(const UTL_NO_ARGS &) : ArrayOfIntS3D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfIntSLRef : public ArrayOfIntSL
    {
    public:
        // Constructors

        ArrayOfIntSLRef(ArrayOfIntSL &);
        ArrayOfIntSLRef(ArrayOfIntSLRef &);
        ArrayOfIntSLRef(ArrayOfIntSLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfIntSLRef, ArrayOfIntSL);
    protected:
        friend class ArrayOfIntSL;
        explicit ArrayOfIntSLRef(const UTL_NO_ARGS &) : ArrayOfIntSL(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfObjectMRef : public ArrayOfObjectM
    {
    public:
        // Constructors

        ArrayOfObjectMRef(ArrayOfObjectM &);
        ArrayOfObjectMRef(ArrayOfObjectMRef &);
        ArrayOfObjectMRef(ArrayOfObjectMRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectMRef, ArrayOfObjectM);
    protected:
        friend class ArrayOfObjectM;
        explicit ArrayOfObjectMRef(const UTL_NO_ARGS &) : ArrayOfObjectM(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfObjectM1DRef : public ArrayOfObjectM1D
    {
    public:
        // Constructors

        ArrayOfObjectM1DRef(ArrayOfObjectM1D &);
        ArrayOfObjectM1DRef(ArrayOfObjectM1DRef &);
        ArrayOfObjectM1DRef(ArrayOfObjectM1DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectM1DRef, ArrayOfObjectM1D);
    protected:
        friend class ArrayOfObjectM1D;
        explicit ArrayOfObjectM1DRef(const UTL_NO_ARGS &) : ArrayOfObjectM1D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfObjectM2DRef : public ArrayOfObjectM2D
    {
    public:
        // Constructors

        ArrayOfObjectM2DRef(ArrayOfObjectM2D &);
        ArrayOfObjectM2DRef(ArrayOfObjectM2DRef &);
        ArrayOfObjectM2DRef(ArrayOfObjectM2DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectM2DRef, ArrayOfObjectM2D);
    protected:
        friend class ArrayOfObjectM2D;
        explicit ArrayOfObjectM2DRef(const UTL_NO_ARGS &) : ArrayOfObjectM2D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfObjectM3DRef : public ArrayOfObjectM3D
    {
    public:
        // Constructors

        ArrayOfObjectM3DRef(ArrayOfObjectM3D &);
        ArrayOfObjectM3DRef(ArrayOfObjectM3DRef &);
        ArrayOfObjectM3DRef(ArrayOfObjectM3DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectM3DRef, ArrayOfObjectM3D);
    protected:
        friend class ArrayOfObjectM3D;
        explicit ArrayOfObjectM3DRef(const UTL_NO_ARGS &) : ArrayOfObjectM3D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfObjectMLRef : public ArrayOfObjectML
    {
    public:
        // Constructors

        ArrayOfObjectMLRef(ArrayOfObjectML &);
        ArrayOfObjectMLRef(ArrayOfObjectMLRef &);
        ArrayOfObjectMLRef(ArrayOfObjectMLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectMLRef, ArrayOfObjectML);
    protected:
        friend class ArrayOfObjectML;
        explicit ArrayOfObjectMLRef(const UTL_NO_ARGS &) : ArrayOfObjectML(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfObjectSRef : public ArrayOfObjectS
    {
    public:
        // Constructors

        ArrayOfObjectSRef(ArrayOfObjectS &);
        ArrayOfObjectSRef(ArrayOfObjectSRef &);
        ArrayOfObjectSRef(ArrayOfObjectSRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectSRef, ArrayOfObjectS);
    protected:
        friend class ArrayOfObjectS;
        explicit ArrayOfObjectSRef(const UTL_NO_ARGS &) : ArrayOfObjectS(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfObjectS1DRef : public ArrayOfObjectS1D
    {
    public:
        // Constructors

        ArrayOfObjectS1DRef(ArrayOfObjectS1D &);
        ArrayOfObjectS1DRef(ArrayOfObjectS1DRef &);
        ArrayOfObjectS1DRef(ArrayOfObjectS1DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectS1DRef, ArrayOfObjectS1D);
    protected:
        friend class ArrayOfObjectS1D;
        explicit ArrayOfObjectS1DRef(const UTL_NO_ARGS &) : ArrayOfObjectS1D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfObjectS2DRef : public ArrayOfObjectS2D
    {
    public:
        // Constructors

        ArrayOfObjectS2DRef(ArrayOfObjectS2D &);
        ArrayOfObjectS2DRef(ArrayOfObjectS2DRef &);
        ArrayOfObjectS2DRef(ArrayOfObjectS2DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectS2DRef, ArrayOfObjectS2D);
    protected:
        friend class ArrayOfObjectS2D;
        explicit ArrayOfObjectS2DRef(const UTL_NO_ARGS &) : ArrayOfObjectS2D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfObjectS3DRef : public ArrayOfObjectS3D
    {
    public:
        // Constructors

        ArrayOfObjectS3DRef(ArrayOfObjectS3D &);
        ArrayOfObjectS3DRef(ArrayOfObjectS3DRef &);
        ArrayOfObjectS3DRef(ArrayOfObjectS3DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectS3DRef, ArrayOfObjectS3D);
    protected:
        friend class ArrayOfObjectS3D;
        explicit ArrayOfObjectS3DRef(const UTL_NO_ARGS &) : ArrayOfObjectS3D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfObjectSLRef : public ArrayOfObjectSL
    {
    public:
        // Constructors

        ArrayOfObjectSLRef(ArrayOfObjectSL &);
        ArrayOfObjectSLRef(ArrayOfObjectSLRef &);
        ArrayOfObjectSLRef(ArrayOfObjectSLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfObjectSLRef, ArrayOfObjectSL);
    protected:
        friend class ArrayOfObjectSL;
        explicit ArrayOfObjectSLRef(const UTL_NO_ARGS &) : ArrayOfObjectSL(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfPinMRef : public ArrayOfPinM
    {
    public:
        // Constructors

        ArrayOfPinMRef(ArrayOfPinM &);
        ArrayOfPinMRef(ArrayOfPinMRef &);
        ArrayOfPinMRef(ArrayOfPinMRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfPinMRef, ArrayOfPinM);
    protected:
        friend class ArrayOfPinM;
        explicit ArrayOfPinMRef(const UTL_NO_ARGS &) : ArrayOfPinM(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfPinMLRef : public ArrayOfPinML
    {
    public:
        // Constructors

        ArrayOfPinMLRef(ArrayOfPinML &);
        ArrayOfPinMLRef(ArrayOfPinMLRef &);
        ArrayOfPinMLRef(ArrayOfPinMLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfPinMLRef, ArrayOfPinML);
    protected:
        friend class ArrayOfPinML;
        explicit ArrayOfPinMLRef(const UTL_NO_ARGS &) : ArrayOfPinML(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfStringMRef : public ArrayOfStringM
    {
    public:
        // Constructors

        ArrayOfStringMRef(ArrayOfStringM &);
        ArrayOfStringMRef(ArrayOfStringMRef &);
        ArrayOfStringMRef(ArrayOfStringMRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfStringMRef, ArrayOfStringM);
    protected:
        friend class ArrayOfStringM;
        explicit ArrayOfStringMRef(const UTL_NO_ARGS &) : ArrayOfStringM(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfStringM1DRef : public ArrayOfStringM1D
    {
    public:
        // Constructors

        ArrayOfStringM1DRef(ArrayOfStringM1D &);
        ArrayOfStringM1DRef(ArrayOfStringM1DRef &);
        ArrayOfStringM1DRef(ArrayOfStringM1DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfStringM1DRef, ArrayOfStringM1D);
    protected:
        friend class ArrayOfStringM1D;
        explicit ArrayOfStringM1DRef(const UTL_NO_ARGS &) : ArrayOfStringM1D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfStringM2DRef : public ArrayOfStringM2D
    {
    public:
        // Constructors

        ArrayOfStringM2DRef(ArrayOfStringM2D &);
        ArrayOfStringM2DRef(ArrayOfStringM2DRef &);
        ArrayOfStringM2DRef(ArrayOfStringM2DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfStringM2DRef, ArrayOfStringM2D);
    protected:
        friend class ArrayOfStringM2D;
        explicit ArrayOfStringM2DRef(const UTL_NO_ARGS &) : ArrayOfStringM2D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfStringM3DRef : public ArrayOfStringM3D
    {
    public:
        // Constructors

        ArrayOfStringM3DRef(ArrayOfStringM3D &);
        ArrayOfStringM3DRef(ArrayOfStringM3DRef &);
        ArrayOfStringM3DRef(ArrayOfStringM3DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfStringM3DRef, ArrayOfStringM3D);
    protected:
        friend class ArrayOfStringM3D;
        explicit ArrayOfStringM3DRef(const UTL_NO_ARGS &) : ArrayOfStringM3D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfStringMLRef : public ArrayOfStringML
    {
    public:
        // Constructors

        ArrayOfStringMLRef(ArrayOfStringML &);
        ArrayOfStringMLRef(ArrayOfStringMLRef &);
        ArrayOfStringMLRef(ArrayOfStringMLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfStringMLRef, ArrayOfStringML);
    protected:
        friend class ArrayOfStringML;
        explicit ArrayOfStringMLRef(const UTL_NO_ARGS &) : ArrayOfStringML(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfStringSRef : public ArrayOfStringS
    {
    public:
        // Constructors

        ArrayOfStringSRef(ArrayOfStringS &);
        ArrayOfStringSRef(ArrayOfStringSRef &);
        ArrayOfStringSRef(ArrayOfStringSRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfStringSRef, ArrayOfStringS);
    protected:
        friend class ArrayOfStringS;
        explicit ArrayOfStringSRef(const UTL_NO_ARGS &) : ArrayOfStringS(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfStringS1DRef : public ArrayOfStringS1D
    {
    public:
        // Constructors

        ArrayOfStringS1DRef(ArrayOfStringS1D &);
        ArrayOfStringS1DRef(ArrayOfStringS1DRef &);
        ArrayOfStringS1DRef(ArrayOfStringS1DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfStringS1DRef, ArrayOfStringS1D);
    protected:
        friend class ArrayOfStringS1D;
        explicit ArrayOfStringS1DRef(const UTL_NO_ARGS &) : ArrayOfStringS1D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfStringS2DRef : public ArrayOfStringS2D
    {
    public:
        // Constructors

        ArrayOfStringS2DRef(ArrayOfStringS2D &);
        ArrayOfStringS2DRef(ArrayOfStringS2DRef &);
        ArrayOfStringS2DRef(ArrayOfStringS2DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfStringS2DRef, ArrayOfStringS2D);
    protected:
        friend class ArrayOfStringS2D;
        explicit ArrayOfStringS2DRef(const UTL_NO_ARGS &) : ArrayOfStringS2D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfStringS3DRef : public ArrayOfStringS3D
    {
    public:
        // Constructors

        ArrayOfStringS3DRef(ArrayOfStringS3D &);
        ArrayOfStringS3DRef(ArrayOfStringS3DRef &);
        ArrayOfStringS3DRef(ArrayOfStringS3DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfStringS3DRef, ArrayOfStringS3D);
    protected:
        friend class ArrayOfStringS3D;
        explicit ArrayOfStringS3DRef(const UTL_NO_ARGS &) : ArrayOfStringS3D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfStringSLRef : public ArrayOfStringSL
    {
    public:
        // Constructors

        ArrayOfStringSLRef(ArrayOfStringSL &);
        ArrayOfStringSLRef(ArrayOfStringSLRef &);
        ArrayOfStringSLRef(ArrayOfStringSLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfStringSLRef, ArrayOfStringSL);
    protected:
        friend class ArrayOfStringSL;
        explicit ArrayOfStringSLRef(const UTL_NO_ARGS &) : ArrayOfStringSL(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfUnsignedMRef : public ArrayOfUnsignedM
    {
    public:
        // Constructors

        ArrayOfUnsignedMRef(ArrayOfUnsignedM &);
        ArrayOfUnsignedMRef(ArrayOfUnsignedMRef &);
        ArrayOfUnsignedMRef(ArrayOfUnsignedMRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedMRef, ArrayOfUnsignedM);
    protected:
        friend class ArrayOfUnsignedM;
        explicit ArrayOfUnsignedMRef(const UTL_NO_ARGS &) : ArrayOfUnsignedM(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfUnsignedM1DRef : public ArrayOfUnsignedM1D
    {
    public:
        // Constructors

        ArrayOfUnsignedM1DRef(ArrayOfUnsignedM1D &);
        ArrayOfUnsignedM1DRef(ArrayOfUnsignedM1DRef &);
        ArrayOfUnsignedM1DRef(ArrayOfUnsignedM1DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedM1DRef, ArrayOfUnsignedM1D);
    protected:
        friend class ArrayOfUnsignedM1D;
        explicit ArrayOfUnsignedM1DRef(const UTL_NO_ARGS &) : ArrayOfUnsignedM1D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfUnsignedM2DRef : public ArrayOfUnsignedM2D
    {
    public:
        // Constructors

        ArrayOfUnsignedM2DRef(ArrayOfUnsignedM2D &);
        ArrayOfUnsignedM2DRef(ArrayOfUnsignedM2DRef &);
        ArrayOfUnsignedM2DRef(ArrayOfUnsignedM2DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedM2DRef, ArrayOfUnsignedM2D);
    protected:
        friend class ArrayOfUnsignedM2D;
        explicit ArrayOfUnsignedM2DRef(const UTL_NO_ARGS &) : ArrayOfUnsignedM2D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfUnsignedM3DRef : public ArrayOfUnsignedM3D
    {
    public:
        // Constructors

        ArrayOfUnsignedM3DRef(ArrayOfUnsignedM3D &);
        ArrayOfUnsignedM3DRef(ArrayOfUnsignedM3DRef &);
        ArrayOfUnsignedM3DRef(ArrayOfUnsignedM3DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedM3DRef, ArrayOfUnsignedM3D);
    protected:
        friend class ArrayOfUnsignedM3D;
        explicit ArrayOfUnsignedM3DRef(const UTL_NO_ARGS &) : ArrayOfUnsignedM3D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfUnsignedMLRef : public ArrayOfUnsignedML
    {
    public:
        // Constructors

        ArrayOfUnsignedMLRef(ArrayOfUnsignedML &);
        ArrayOfUnsignedMLRef(ArrayOfUnsignedMLRef &);
        ArrayOfUnsignedMLRef(ArrayOfUnsignedMLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedMLRef, ArrayOfUnsignedML);
    protected:
        friend class ArrayOfUnsignedML;
        explicit ArrayOfUnsignedMLRef(const UTL_NO_ARGS &) : ArrayOfUnsignedML(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfUnsignedSRef : public ArrayOfUnsignedS
    {
    public:
        // Constructors

        ArrayOfUnsignedSRef(ArrayOfUnsignedS &);
        ArrayOfUnsignedSRef(ArrayOfUnsignedSRef &);
        ArrayOfUnsignedSRef(ArrayOfUnsignedSRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedSRef, ArrayOfUnsignedS);
    protected:
        friend class ArrayOfUnsignedS;
        explicit ArrayOfUnsignedSRef(const UTL_NO_ARGS &) : ArrayOfUnsignedS(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfUnsignedS1DRef : public ArrayOfUnsignedS1D
    {
    public:
        // Constructors

        ArrayOfUnsignedS1DRef(ArrayOfUnsignedS1D &);
        ArrayOfUnsignedS1DRef(ArrayOfUnsignedS1DRef &);
        ArrayOfUnsignedS1DRef(ArrayOfUnsignedS1DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedS1DRef, ArrayOfUnsignedS1D);
    protected:
        friend class ArrayOfUnsignedS1D;
        explicit ArrayOfUnsignedS1DRef(const UTL_NO_ARGS &) : ArrayOfUnsignedS1D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfUnsignedS2DRef : public ArrayOfUnsignedS2D
    {
    public:
        // Constructors

        ArrayOfUnsignedS2DRef(ArrayOfUnsignedS2D &);
        ArrayOfUnsignedS2DRef(ArrayOfUnsignedS2DRef &);
        ArrayOfUnsignedS2DRef(ArrayOfUnsignedS2DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedS2DRef, ArrayOfUnsignedS2D);
    protected:
        friend class ArrayOfUnsignedS2D;
        explicit ArrayOfUnsignedS2DRef(const UTL_NO_ARGS &) : ArrayOfUnsignedS2D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfUnsignedS3DRef : public ArrayOfUnsignedS3D
    {
    public:
        // Constructors

        ArrayOfUnsignedS3DRef(ArrayOfUnsignedS3D &);
        ArrayOfUnsignedS3DRef(ArrayOfUnsignedS3DRef &);
        ArrayOfUnsignedS3DRef(ArrayOfUnsignedS3DRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedS3DRef, ArrayOfUnsignedS3D);
    protected:
        friend class ArrayOfUnsignedS3D;
        explicit ArrayOfUnsignedS3DRef(const UTL_NO_ARGS &) : ArrayOfUnsignedS3D(UTL_NO_ARGS())
        {
        }
    };

    class ArrayOfUnsignedSLRef : public ArrayOfUnsignedSL
    {
    public:
        // Constructors

        ArrayOfUnsignedSLRef(ArrayOfUnsignedSL &);
        ArrayOfUnsignedSLRef(ArrayOfUnsignedSLRef &);
        ArrayOfUnsignedSLRef(ArrayOfUnsignedSLRef const &);
    public:
        // Operators
        SV_REF_INHERIT_ASSIGN(ArrayOfUnsignedSLRef, ArrayOfUnsignedSL);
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

