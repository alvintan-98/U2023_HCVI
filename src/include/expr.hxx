#pragma once

// Copyright (C) Trillium A Division of LTX 1995 ALL RIGHTS RESERVED
//
// Author: Don V. Organ
// Module: expr.hxx
// Created: May 19, 1989
// Description:
// 	This class implements the expression processing for the enVision. It
// 	contains methods for creating a new expression from an ASCII
// 	string representation, for parsing this into an internal form,
// 	and for evaluating this internal form.
//
// History:
// 
// 3/11/04  rrvt  Added a "token_type*" argument to several functions so that errors may
//                be reported with a better message.
//                  
//                Removed all the AddError member functions.  Error reporting is not done
//                through an expression object, but rather through a set of functions in
//                the expr_error module.
//                  
//                Deleted the function "ev_ExprVary" as it is not used.
//                  
//                Added the EvalGlobal class that allows two global flags to be managed
//                by Evaluate and allows everyone to see the latest state of the flags.
//                One of the flags allows error messages to produce a better message.  
//                The other flag allows any function called by Evaluate to abort the 
//                evaluation (at least set the flag so that the next test of it will 
//                perform the abort).  The class allows a simple declaration of a single
//                EvalGlobal object in the Evaluation function to save and restore the
//                global value since the Evaluate function is recursive.
// 05-05-05  JT   Add site to InstantExpr so we can pass in the active site
//                ERT#99815 Print() function only print site 1
//


#include <string>
#include <vector>
#include <math.h>
#include <sm_chrptr.hxx>
#include <tr_typedefs.h>
#include <primitives.h>
#include <BaseSharedObject.hxx>
#include <PatternLabels.hxx>
#include <Shmptr.hxx>
#include <SharedString.hxx>
#include <Multisite.hxx>
#include <ArrayId.hxx>
#include <mtplib/expr_fundemental_type.hxx>
#include <mtplib/ev_ExprDisplayMode.hxx>

#include <ExprDisplayFormat.hxx>
#include <string_typedefs.hxx>
#include <array_typedefs.hxx>
#include <UTL_InheritanceMgr.h>

namespace stgcore {
    enum class Privacy;
}

class ev_multi_float;
//class ev_multi_int32; -now typedefed to ev_multi_int32
class ev_multi_int32;  
class ev_multi_boolean;
class ev_multi_str;
class EVO_Status;
class EV_Pgid;

#define EV_INDENT_STEP 4

inline boolean
ev_IsInteger(double val)
// See if val is a whole number by coercing to an integer (which will lose the
// fractional part) then compare that result with original value (do the
// comparison as a double).
{
   return boolean (val == double (int (val)));
}

inline boolean
ev_IsUnsigned(double val)
{
   return boolean (val == double (unsigned (val)));
}

// return true if system defined units and also return the scale value if scale is not null
// defined in get_eng_value.cxx
bool isSystemDefinedUnit(const char *units, double *scale = 0);

class EVO_Parameter;
// forward declaration. Needed for friend declaration in class Expr

inline TransCounter64 ev_ExprGetTransactionCount()       { return tr_sp->ExprTransactionCount; };
inline TransCounter64 ev_ExprAssignTransactionCount()    { return tr_sp->ExprTransactionCount++; };
inline TransCounter64 ev_SystemAssignTransactionCount()  { return tr_sp->ExprTransactionCount++; };


//
//			the ExprId class
//
// 	Used by BaseSymbol's in their local symbol tables
// 	(ExprTable) to refer to a particular expression.
// 	Is defined here for logistical reasons - the Expr class
// 	constains one of these as a member.
//

class EVO_PinGroupExpr;

class ExprId
// This class is intended to be used as an index in the ExprTableDataPtrArray
// class Each expression has a unique (object,ExprId) pair.
{
  public:
   ExprId ();
   ExprId (int id);
   ExprId (const ExprId & p_id);
   ExprId (EVO_PinGroupExpr * expr);

   ExprId & operator = (const ExprId & id);
   operator int () const;
   boolean IsValid () const;
   boolean operator == (const ExprId & id) const;
   boolean operator != (const ExprId & id) const;
  private:
   int Id;
};

//
//			the ExprType class
//
//	used in Expr handling the types of expressions.
//	This class is intended for use within the Expr class and is
//	probably not useful elsewhere.
//

inline boolean
ValidFundementalType(ExprFundementalType tt)
{
   return boolean((tt >= EXPR_REAL) && (tt <= EXPR_ANY));
}

// This function attempts to identify those expression types that are
// only fully determined via a unit string, i.e. the fundemental type alone
// is not sufficient. Callers can use this to determine if the unit string
// they have should be used to set up their ExprType. In some contexts, the
// caller may wish to exclude EXPR_ANY_REAL.
const boolean ExcludeExprAnyReal = TRUE;
inline boolean FundementalTypeHasUnits(ExprFundementalType tt,
                                       boolean excludeAnyReal = FALSE)
{
   return boolean((tt == EXPR_ANY_REAL  && !excludeAnyReal) ||
                  tt == EXPR_REAL  ||  tt == EXPR_RATIO  ||
                  tt == EXPR_FS_RATIO  ||  tt == EXPR_EXP_RATIO ||
                  tt == EXPR_DB  || tt == EXPR_DB_UNKNOWN_REFERENCE ||
                  tt == EXPR_ENUM  ||  tt == EXPR_ARRAY);
}

const char* FundementalTypeName(ExprFundementalType, bool getCommonName = false);


const int MAX_NO_OF_EXPONENTS = 29; /* Required for the internal tables. */
const int MAX_NO_OF_UNITS = 50;

#define EVe_EXPR_PARSE_FAILED		1
#define EVe_EXPR_PARSE_FAIL_QUEUED	2


enum ValueDisplayType
// The different formats in which a value can be displayed.
{
   ENGINEERING = 200,
   // For EXPR_REALs (and EXPR_ANY_REAL) only
   EXPONENTIAL,
   // For EXPR_REALs only: %e of printf
   FLOATING,
   // For EXPR_REALs only: %f of printf
   G_FORMAT,
   // For EXPR_REALs only: %g of printf
   NATURAL_FORMAT,
   // Whatever is appropriate for the type
   USER_FORMAT
   // Print value as per user configurable format
};



//
// Wrappers for value conversion functions
// Added primarily for use from test methods but also handy for anyone
// who needs to do these conversions.
//
typedef double (*ExprValueConversionFn)(double);
double VoltsToDbv(double val);
double DbvToVolts(double val);
double VoltsToDbmv(double val);
double DbmvToVolts(double val);
double VoltsToDbuv(double val);
double DbuvToVolts(double val);
double WattsToDbm(double val);
double DbmToWatts(double val);
double RadiansToDegrees(double val);
double DegreesToRadians(double val);


class ExprTypeConverter;
// -----------------------------------------------------------------
// This class specializes template API
// Use template for pointer type instead of shmptr
//
// Note for SHMP_REPLACEMENT:
// This wrapper specializes the copy ctor and op=, so it cannot be a
// simple replacement with the corresponding template. Deriving it
// from the template is the best I can do for now.
// -----------------------------------------------------------------
class ExprTypeConverterPtr : public ExprTypeConverterSimplePtr
{
  public:

    ExprTypeConverterPtr() : ExprTypeConverterSimplePtr()  {}

    // These do a deep copy!!
    ExprTypeConverterPtr(const ExprTypeConverterPtr &p);
    void operator=(const ExprTypeConverterPtr &s);

    // This is NOT a deep copy - it just assigns the pointer!!
    void operator=(ExprTypeConverter*);

    int operator==(const ExprTypeConverterPtr &) const;
    int operator!=(const ExprTypeConverterPtr &e) const { return !operator==(e); };

    void destruct();
};
 

struct token_type;


class ExprType
   : public BaseSharedObject
{
      // This class maintains the "type" of an expression. There is a type
      // hierarchy as follows:
      // 
      // 1. There are the fundemental types, these are BOOLEAN, RATIO (i.e. %,
      //    ppm, etc.) and EXPR_REAL. For all but EXPR_REAL, EXPR_ANY_REAL and
      //    EXPR_ENUM the type hierarchy ends here. The EXPR_REALs are much more
      //    complex - most of the complexity in this class is to deal with
      //    EXPR_REALs.  The EXPR_BOOLEANs and EXPR_RATIOs are handled very
      //    simply.
      //    
      // 2. For EXPR_REAL there is a further sub-division into the physcial units
      //    (i.e. Volts, Farads, Seconds, etc.). These physical units are manipulated
      //    internally via the exponents of the "simple units". "Simple units" have
      //    an exponent for a single physical dimension, others (complex) may have
      //    exponents for multiple physical dimensions. Volts, Seconds and Coulombs
      //    are examples of simple units.  Amperes is an example of a non-simple unit
      //    - it can be decomposed into Volts and Seconds. 
      // 3. A unit_table is maintained which describes to this software what the units
      //	  are. This table contains a list of names as well as the
      //	  corresponding exponents.
    
  public:

      // Some handy constants - these are defined in rtm/globals.cxx 
      static const ExprType NIL;
      // An ExprType in the default constructed state.

      static char *UnitNames[MAX_NO_OF_UNITS+2];
      static char *FloatUnitNames[MAX_NO_OF_UNITS+2];
      // A list of all the available units. Note - differs from private unit_table_name
      // in that duplicates are removed, as are units that are for internal use only
      // and any complex forms. Also, FloatUnitNames contains only names that result
      // in types with floating point values, whereas UnitNames also contains INTEGER.

      ExprType ();
    //      ExprType (const ExprType & e1, const ExprType & e2, int op);
      ExprType (const ExprType & e_type);
      ExprType (ExprFundementalType f_type);
      ExprType (const char *str);
      ExprType& operator = (const ExprType &);
      ~ExprType ();
      boolean operate(const ExprType &e1, const ExprType &e2, char op);
      int operate(const ExprType &e1, const ExprType &e2, int op,
                  boolean operatingOnArrayData = FALSE);
      const char *PrintUnit () const;
      // Use only on EXPR_REAL and EXPR_ANY_REALs gives the units (i.e. Volts
      // Amps) 
      const char *PrintType () const;
      // Prints the type (i.e. boolean) or units if it is a EXPR_REAL or
      // EXPR_ANY_REAL.
      const char* PrintAnyUnit(bool noFundType = false) const;
      void SetType( const char *str, boolean convertType = TRUE,
                    const token_type* token=0, bool issueErrors = true );
      void SetType( ExprFundementalType f_type, boolean convertType = TRUE);
      void SetUnits( const char*, const token_type* token = 0);
      // Use only if the ExprFundementalType is EXPR_REAL or EXPR_ANY_REAL. 
      void UpdateAnyRealType(const ExprType&);
      // Use only if ExprFundementalType is EXPR_ANY_REAL, and new_type is
      // EXPR_ANY_REAL, EXPR_REAL or EXPR_INTEGER. This will change the units, but
      // not the ExprFundementalType.
      void Test();
      ExprFundementalType GetType() const
      {
         return type;
      }

      static boolean IsEnvisionConstant (double val)
      {
         return ((val == TR_NO_FLOAT) ||
                 (val == BAD_FLOAT_NUMBER) ||
                 (val == EV_MIN_CONSTRAINT) ||
                 (val == EV_MAX_CONSTRAINT));
      }

      double ConvertValueToInternal(double) const;
      // Performs type and value conversion from external format to internal format
      // as needed.

      double ConvertValueToExternal(double) const;
      // Assumes the value provided is in internal format. Converts the value
      // to external format as needed.

      const char* GetMethodInputValueConvFnName() const;
      ExprValueConversionFn GetMethodInputValueConvFn() const;
      const char* GetMethodOutputValueConvFnName() const;
      ExprValueConversionFn GetMethodOutputValueConvFn() const;
      double ConvertMethodValueToInternal(double) const;
      
      int operator==(const ExprType &) const;
      // Makes allowances for compatibility between EXPR_REAL, EXPR_INTEGER and
      // EXPR_ANY_REAL. Only checks/recurses array_type for EXPR_ARRAY
      int operator!=(const ExprType &) const;
      int Identical (const ExprType &) const;
      // No allowances for the compatibilities allowed by operator==().
      // For arrays, recurses through the array_type list and 
      // requires each to be identical. Also requires that both this and the arg
      // arrays have at least their data type and first index set in order to consider 
      // them identical, i.e. two arrays with NULL data type pointers or NULL index type 
      // pointers will NOT be considered identical.

      int CompatibleArrayType(const ExprType &) const;
      // If both this and arg are arrays, compares data type and all of the indices
    
      int CompatibleArrayIndices(const ExprType &) const;
      // If both this and arg are arrays, ignores array data type and compares
      // only the array indices. Compatible means same number of array indices
      // and their types pass the == test (i.e. makes allowances for EXPR_ANY_REAL).

      boolean IsScalar() const;
      // Is either EXPR_INTEGER or EXPR_REAL or EXPR_ANY_REAL with no exponents. 

      boolean HasIntegerData() const;
      boolean HasFloatData() const;
      // Return true if the fundamental data representation of this ExprType
      // is int or float respectively.

      boolean HasTheAnyRealType(boolean includeArrayTypes = FALSE) const;
      // This is the preferred way to check if this type is allowed to be an ANY_REAL. 
      // Note that it is possible that the fundemental type will not be EXPR_ANY_REAL.

      boolean IsAnyRealCompatible() const;
      // Returns true if this type is compatible for substitution as an ANY_REAL
  
      boolean IsaRealType() const;
      // Returns true if type is EXPR_REAL, EXPR_INTEGER or EXPR_ANY_REAL
      // Does NOT return true if the type is one of the others compatible with
      // ANY_REAL such as EXPR_RATIO or EXPR_DB.

      boolean ValidFundementalType() const
      {
         return ::ValidFundementalType(type);
      }

// The following are legal only for EXPR_ENUMs.
      void SetEnumIndex(int new_index)
      {
         enum_index = new_index;
      }
      int GetEnumIndex() const
      {
         return enum_index;
      }

// The following are legal only for EXPR_OBJECT_REFs
      void SetObjectGroupType(ev_type evt)
      {
         obj_group_type = evt;
      }
      ev_type GetObjectGroupType() const
      {
         return obj_group_type;
      }
      bool IsObjectRef() const
      { 
         return (type == EXPR_OBJECT_REF  ||  type == EXPR_ANY_OBJECT_REF);
      }

      int GetNumArrayDimensions() const;

// If argument is less than current dimensions, excess will be deleted.
// If argument is more than current dimensions, excess will be added as INTEGER.
      void SetNumArrayDimensions(int);

      const ExprType* GetIndirectType() const;
      const ExprType* GetArrayIndexType() const;
      void SetArrayIndexType(const ExprType&);
    
// These get/set a specific dimension. Note: dimensions are a 0-based index.
      const ExprType* GetArrayIndexType(int dimension) const;
      void SetArrayIndexType(const ExprType&, int dimension);
    
// This one will change the type to EXPR_ARRAY if it isn't already
// Also, if the argument has its array_type set (presumably the array
// index type), then this will be used to set this array's index type.
      void SetIndirectType(const ExprType &);

// This should only be called internally for EXPR_ARRAY with an EXPR_ANY_REAL
// data or index type. Returns true if the type actually changed.
      boolean JamArrayType(const evc_ArrayId&);
    
      boolean HasAnyRealArrayDataType() const;
      boolean HasAnyRealArrayIndexType() const;
      boolean HasAnyRealArrayType() const
      {
        return ((HasAnyRealArrayDataType() || HasAnyRealArrayIndexType()) ? TRUE:FALSE);
      }
    
      void DebugDump( FILE *fout, int indent = 0 ) const;
      void dbx_DebugDump() const;

      static boolean isNextWordValidUnit(const char*);
// Returns TRUE if the next word in the given string is a valid unit or
// any combination of units. The delimiter for the "next word" is any
// non-alphanumeric character.

      static bool isValidUnitDelimiter(char);

   private:
      ExprFundementalType type;
      union
      {
            //short unit_exponents[MAX_NO_OF_EXPONENTS];
            signed char unit_exponents[MAX_NO_OF_EXPONENTS];
            // Used only for type==EXPR_REAL
            // D. Snitily 8/97 - Replaced with char to use less space
            //                 - 1 byte is enough for each exponent number
            //                 - i.e. -128 <= each-unit-exponent <= 127 is sufficient
          
            int enum_index;
            // Used only for type==EXPR_ENUM

            // Used only for EXPR_OBJECT_REF -- it is called obj_group_type because
            // there are some objects types that can be any one of a number that
            // conceptually form a group, the one example we have at present is that
            // the PatternSetup ObjectAccessor can be either a EV_PAT_SETUP or 
            // EV_PAT_SEQ. The group type is queried from the object and is what is
            // carried here in the ExprType as its type. The actual type can be
            // obtained only when the expr has a value, i.e. an object, and is
            // retrieved from the object itself.
            ev_type obj_group_type;
      };

      enum ExprAnyRealStatus { ExprNotAnyReal, ExprIsAnyReal };
            // in future add { ExprIsAnyRealOnce, ExprIsAnyType, ExprIsAnyTypeOnce }
      ExprAnyRealStatus any_real_status;
      // Added so that EXPR_ANY_REAL can be used with other fundamental types
      // besides just EXPR_REAL, e.g. EXPR_DB. Additional enum values are 
      // anticipated for expansion of the overall ANY capability.

      ExprTypePtr array_type;
      int array_size;
// Used only for type==EXPR_ARRAY, otherwise is array_type is NULL, and array_size is 0
// array_type is the head of an ExprType linked list, the head being the type of 
// the data in the array and the rest of the list containing the type of each
// of the array indices.

      friend class ExprTypeConverter;
      friend class UnitTypeConverter;
      ExprTypeConverterPtr typeConverter;
    
      static const char NO_UNIT_MASK;
      static const char CONVERT_ALWAYS_MASK;
      static const char CONVERT_WHEN_PRIMITIVE_MASK;
      static const char CONVERT_AND_REQUIRE_PRIMITIVE_MASK;
      static const char UNIT_INTERNAL_ONLY_MASK;
      static const char FOR_PUBLIC_UNIT_NAMES;
      
      struct ExprUnits
      {
          // The name of each unit (corresponding to each element in
          // unit_table_exponents) 

          const char *name;

          // A mask for each entry in the unit table used to control internal conversions
          // and specify other unit rules.
    
          char  mask;

          short exponents[MAX_NO_OF_EXPONENTS];
      };

      static ExprUnits exprUnits[MAX_NO_OF_UNITS];

      static short simple_unit_index[ MAX_NO_OF_EXPONENTS ];
// Use the index into unit_exponents[] as the index, returns an index into
// unit_table_name[] that names that exponent's unit 

      static void do_initialization ();
// Initialization reads information about the units from a file into an
// array in local memory. Must be done once per process. 
      static int initialized;
      static void initialize ()
      {
         if (initialized == 0)
            do_initialization ();
         initialized = 1;
      };
    
      static int getUnitTableIndex(const char *unitString, int &unitLength);
// Returns index in unit_table_name of max portion of unitString that matches
// a unit_table_name entry. Sets unitLength to string length of unit.
// Return -1 if no match was found.

      static int findUnitColumn(const char*);

      static int findFsColumn();
      boolean isaRealWithFsDenominator() const;

      int operateOnReal(const ExprType & e1, const ExprType & e2, int op,
                        boolean operatingOnArrayData);
      int operateOnMixedTypes(const ExprType & e1, const ExprType & e2, int op,
                              boolean operatingOnArrayData);
      int operateOnRatio(const ExprType & e1, const ExprType & e2, int op,
                         boolean operatingOnArrayData);
      int operateOnFsRatio(const ExprType & e1, const ExprType & e2, int op,
                           boolean operatingOnArrayData);
      int operateOnDb(const ExprType & e1, const ExprType & e2, int op,
                      boolean operatingOnArrayData);
      int operateOnArray(const ExprType & e1, const ExprType & e2, int op);

      void subtractUnits(const signed char unit_exp[MAX_NO_OF_EXPONENTS], int);
      void addUnits(const signed char unit_exp[MAX_NO_OF_EXPONENTS], int);
      boolean sameUnits(const ExprType &e) const;
  
      void internalSetType(ExprFundementalType);
      ExprType &internalAssignOperator(const ExprType &e, boolean freeArrayType);
    
      // inlined this for speed -BB
      void resetUnitExponents() { memset(unit_exponents,0,MAX_NO_OF_EXPONENTS); }
      void freeArrayTypeList();
      boolean parseArrayType(const char *string, boolean convertType, 
			     const token_type* token = 0);
      ExprType *parseArrayIndexType(const char *string, int, boolean convertType);
      const char* printArrayType() const;
      void setIndirectType(const ExprType&, boolean recurse = TRUE);

      boolean parse(const char *string, ExprFundementalType defaultType,
		    boolean convertType, const token_type* token,
                    bool issueErrors = true);

      // I am making this class a friend so it can set up the array's index
      // types directly. I think this is preferable to adding public functions to
      // manipulate the array_type list that could be mishandled by other callers.
      friend class ev_ArrayIndices;
};



//
// Functions to help support ratio and db operations.
//
inline double RatioPlus(double arg1, double arg2) { return (arg1 * (1.0 + arg2)); }
inline double RatioMinus(double arg1, double arg2) { return (arg1 * (1.0 - arg2)); }
inline double OctavePlus(double arg1, double arg2) { return (arg1 * pow(2, arg2)); }
inline double OctaveMinus(double arg1, double arg2) { return (arg1 / pow(2, arg2)); }
inline double DecadePlus(double arg1, double arg2) { return (arg1 * pow(10, arg2)); }
inline double DecadeMinus(double arg1, double arg2) { return (arg1 / pow(10, arg2)); }
inline double DbPlus(double arg1, double arg2) { return (arg1 * pow(10, arg2/20)); }
inline double DbMinus(double arg1, double arg2) { return (arg1 / pow(10, arg2/20)); }
inline double DbPowerPlus(double arg1, double arg2) { return (arg1 * pow(10, arg2/10)); }
inline double DbPowerMinus(double arg1, double arg2) { return (arg1 / pow(10, arg2/10)); }

class Expr; // forward declaration

/***************************************************************************
			the Expr class

	This class implements the expression processor. Each object
	contains a raw string (in ASCII), a parsed form (in RPN) and
	the methods to parse and evaluate the expression.
 ***************************************************************************/


enum ExprStatusType
// The possible status attributes of an expression object
{

   JAMMED = 0x0001,
   // A value has been forced into the object. This (temporarily) overrides the
   // normally evaluated result (if there is one). The RPN is ignored (and may
   // be non-existant). See also VARIED
   JAM_ONLY = 0x0002,
   // This expression can be Jammed, but it can only be Jammed, it can not hold
   // an expression (i.e. the expression string is not used, and the Change()
   // methods are illegal). It is used primarily just to hold a value. It is
   // set and changed only be jamming.
   NEEDS_EVAL = 0x0004,
   // The VALUE field is out-of-date: re-evaluating the expression will yield a
   // different result. This normally means that this expression references
   // another, whose value has been changed. This flag should be reset only by
   // the ResetNeedsEvalFlag() routine to ensure that it properly deals with
   // the multi-site issues.
   VOLATILE_EXPR = 0x0008,
   // Always re-evaluate this expression whenever it's value is
   // requested. Never take the shortcut (optimization) of returning only the
   // value. This is necessary for expressions that contain volatile function
   // calls (those which have side-effects, are tester-state dependent, time
   // dependent, etc.) or those that are descendents on RUN_TIME_VARIANT
   // expressions. 
   NEEDS_PARSE = 0x0010,
   // The RPN is invalid. This may be due to a few reasons: a) the expression
   // is empty (no string has been submitted), b) the input string had a syntax
   // error, c) the input string references a non-existant expression
   // (unresolved reference), d) this expressions references another expression
   // whose type has changed, and therefore this expression must re-parse to
   // update itself. 
   BAD_STRING = 0x0020,
   // The string has a syntax error. Don't attempt to reparse until a new
   // string is submitted. NEEDS_PARSE should also be set whenever this is. 
   UNRESOLVED = 0x0040,
   // This expression contains references to unresolved names. NEEDS_PARSE
   // should also be set whenever this is. 
   RUN_TIME_VARIANT = 0x0080,
   // This expression has been defined to be run-time variant (it's value may
   // change during execution). Descendents of this expression should be marked
   // VOLATILE_EXPR.  This expression can not be optimized (reduced * to a run-time
   // invariant constant). 
   CYCLE_MARK     = 0x0100,
   // Used to detect cyclical expressions (i.e. A=B and B=A)
   ATTRIBUTE_MARK = 0x0200,
   // Used for ANCESTOR and DESCENDENT attributes.
   EXPR_STATUS_SPARE1 = 0x0400,
   // This is a spare bit. It is referred to in two other places in the code
   FIXED_TYPE = 0x0800,
   // Indicates the expression result_type has been defined. Subsequent parses
   // should not alter the result_type field - but should generate an error
   // (and mark NEEDS_PARSE) if the resultant type is different. 
   OUTPUT_EXPR = 0x1000,
   // The expression is an output only expression. This means that its value is
   // normally established only by Jamming. If an expression string is entered,
   // it will normally contain a -> to send the value somewhere (otherwise the
   // result is ignored). Only output expressions may utilize the #, which
   // indicates the Jammed value. Output expressions are activate-on-jam, which
   // means the expression is evalutated when a value is jammed into the
   // expression. Note1: if an output expression's string doesn't contain a #,
   // the jammed value is ignored, but the expression still re-evaluates when
   // jammed. Note2: Trigger expressions are OUTPUT_EXPR * and will utilize the
   // #, but normally don't need the ->. OUTPUT_EXPR are mutually exclusive
   // with JAM_ONLY.  
   FORCE_PUBLIC_DISPLAY = 0x2000,
   // indicates that the expression should not been hidden by DisplayCell even
   // if it would normally be private.
   REDUCIBLE = 0x4000,
   // Indicates that this expression is a candidate for reduction in the
   // MasterCellList during various characterization functions (Plot, Margin,
   // Search, etc.). Mainly used by the WFCompiler and the
   // EVO_RelativeVariance. 
   SYSTEM_DEFINED_TYPE = 0x8000,
   // This flag defines that the type that is Fixed was defined by external
   // system's software (e.g. expressions for the Vih register on a levels
   // sheet), and therefore need not be saved. Note that this flag can only be
   // set from an external source and is only used by ASCII I/O  
   SYSTEM_DEFAULTED_VALUE = 0x10000,
   // This flag indicates that the value in the expression was put there by its
   // parent object. It should be reset by any method in the expression that
   // changes its value, type, or string. This flag is used by ASCII I/O to
   // decide if it is necessary to save a given expression 
   FIXED_VALUE = 0x20000,
   // This expression can not change its value at run-time; its value is
   // determined when it is created (from the user or from loading). This is
   // intended primarily for PinGroup expressions in the WaveformTool. where
   // changes would imply potentially massive reloading of tester
   // hardware. Also, PinGroup expressions, which normally allocate a unique
   // PGID for each instance, now attempt to reuse existing PGIDs. 
   HAS_POUND = 0x40000,
   // Indicates that this is an output expression with the # reserved symbol in
   // the input string.
   LIMITED_PERSISTANCE = 0x80000,
   // The value in this expression doesn't last forever. Examples are the
   // ACTUAL field in the Parameter object. The value has a lifespan of the
   // test- object. In the MEASURED field in the Parameter object, the value
   // expires at the end of the test program execution (device). After the
   // values expire, they return TR_NO_FLOAT. This flag is used with an
   // associated member field, persistance_index, which has a small integer as
   // a value. In the TestProgram object is an array of TransactionCounts,
   // indexed by persistance_index. If an expression is LIMITED_PERSISTANCE,
   // and the value of TestProgram->persistance[persistance_index] is <
   // GetTransactionCount(), then this expression's value is still
   // current. Otherwise, it is TR_NO_FLOAT. Thus, to expire a certain class of
   // LIMITIED_PERSISTANCE expressions (such as those that span only a
   // test-object execution), simply write the CurrentTransactionCount into
   // TestProgram->persistance[ x ].
   //
   // Note: all LIMITED_PERSISTANCE expressions
   // must also be VOLATILE_EXPR. This way they are always re-evaluated, which gives
   // this expression a chance to check its transaction count (to see if it has
   // expired). 
   JAMMED_TYPE = 0x100000,
   // Indicates that this expression has a valid JamType (i.e. JamType() has
   // been called). 
   REDUCE_MARK = 0x200000,
   // Used by the master cell list (EV_Mcl) to reduce itself to only those
   // expressions marked by this bit. 
   HAS_ASSIGN_TO = 0x400000,
   // This expression has one of the ASSIGN TO operators (->).
   HAS_VALUE_REF = 0x800000,
   // This expression has the OutputRef identifier of &#
   EVAL_CYCLE_MARK = 0x01000000,
   // Used to detect cyclical expressions (i.e. A=B and B=A), while
   // evaluating. The regular CYCLE_MARK is used by CycleCheck() at parse
   // time. It won't find cycles due to links (which are established after
   // parsing). This mark is used only in the Evaluate() routine. It is set
   // upon entry, and reset upon exit. If Evaluate() is entered with this
   // already set then there is a recursive evaluation on this expression. 
   DEFINED_MULTI_VALUED = 0x02000000,
   // Defined by the user (via the Expr tool)
   // to be multi-valued. The user has jammed a value for each LoadedSite. This
   // can occur only when EV_CURTP->GetLoadedSites().GetMaxSite() is greater
   // then 1. Once set as DEFINED_MULTI_VALUED, the expression remains as such
   // until explicitly reset by the user. When this flag is set or reset, all
   // descendent expressions should be marked as NEEDS_PARSE so that they
   // redetermine whether they are MULTI_VALUED (see below). 
   MULTI_VALUED = 0x04000000,
   // Has a different value corresponding to each LoadedSite. This flag can be
   // set only when EV_CURTP->GetLoadedSites().GetMaxSite() is greater than
   // 1. Is set if EV_CURTP->GetLoadedSites().GetMaxSite() AND one or more of
   // the following conditions:
   // 
   // 1. This expression is DEFINED_MULTI_VALUED.
   // 2. This expression is Jammed with a site-specific value (this is 
   //    often the case with OUTPUT_EXPRs).
   // 3. This expression calls a MultiValued function.
   // 4. This expression calls a UserFunction (all UserFunctions are assumed
   //    to be multi-valued. 
   // 5. This expression references another expression that is MULTI_VALUED. 
   //    When set, the Expr class's "multi_value" data member is used instead
   //    of the "value" member.
   //    
   // Once defined as MULTI_VALUED, an expression remains as such until reparsed.
   // Parse() is the only routine that should reset this flag.

   INHERITED = 0x08000000,
   // Indicates this expression is inherited from another one. 
   // Added for use by parameters in the context of category inheritance.
   // Inherited expressions are not saved to the EVA and will their display cell
   // will be blank. (Note - this new status replaced old unused VARIED status)
   
   FIXED_LIMITED_PERSISTANCE = 0x10000000,
   // Used by system defined expressions. This bit should never be reset, and
   // indicates that the expression always has limited persistance. Any
   // expression dependent on this one will have the bit LIMITED_PERSISTANCE
   // set. 
   SELECTED_SPEC_EXPR = 0x20000000,
   // set only in parameter expressions (on the selected expression), and
   // consumed by expressions in the waveform compiler. The waveform compiler
   // uses the knowledge that an expression is a selected parameter expression
   // for its compile process.
   USER_SPEC_EXPR = 0x40000000,
   // indicates that the expression is one of the user editable expressions in
   // the spec sheet. In this case, whenever the value is change
   // (i.e. SetInternalValue() is called), the parent object (which is always a
   // parameter) is notified via a call to UserExprChanged(this);
   FIXED_RUNTIME_VARIANT = 0x80000000,
   // Set in the SetRunTimeVariant() call so that we can reset the
   // RUNTIME_VARIANT flag when parse is done, and set it back if this bit is
   // set or one of the expressions that this one depends on is runtime variant.
};

enum ExprPersistanceType
{
   PERSIST_NONE = 0,
   PERSIST_TEST_OBJECT,
   PERSIST_DEVICE,
   // Start of testing of the current device (or devices for Multisite)
   PERSIST_LOT,
   PERSIST_LAST
};
const char* Name(ExprPersistanceType);


enum ExprAttributeType
{
   EXPR_DESCENDENTS = 300,
   // All expressions that are dependent on this one. 
   EXPR_ANCESTORS,
   // All expressions that thjis one is dependent on.
   EXPR_JAMMED,
   EXPR_ERROR,
   EXPR_VOLATILE_EXPR,
   // This expression references a volatile function or another expression that
   // does.
   EXPR_RUN_TIME_VARIANT,
   EXPR_CONSTANT,
   EXPR_RESOLVED,
   // Parsed and ready to go - all ancestors are resolved.
   EXPR_UNPARSED,
   // Either a syntax or type error or a unresolved reference.
   EXPR_RUN_TIME_INVARIANT,
   EXPR_JAM_ONLY,
   EXPR_TOOL_EXPR,
   // Identifies the expression the ExprTool is active on.
   EXPR_MULTI_VALUED,
   EXPR_DEFINED_MULTI_VALUED,
   EXPR_NO_ATTRIBUTE
};

enum ExprProcessType
{
   EXPR_PROC_FIRST = 500,
   EXPR_PROC_UI,
   // Indicates that this process is a UserInterface tool:
   //	Evaluation: Lazy or Eager as indicated in TestProg::EageEvaluation
   //	Reporting Parse Errors:
   //	 - For an expression entered by the user: Report all errors except
   //     for a blank string.
   //	 - For related expressions (ancestors or descendents re-parsed because
   //     the are referenced by expression entered by the user): Don't
   //     report any errors.
   //     WindowNotify: Always report changes.
   //     EXEC functions (such as UserFunctions, Counters, Timers, etc): Don't
   //     execute.
   //     FixedValue expressions: Allow to change (don't report as an error). 
   EXPR_PROC_EXEC,
   // Indicates that this process executes the enVision program (it is very 
   // - run-time sensative:
   // - Evaluation: Always lazy.
   // - Reporting Parse Errors: Report all errors.
   // - WindowNotify: Never report changes.
   // - EXEC functions (such as UserFunctions, Counters, Timers, etc.):
   //   execute. 
   // - FixedValue expressions: Don't allow to change - report as an error. 
   EXPR_PROC_LOADER,
   // Indicates that this process loads enVision objects into shared memory
   // from a saved representation (such as ASCII):
   // - run-time sensative:
   // - Evaluation: Always lazy.
   // - Reporting Parse Errors: Report all errors except unresolved symbols.
   // - Report errors only once per expression for the duration of the load.
   // - WindowNotify: Never report changes.
   // - EXEC functions (such as UserFunctions, Counters, Timers, etc.): don't
   //   execute. 
   // - FixedValue expressions: Allow to change (don't report as an error).
   EXPR_PROC_OBSERVER,
   // Indicates that this process can look, but better not touch, the
   // expressions.  It is intended for the shmem and the ExprTool, processes
   // which display the information about expressions, but are not intended to
   // allow the the user to change expressions. This mode is not fully
   // implemented (DVO 7/6/92)
   EXPR_PROC_LAST
};
const char* Name(ExprProcessType);

enum ExprParseModeType
// Indicates how to handle errors when parsing
{
   PARSE_NEW = 400,
   // This is a new string entered by the user. Report errors, except if it is
   // a blank string. 
   PARSE_RUN,
   // Reparsing because an expression is needed at run-time. Any error that
   // prevents a legal value from being produced should generate an error
   // message (i.e. blank strings are considered an error).  
   PARSE_UI,
   // Parsing during ripple through at user-interface time (normally because
   // another expression (an ancestor) has changed). Don't report any errors. 
   PARSE_LOAD
   // Do everything as fast as possible, ignore display issues. but generate
   // errors only on parse errors, i.e. unresolved foreward references are OK. 
};

// Moved ev_ExprDisplayMode to /vobs/ltx_mtp/mtplib/ev_ExprDisplayMode.hxx so eal_client.cxx could see it.  07/16/98 CEA
// enum ev_ExprDisplayMode
// {
//    ev_ShowExpr,
//    ev_ShowValue,
//    ev_ShowMultiValue,
//    ev_ShowMultiRange
// };

const char* Name(ev_ExprDisplayMode);

// ExprValueTypeFlags: Bit flags for dealing with various attributes of the raw values
enum ExprValueTypeFlags {
    EVT_NoFlags = 0,
    EVT_MultiSite = 1
};

class ExprValueType
// Used internally only (not by users of this class)
{
    // The stack needs to be able to do rather evil things for efficiency's sake
    friend class expression_stack;
    friend class ev_SiteExprValues;

  private:
    union {
        double f;
     
        // For temporary use internally during expressions only (used on the stack).
        void *vptr;
    };
    // Used as the result value of the expression (since it must persist and be valid across
    // processes).  Memory pointed to here is "owned" by this expression, and should be
    // freed when the value is changed. 
    sm_chrptr stringVal;

    ev_ArrayId arrayId;

    // This is the value when the type is EXPR_OBJECT_REF
    BaseSymbolPtr objectPtr;
    
    ExprValueTypeFlags flags;

   // WARNING: Do not expect this to be set right in general.  Currently this is only used
   //          during evaluation.  Chunks of the code would have to be rewritten at cost to
   //          CPU time to make this work in general.  This applies to all flags.  (EvB 12/02)

    // ExprValueType::internal_Initialize():
    // This function will ignore the previous values, this is generally bad,
    // but it is needed for TransAndValues because they just use allocated memory
    // rather than constructed objects.  This should only be called from
    // ev_SiteExprValues::GetArray()
    ExprValueType& internal_Initialize();
    void internal_Free();

 public:
   static const ExprValueType NIL;
   // This represents an expression value object in the default constructed
   // state. It is defined in rtm/globals.cxx

   boolean MultiSiteEnabled(void) const { return (flags & EVT_MultiSite) ? 1 : 0; }

   void SetMultiSiteFlag(boolean flag) {
	 flags = ExprValueTypeFlags( flag ? ( flags | EVT_MultiSite ) : ( flags & ~EVT_MultiSite ) );
   }

   void ClearAllFlags(void) {
       flags = EVT_NoFlags;
   }

   ExprValueType( ) : stringVal(), arrayId(FALSE), objectPtr(), flags(EVT_NoFlags)
      { f = TR_NO_FLOAT; };
   ExprValueType( double flt ) : stringVal(), arrayId(FALSE), objectPtr(), flags(EVT_NoFlags)
      { f = flt; };
   ExprValueType( const char *str ) : stringVal(), arrayId(FALSE), objectPtr(), flags(EVT_NoFlags)
      { f = 0.0; vptr = (void*)str; };
   ExprValueType( const void *ptr ) : stringVal(), arrayId(FALSE), objectPtr(), flags(EVT_NoFlags)
      { f = 0.0; vptr = (void*)ptr; };
   ExprValueType( const double *ptr ) : stringVal(), arrayId(FALSE), objectPtr(), flags(EVT_NoFlags)
      { f = 0.0; vptr = (void*)ptr; };
   ExprValueType( int integer ) : stringVal(), arrayId(FALSE), objectPtr(), flags(EVT_NoFlags)
      { f = (double)integer; };
   ExprValueType( unsigned32 uinteger ) : stringVal(), arrayId(FALSE), objectPtr(), flags(EVT_NoFlags)
      { f = (double)uinteger; };
   ExprValueType( const EV_Plid &id ) : stringVal(), arrayId(FALSE), objectPtr(), flags(EVT_NoFlags)
      { f = id; };
   ExprValueType( const ev_ArrayId &id ) : stringVal(), arrayId(id), objectPtr(), flags(EVT_NoFlags)
      { f = 0.0; SetMultiSiteFlag( id.MultiSiteEnabled() ); };
   ExprValueType( const sm_chrptr &sp );
   ExprValueType( const BaseSymbol *obj ) : stringVal(), arrayId(), objectPtr(obj), flags(EVT_NoFlags)
      { f = 0.0; };
   
   ~ExprValueType() { stringVal.free(); }

   ExprValueType(const ExprValueType &other);  // moved to Expr.cxx
   ExprValueType& operator= (const ExprValueType &other);  // moved to Expr.cxx
                            
   int operator==(const ExprValueType &other) const;  // moved to Expr.cxx
   int operator!=(const ExprValueType &other) const { return !(*this == other); };

   // Accessors for the temporary pointer (only to be used as temporaries
   // within a given expression evaluation)
   void *GetTempPtr() const { return vptr; }

   // Use these accessors for the temporary pointer when using it to point
   // to a BaseSymbol
   BaseSymbol* GetTempBaseSymbol() const { return (BaseSymbol*)vptr; }
   void SetTempBaseSymbol(BaseSymbol *ptr) { f = 0.0; vptr = ptr; }
   BaseSymbolPtr* GetTempBaseSymbolPtr() const { return (BaseSymbolPtr*)vptr; }
   void SetTempBaseSymbolPtr(BaseSymbolPtr *ptr) { f = 0.0; vptr = ptr; }

   // Accessors for the primitve types
   double GetValue() const { return f; }
   void SetValue( double val ) { f = val; }
   ev_ArrayId& GetArrayId() const { return *((ev_ArrayId*) &arrayId); }
   int GetIntValue(ExprFundementalType) const;
   unsigned32 GetUnsignedValue() const { return (unsigned32)f; }
   
   // Use this to API for all access to the expression value when it is a string
   // This will allow us to better encapsulate data.  These string functions are only
   // used for final results.  Any calls made during evaluation should make use of
   // SetCharPtr() and GetCharPtr().
   void SetString( const sm_chrptr &sp ) { arrayId = FALSE; f = 0.0; stringVal.strcpy( sp.GetString(), BASE_SHARED_SHMINFO ); };
   void SetString( const char *sp ) { arrayId = FALSE; f = 0.0; stringVal.strcpy( sp, BASE_SHARED_SHMINFO ); };
   const char* GetString() const { return stringVal.GetString(); }
   void FreeString() { stringVal.free(); }
   bool IsStringNull() const { return stringVal.GetString() == NULL; }
   void SetStringNull() { stringVal.SetNull(); }
   const char* StringToCmdLine() const { return stringVal.to_cmd_line(); }

   const BaseSymbolPtr& GetBaseSymbolPtr() const { return objectPtr; }
   void SetBaseSymbolPtr(BaseSymbol *ptr)
      {
         if (ptr == NULL)
            objectPtr.SetNull();
         else
            objectPtr = ptr;
      }
   
   // These are for accessing all the different types of temporary virtual pointers
   // stored in the union's void*
   const char *GetCharPtr() const { return (const char*)(IsCharPtrNull() ? "" : vptr); }
   void SetCharPtr( const char *cptr ) { f = 0.0; vptr = (void*) cptr; }
   bool IsCharPtrNull() const { return ((vptr == NULL) || ( f == TR_NO_FLOAT)); }
	 

   double *GetFloatPtr() const { return (double*)vptr; }

   sm_chrptr *GetSmChrPtr() const { return (sm_chrptr*)vptr; }
   void SetSmChrPtr( const sm_chrptr *smcptr ) { f = 0.0; vptr = (void*) smcptr; }
   void SetSmChrPtr( const sm_chrptr &smcptr ) { f = 0.0; vptr = (void*) &smcptr; }

   EVO_Parameter* GetParameterPtr() const { return (EVO_Parameter*)vptr; }

   BaseSharedObject* GetBaseSharedObjectPtr() const { return (BaseSharedObject*)vptr; }
};

class ev_SiteExprValues
{
   public:
      ev_SiteExprValues();
      ev_SiteExprValues(const ev_SiteExprValues&);
      ~ev_SiteExprValues();

      // diana,, spr 69057, 69105 - for this spr I fixed a bug in this operator=, and I
      // updated the copy constructor to call operator=, which revealed that operator=
      // was not returning a reference (it was also unneccessarily returning a const, but
      // the real issue was the lack of a reference) So I fixed that too.
      ev_SiteExprValues& operator=(const ev_SiteExprValues&);

      const ExprValueType& GetValue(ev_SiteNumber) const;
      void SetValue(ev_SiteNumber,const ExprValueType&);
      boolean Valid(ev_SiteNumber) const;
      boolean IsValidSite(ev_SiteNumber) const;
      // FALSE if SetValue() had never been called
  void StrobeTransactionCount(ev_SiteNumber sn, bool force = false);
      boolean NeedsEval(ev_SiteNumber) const;
      // True if site is older then reference site (#0)

      bool AllSitesNeedEval() const;

      // diana, added for SPR145561
      void SetNeedsEval(ev_SiteNumber);

      boolean ValuesCompare(ev_SiteNumber, const ExprValueType&) const;
      // True if the site's value is identical to the 2nd argument. In the case of
      // ev_SiteNumber is ev_AllSites, then true only if all sites are identical
      // to the 2nd argument.
      void DebugDump(FILE *fout=stderr, unsigned int indent = 0, const char*s=NULL) const ;
      void dbx_DebugDump() const ;

   private:
      size_t ArrayLen;
      TransAndValuesPtr Array;
      // Maximum index is EV_CURTP->GetLoadedSites().GetMaxSite()

      TransAndValues *GetArray (const TransAndValuesPtr & s_ptr) const;
      TransAndValues *GetArray (TransAndValuesPtr & s_ptr);
};



// Regarding the ev_SiteNumber arguments to the Expr:: member functions:
// 	The default arguments are set according to the following rules:
// 		Expr::GetDisplaySite() for routines intended for the UserInterface.
// 			All of these routines return const char*. This argument
// 			is used only on expressions which are MULTI_VALUED.
// 			If a particular site number is passed in, then the data
// 			for that site is returned.
// 		ev_AllSites for routines which set or define data (where data
// 			is entered into the Expr). HELP! I need to define what
// 			it means if a particular site number is passed into these
// 			routines.
// 		1 for routines which are used primarily internally. This argument
// 			is used only if the expression is MULTI_VALUED (it is
// 			ignored on expressions which are not MULTI_VALUED).
// 			HELP - I believe the default values for these arguments
// 			should be removed at some point before this project
// 			is completed.
//
// 	NEEDS_EVAL on MULTI_VALUED expressions :
// 		The NEEDS_EVAL flag is reset after the any site's evaluation.
// 		Expr::multi_values records the TransactionCount when this occurs
// 		(into element 0). This is handled by ResetNeedsEvalFlag() - this
// 		routine should be the only thing that resets the NEEDS_EVAL flag.
// 		ResetNeedsEvalFlag() should be called BEFORE the call to
// 		SetInternalValue() - to ensure the transaction counts are recorded
// 		in the proper sequence.
//
// 		After the NEEDS_EVAL flag is reset, any site whose TransactionCount is
// 		less then element 0 needs to be re-evaluated. The NeedsEval()
// 		routine makes this determination. Thus, the NEEDS_EVAL flags
// 		through the expression trees work exactly as for single-valued
// 		expressions.

class ev_ExprSaveData;


class BaseSymbol;
class expression_stack;
class evc_Pgid;
class evc_ArrayId;

class UTL_ExprContextID;
typedef BaseSharedShmP<UTL_ExprContextID> UTL_ExprContextIDPtr;
typedef BaseSharedShm1D<UTL_ExprContextID> UTL_ExprContextIDArray;


// A word about "const"ness: We are using a logical view of constness for the Expr class.
// Basically, we use the customer's perspective to view what is in this logical view.
// When the customer types in a new value for an expression, then the expression is
// considered changed in a logical sense. From a customer's view, however, an expression
// is not changed when it is referenced by another expression or when it is evaluated
// the first time.
// The Expr consists of a string (the input provided by a user). Any changes to this
// string are considered changes to the object in the logical sense (thus, the member
// functions that change the string are non-const). The Expr class also contains a cached
// value, numerous status flags, list of dependendents, etc. These are outside the scope
// of the logical constness (i.e. changes to these may occur in a const member function).
//
// In the implement files (Expr.cxx evaluate.cxx, etc.) the "const"ness of functions is
// cast away:
// Expr * const non_const_this = (Expr * const) this;
// This gives the pointer non_const_this the same value as this (i.e. it points to the
// same object), but the compiler does not consider it a const and therefore does not
// attempt to protect the constness of what it points to.
// Presently (10/1/93 on C++ 2.1) our compiler appears to have a bug (it gets confused
// about what is const), so I have been coding this way:
// Expr * /*const*/ non_const_this = (Expr * /*const*/) this;
// The comments should be removed when we are on a healthier compiler. (Note: the "const"
// being commented out above is for the pointer's value, not what it points to.)

void tr_tree_to_rpn (token_type *, bool isTreeTop = false);

class Expr
   : public BaseSharedObject
{
   public:
      // Constructors and the destructor. All constructors (except Expr(BaseSymbolPtr)
      // and Expr(void*)) can be called with the new operator - in which case it
      // will malloc memory out of SHARED memory. If you do a new - you must do a
      // delete! 
      Expr ();
      Expr (const char *expression_string);
      Expr (const Expr &); // Creates a copy - the resultant object has the
      // identical information as the original, but it is a separate copy -
      // pointers are not just copied, what they dereference is also copied. Thus
      // the new object may be modified without affecting the original object. 
      Expr(const char *expression_string,
           const BaseSymbolPtr &base_ptr,
           const SharedString* s1 = NULL,
           const SharedString* s2 = NULL,
           const SharedString* s3 = NULL,
           const SharedString* s4 = NULL,
           const SharedString* s5 = NULL);
      Expr(const BaseSymbolPtr &base_ptr,
           const SharedString* s1 = NULL,
           const SharedString* s2 = NULL,
           const SharedString* s3 = NULL,
           const SharedString* s4 = NULL,
           const SharedString* s5 = NULL);
      Expr(const BaseSymbolPtr &base_ptr, const char* file, int line);
      // Temporary (DVO 10/9/92) only to distinguish from the above. Use for
      // expressions that should not be entered into the ExprTable in BaseSymbol.

      Expr(const Expr &, const BaseSymbolPtr &base_ptr, const SharedString* s1=NULL, const SharedString* s2=NULL, const SharedString* s3=NULL, const SharedString* s4=NULL, const SharedString* s5=NULL);
      // Creates a copy - the resultant object has the identical information as
      // the original, but it is a separate copy - pointers are not just copied,
      // what they dereference is also copied. Thus the new object may be modified
      // without affecting the original object. The only difference is that
      // base_ptr points to the new parent object instead of the old one 

      Expr(const Expr&, const BaseSymbolPtr&,const char* file, int line);
      // Temporary (DVO 10/9/92) only to distinguish from the above. Use for
      // expressions that should not be entered into the ExprTable in BaseSymbol. 

      Expr(Expr &userExpr, Expr &patExpr, 
	   const BaseSymbolPtr &base_ptr = BaseSymbolPtr::SHMNULL(),
	   const SharedString* s1=NULL, const SharedString* s2=NULL,
	   const SharedString* s3=NULL, const SharedString* s4=NULL,
	   const SharedString* s5=NULL);
      // LTXun06994: Special Purpose Constructor -- Basically constructs the expression
      //       "skip(userExpr, patExpr)" 
      // in a very fast way.
  
      ~Expr ();


      static ExprProcessType GetProcessType();
      static void SetProcessType(ExprProcessType proc);
      static void SetUnisonifThreadId(pthread_t tid);

      static ev_SiteNumber GetDisplaySite()			{ return DisplaySite; };
      static void SetDisplaySite(ev_SiteNumber site_number)	{ DisplaySite = site_number; };

      Expr& operator = (const Expr &); // See comment for Expr(Expr&p);

      void Reset(); // Put the object back into the default initialized state.

      // Added for ~UTL_FuncDescriptor to call (legacy called Reset but I don't want
      // everything it does in this context)
      void ClearRpn(); 

      boolean Change(const char *expression);
      // Change the equation in an existing object. If type is supplied, then it
      // is compared with the type of the parsed expression, and considered an
      // error if they are different. 

      void Jam(const Expr& expr, const ev_SiteInfo& sites);
    //      void Jam(boolean value, const ev_SiteInfo& sites);
      void Jam(double new_value, ev_SiteNumber sn=ev_AllSites);
      void Jam(double new_value, const ev_SiteInfo& sites);
      void Jam(int new_value, ev_SiteNumber sn=ev_AllSites);
      void Jam(int new_value, const ev_SiteInfo& sites,
               boolean checkPersistance = FALSE);
      // diana, 11/9/06, if checkPersistance is TRUE, then the expression's
      // persistence will be checked and if it is out of date a jam will be forced to
      // update the value of the expression for the current context. This new arg
      // could be added to all the jams, but for now I am only adding for the call I
      // need to update in EVO_ETest.cxx for its block Result expr, spr110795.

      void Jam(unsigned32 new_value, ev_SiteNumber sn=ev_AllSites);

      void Jam(const ev_ArrayId& new_value, ev_SiteNumber sn=ev_AllSites);
      void Jam(const ev_ArrayId&, const ev_SiteInfo&);
      void Jam(const evc_ArrayId& new_value, ev_SiteNumber sn=ev_AllSites);
      void Jam(const evc_ArrayId&, const ev_SiteInfo&);
      boolean Jam (const char *expression, ev_SiteNumber sn=ev_AllSites);
      // Take an expression string, parse and evaluate it to get a value, then Jam
      // this value. The string and the RPN are then discarded. The previous RPN
      // is left intact. NOTE: It is illegal to JAM a string expression! 
      void Jam(const ev_multi_float&, const ev_SiteInfo&);
      //void Jam(const ev_multi_int32&, const ev_SiteInfo&);
      void Jam(const ev_multi_int32&, const ev_SiteInfo&);  
      void Jam(const ev_multi_boolean&, const ev_SiteInfo&);
      // Jam the values in the multi_float for each site
      // represented by the site info.      
      void Jam(const BaseSymbol *objectRef, ev_SiteNumber sn=ev_AllSites);
      // Jam function for new EXPR_OBJECT_REF type

      void JamString ( const char*, ev_SiteNumber sn=ev_AllSites );
      void JamString ( const char*, const ev_SiteInfo& sites );
      void JamString( const ev_multi_str& the_str, const ev_SiteInfo& the_site );
      // Force a value into the object, overriding, the result from expression
      // evaluation. The RPN is not used, but is not altered. The proper value may
      // be re-instated by using the UnJam() method.
      void JamLazy(double new_value, ev_SiteNumber sn=ev_AllSites);
      // Similar to Jam() above, except this doesn't update descendents (only
      // marks them dirty). (I.e. uses lazy instead of eager evaluation). 
      void JamLazyCheckPersistence(double new_value,
                                   ev_SiteNumber sn=ev_AllSites);
      // Same as JamLazy except that if the expression's persistence is out of
      // date a jam will be forced to update the value of the expression for the
      // current context.

      void JamOutputRefDisplayString ( const char* );
      // Set the display string for output refs. If this is an output ref, this is
      // the string that will be returned by DisplayCell
      void UnJamOutputRefDisplayString ();
      const char* GetOutputRefDisplayString () const;

      void UnJam();// Cancel the JAM.
      boolean SetJamOnly();
      void ResetJamOnly();

	  // Force an expression value to be bad value without locking it.  This
	  // will revert any time that evaluate happens again.
	  void SetBadValue( ev_SiteNumber sn = ev_AllSites );

      std::string FormatValue(ev_SiteNumber site = ev_NoSite,
                              const std::vector<size_t>& indices = std::vector<size_t>()) const;
      std::string FormatRange(const ev_SiteInfo& sites) const;

      static ev_ExprDisplayMode GetDisplayMode() { return DisplayMode; };
      static void SetDisplayMode(ev_ExprDisplayMode dm) { DisplayMode = dm; };

      const char *DisplayCell(enum ev_ExprDisplayMode=GetDisplayMode()) const;

      const char *GetString ()	const;
      // Returns the original ASCII equation. BEWARE: this is a pointer to the
      // actual string in the object in shared memory - do not modify this string!

      const char *GetValue (ValueDisplayType display,
                            int significant_digits = 0,
                            ev_SiteNumber sn       = GetDisplaySite()) const;
      // Return a string representation of the evaluated result of the
      // expression. Significant_digits is passed to either the printf string or
      // feng (depending on the display parameter.


      double GetValueConst(ev_SiteNumber sn = GetDisplaySite()) const;
      const char *GetValueConst(ValueDisplayType,
                                ev_SiteNumber sn = GetDisplaySite()) const;
      // Similiar to the above GetValue()s, except this will not force a
      // re-evaluation. I.e. do not allow the expression object to update itself.
      double GetValue (ev_SiteNumber sn=1) const;// The evaluated result of the
      // expression (note - the expression is not re-evaluated - the previously
      // evaluated result is returned. Not legal if Type is STRING! This routine
      // will generate an error if any necessary string can not be evaluated
      // (i.e. unresolved forward references etc.). This method will NOT notify
      // Windows. 
      int GetIntValue(ev_SiteNumber sn=1) const;
      // Returns the expression's value, if it is a whole number. Otherwise (if it
      // is not an integer) return TR_NO_INT.
      bool GetUnsignedValue(unsigned32 &uval, ev_SiteNumber sn=1) const;
      // If the expr type is EXPR_UNSIGNED, and it has a valid unsigned value,
      // then uval is set to the value and true is returned. Otherwise false is returned.
      double GetMCLValue(ev_SiteNumber sn = 1) const;
      // if both NON_VARIABLE_EXPR and CheckNonVariable are set, then just return
      // GetInternalValue(site).f, otherwise, return GetValue(site). 
      EV_Plid GetPlid(ev_SiteNumber sn=1) const;
      // Returns the expressions's value, assumming it is of type
      // EXPR_PAT_LABEL. If it is anything other than EXPR_PAT_LABEL or EXPR_NONE
      // then an EV_ASSERT() failure is generated.
      EV_Pgid GetPgid(ev_SiteNumber sn=1) const;
      // Returns the expressions's value, assumming it is of type EXPR_PIN. If it
      // is anything other than EXPR_PIN or EXPR_NONE then an EV_ASSERT() failure
      // is generated.
      ev_ArrayId GetArrayId(ev_SiteNumber sn=1) const;
      // Returns the expressions's value, assumming it is of type EXPR_ARRAY. If it
      // is anything other than EXPR_ARRAY or EXPR_NONE then an EV_ASSERT() failure
      // is generated.
    
      const char* GetStringValue( ev_SiteNumber the_site = 1 ) const;
      // Returns the expression's value if it is of EXPR_STRING, otherwise EV_ASSERT()

      const char* GetEnumValueOnly(ev_SiteNumber sn = 1) const;
      // For expr which are EXPR_ENUM, returns a string containing only the value 
      // portion of the enum, e.g. if the enum value is tm_rslt:PASS, returns "PASS"
      // For a multi-site display, pass in ev_AllSites.
      // If expr is not an EXPR_ENUM, return NULL.

      BaseSymbolPtr GetObjectRefValue(ev_SiteNumber sn=1) const;
      // returns a shared memory pointer to the referenced object if the type is
      // EXPR_OBJECT_REF, otherwise the returned ptr is NULL

      const char* GetObjectRefExprStr(const char *exprStr) const;
      // If this expression is EXPR_OBJECT_REF, EXPR_ANY_OBJECT_REF or has no fixed
      // type, and if the given expr is a single name reference (or an integer for
      // LimitStruct only), returns expr with the object ref syntax (or LimitStruct
      // test number ref syntax) prepended to it.  The string returned is a temporary 
      // from EV_Buffer that must be consumed immediately.

      void SetOutputExpr();
      void ResetOutputExpr();
      // decide whether or not the GetMCLValue() member function should check the
      // NON_VARIABLE_EXPR bit before returning a value.

      const char *GetRpn () const;
      // Returns an ASCII representation of the parsed form of the
      // expression. Intended primarily for debugging and testing purposes. 

      const char * GetType ()	const;
      // Returns the result_type of the expression (i.e. boolean)
      ExprType &GetExprType();
      const ExprType& GetExprType() const;
      const ExprType& GetExprTypeEvaluate();
      const ExprType& GetExprTypeParse();
    
      ExprFundementalType GetFundementalType() const { return result_type.GetType(); }
      const char * GetUnit () const;
      // Returns the unit of the EXPR_REAL (or EXPR_ANY_REAL) expression
      // (i.e. Volts, Amps, etc.)
      boolean IsScalar(void) const;
      // Expressions is either EXPR_INTEGER or EXPR_REAL or EXPR_ANY_REAL with no
      // exponents 
      boolean IsIntegerScalar(void) const;

      boolean IsOutputExpr() const
      {
          return (IsStatusFlagSet(OUTPUT_EXPR) && IsStatusFlagSet(ExprStatusType(HAS_POUND|HAS_VALUE_REF)));
      }

      void FixType(const ExprType& new_type, bool resetSysDefaulted = true);
      // Establish the result_type. Second, this type is the expected type of all
      // subsequent Change() invokations, if parsing results in a different type,
      // then an error message is generated.
      void FixType(const ExprFundementalType, bool resetSysDefaulted = true);
      void FixType(const char*, bool resetSysDefaulted = true);
      // Both of these are the same as FixType(const ExprType&) with a different argument

      // API to support the new feature of fixing the type to a set of types instead
      // of just a single type. Note that all the types added must have the same
      // fundemental type. AddFixedType returns true if the new type passes this test 
      // and it was accepted, returns false otherwise.
      int GetNumFixedTypes() const;
      bool AddFixedType(const ExprType&);
      const ExprType* GetArrayType(int which) const;
      const ExprTypeArray& GetFixedTypes() const;

      void JamType(const ExprFundementalType, bool resetStatus = true);
      // Same as JamType(const ExprType&) with a different argument
      void JamType(const ExprType& new_type, bool resetStatus = true);
      // This is the type to assign to the # symbol. Useful only for OUTPUT_EXPR
      // that will have Jammed values. 
      void JamUnits(const char*);
      // Use only after calling JamType which resulted in either EXPR_REAL or
      // EXPR_ANY_REAL. This changes the units without changing the
      // ExprFundementalType.
      void JamAnyRealArrayUnits(const evc_ArrayId&);
      // If the JamType is an EXPR_ARRAY whose data or index type is EXPR_ANY_REAL,
      // and the data or index type of the given evc_ArrayId is EXPR_REAL or
      // EXPR_ANY_REAL, then the units of the evc_ArrayId's data/index type
      // are jammed into this expression's array data/index type as appropriate.
      // This changes the units without changing the ExprFundementalType.
      const ExprType &GetJamType() const;
      void SetPersistance(ExprPersistanceType persist) const;
      // Establish this as a limited persistance expression (unless persist ==
      // PERSIST_NONE, which cancels). See comments under LIMITED_PERSISTANCE. 



      BaseSymbol* GetBaseSymbol() const;
      // Return a pointer to the containing base symbol object.

      bool IsSingleNameReference() const;
      // Return true if this expression contains only one token and that token is a
      // reference to some other expression by name
      bool IsSingleStringLiteral() const;
      // Return true if this expression contains only one token and that token
      // is a string literal.

      void Test (); // Doesn 't exist except in the regression test routines.

      ExprPtr GetExprPtr() const;
      boolean NeedsParse() const;
      boolean NeedsEval(ev_SiteNumber=ev_AllSites) const;
      void SetNeedsEval(boolean dependents_only = FALSE);
      void SetNeedsParse(boolean dependents_only = FALSE);
      // Sets the NEEDS_EVAL bit, and does a MarkDependents(). This is public,
      // because there are times when objects need to tell an expression to
      // reevaluate. If the argument is TRUE, only the dependents's parse/eval status
      // is updated and not itself (added for LTXun01612: array dependent processing).


      void DebugDump( FILE *fout, int indent = 0) const;
      void dbx_DebugDump() const;
      const char *Id() const;
      // Print out debug information regarding this expression (name, address,
      // contents)
      const char *StatusFlagNames() const;
      // For debugging, print all active status flags' names.

      int RenameParameter( const char *old_name, const char *new_name );
      // A Parameter has been renamed - go through this expression, and all direct
      // descendents and modify the input string to reflect this. Returns the
      // number of expressions modified. 


      // 10/2010 SPR130312
      // Called to update all of the expresssions which reference them when
      // BaseSymbols are renamed. Note that this new function was added for this task 
      // so as to distinguish it from the existing RenameParameter for a couple of
      // reasons. First the comment on RenameParameter is wrong -- maybe it was
      // intended to be called when Parameters were renamed, but that is not
      // happening. It does get called from a couple of other contexts and it
      // replaces all occurrences of old_name with new_name. This new function only
      // replaces the name where it occurs in the expr tokens before the first dot.
      // 
      void UpdateNameReferences(const char *oldName, const char *newName, 
                                bool doDependents);


      const ev_SiteNumber* GetSiteList(ev_SiteNumber sn,
                                       ev_SiteNumber buffer[2]) const; // Returns
      // a site list that are appropriate. Almost always, the list has sn as the
      // 1st argument and ev_NoSite (the terminator) as the 2nd site. The only
      // exception is when sn=ev_AllSites, and the expression is MULTI_VALUED,
      // then all LoadedSites are returned. Buffer may or may not be used by this
      // routine, it is needed when the list is 1 long. 

      void SetTransactionCount(TransCounter64);
      TransCounter64 GetTransactionCount() const;
      TransCounter64 GetParseTransactionCount() const;

      boolean Refresh(TransCounter64 old_trans) const;
      void SetBasePointer( const BaseSymbolPtr &base_ptr );
      
      // Attributes are a sytem wide capability. They are used in a two-step
      // sequence. First, a tool calls SetAttribute() - this essentially requests
      // all expr objects that are of that attribute to identify themselves. The
      // tools then use IsAttributeSet() on each expr object to determine if the
      // attribute (specified in SetAttribute) is applicable to this particular
      // expr object. 
      static ExprAttributeType GetAttribute(void);
      void SetAttribute( ExprAttributeType ) const;
      void ResetAttribute(boolean do_window_notify=(boolean)TRUE) const;
      boolean IsAttributeSet()	const;

      // These methods are intended to be used on a per expression object basis to
      // allow a tool to learn more about the object. 

      int NumberDirectAncestors()	const;
      Expr* GetDirectAncestor(int which) const; // pass in 0..NumberDirectAncestors()-1

      int NumberDirectDescendents() const;
      Expr* GetDirectDescendent(int which) const;

      // diana, 9/2012: added to support TestGroup inheritance
      void Inherit(Expr *);
      void Disinherit();
      bool IsInherited() const;
      const Expr* GetInheritsFrom() const;
      void AddInheritsFromMe(Expr*);
      void RemoveInheritsFromMe(Expr*);
      int NumInheritsFromMe() const;
      const Expr* GetInheritsFromMe(int which) const;
      void MakeInheritedValueLocal();
      bool IsValueLocal() const;
      void DoInheritanceBookeepingAfterClone(Expr *clonedFrom);

      void SetAlias(const SharedString *s1,
                    const SharedString *s2 = NULL,
                    const SharedString *s3 = NULL,
		    const SharedString* s4 = NULL,
		    const SharedString* s5 = NULL );
      void RemoveLastAlias();
      int NumNames()	const;
      const char* GetName(int which=0,boolean show_anonymous=(boolean)FALSE)const;
      // Pass in 1..NumNames(). 0 picks the "best" name. show_anonymous is useful
      // in when in an unnamed BaseSymbol object: FALSE means leave field
      // blank. True means use internal name. 
      const char* GetLastAliasName() const;
      // returns last name for current expression. Alias names are needed when
      // multiple named expressions are given same name (as in case of WFTable)
      // Alias names would be created by adding alias names and this method
      // returning the last alias name added


      // Methods dealing with the evaluation mode. This mode is either Lazy or
      // Eager. Lazy means evaluation occurs only when needed. Eager means
      // descendent expressions are re-evaluated whenever any ancestor
      // changes. Lazy means expressions are re-evaluated only when their value is
      // needed. This is a system wide capability (the boolean is stored in the
      // TestProgram object). Lazy & Eager is applicable to tools only, in
      // EV_Exec, Lazy mode is always used. 
      static boolean IsEager();
      static void SetEager();
      static void ResetEager();
      static void StrobePersistance (ExprPersistanceType persist);
      // "Kills" all expression values that have LIMITED_PERSISTANCE
      ExprPersistanceType GetPersistance() const;
      const char* GetPersistanceName() const;
      
      boolean IsConstant() const;
      // Does this value ever change (i.e. is it run-time-variant, volatile, or a
      // descendent from a spec parameter?) 

      void MarkForReduce() const;
      void UnmarkForReduce() const;
      void MarkReducible() const;
      void UnMarkReducible() const;
      void MarkNeedsParse() const;
      void SetRunTimeVariant();
      void ResetRunTimeVariant();

      void SetParentLookupId (int num);
      int GetParentLookupId() const;

      boolean IsRunTimeVariant(boolean CheckSpecs = FALSE) const;
	// The CheckSpecs flag will cause the Expr to also search it's ancestors
	// for a Parameter with the Measure column selected. Since this condition
	// changes as a function of Mask and Category, the question needs to be
	// asked for each FlowNode as part of StoredState generation.

      boolean CheckForMeasure () const;
	// The CheckForMeasure method will recurse through the expression's 
	// ancestors and look for a reference to an expression within a
	// paramter and see if it connects through to the measure expression.

      static Expr *ExprLookup(const char *expr_jname, const Expr *this_ptr = NULL);
      ev_ExprSaveDataPtr SaveState(const ev_ShmDebugInfo&xb);
      void RestoreState(ev_ExprSaveDataPtr);

      const char *GetExprString(ExprFundementalType type) const;
      // Returns the enVision symbol name by which this expression is known or its
      // input string. 

      void Load(const char *string, const char *type, const char *value, ExprStatusType status);

      static void RetryExprLoad(int lastPass = 0);
      // loop through the list of expressions that failed at ascii io load time
      // and try to parse them one more time. Errors in expressions at load time
      // will be printed here. Implemented in 4gl_tools/ObjectProcessor/aio_expr.cxx 

      static void stats(EV_RefString *output = NULL); 
      // Print a bunch of expression information
      // The stats are printed to the output string if it is provided, otherwise to stdout

      static int GetNumberOfExpressions();
      static ExprEnumArray* GetExprEnumList();
      static void DestructEnumList();

      int FlattenRPN(char* buffer, int buffer_size, unsigned int &check_sum) const;

      // For the ExprTable and related classes only.
      void SetExprArrayId(const ExprId&) const;
      void ResolveExpression() const;

      int GetPinTerms(int buffer[][3], int length, char* error_buf=NULL, int error_length=0);
      // Intended to be called only on expressions of type EXPR_PIN. Parses a pin
      // expression into its terms. Succeeds only when each term is either an
      // EVO_Pin or an EVO_PinGroup and they are connected only with '+' or
      // '-'. The caller should allocate buffer, and pass in its length. This
      // routine returns data in buffer, and indicates how many elements in buffer
      // as the return value. Each element in buffer is 3 integers: 
      //     buffer[x][0]: begining offset into the expression string
      //     (as returned by GetString()),
      //     buffer[x][1]: # of characters in that EVO_Pin or EVO_PinGroup
      //     name (use with strncpy()).
      //     buffer[x][2]: +1 indicates a '+', -1 indicates a '-'.
      // A return value of 0 indicates failure. If the caller passes in error_buf
      // (its length should be indicated by the parameter error_length), this
      // routine will sprintf into error_buf a message describing the failure (if
      // error_buf is not large enough, the message will be truncated). 
      
      // The following provide information about the built-in functions callable
      // by the user in an Expr. These do not include the UserFunctions. Not all
      // all internal functions are callable by the user - those not intended for
      // the user are skipped by the following calls. The index argument
      // corresponds for these functions. The first index is 0, successive numbers
      // return successive functions until NULL (indicates there is no
      // coressponding function). There are no holes in the indices. 
      static	const char* GetBuiltInFunction(int index);// The function's name.
      // For use as a hyper-text link into the help document.
      static	int	MaxBuiltInFunctionIndex();


#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS
      // Routines intended to be used by the LoadFields() member function of
      // UserFunctions.
      static double RpnGetDouble (expression_stack*);
      static int RpnGetInt (expression_stack*); /* Use for Integer and enumerations. */
      static unsigned32 RpnGetUnsigned (expression_stack*);
      static evc_Pgid RpnGetPin (expression_stack*);
      static evc_ArrayId RpnGetArrayId (expression_stack*);
      static int32 RpnGetPatternLabel (expression_stack*);
      static const char* RpnGetString (expression_stack*);
      static BaseSymbol* RpnGetObject (expression_stack*); 
      static ExprValueType RpnGet(expression_stack*);
#endif

      const ExprValueType& GetInternalValue (ev_SiteNumber) const;
      void SetStatusFlag(ExprStatusType flag) const;
    
      void ResetStatusFlag(ExprStatusType flag) const;
      boolean IsStatusFlagSet(ExprStatusType flag) const;
      void AddAssignedBy( const Expr &exp ) const;

      void unlinked_user_function( const EVO_UFMidPtr& ptr = EVO_UFMidPtr::SHMNULL());
      // when user function is unlinked

      ExprStatusType GetStatusFlag();

      boolean ReName (const BaseSymbolPtr &base_ptr, 
		      const SharedString *s1,
		      const SharedString *s2 = NULL,
		      const SharedString *s3 = NULL,
		      const SharedString *s4 = NULL,
		      const SharedString *s5 = NULL,
                      bool unnamed = false);
      // ReName requires caution. This function only renames a Named expression to a new
      // name. Other expression which reference this expr (via its old name) are not
      // addressed / nor updated, and become invalid expression. This function returns
      // TRUE when the name was changed.

  // Report a runtime evaluation error where tag is either a tr_err_msg.txt
      // string or it is a printf style format string.  The remaining args will
      // be formatted accordingly.
      static void EvalError(const char* filename, int lineno, Severity severity,const char* tag, ...);

      // Report a parse error where tag is either a tr_err_msg.txt string or it is
      // a printf style format string.  The remaining args will be formatted
      // accordingly.
      static void ParseError(const char* filename, int lineno, Severity severity ,const token_type *, const char* tag, ...);
      //Added a new declaration to enable the function ability to pass
      //va_list as argument
      static void ParseError(const char* filename, int lineno, Severity severity,const token_type *, const char* tag, va_list &args);
      // Error output shall be suspended for all classes of errors that use the 
      // ErrorMgmt module when the SuspendErrorReports member function is called.  Error 
      // reporting is resumed when the ResumeErrorReports member function is called.

      static void SuspendErrorReports();                  // Suspend reporting errors
      static void ResumeErrorReports();                   // Resume reporting errors

      // ObjectAccess Expression support
      // utl_ExprRefPosition is the index into the vector of Expr pointers 
      // that Expression uses to access enVision Expr objects.
      void SetExprRefPosition(unsigned pos) { utl_ExprRefPosition = pos; }
      unsigned GetExprRefPosition() const { return utl_ExprRefPosition; }

      // SPR145634 added an Enable expression on the FlowNode
      // The Test Block had a routine to get its enabled sites and now I needed it
      // for FlowNode. So I added this function so expressions that are used to
      // enable/disable something on a per-site basis could use it
      ev_SiteInfo GetEnabledSites(const ev_SiteInfo &sites) const;

      // Get the privacy flag of the parent object
      stgcore::Privacy GetDerivedPrivacy() const;

   private:
      // The following data members that are "const protected" are marked
      // CP. These data members should be changed only in non-const member
      // functions. Other data members can be changed within const member
      // functions. 

      BaseSymbolPtr my_parent;
      // CP Identifies the object in which this expression is a member (if there
      // is none, then this is SHMNULL). Used primarily to notify the object when
      // the value of the expression has changed.

      ExprId my_expr_id;
      // An index into a symbol table in the BaseSymbol. ExprTable.hxx. For this
      // expression only. Used only if this expression has a name.
      
      sm_chrptr input_str;
      // CP The string entered by the user (the unparsed ASCII expression).
      
      sm_chrptr output_ref_display_str;
      // If set and this is an output ref expr, this string will be returned by
      // DisplayCell instead of the value string

      // This approach encapsulates the allocation and copying API functionality 
      // needed for the RpnNode list. In ObjectStore this will be changed to do a new
      // of a fixed size array of nodes.
      class RpnList {
        private:
          RpnNodePtr list;
          int allocatedSize;
        public:
	  RpnList(): list(), allocatedSize(0) {}
          ~RpnList();
          void Malloc(int numNodes, RpnNode*);
          RpnNode* GetListPtr() const;
          bool HasOneToken() const;
	  const char *to_cmd_line() const { return list.to_cmd_line(); }
          void free() { list.free(); allocatedSize = 0; }

          int Consume(RpnList &other) { 
             list = other.list; 
             allocatedSize = other.allocatedSize;
             other.list.SetNull();
             other.allocatedSize = 0;
             return allocatedSize;
          }
      };

      RpnList rpnList; // The parsed expression (in rpn form).
      
      ExprValueType value;
      // The evaluated value of the expression. May or may not be valid
      // (up-to-date), depending on the status field.

      IntArray pgidValues; // SPR142513 - for EXPR_PIN keep a list of Pgids that 
                                // we don't deallocate/reallocate for every parse
      int nextPgidIndex;   // keep track of which pgid to use next in tr_tree_to_rpn

      int eval_stack_size;  // max size needed for this expr evaluation stack

      ev_SiteExprValues multi_values;

      bool parsed_as_multi;
      bool jammed_as_multi;

      ExprType result_type;
      // CP The type of the final result of the expression. Note that this also
      // determines how to interpret the union in the ExprValueType value -
      // specifically, if the result_type is EXPR_STRING, then the value is an
      // sm_chrptr (and it owns the memory it points to). Change this only with
      // the SetInternalType() routine.

      ExprTypePtr parseType;
      // This is set at parse time only for VALUE_PROMOTION

      ExprTypeArray fixedTypes;
      // added to allow expr to permit a set of fixed types instead of just one

      ExprStatusType status;
      // A collection of flags.

      ExprShallowArray dependents;
      // The other expressions that are dependent upon this one. (e.g. if A=1,
      // B=A, then B is dependent on A). 

      TransCounter64 TransactionCount;
      // Indicates the 'time' of the last change of this expression's value. A
      // system wide transaction counter starts at 0 and increments with every
      // change to any expression. This can be useful to graphics programs that
      // want to know when an expression's value has changed, so they don't have
      // to redraw more then necessary.

      TransCounter64 ParseTransactionCount;
      // Indicates the 'time' of the last change of this expression's string.

      int GenerationCounter;
      // Denotes which generation we are, if we're of a different generation,
      // we need reparse/evaluate

      int userUnitCounter; // need to reparse/evaluate if different counter

      int ghost_pid_index;
      // The ghost process id associated with this shared memory object.
      // Used by evaluate() method to avoid the Cyclic Resolve error, when there is none.

      ExprType jam_type; // CP The type to interpret the # in OUTPUT_EXPRs. 

      ExprPersistanceType persistance_index;
      // CP See comments under LIMITED_PERSISTANCE.
      ExprArray assigned_by;
      // If this expression is the target of any ASSIGN_TO operators (e.g. ->),
      // then this list identifies the expressions that assign to this
      // expression. This is needed so this expression can notify these other
      // expression if this expression changes or goes away.

      ExprId my_expr_array_id;
      // An index into a symbol table in the BaseSymbol. ExprTable.hxx. Used only
      // if this expression is in a named array.

      int ParseStatusLevel;
      // 0 if not defined or parse passes, 1 if parse fails, 2 if que was sent on parse fail

      int GetChangedValueTransactionCount;
      // Indicates the 'time' of the last call to GetChangedValue

      int ParentLookupId;
      // An id that the parent object of the expression can store to be passed back when
      // the object is notified. That number is used to speed up the lookup of the
      // changing expression. It can be a type, an index, or whatever the parent wants.

      ExprDisplayFormat display_format;
      // User configurable units, precision, graphical attributes, etc
      
      // ObjectAccess Expression support
      unsigned utl_ExprRefPosition;

      // If this expr contains a named expression, then this list holds the
      // BaseSymbol that that expr belongs to. This is here so that when this expr
      // reparses or is deleted, it can remove it self from the dependent list in the 
      // objRefExpr of the BaseSymbol where it put itself so that it can be notified
      // when the BaseSymbol is renamed.
      BaseSymbolArray dependentBaseSymbols;

      // Diana, 9/2012: added this in support of TestGroup inheritance
      UTL_InheritanceMgr<Expr, ExprPtr, ExprShallowArray> inheritanceMgr;
      bool valueIsLocal;

      // Diana, 1/2013: added as part of SPR145360
      // These need to be told if the expressions they hold change
      UTL_ExprContextIDArray exprContextTrackers;

      static int mark_count;
      // Used for counting the number of ancestors and descendents.
      static int mark_nesting; // Used for debug only.
      static ev_SiteNumber DisplaySite;
      static ev_ExprDisplayMode DisplayMode;
     //to be used in  Expr Load
      static void AddToList(const Expr *);
      static void RemoveFromList(const Expr *);
      static int FinalPhase;
      
      void ClearFixedTypes();

      boolean NeedsEvalForUpdate(ev_SiteNumber sn) const;
      void internal_UpdateDependents(ev_SiteNumber sn) const;
      void internal_MarkParentChangeEQ( const EVO_Status& status_flags );
      void internal_MarkParentChange( const EVO_Status& status_flags );
      boolean internal_CycleCheck ( const Expr *ptr ) const;
      void internal_CycleClear() const;

      void UpdateArrayDependentExpression(const ExprValueType&, ev_SiteNumber);
    
      boolean InternalValuesCompare (const ExprValueType&, ev_SiteNumber) const;
      boolean InternalValuesCompare (const char *, ev_SiteNumber) const;
      // compare all internal values with the new value. Return false if any of
      // them do not match

      void SetInternalValue ( const ExprValueType &new_value,
                              ev_SiteNumber,
                              boolean update_dependents = (boolean)TRUE) const;
      void SetInternalType( const ExprFundementalType new_type);
      void SetInternalType( const ExprType &new_type);
      void UpdateAnyRealType( const ExprType&);

      boolean DifferentValue(ev_SiteNumber, const ExprValueType&) const;

      void JamInternal(const ExprValueType &newValue,
                       const ExprType &valueType, ev_SiteNumber sn = ev_AllSites,
                       boolean update1 = TRUE, boolean update2 = TRUE,
                       boolean checkPersistence = FALSE);

      boolean Parse (const char *exp,ExprParseModeType) const;
      boolean Reparse (ExprParseModeType) const;
      // Keep the same ASCII string, but reparse it
      void Evaluate (ev_SiteNumber,
                     boolean just_jammed = (boolean)FALSE) const;
      // Re-evaluate the expression. The just_jammed argument should be TRUE only
      // if the expression is an output expression and is has just been jammed
      // (i.e. normally it is FALSE).

      boolean IsCurrentGeneration() const;
      void UpdateGeneration();

      bool IsCurrentUserUnitCount() const;
      void UpdateUserUnitCount();

      void QueueEvent() const; // Notify BaseSymbol via a QueueEvent().

      void MarkDependents ( ExprStatusType st ) const;
      void UnmarkDependents ( ExprStatusType st ) const;
      void WalkDependents (ExprStatusType, boolean mark) const;
      // mark = TRUE means mark, FALSE means Unmark
      void DoTheMark (ExprStatusType status_flag, boolean mark) const;

      // SPR 145561 - add special versions for setting NEEDS_EVAL
      void MarkDependentsNeedsEval(ev_SiteNumber sn);
      void WalkDependentsNeedsEval(ev_SiteNumber sn);
      void DoTheMarkNeedsEval(ev_SiteNumber sn, bool doDependents = true);

      void MarkAncestors ( ExprStatusType ) const;
      void UnmarkAncestors ( ExprStatusType ) const;

      void MarkAssignedBy ( ExprStatusType st ) const;
      void MarkParentChange(const EVO_Status &);
      // Call SetChange() on this expression's parent

      void MarkParentChangedEquation(const char*);

      void AddDependent( const Expr &exp ) const;
      // Add exp as a dependent of this (exp must be in shared memory) 
      void RemoveDependent( const Expr &exp ) const;
      // Remove exp as a dependent of this (exp must be in shared memory) 
      void UpdateDependents(ev_SiteNumber sn = ev_AllSites) const;
      // Re-evaluate or re-parse (as indicated by the status field) all dependents
      // of this (recursively) 
      void RemoveAssignedBy( const Expr &exp ) const;
      boolean CycleCheck() const; // Look for any cycles in the dependency
      // list. TRUE means a cycle was found (an error condition).  

      void PropagateDisplayFormatToDependents(bool formatValueChanged);
      void ClearPropagatedDisplayFormat();
      
      const char *ValueFormat( const ExprValueType &value,
                               ValueDisplayType display,
                               int significant_digits,
                               ev_SiteNumber sn ) const;
      const char *GetDebug() const; // Provides various debugging/status info.


      friend void tr_SetDependentAndParseFlags(Expr *, Expr *, boolean);
      friend boolean tr_SymbolLookup (Expr *, token_type *, boolean);
      friend void tr_tree_to_rpn (token_type *, bool isTreeTop);
      // Acts as a method, however it can't be since this must be called from
      // Yacc, and Yacc is C, not C++. 
      
      // There are several GetValuexxx() methods, all similar but slightly
      // different. double GetValue() and char *GetValue() are intended for
      // external uses (they are public - they are how other SW gets the result of
      // the expression). ExprValueTypeGetValueFast() and ExprValueType
      // GetValueNotify() are intended for internal uses (they are private). These
      // two methods are nearly functionally equivalent, but are optimized
      // differently. GetValueNotify() is intended for UI time usage. It contains
      // WindowNotify object and therefore may minimize the number of XEvents
      // sent, if this expression causes many other expressions to
      // re-evaluate. GetValueFast() can be used in either RunMode or UI Mode, but
      // it doesn't do the WindowNotify object, and therefore may cause more
      // XSendEvents in some situations. 

      const ExprValueType& GetValueFast (ev_SiteNumber) const;
      const ExprValueType& GetValueNotify (ev_SiteNumber) const;

      boolean GetTriggerExprValue() const;
      // Return TRUE if there is an active trigger expression. FALSE means all is
      // ok (either the trigger is not triggered, or there is no trigger).
      void RpnDestroy() const;
      // Free the rpn list (truncate to 0 length). This includes freeing memory
      // (for strings) that tokens use, etc.

      boolean i_ParmRename(const char *old_name, const char *new_name, 
                           bool primaryOnly);
      // Scans through the input string, and and changes all occurances of the
      // old_name to new_name. Returns true if a substitution occurred and FALSE
      // if not. If primaryOnly is true, then only substitutes the primary names it
      // finds, i.e. the part before the first dot, or the names without dots.

      boolean IsInteger(double val) const { return ev_IsInteger(val); };
      boolean IsUnsigned(double val) const { return ev_IsUnsigned(val); };
      // Tests to see if the result of a GetValueFast() is a number with no
      // fractional parts. 

      const char *id() const;

      // Intended for use in TR_DEBUG()s only. Returns a character string that
      // identifies this expr (by address).

      static void IncNumberOfExpressions();
      static void DecNumberOfExpressions();

      void ConvertToMultivalued();
      // Preserves the single-site value into site #1's value.
      void DoTheMultiConversion();
      // does the work on this expression for multisite conversion
      
      void ConvertToSinglevalued();
      // Just resets the status flag, does not clean out the values from
      // the multi-site array. Then notifies dependents

      void AncestorConvertedToSV() ;
      // This is the nofication to dependent that one of its ancestors 
      // converted back to single-value. If it has no other multi-value 
      // ancestors then this one needs to convert back too.

      void SetBaseSymbol(const BaseSymbolPtr&); // Sets (and validates) the parent

      void ResetNeedsEvalFlag();

      // This is called from Parse to see if the parse_type can be promoted into 
      // result_type. If it can then it updates the rpn list so that the value will
      // be promoted and returns true.
      // It also sets the new status flag VALUE_PROMOTION status flag and stores 
      // parse_type into the new member variable parseType. Note that these were
      // added because this was going to be a two step process initially. I decided
      // to keep them for reference (so we know the expr was promoted) but they could 
      // be reclaimed if needed in the future.
      bool DoValuePromotion(const ExprType &expected_type, const ExprType &parse_type);

      // The following are used only for testing.
      void ParseTest (const char *file, int line,
                      const char *input,
                      const char *expected_output);
      friend void eval_test( const char *, int,
                             const char*, double );
      friend void timeit( const char *, int, const char*, float );


      void CopyConstructorBase(const Expr&);
      // Provides the common functionality in the several copy constructors.

      friend class EVO_Parameter;
      // The parameter is a special case class. It is essentially a collection of
      // closely related expressions and it manages information about some of the
      // expressions manually.

      static boolean CheckNonVariableExprs;

      // 1/2013, APR 145360 - support for the new UTL_ExprContextID
      // It needs to walk the RPN list and find all the parameters, I want to let it do
      // that directly.  Also, it needs to add/remove itself from the list of 
      // UTL_ExprContextID the expr is holding so it can notify them when it changes.
      // No one but UTL_ExprContextID should be able to add those to the expr's list
      friend class UTL_ExprContextID;
      void AddExprContext(UTL_ExprContextID*);
      void RemoveExprContext(UTL_ExprContextID*);

      // Consolidate the logic for telling the BaseSymbol about changes:
      void NotifyBaseSymbolOfExprChange(EVO_Status const  &);
};

inline void Expr::
SetTransactionCount(TransCounter64 count)
{
   TransactionCount = count;
}

inline TransCounter64 Expr::
GetTransactionCount() const
{
   tr_assert( TransactionCount.IsValid() );
   return TransactionCount;
}
inline TransCounter64 Expr::
GetParseTransactionCount() const
{
   tr_assert( ParseTransactionCount.IsValid() );
   return ParseTransactionCount;
}

inline void Expr::
SetBasePointer( const BaseSymbolPtr &base_ptr )
{
   my_parent = base_ptr;
}

    
inline ExprPtr Expr::
GetExprPtr() const
{
   return ExprPtr(this);
}

inline const ExprType& Expr::
GetJamType() const
{
   return jam_type;
}


inline boolean Expr::
IsScalar(void) const
   // Expressions is either EXPR_INTEGER or EXPR_REAL or EXPR_ANY_REAL with no
   // exponents 
{
   return result_type.IsScalar();
}

inline boolean Expr::
IsIntegerScalar(void) const
{
   return boolean ( IsScalar() && IsInteger(GetValue()) );
}

inline ExprType& Expr::
GetExprType()
{
   return result_type;
}

inline const ExprType& Expr::
GetExprType() const
{
   return result_type;
}

inline const ExprType& Expr::
GetExprTypeEvaluate()
{
   if (NeedsEval())
      Evaluate(ev_AllSites);
   return result_type;
}

inline void Expr::
SetParentLookupId (int num)
{
    ParentLookupId = num;
}

inline int Expr::
GetParentLookupId() const
{
    return ParentLookupId;
}

inline const ExprType& Expr::
GetExprTypeParse()
{
   if (NeedsParse())
     Reparse((GetProcessType() == EXPR_PROC_EXEC)  ?  PARSE_RUN  :  PARSE_UI);
   return result_type;
}

/* *****************************************************************************
   ev_ExprTransport class

   Used to transport the input and output of an expression to the Ev_exec
   process for processing so User Functions can be used for debug and
   characterization rusults. This will be needed for the expressionTool
   in the mixed signal interfaces.
   ***************************************************************************** */

class ev_ExprTransport : public BaseSharedObject {
  public:
	ev_ExprTransport ();
	~ev_ExprTransport ();

	void SetString (const char *);		/* Input string for expression action */
	const char *GetString () const;

	void SetExpr (Expr *);			/* Actual expression to operate on */
	Expr *GetExpr () const;

	Expr *GetResult () const;		/* Results of expression evaluate, kept in
						   another expression so the user expression
						   can be a volatile and the tool can get
						   a result without causing it to re evaluate. 
						   Execute will generate this so it can return
						   a NULL. */

	boolean Execute ();			/* If EV_TOOLS, then this will call Ev_exec */
  private:
	sm_chrptr Str;
	ExprPtr UserExpr;
	ExprPtr ResultExpr;
};

/***************************************************************************
			the ev_ArrayOfExpr class

	An array of Exprs - each expression in the array may be referred
	to from other expressions.
 ***************************************************************************/
class ev_ArrayOfExpr
   : public BaseSharedObject
{
   public:
      ev_ArrayOfExpr(int first_index, int length, const ExprType &new_type, BaseSymbol*,
                     const SharedString *s1 = NULL, const SharedString *s2=NULL, const SharedString *s3=NULL,
		     const SharedString *s4=NULL, const SharedString *s5=NULL);
      ev_ArrayOfExpr(int first_index, int length, ExprFundementalType new_type, BaseSymbol*,
                     const SharedString *s1 = NULL, const SharedString *s2=NULL, const SharedString *s3=NULL,
		     const SharedString *s4=NULL, const SharedString *s5=NULL);
      ev_ArrayOfExpr(const ev_ArrayOfExpr&, BaseSymbol*,
                     const SharedString *s1 = NULL, const SharedString *s2=NULL, const SharedString *s3=NULL,
		     const SharedString *s4=NULL, const SharedString *s5=NULL);
      ev_ArrayOfExpr(int first_index, int length, const ExprType &new_type, BaseSymbol*,
                     const char* filename, int line);
      ev_ArrayOfExpr(int first_index, int length, ExprFundementalType new_type, BaseSymbol*,
                     const char* filename, int line);
      // Use for un-named arrays.
      ev_ArrayOfExpr(const ev_ArrayOfExpr&, BaseSymbol*,
                     const char* filename, int line);
      // Use for un-named arrays.

      ~ev_ArrayOfExpr();
      int	GetMin() const { return MinIndex; };
      int	GetLen() const { return Length; };
      void Resize(int newLen) { Array.PreSize(newLen-1); Length = newLen; }
      int	LargestDefined() const; // added to fix spr.0857, 5-11-93 VG
      const ExprType& GetType() const { return Type; }
      ExprType& GetType() { return Type; }
      void ChangeType(const ExprType& new_type);
      BaseSymbol* GetBaseSymbol() { return base_symbol_ptr.dref(); };
      // These routines don't change the array size, or other elements in the
      // array.
      Expr* GetElement(int index) const;
      void SetElement(int index, Expr*);
      void RemoveElement(int index);

      // These routines insert by moving all higher elements up one, and move all
      // higher elements down one for delete.
      void InsertElement(int index, Expr*);
      void DeleteElement(int index);

      void DebugDump(FILE *fout=stderr, int line=0) const;
   private:
      int MinIndex;
      int Length;
      ExprType Type;
      ExprArray Array;
      ExprId expr_id;
      BaseSymbolPtr base_symbol_ptr;
      ev_ArrayOfExpr();
      ev_ArrayOfExpr(const ev_ArrayOfExpr&);
      ev_ArrayOfExpr& operator=(const ev_ArrayOfExpr&);
};



// These classes hold the cache of Expr or ev_ArrayOfExpr that are the expressions in 
// the UTest block cells for the arguments of the block's exec object.
class EV_ExprParamCacheEntry : public BaseSharedObject
{
   public:
      // This identifies whether each parameter is an expr or an ev_ArrayOfExpr.
      enum ParamType { 
         PARAM_IS_NOTHING,
         PARAM_IS_EXPR,
         PARAM_IS_ARRAY
      };

      EV_ExprParamCacheEntry();
      EV_ExprParamCacheEntry(Expr *expr);
      EV_ExprParamCacheEntry(ev_ArrayOfExpr *arrayOf);

      ~EV_ExprParamCacheEntry();  // does a Zap(true)

      bool IsExpr() const;
      bool IsArray() const;
      void SetIsExpr();
      void SetIsArray();

      Expr* GetExpr() const;
      ev_ArrayOfExpr* GetArrayOfExpr() const;
      void PutExpr(Expr *expr);
      void PutArrayOfExpr(ev_ArrayOfExpr *arrayOf);

      // Sets paramType to NONE, deletes the name, and sets the Ptr to NULL
      // Deletes the param itself only if deleteParam is true
      void Zap(bool deleteParam);


   private:
      ParamType type;
      BaseSharedObjectPtr param;

      // Copy ctor and op= not implemented
      EV_ExprParamCacheEntry(const EV_ExprParamCacheEntry&);
      EV_ExprParamCacheEntry operator=(const EV_ExprParamCacheEntry&);
};

typedef BaseSharedShmP<EV_ExprParamCacheEntry> EV_ExprParamCacheEntryPtr;
typedef BaseSharedShm1D<EV_ExprParamCacheEntry> EV_ExprParamCacheEntryArray;


// this is an array of the cache entry class above
// consumer at time of this writing is UTM_ParameterCache member of UTL_TMBaseExec
// which is the manager and executor of the Test block's exec object
class EV_ExprParamCache : public BaseSharedObject
{
   public:
      EV_ExprParamCache(int startSize = 0);
      ~EV_ExprParamCache();  // does a Zap(true)

      int GetNumEntries() const { return maxFilledIndex + 1; }

      bool ParamIsExpr(int) const;
      bool ParamIsArray(int) const;
      void SetParamIsExpr(int);
      void SetParamIsArray(int);

      Expr* GetExpr(int) const;
      ev_ArrayOfExpr* GetArrayOfExpr(int) const;
      void PutExpr(Expr *expr, int);
      void PutArrayOfExpr(ev_ArrayOfExpr *arrayOf, int);

      // deletes the array storage -- does not delete the elements themselves unless
      // deleteElements is true.
      void Zap(bool deleteElements);

   private:
      int maxFilledIndex;
      EV_ExprParamCacheEntryArray cache;

      void MakeNewEntry(int index);

      // Default copy constructor and Assignment operator (Not implemented)
      EV_ExprParamCache (const EV_ExprParamCache &other);
      EV_ExprParamCache &operator= (const EV_ExprParamCache &other);
};



/***************************************************************************
			ExprEnum procedures

 ***************************************************************************/
enum ev_ExprEnumType { NotDefined, SystemDefined, UserDefined };

void ev_EnumInit (const char *file_name, ev_ExprEnumType et=NotDefined);/* Load enumerations from all file_name that occur in PATH */
int ev_EnumNumberOfTypes();
const char *ev_EnumTypeName( int enum_index );		/* Enumeration types start at 0 */
int ev_EnumNumberOfElements( int enum_index );	/* How many for this enumeration type? */
const char *ev_EnumGetElement( int enum_index, int element_index );	/* Returns the element name only */
const char *ev_EnumGetFullElement( int enum_index, int element_index ); /* Returns the element name
							prepended with the enumeration type name. */
int ev_EnumGetValue ( int enum_index, int element_index );
int ev_EnumLookup (const char*enum_string, int &enum_index);	/* enum_string is in form of type:element,
							   returns the value for the element, and
							   stuffs enum_index. */
int ev_EnumElementLookup (int enum_index, const char *element_string, int &element_index);
/* Find the element named element_string in the
						   the enumeration type indicated by enum_index.
						    Return the value. */

int ev_EnumTypeLookup( const char *type_name );	/* Returns enum_index */
int ev_EnumValueLookup(int enum_index, int value); /* Search for the element with the indicated value. Return its index. */
int ev_EnumCreateType( const char *type_name, int max_number_of_elements, 
                       ev_ExprEnumType et=NotDefined, const char *file_name = NULL,
                       const char *lib_name = NULL);
void ev_EnumAddElement( int enum_index, const char *element_name, int element_value );

ev_ExprEnumType ev_EnumGetType(int enum_index);

// just like ev_EnumTypeLookup above but will return the index of both valid and
// invalid entries and sets the is_valid arg to indicate which this is
int ev_EnumTypeLookup( const char *type_name, bool &is_valid );

const char* ev_EnumGetFileName(int enum_index);
const char* ev_EnumGetLibName(int enum_index);

void ev_EnumIncrRefCount(int enum_index);
int ev_EnumDecrRefCount(int enum_index);
void ev_EnumAddClientExpr(int enum_index, Expr *expr);
void ev_EnumRemoveClientExpr(int enum_index, const Expr *expr);

void ev_EnumRemoveType(int enum_index);
bool ev_EnumReloadType(int enum_index, int max_number_of_elements, ev_ExprEnumType et,
                       const char *file_name, const char *lib_name, bool resetRefCount);

/***************************************************************************
			Instant Expressions
 ***************************************************************************/
// sn is usually an active site
boolean InstantExpr( const char *expr, const ExprType &, double& result,
                     char *result_str = NULL, int result_str_len = 200,
                     ev_SiteNumber sn = 1 );
/* A non-persistant expression. The char *expression is parsed
				 *	and immediately evaluated. The result is returned in
				 *	two forms (corresponding with the Expr::GetValue() and
				 *	Expr::GetValue(NATURAL_FORMAT). The result of the function
				 *	is TRUE if parsing was successful, FALSE if errors were
				 *	encountered. Pass in EXPR_ANY (as ExprType) if you don't care
				 *	about the what type the expression evaluates to.
				 *	NOTE: the caller should have enough memory allocated in
				 *		result_str. (Normally the result_str will require
				 *		only dozen or so bytes. However, if the type is
				 *		STRING, there is no limit on the string length).
				 *		If result_str is passed in NULL, then the string
				 *		representation of the result is ignored.
				 */

/*-------------------------------------------
        Expr::SetStatusFlag()
  -------------------------------------------*/
inline void Expr::
SetStatusFlag (ExprStatusType flag)
const
{
   Expr *const non_const_this = (Expr *) this;
   non_const_this -> status = ExprStatusType (status | flag);
};

/*-------------------------------------------
        Expr::ResetStatusFlag()
  -------------------------------------------*/
inline void Expr::
ResetStatusFlag (ExprStatusType flag) const
{
   Expr *const non_const_this = (Expr *) this;
   non_const_this -> status   = ExprStatusType (status & ~flag);
};

/*-------------------------------------------
        Expr::IsStatusFlagSet()
  -------------------------------------------*/
inline boolean Expr::
IsStatusFlagSet (ExprStatusType flag) const
{
   return boolean ((status & flag) != 0);
};

/*-------------------------------------------
        Expr::GetStatusFlag()
  -------------------------------------------*/
inline ExprStatusType Expr::
GetStatusFlag() 
{
   return status;
}

inline void Expr::
MarkDependents ( ExprStatusType st ) const
{
   // Set the status flag on all my dependents (recursively).
   // The inline segment is a speed optimization.
   if(dependents.GetSize()
      || IsStatusFlagSet(HAS_ASSIGN_TO))
   {
      WalkDependents( st, (boolean)TRUE );
   }
}

inline void Expr::MarkDependentsNeedsEval(ev_SiteNumber sn)
{
   if(dependents.GetSize()
      || IsStatusFlagSet(HAS_ASSIGN_TO))
   {
     WalkDependentsNeedsEval(sn);
   }
}

inline void Expr::
UnmarkDependents ( ExprStatusType st ) const
{
   WalkDependents(st,(boolean)FALSE);
}

inline boolean Expr::
NeedsParse() const
{
   return IsStatusFlagSet( NEEDS_PARSE ) || !IsCurrentGeneration() || !IsCurrentUserUnitCount();
}

inline boolean Expr::
Refresh(TransCounter64 old_trans) const
{
   // Indicate, to a UI display, whether this expression's value should be
   // redisplayed (has it changed since it was previfously
   // displayed?). Intended usage:
   // 1) tool displays all expressions.
   // 2) tool calls ev_ExprGetTransactionCount() and stores value.
   // 3) after other system activity, tool calls Refresh() for each expr,
   //    passing in the value from step #2.
   // 4) Tool again calls ev_ExprGetTransactionCount() and stores value.
   // 5) and so on.
   return boolean((GetTransactionCount() >= old_trans)
                  || IsStatusFlagSet(VOLATILE_EXPR)
                  || NeedsEval());
}

inline void Expr::
MarkForReduce() const
{
   SetStatusFlag(REDUCE_MARK);
   MarkDependents(REDUCE_MARK);
}

inline void Expr::
UnmarkForReduce() const
{
   ResetStatusFlag(ExprStatusType(REDUCE_MARK | REDUCIBLE));
   UnmarkDependents(ExprStatusType(REDUCE_MARK | REDUCIBLE));
}

inline void Expr::
MarkReducible() const
{
   SetStatusFlag(REDUCIBLE);
   MarkDependents(REDUCIBLE);
}

inline void Expr::
UnMarkReducible() const
{
   ResetStatusFlag(REDUCIBLE);
   UnmarkDependents(REDUCIBLE);
}

inline void Expr::
MarkNeedsParse() const
{
   SetStatusFlag(NEEDS_PARSE);
   MarkDependents(NEEDS_PARSE);
}

inline void Expr::
SetRunTimeVariant()
{
   SetStatusFlag(ExprStatusType(RUN_TIME_VARIANT | FIXED_RUNTIME_VARIANT));
   MarkDependents(RUN_TIME_VARIANT);
}

inline void Expr::
ResetRunTimeVariant()
{
   ResetStatusFlag(RUN_TIME_VARIANT);
   UnmarkDependents(RUN_TIME_VARIANT);
}


