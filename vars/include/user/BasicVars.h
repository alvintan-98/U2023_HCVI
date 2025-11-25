#pragma once

#include "UnisonGlobals.h"
#include <iostream>


// ****************************** Unison ***************************************
// BasicVars.h
// Structured variable definitions.
// ****************************** Unison ***************************************


// Pre-declarations

namespace UTL {

class BasicVar;
class MagicVar;

class IntS;
class IntM;
class IntS1D;
class IntM1D;
class IntS2D;
class IntM2D;
class IntS3D;
class IntM3D;
class IntSL;
class IntML;

class IntSRef;
class IntMRef;
class IntS1DRef;
class IntM1DRef;
class IntS2DRef;
class IntM2DRef;
class IntS3DRef;
class IntM3DRef;
class IntSLRef;
class IntMLRef;


class UnsignedS;
class UnsignedM;
class UnsignedS1D;
class UnsignedM1D;
class UnsignedS2D;
class UnsignedM2D;
class UnsignedS3D;
class UnsignedM3D;
class UnsignedSL;
class UnsignedML;

class UnsignedSRef;
class UnsignedMRef;
class UnsignedS1DRef;
class UnsignedM1DRef;
class UnsignedS2DRef;
class UnsignedM2DRef;
class UnsignedS3DRef;
class UnsignedM3DRef;
class UnsignedSLRef;
class UnsignedMLRef;


class FloatS;
class FloatM;
class FloatS1D;
class FloatM1D;
class FloatS2D;
class FloatM2D;
class FloatS3D;
class FloatM3D;
class FloatSL;
class FloatML;

class FloatSRef;
class FloatMRef;
class FloatS1DRef;
class FloatM1DRef;
class FloatS2DRef;
class FloatM2DRef;
class FloatS3DRef;
class FloatM3DRef;
class FloatSLRef;
class FloatMLRef;


class BoolS;
class BoolM;
class BoolS1D;
class BoolM1D;
class BoolS2D;
class BoolM2D;
class BoolS3D;
class BoolM3D;

class BoolSRef;
class BoolMRef;
class BoolS1DRef;
class BoolM1DRef;
class BoolS2DRef;
class BoolM2DRef;
class BoolS3DRef;
class BoolM3DRef;


class StringS;
class StringM;
class StringS1D;
class StringM1D;
class StringS2D;
class StringM2D;
class StringS3D;
class StringM3D;
class StringSL;
class StringML;

class StringSRef;
class StringMRef;
class StringS1DRef;
class StringM1DRef;
class StringS2DRef;
class StringM2DRef;
class StringS3DRef;
class StringM3DRef;
class StringSLRef;
class StringMLRef;


class ObjectS;
class ObjectM;
class ObjectS1D;
class ObjectM1D;
class ObjectS2D;
class ObjectM2D;
class ObjectS3D;
class ObjectM3D;
class ObjectSL;
class ObjectML;

class ObjectSRef;
class ObjectMRef;
class ObjectS1DRef;
class ObjectM1DRef;
class ObjectS2DRef;
class ObjectM2DRef;
class ObjectS3DRef;
class ObjectM3DRef;
class ObjectSLRef;
class ObjectMLRef;


template <typename> class EnumS;
template <typename> class EnumM;
template <typename> class EnumS1D;
template <typename> class EnumM1D;
template <typename> class EnumS2D;
template <typename> class EnumM2D;
template <typename> class EnumS3D;
template <typename> class EnumM3D;
template <typename> class EnumSL;
template <typename> class EnumML;

template <typename> class EnumSRef;
template <typename> class EnumMRef;
template <typename> class EnumS1DRef;
template <typename> class EnumM1DRef;
template <typename> class EnumS2DRef;
template <typename> class EnumM2DRef;
template <typename> class EnumS3DRef;
template <typename> class EnumM3DRef;
template <typename> class EnumSLRef;
template <typename> class EnumMLRef;


class BasicEnumS;
class BasicEnumM;
class BasicEnumS1D;
class BasicEnumM1D;
class BasicEnumS2D;
class BasicEnumM2D;
class BasicEnumS3D;
class BasicEnumM3D;
class BasicEnumSL;
class BasicEnumML;

class BasicEnumSRef;
class BasicEnumMRef;
class BasicEnumS1DRef;
class BasicEnumM1DRef;
class BasicEnumS2DRef;
class BasicEnumM2DRef;
class BasicEnumS3DRef;
class BasicEnumM3DRef;
class BasicEnumSLRef;
class BasicEnumMLRef;

class ArrayOfBasicVar;

class ArrayOfBoolM;
class ArrayOfBoolM1D;
class ArrayOfBoolM2D;
class ArrayOfBoolM3D;
class ArrayOfBoolS;
class ArrayOfBoolS1D;
class ArrayOfBoolS2D;
class ArrayOfBoolS3D;

class ArrayOfBasicEnumM;
class ArrayOfBasicEnumM1D;
class ArrayOfBasicEnumM2D;
class ArrayOfBasicEnumM3D;
class ArrayOfBasicEnumML;
class ArrayOfBasicEnumS;
class ArrayOfBasicEnumS1D;
class ArrayOfBasicEnumS2D;
class ArrayOfBasicEnumS3D;
class ArrayOfBasicEnumSL;

template <typename> class ArrayOfEnumM;
template <typename> class ArrayOfEnumM1D;
template <typename> class ArrayOfEnumM2D;
template <typename> class ArrayOfEnumM3D;
template <typename> class ArrayOfEnumML;
template <typename> class ArrayOfEnumS;
template <typename> class ArrayOfEnumS1D;
template <typename> class ArrayOfEnumS2D;
template <typename> class ArrayOfEnumS3D;
template <typename> class ArrayOfEnumSL;

class ArrayOfFloatM;
class ArrayOfFloatM1D;
class ArrayOfFloatM2D;
class ArrayOfFloatM3D;
class ArrayOfFloatML;
class ArrayOfFloatS;
class ArrayOfFloatS1D;
class ArrayOfFloatS2D;
class ArrayOfFloatS3D;
class ArrayOfFloatSL;

class ArrayOfIntM;
class ArrayOfIntM1D;
class ArrayOfIntM2D;
class ArrayOfIntM3D;
class ArrayOfIntML;
class ArrayOfIntS;
class ArrayOfIntS1D;
class ArrayOfIntS2D;
class ArrayOfIntS3D;
class ArrayOfIntSL;

class ArrayOfObjectM;
class ArrayOfObjectM1D;
class ArrayOfObjectM2D;
class ArrayOfObjectM3D;
class ArrayOfObjectML;
class ArrayOfObjectS;
class ArrayOfObjectS1D;
class ArrayOfObjectS2D;
class ArrayOfObjectS3D;
class ArrayOfObjectSL;

class ArrayOfStringM;
class ArrayOfStringM1D;
class ArrayOfStringM2D;
class ArrayOfStringM3D;
class ArrayOfStringML;
class ArrayOfStringS;
class ArrayOfStringS1D;
class ArrayOfStringS2D;
class ArrayOfStringS3D;
class ArrayOfStringSL;

class ArrayOfUnsignedM;
class ArrayOfUnsignedM1D;
class ArrayOfUnsignedM2D;
class ArrayOfUnsignedM3D;
class ArrayOfUnsignedML;
class ArrayOfUnsignedS;
class ArrayOfUnsignedS1D;
class ArrayOfUnsignedS2D;
class ArrayOfUnsignedS3D;
class ArrayOfUnsignedSL;

class ArrayOfPinM;
class ArrayOfPinML;


class ArrayOfBasicVarRef;

class ArrayOfBoolMRef;
class ArrayOfBoolM1DRef;
class ArrayOfBoolM2DRef;
class ArrayOfBoolM3DRef;
class ArrayOfBoolSRef;
class ArrayOfBoolS1DRef;
class ArrayOfBoolS2DRef;
class ArrayOfBoolS3DRef;

class ArrayOfBasicEnumMRef;
class ArrayOfBasicEnumM1DRef;
class ArrayOfBasicEnumM2DRef;
class ArrayOfBasicEnumM3DRef;
class ArrayOfBasicEnumMLRef;
class ArrayOfBasicEnumSRef;
class ArrayOfBasicEnumS1DRef;
class ArrayOfBasicEnumS2DRef;
class ArrayOfBasicEnumS3DRef;
class ArrayOfBasicEnumSLRef;

template <typename> class ArrayOfEnumMRef;
template <typename> class ArrayOfEnumM1DRef;
template <typename> class ArrayOfEnumM2DRef;
template <typename> class ArrayOfEnumM3DRef;
template <typename> class ArrayOfEnumMLRef;
template <typename> class ArrayOfEnumSRef;
template <typename> class ArrayOfEnumS1DRef;
template <typename> class ArrayOfEnumS2DRef;
template <typename> class ArrayOfEnumS3DRef;
template <typename> class ArrayOfEnumSLRef;

class ArrayOfFloatMRef;
class ArrayOfFloatM1DRef;
class ArrayOfFloatM2DRef;
class ArrayOfFloatM3DRef;
class ArrayOfFloatMLRef;
class ArrayOfFloatSRef;
class ArrayOfFloatS1DRef;
class ArrayOfFloatS2DRef;
class ArrayOfFloatS3DRef;
class ArrayOfFloatSLRef;

class ArrayOfIntMRef;
class ArrayOfIntM1DRef;
class ArrayOfIntM2DRef;
class ArrayOfIntM3DRef;
class ArrayOfIntMLRef;
class ArrayOfIntSRef;
class ArrayOfIntS1DRef;
class ArrayOfIntS2DRef;
class ArrayOfIntS3DRef;
class ArrayOfIntSLRef;

class ArrayOfObjectMRef;
class ArrayOfObjectM1DRef;
class ArrayOfObjectM2DRef;
class ArrayOfObjectM3DRef;
class ArrayOfObjectMLRef;
class ArrayOfObjectSRef;
class ArrayOfObjectS1DRef;
class ArrayOfObjectS2DRef;
class ArrayOfObjectS3DRef;
class ArrayOfObjectSLRef;

class ArrayOfStringMRef;
class ArrayOfStringM1DRef;
class ArrayOfStringM2DRef;
class ArrayOfStringM3DRef;
class ArrayOfStringMLRef;
class ArrayOfStringSRef;
class ArrayOfStringS1DRef;
class ArrayOfStringS2DRef;
class ArrayOfStringS3DRef;
class ArrayOfStringSLRef;

class ArrayOfUnsignedMRef;
class ArrayOfUnsignedM1DRef;
class ArrayOfUnsignedM2DRef;
class ArrayOfUnsignedM3DRef;
class ArrayOfUnsignedMLRef;
class ArrayOfUnsignedSRef;
class ArrayOfUnsignedS1DRef;
class ArrayOfUnsignedS2DRef;
class ArrayOfUnsignedS3DRef;
class ArrayOfUnsignedSLRef;

class ArrayOfPinMRef;
class ArrayOfPinMLRef;

class PinM;
class PinML;

class Object;
class Adapterboard;
class Axis;
class Bin;
class BinMap;
class BitMap;
class DataPlot;
class DeviceSetup;
class Expression;
class Flow;
class FlowNode;
class FunctionCall;
class Levels;
class Log;
class LimitTable;
class LimitStruct;
class Margin;
class Mask;
class MemoryDescriptor;
class OpVar;
class Parameter;
class PatternBurst;
class Pattern;
class PatternSetup;
class PinType;
class PlotWS;
class RunTimeCache;
class Search;
class Spec;
class SubFlow;
class SyncTable;
class TestProgram;
class TestGroup;
class WaferMap;
class WaveformTable;
class SerMap;
class Sites;
class Shmoo;

/** @file
@brief Defines BasicVar base class for all structured variables */
/** @addtogroup GlobalVar
@{

*/

/** @defgroup GlobalVarEnums Global Variable Enums
@{
@ingroup GlobalVar

*/
/// Defines the initialization of Global Structured Variables
enum GLOBAL_VAR_INIT {
    INIT_ON_CREATION,			///< initialize the variable only once
    INIT_ON_LOAD,				///< re-initialize the variable with the specified value when constructed with INIT_ON_LOAD
    INIT_ON_START				///< re-initialize the variable on each program start
};
/** @} */
/** @} */
    
// ***************************************************************************** 
// BasicVar class
// The BasicVar class is the base class for all structured variables.
/** @defgroup BasicVarS BasicVar
@{
@ingroup StructuredVariables
@par BasicVar Structured Variable Type

The BasicVar class is the base class for all structured variables.
The BasicVar type exists to allow for a variable type generalization. It is intended for the following purposes.

- Support of multiple argument types for a function parameter
\n A function parameter of type BasicVar allows initialization with
a variable of any structured variable type. This is applicable
when there is a desire to pass a value of any type to a function
argument without type-casting. Sometimes the type-casting might
be costly from a performance perspective or in other cases it
couldn't be possible and just a different behavior is sought based on the argument type. 

- Support of a function return value of a run-time dependent type
\n A function may build its return value depending on run-time conditions
from a type and configuration perspective and return it as BasicVar.
To accommodate for that, BasicVar allows for a dynamic type
and configuration setup once the variable has been instantiated. 

        
*/
/** @brief Base class for all structured variables */
    class BasicVar
    {
    public:
                    // Administration
    /** @defgroup BasicVar_INSTANTIATION Instantiation and Initialization
    @{
    @ingroup BasicVarS
    */
    /**

    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ &lt;Type&gt;::&lt;Type&gt; ();   }
         @cell{ BasicVar }
         @cell{ Instantiates a variable of type BasicVar and leaves the configuration unset. }
      @endrow
      @startrow
         @cell{ &lt;Type&gt;::&lt;Type&gt; (const &lt;Type&gt;&amp; other_var);   }
         @cell{ BasicVar }
         @cell{ Instantiates a variable of type BasicVar and creates a copy of the argument. }
      @endrow
    @endtable

    @par Example

    @code
BasicVar MyVar1;
BasicVar MyVar2(MyVar1);
    @endcode
    */
    BasicVar(SV_TYPE type = SV_TYPE_NONE);
    /** See @ref BasicVar() */
    BasicVar(const BasicVar &);
    /**

    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ &lt;Type&gt;::~&lt;Type&gt; ();   }
         @cell{ All structured variable Types }
         @cell{ Destructor called when the variable goes out of scope. }
      @endrow
    @endtable
    */
    ~BasicVar();
                    // operators
    /**
    @par Description
    
    Assignment from a value of the same type.
    
    @par See Also
    
    - NonNumericTypes::Structured_Variable_Assignment_Operators() 
    
    */
    BasicVar &operator = (const BasicVar &);
    /**
    @anchor BasicOperEqualMagic "BasicVar::operator = (const MagicVar &)" 
    @par Description
    
    Assignment from a value of type MagicVar, such as #UTL_VOID.
    
    @par See Also
    
    - NonNumericTypes::Structured_Variable_Assignment_Operators() 
    
    */
    BasicVar &operator = (const MagicVar &);
    /** @} */
    /** @defgroup BasicVar_COND Conditional Operators
    @{
    @ingroup BasicVarS
    */
    /**
    @par Description
    
    Returns true if the variable matches the MagicVar value (such as #UTL_VOID).
    
    @par See Also
    
    - NonNumericTypes::Structured_Variable_Comparison_Operators() 
    */
    bool operator == (const MagicVar &) const;
    /**
    @par Description
    
    Returns true if the variable does not match the MagicVar value (such as #UTL_VOID).
    
    @par See Also
    
    - NonNumericTypes::Structured_Variable_Comparison_Operators() 
    */
    bool operator != (const MagicVar &) const;
    /**
    @par Description
    
    Returns true if the variable matches the BasicVar.
    
    @par See Also
    
    - NonNumericTypes::Structured_Variable_Comparison_Operators() 
    */
    bool operator == (const BasicVar &) const;
    /**
    @par Description
    
    Returns true if the variable does not match the BasicVar.
    
    @par See Also
    
    - NonNumericTypes::Structured_Variable_Comparison_Operators() 
    */
    bool operator != (const BasicVar &) const;
    /** @} */

                    // General Services, valid on all variable types
    /** @defgroup BasicVar_INFO Information About the Variable
    @{
    @ingroup BasicVarS
    */
    /**

    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ bool &lt;type&gt;::%Valid() const; }
         @cell{ All structured types }
         @cell{ Returns true if the variable is properly configured\, false otherwise. }
      @endrow
    @endtable
              
    The Valid method returns true if the variable is properly configured.
    A variable can be valid even if it is uninitialized. All of the
    structured variable constructors create only valid variables.

    @par Example

    @code
BasicVar MyBasicVar(SV_INT);
FloatM MyIntVar = MyBasicVar.GetFloatM();
if (!MyIntVar.Valid())
{
 // We end up here because MyBasicVar was not configured completely.
}

FloatM1D myArray;
if (myArray.Valid()) {
    // Valid
    if (myArray.GetSize() == 0 ) {
        // We end up here because myArray is Valid but has not been sized
    }
}
    @endcode
    */
    bool Valid() const;            // is the variable defined and valid?

    /**

    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ UTL::SV_TYPE &lt;type&gt;::%GetType () const;   }
         @cell{ BasicVar }
         @cell{ Returns the type of the data element of the structured
                variable.
                - #SV_INT - 32-bit signed integer.
                - #SV_UINT - 32-bit unsigned integer.    
                - #SV_FLOAT - 64-bit floating-point.         
                - #SV_BOOL - 32-bit bool.
                - #SV_ENUM - 32-bit signed integer enumeration.
                - #SV_STRING - string.        
                - #SV_OBJECT - object.
                - #SV_PIN - pin.
                - #SV_TYPE_NONE - type not set yet. }
      @endrow
    @endtable

    */
    SV_TYPE GetType() const;        // what is the defined type of the variable?
    /**

    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ UTL::SV_CONFIG &lt;type&gt;::%GetConfig () const;   }
         @cell{ BasicVar }
         @cell{ Returns the creation configuration of the structured variable.
                - #SV_SCALAR_S - site-less (single-valued) scalar.     
                - #SV_SCALAR_M - multi-site scalar.
                - #SV_ARRAY_S1D - site-less (single-valued) 1D array.
                - #SV_ARRAY_M1D - multi-site 1D array.
                - #SV_ARRAY_S2D - site-less (single-valued) 2D array.
                - #SV_ARRAY_M2D - multi-site 2D array.
                - #SV_ARRAY_S3D - site-less (single-valued) 3D array.  
                - #SV_ARRAY_M3D - multi-site 3D array.     
                - #SV_LIST_S - site-less (single-valued) list.
                - #SV_LIST_M - multi-site list.
                - #SV_CONFIG_NONE - configuration not set yet. }
      @endrow
    @endtable

    */
    SV_CONFIG GetConfig() const;        // what is the configuration of the variable?
        /**

        @starttable 
          @startrow
             @header{ Synopsis }
             @header{ Applicable types }
             @header{ Description }
          @endrow
          @startrow
             @cell{ UTL::SV_CONFIG &lt;Type&gt;::%GetDataConfig () const;   }
             @cell{ BasicVar }
             @cell{ Returns the programmed configuration of the structured variable. }
          @endrow
        @endtable

        The return value (UTL::SV_CONFIG) of GetDataConfig() may differ from GetConfig() because the structured
        variables keep track of how the variables have been set. For example,
        a variable declared as IntM will return SV_CONFIG::SV_SCALAR_M from GetConfig().
        But if the multisite variable has been programmed to a single value, GetDataConfig()
        will return SV_CONFIG::SV_SCALAR_S, meaning the same value is used for all sites. If the structured variable has different values per site,
	or has been resized, the GetDataConfig() returns SV_ARRAY_M1D even if the variable contains the same value on all sites.

        */
        SV_CONFIG GetDataConfig() const;        // what is the defined type of the data?
        /**
        Returns the defined type if the BasicVar is an ArrayOf variable.
        */
        SV_TYPE GetArrayType() const;                                  // what is the defined type if the BasicVar is an ArrayOf variable
        /**
        Returns the defined configuration if the BasicVar is an ArrayOf variable.
        */
        SV_CONFIG GetArrayConfig() const;                              // what is the defined config if the BasicVar is an ArrayOf variable

        /**
        Returns boolean true if the variable was created as a BasicVar.
        */
        bool CreatedAsBasicVar() const;
    /** @} */

    /** @defgroup BasicVar_PRINT Printing the Variable
    @{
    @ingroup BasicVarS
    */
    /**

    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ const StringS &lt;Type&gt;::%GetText() const; }
         @cell{ All structured types }
         @cell{ Returns a comma-separated textual representation of the values for all active sites and dimensions. }
      @endrow
    @endtable

    @par Example

    @code
FloatM MyVar = 5.5;
MyVar[SITE_2] = 6;
StringS MyVarText = MyVar.GetText(); // Yields "5.5, 6.0, 5.5,"
StringS MyVarTextSite2 = MyVar[SITE_2].GetText(); // Yields "6.0"
    @endcode
    */
    const StringS GetText() const;        // get a string representing variable values
    /**

    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ void &lt;Type&gt;::%Print() const; }
         @cell{ All structured types }
         @cell{ Prints to the output stream a comma-separated textual
                representation of the values for all active sites and dimensions. }
      @endrow
    @endtable

    @par Example

    @code
FloatM MyVar = 5.5;
MyVar[SITE_2] = 6;
MyVar.Print(); // Prints "5.5, 6.0, 5.5,"
MyVar[SITE_2].Print(); // Prints "6.0"
    @endcode
    */
    void Print() const;            // print value to cout
    /** @} */

                    // BasicVar variable type specific services
    /** @defgroup BasicVar_INSTANTIATION Instantiation and Initialization
    @{
    @ingroup BasicVarS
    */
    /**

    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ void &lt;Type&gt;::%Clear ();   }
         @cell{ BasicVar }
         @cell{ Puts the variable into the initial non-configured
                state\, removes the type and configuration locks\, and discards all values. }
      @endrow
    @endtable

    */
    void Clear();                // remove type, config, and all data, reset to empty.
    /** @} */
    /** @defgroup BasicVar_LOCK BasicVar Locking to Type
    @{
    @ingroup BasicVarS
            
    When a structured variable is declared as a BasicVar, it does not
    represent a specific data type, and is said to not be locked to a type.
    As a BasicVar, it can be assigned a value from any structured variable Type, which then
    locks it to that Type. Structured variables declared as a specific Type
    (such as IntM or BoolS) are type locked and cannot be unlocked.
    */
    /**

    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ void &lt;Type&gt;::%LockType ();   }
         @cell{ BasicVar }
         @cell{ Locks the type. That causes any attempt to change
                the type with the assignment operator to fault. The lock
                can be removed with the Unlock() method. }
      @endrow
    @endtable

    */
    void LockType();            // Will lock the type to it's present setting until unlocked
    /**

    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ bool &lt;Type&gt;::%UnlockType ();   }
         @cell{ BasicVar }
         @cell{ Unlocks the type if the variable was created as a
                BasicVar and returns true. If the variable was created
                as a regular variable (IntS\, FloatM\, etc.) this method will return false. }
      @endrow
    @endtable

    */
     bool UnlockType();            // Will unlock the type if variable is BasicVar. Returns true
                        // if unlock was valid.
    /**

    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ bool &lt;Type&gt;::%GetTypeLock (); }
         @cell{ BasicVar }
         @cell{ Returns the setting of the type lock. }
      @endrow
    @endtable
              
    The type can be locked as the result of the lock flag,
    or if the variable was not created as a BasicVar.   

    */
    bool GetTypeLock() const;        // Is the type locked? Can be the result of the lock flag
                        // or that the variable was not created as a BasicVar.
    /** @} */

    /**

    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ void OptimizeForLoadedSites (); }
         @cell{ BasicVar }
         @cell{ Used to optimize a Unison variable for LoadedSites instead of SelectedSites. }
      @endrow
    @endtable
              
    By default Unison multisite variables are optimized to Selected sites for performance reasons. If using
    a global multisite (M, M1D, M2D, M3D) Unison variable that is not a Unison global variable (such as 
    GlobalIntM), it is recommended that you optimize your variable for LoadedSites using this method.
    This will make the variable optimize based on LOADED_SITES instead of SELECTED_SITES but it will 
    insure that the variable properly accumulates site specific values over multiple executions of the 
    test program. This method is not recommended for non global variables as it can slow down the 
    performance when the Selected sites is not equal to the Loaded sites. This method has no effect on 
    siteless (S, S1D, S2D, S3D) Unison variables.

    The Unison global variables (such as GlobalIntM) automatically set this setting and do not need this 
    method called. In general it is highly recommended that you use the Unison global variables instead 
    of defining the standard Unison variables as C++ global variables as the Unison global variables do 
    not need to be re-initialized when recompiling and reloading your Application libraries.

    The Unison global variables start with the term "Global" such as GlobalIntM and GlobalBoolM. A
    C++ global variable is determined when a member is declared static within a class definition,
    variable is defined static within a function, or a variable is defined outside a class or function.

    */
    void OptimizeForLoadedSites();        // Identify this variable to be optimized for LoadedSites
                        
    /** @defgroup BasicVar_CAST BasicVar Downcasting to Type
    @{
    @ingroup BasicVarS

    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ const &lt;Type&gt; Get&lt;Type&gt;() }
         @cell{ BasicVar }
         @cell{ Gets a copy of the variable created
                as a BasicVar. To set the value of the variable
                use the assignment operator and assign a variable to the BasicVar. }
      @endrow
    @endtable

    @par Example

    @code
void func (BasicVar& arg)
{
 switch (arg.GetType())
 {
 case SV_INT:
 switch (arg.GetConfig())
 {
 case SV_SCALAR_M:
 IntM int_scalar = arg.GetIntM(); // Downcasting happens here
 // Use int_scalar from here on
 ...
 break;
 case SV_ARRAY_M1D:
 IntM1D int_array = arg.GetIntM1D(); // Downcasting happens here
 // Use int_array from here on
 ...
 break;
 default:
 // unsupported config passed
 }
 break;
 case SV_FLOAT:
 switch (arg.GetConfig())
 {
 case SV_SCALAR_M:
 FloatM float_scalar = arg.GetFloatM(); // Downcasting happens here
 // Use float_scalar from here on
 ...
 break;
 case SV_ARRAY_M1D:
 FloatM1D float_array = arg.GetFloatM1D(); // Downcasting happens here
 // Use float_array from here on
 ...
 break;
 default:
 // unsupported config passed
 }
 break;
 default:
 // unsupported type passed
 }
}
    @endcode
    */

    const StringS GetStringS() const;        // String Variable downcast methods
    const StringM GetStringM() const;
    const StringS1D GetStringS1D() const;
    const StringM1D GetStringM1D() const;
    const StringS2D GetStringS2D() const;
    const StringM2D GetStringM2D() const;
    const StringS3D GetStringS3D() const;
    const StringM3D GetStringM3D() const;
    const StringSL GetStringSL() const;
    const StringML GetStringML() const;

    const ObjectS GetObjectS() const;        // Object Variable downcast methods
    const ObjectM GetObjectM() const;
    const ObjectS1D GetObjectS1D() const;
    const ObjectM1D GetObjectM1D() const;
    const ObjectS2D GetObjectS2D() const;
    const ObjectM2D GetObjectM2D() const;
    const ObjectS3D GetObjectS3D() const;
    const ObjectM3D GetObjectM3D() const;
    const ObjectSL GetObjectSL() const;
    const ObjectML GetObjectML() const;

    const IntS GetIntS() const;            // Int Variable downcast methods
    const IntM GetIntM() const;
    const IntS1D GetIntS1D() const;
    const IntM1D GetIntM1D() const;
    const IntS2D GetIntS2D() const;
    const IntM2D GetIntM2D() const;
    const IntS3D GetIntS3D() const;
    const IntM3D GetIntM3D() const;
    const IntSL GetIntSL() const;
    const IntML GetIntML() const;

    const UnsignedS GetUnsignedS() const;        // Unsigned Variable downcast methods
    const UnsignedM GetUnsignedM() const;
    const UnsignedS1D GetUnsignedS1D() const;
    const UnsignedM1D GetUnsignedM1D() const;
    const UnsignedS2D GetUnsignedS2D() const;
    const UnsignedM2D GetUnsignedM2D() const;
    const UnsignedS3D GetUnsignedS3D() const;
    const UnsignedM3D GetUnsignedM3D() const;
    const UnsignedSL GetUnsignedSL() const;
    const UnsignedML GetUnsignedML() const;

    const FloatS GetFloatS() const;            // Float Variable downcast methods
    const FloatM GetFloatM() const;
    const FloatS1D GetFloatS1D() const;
    const FloatM1D GetFloatM1D() const;
    const FloatS2D GetFloatS2D() const;
    const FloatM2D GetFloatM2D() const;
    const FloatS3D GetFloatS3D() const;
    const FloatM3D GetFloatM3D() const;
    const FloatSL GetFloatSL() const;
    const FloatML GetFloatML() const;

    const BoolS GetBoolS() const;            // Bool Variable downcast methods
    const BoolM GetBoolM() const;
    const BoolS1D GetBoolS1D() const;
    const BoolM1D GetBoolM1D() const;
    const BoolS2D GetBoolS2D() const;
    const BoolM2D GetBoolM2D() const;
    const BoolS3D GetBoolS3D() const;
    const BoolM3D GetBoolM3D() const;

    const PinM GetPinM() const;            // Pin Variable downcast methods
    const PinML GetPinML() const;

    const BasicEnumS GetEnumS() const;        // Enum Variable downcast methods
    const BasicEnumM GetEnumM() const;
    const BasicEnumS1D GetEnumS1D() const;
    const BasicEnumM1D GetEnumM1D() const;
    const BasicEnumS2D GetEnumS2D() const;
    const BasicEnumM2D GetEnumM2D() const;
    const BasicEnumS3D GetEnumS3D() const;
    const BasicEnumM3D GetEnumM3D() const;
    const BasicEnumSL GetEnumSL() const;
    const BasicEnumML GetEnumML() const;

    const ArrayOfBasicVar GetArrayOfBasicVar() const;    // ArrayOf downcast methods

    const ArrayOfIntS GetArrayOfIntS() const;
    const ArrayOfIntM GetArrayOfIntM() const;
    const ArrayOfIntS1D GetArrayOfIntS1D() const;
    const ArrayOfIntM1D GetArrayOfIntM1D() const;
    const ArrayOfIntS2D GetArrayOfIntS2D() const;
    const ArrayOfIntM2D GetArrayOfIntM2D() const;
    const ArrayOfIntS3D GetArrayOfIntS3D() const;
    const ArrayOfIntM3D GetArrayOfIntM3D() const;
    const ArrayOfIntSL GetArrayOfIntSL() const;
    const ArrayOfIntML GetArrayOfIntML() const;

    const ArrayOfUnsignedS GetArrayOfUnsignedS() const;
    const ArrayOfUnsignedM GetArrayOfUnsignedM() const;
    const ArrayOfUnsignedS1D GetArrayOfUnsignedS1D() const;
    const ArrayOfUnsignedM1D GetArrayOfUnsignedM1D() const;
    const ArrayOfUnsignedS2D GetArrayOfUnsignedS2D() const;
    const ArrayOfUnsignedM2D GetArrayOfUnsignedM2D() const;
    const ArrayOfUnsignedS3D GetArrayOfUnsignedS3D() const;
    const ArrayOfUnsignedM3D GetArrayOfUnsignedM3D() const;
    const ArrayOfUnsignedSL GetArrayOfUnsignedSL() const;
    const ArrayOfUnsignedML GetArrayOfUnsignedML() const;

    const ArrayOfFloatS GetArrayOfFloatS() const;
    const ArrayOfFloatM GetArrayOfFloatM() const;
    const ArrayOfFloatS1D GetArrayOfFloatS1D() const;
    const ArrayOfFloatM1D GetArrayOfFloatM1D() const;
    const ArrayOfFloatS2D GetArrayOfFloatS2D() const;
    const ArrayOfFloatM2D GetArrayOfFloatM2D() const;
    const ArrayOfFloatS3D GetArrayOfFloatS3D() const;
    const ArrayOfFloatM3D GetArrayOfFloatM3D() const;
    const ArrayOfFloatSL GetArrayOfFloatSL() const;
    const ArrayOfFloatML GetArrayOfFloatML() const;

    const ArrayOfBoolS GetArrayOfBoolS() const;
    const ArrayOfBoolM GetArrayOfBoolM() const;
    const ArrayOfBoolS1D GetArrayOfBoolS1D() const;
    const ArrayOfBoolM1D GetArrayOfBoolM1D() const;
    const ArrayOfBoolS2D GetArrayOfBoolS2D() const;
    const ArrayOfBoolM2D GetArrayOfBoolM2D() const;
    const ArrayOfBoolS3D GetArrayOfBoolS3D() const;
    const ArrayOfBoolM3D GetArrayOfBoolM3D() const;

    const ArrayOfStringS GetArrayOfStringS() const;
    const ArrayOfStringM GetArrayOfStringM() const;
    const ArrayOfStringS1D GetArrayOfStringS1D() const;
    const ArrayOfStringM1D GetArrayOfStringM1D() const;
    const ArrayOfStringS2D GetArrayOfStringS2D() const;
    const ArrayOfStringM2D GetArrayOfStringM2D() const;
    const ArrayOfStringS3D GetArrayOfStringS3D() const;
    const ArrayOfStringM3D GetArrayOfStringM3D() const;
    const ArrayOfStringSL GetArrayOfStringSL() const;
    const ArrayOfStringML GetArrayOfStringML() const;

    const ArrayOfObjectS GetArrayOfObjectS() const;
    const ArrayOfObjectM GetArrayOfObjectM() const;
    const ArrayOfObjectS1D GetArrayOfObjectS1D() const;
    const ArrayOfObjectM1D GetArrayOfObjectM1D() const;
    const ArrayOfObjectS2D GetArrayOfObjectS2D() const;
    const ArrayOfObjectM2D GetArrayOfObjectM2D() const;
    const ArrayOfObjectS3D GetArrayOfObjectS3D() const;
    const ArrayOfObjectM3D GetArrayOfObjectM3D() const;
    const ArrayOfObjectSL GetArrayOfObjectSL() const;
    const ArrayOfObjectML GetArrayOfObjectML() const;

    const ArrayOfBasicEnumS GetArrayOfEnumS() const;
    const ArrayOfBasicEnumM GetArrayOfEnumM() const;
    const ArrayOfBasicEnumS1D GetArrayOfEnumS1D() const;
    const ArrayOfBasicEnumM1D GetArrayOfEnumM1D() const;
    const ArrayOfBasicEnumS2D GetArrayOfEnumS2D() const;
    const ArrayOfBasicEnumM2D GetArrayOfEnumM2D() const;
    const ArrayOfBasicEnumS3D GetArrayOfEnumS3D() const;
    const ArrayOfBasicEnumM3D GetArrayOfEnumM3D() const;
    const ArrayOfBasicEnumSL GetArrayOfEnumSL() const;
    const ArrayOfBasicEnumML GetArrayOfEnumML() const;

    const ArrayOfPinM GetArrayOfPinM() const;
    const ArrayOfPinML GetArrayOfPinML() const;
    /** @} */
    static const SV_TYPE  TYPE = SV_TYPE_NONE;
    static const SV_CONFIG CFG = SV_CONFIG_NONE;
    protected:
    hdr_handle HD;
    BasicVar(SV_TYPE, SV_CONFIG);
    BasicVar(SV_TYPE, SV_CONFIG , int) : HD(UTL_HDVOID) {}
    explicit BasicVar(const UTL_NO_ARGS &) : HD(UTL_HDVOID) {}

    static UTL::BasicVar &CreateInLibrary(const char *var_name, const BasicVar &ival, GLOBAL_VAR_INIT reinit);
    template<typename VT, typename BT> friend class SVGlobalS;
    template<typename VT, typename AT, typename BT> friend class SVGlobalM;
    template<typename VT, typename BT> friend class SVGlobalS1D;
    template<typename VT, typename ST, typename AT, typename BT> friend class SVGlobalM1D;
    template<typename VT, typename BT> friend class SVGlobalS2D;
    template<typename VT, typename ST, typename AT, typename BT> friend class SVGlobalM2D;
    template<typename VT, typename BT> friend class SVGlobalS3D;
    template<typename VT, typename ST, typename AT, typename BT> friend class SVGlobalM3D;
    template<typename VT, typename BT> friend class SVGlobalSL;
    template<typename VT, typename ST, typename AT, typename BT> friend class SVGlobalML;
};

    /**

    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ ostream&amp; operator&lt;&lt; (ostream&amp; st\, const &lt;type&gt;&amp; var); }
         @cell{ All structured types }
         @cell{ Sends the textual representation of a variable to an output stream. }
      @endrow
    @endtable

    @par Example

    @code
FloatM MyFloat = 6;
cout << MyFloat << endl; // Print MyFloat
    @endcode
    */
std::ostream &operator << (std::ostream &, const BasicVar &);
/** @} BasicVarS */

// ***************************************************************************** 
// RWArrayOfBasicVarIter class - Read / Write data iterator class for ArrayOfBasicVar class.

/** @addtogroup ArrayOf_BasicVar
@ingroup BasicVarS
@{

@par ArrayOfBasicVar Type

The ArrayOfBasicVar Type allows the arbitrary aggregation of  structured
variables of mixed Types. This is why ArrayOf is a Unison Type
(SV_TYPE::SV_ARRAY_OF) rather than a configuration (such as
SV_CONFIG::SV_ARRAY_S1D). An ArrayOfBasicVar can be configured to only contain
specific types (see ArrayOfBasicVar::SetFixedType()) or configurations
(see ArrayOfBasicVar::SetFixedConfig()), if desired.

*/

/** @defgroup ArrayOf_RWIter Read-Write ArrayOf Iterators
@{
@ingroup ArrayOf_BasicVar
These iterators provide read-write access to the ArrayOf elements.
*/
/** @brief Read-write iterator for ArrayOf BasicVar */
    class RWArrayOfBasicVarIter
    {
    public:
    /**
    @anchor RWArrayOfBasicVarIterConstr "RWArrayOfBasicVarIter Uninitialized Constructor"
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ &lt;TypeIter&gt;::&lt;TypeIter&gt; ();   }
         @cell{ All iterator types }
         @cell{ Instantiates an iterator and leaves it non-initialized.
                The initialization must be performed by the assignment operator. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Const
    */
    RWArrayOfBasicVarIter();
    /**
    @anchor RWArrayOfBasicVarIterConstrAoBVI "RWArrayOfBasicVarIter Constructor"
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ &lt;TypeIter&gt;::&lt;TypeIter&gt; (const &lt;TypeIter&gt;&amp; iter); }
         @cell{ All iterator types }
         @cell{ Instantiates an iterator and initializes it from an iterator of the same type. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Const
    */
    RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &);
    /**
    @anchor RWArrayOfBasicVarIterDest "RWArrayOfBasicVarIter Destructor" 
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ ~&lt;TypeIter&gt;(); }
         @cell{ All iterator types }
         @cell{ Iterator destructor. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Const
    */
    ~RWArrayOfBasicVarIter();
                        // Traversal operators
    /**
    @anchor RWArrayOfBasicVarIterPlusPlus "RWArrayOfBasicVarIter &operator++" 
    @starttable
      @startrow
         @header{ Operator }
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ ++ }
         @cell{ &lt;TypeIter&gt;&amp; &lt;TypeIter&gt;::%operator++ ();   }
         @cell{ All iterator types }
         @cell{ Pre-increment. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Traversal
    */
    RWArrayOfBasicVarIter &operator ++ ();
    /**
    @anchor RWArrayOfBasicVarIterPlusEq "RWArrayOfBasicVarIter &operator +=" 
    @starttable
      @startrow
         @header{ Operator }
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ += }
         @cell{ &lt;TypeIter&gt;&amp; &lt;TypeIter&gt;::%operator+= (int);   }
         @cell{ All iterator types }
         @cell{ Post-increment\, step size int. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Traversal
    */
    RWArrayOfBasicVarIter &operator += (int);
    /**
    @anchor RWArrayOfBasicVarIterMinusMinus "RWArrayOfBasicVarIter &operator--" 
    @starttable
      @startrow
         @header{ Operator }
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ -- }
         @cell{ &lt;TypeIter&gt;&amp; &lt;TypeIter&gt;::%operator-- ();   }
         @cell{ All iterator types }
         @cell{ Pre-decrement. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Traversal
    */
    RWArrayOfBasicVarIter &operator -- ();
    /**
    @anchor RWArrayOfBasicVarIterMinusEq "RWArrayOfBasicVarIter &operator-=" 
    @starttable
      @startrow
         @header{ Operator }
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ -= }
         @cell{ &lt;TypeIter&gt;&amp; &lt;TypeIter&gt;::%operator-= (int);   }
         @cell{ All iterator types }
         @cell{ Post-decrement\, step size int. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Traversal
    */
    RWArrayOfBasicVarIter &operator -= (int);
                        // Comparison operators
    /**
              
    @anchor RWArrayOfBasicVarIterOperEqEq "RWArrayOfBasicVarIter operator ==" 
    @starttable
      @startrow
         @header{ Operator }
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ == }
         @cell{ bool &lt;TypeIter&gt;::%operator == (const &lt;TypeIter&gt;&amp; iter) const;   }
         @cell{ All iterator types }
         @cell{ Returns true if iterator values are equal. }
      @endrow
    @endtable
              

    @par See Also
    
    - @ref Type_Iter_Comp
        */
    bool operator == (const RWArrayOfBasicVarIter &) const;
    /**
              
    @anchor RWArrayOfBasicVarIterOperNotEq "RWArrayOfBasicVarIter operator !=" 
    @starttable
      @startrow
         @header{ Operator }
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ != }
         @cell{ bool &lt;TypeIter&gt;::%operator != (const &lt;TypeIter&gt;&amp; iter) const;   }
         @cell{ All iterator types }
         @cell{ Returns true if iterator values are not equal. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Comp
        */
    bool operator != (const RWArrayOfBasicVarIter &) const;
                        // Assignment operators
    /**
    @anchor RWArrayOfBasicVarIterCopy "RWArrayOfBasicVarIter Copy" 
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ &lt;TypeIter&gt &amp;::%operator =  (const &lt;TypeIter&gt;&amp;); }
         @cell{ All iterator types }
         @cell{ Copy another iterator of the same type. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Const
    */
    RWArrayOfBasicVarIter &operator = (const RWArrayOfBasicVarIter &);    // copy another iterator
    /**
    @anchor RWArrayOfBasicVarIterOperEqAoBV "ArrayOfBasicVar Iterator"
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ &lt;RWTypeIter&gt &amp;::%operator =  (&lt;Type&gt;&amp;); }
         @cell{ All iterator types }
         @cell{ Iterator for read and write. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Const
    */
    RWArrayOfBasicVarIter &operator = (ArrayOfBasicVar &);            // iterator for read / write
                        // Dref operator
    /**
    @anchor RWArrayOfBasicVarIterDeref "RWArrayOfBasicVarIter &operator * for dereference" 
    @starttable
      @startrow
         @header{ Operator }
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ * }
         @cell{ &lt;Type&gt; &lt;TypeIter&gt;::%operator* (); }
         @cell{ All ArrayOfIter types }
         @cell{ Returns a read-write reference to the array element pointed to by the iterator. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Traversal
    */
    BasicVar &operator * ();            // access for read / write
    /**
    @anchor RWArrayOfBasicVarIterDerefR "RWArrayOfBasicVarIter &operator * for read-only dereference" 
    @starttable
      @startrow
         @header{ Operator }
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ * }
         @cell{ const &lt;Type&gt; &lt;TypeIter&gt;::%operator* () const; }
         @cell{ All ArrayOfIter types }
         @cell{ Returns a read-only reference to the array element pointed to by the iterator. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Traversal
    */
    const BasicVar operator * () const;        // access for read only
                        // Traversal
    /**
     @starttable
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ &lt;TypeIter&gt;::%Begin (); }
         @cell{ All iterator types }
         @cell{ Sets the iterator ready to iterate through all elements. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Traversal
    */
    void Begin();                    // start at beginning
    /**
     @starttable
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ &lt;TypeIter&gt;::%RBegin (); }
         @cell{ All iterator types }
         @cell{ Sets the iterator ready to iterate through all elements in reverse order. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Traversal
    */
    void RBegin();                    // start at end
    /**
     @starttable
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ bool &lt;TypeIter&gt;::%End () const;   }
         @cell{ All iterator types }
         @cell{ Returns <i>true</i> if the iterator has reached the end position. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Traversal
    */
    bool End() const;                // have we reached the end?
    /**
     @starttable
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ bool &lt;TypeIter&gt;::%REnd () const;   }
         @cell{ All iterator types }
         @cell{ Returns <i>true</i> if the iterator has reached the beginning position. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Traversal
    */
    bool REnd() const;                // have we reached the beginning?

    protected:
    hdr_handle HD;
};
/** @} */

// ***************************************************************************** 
// RArrayOfBasicVarIter class - Read only data iterator class for ArrayOfBasicVar class.

/** @defgroup  ArrayOf_RIter Read-Only ArrayOf Iterators
@{
@ingroup ArrayOf_BasicVar
These iterators provide safe read-only access to the ArrayOf elements.
        
*/
/** @brief Read-only iterator for ArrayOf BasicVar */
    class RArrayOfBasicVarIter
    {
    public:
    /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter() */
    RArrayOfBasicVarIter();
    /** See @ref RWArrayOfBasicVarIter::RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &) */
    RArrayOfBasicVarIter(const RArrayOfBasicVarIter &);
    /**
    @anchor RArrayOfBasicVarIterConstrAoBVI "RWArrayOfBasicVarIter to Read-Only"
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ &lt;RTypeIter&gt;::&lt;Type&gt; (const &lt;RWTypeIter&gt;&amp; iter); }
         @cell{ All iterator types }
         @cell{ Instantiates a read-only iterator and initializes it from a read-write iterator of the same type. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Const
    */
    RArrayOfBasicVarIter(const RWArrayOfBasicVarIter &);
    /** See @ref RWArrayOfBasicVarIterDest */
    ~RArrayOfBasicVarIter();
                        // Traversal operators
    /** See @ref RWArrayOfBasicVarIterPlusPlus. The "R" version is for read-only access. */
    RArrayOfBasicVarIter &operator ++ ();
    /** See @ref RWArrayOfBasicVarIterPlusEq. The "R" version is for read-only access. */
    RArrayOfBasicVarIter &operator += (int);
    /** See @ref RWArrayOfBasicVarIterMinusMinus. The "R" version is for read-only access. */
    RArrayOfBasicVarIter &operator -- ();
    /** See @ref RWArrayOfBasicVarIterMinusEq. The "R" version is for read-only access. */
    RArrayOfBasicVarIter &operator -= (int);
                        // Comparison operators
    /** See @ref RWArrayOfBasicVarIterOperEqEq. The "R" version is for read-only access. */
    bool operator == (const RArrayOfBasicVarIter &) const;
    /** See @ref RWArrayOfBasicVarIterOperNotEq. The "R" version is for read-only access. */
    bool operator != (const RArrayOfBasicVarIter &) const;
                        // Assignment operators
    /** See @ref RWArrayOfBasicVarIterCopy. The "R" version is for read-only access. */
    RArrayOfBasicVarIter &operator = (const RArrayOfBasicVarIter &);    // copy another iterator
    /**
    @anchor RArrayOfBasicVarIterOperEqA0BVI
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ &lt;RTypeIter&gt &amp;::%operator =  (const &lt;RWTypeIter&gt;&amp;); }
         @cell{ All iterator types }
         @cell{ Copy a read-write iterator to 
                 a read-only iterator of the same type. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Const
    */
    RArrayOfBasicVarIter &operator = (const RWArrayOfBasicVarIter &);    // copy RW iterator
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ &lt;RTypeIter&gt &amp;::%operator =  (const &lt;RTypeIter&gt;&amp;); }
         @cell{ All iterator types }
         @cell{ Copy a read-only iterator to 
                 a read-only iterator of the same type. }
      @endrow
    @endtable

    @par See Also
    
    - @ref Type_Iter_Const
    */
    RArrayOfBasicVarIter &operator = (const ArrayOfBasicVar &);    // iterator for read / write
                        // Dref operator
    /** See @ref RWArrayOfBasicVarIterDeref. The "R" version is for read-only access. */
    const BasicVar operator * () const;            // access for read only
                        // Traversal
    /** See @ref RWArrayOfBasicVarIter::Begin() */
    void Begin();                    // start at beginning
    /** See @ref RWArrayOfBasicVarIter::RBegin() */
    void RBegin();                    // start at end
    /** See @ref RWArrayOfBasicVarIter::End() */
    bool End() const;                // have we reached the end?
    /** See @ref RWArrayOfBasicVarIter::REnd() */
    bool REnd() const;                // have we reached the beginning?

    protected:
    hdr_handle HD;
};
/** @} */

// ***************************************************************************** 
// ArrayOfBasicVar class

    /** @brief Class for ArrayOf BasicVar */
    class ArrayOfBasicVar : public BasicVar
    {
    public:
                        // Administration
    /** @defgroup ArrayOf_INSTANTIATION ArrayOf Instantiation and Initialization
    @{
    @anchor ArrayOfBasicVarConstr "ArrayOfBasicVar Default Constructor"
    @ingroup ArrayOf_BasicVar
    */
    /**

    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ &lt;ArrayOfType&gt;::&lt;ArrayOfType&gt; (int size = 0);   }
         @cell{ ArrayOfBasicVar }
         @cell{ Default and initialization constructor\, instantiates an ArrayOf variable of type BasicVar by size only. }
      @endrow
    @endtable

    */
    explicit ArrayOfBasicVar(int size = 0);            // default and initialization constructor, size only
    /**

    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ &lt;ArrayOfType&gt;::&lt;ArrayOfType&gt; (int size\, const BasicVar &val);   }
         @cell{ ArrayOfBasicVar }
         @cell{ Instantiates an ArrayOf variable of type BasicVar by size and default value. }
      @endrow
    @endtable

    */
    explicit ArrayOfBasicVar(int size, const BasicVar &val);    // initialization constructor, size and default
    /**
    @anchor ArrayOfBasicVarConstrMag "ArrayOfBasicVar Constructor, Initialized to MagicVar"
    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ &lt;ArrayOfType&gt;::&lt;ArrayOfType&gt; (const MagicVar &val);   }
         @cell{ ArrayOfBasicVar }
         @cell{ Instantiates an ArrayOf variable of type BasicVar\, initialize with MagicVar such as #UTL_VOID. }
      @endrow
    @endtable

    */
    explicit ArrayOfBasicVar(const MagicVar &);            // initialize with UTL_VOID, etc.
    /**

    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ explicit &lt;ArrayOfType&gt;::&lt;ArrayOfType&gt; (&lt;ArrayOfType&gt; &);   }
         @cell{ ArrayOfBasicVar }
         @cell{ ArrayOf non-const copy constructor. }
      @endrow
    @endtable

    */
    explicit ArrayOfBasicVar(ArrayOfBasicVar &);        // non const copy constructor
    /**
    @anchor ArrayOfBasicVarConstConstr "ArrayOfBasicVar const Constructor"
    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ &lt;ArrayOfType&gt;::&lt;ArrayOfType&gt; (const &lt;ArrayOfType&gt; &);   }
         @cell{ ArrayOfBasicVar }
         @cell{ ArrayOf const copy constructor. }
      @endrow
    @endtable

    */
    ArrayOfBasicVar(const ArrayOfBasicVar &);        // copy constructor
    /**
    @anchor ArrayOfBasicVarDestr ArrayOfBasicVar Destructor
    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ &lt;ArrayOfType&gt;::~&lt;ArrayOfType&gt; ();   }
         @cell{ ArrayOfBasicVar }
         @cell{ ArrayOf destructor. }
      @endrow
    @endtable

    */
    ~ArrayOfBasicVar();                    // destructor
    /** @} */
                        // Special operators
    /** @defgroup ArrayOf_INDEX ArrayOf Index Operators
    @{
    @ingroup ArrayOf_BasicVar
    */
    /**
    @anchor ArrayOfBasicVarOperBrack "Operator [] Element Access"
    @par ArrayOf Index Operators
    
      @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ &lt;Type&gt; &lt;ArrayOfType&gt;::%operator[] (int index); }
         @cell{ All ArrayOf arrays. }
         @cell{ Element access. Returns a read-write reference to a single ArrayOf element. }
      @endrow
    @endtable
    */
    BasicVar &operator [] (int);                // read or write a location
    /**
    @anchor ArrayOfBasicVarOperBrackR "Operator [] Read-Only Element Access"
    @par ArrayOf Index Operators
    
      @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ const &lt;Type&gt; &lt;ArrayOfType&gt;::%operator[] (int index) const; }
         @cell{ All ArrayOf arrays. }
         @cell{ Element access. Returns a read-only reference to a single ArrayOf element. }
      @endrow
    @endtable
    */
    const BasicVar operator [] (int) const;            // read a location
    /** @} */
                        // Conditional operators
    /** @defgroup ArrayOf_COND ArrayOf Conditional Operators & BIFs
    @{
    @ingroup ArrayOf_BasicVar
    */
      /**
    @par Conditional Operators
            
    @starttable 
      @startrow
         @header{ Operator }
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ == }
         @cell{ bool &lt;ArrayOfType&gt;::%operator== (const MagicVar &amp;) const; }
         @cell{ All ArrayOf types }
         @cell{ Logical equal with a built-in value such as #UTL_VOID.
                Returns <i>true</i> only if all values of all active sites satisfy the condition. }
      @endrow
    @endtable
    */
    bool operator == (const MagicVar &) const;        // compare for UTL_VOID, etc.
      /**
    @anchor ArrayOfBasicVarNotEqMag "ArrayOfBasicVar operator != (MagicVar)"
    @par Conditional Operators
            
    @starttable 
      @startrow
         @header{ Operator }
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ != }
         @cell{ bool &lt;ArrayOfType&gt;::%operator!= (const MagicVar &amp;) const; }
         @cell{ All ArrayOf types }
         @cell{ Logical not-equal with a built-in value such as #UTL_VOID.
                Returns <i>true</i> only if all values of all active sites satisfy the condition. }
      @endrow
    @endtable
    */
    bool operator != (const MagicVar &) const;        // compare for UTL_VOID, etc.
      /**
    @anchor ArrayOfBasicVarEqEqBV "ArrayOfBasicVar operator == (BasicVar)"
    @par Conditional Operators
            
    @starttable 
      @startrow
         @header{ Operator }
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ == }
         @cell{ bool &lt;ArrayOfBasicType&gt;::%operator== (const BasicVar &amp;) const; }
         @cell{ All ArrayOf types }
         @cell{ Logical equal with a value of the same type.
                Returns <i>true</i> only if all values of all active sites satisfy the condition. }
      @endrow
    @endtable
    */
    bool operator == (const BasicVar &) const;        // logical equal
      /**
    @anchor ArrayOfBasicVarEqEqAoBV "ArrayOfBasicVar operator == (ArrayOfBasicVar)"
    @par Conditional Operators
            
    @starttable 
      @startrow
         @header{ Operator }
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ == }
         @cell{ bool &lt;ArrayOfBasicType&gt;::%operator== (const ArrayOfBasicVar &amp;) const; }
         @cell{ All ArrayOf types }
         @cell{ Logical equal with an ArrayOf of the same type.
                Returns <i>true</i> only if all values of all active sites satisfy the condition. }
      @endrow
    @endtable
    */
    bool operator == (const ArrayOfBasicVar &) const;    // logical equal
      /**
    @anchor ArrayOfBasicVarNotEqBV "ArrayOfBasicVar operator != (BasicVar)"
    @par Conditional Operators
            
    @starttable 
      @startrow
         @header{ Operator }
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ != }
         @cell{ bool &lt;ArrayOfType&gt;::%operator!= (const BasicVar &amp;) const; }
         @cell{ All ArrayOf types }
         @cell{ Logical not-equal with a value of the same type.
                Returns <i>true</i> only if all values of all active sites satisfy the condition. }
      @endrow
    @endtable
    */
    bool operator != (const BasicVar &) const;        // logical not equal
      /**
    @anchor ArrayOfBasicVarNotEqAoBV "ArrayOfBasicVar operator != (ArrayOfBasicVar)"
    @par Conditional Operators
            
    @starttable 
      @startrow
         @header{ Operator }
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ != }
         @cell{ bool &lt;ArrayOfBasicType&gt;::%operator!= (const ArrayOfBasicVar &amp;) const; }
         @cell{ All ArrayOf types }
         @cell{ Logical not-equal with an ArrayOf of the same type.
                Returns <i>true</i> only if all values of all active sites satisfy the condition. }
      @endrow
    @endtable
    */
    bool operator != (const ArrayOfBasicVar &) const;    // logical not equal
    /** @} */
                        // Assignment operators
    /** @defgroup ArrayOf_INSTANTIATION ArrayOf Instantiation and Initialization
    @{
    @ingroup ArrayOf_BasicVar
    */
    /** See @ref BasicOperEqualMagic */
    ArrayOfBasicVar &operator = (const MagicVar &);        // assign to UTL_VOID, etc.
    /**
    @anchor ArrayOfBasicVarOperEqBV "ArrayOfBasicVar Assignment from BasicVar"
    @par Description
    
    Assignment from a single value of the same type.
    
    @par See Also
    
    - NonNumericTypes::Structured_Variable_Assignment_Operators() 
    
    */
    ArrayOfBasicVar &operator = (const BasicVar &);        // equal
    /**
    @anchor ArrayOfBasicVarOperEqAoBV "ArrayOfBasicVar Assignment from ArrayOfBasicVar"
    @par Description
    
    Const assignment from a value of the same type.
    
    @par See Also
    
    - NonNumericTypes::Structured_Variable_Assignment_Operators() 
    
    */
    ArrayOfBasicVar &operator = (const ArrayOfBasicVar &);    // equal
    /** @} */
    /** @defgroup ArrayOf_CONFIG ArrayOf Size and Configuration
    @{
    @ingroup ArrayOf_BasicVar
    */
                        // Services

                            // fix the type supported by this array. By default the type is
                            // set to SV_TYPE_NONE indicating that any typecan be used on any
                            // location of the array.
    /**
    @par Synopsis
    
    - SetFixedType(type);
    
    @par Description
            
    Fix the Type supported by this ArrayOf. By default the type is
    set to SV_TYPE::SV_TYPE_NONE indicating that any structured variable 
    Type can be used on any location of the ArrayOf.
    */
    void SetFixedType(SV_TYPE type);
                            // returns any fixed type definition of stored variables
    /** @deprecated Use GetArrayType() instead */

    /**
    @par Synopsis
    
    - SetFixedConfig(config);

    @par Description
    
    Fix the configuration supported by this ArrayOf. By default the configuration
    is set to SV_CONFIG::SV_CONFIG_NONE indicating that any configuration can be
    used on any location of the ArrayOf.
    */
    void SetFixedConfig(SV_CONFIG config);
                            // return any fixed configuration of stored variables
    /** @deprecated Use GetArrayConfig() instead */

                            // get a slice of the major dimension
    /**
    Slice
    
    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ &lt;ArrayOfType&gt; &lt;ArrayOfType&gt;::%Slice (int start\, int end);   }
         @cell{ All ArrayOf types }
         @cell{ Returns a reference to a subset of the ArrayOf. }
      @endrow
      @startrow
         @cell{ const &lt;ArrayOfType&gt; &lt;ArrayOfType&gt;::%Slice (int start\, int end) const ;   }
         @cell{ All ArrayOf types }
         @cell{ Returns a read-only reference to a subset of the ArrayOf. }
      @endrow
    @endtable

    @par Example

    @code
ArrayOfIntM Var1 (5);
Var1.Slice(2,3) = 2;
    @endcode

    */
    const ArrayOfBasicVar Slice(int start, int end) const;    // readable version
    /** See @ref Slice() */
    ArrayOfBasicVar Slice(int start, int end);        // read - write version
                            // get the size of the array
     /**
    @par Synopsis
    - GetSize()
    
    @starttable 
      @startrow
         @header{ Synopsis }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ int &lt;ArrayOfType&gt;::%GetSize () const;   }
         @cell{ All ArrayOf types }
         @cell{ Returns the total number of elements in the ArrayOf. }
      @endrow
    @endtable

    */
    int GetSize() const;
                            // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
      /**
      @par Synopsis
      
      - Resize(size, content = SV_CONTENT_KEEP);
      - Resize(size, val, content = SV_CONTENT_KEEP);
      
      @par Description
              
      Resize the ArrayOf, optionally initialize new elements.       
      Valid for all ArrayOf.

    @starttable 
      @startrow
         @header{ Argument }
         @header{ I/O }
         @header{ Applicable types }
         @header{ Description }
      @endrow
      @startrow
         @cell{ const Type &val }
         @cell{ I }
         @cell{ All ArrayOf types }
         @cell{ Any new array elements are initialized to this value of the same Type. }
      @endrow
      @startrow
         @cell{ const fund_type &val }
         @cell{ I }
         @cell{ All numeric ArrayOf types }
         @cell{ Any new array elements are initialized to this value of the fundamental type. }
      @endrow
      @startrow
         @cell{ #SV_CONTENT content = #SV_CONTENT_KEEP }
         @cell{ I }
         @cell{ All ArrayOf types }
         @cell{ The content argument is of type #SV_CONTENT. It determines whether 
                existing array elements are preserved when the array is resized.
                - #SV_CONTENT_KEEP - preserves the
                data\, but takes extra time to copy it. 
                - #SV_CONTENT_LOSE - loses the previous data. }
      @endrow
    @endtable 
      
        */
    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                            // resize or realloc, initialize with val on resie or
                            // initialize new cells with val on realloc.
    /** See @ref Resize() */
    void Resize(int size, const BasicVar &val, SV_CONTENT content = SV_CONTENT_KEEP);
                            // give array a different index origin than zero
    /** @} */
    /** @defgroup ArrayOf_ITER ArrayOf Iterators
    @{
    @ingroup ArrayOf_BasicVar
    These allow element by element access to the ArrayOf contents.
    */
                            // Get an instance of a data iterator for this array
      /** See @ref RWArrayOfBasicVarIter::Begin() */
        const RWArrayOfBasicVarIter Begin();            // read / write version
      /** See @ref RArrayOfBasicVarIter::Begin() */
        const RArrayOfBasicVarIter Begin() const;        // read only version
                                                        // Get an instance of a reverse iterator for this array
      /** See @ref RWArrayOfBasicVarIter::RBegin() */
        const RWArrayOfBasicVarIter RBegin();            // read / write version
      /** See @ref RArrayOfBasicVarIter::RBegin() */
        const RArrayOfBasicVarIter RBegin() const;        // read only version
    /** @} */

    /** @defgroup ArrayOf_COND ArrayOf Conditional Operators & BIFs
    @{
    @ingroup ArrayOf_BasicVar
    */
                            // returns true if value is equal in any element.
    /**
    @par Synopsis
    
    - bool ArrayOfBasicVar::AnyEqual(BasicVar &) const;
    
    @par Description
            
    Returns a single fundamental <i>true</i> if any value in any element
     or any site is equal to the input value.
    @par See Also 
            
    - NonNumericTypes::All_Site_Comparison_Routines().            
    
    */
    bool AnyEqual(const BasicVar &) const;
    /**
    @par Synopsis
    
    - bool ArrayOfBasicVar::AnyEqual(ArrayOfBasicVar &) const;
    
    @par Description
            
    Returns a single fundamental <i>true</i> if any value in any element
    or any site is equal to the corresponding element value in the input ArrayOf.
    @par See Also 
            
    - NonNumericTypes::All_Site_Comparison_Routines().            
    
    */
    bool AnyEqual(const ArrayOfBasicVar &) const;
                            // returns true if value is not equal in any element.
    /**
    @par Synopsis
    
    - bool ArrayOfBasicVar::AllNotEqual(BasicVar &) const;
    
    @par Description
            
    Returns a single fundamental <i>false</i> if any value in any element
     or any site is equal to the input value.
    @par See Also 
            
    - NonNumericTypes::All_Site_Comparison_Routines().            
    
    */
    bool AllNotEqual(const BasicVar &) const;
    /**
    @par Synopsis
    
    - bool ArrayOfBasicVar::AllNotEqual(ArrayOfBasicVar &) const;
    
    @par Description
            
    Returns a single fundamental <i>false</i> if any value in any element
    or any site is equal to the corresponding element value in the input ArrayOf.
    @par See Also 
            
    - NonNumericTypes::All_Site_Comparison_Routines().            
    
    */
    bool AllNotEqual(const ArrayOfBasicVar &) const;
                            // returns array of bool representing the test 
                            // for equal per index
    /**
    @par Synopsis
    
    - const BoolS1D 	ArrayOfType::Equal (const Type &) const;    
    - const BoolS1D 	ArrayOfType::Equal (const ArrayOfType &) const;
    - const BoolS1D 	ArrayOfType::NotEqual (const Type &) const;
    - const BoolS1D 	ArrayOfType::NotEqual (const ArrayOfType &) const;
    
    @par Description

    When comparing ArrayOf types, the comparison walks through the ArrayOf list
    and compares. The comparison output is an array of BoolS1D that has the same
    number of elements as the ArrayOf. Each BoolS in the output array is the
    comparison for the corresponding ArrayOf element. In one case, the comparison
    (Equal or NotEqual) is between the ArrayOf element and a single instance of the
    corresponding Type. In the other case, the comparison is element-by-element
    between two ArrayOf of the same Type.

    */
    const BoolS1D Equal(const BasicVar &) const;
    /** See @ref Equal() */
    const BoolS1D Equal(const ArrayOfBasicVar &) const;
                            // returns array of bool representing the test 
                            // for not equal per index
    /** See @ref Equal() */
    const BoolS1D NotEqual(const BasicVar &) const;
    /** See @ref Equal() */
    const BoolS1D NotEqual(const ArrayOfBasicVar &) const;
    /** @} */

    friend class RWArrayOfBasicVarIter;
    friend class RArrayOfBasicVarIter;
protected:
    explicit ArrayOfBasicVar(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} ArrayOf_BasicVar */

/** @brief Struct used for @ref UTL_VOID_VALUE */
struct UTL_VOID_VALUE_TYPE
{
    UTL_VOID_VALUE_TYPE();

    operator int () const;
    operator double () const;
    operator unsigned () const;

    bool operator==(const BasicVar & ot) const;

    bool operator==(const int & ot) const;
    bool operator==(const double & ot) const;
    bool operator==(const unsigned & ot) const;

    template<class T> bool operator!=(const T & ot) const { return !operator==(ot); }
};

template<class T> bool operator==(const T & lh, const UTL_VOID_VALUE_TYPE & rh) { return rh.operator==(lh); }
template<class T> bool operator!=(const T & lh, const UTL_VOID_VALUE_TYPE & rh) { return rh.operator!=(lh); }

std::ostream & operator<<(std::ostream & st, const UTL_VOID_VALUE_TYPE &);

} // namespace UTL 

