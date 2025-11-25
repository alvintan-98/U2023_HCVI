/*
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily - Contractor
// Module: ArrayId.hxx
// Created: Sep 08, 1997
// Description:
//
   History:
   
    3/15/04   rrvt  Modified the argument containing an ExprType pointer in the 
                    "ReturnType" functions to be a token_type pointer and moved these
                    functions to the expression directory.
*/

#ifndef ARRAYID_HXX
#define ARRAYID_HXX

#include <tr_typedefs.h>
#include <Multisite.hxx>
#include <utility>

// Prevent need for <expr_func.hxx>, as this would then be needed by
// customers to compile Methods.
#ifndef EXPR_FUNC_ARGS
#define EXPR_FUNC_ARGS int, ExprValueType **
#endif

// This has the typedefs for ev_ArrayFloat and ev_ArrayInt
#include <ArrayTypes.hxx>

#include <mtplib/expr_fundemental_type.hxx>

#include <array_typedefs.hxx>

class ev_DataArray;
class evc_ArrayId;

class Expr;
class ExprValueType;
class ExprType;

class ev_ArrayId {

  public:
  enum DataType { NO_DATA_TYPE, FLOAT_DATA, INT_DATA, UNSIGNED_DATA };

    boolean IsValid() const { return (boolean)(idNumber != -1); };

#ifdef TPA
    ev_ArrayId () : idNumber (InvalidId()) { };
    ~ev_ArrayId () { };
#else
    ~ev_ArrayId() { if (idNumber != -1)  Deallocate(TRUE); };

    // ev_ArrayIds in ExprValueType and RpnNode don't make the
    // data when constructed because of some static instances
    // that get made before shared memory exists
    ev_ArrayId(boolean makeData = TRUE,
               boolean enableMultiSite = FALSE) : idNumber(InvalidId())
       { if (makeData) MakeData(enableMultiSite); };
#endif
    
    ev_ArrayId(const ev_ArrayId &);
    ev_ArrayId& operator=(const ev_ArrayId&);
    
    // Copy the attributes of another Array ID without copying the data
    void CopyAttrs(const ev_ArrayId&);

    // Copy the attributes and data of another Array ID
    void DeepCopy(const ev_ArrayId&);

    // These functions call the conversion function provided to convert each data
    // value in the array. The first uses its internal data for both the input
    // to the conversion function as well as to hold the converted output.
    // The second version also uses its internal data for the input to the
    // conversion function but creates a new array to hold the output - the id of
    // the output array is returned.
    boolean ConvertDataInPlace(ArrayValueConversionFn);
    ev_ArrayId ConvertData(ArrayValueConversionFn) const;
    
    boolean operator==(const ev_ArrayId&) const;
    boolean operator!=(const ev_ArrayId &id) const
    {
        if (*this == id)
            return FALSE;
        else
            return TRUE;
    };

    int GetNumPoints() const;
    int GetNumPoints (int dimension) const;
    int GetTotalNumPoints () const;
    int GetNumDimensions() const;
    ev_ArrayCoordinate GetMaxCoord() const;
    
    ev_ArrayFloat GetMin(ev_SiteNumber sn = 1) const;
    ev_ArrayFloat GetMax(ev_SiteNumber sn = 1) const;
    double GetMinDouble(ev_SiteNumber sn = 1) const;
    double GetMaxDouble(ev_SiteNumber sn = 1) const;
    std::pair<std::vector<size_t>, double> GetMinIndexValue(ev_SiteNumber sn = 1) const;
    std::pair<std::vector<size_t>, double> GetMaxIndexValue(ev_SiteNumber sn = 1) const;
    const ExprType &GetDataType() const;
    const ExprType &GetIndexType() const;
    const ExprType &GetIndexType (int dimension) const;
    const ExprValueType &GetIndexStep (int dimension) const;
    const ExprValueType &GetIndexOffset() const;
    const ExprValueType &GetIndexOffset (int dimension) const;
    ev_ArrayFloat GetReferenceValue(ev_SiteNumber sn) const;
    ev_ArrayFloat GetReferenceValue(const ev_ArrayCoordinate&, ev_SiteNumber sn) const;
    ev_ArrayFloat GetReferenceValue(ev_ArrayFloat defaultRef, ev_SiteNumber sn) const;
    ev_ArrayFloat GetReferenceValue(ev_ArrayFloat defaultRef,
				    const ev_ArrayCoordinate&, ev_SiteNumber sn) const;

    // This function can be used to set the number of dimensions -- see also the
    // ev_ArrayCoordinate version of SetNumPoints below.
    boolean SetNumDimensions(int);

    // This is the preferred method for setting the number of dimensions and the
    // size of each dimension at the same time.
    // Note that this function arg is the max coordinate, hence the size of each
    // dimension will be set to 1 more than each respective max coord.
    // This function will increase/decrease the number of dimensions appropriately
    // to match the max coordinate, hence it is not necessary to call both this
    // function and the SetNumDimensions function.
    boolean SetNumPoints (const ev_ArrayCoordinate& maxCoord);
  
    // This function should only be used if the array has only 1 dimension
    // otherwise it will result in a no-op.
    boolean SetNumPoints(int);


    // In multi-valued, 1-dimensional arrays only, allow different sizes across the sites
    int GetNumPointsInSite (ev_SiteNumber sn) const;
    bool SetNumPointsInSite (int, ev_SiteNumber sn);
  
    void SetMin(ev_ArrayFloat, ev_SiteNumber sn = ev_AllSites);
    void SetMax(ev_ArrayFloat, ev_SiteNumber sn = ev_AllSites);
    boolean SetDataType(const char *str);
    boolean SetDataType(const ExprType&);
    boolean SetIndexType (const char *str, int dimension);
    boolean SetIndexType(const ExprType&);
    boolean SetIndexType (const ExprType&, int dimension);
    void SetIndexStep(ev_ArrayFloat val);
    void SetIndexStep(ev_ArrayFloat val, int dimension);
    void SetIndexOffset(ev_ArrayFloat val);
    void SetIndexOffset(ev_ArrayFloat val, int dimension);
    void SetReferenceValue(ev_ArrayFloat val, ev_SiteNumber sn = ev_AllSites);
    void SetReferenceValue(ev_ArrayFloat val, const ev_ArrayCoordinate&, 
			   ev_SiteNumber sn = ev_AllSites);
    void SetMultiSiteFlag(boolean);
    boolean MultiSiteEnabled() const;

    void SetLoaded();
    void ResetLoaded();
    boolean IsLoaded() const;
    void SetIntForFloat();
    boolean HasIntegerData() const;
    boolean HasAnyIntegerData() const;  // true for both signed and unsigned int
    DataType GetPrimitiveDataType() const;

    ev_ArrayFloat* GetFloatArray(ev_SiteNumber sn = 1);
    ev_ArrayFloat *GetFloatArray (const ev_ArrayCoordinate&, ev_SiteNumber sn = 1);
    const ev_ArrayFloat* GetFloatArray(ev_SiteNumber sn = 1) const;
    const ev_ArrayFloat *GetFloatArray (const ev_ArrayCoordinate&,
                                        ev_SiteNumber sn = 1) const;
    const ev_ArrayFloat* GetConstFloatArray(ev_SiteNumber sn = 1) const;
    ev_ArrayInt* GetIntArray(ev_SiteNumber sn = 1);
    ev_ArrayInt *GetIntArray (const ev_ArrayCoordinate&, ev_SiteNumber sn = 1);
    const ev_ArrayInt* GetIntArray(ev_SiteNumber sn = 1) const;
    const ev_ArrayInt *GetIntArray (const ev_ArrayCoordinate&, 
                                    ev_SiteNumber sn = 1) const;
    const ev_ArrayInt* GetConstIntArray(ev_SiteNumber sn = 1) const;
    ev_ArrayUnsigned* GetUnsignedArray(ev_SiteNumber sn = 1);
    ev_ArrayUnsigned *GetUnsignedArray (const ev_ArrayCoordinate&, ev_SiteNumber sn = 1);
    const ev_ArrayUnsigned* GetUnsignedArray(ev_SiteNumber sn = 1) const;
    const ev_ArrayUnsigned *GetUnsignedArray (const ev_ArrayCoordinate&, 
                                              ev_SiteNumber sn = 1) const;
    // NOTE: intentionally not adding the GetConstUnsignedArray versions
    // The only code that needs these const versions is legacy user code and unsigned
    // arrays are not going to be supported in legacy code. That is also why I am not
    // adding any unsigned api to evc_ArrayId.

    ev_ArrayFloat GetFloatValue(int index, ev_SiteNumber sn = 1) const;
    ev_ArrayFloat GetFloatValue(const ev_ArrayCoordinate&, ev_SiteNumber sn = 1) const;
    ev_ArrayInt GetIntValue(int index, ev_SiteNumber sn = 1) const;
    ev_ArrayInt GetIntValue(const ev_ArrayCoordinate&, ev_SiteNumber sn = 1) const;

    // This API is different because there is no reasonable TR_NO_UNSIGNED and the
    // caller needs a reliable way to know if the value is good
    bool GetUnsignedValue(ev_ArrayUnsigned &val, int index, ev_SiteNumber sn = 1) const;
    bool GetUnsignedValue(ev_ArrayUnsigned &val, const ev_ArrayCoordinate&,
                          ev_SiteNumber sn = 1) const;

    // Note: These functions convert the arg to int/float respectively to
    // match actual data. SetFloatValue will also do inverse IntForFloat conversion.
    boolean SetFloatValue(ev_ArrayFloat val, const ev_ArrayCoordinate&,
                          ev_SiteNumber sn = 1);
    boolean SetIntValue(ev_ArrayInt val, const ev_ArrayCoordinate&,
                        ev_SiteNumber sn = 1);
    bool SetUnsignedValue(ev_ArrayUnsigned val, int index, ev_SiteNumber sn = 1);
    bool SetUnsignedValue(ev_ArrayUnsigned val, const ev_ArrayCoordinate&,
                          ev_SiteNumber sn = 1);
    int GetIndex(ev_ArrayFloat indexValue, int dimension) const;
    ExprValueType GetIndexValue(int index, int dimension) const;

    // Access members to the DataArray creatingExpression member
#if !defined(PHASE_TPA)
    void SetCreatingExpression (const ExprPtr&);
#endif //#if !(defined(PHASE_TPA)

    const Expr* GetCreatingExpression () const;


    // Does initial allocation if we're in the invalid state.
    // If we already have data allocated, then deallocates first and
    // allocates a new data array for this id.
    void Allocate(boolean enableMultiSite = FALSE);

    // Decrements usage and sets id to the invalid state
    void Deallocate(boolean fromDestructor = FALSE);

    // Copy data of input array into myself.
    // Returns and invalid array id if there was an error. Otherwise, returns self.
    ev_ArrayId CopyData(const ev_ArrayId&, ev_SiteNumber sn = ev_AllSites);

    double GetDisplayValue (const ev_ArrayCoordinate&, ev_SiteNumber sn =1) const;
    double GetIndexDisplayValue(int index, int dimension) const;
    void DebugDump(FILE *fp = stdout, int indent = 0) const;

    void Test();  // for ART tests

    static ev_ArrayId* Translate(evc_ArrayId&);
    
    static void MemoryStats(boolean fullInfo = TRUE, FILE *fp = stdout);

    // For shmem to call, id = -1 means dump all valid ids
    static boolean DebugDumpData(int id = -1, FILE *fp = stdout, int indent = 0);
    static boolean DebugDumpStats(int id = -1, FILE *fp = stdout, int indent = 0);

  private:
    int idNumber;
    
    ev_DataArray* MakeData(boolean);
    ev_DataArray* LookupData();

    const ev_DataArray* GetDataArray() const;
    ev_DataArray* GetDataArray();
    
    int IncrementUsageCount();
    int DecrementUsageCount();

    static int InvalidId() { return -1; };

    // This struct is an element in the Expr rpn list. The expression's rpn list
    // is alloc'd as a block in shared memory and then initialized by doing a
    // memcpy from the parsed static rpn list. That means that the constructor
    // for the RpnNode's ev_ArrayId does not get called and it will subsequently
    // need to call IncrementUsageCount. Since I want to limit access to this
    // function I made RpnNode a friend.
    friend class RpnNode;

    // this class needs special privileges to keep expression evaluation fast
    friend class expression_stack;

    // These are Array expression functions in DataArray.cxx that I want to have 
    // access to the private logical_operate methods below.
    friend ExprValueType EVA_ArrBitAnd1( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_ArrBitAnd2( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_ArrBitAnd3( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_ArrBitOr1( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_ArrBitOr2( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_ArrBitOr3( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_ArrBitXor1( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_ArrBitXor2( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_ArrBitXor3( EXPR_FUNC_ARGS );

    // These friends need access to DataArray so they can use the new iterator
    friend ExprValueType EVA_MakeArr1( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_MakeArr2( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_MakeArr3( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_MakeArr5( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_ConcatArr( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_RampArr1 ( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_CopyArr( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_RampBitsArr1( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_RampBitsArr2( EXPR_FUNC_ARGS ); 
    friend ExprValueType EVA_SpreadArr( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_SineArr1 ( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_SineArr2 ( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_SineArr3 ( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_SineArr4 ( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_SineSweep ( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_CosSweep ( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_SumElements( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_RangeElements( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_MeanElements( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_MaxElements( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_AbsMaxElements( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_MinElements( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_AbsMinElements( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_IndexMinElements( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_IndexMaxElements( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_OnesCompArr( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_TwosCompArr( EXPR_FUNC_ARGS );
    friend ExprValueType EVA_ArrBit ( EXPR_FUNC_ARGS );
    friend ExprValueType SiteValAlgArray1 ( EXPR_FUNC_ARGS );
    friend ExprValueType SiteValAlgArray2 ( EXPR_FUNC_ARGS );


    // These functions don't do any type checking and are intended to be called
    // only by Expr::evaluate.  I tried to do this:
    //          class Expr;
    //          friend void Expr::Evaluate(ev_SiteNumber, boolean) const;
    // or equivalently (to match types that show up in error message)
    //          friend void Expr::Evaluate(int, ev_boolean) const;
    // The above friend declarations (with Expr forward ref) compiles, but the
    // calls to the functions below from Expr::Evaluate don't compile (says it
    // can't access private members). 
    // I don't really want to make all of the Expr class a friend, but until the
    // preferred friend above works, it is my only option.
    friend class Expr;
    friend ExprValueType GetElem ( EXPR_FUNC_ARGS );
    

    // This is to get around the mess that not constructing the ExprValueTypes
    // in the TransAndValue array makes.  ExprValueType::internal_Initialize()
    // should be the only one to use this.
    friend class ExprValueType;


    ev_ArrayId operate(const ev_ArrayId&, const ev_ArrayId&,
                       EvArrayIdOperationType, ev_SiteNumber);
    ev_ArrayId operate(const ev_ArrayId&, double,
                       EvArrayIdOperationType, ev_SiteNumber);
    ev_ArrayId operate(double, const ev_ArrayId&, 
                       EvArrayIdOperationType, ev_SiteNumber);
    ev_ArrayId logical_operate(const ev_ArrayId&, const ev_ArrayId&,
                               EvArrayIdOperationType, ev_SiteNumber);
    ev_ArrayId logical_operate(const ev_ArrayId&, ev_ArrayInt,
                               EvArrayIdOperationType, ev_SiteNumber);
    ev_ArrayId subrange(const ev_ArrayId&, const ev_ArrayCoordinate&,
                        const ev_ArrayCoordinate&, ev_SiteNumber);
    ev_ArrayId subarray(const ev_ArrayId&, const ev_ArrayCoordinate&, ev_SiteNumber);
    ev_ArrayId subarray(const ev_ArrayId&, const ev_ArrayCoordinate&,
			const ev_ArrayCoordinate&, ev_SiteNumber);
    ev_ArrayId indexValues(const ev_ArrayId&, int);

    void AddDependentExpression(Expr*);
    void RemoveDependentExpression(Expr*);
};

#endif

