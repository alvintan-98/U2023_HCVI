#pragma once

// ****************************** Unison ***************************************
// UnisonVars.h
// Structured variable definitions.
// ****************************** Unison ***************************************

#include "BasicVars.h"


#include <typeinfo>

namespace UTL{ 
/** @file
@brief Defines @ref MagicVar "MagicVar" types and @ref GlobalSV "Global Structured Variables" */
// ***************************************************************************** 
// The MagicVar class is used to convey magic values such as UTL_VOID
// to and from the other structured variables.
/** @addtogroup MagicVar
@{

The MagicVar class is used to convey magic values such as #UTL_VOID
to and from the other structured variables.

The type conversion operators allow a MagicVar type to be used with any
structured variable.
*/
/** Use UTL_VOID to request no action or ignore parameter */
extern MagicVar UTL_VOID;			// use to request no action or ignore parameter
/** Use UTL_VOID_VALUE to place an ignore value in a Float, Unsigned, or Int Array element */
extern const UTL_VOID_VALUE_TYPE UTL_VOID_VALUE;// use to ignore value in a Float, Unsigned, or Int Array element
/** Use UTL_FAIL_VALUE to indicate a failure of the measure, such as a search with no transition. */
extern const double UTL_FAIL_VALUE;    // use to represent a fail value in a Float Array

    /** @brief Class for MagicVar */
    class MagicVar : public BasicVar
    {
    public:
    explicit MagicVar(int which = 0);
    MagicVar(const MagicVar &);
    ~MagicVar();

    MagicVar &operator = (const MagicVar &);
    public: // Conversion Operators
        operator IntS & () const;
        operator IntM & () const;
        operator IntS1D & () const;
        operator IntM1D & () const;
        operator IntS2D & () const;
        operator IntM2D & () const;
        operator IntS3D & () const;
        operator IntM3D & () const;
        operator IntSL & () const;
        operator IntML & () const;

        operator UnsignedS & () const;
        operator UnsignedM & () const;
        operator UnsignedS1D & () const;
        operator UnsignedM1D & () const;
        operator UnsignedS2D & () const;
        operator UnsignedM2D & () const;
        operator UnsignedS3D & () const;
        operator UnsignedM3D & () const;
        operator UnsignedSL & () const;
        operator UnsignedML & () const;

        operator FloatS & () const;
        operator FloatM & () const;
        operator FloatS1D & () const;
        operator FloatM1D & () const;
        operator FloatS2D & () const;
        operator FloatM2D & () const;
        operator FloatS3D & () const;
        operator FloatM3D & () const;
        operator FloatSL & () const;
        operator FloatML & () const;

        operator BoolS & () const;
        operator BoolM & () const;
        operator BoolS1D & () const;
        operator BoolM1D & () const;
        operator BoolS2D & () const;
        operator BoolM2D & () const;
        operator BoolS3D & () const;
        operator BoolM3D & () const;

        operator StringS & () const;
        operator StringM & () const;
        operator StringS1D & () const;
        operator StringM1D & () const;
        operator StringS2D & () const;
        operator StringM2D & () const;
        operator StringS3D & () const;
        operator StringM3D & () const;
        operator StringSL & () const;
        operator StringML & () const;

        operator ObjectS & () const;
        operator ObjectM & () const;
        operator ObjectS1D & () const;
        operator ObjectM1D & () const;
        operator ObjectS2D & () const;
        operator ObjectM2D & () const;
        operator ObjectS3D & () const;
        operator ObjectM3D & () const;
        operator ObjectSL & () const;
        operator ObjectML & () const;

        operator PinM & () const;
        operator PinML & () const;

        operator BasicEnumS & () const;
        operator BasicEnumM & () const;
        operator BasicEnumS1D & () const;
        operator BasicEnumM1D & () const;
        operator BasicEnumS2D & () const;
        operator BasicEnumM2D & () const;
        operator BasicEnumS3D & () const;
        operator BasicEnumM3D & () const;
        operator BasicEnumSL & () const;
        operator BasicEnumML & () const;

        operator ArrayOfBasicVar & () const;

        operator ArrayOfIntS & () const;
        operator ArrayOfIntM & () const;
        operator ArrayOfIntS1D & () const;
        operator ArrayOfIntM1D & () const;
        operator ArrayOfIntS2D & () const;
        operator ArrayOfIntM2D & () const;
        operator ArrayOfIntS3D & () const;
        operator ArrayOfIntM3D & () const;
        operator ArrayOfIntSL & () const;
        operator ArrayOfIntML & () const;

        operator ArrayOfUnsignedS & () const;
        operator ArrayOfUnsignedM & () const;
        operator ArrayOfUnsignedS1D & () const;
        operator ArrayOfUnsignedM1D & () const;
        operator ArrayOfUnsignedS2D & () const;
        operator ArrayOfUnsignedM2D & () const;
        operator ArrayOfUnsignedS3D & () const;
        operator ArrayOfUnsignedM3D & () const;
        operator ArrayOfUnsignedSL & () const;
        operator ArrayOfUnsignedML & () const;

        operator ArrayOfFloatS & () const;
        operator ArrayOfFloatM & () const;
        operator ArrayOfFloatS1D & () const;
        operator ArrayOfFloatM1D & () const;
        operator ArrayOfFloatS2D & () const;
        operator ArrayOfFloatM2D & () const;
        operator ArrayOfFloatS3D & () const;
        operator ArrayOfFloatM3D & () const;
        operator ArrayOfFloatSL & () const;
        operator ArrayOfFloatML & () const;

        operator ArrayOfBoolS & () const;
        operator ArrayOfBoolM & () const;
        operator ArrayOfBoolS1D & () const;
        operator ArrayOfBoolM1D & () const;
        operator ArrayOfBoolS2D & () const;
        operator ArrayOfBoolM2D & () const;
        operator ArrayOfBoolS3D & () const;
        operator ArrayOfBoolM3D & () const;

        operator ArrayOfStringS & () const;
        operator ArrayOfStringM & () const;
        operator ArrayOfStringS1D & () const;
        operator ArrayOfStringM1D & () const;
        operator ArrayOfStringS2D & () const;
        operator ArrayOfStringM2D & () const;
        operator ArrayOfStringS3D & () const;
        operator ArrayOfStringM3D & () const;
        operator ArrayOfStringSL & () const;
        operator ArrayOfStringML & () const;

        operator ArrayOfObjectS & () const;
        operator ArrayOfObjectM & () const;
        operator ArrayOfObjectS1D & () const;
        operator ArrayOfObjectM1D & () const;
        operator ArrayOfObjectS2D & () const;
        operator ArrayOfObjectM2D & () const;
        operator ArrayOfObjectS3D & () const;
        operator ArrayOfObjectM3D & () const;
        operator ArrayOfObjectSL & () const;
        operator ArrayOfObjectML & () const;

        operator ArrayOfBasicEnumS & () const;
        operator ArrayOfBasicEnumM & () const;
        operator ArrayOfBasicEnumS1D & () const;
        operator ArrayOfBasicEnumM1D & () const;
        operator ArrayOfBasicEnumS2D & () const;
        operator ArrayOfBasicEnumM2D & () const;
        operator ArrayOfBasicEnumS3D & () const;
        operator ArrayOfBasicEnumM3D & () const;
        operator ArrayOfBasicEnumSL & () const;
        operator ArrayOfBasicEnumML & () const;

        operator ArrayOfPinM & () const;
        operator ArrayOfPinML & () const;

        // Enum Vars

        template<class T> operator EnumS<T> & () const
        {
            return reinterpret_cast<EnumS<T>&>(UTL_VOID);
        }
        template<class T> operator EnumSL<T> & () const
        {
            return reinterpret_cast<EnumSL<T>&>(UTL_VOID);
        }
        template<class T> operator EnumS1D<T> & () const
        {
            return reinterpret_cast<EnumS1D<T>&>(UTL_VOID);
        }
        template<class T> operator EnumS2D<T> & () const
        {
            return reinterpret_cast<EnumS2D<T>&>(UTL_VOID);
        }
        template<class T> operator EnumS3D<T> & () const
        {
            return reinterpret_cast<EnumS3D<T>&>(UTL_VOID);
        }
        template<class T> operator EnumM<T> & () const
        {
            return reinterpret_cast<EnumM<T>&>(UTL_VOID);
        }
        template<class T> operator EnumML<T> & () const
        {
            return reinterpret_cast<EnumML<T>&>(UTL_VOID);
        }
        template<class T> operator EnumM1D<T> & () const
        {
            return reinterpret_cast<EnumM1D<T>&>(UTL_VOID);
        }
        template<class T> operator EnumM2D<T> & () const
        {
            return reinterpret_cast<EnumM2D<T>&>(UTL_VOID);
        }
        template<class T> operator EnumM3D<T> & () const
        {
            return reinterpret_cast<EnumM3D<T>&>(UTL_VOID);
        }

        // ArrayOfEnum

        template<class T> operator ArrayOfEnumS<T> & () const
        {
            return reinterpret_cast<ArrayOfEnumS<T>&>(UTL_VOID);
        }
        template<class T> operator ArrayOfEnumSL<T> & () const
        {
            return reinterpret_cast<ArrayOfEnumSL<T>&>(UTL_VOID);
        }
        template<class T> operator ArrayOfEnumS1D<T> & () const
        {
            return reinterpret_cast<ArrayOfEnumS1D<T>&>(UTL_VOID);
        }
        template<class T> operator ArrayOfEnumS2D<T> & () const
        {
            return reinterpret_cast<ArrayOfEnumS2D<T>&>(UTL_VOID);
        }
        template<class T> operator ArrayOfEnumS3D<T> & () const
        {
            return reinterpret_cast<ArrayOfEnumS3D<T>&>(UTL_VOID);
        }
        template<class T> operator ArrayOfEnumM<T> & () const
        {
            return reinterpret_cast<ArrayOfEnumM<T>&>(UTL_VOID);
        }
        template<class T> operator ArrayOfEnumML<T> & () const
        {
            return reinterpret_cast<ArrayOfEnumML<T>&>(UTL_VOID);
        }
        template<class T> operator ArrayOfEnumM1D<T> & () const
        {
            return reinterpret_cast<ArrayOfEnumM1D<T>&>(UTL_VOID);
        }
        template<class T> operator ArrayOfEnumM2D<T> & () const
        {
            return reinterpret_cast<ArrayOfEnumM2D<T>&>(UTL_VOID);
        }
        template<class T> operator ArrayOfEnumM3D<T> & () const
        {
            return reinterpret_cast<ArrayOfEnumM3D<T>&>(UTL_VOID);
        }

        // ObjectAccess
        operator Object & () const;
        operator Adapterboard & () const;
        operator PinType & () const;
        operator Bin & () const;
        operator BinMap & () const;
        operator Mask & () const;
        operator Parameter & () const;
        operator Sites & () const;
        operator Spec & () const;
        operator WaferMap & () const;
        operator Expression & () const;
        operator Log & () const;
        operator OpVar & () const;
        operator Flow & () const;
        operator FlowNode & () const;
        operator SubFlow & () const;
        operator TestGroup & () const;
        operator Levels & () const;
        operator DeviceSetup & () const;
        operator Axis & () const;
        operator Margin & () const;
        operator Search & () const;
        operator BitMap & () const;
        operator MemoryDescriptor & () const;
        operator Pattern & () const;
        operator PatternBurst & () const;
        operator PatternSetup & () const;
        operator WaveformTable & () const;
        operator FunctionCall & () const;
        operator RunTimeCache & () const;
        operator TestProgram & () const;
        operator SyncTable & () const;
        operator SerMap & () const;
        operator LimitTable & () const;
        operator LimitStruct & () const;
        operator DataPlot & () const;
        operator PlotWS & () const;
        operator Shmoo & () const;
    private:
};

bool operator == (const MagicVar &, const BasicVar &);
bool operator != (const MagicVar &, const BasicVar &);
bool operator == (const MagicVar &, const UTL::Object &);
bool operator != (const MagicVar &, const UTL::Object &);
/** @} */

// ***************************************************************************** 
// The following are one to one definitions of Global variables that store an SV
// and return it based off a basic syntax. The variables are small classes that
// point to an instance of an SV in the system library. The Global variables are
// identified by a supplied variable name (first parameter of the constructor). 
// The variable name provides two features:
// 1) The ability to connect back up to the original variable when the application 
//    library is reloaded.
// 2) The ability for two application libraies to point to the same global variable
//    without library cross referencing.
// The Global variables an initialization rule that is passed in which is one of:
//    INIT_ON_CREATION - initialize the variable once (default setting)
//    INIT_ON_LOAD - re-initialize the variable with the specified value when constructed with INIT_ON_LOAD
//    INIT_ON_START - re-initialize the variable before start with specified value
// There are nine methods that all the Global variables support:
// 1) Default constructor
//    Will create the global variable based on the specified name and initialization
//    rule. The value of the global variable will be the default value of the SV type.
// 2) Initialization constructor
//    Will create the global variable based on the specified name, initial value, and
//    initialization rule. The value of the variable will be the specified initial
//    value on the first time the variable is create for the specified name. This will
//    also be the value used for any re-initialization.
// 3) Copy constructor
//    Will create the global variable based on another global variable of the same type.
//    A warning should be given, there can be order dependencies if referring to a
//    global variable in another file. The initialization rule and default values are
//    also taken from the specified global variable.
// 4) Destructor
//    Required by the compiler.
// 5) operator equal (same type)
//    Allows one global variable's SV to be assigned to the value of another global
//    variable of the exact same type.
// 6 & 7) Value method
//    A method for accessing the SV within the global variable. The method returns
//    a C++ reference to the internal SV which can be operated upon.
// 8 & 9) access operator
//    An operator that the compiler will use when providing the global variable to a
//    function or method that requires the SV type stored within it. The automatic
//    conversion will only covert to a variable of the exact type of the internal
//    SV and will only convert when on the right hand side of an equation.
//
// Examples:
//    GlobalFloatS VccNom("VccNom", FloatS(3.5), INIT_ON_START);
//    GlobalPinML AllPins("AllPins", PinML("AllPins"));
//    GlobalPinM VCC("GLOBAL_VCC", PinM("VCC"));
//    static GlobalIntS Handle1("MyFunc_cpp_Handle1");


class BaseGlobalVar {
    public:
	const BasicVar &GetValue() const;
    protected:
	BaseGlobalVar(const char *, const BasicVar &, GLOBAL_VAR_INIT);
	~BaseGlobalVar();

	BaseGlobalVar &operator = (const BaseGlobalVar &);
	BasicVar &Var;
    private:
	BaseGlobalVar();
	BaseGlobalVar(const BaseGlobalVar &);
};
std::ostream &operator << (std::ostream &ostr, const BaseGlobalVar &sv);


// *****************************************************************************
/** @addtogroup GlobalVar
@{

@anchor GlobalSV        
@par Global Structured Variables

The Global Structured Variables store a Structured Variable 
and return it using a basic syntax. The variables are small classes that
point to an instance of a structured variable in the system library. The Global variables are
identified by a supplied variable name (first parameter of the constructor).
 
The variable name provides two features:
-# The ability to connect back up to the original variable with its contents intact 
   when the application library is reloaded.
-# The ability for two application libraries to point to the same global variable
   without library cross referencing.
   
The Global variables have an initialization rule that is passed in which is one of:
- #INIT_ON_CREATION - initialize the variable with the specified value only once (default setting)
- #INIT_ON_LOAD - re-initialize the variable with the specified value when constructed with INIT_ON_LOAD
- #INIT_ON_START - re-initialize the variable with the specified value before each program start


All Global Structured Variables support the following methods:
@starttable
  @startrow
    @header{ synopsis }
    @header{ purpose }
    @header{ description }
  @endrow
  @startrow
    @cell{GlobalTYPE(const char *var_name\, GLOBAL_VAR_INIT init=#INIT_ON_CREATION);}
    @cell{ Default constructor }
    @cell{ Creates the global variable based on the specified name and initialization
           rule. The value of the global variable will be the default value of the 
           structured variable type.}
  @endrow
  @startrow
    @cell{ GlobalTYPE(const char *var_name\, const TYPE &val\, GLOBAL_VAR_INIT init=#INIT_ON_CREATION);}
    @cell{ Initialization constructor }
    @cell{ Creates the global variable based on the specified name\, initial value\, and
        initialization rule. The value of the variable will be the specified initial
        value on the first time the variable is create for the specified name. This will
        also be the value used for any re-initialization.}
  @endrow
  @startrow
    @cell{GlobalTYPE(const char *var_name\, const GlobalTYPE &ot\, GLOBAL_VAR_INIT init=#INIT_ON_CREATION); }
    @cell{Copy constructor }
    @cell{ Creates the global variable based on another global variable of the same type.
        There can be order dependencies if referring to a
        global variable in another file. The initialization rule and default values are
        also taken from the specified global variable.}
  @endrow
  @startrow
    @cell{~GlobalTYPE(); }
    @cell{Destructor }
    @cell{ Required by the compiler.}
  @endrow
  @startrow
    @cell{GlobalTYPE &operator = (const GlobalTYPE &ot); }
    @cell{operator equal (same type) }
    @cell{ Allows one global variable to be assigned to the value of another global
           variable of the exact same type.}
  @endrow
  @startrow
    @cell{ TYPE &Value(); <br> const TYPE &Value() const;}
    @cell{ Value method}
    @cell{ A method for accessing the structured variable within the global variable. The method returns
           a C++ reference to the internal structured variable which can be operated upon.}
  @endrow
  @startrow
    @cell{ operator TYPE &(); <br> operator const TYPE &() const; }
    @cell{ access operator }
    @cell{ An operator that the compiler will use when providing the global variable to a
        function or method that requires the structured variable type stored within it. The automatic
        conversion will only convert to a variable of the exact type of the internal
        structured variable and will only convert when on the right hand side of an equation. }
  @endrow
@endtable
          
There is a GlobalTYPE for each of the structured variable types.

Global structured variables are meant to survive the recompilation and
reload of the libraries that define them. This allows the shared storage
of data that is difficult to replicate, such as calibration or big
computations, even while debugging. Because they are persistent, editing
or removing a Global structured variable once instantiated usually means
saving, compiling, unloading, and reloading the program.

@par Example
          
Suppose we have two Application Libraries and we want to share IntM data 
between them:
- AppLib_A consists of a.cpp, b.cpp, and a.h
- AppLib_C consists of c.cpp and c.h

File a.h declares and initializes the Global Variable. 
The initial value is set to 3 and everytime AppLib_A is reloaded it will be re-initialize back to 3:
@code
// file a.h
#include <Unison.h>
static GlobalIntM myGlobal2("GlobalHandle", 3, INIT_ON_LOAD);

IntM GetGlobal();
IntM AddToGlobal(IntM addVal);
@endcode

Files a.cpp and b.cpp use the global variable by the myGlobal2 name it is declared as in a.h:
@code
// file a.cpp
#include "a.h"

IntM GetGlobal()
{
  return myGlobal2;
}
@endcode
 
        
@code
// file b.cpp
#include "a.h"

IntM AddToGlobal(IntM addVal) {
  myGlobal2.Value() += addVal;
  return myGlobal2;
}
@endcode

The AppLibC can use the variable under another local name. What makes them both the
same is that they both reference the same name in the system memory (in  this example,
"GlobalHandle"). Here is c.h:
@code
// file c.h
#include <Unison.h>
GlobalIntM myXYZ("GlobalHandle");

IntM AddMoreToGlobal(IntM addVal);
@endcode

c.cpp uses the variable name myXYZ, as declared in c.h:
@code
// file c.cpp
#include "c.h"

IntM AddMoreToGlobal(IntM addVal) {
  myXYZ.Value() += addVal;
  return myXYZ;
}
@endcode

Of course to diminish the confusion, the same name can be used everywhere:
@code
#include <Unison.h>
static GlobalIntM myXYZ("myXYZ");
@endcode

*/

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalIntS : public BaseGlobalVar {
    public:
        GlobalIntS(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntS(const char *var_name, const IntS &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntS(const char *var_name, const GlobalIntS &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalIntS();
        GlobalIntS &operator = (const GlobalIntS &ot);
        IntS &Value();
        const IntS &Value() const;
        operator IntS &();
        operator const IntS &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalIntM : public BaseGlobalVar {
    public:
        GlobalIntM(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntM(const char *var_name, const IntM &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntM(const char *var_name, const GlobalIntM &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalIntM();
        GlobalIntM &operator = (const GlobalIntM &ot);
        IntM &Value();
        const IntM &Value() const;
        operator IntM &();
        operator const IntM &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalIntS1D : public BaseGlobalVar {
    public:
        GlobalIntS1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntS1D(const char *var_name, const IntS1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntS1D(const char *var_name, const GlobalIntS1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalIntS1D();
        GlobalIntS1D &operator = (const GlobalIntS1D &ot);
        IntS1D &Value();
        const IntS1D &Value() const;
        operator IntS1D &();
        operator const IntS1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalIntM1D : public BaseGlobalVar {
    public:
        GlobalIntM1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntM1D(const char *var_name, const IntM1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntM1D(const char *var_name, const GlobalIntM1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalIntM1D();
        GlobalIntM1D &operator = (const GlobalIntM1D &ot);
        IntM1D &Value();
        const IntM1D &Value() const;
        operator IntM1D &();
        operator const IntM1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalIntS2D : public BaseGlobalVar {
    public:
        GlobalIntS2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntS2D(const char *var_name, const IntS2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntS2D(const char *var_name, const GlobalIntS2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalIntS2D();
        GlobalIntS2D &operator = (const GlobalIntS2D &ot);
        IntS2D &Value();
        const IntS2D &Value() const;
        operator IntS2D &();
        operator const IntS2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalIntM2D : public BaseGlobalVar {
    public:
        GlobalIntM2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntM2D(const char *var_name, const IntM2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntM2D(const char *var_name, const GlobalIntM2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalIntM2D();
        GlobalIntM2D &operator = (const GlobalIntM2D &ot);
        IntM2D &Value();
        const IntM2D &Value() const;
        operator IntM2D &();
        operator const IntM2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalIntS3D : public BaseGlobalVar {
    public:
        GlobalIntS3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntS3D(const char *var_name, const IntS3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntS3D(const char *var_name, const GlobalIntS3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalIntS3D();
        GlobalIntS3D &operator = (const GlobalIntS3D &ot);
        IntS3D &Value();
        const IntS3D &Value() const;
        operator IntS3D &();
        operator const IntS3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalIntM3D : public BaseGlobalVar {
    public:
        GlobalIntM3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntM3D(const char *var_name, const IntM3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntM3D(const char *var_name, const GlobalIntM3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalIntM3D();
        GlobalIntM3D &operator = (const GlobalIntM3D &ot);
        IntM3D &Value();
        const IntM3D &Value() const;
        operator IntM3D &();
        operator const IntM3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalIntSL : public BaseGlobalVar {
    public:
        GlobalIntSL(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntSL(const char *var_name, const IntSL &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntSL(const char *var_name, const GlobalIntSL &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalIntSL();
        GlobalIntSL &operator = (const GlobalIntSL &ot);
        IntSL &Value();
        const IntSL &Value() const;
        operator IntSL &();
        operator const IntSL &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalIntML : public BaseGlobalVar {
    public:
        GlobalIntML(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntML(const char *var_name, const IntML &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalIntML(const char *var_name, const GlobalIntML &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalIntML();
        GlobalIntML &operator = (const GlobalIntML &ot);
        IntML &Value();
        const IntML &Value() const;
        operator IntML &();
        operator const IntML &() const;
    private:
};

// *****************************************************************************

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalUnsignedS : public BaseGlobalVar {
    public:
        GlobalUnsignedS(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedS(const char *var_name, const UnsignedS &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedS(const char *var_name, const GlobalUnsignedS &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalUnsignedS();
        GlobalUnsignedS &operator = (const GlobalUnsignedS &ot);
        UnsignedS &Value();
        const UnsignedS &Value() const;
        operator UnsignedS &();
        operator const UnsignedS &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalUnsignedM : public BaseGlobalVar {
    public:
        GlobalUnsignedM(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedM(const char *var_name, const UnsignedM &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedM(const char *var_name, const GlobalUnsignedM &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalUnsignedM();
        GlobalUnsignedM &operator = (const GlobalUnsignedM &ot);
        UnsignedM &Value();
        const UnsignedM &Value() const;
        operator UnsignedM &();
        operator const UnsignedM &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalUnsignedS1D : public BaseGlobalVar {
    public:
        GlobalUnsignedS1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedS1D(const char *var_name, const UnsignedS1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedS1D(const char *var_name, const GlobalUnsignedS1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalUnsignedS1D();
        GlobalUnsignedS1D &operator = (const GlobalUnsignedS1D &ot);
        UnsignedS1D &Value();
        const UnsignedS1D &Value() const;
        operator UnsignedS1D &();
        operator const UnsignedS1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalUnsignedM1D : public BaseGlobalVar {
    public:
        GlobalUnsignedM1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedM1D(const char *var_name, const UnsignedM1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedM1D(const char *var_name, const GlobalUnsignedM1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalUnsignedM1D();
        GlobalUnsignedM1D &operator = (const GlobalUnsignedM1D &ot);
        UnsignedM1D &Value();
        const UnsignedM1D &Value() const;
        operator UnsignedM1D &();
        operator const UnsignedM1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalUnsignedS2D : public BaseGlobalVar {
    public:
        GlobalUnsignedS2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedS2D(const char *var_name, const UnsignedS2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedS2D(const char *var_name, const GlobalUnsignedS2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalUnsignedS2D();
        GlobalUnsignedS2D &operator = (const GlobalUnsignedS2D &ot);
        UnsignedS2D &Value();
        const UnsignedS2D &Value() const;
        operator UnsignedS2D &();
        operator const UnsignedS2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalUnsignedM2D : public BaseGlobalVar {
    public:
        GlobalUnsignedM2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedM2D(const char *var_name, const UnsignedM2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedM2D(const char *var_name, const GlobalUnsignedM2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalUnsignedM2D();
        GlobalUnsignedM2D &operator = (const GlobalUnsignedM2D &ot);
        UnsignedM2D &Value();
        const UnsignedM2D &Value() const;
        operator UnsignedM2D &();
        operator const UnsignedM2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalUnsignedS3D : public BaseGlobalVar {
    public:
        GlobalUnsignedS3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedS3D(const char *var_name, const UnsignedS3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedS3D(const char *var_name, const GlobalUnsignedS3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalUnsignedS3D();
        GlobalUnsignedS3D &operator = (const GlobalUnsignedS3D &ot);
        UnsignedS3D &Value();
        const UnsignedS3D &Value() const;
        operator UnsignedS3D &();
        operator const UnsignedS3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalUnsignedM3D : public BaseGlobalVar {
    public:
        GlobalUnsignedM3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedM3D(const char *var_name, const UnsignedM3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedM3D(const char *var_name, const GlobalUnsignedM3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalUnsignedM3D();
        GlobalUnsignedM3D &operator = (const GlobalUnsignedM3D &ot);
        UnsignedM3D &Value();
        const UnsignedM3D &Value() const;
        operator UnsignedM3D &();
        operator const UnsignedM3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalUnsignedSL : public BaseGlobalVar {
    public:
        GlobalUnsignedSL(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedSL(const char *var_name, const UnsignedSL &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedSL(const char *var_name, const GlobalUnsignedSL &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalUnsignedSL();
        GlobalUnsignedSL &operator = (const GlobalUnsignedSL &ot);
        UnsignedSL &Value();
        const UnsignedSL &Value() const;
        operator UnsignedSL &();
        operator const UnsignedSL &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalUnsignedML : public BaseGlobalVar {
    public:
        GlobalUnsignedML(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedML(const char *var_name, const UnsignedML &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalUnsignedML(const char *var_name, const GlobalUnsignedML &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalUnsignedML();
        GlobalUnsignedML &operator = (const GlobalUnsignedML &ot);
        UnsignedML &Value();
        const UnsignedML &Value() const;
        operator UnsignedML &();
        operator const UnsignedML &() const;
    private:
};

// *****************************************************************************

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalFloatS : public BaseGlobalVar {
    public:
        GlobalFloatS(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatS(const char *var_name, const FloatS &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatS(const char *var_name, const GlobalFloatS &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalFloatS();
        GlobalFloatS &operator = (const GlobalFloatS &ot);
        FloatS &Value();
        const FloatS &Value() const;
        operator FloatS &();
        operator const FloatS &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalFloatM : public BaseGlobalVar {
    public:
        GlobalFloatM(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatM(const char *var_name, const FloatM &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatM(const char *var_name, const GlobalFloatM &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalFloatM();
        GlobalFloatM &operator = (const GlobalFloatM &ot);
        FloatM &Value();
        const FloatM &Value() const;
        operator FloatM &();
        operator const FloatM &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalFloatS1D : public BaseGlobalVar {
    public:
        GlobalFloatS1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatS1D(const char *var_name, const FloatS1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatS1D(const char *var_name, const GlobalFloatS1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalFloatS1D();
        GlobalFloatS1D &operator = (const GlobalFloatS1D &ot);
        FloatS1D &Value();
        const FloatS1D &Value() const;
        operator FloatS1D &();
        operator const FloatS1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalFloatM1D : public BaseGlobalVar {
    public:
        GlobalFloatM1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatM1D(const char *var_name, const FloatM1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatM1D(const char *var_name, const GlobalFloatM1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalFloatM1D();
        GlobalFloatM1D &operator = (const GlobalFloatM1D &ot);
        FloatM1D &Value();
        const FloatM1D &Value() const;
        operator FloatM1D &();
        operator const FloatM1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalFloatS2D : public BaseGlobalVar {
    public:
        GlobalFloatS2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatS2D(const char *var_name, const FloatS2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatS2D(const char *var_name, const GlobalFloatS2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalFloatS2D();
        GlobalFloatS2D &operator = (const GlobalFloatS2D &ot);
        FloatS2D &Value();
        const FloatS2D &Value() const;
        operator FloatS2D &();
        operator const FloatS2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalFloatM2D : public BaseGlobalVar {
    public:
        GlobalFloatM2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatM2D(const char *var_name, const FloatM2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatM2D(const char *var_name, const GlobalFloatM2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalFloatM2D();
        GlobalFloatM2D &operator = (const GlobalFloatM2D &ot);
        FloatM2D &Value();
        const FloatM2D &Value() const;
        operator FloatM2D &();
        operator const FloatM2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalFloatS3D : public BaseGlobalVar {
    public:
        GlobalFloatS3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatS3D(const char *var_name, const FloatS3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatS3D(const char *var_name, const GlobalFloatS3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalFloatS3D();
        GlobalFloatS3D &operator = (const GlobalFloatS3D &ot);
        FloatS3D &Value();
        const FloatS3D &Value() const;
        operator FloatS3D &();
        operator const FloatS3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalFloatM3D : public BaseGlobalVar {
    public:
        GlobalFloatM3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatM3D(const char *var_name, const FloatM3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatM3D(const char *var_name, const GlobalFloatM3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalFloatM3D();
        GlobalFloatM3D &operator = (const GlobalFloatM3D &ot);
        FloatM3D &Value();
        const FloatM3D &Value() const;
        operator FloatM3D &();
        operator const FloatM3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalFloatSL : public BaseGlobalVar {
    public:
        GlobalFloatSL(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatSL(const char *var_name, const FloatSL &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatSL(const char *var_name, const GlobalFloatSL &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalFloatSL();
        GlobalFloatSL &operator = (const GlobalFloatSL &ot);
        FloatSL &Value();
        const FloatSL &Value() const;
        operator FloatSL &();
        operator const FloatSL &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalFloatML : public BaseGlobalVar {
    public:
        GlobalFloatML(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatML(const char *var_name, const FloatML &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalFloatML(const char *var_name, const GlobalFloatML &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalFloatML();
        GlobalFloatML &operator = (const GlobalFloatML &ot);
        FloatML &Value();
        const FloatML &Value() const;
        operator FloatML &();
        operator const FloatML &() const;
    private:
};

// *****************************************************************************

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalBoolS : public BaseGlobalVar {
    public:
        GlobalBoolS(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalBoolS(const char *var_name, const BoolS &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalBoolS(const char *var_name, const GlobalBoolS &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalBoolS();
        GlobalBoolS &operator = (const GlobalBoolS &ot);
        BoolS &Value();
        const BoolS &Value() const;
        operator BoolS &();
        operator const BoolS &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalBoolM : public BaseGlobalVar {
    public:
        GlobalBoolM(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalBoolM(const char *var_name, const BoolM &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalBoolM(const char *var_name, const GlobalBoolM &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalBoolM();
        GlobalBoolM &operator = (const GlobalBoolM &ot);
        BoolM &Value();
        const BoolM &Value() const;
        operator BoolM &();
        operator const BoolM &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalBoolS1D : public BaseGlobalVar {
    public:
        GlobalBoolS1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalBoolS1D(const char *var_name, const BoolS1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalBoolS1D(const char *var_name, const GlobalBoolS1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalBoolS1D();
        GlobalBoolS1D &operator = (const GlobalBoolS1D &ot);
        BoolS1D &Value();
        const BoolS1D &Value() const;
        operator BoolS1D &();
        operator const BoolS1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalBoolM1D : public BaseGlobalVar {
    public:
        GlobalBoolM1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalBoolM1D(const char *var_name, const BoolM1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalBoolM1D(const char *var_name, const GlobalBoolM1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalBoolM1D();
        GlobalBoolM1D &operator = (const GlobalBoolM1D &ot);
        BoolM1D &Value();
        const BoolM1D &Value() const;
        operator BoolM1D &();
        operator const BoolM1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalBoolS2D : public BaseGlobalVar {
    public:
        GlobalBoolS2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalBoolS2D(const char *var_name, const BoolS2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalBoolS2D(const char *var_name, const GlobalBoolS2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalBoolS2D();
        GlobalBoolS2D &operator = (const GlobalBoolS2D &ot);
        BoolS2D &Value();
        const BoolS2D &Value() const;
        operator BoolS2D &();
        operator const BoolS2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalBoolM2D : public BaseGlobalVar {
    public:
        GlobalBoolM2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalBoolM2D(const char *var_name, const BoolM2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalBoolM2D(const char *var_name, const GlobalBoolM2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalBoolM2D();
        GlobalBoolM2D &operator = (const GlobalBoolM2D &ot);
        BoolM2D &Value();
        const BoolM2D &Value() const;
        operator BoolM2D &();
        operator const BoolM2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalBoolS3D : public BaseGlobalVar {
    public:
        GlobalBoolS3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalBoolS3D(const char *var_name, const BoolS3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalBoolS3D(const char *var_name, const GlobalBoolS3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalBoolS3D();
        GlobalBoolS3D &operator = (const GlobalBoolS3D &ot);
        BoolS3D &Value();
        const BoolS3D &Value() const;
        operator BoolS3D &();
        operator const BoolS3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalBoolM3D : public BaseGlobalVar {
    public:
        GlobalBoolM3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalBoolM3D(const char *var_name, const BoolM3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalBoolM3D(const char *var_name, const GlobalBoolM3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalBoolM3D();
        GlobalBoolM3D &operator = (const GlobalBoolM3D &ot);
        BoolM3D &Value();
        const BoolM3D &Value() const;
        operator BoolM3D &();
        operator const BoolM3D &() const;
    private:
};

// *****************************************************************************

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalStringS : public BaseGlobalVar {
    public:
        GlobalStringS(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringS(const char *var_name, const StringS &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringS(const char *var_name, const GlobalStringS &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalStringS();
        GlobalStringS &operator = (const GlobalStringS &ot);
        StringS &Value();
        const StringS &Value() const;
        operator StringS &();
        operator const StringS &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalStringM : public BaseGlobalVar {
    public:
        GlobalStringM(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringM(const char *var_name, const StringM &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringM(const char *var_name, const GlobalStringM &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalStringM();
        GlobalStringM &operator = (const GlobalStringM &ot);
        StringM &Value();
        const StringM &Value() const;
        operator StringM &();
        operator const StringM &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalStringS1D : public BaseGlobalVar {
    public:
        GlobalStringS1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringS1D(const char *var_name, const StringS1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringS1D(const char *var_name, const GlobalStringS1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalStringS1D();
        GlobalStringS1D &operator = (const GlobalStringS1D &ot);
        StringS1D &Value();
        const StringS1D &Value() const;
        operator StringS1D &();
        operator const StringS1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalStringM1D : public BaseGlobalVar {
    public:
        GlobalStringM1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringM1D(const char *var_name, const StringM1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringM1D(const char *var_name, const GlobalStringM1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalStringM1D();
        GlobalStringM1D &operator = (const GlobalStringM1D &ot);
        StringM1D &Value();
        const StringM1D &Value() const;
        operator StringM1D &();
        operator const StringM1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalStringS2D : public BaseGlobalVar {
    public:
        GlobalStringS2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringS2D(const char *var_name, const StringS2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringS2D(const char *var_name, const GlobalStringS2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalStringS2D();
        GlobalStringS2D &operator = (const GlobalStringS2D &ot);
        StringS2D &Value();
        const StringS2D &Value() const;
        operator StringS2D &();
        operator const StringS2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalStringM2D : public BaseGlobalVar {
    public:
        GlobalStringM2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringM2D(const char *var_name, const StringM2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringM2D(const char *var_name, const GlobalStringM2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalStringM2D();
        GlobalStringM2D &operator = (const GlobalStringM2D &ot);
        StringM2D &Value();
        const StringM2D &Value() const;
        operator StringM2D &();
        operator const StringM2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalStringS3D : public BaseGlobalVar {
    public:
        GlobalStringS3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringS3D(const char *var_name, const StringS3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringS3D(const char *var_name, const GlobalStringS3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalStringS3D();
        GlobalStringS3D &operator = (const GlobalStringS3D &ot);
        StringS3D &Value();
        const StringS3D &Value() const;
        operator StringS3D &();
        operator const StringS3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalStringM3D : public BaseGlobalVar {
    public:
        GlobalStringM3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringM3D(const char *var_name, const StringM3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringM3D(const char *var_name, const GlobalStringM3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalStringM3D();
        GlobalStringM3D &operator = (const GlobalStringM3D &ot);
        StringM3D &Value();
        const StringM3D &Value() const;
        operator StringM3D &();
        operator const StringM3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalStringSL : public BaseGlobalVar {
    public:
        GlobalStringSL(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringSL(const char *var_name, const StringSL &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringSL(const char *var_name, const GlobalStringSL &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalStringSL();
        GlobalStringSL &operator = (const GlobalStringSL &ot);
        StringSL &Value();
        const StringSL &Value() const;
        operator StringSL &();
        operator const StringSL &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalStringML : public BaseGlobalVar {
    public:
        GlobalStringML(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringML(const char *var_name, const StringML &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalStringML(const char *var_name, const GlobalStringML &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalStringML();
        GlobalStringML &operator = (const GlobalStringML &ot);
        StringML &Value();
        const StringML &Value() const;
        operator StringML &();
        operator const StringML &() const;
    private:
};

// *****************************************************************************

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalObjectS : public BaseGlobalVar {
    public:
        GlobalObjectS(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectS(const char *var_name, const ObjectS &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectS(const char *var_name, const GlobalObjectS &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalObjectS();
        GlobalObjectS &operator = (const GlobalObjectS &ot);
        ObjectS &Value();
        const ObjectS &Value() const;
        operator ObjectS &();
        operator const ObjectS &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalObjectM : public BaseGlobalVar {
    public:
        GlobalObjectM(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectM(const char *var_name, const ObjectM &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectM(const char *var_name, const GlobalObjectM &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalObjectM();
        GlobalObjectM &operator = (const GlobalObjectM &ot);
        ObjectM &Value();
        const ObjectM &Value() const;
        operator ObjectM &();
        operator const ObjectM &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalObjectS1D : public BaseGlobalVar {
    public:
        GlobalObjectS1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectS1D(const char *var_name, const ObjectS1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectS1D(const char *var_name, const GlobalObjectS1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalObjectS1D();
        GlobalObjectS1D &operator = (const GlobalObjectS1D &ot);
        ObjectS1D &Value();
        const ObjectS1D &Value() const;
        operator ObjectS1D &();
        operator const ObjectS1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalObjectM1D : public BaseGlobalVar {
    public:
        GlobalObjectM1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectM1D(const char *var_name, const ObjectM1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectM1D(const char *var_name, const GlobalObjectM1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalObjectM1D();
        GlobalObjectM1D &operator = (const GlobalObjectM1D &ot);
        ObjectM1D &Value();
        const ObjectM1D &Value() const;
        operator ObjectM1D &();
        operator const ObjectM1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalObjectS2D : public BaseGlobalVar {
    public:
        GlobalObjectS2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectS2D(const char *var_name, const ObjectS2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectS2D(const char *var_name, const GlobalObjectS2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalObjectS2D();
        GlobalObjectS2D &operator = (const GlobalObjectS2D &ot);
        ObjectS2D &Value();
        const ObjectS2D &Value() const;
        operator ObjectS2D &();
        operator const ObjectS2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalObjectM2D : public BaseGlobalVar {
    public:
        GlobalObjectM2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectM2D(const char *var_name, const ObjectM2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectM2D(const char *var_name, const GlobalObjectM2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalObjectM2D();
        GlobalObjectM2D &operator = (const GlobalObjectM2D &ot);
        ObjectM2D &Value();
        const ObjectM2D &Value() const;
        operator ObjectM2D &();
        operator const ObjectM2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalObjectS3D : public BaseGlobalVar {
    public:
        GlobalObjectS3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectS3D(const char *var_name, const ObjectS3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectS3D(const char *var_name, const GlobalObjectS3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalObjectS3D();
        GlobalObjectS3D &operator = (const GlobalObjectS3D &ot);
        ObjectS3D &Value();
        const ObjectS3D &Value() const;
        operator ObjectS3D &();
        operator const ObjectS3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalObjectM3D : public BaseGlobalVar {
    public:
        GlobalObjectM3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectM3D(const char *var_name, const ObjectM3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectM3D(const char *var_name, const GlobalObjectM3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalObjectM3D();
        GlobalObjectM3D &operator = (const GlobalObjectM3D &ot);
        ObjectM3D &Value();
        const ObjectM3D &Value() const;
        operator ObjectM3D &();
        operator const ObjectM3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalObjectSL : public BaseGlobalVar {
    public:
        GlobalObjectSL(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectSL(const char *var_name, const ObjectSL &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectSL(const char *var_name, const GlobalObjectSL &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalObjectSL();
        GlobalObjectSL &operator = (const GlobalObjectSL &ot);
        ObjectSL &Value();
        const ObjectSL &Value() const;
        operator ObjectSL &();
        operator const ObjectSL &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalObjectML : public BaseGlobalVar {
    public:
        GlobalObjectML(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectML(const char *var_name, const ObjectML &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalObjectML(const char *var_name, const GlobalObjectML &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalObjectML();
        GlobalObjectML &operator = (const GlobalObjectML &ot);
        ObjectML &Value();
        const ObjectML &Value() const;
        operator ObjectML &();
        operator const ObjectML &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalPinM : public BaseGlobalVar {
    public:
        GlobalPinM(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalPinM(const char *var_name, const PinM &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalPinM(const char *var_name, const GlobalPinM &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalPinM();
        GlobalPinM &operator = (const GlobalPinM &ot);
	PinML operator + (const GlobalPinM &) const;
        PinM &Value();
        const PinM &Value() const;
        operator PinM &();
        operator const PinM &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalPinML : public BaseGlobalVar {
    public:
        GlobalPinML(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalPinML(const char *var_name, const PinML &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalPinML(const char *var_name, const GlobalPinML &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalPinML();
        GlobalPinML &operator = (const GlobalPinML &ot);
	PinML operator + (const GlobalPinM &) const;
	PinML operator + (const GlobalPinML &) const;
	PinML operator - (const GlobalPinM &) const;
	PinML operator - (const GlobalPinML &) const;
        PinML &Value();
        const PinML &Value() const;
        operator PinML &();
        operator const PinML &() const;
    private:
};

// *****************************************************************************

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfIntS : public BaseGlobalVar {
    public:
        GlobalArrayOfIntS(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntS(const char *var_name, const ArrayOfIntS &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntS(const char *var_name, const GlobalArrayOfIntS &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfIntS();
        GlobalArrayOfIntS &operator = (const GlobalArrayOfIntS &ot);
        ArrayOfIntS &Value();
        const ArrayOfIntS &Value() const;
        operator ArrayOfIntS &();
        operator const ArrayOfIntS &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfIntM : public BaseGlobalVar {
    public:
        GlobalArrayOfIntM(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntM(const char *var_name, const ArrayOfIntM &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntM(const char *var_name, const GlobalArrayOfIntM &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfIntM();
        GlobalArrayOfIntM &operator = (const GlobalArrayOfIntM &ot);
        ArrayOfIntM &Value();
        const ArrayOfIntM &Value() const;
        operator ArrayOfIntM &();
        operator const ArrayOfIntM &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfIntS1D : public BaseGlobalVar {
    public:
        GlobalArrayOfIntS1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntS1D(const char *var_name, const ArrayOfIntS1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntS1D(const char *var_name, const GlobalArrayOfIntS1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfIntS1D();
        GlobalArrayOfIntS1D &operator = (const GlobalArrayOfIntS1D &ot);
        ArrayOfIntS1D &Value();
        const ArrayOfIntS1D &Value() const;
        operator ArrayOfIntS1D &();
        operator const ArrayOfIntS1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfIntM1D : public BaseGlobalVar {
    public:
        GlobalArrayOfIntM1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntM1D(const char *var_name, const ArrayOfIntM1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntM1D(const char *var_name, const GlobalArrayOfIntM1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfIntM1D();
        GlobalArrayOfIntM1D &operator = (const GlobalArrayOfIntM1D &ot);
        ArrayOfIntM1D &Value();
        const ArrayOfIntM1D &Value() const;
        operator ArrayOfIntM1D &();
        operator const ArrayOfIntM1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfIntS2D : public BaseGlobalVar {
    public:
        GlobalArrayOfIntS2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntS2D(const char *var_name, const ArrayOfIntS2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntS2D(const char *var_name, const GlobalArrayOfIntS2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfIntS2D();
        GlobalArrayOfIntS2D &operator = (const GlobalArrayOfIntS2D &ot);
        ArrayOfIntS2D &Value();
        const ArrayOfIntS2D &Value() const;
        operator ArrayOfIntS2D &();
        operator const ArrayOfIntS2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfIntM2D : public BaseGlobalVar {
    public:
        GlobalArrayOfIntM2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntM2D(const char *var_name, const ArrayOfIntM2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntM2D(const char *var_name, const GlobalArrayOfIntM2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfIntM2D();
        GlobalArrayOfIntM2D &operator = (const GlobalArrayOfIntM2D &ot);
        ArrayOfIntM2D &Value();
        const ArrayOfIntM2D &Value() const;
        operator ArrayOfIntM2D &();
        operator const ArrayOfIntM2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfIntS3D : public BaseGlobalVar {
    public:
        GlobalArrayOfIntS3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntS3D(const char *var_name, const ArrayOfIntS3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntS3D(const char *var_name, const GlobalArrayOfIntS3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfIntS3D();
        GlobalArrayOfIntS3D &operator = (const GlobalArrayOfIntS3D &ot);
        ArrayOfIntS3D &Value();
        const ArrayOfIntS3D &Value() const;
        operator ArrayOfIntS3D &();
        operator const ArrayOfIntS3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfIntM3D : public BaseGlobalVar {
    public:
        GlobalArrayOfIntM3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntM3D(const char *var_name, const ArrayOfIntM3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntM3D(const char *var_name, const GlobalArrayOfIntM3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfIntM3D();
        GlobalArrayOfIntM3D &operator = (const GlobalArrayOfIntM3D &ot);
        ArrayOfIntM3D &Value();
        const ArrayOfIntM3D &Value() const;
        operator ArrayOfIntM3D &();
        operator const ArrayOfIntM3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfIntSL : public BaseGlobalVar {
    public:
        GlobalArrayOfIntSL(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntSL(const char *var_name, const ArrayOfIntSL &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntSL(const char *var_name, const GlobalArrayOfIntSL &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfIntSL();
        GlobalArrayOfIntSL &operator = (const GlobalArrayOfIntSL &ot);
        ArrayOfIntSL &Value();
        const ArrayOfIntSL &Value() const;
        operator ArrayOfIntSL &();
        operator const ArrayOfIntSL &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfIntML : public BaseGlobalVar {
    public:
        GlobalArrayOfIntML(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntML(const char *var_name, const ArrayOfIntML &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfIntML(const char *var_name, const GlobalArrayOfIntML &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfIntML();
        GlobalArrayOfIntML &operator = (const GlobalArrayOfIntML &ot);
        ArrayOfIntML &Value();
        const ArrayOfIntML &Value() const;
        operator ArrayOfIntML &();
        operator const ArrayOfIntML &() const;
    private:
};

// *****************************************************************************

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfUnsignedS : public BaseGlobalVar {
    public:
        GlobalArrayOfUnsignedS(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedS(const char *var_name, const ArrayOfUnsignedS &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedS(const char *var_name, const GlobalArrayOfUnsignedS &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfUnsignedS();
        GlobalArrayOfUnsignedS &operator = (const GlobalArrayOfUnsignedS &ot);
        ArrayOfUnsignedS &Value();
        const ArrayOfUnsignedS &Value() const;
        operator ArrayOfUnsignedS &();
        operator const ArrayOfUnsignedS &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfUnsignedM : public BaseGlobalVar {
    public:
        GlobalArrayOfUnsignedM(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedM(const char *var_name, const ArrayOfUnsignedM &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedM(const char *var_name, const GlobalArrayOfUnsignedM &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfUnsignedM();
        GlobalArrayOfUnsignedM &operator = (const GlobalArrayOfUnsignedM &ot);
        ArrayOfUnsignedM &Value();
        const ArrayOfUnsignedM &Value() const;
        operator ArrayOfUnsignedM &();
        operator const ArrayOfUnsignedM &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfUnsignedS1D : public BaseGlobalVar {
    public:
        GlobalArrayOfUnsignedS1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedS1D(const char *var_name, const ArrayOfUnsignedS1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedS1D(const char *var_name, const GlobalArrayOfUnsignedS1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfUnsignedS1D();
        GlobalArrayOfUnsignedS1D &operator = (const GlobalArrayOfUnsignedS1D &ot);
        ArrayOfUnsignedS1D &Value();
        const ArrayOfUnsignedS1D &Value() const;
        operator ArrayOfUnsignedS1D &();
        operator const ArrayOfUnsignedS1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfUnsignedM1D : public BaseGlobalVar {
    public:
        GlobalArrayOfUnsignedM1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedM1D(const char *var_name, const ArrayOfUnsignedM1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedM1D(const char *var_name, const GlobalArrayOfUnsignedM1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfUnsignedM1D();
        GlobalArrayOfUnsignedM1D &operator = (const GlobalArrayOfUnsignedM1D &ot);
        ArrayOfUnsignedM1D &Value();
        const ArrayOfUnsignedM1D &Value() const;
        operator ArrayOfUnsignedM1D &();
        operator const ArrayOfUnsignedM1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfUnsignedS2D : public BaseGlobalVar {
    public:
        GlobalArrayOfUnsignedS2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedS2D(const char *var_name, const ArrayOfUnsignedS2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedS2D(const char *var_name, const GlobalArrayOfUnsignedS2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfUnsignedS2D();
        GlobalArrayOfUnsignedS2D &operator = (const GlobalArrayOfUnsignedS2D &ot);
        ArrayOfUnsignedS2D &Value();
        const ArrayOfUnsignedS2D &Value() const;
        operator ArrayOfUnsignedS2D &();
        operator const ArrayOfUnsignedS2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfUnsignedM2D : public BaseGlobalVar {
    public:
        GlobalArrayOfUnsignedM2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedM2D(const char *var_name, const ArrayOfUnsignedM2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedM2D(const char *var_name, const GlobalArrayOfUnsignedM2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfUnsignedM2D();
        GlobalArrayOfUnsignedM2D &operator = (const GlobalArrayOfUnsignedM2D &ot);
        ArrayOfUnsignedM2D &Value();
        const ArrayOfUnsignedM2D &Value() const;
        operator ArrayOfUnsignedM2D &();
        operator const ArrayOfUnsignedM2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfUnsignedS3D : public BaseGlobalVar {
    public:
        GlobalArrayOfUnsignedS3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedS3D(const char *var_name, const ArrayOfUnsignedS3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedS3D(const char *var_name, const GlobalArrayOfUnsignedS3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfUnsignedS3D();
        GlobalArrayOfUnsignedS3D &operator = (const GlobalArrayOfUnsignedS3D &ot);
        ArrayOfUnsignedS3D &Value();
        const ArrayOfUnsignedS3D &Value() const;
        operator ArrayOfUnsignedS3D &();
        operator const ArrayOfUnsignedS3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfUnsignedM3D : public BaseGlobalVar {
    public:
        GlobalArrayOfUnsignedM3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedM3D(const char *var_name, const ArrayOfUnsignedM3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedM3D(const char *var_name, const GlobalArrayOfUnsignedM3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfUnsignedM3D();
        GlobalArrayOfUnsignedM3D &operator = (const GlobalArrayOfUnsignedM3D &ot);
        ArrayOfUnsignedM3D &Value();
        const ArrayOfUnsignedM3D &Value() const;
        operator ArrayOfUnsignedM3D &();
        operator const ArrayOfUnsignedM3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfUnsignedSL : public BaseGlobalVar {
    public:
        GlobalArrayOfUnsignedSL(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedSL(const char *var_name, const ArrayOfUnsignedSL &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedSL(const char *var_name, const GlobalArrayOfUnsignedSL &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfUnsignedSL();
        GlobalArrayOfUnsignedSL &operator = (const GlobalArrayOfUnsignedSL &ot);
        ArrayOfUnsignedSL &Value();
        const ArrayOfUnsignedSL &Value() const;
        operator ArrayOfUnsignedSL &();
        operator const ArrayOfUnsignedSL &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfUnsignedML : public BaseGlobalVar {
    public:
        GlobalArrayOfUnsignedML(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedML(const char *var_name, const ArrayOfUnsignedML &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfUnsignedML(const char *var_name, const GlobalArrayOfUnsignedML &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfUnsignedML();
        GlobalArrayOfUnsignedML &operator = (const GlobalArrayOfUnsignedML &ot);
        ArrayOfUnsignedML &Value();
        const ArrayOfUnsignedML &Value() const;
        operator ArrayOfUnsignedML &();
        operator const ArrayOfUnsignedML &() const;
    private:
};

// *****************************************************************************

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfFloatS : public BaseGlobalVar {
    public:
        GlobalArrayOfFloatS(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatS(const char *var_name, const ArrayOfFloatS &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatS(const char *var_name, const GlobalArrayOfFloatS &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfFloatS();
        GlobalArrayOfFloatS &operator = (const GlobalArrayOfFloatS &ot);
        ArrayOfFloatS &Value();
        const ArrayOfFloatS &Value() const;
        operator ArrayOfFloatS &();
        operator const ArrayOfFloatS &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfFloatM : public BaseGlobalVar {
    public:
        GlobalArrayOfFloatM(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatM(const char *var_name, const ArrayOfFloatM &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatM(const char *var_name, const GlobalArrayOfFloatM &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfFloatM();
        GlobalArrayOfFloatM &operator = (const GlobalArrayOfFloatM &ot);
        ArrayOfFloatM &Value();
        const ArrayOfFloatM &Value() const;
        operator ArrayOfFloatM &();
        operator const ArrayOfFloatM &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfFloatS1D : public BaseGlobalVar {
    public:
        GlobalArrayOfFloatS1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatS1D(const char *var_name, const ArrayOfFloatS1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatS1D(const char *var_name, const GlobalArrayOfFloatS1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfFloatS1D();
        GlobalArrayOfFloatS1D &operator = (const GlobalArrayOfFloatS1D &ot);
        ArrayOfFloatS1D &Value();
        const ArrayOfFloatS1D &Value() const;
        operator ArrayOfFloatS1D &();
        operator const ArrayOfFloatS1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfFloatM1D : public BaseGlobalVar {
    public:
        GlobalArrayOfFloatM1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatM1D(const char *var_name, const ArrayOfFloatM1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatM1D(const char *var_name, const GlobalArrayOfFloatM1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfFloatM1D();
        GlobalArrayOfFloatM1D &operator = (const GlobalArrayOfFloatM1D &ot);
        ArrayOfFloatM1D &Value();
        const ArrayOfFloatM1D &Value() const;
        operator ArrayOfFloatM1D &();
        operator const ArrayOfFloatM1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfFloatS2D : public BaseGlobalVar {
    public:
        GlobalArrayOfFloatS2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatS2D(const char *var_name, const ArrayOfFloatS2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatS2D(const char *var_name, const GlobalArrayOfFloatS2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfFloatS2D();
        GlobalArrayOfFloatS2D &operator = (const GlobalArrayOfFloatS2D &ot);
        ArrayOfFloatS2D &Value();
        const ArrayOfFloatS2D &Value() const;
        operator ArrayOfFloatS2D &();
        operator const ArrayOfFloatS2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfFloatM2D : public BaseGlobalVar {
    public:
        GlobalArrayOfFloatM2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatM2D(const char *var_name, const ArrayOfFloatM2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatM2D(const char *var_name, const GlobalArrayOfFloatM2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfFloatM2D();
        GlobalArrayOfFloatM2D &operator = (const GlobalArrayOfFloatM2D &ot);
        ArrayOfFloatM2D &Value();
        const ArrayOfFloatM2D &Value() const;
        operator ArrayOfFloatM2D &();
        operator const ArrayOfFloatM2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfFloatS3D : public BaseGlobalVar {
    public:
        GlobalArrayOfFloatS3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatS3D(const char *var_name, const ArrayOfFloatS3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatS3D(const char *var_name, const GlobalArrayOfFloatS3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfFloatS3D();
        GlobalArrayOfFloatS3D &operator = (const GlobalArrayOfFloatS3D &ot);
        ArrayOfFloatS3D &Value();
        const ArrayOfFloatS3D &Value() const;
        operator ArrayOfFloatS3D &();
        operator const ArrayOfFloatS3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfFloatM3D : public BaseGlobalVar {
    public:
        GlobalArrayOfFloatM3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatM3D(const char *var_name, const ArrayOfFloatM3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatM3D(const char *var_name, const GlobalArrayOfFloatM3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfFloatM3D();
        GlobalArrayOfFloatM3D &operator = (const GlobalArrayOfFloatM3D &ot);
        ArrayOfFloatM3D &Value();
        const ArrayOfFloatM3D &Value() const;
        operator ArrayOfFloatM3D &();
        operator const ArrayOfFloatM3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfFloatSL : public BaseGlobalVar {
    public:
        GlobalArrayOfFloatSL(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatSL(const char *var_name, const ArrayOfFloatSL &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatSL(const char *var_name, const GlobalArrayOfFloatSL &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfFloatSL();
        GlobalArrayOfFloatSL &operator = (const GlobalArrayOfFloatSL &ot);
        ArrayOfFloatSL &Value();
        const ArrayOfFloatSL &Value() const;
        operator ArrayOfFloatSL &();
        operator const ArrayOfFloatSL &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfFloatML : public BaseGlobalVar {
    public:
        GlobalArrayOfFloatML(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatML(const char *var_name, const ArrayOfFloatML &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfFloatML(const char *var_name, const GlobalArrayOfFloatML &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfFloatML();
        GlobalArrayOfFloatML &operator = (const GlobalArrayOfFloatML &ot);
        ArrayOfFloatML &Value();
        const ArrayOfFloatML &Value() const;
        operator ArrayOfFloatML &();
        operator const ArrayOfFloatML &() const;
    private:
};

// *****************************************************************************

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfBoolS : public BaseGlobalVar {
    public:
        GlobalArrayOfBoolS(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfBoolS(const char *var_name, const ArrayOfBoolS &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfBoolS(const char *var_name, const GlobalArrayOfBoolS &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfBoolS();
        GlobalArrayOfBoolS &operator = (const GlobalArrayOfBoolS &ot);
        ArrayOfBoolS &Value();
        const ArrayOfBoolS &Value() const;
        operator ArrayOfBoolS &();
        operator const ArrayOfBoolS &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfBoolM : public BaseGlobalVar {
    public:
        GlobalArrayOfBoolM(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfBoolM(const char *var_name, const ArrayOfBoolM &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfBoolM(const char *var_name, const GlobalArrayOfBoolM &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfBoolM();
        GlobalArrayOfBoolM &operator = (const GlobalArrayOfBoolM &ot);
        ArrayOfBoolM &Value();
        const ArrayOfBoolM &Value() const;
        operator ArrayOfBoolM &();
        operator const ArrayOfBoolM &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfBoolS1D : public BaseGlobalVar {
    public:
        GlobalArrayOfBoolS1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfBoolS1D(const char *var_name, const ArrayOfBoolS1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfBoolS1D(const char *var_name, const GlobalArrayOfBoolS1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfBoolS1D();
        GlobalArrayOfBoolS1D &operator = (const GlobalArrayOfBoolS1D &ot);
        ArrayOfBoolS1D &Value();
        const ArrayOfBoolS1D &Value() const;
        operator ArrayOfBoolS1D &();
        operator const ArrayOfBoolS1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfBoolM1D : public BaseGlobalVar {
    public:
        GlobalArrayOfBoolM1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfBoolM1D(const char *var_name, const ArrayOfBoolM1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfBoolM1D(const char *var_name, const GlobalArrayOfBoolM1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfBoolM1D();
        GlobalArrayOfBoolM1D &operator = (const GlobalArrayOfBoolM1D &ot);
        ArrayOfBoolM1D &Value();
        const ArrayOfBoolM1D &Value() const;
        operator ArrayOfBoolM1D &();
        operator const ArrayOfBoolM1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfBoolS2D : public BaseGlobalVar {
    public:
        GlobalArrayOfBoolS2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfBoolS2D(const char *var_name, const ArrayOfBoolS2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfBoolS2D(const char *var_name, const GlobalArrayOfBoolS2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfBoolS2D();
        GlobalArrayOfBoolS2D &operator = (const GlobalArrayOfBoolS2D &ot);
        ArrayOfBoolS2D &Value();
        const ArrayOfBoolS2D &Value() const;
        operator ArrayOfBoolS2D &();
        operator const ArrayOfBoolS2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfBoolM2D : public BaseGlobalVar {
    public:
        GlobalArrayOfBoolM2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfBoolM2D(const char *var_name, const ArrayOfBoolM2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfBoolM2D(const char *var_name, const GlobalArrayOfBoolM2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfBoolM2D();
        GlobalArrayOfBoolM2D &operator = (const GlobalArrayOfBoolM2D &ot);
        ArrayOfBoolM2D &Value();
        const ArrayOfBoolM2D &Value() const;
        operator ArrayOfBoolM2D &();
        operator const ArrayOfBoolM2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfBoolS3D : public BaseGlobalVar {
    public:
        GlobalArrayOfBoolS3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfBoolS3D(const char *var_name, const ArrayOfBoolS3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfBoolS3D(const char *var_name, const GlobalArrayOfBoolS3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfBoolS3D();
        GlobalArrayOfBoolS3D &operator = (const GlobalArrayOfBoolS3D &ot);
        ArrayOfBoolS3D &Value();
        const ArrayOfBoolS3D &Value() const;
        operator ArrayOfBoolS3D &();
        operator const ArrayOfBoolS3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfBoolM3D : public BaseGlobalVar {
    public:
        GlobalArrayOfBoolM3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfBoolM3D(const char *var_name, const ArrayOfBoolM3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfBoolM3D(const char *var_name, const GlobalArrayOfBoolM3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfBoolM3D();
        GlobalArrayOfBoolM3D &operator = (const GlobalArrayOfBoolM3D &ot);
        ArrayOfBoolM3D &Value();
        const ArrayOfBoolM3D &Value() const;
        operator ArrayOfBoolM3D &();
        operator const ArrayOfBoolM3D &() const;
    private:
};

// *****************************************************************************

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfStringS : public BaseGlobalVar {
    public:
        GlobalArrayOfStringS(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringS(const char *var_name, const ArrayOfStringS &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringS(const char *var_name, const GlobalArrayOfStringS &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfStringS();
        GlobalArrayOfStringS &operator = (const GlobalArrayOfStringS &ot);
        ArrayOfStringS &Value();
        const ArrayOfStringS &Value() const;
        operator ArrayOfStringS &();
        operator const ArrayOfStringS &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfStringM : public BaseGlobalVar {
    public:
        GlobalArrayOfStringM(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringM(const char *var_name, const ArrayOfStringM &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringM(const char *var_name, const GlobalArrayOfStringM &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfStringM();
        GlobalArrayOfStringM &operator = (const GlobalArrayOfStringM &ot);
        ArrayOfStringM &Value();
        const ArrayOfStringM &Value() const;
        operator ArrayOfStringM &();
        operator const ArrayOfStringM &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfStringS1D : public BaseGlobalVar {
    public:
        GlobalArrayOfStringS1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringS1D(const char *var_name, const ArrayOfStringS1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringS1D(const char *var_name, const GlobalArrayOfStringS1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfStringS1D();
        GlobalArrayOfStringS1D &operator = (const GlobalArrayOfStringS1D &ot);
        ArrayOfStringS1D &Value();
        const ArrayOfStringS1D &Value() const;
        operator ArrayOfStringS1D &();
        operator const ArrayOfStringS1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfStringM1D : public BaseGlobalVar {
    public:
        GlobalArrayOfStringM1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringM1D(const char *var_name, const ArrayOfStringM1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringM1D(const char *var_name, const GlobalArrayOfStringM1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfStringM1D();
        GlobalArrayOfStringM1D &operator = (const GlobalArrayOfStringM1D &ot);
        ArrayOfStringM1D &Value();
        const ArrayOfStringM1D &Value() const;
        operator ArrayOfStringM1D &();
        operator const ArrayOfStringM1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfStringS2D : public BaseGlobalVar {
    public:
        GlobalArrayOfStringS2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringS2D(const char *var_name, const ArrayOfStringS2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringS2D(const char *var_name, const GlobalArrayOfStringS2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfStringS2D();
        GlobalArrayOfStringS2D &operator = (const GlobalArrayOfStringS2D &ot);
        ArrayOfStringS2D &Value();
        const ArrayOfStringS2D &Value() const;
        operator ArrayOfStringS2D &();
        operator const ArrayOfStringS2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfStringM2D : public BaseGlobalVar {
    public:
        GlobalArrayOfStringM2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringM2D(const char *var_name, const ArrayOfStringM2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringM2D(const char *var_name, const GlobalArrayOfStringM2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfStringM2D();
        GlobalArrayOfStringM2D &operator = (const GlobalArrayOfStringM2D &ot);
        ArrayOfStringM2D &Value();
        const ArrayOfStringM2D &Value() const;
        operator ArrayOfStringM2D &();
        operator const ArrayOfStringM2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfStringS3D : public BaseGlobalVar {
    public:
        GlobalArrayOfStringS3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringS3D(const char *var_name, const ArrayOfStringS3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringS3D(const char *var_name, const GlobalArrayOfStringS3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfStringS3D();
        GlobalArrayOfStringS3D &operator = (const GlobalArrayOfStringS3D &ot);
        ArrayOfStringS3D &Value();
        const ArrayOfStringS3D &Value() const;
        operator ArrayOfStringS3D &();
        operator const ArrayOfStringS3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfStringM3D : public BaseGlobalVar {
    public:
        GlobalArrayOfStringM3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringM3D(const char *var_name, const ArrayOfStringM3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringM3D(const char *var_name, const GlobalArrayOfStringM3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfStringM3D();
        GlobalArrayOfStringM3D &operator = (const GlobalArrayOfStringM3D &ot);
        ArrayOfStringM3D &Value();
        const ArrayOfStringM3D &Value() const;
        operator ArrayOfStringM3D &();
        operator const ArrayOfStringM3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfStringSL : public BaseGlobalVar {
    public:
        GlobalArrayOfStringSL(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringSL(const char *var_name, const ArrayOfStringSL &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringSL(const char *var_name, const GlobalArrayOfStringSL &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfStringSL();
        GlobalArrayOfStringSL &operator = (const GlobalArrayOfStringSL &ot);
        ArrayOfStringSL &Value();
        const ArrayOfStringSL &Value() const;
        operator ArrayOfStringSL &();
        operator const ArrayOfStringSL &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfStringML : public BaseGlobalVar {
    public:
        GlobalArrayOfStringML(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringML(const char *var_name, const ArrayOfStringML &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfStringML(const char *var_name, const GlobalArrayOfStringML &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfStringML();
        GlobalArrayOfStringML &operator = (const GlobalArrayOfStringML &ot);
        ArrayOfStringML &Value();
        const ArrayOfStringML &Value() const;
        operator ArrayOfStringML &();
        operator const ArrayOfStringML &() const;
    private:
};

// *****************************************************************************

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfObjectS : public BaseGlobalVar {
    public:
        GlobalArrayOfObjectS(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectS(const char *var_name, const ArrayOfObjectS &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectS(const char *var_name, const GlobalArrayOfObjectS &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfObjectS();
        GlobalArrayOfObjectS &operator = (const GlobalArrayOfObjectS &ot);
        ArrayOfObjectS &Value();
        const ArrayOfObjectS &Value() const;
        operator ArrayOfObjectS &();
        operator const ArrayOfObjectS &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfObjectM : public BaseGlobalVar {
    public:
        GlobalArrayOfObjectM(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectM(const char *var_name, const ArrayOfObjectM &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectM(const char *var_name, const GlobalArrayOfObjectM &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfObjectM();
        GlobalArrayOfObjectM &operator = (const GlobalArrayOfObjectM &ot);
        ArrayOfObjectM &Value();
        const ArrayOfObjectM &Value() const;
        operator ArrayOfObjectM &();
        operator const ArrayOfObjectM &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfObjectS1D : public BaseGlobalVar {
    public:
        GlobalArrayOfObjectS1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectS1D(const char *var_name, const ArrayOfObjectS1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectS1D(const char *var_name, const GlobalArrayOfObjectS1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfObjectS1D();
        GlobalArrayOfObjectS1D &operator = (const GlobalArrayOfObjectS1D &ot);
        ArrayOfObjectS1D &Value();
        const ArrayOfObjectS1D &Value() const;
        operator ArrayOfObjectS1D &();
        operator const ArrayOfObjectS1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfObjectM1D : public BaseGlobalVar {
    public:
        GlobalArrayOfObjectM1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectM1D(const char *var_name, const ArrayOfObjectM1D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectM1D(const char *var_name, const GlobalArrayOfObjectM1D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfObjectM1D();
        GlobalArrayOfObjectM1D &operator = (const GlobalArrayOfObjectM1D &ot);
        ArrayOfObjectM1D &Value();
        const ArrayOfObjectM1D &Value() const;
        operator ArrayOfObjectM1D &();
        operator const ArrayOfObjectM1D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfObjectS2D : public BaseGlobalVar {
    public:
        GlobalArrayOfObjectS2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectS2D(const char *var_name, const ArrayOfObjectS2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectS2D(const char *var_name, const GlobalArrayOfObjectS2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfObjectS2D();
        GlobalArrayOfObjectS2D &operator = (const GlobalArrayOfObjectS2D &ot);
        ArrayOfObjectS2D &Value();
        const ArrayOfObjectS2D &Value() const;
        operator ArrayOfObjectS2D &();
        operator const ArrayOfObjectS2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfObjectM2D : public BaseGlobalVar {
    public:
        GlobalArrayOfObjectM2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectM2D(const char *var_name, const ArrayOfObjectM2D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectM2D(const char *var_name, const GlobalArrayOfObjectM2D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfObjectM2D();
        GlobalArrayOfObjectM2D &operator = (const GlobalArrayOfObjectM2D &ot);
        ArrayOfObjectM2D &Value();
        const ArrayOfObjectM2D &Value() const;
        operator ArrayOfObjectM2D &();
        operator const ArrayOfObjectM2D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfObjectS3D : public BaseGlobalVar {
    public:
        GlobalArrayOfObjectS3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectS3D(const char *var_name, const ArrayOfObjectS3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectS3D(const char *var_name, const GlobalArrayOfObjectS3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfObjectS3D();
        GlobalArrayOfObjectS3D &operator = (const GlobalArrayOfObjectS3D &ot);
        ArrayOfObjectS3D &Value();
        const ArrayOfObjectS3D &Value() const;
        operator ArrayOfObjectS3D &();
        operator const ArrayOfObjectS3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfObjectM3D : public BaseGlobalVar {
    public:
        GlobalArrayOfObjectM3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectM3D(const char *var_name, const ArrayOfObjectM3D &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectM3D(const char *var_name, const GlobalArrayOfObjectM3D &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfObjectM3D();
        GlobalArrayOfObjectM3D &operator = (const GlobalArrayOfObjectM3D &ot);
        ArrayOfObjectM3D &Value();
        const ArrayOfObjectM3D &Value() const;
        operator ArrayOfObjectM3D &();
        operator const ArrayOfObjectM3D &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfObjectSL : public BaseGlobalVar {
    public:
        GlobalArrayOfObjectSL(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectSL(const char *var_name, const ArrayOfObjectSL &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectSL(const char *var_name, const GlobalArrayOfObjectSL &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfObjectSL();
        GlobalArrayOfObjectSL &operator = (const GlobalArrayOfObjectSL &ot);
        ArrayOfObjectSL &Value();
        const ArrayOfObjectSL &Value() const;
        operator ArrayOfObjectSL &();
        operator const ArrayOfObjectSL &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfObjectML : public BaseGlobalVar {
    public:
        GlobalArrayOfObjectML(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectML(const char *var_name, const ArrayOfObjectML &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfObjectML(const char *var_name, const GlobalArrayOfObjectML &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfObjectML();
        GlobalArrayOfObjectML &operator = (const GlobalArrayOfObjectML &ot);
        ArrayOfObjectML &Value();
        const ArrayOfObjectML &Value() const;
        operator ArrayOfObjectML &();
        operator const ArrayOfObjectML &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfPinM : public BaseGlobalVar {
    public:
        GlobalArrayOfPinM(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfPinM(const char *var_name, const ArrayOfPinM &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfPinM(const char *var_name, const GlobalArrayOfPinM &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfPinM();
        GlobalArrayOfPinM &operator = (const GlobalArrayOfPinM &ot);
        ArrayOfPinM &Value();
        const ArrayOfPinM &Value() const;
        operator ArrayOfPinM &();
        operator const ArrayOfPinM &() const;
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
class GlobalArrayOfPinML : public BaseGlobalVar {
    public:
        GlobalArrayOfPinML(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfPinML(const char *var_name, const ArrayOfPinML &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        GlobalArrayOfPinML(const char *var_name, const GlobalArrayOfPinML &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION);
        ~GlobalArrayOfPinML();
        GlobalArrayOfPinML &operator = (const GlobalArrayOfPinML &ot);
        ArrayOfPinML &Value();
        const ArrayOfPinML &Value() const;
        operator ArrayOfPinML &();
        operator const ArrayOfPinML &() const;
    private:
};

// ***************************************************************************** 
// Enum support

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalEnumS : public BaseGlobalVar {
    public:
        GlobalEnumS(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, EnumS<EN>(), init)	{}
        GlobalEnumS(const char *var_name, const EnumS<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalEnumS(const char *var_name, const GlobalEnumS<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalEnumS() {}
        GlobalEnumS<EN> &operator = (const GlobalEnumS<EN> &ot) { Var = ot.Var; return *this; }
        EnumS<EN> &Value() { return (EnumS<EN> &)Var; }
        const EnumS<EN> &Value() const { return (EnumS<EN> &)Var; }
        operator EnumS<EN> &() { return (EnumS<EN> &)Var; }
        operator const EnumS<EN> &() const { return (EnumS<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalEnumM : public BaseGlobalVar {
    public:
        GlobalEnumM(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, EnumM<EN>(), init)	{}
        GlobalEnumM(const char *var_name, const EnumM<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalEnumM(const char *var_name, const GlobalEnumM<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalEnumM() {}
        GlobalEnumM<EN> &operator = (const GlobalEnumM<EN> &ot) { Var = ot.Var; return *this; }
        EnumM<EN> &Value() { return (EnumM<EN> &)Var; }
        const EnumM<EN> &Value() const { return (EnumM<EN> &)Var; }
        operator EnumM<EN> &() { return (EnumM<EN> &)Var; }
        operator const EnumM<EN> &() const { return (EnumM<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalEnumS1D : public BaseGlobalVar {
    public:
        GlobalEnumS1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, EnumS1D<EN>(), init)	{}
        GlobalEnumS1D(const char *var_name, const EnumS1D<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalEnumS1D(const char *var_name, const GlobalEnumS1D<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalEnumS1D() {}
        GlobalEnumS1D<EN> &operator = (const GlobalEnumS1D<EN> &ot) { Var = ot.Var; return *this; }
        EnumS1D<EN> &Value() { return (EnumS1D<EN> &)Var; }
        const EnumS1D<EN> &Value() const { return (EnumS1D<EN> &)Var; }
        operator EnumS1D<EN> &() { return (EnumS1D<EN> &)Var; }
        operator const EnumS1D<EN> &() const { return (EnumS1D<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalEnumM1D : public BaseGlobalVar {
    public:
        GlobalEnumM1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, EnumM1D<EN>(), init)	{}
        GlobalEnumM1D(const char *var_name, const EnumM1D<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalEnumM1D(const char *var_name, const GlobalEnumM1D<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalEnumM1D() {}
        GlobalEnumM1D<EN> &operator = (const GlobalEnumM1D<EN> &ot) { Var = ot.Var; return *this; }
        EnumM1D<EN> &Value() { return (EnumM1D<EN> &)Var; }
        const EnumM1D<EN> &Value() const { return (EnumM1D<EN> &)Var; }
        operator EnumM1D<EN> &() { return (EnumM1D<EN> &)Var; }
        operator const EnumM1D<EN> &() const { return (EnumM1D<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalEnumS2D : public BaseGlobalVar {
    public:
        GlobalEnumS2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, EnumS2D<EN>(), init)	{}
        GlobalEnumS2D(const char *var_name, const EnumS2D<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalEnumS2D(const char *var_name, const GlobalEnumS2D<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalEnumS2D() {}
        GlobalEnumS2D<EN> &operator = (const GlobalEnumS2D<EN> &ot) { Var = ot.Var; return *this; }
        EnumS2D<EN> &Value() { return (EnumS2D<EN> &)Var; }
        const EnumS2D<EN> &Value() const { return (EnumS2D<EN> &)Var; }
        operator EnumS2D<EN> &() { return (EnumS2D<EN> &)Var; }
        operator const EnumS2D<EN> &() const { return (EnumS2D<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalEnumM2D : public BaseGlobalVar {
    public:
        GlobalEnumM2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, EnumM2D<EN>(), init)	{}
        GlobalEnumM2D(const char *var_name, const EnumM2D<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalEnumM2D(const char *var_name, const GlobalEnumM2D<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalEnumM2D() {}
        GlobalEnumM2D<EN> &operator = (const GlobalEnumM2D<EN> &ot) { Var = ot.Var; return *this; }
        EnumM2D<EN> &Value() { return (EnumM2D<EN> &)Var; }
        const EnumM2D<EN> &Value() const { return (EnumM2D<EN> &)Var; }
        operator EnumM2D<EN> &() { return (EnumM2D<EN> &)Var; }
        operator const EnumM2D<EN> &() const { return (EnumM2D<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalEnumS3D : public BaseGlobalVar {
    public:
        GlobalEnumS3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, EnumS3D<EN>(), init)	{}
        GlobalEnumS3D(const char *var_name, const EnumS3D<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalEnumS3D(const char *var_name, const GlobalEnumS3D<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalEnumS3D() {}
        GlobalEnumS3D<EN> &operator = (const GlobalEnumS3D<EN> &ot) { Var = ot.Var; return *this; }
        EnumS3D<EN> &Value() { return (EnumS3D<EN> &)Var; }
        const EnumS3D<EN> &Value() const { return (EnumS3D<EN> &)Var; }
        operator EnumS3D<EN> &() { return (EnumS3D<EN> &)Var; }
        operator const EnumS3D<EN> &() const { return (EnumS3D<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalEnumM3D : public BaseGlobalVar {
    public:
        GlobalEnumM3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, EnumM3D<EN>(), init)	{}
        GlobalEnumM3D(const char *var_name, const EnumM3D<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalEnumM3D(const char *var_name, const GlobalEnumM3D<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalEnumM3D() {}
        GlobalEnumM3D<EN> &operator = (const GlobalEnumM3D<EN> &ot) { Var = ot.Var; return *this; }
        EnumM3D<EN> &Value() { return (EnumM3D<EN> &)Var; }
        const EnumM3D<EN> &Value() const { return (EnumM3D<EN> &)Var; }
        operator EnumM3D<EN> &() { return (EnumM3D<EN> &)Var; }
        operator const EnumM3D<EN> &() const { return (EnumM3D<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalEnumSL : public BaseGlobalVar {
    public:
        GlobalEnumSL(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, EnumSL<EN>(), init)	{}
        GlobalEnumSL(const char *var_name, const EnumSL<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalEnumSL(const char *var_name, const GlobalEnumSL<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalEnumSL() {}
        GlobalEnumSL<EN> &operator = (const GlobalEnumSL<EN> &ot) { Var = ot.Var; return *this; }
        EnumSL<EN> &Value() { return (EnumSL<EN> &)Var; }
        const EnumSL<EN> &Value() const { return (EnumSL<EN> &)Var; }
        operator EnumSL<EN> &() { return (EnumSL<EN> &)Var; }
        operator const EnumSL<EN> &() const { return (EnumSL<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalEnumML : public BaseGlobalVar {
    public:
        GlobalEnumML(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, EnumML<EN>(), init)	{}
        GlobalEnumML(const char *var_name, const EnumML<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalEnumML(const char *var_name, const GlobalEnumML<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalEnumML() {}
        GlobalEnumML<EN> &operator = (const GlobalEnumML<EN> &ot) { Var = ot.Var; return *this; }
        EnumML<EN> &Value() { return (EnumML<EN> &)Var; }
        const EnumML<EN> &Value() const { return (EnumML<EN> &)Var; }
        operator EnumML<EN> &() { return (EnumML<EN> &)Var; }
        operator const EnumML<EN> &() const { return (EnumML<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalArrayOfEnumS : public BaseGlobalVar {
    public:
        GlobalArrayOfEnumS(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ArrayOfEnumS<EN>(), init)	{}
        GlobalArrayOfEnumS(const char *var_name, const ArrayOfEnumS<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalArrayOfEnumS(const char *var_name, const GlobalArrayOfEnumS<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalArrayOfEnumS() {}
        GlobalArrayOfEnumS<EN> &operator = (const GlobalArrayOfEnumS<EN> &ot) { Var = ot.Var; return *this; }
        ArrayOfEnumS<EN> &Value() { return (ArrayOfEnumS<EN> &)Var; }
        const ArrayOfEnumS<EN> &Value() const { return (ArrayOfEnumS<EN> &)Var; }
        operator ArrayOfEnumS<EN> &() { return (ArrayOfEnumS<EN> &)Var; }
        operator const ArrayOfEnumS<EN> &() const { return (ArrayOfEnumS<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalArrayOfEnumM : public BaseGlobalVar {
    public:
        GlobalArrayOfEnumM(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ArrayOfEnumM<EN>(), init)	{}
        GlobalArrayOfEnumM(const char *var_name, const ArrayOfEnumM<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalArrayOfEnumM(const char *var_name, const GlobalArrayOfEnumM<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalArrayOfEnumM() {}
        GlobalArrayOfEnumM<EN> &operator = (const GlobalArrayOfEnumM<EN> &ot) { Var = ot.Var; return *this; }
        ArrayOfEnumM<EN> &Value() { return (ArrayOfEnumM<EN> &)Var; }
        const ArrayOfEnumM<EN> &Value() const { return (ArrayOfEnumM<EN> &)Var; }
        operator ArrayOfEnumM<EN> &() { return (ArrayOfEnumM<EN> &)Var; }
        operator const ArrayOfEnumM<EN> &() const { return (ArrayOfEnumM<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalArrayOfEnumS1D : public BaseGlobalVar {
    public:
        GlobalArrayOfEnumS1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ArrayOfEnumS1D<EN>(), init)	{}
        GlobalArrayOfEnumS1D(const char *var_name, const ArrayOfEnumS1D<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalArrayOfEnumS1D(const char *var_name, const GlobalArrayOfEnumS1D<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalArrayOfEnumS1D() {}
        GlobalArrayOfEnumS1D<EN> &operator = (const GlobalArrayOfEnumS1D<EN> &ot) { Var = ot.Var; return *this; }
        ArrayOfEnumS1D<EN> &Value() { return (ArrayOfEnumS1D<EN> &)Var; }
        const ArrayOfEnumS1D<EN> &Value() const { return (ArrayOfEnumS1D<EN> &)Var; }
        operator ArrayOfEnumS1D<EN> &() { return (ArrayOfEnumS1D<EN> &)Var; }
        operator const ArrayOfEnumS1D<EN> &() const { return (ArrayOfEnumS1D<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalArrayOfEnumM1D : public BaseGlobalVar {
    public:
        GlobalArrayOfEnumM1D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ArrayOfEnumM1D<EN>(), init)	{}
        GlobalArrayOfEnumM1D(const char *var_name, const ArrayOfEnumM1D<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalArrayOfEnumM1D(const char *var_name, const GlobalArrayOfEnumM1D<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalArrayOfEnumM1D() {}
        GlobalArrayOfEnumM1D<EN> &operator = (const GlobalArrayOfEnumM1D<EN> &ot) { Var = ot.Var; return *this; }
        ArrayOfEnumM1D<EN> &Value() { return (ArrayOfEnumM1D<EN> &)Var; }
        const ArrayOfEnumM1D<EN> &Value() const { return (ArrayOfEnumM1D<EN> &)Var; }
        operator ArrayOfEnumM1D<EN> &() { return (ArrayOfEnumM1D<EN> &)Var; }
        operator const ArrayOfEnumM1D<EN> &() const { return (ArrayOfEnumM1D<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalArrayOfEnumS2D : public BaseGlobalVar {
    public:
        GlobalArrayOfEnumS2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ArrayOfEnumS2D<EN>(), init)	{}
        GlobalArrayOfEnumS2D(const char *var_name, const ArrayOfEnumS2D<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalArrayOfEnumS2D(const char *var_name, const GlobalArrayOfEnumS2D<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalArrayOfEnumS2D() {}
        GlobalArrayOfEnumS2D<EN> &operator = (const GlobalArrayOfEnumS2D<EN> &ot) { Var = ot.Var; return *this; }
        ArrayOfEnumS2D<EN> &Value() { return (ArrayOfEnumS2D<EN> &)Var; }
        const ArrayOfEnumS2D<EN> &Value() const { return (ArrayOfEnumS2D<EN> &)Var; }
        operator ArrayOfEnumS2D<EN> &() { return (ArrayOfEnumS2D<EN> &)Var; }
        operator const ArrayOfEnumS2D<EN> &() const { return (ArrayOfEnumS2D<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalArrayOfEnumM2D : public BaseGlobalVar {
    public:
        GlobalArrayOfEnumM2D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ArrayOfEnumM2D<EN>(), init)	{}
        GlobalArrayOfEnumM2D(const char *var_name, const ArrayOfEnumM2D<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalArrayOfEnumM2D(const char *var_name, const GlobalArrayOfEnumM2D<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalArrayOfEnumM2D() {}
        GlobalArrayOfEnumM2D<EN> &operator = (const GlobalArrayOfEnumM2D<EN> &ot) { Var = ot.Var; return *this; }
        ArrayOfEnumM2D<EN> &Value() { return (ArrayOfEnumM2D<EN> &)Var; }
        const ArrayOfEnumM2D<EN> &Value() const { return (ArrayOfEnumM2D<EN> &)Var; }
        operator ArrayOfEnumM2D<EN> &() { return (ArrayOfEnumM2D<EN> &)Var; }
        operator const ArrayOfEnumM2D<EN> &() const { return (ArrayOfEnumM2D<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalArrayOfEnumS3D : public BaseGlobalVar {
    public:
        GlobalArrayOfEnumS3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ArrayOfEnumS3D<EN>(), init)	{}
        GlobalArrayOfEnumS3D(const char *var_name, const ArrayOfEnumS3D<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalArrayOfEnumS3D(const char *var_name, const GlobalArrayOfEnumS3D<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalArrayOfEnumS3D() {}
        GlobalArrayOfEnumS3D<EN> &operator = (const GlobalArrayOfEnumS3D<EN> &ot) { Var = ot.Var; return *this; }
        ArrayOfEnumS3D<EN> &Value() { return (ArrayOfEnumS3D<EN> &)Var; }
        const ArrayOfEnumS3D<EN> &Value() const { return (ArrayOfEnumS3D<EN> &)Var; }
        operator ArrayOfEnumS3D<EN> &() { return (ArrayOfEnumS3D<EN> &)Var; }
        operator const ArrayOfEnumS3D<EN> &() const { return (ArrayOfEnumS3D<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalArrayOfEnumM3D : public BaseGlobalVar {
    public:
        GlobalArrayOfEnumM3D(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ArrayOfEnumM3D<EN>(), init)	{}
        GlobalArrayOfEnumM3D(const char *var_name, const ArrayOfEnumM3D<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalArrayOfEnumM3D(const char *var_name, const GlobalArrayOfEnumM3D<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalArrayOfEnumM3D() {}
        GlobalArrayOfEnumM3D<EN> &operator = (const GlobalArrayOfEnumM3D<EN> &ot) { Var = ot.Var; return *this; }
        ArrayOfEnumM3D<EN> &Value() { return (ArrayOfEnumM3D<EN> &)Var; }
        const ArrayOfEnumM3D<EN> &Value() const { return (ArrayOfEnumM3D<EN> &)Var; }
        operator ArrayOfEnumM3D<EN> &() { return (ArrayOfEnumM3D<EN> &)Var; }
        operator const ArrayOfEnumM3D<EN> &() const { return (ArrayOfEnumM3D<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalArrayOfEnumSL : public BaseGlobalVar {
    public:
        GlobalArrayOfEnumSL(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ArrayOfEnumSL<EN>(), init)	{}
        GlobalArrayOfEnumSL(const char *var_name, const ArrayOfEnumSL<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalArrayOfEnumSL(const char *var_name, const GlobalArrayOfEnumSL<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalArrayOfEnumSL() {}
        GlobalArrayOfEnumSL<EN> &operator = (const GlobalArrayOfEnumSL<EN> &ot) { Var = ot.Var; return *this; }
        ArrayOfEnumSL<EN> &Value() { return (ArrayOfEnumSL<EN> &)Var; }
        const ArrayOfEnumSL<EN> &Value() const { return (ArrayOfEnumSL<EN> &)Var; }
        operator ArrayOfEnumSL<EN> &() { return (ArrayOfEnumSL<EN> &)Var; }
        operator const ArrayOfEnumSL<EN> &() const { return (ArrayOfEnumSL<EN> &)Var; }
    private:
};

/// @details See @ref GlobalSV "Global Structured Variables".
template<typename EN>
class GlobalArrayOfEnumML : public BaseGlobalVar {
    public:
        GlobalArrayOfEnumML(const char *var_name, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ArrayOfEnumML<EN>(), init)	{}
        GlobalArrayOfEnumML(const char *var_name, const ArrayOfEnumML<EN> &val, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, val, init) {}
        GlobalArrayOfEnumML(const char *var_name, const GlobalArrayOfEnumML<EN> &ot, GLOBAL_VAR_INIT init=INIT_ON_CREATION) : BaseGlobalVar(var_name, ot.Var, init) {}
        ~GlobalArrayOfEnumML() {}
        GlobalArrayOfEnumML<EN> &operator = (const GlobalArrayOfEnumML<EN> &ot) { Var = ot.Var; return *this; }
        ArrayOfEnumML<EN> &Value() { return (ArrayOfEnumML<EN> &)Var; }
        const ArrayOfEnumML<EN> &Value() const { return (ArrayOfEnumML<EN> &)Var; }
        operator ArrayOfEnumML<EN> &() { return (ArrayOfEnumML<EN> &)Var; }
        operator const ArrayOfEnumML<EN> &() const { return (ArrayOfEnumML<EN> &)Var; }
    private:
};

/** @} */

} // namespace UTL 

// ***************************************************************************** 

#include <IterVars.h>               // 1D/SL Iterator support classes

#include <StringVars.h>                // String classes
#include <StringRefVars.h>

#include <ObjectBase.h>                // Object base class and sites classes

#include <IntVars.h>                // Int classes
#include <IntRefVars.h>

#include <UnsignedVars.h>            // Unsigned classes
#include <UnsignedRefVars.h>

#include <FloatVars.h>                // Float classes
#include <FloatRefVars.h>

#include <BoolVars.h>                // Bool classes
#include <BoolRefVars.h>

#include <ObjectVars.h>                // Object classes
#include <ObjectRefVars.h>

#include <EnumVars.h>                // Enum classes
#include <EnumRefVars.h>

#include <PinVars.h>                // Pin classes

#include <ArrayOfRefVars.h>

#include <SVOperators.h>

#include <UserBaseClass.h>
