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





// Defines the initialization of Global Structured Variables
enum GLOBAL_VAR_INIT {
    INIT_ON_CREATION,			// initialize the variable only once
    INIT_ON_LOAD,				// re-initialize the variable with the specified value when constructed with INIT_ON_LOAD
    INIT_ON_START				// re-initialize the variable on each program start
};
    
// ***************************************************************************** 
// BasicVar class
// The BasicVar class is the base class for all structured variables.

    class BasicVar
    {
    public:
                    // Administration


    BasicVar(SV_TYPE type = SV_TYPE_NONE);
    BasicVar(const BasicVar &);

    ~BasicVar();
                    // operators

    BasicVar &operator = (const BasicVar &);

    BasicVar &operator = (const MagicVar &);


    bool operator == (const MagicVar &) const;

    bool operator != (const MagicVar &) const;

    bool operator == (const BasicVar &) const;

    bool operator != (const BasicVar &) const;

                    // General Services, valid on all variable types


    bool Valid() const;            // is the variable defined and valid?


    SV_TYPE GetType() const;        // what is the defined type of the variable?

    SV_CONFIG GetConfig() const;        // what is the configuration of the variable?

        SV_CONFIG GetDataConfig() const;        // what is the defined type of the data?

        SV_TYPE GetArrayType() const;                                  // what is the defined type if the BasicVar is an ArrayOf variable

        SV_CONFIG GetArrayConfig() const;                              // what is the defined config if the BasicVar is an ArrayOf variable


        bool CreatedAsBasicVar() const;



    const StringS GetText() const;        // get a string representing variable values

    void Print() const;            // print value to cout

                    // BasicVar variable type specific services


    void Clear();                // remove type, config, and all data, reset to empty.


    void LockType();            // Will lock the type to it's present setting until unlocked

     bool UnlockType();            // Will unlock the type if variable is BasicVar. Returns true
                        // if unlock was valid.

    bool GetTypeLock() const;        // Is the type locked? Can be the result of the lock flag
                        // or that the variable was not created as a BasicVar.


    void OptimizeForLoadedSites();        // Identify this variable to be optimized for LoadedSites
                        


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


std::ostream &operator << (std::ostream &, const BasicVar &);

// ***************************************************************************** 
// RWArrayOfBasicVarIter class - Read / Write data iterator class for ArrayOfBasicVar class.




    class RWArrayOfBasicVarIter
    {
    public:

    RWArrayOfBasicVarIter();

    RWArrayOfBasicVarIter(const RWArrayOfBasicVarIter &);

    ~RWArrayOfBasicVarIter();
                        // Traversal operators

    RWArrayOfBasicVarIter &operator ++ ();

    RWArrayOfBasicVarIter &operator += (int);

    RWArrayOfBasicVarIter &operator -- ();

    RWArrayOfBasicVarIter &operator -= (int);
                        // Comparison operators

    bool operator == (const RWArrayOfBasicVarIter &) const;

    bool operator != (const RWArrayOfBasicVarIter &) const;
                        // Assignment operators

    RWArrayOfBasicVarIter &operator = (const RWArrayOfBasicVarIter &);    // copy another iterator

    RWArrayOfBasicVarIter &operator = (ArrayOfBasicVar &);            // iterator for read / write
                        // Dref operator

    BasicVar &operator * ();            // access for read / write

    const BasicVar operator * () const;        // access for read only
                        // Traversal

    void Begin();                    // start at beginning

    void RBegin();                    // start at end

    bool End() const;                // have we reached the end?

    bool REnd() const;                // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// RArrayOfBasicVarIter class - Read only data iterator class for ArrayOfBasicVar class.


    class RArrayOfBasicVarIter
    {
    public:
    RArrayOfBasicVarIter();
    RArrayOfBasicVarIter(const RArrayOfBasicVarIter &);

    RArrayOfBasicVarIter(const RWArrayOfBasicVarIter &);
    ~RArrayOfBasicVarIter();
                        // Traversal operators
    RArrayOfBasicVarIter &operator ++ ();
    RArrayOfBasicVarIter &operator += (int);
    RArrayOfBasicVarIter &operator -- ();
    RArrayOfBasicVarIter &operator -= (int);
                        // Comparison operators
    bool operator == (const RArrayOfBasicVarIter &) const;
    bool operator != (const RArrayOfBasicVarIter &) const;
                        // Assignment operators
    RArrayOfBasicVarIter &operator = (const RArrayOfBasicVarIter &);    // copy another iterator

    RArrayOfBasicVarIter &operator = (const RWArrayOfBasicVarIter &);    // copy RW iterator

    RArrayOfBasicVarIter &operator = (const ArrayOfBasicVar &);    // iterator for read / write
                        // Dref operator
    const BasicVar operator * () const;            // access for read only
                        // Traversal
    void Begin();                    // start at beginning
    void RBegin();                    // start at end
    bool End() const;                // have we reached the end?
    bool REnd() const;                // have we reached the beginning?

    protected:
    hdr_handle HD;
};

// ***************************************************************************** 
// ArrayOfBasicVar class

    class ArrayOfBasicVar : public BasicVar
    {
    public:
                        // Administration


    explicit ArrayOfBasicVar(int size = 0);            // default and initialization constructor, size only

    explicit ArrayOfBasicVar(int size, const BasicVar &val);    // initialization constructor, size and default

    explicit ArrayOfBasicVar(const MagicVar &);            // initialize with UTL_VOID, etc.

    explicit ArrayOfBasicVar(ArrayOfBasicVar &);        // non const copy constructor

    ArrayOfBasicVar(const ArrayOfBasicVar &);        // copy constructor

    ~ArrayOfBasicVar();                    // destructor
                        // Special operators


    BasicVar &operator [] (int);                // read or write a location

    const BasicVar operator [] (int) const;            // read a location
                        // Conditional operators


    bool operator == (const MagicVar &) const;        // compare for UTL_VOID, etc.

    bool operator != (const MagicVar &) const;        // compare for UTL_VOID, etc.

    bool operator == (const BasicVar &) const;        // logical equal

    bool operator == (const ArrayOfBasicVar &) const;    // logical equal

    bool operator != (const BasicVar &) const;        // logical not equal

    bool operator != (const ArrayOfBasicVar &) const;    // logical not equal
                        // Assignment operators

    ArrayOfBasicVar &operator = (const MagicVar &);        // assign to UTL_VOID, etc.

    ArrayOfBasicVar &operator = (const BasicVar &);        // equal

    ArrayOfBasicVar &operator = (const ArrayOfBasicVar &);    // equal

                        // Services

                            // fix the type supported by this array. By default the type is
                            // set to SV_TYPE_NONE indicating that any typecan be used on any
                            // location of the array.

    void SetFixedType(SV_TYPE type);
                            // returns any fixed type definition of stored variables


    void SetFixedConfig(SV_CONFIG config);
                            // return any fixed configuration of stored variables

                            // get a slice of the major dimension

    const ArrayOfBasicVar Slice(int start, int end) const;    // readable version
    ArrayOfBasicVar Slice(int start, int end);        // read - write version
                            // get the size of the array

    int GetSize() const;
                            // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)

    void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                            // resize or realloc, initialize with val on resie or
                            // initialize new cells with val on realloc.
    void Resize(int size, const BasicVar &val, SV_CONTENT content = SV_CONTENT_KEEP);
                            // give array a different index origin than zero

                            // Get an instance of a data iterator for this array
        const RWArrayOfBasicVarIter Begin();            // read / write version
        const RArrayOfBasicVarIter Begin() const;        // read only version
                                                        // Get an instance of a reverse iterator for this array
        const RWArrayOfBasicVarIter RBegin();            // read / write version
        const RArrayOfBasicVarIter RBegin() const;        // read only version


                            // returns true if value is equal in any element.

    bool AnyEqual(const BasicVar &) const;

    bool AnyEqual(const ArrayOfBasicVar &) const;
                            // returns true if value is not equal in any element.

    bool AllNotEqual(const BasicVar &) const;

    bool AllNotEqual(const ArrayOfBasicVar &) const;
                            // returns array of bool representing the test 
                            // for equal per index

    const BoolS1D Equal(const BasicVar &) const;
    const BoolS1D Equal(const ArrayOfBasicVar &) const;
                            // returns array of bool representing the test 
                            // for not equal per index
    const BoolS1D NotEqual(const BasicVar &) const;
    const BoolS1D NotEqual(const ArrayOfBasicVar &) const;

    friend class RWArrayOfBasicVarIter;
    friend class RArrayOfBasicVarIter;
protected:
    explicit ArrayOfBasicVar(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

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

