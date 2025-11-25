#ifndef MID_HXX
#define MID_HXX

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module:
		Mid.hxx

	Created:
		Michael D. Carney	4/17/90

		Mar, 1994  Revised by Shelley Jeng
	Purpose:
		This is the header file which describes all of the basic
		data structures to support the Method Interface Definition.

// 03-08-01 JT  Add wrapper class for EV_ArrayArg to be used by template class
//              only to avoid template database and allow access to protected
//              function in EV_ArrayArg
// 05/01/02 JT. Redefinition of limit structure
 ***************************************************************************/

/*****************************************************************************************************
				Include Files
*****************************************************************************************************/
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#include <primitives.h>
#include <tr_typedefs.h>
#include <expr.hxx>
#include <PrimitiveArrays.hxx>

#include <Chrptr1dArray.hxx>

#if (PHASE_EXEC_LIB || PHASE_EXEC_TOOLS)
#include <evc_Pgid.hxx>
#include <Multi_evc_Pgid.hxx>
#include <evc_ArrayId.hxx>
#endif

#include <Multisite.hxx>
#include <Multi_Boolean.hxx>
#include <Multi_Float.hxx>
#include <Multi_Double.hxx>
#include <Multi_Int32.hxx>
#include <Multi_Str.hxx>
#include <pointer_base.hxx>
#include <Pgid.hxx>

class EV_ParamTest;
class EV_FuncTest;
class ev_ArrayOfTAMidParam;

/*****************************************************************************************************
				ev_MethodType
 *****************************************************************************************************/



enum ev_MethodType {
	EV_FIRST_METHOD_TYPE,
	EV_TEST_METHOD,
	EV_USER_FUNCTION,
	EV_DLOG_FORMATING,
	EV_MICRO_FLOW_METHOD,
	EV_EXT_INTERFACE,
	EV_LAST_METHOD_TYPE
};
const char* Name(ev_MethodType);

enum TM_Condition
{
   ARG_SWITCH,
   VISIBILITY
};

/*****************************************************************************************************
				Miscellaneous typedefs and defines.
 *****************************************************************************************************/

// Support to allow versioning of API updates
// If you change external C++ APIs such as the evc_ classes you should increment the API revisions. If
// the API_MAJOR is less than the release you are working on, move it up to be the same major release
// you are on. The API_MINOR should always increment (don't reset it) to give our customers the best
// shot at using a single variable.
#define EV_API_MAJOR 15
#define EV_API_MINOR 1

#define MAX_NUM_OF_PARAMS 20
#define MAX_NUM_OF_ENUMS 100
#define NUM_OF_MIDS 2000
#define NO_LOCAL_MID -1

#define ENHANCED_TM_START_REV  7
#define DEFAULT_TM_REV         6
#define DEFAULT_TM_CONDITION   ((DEFAULT_TM_REV < ENHANCED_TM_START_REV) ? ARG_SWITCH : VISIBILITY)

enum ParamStatus {

// Note that params whose SWITCH flags are set must be of type boolean.

	EVM_IS_NOTHING	    = 0x0,
	EVM_IS_REQUIRED	    = 0x1,
	EVM_IS_EXPR	    = 0x2,
	EVM_IS_INPUT	    = 0x4,
	EVM_IS_ARRAY	    = 0x8,
	EVM_IS_ACTION	    = 0x10,  // added for LTXun09062
	EVM_NORM_SWITCH	    = 0x20,
	EVM_NORM	    = 0x40,
	EVM_DEBUG_SWITCH    = 0x80,
	EVM_DEBUG	    = 0x100,
	EVM_CHAR_SWITCH	    = 0x200,
	EVM_CHAR	    = 0x400,
    	EVM_HIDDEN	    = 0x800,
	EVM_IS_MULTI_VALUED = 0x1000, 
	EVM_CADENCE_REQ	    = 0x2000,	// required parameter for cadence support
	// Addition of EVM_IS_ACTION for LTXun09062 bumped bits out
	// and just add zeros to the rest of these.
        EVM_IS_STRUCT       = 0x4000, // treated like an expression JT
        EVM_VISIBLE         = 0x8000, // has visible capability condition
	EVM_USR_DEF0_SWITCH = 0x10000,
	EVM_USR_DEF0	    = 0x20000,
	EVM_USR_DEF1_SWITCH = 0x40000,
	EVM_USR_DEF1	    = 0x80000,
	EVM_USR_DEF2_SWITCH = 0x100000,
	EVM_USR_DEF2	    = 0x200000,
	EVM_USR_DEF3_SWITCH = 0x400000,
	EVM_USR_DEF3	    = 0x800000,
	EVM_USR_DEF4_SWITCH = 0x1000000,
	EVM_USR_DEF4	    = 0x2000000,
	EVM_USR_DEF5_SWITCH = 0x4000000,
	EVM_USR_DEF5	    = 0x8000000,
	EVM_USR_DEF6_SWITCH = 0x10000000,
	EVM_USR_DEF6	    = 0x20000000,
	EVM_USR_DEF7_SWITCH = 0x40000000,
	EVM_USR_DEF7	    = 0x80000000
};



struct EV_EnumPair {
	const char *Name;
	int Value;
};


struct EV_Enum {
	const char *Name;
	EV_EnumPair *Pair;
	int num_of_pairs;
};

enum method_siteType
{
    SINGLE_SITE_METHOD = 100 ,
    MULTI_SITE_METHOD,
    SINGLE_RESULT_MULTI_SITE_METHOD
};

/*****************************************************************************************************
				Argument array support
 *****************************************************************************************************/

#define UNIT_LEN   16

class EV_ArrayArg {
  protected:
    int32 PhysicalSize;
    int32 NumOfElements;
    boolean IsIn;
    void* array;
    boolean MultiValued;

    boolean Internal_Alloc(int32 num_of_elements, int32 size_of_element);
			// returns whether or not new memory was allocated

    void* GetArray() {return array;}
    
    friend class EVO_Test;

  public:
    EV_ArrayArg();
    virtual ~EV_ArrayArg();
    void Free() {};
    void Init() {};
    boolean IsInput()          {return IsIn;}
    int32   GetNumOfElements() {return NumOfElements;}

    void    SetNumOfElements(int number);

    virtual void Alloc(int32 number_of_elements) = 0;
    virtual void MultiAlloc(int32 number_of_elements) = 0;
    boolean IsMultiValued() const;
    virtual void delete_array() = 0;  // subclasses need to do the delete since they know the type
};

class EV_FloatArray : public EV_ArrayArg 
{
  protected:
    char** unit;
  public:
    EV_FloatArray() : EV_ArrayArg() {unit = NULL;};
    ~EV_FloatArray();
    void Alloc(int num_of_elements);
    void MultiAlloc(int num_of_elements);    
    
    tr_float_t*     GetArray()      {return     (tr_float_t*) EV_ArrayArg::GetArray();}
    ev_multi_float* GetMultiArray() {return (ev_multi_float*) EV_ArrayArg::GetArray();}

    void            SetUnit(int , const char* );
    const char**    GetUnit() const {return (const char**) unit;}

    void delete_array();
};

class EV_IntArray : public EV_ArrayArg 
{
  public:
    EV_IntArray() : EV_ArrayArg() {};
    ~EV_IntArray() { delete_array(); };
    void Alloc(int num_of_elements);
    void MultiAlloc(int num_of_elements);
    
    int32*          GetArray()      {return          (int32*) EV_ArrayArg::GetArray();}
    ev_multi_int32* GetMultiArray() {return (ev_multi_int32*) EV_ArrayArg::GetArray();}
    void delete_array();
};
#if (PHASE_EXEC_LIB || PHASE_EXEC_TOOLS)
class EV_PinArray : public EV_ArrayArg 
{
  public:
    EV_PinArray() : EV_ArrayArg() {};
    ~EV_PinArray() { delete_array(); };
    void Alloc(int num_of_elements);
    void MultiAlloc(int);
    
    evc_Pgid*          GetArray()     {return          (evc_Pgid*) EV_ArrayArg::GetArray();}
    ev_multi_evc_Pgid* GetMultiArray(){return (ev_multi_evc_Pgid*) EV_ArrayArg::GetArray();}
    void delete_array();
};


class EV_ArrayIdArray : public EV_ArrayArg 
{
  public:
    EV_ArrayIdArray() : EV_ArrayArg() {};
    ~EV_ArrayIdArray() { delete_array(); };
    void Alloc(int num_of_elements);
    void MultiAlloc(int);
    
    evc_ArrayId* GetArray() {return (evc_ArrayId*) EV_ArrayArg::GetArray();}

    // There is not really a separate type for MultiSite arrays
    // because the evc_ArrayId class itself handles that.
    // This class is a simple subclass of evc_ArrayId defined
    // later in this file whose default constructor sets
    // up the evc_ArrayId for multisite.

    ev_multi_evc_ArrayId* GetMultiArray() 
                                   {return (ev_multi_evc_ArrayId*) EV_ArrayArg::GetArray();}
    void delete_array();

};

// A base class for EV_ParamTestArray template and is derived from
// EV_ArrayArg so that we are able to access protected function.  However, this
// class is very vulnerable.  Must be very careful when using it since we
// literally make the GetArray and Internal_Alloc unprotected. CAREFUL
class EV_ParamTestArrayBase : public EV_ArrayArg
{
   public:
      EV_ParamTestArrayBase( void ) : EV_ArrayArg() {};
      ~EV_ParamTestArrayBase( void ) {};
      void Alloc( int ) {};
      void MultiAlloc( int ) {};
      boolean Alloc( int num_of_elements, int the_size )
            { // never intend to initialize! Caller should initialize after call
               return( EV_ArrayArg::Internal_Alloc( num_of_elements, the_size ));
            }
      void* GetArray()
            { return EV_ArrayArg::GetArray(); }
      void delete_array() {};  // dont' do anything here, call the right delete_array in the derived class destructor
};


#endif

class EV_ObjectArray : public EV_ArrayArg 
{
  public:
    EV_ObjectArray() : EV_ArrayArg() {};
    ~EV_ObjectArray() { delete_array(); };
    void Alloc(int num_of_elements);
    void MultiAlloc(int) {};    
    
    BaseSymbol** GetArray() {return (BaseSymbol**) EV_ArrayArg::GetArray();}
    void delete_array();
};

class EV_StringArray : public EV_ArrayArg 
{
  protected:
    int32 string_length;

  public:
    EV_StringArray() : EV_ArrayArg() {};
    ~EV_StringArray() { delete_array(); };
    void Alloc (int num_of_elements) { Alloc (num_of_elements, 128); };
    void Alloc(int num_of_elements, int string_length);
				  //void MultiAlloc (int num_of_elements) { MultiAlloc (num_of_elements, 128); };
				  //void MultiAlloc(int num_of_elements, int
				  //string_length);
    void MultiAlloc (int) {};    
    
    char** GetArray()           {return (char**) EV_ArrayArg::GetArray();}
    char*  GetString(int which) {return (char*)  (GetArray()[which]);}

				  //ev_multi_ev_char_ptr *GetMultiArray();
				  //char *GetString(int which, int site);
    // this class works for input only. Why? if for output also, who free the memory?
    //    void strcpy(char *str, int which);
    int strlen(int which);
				  //int strlen(int which, int site);    

    void delete_array();
};

class EV_ArgStrArray : public EV_ArrayArg
{
   public:
      EV_ArgStrArray( void ) : EV_ArrayArg() {}
      ~EV_ArgStrArray( void ) { delete_array(); };

      void Alloc( int the_elements );
      void MultiAlloc( int the_elements );

      EV_String*          GetArray( void );
      ev_multi_str*       GetMultiArray( void );
      void delete_array();
}; // class EV_ArgStrArray */

// This class is only used for EXPR_ANY_REAL non-array case
class EV_Float
{
  protected:
    tr_float_t fval;
    char      unit[UNIT_LEN];
  public:
    EV_Float();
    EV_Float (double f);
    EV_Float (const EV_Float& f);
    const char* GetUnit() const;
    operator double () const               {return fval;};
    EV_Float& operator=(double f)          {fval = f;  return *this;};
    EV_Float& operator=(const EV_Float& f) {fval = (double)f;  return *this;};
    const EV_Float& operator+=(double& f)  {fval += f; return *this;};
    const EV_Float& operator-=(double& f)  {fval -= f; return *this;}; 
    const EV_Float& operator*=(double& f)  {fval *= f; return *this;};
    const EV_Float& operator/=(double& f)  {fval /= f; return *this;};
};

class EV_multi_Float
{
  protected:
    ev_multi_float fval;
    char      unit[UNIT_LEN];
  public:
    EV_multi_Float();
    EV_multi_Float (float f);
    EV_multi_Float (const EV_multi_Float& f);
    EV_multi_Float (ev_multi_float f);
    const char* GetUnit() const;
    operator float () const;
    operator double () const
    {
	return (double) operator float();
    }
    EV_multi_Float& operator=(float f)
    {
	fval[1]	= f;  return *this;
    }
    EV_multi_Float& operator=(const ev_multi_float& f)
    {
	fval = f;  return *this;
    }
    EV_multi_Float& operator=(const EV_multi_Float& f)
    {
	fval = f.fval;  return *this;
    }
    float& operator[](ev_SiteNumber index)
    {
	return (fval[index]);
    }
    const EV_multi_Float& operator+=(double& f)
    {
	fval[1]	+= f;
	return *this;
    }
    const EV_multi_Float& operator-=(double& f)
    {
	fval[1]	-= f;
	return *this;
    }
    const EV_multi_Float& operator*=(double& f)
    {
	fval[1]	*= f;
	return *this;
    }
    const EV_multi_Float& operator/=(double& f)
    {
	fval[1]	/= f;
	return *this;
    }
    const ev_multi_float& GetMultiFloat() const
    {
	return fval;
    }
    void LoadedSitesDebugDump(FILE*fout=stderr,
			      unsigned int indent = 0,
			      const char* filter  = NULL) const
    {
	fval.LoadedSitesDebugDump(fout,indent,filter, TYPE_FLOAT);
    }
};



/**********************************************************************************
			ParamUnion
 **********************************************************************************/

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
class evm_ReturnValue
{
  public:
    enum union_type
    {
	IsDouble,
        IsInt,
        IsString,
        IsAnyFloat,
        IsPgid,
        IsArrayId,
        IsMultiArrayId,
        IsMultiFloat,
        IsMultiInt,
        IsMultiInt32,
	IsAnyMultiFloat,
        IsMultiBoolean,
	IsMultiString,
	IsNone
    };

    evm_ReturnValue();

    ~evm_ReturnValue()
    {
	if (type == IsString)
	    if (sval)
		free(sval);
    }
    evm_ReturnValue(double dd);

    evm_ReturnValue(int ii);

    evm_ReturnValue(long ii);

    evm_ReturnValue(const char*);
      evm_ReturnValue( const EV_String& the_str );

    evm_ReturnValue(const EV_Float& ff);

    evm_ReturnValue(const evc_Pgid& pgid);
	
    evm_ReturnValue(const evc_ArrayId& arrId);

    evm_ReturnValue(const ev_multi_evc_ArrayId& arrId);

    evm_ReturnValue(const ev_multi_float& ms_f);

    //evm_ReturnValue(const ev_multi_int32& ms_i);

    evm_ReturnValue(const ev_multi_boolean& ms_b);
    
    evm_ReturnValue(const ev_multi_int32& ms_i);

    // Moved this to cxx file
    evm_ReturnValue(const EV_multi_Float& ms_ff);
    evm_ReturnValue(const ev_multi_str& ms_s);
      
    evm_ReturnValue& operator=(const evm_ReturnValue& rv);
    evm_ReturnValue(const evm_ReturnValue&);
    union_type	GetType() const
    {
	return type;
    }
    const char*	GetResult() const;
    double GetDouble() const
    {
	return dval;
    }
    int GetInt() const
    {
	return ival;
    }
    int GetInt32() const
    {
	return i32val;
    }
    const char* GetString() const
    {
	return sval;
    }
    double GetFloat() const
    {
	return dval;
    }
    EV_Pgid GetPgid() const
    {
	return pval;
    }
    evc_ArrayId GetArrayId() const
    {
	return aval;
    }
    const char* GetUnit() const
    {
	return unit;
    }
    double GetDouble(ev_SiteNumber site) const
    {
	return mfval.GetValue(site);
    }
    int	GetInt(ev_SiteNumber site) const
    {
	return mival.GetValue(site);
    }
    int	GetInt32(ev_SiteNumber site) const
    {
	return mi32val.GetValue(site);
    }
    double GetFloat(ev_SiteNumber site) const
    {
	return mfval.GetValue(site);
    }
      const char* GetString( ev_SiteNumber site ) const
      {
	 return mstrval.GetValue( site ).getString();
      }
      
    boolean GetBoolean (ev_SiteNumber site) const
    {
	return mbolval.GetValue(site);
    }
    evc_ArrayId GetArrayId(ev_SiteNumber) const
    {
	return evc_ArrayId(maval);
    }
    ev_multi_evc_ArrayId GetMultiArrayId() const
    {
	return maval;
    }
    boolean IsMultiValued() const
    {
	return boolean((type == IsMultiFloat)
		       || (type == IsMultiInt)
		       || (type == IsMultiInt32)
		       || (type == IsAnyMultiFloat)
	               || (type == IsMultiBoolean)
		       || (type == IsMultiString)
                       || (type == IsMultiArrayId));
    }

    void SetExprValue(Expr* value) const;
    void SetExprValue(Expr* value, const ev_SiteInfo &UpdateSites) const;

  private:
    union_type type;
    double dval;
    int ival;
    int32 i32val;
    EV_Pgid pval;
    evc_ArrayId aval;
    ev_multi_evc_ArrayId maval;
    ev_multi_float mfval;
    ev_multi_int32 mival;
    ev_multi_int32 mi32val;
    ev_multi_boolean mbolval;
    ev_multi_str mstrval;
    char* sval;
    
    char ValueBuf[sizeof(ev_multi_double)];
			// This is done to kludge a union, because c++ doesn't
			// allow classes with constructors to be inside of
			// unions. 
    char unit[UNIT_LEN];
};	/* class evm_ReturnValue */


/*****************************************************************************************************
				EV_MidParam
 *****************************************************************************************************/


class EV_MidParam {
  public:
    EV_MidParam(	const char* name,
			const char* descript,
			ExprFundementalType type,
			const char* unit,
			unsigned32 status_flags,
			const char* default_arg,
			const char* condition,
			ev_type object_type = EV_NOTHING,
			int min_index = 0,
			int length = 0, 
			const char *file = NULL,
			int line = -1,
                        ExprFundementalType test_type = EXPR_NONE );
    ExprFundementalType GetType()	{ return Type; };
    unsigned32	GetStatusFlags(){ return StatusFlags; };
    ev_type		GetObjType()	{ return ObjType; };
    int		GetMinIndex()	{ return MinIndex; };
      ExprFundementalType GetTestType() { return TestType; };
      
  public:	/* Should change to private in the future - when all users have changed. (DVO - 6/8/92) */
    const char*	Name;
    const char*	Descript;
    ExprFundementalType Type;
    const char*	Unit;
    unsigned32	StatusFlags;
    const char*	Default;
    const char* Condition;
    
    ev_type		ObjType; // only valid if type of parameter is ARG_OBJECT, or ARG_OBJECT_ARRAY
    int		MinIndex;
    int		Length; // these are only valid if the IS_ARRAY status bit is set.

      // only valid if type of parameter is ARG_TYPE_PARAMETRIC_TEST. Can only
      // be EXPR_INTEGER, EXPR_REAL or EXPR_ANY_REAL.  Unit for EXPR_REAL and
      // EXPR_ANY_REAL is save in Unit.
      ExprFundementalType TestType;
};
#endif



/*****************************************************************************************************
				FundementalMid
 *****************************************************************************************************/
	/* All objects derived from this class exists in EV_Exec's process memory (i.e. not shared memory). */
#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
class evm_FundementalMid
{
  public:
    enum Mid_Action {
	Mid_No_Action,
	Mid_CheckBuildInfomation,       // This action will check the build consistancy
	Mid_InstallIntoSharedMemory,
	Mid_VerifySharedMemory,
	Mid_DebugDump,
	Mid_ProgramLoad,
	Mid_ProgramUnLoad,
	Mid_ProcessStart,
	Mid_ProcessEnd,
	Mid_ResetRecover,
	Mid_Last_Action
    };
    static boolean		Valid (Mid_Action);
    static const char*	Name(Mid_Action);
    static evm_FundementalMid* GetMid(int index);
    static	int		FirstSupportedRev(Mid_Action);
    static	int		LastSupportedRev(Mid_Action);
    static	void		DoAction(Mid_Action, boolean IamEIMProc = FALSE);
    
    evm_FundementalMid(ev_MethodType type, int class_rev);
    ev_MethodType		GetMethodType();
    int			        GetClassRevision();

    virtual ~evm_FundementalMid() {}
    virtual const char*         GetBuildInfo()                  = 0;
    virtual const char*         CompileDate() const             = 0;    
    virtual void                DebugDump(FILE *fout=stderr, int indent=0);
    virtual boolean             CheckBuildInfomation()          = 0;
    virtual boolean		InstallIntoSharedMemory()	= 0;
    virtual boolean		VerifySharedMemory()	        = 0;
    virtual void	        ProgramLoadWrapper();
    virtual void	        ProgramUnLoadWrapper();
    virtual void	        ProcessStartWrapper();
    virtual void	        ProcessEndWrapper();
    virtual void	        ResetRecoverWrapper();
    
    virtual	const char*	GetName()	= 0;
    virtual	ev_type		GetType()	= 0;

      static int total_mids( void ) { return MidIndex; }

      // JT 06-18-98
      // for getting selected Cadence Modules information from .mods thru .mid
#ifdef UNUSED_CADENCE
      virtual int CadenceModuleSelect( int& ) const { return 0; }
#endif // UNUSED_CADENCE
      virtual const char* ModuleName( int ) const { return NULL; }
      virtual int32 CheckSum( void ) const { return 0; }
      
  protected:
    static evm_FundementalMid* MidTable[NUM_OF_MIDS];
    static	int		MidIndex;

    static	boolean		PerformMidAction(boolean, evm_FundementalMid *);
    
    
  private:
    ev_MethodType	MethodType;	/* A tag field - the type of this mid (TestMethod, UserFunction, etc.) */
    int		ClassRevision;	/* Version of the Mid (changed by LTX as Mids are maintained). */
    
    
    static boolean DoSuppress;

}; /* class evm_FundementalMid */


/*****************************************************************************************************
				Base Mid Data
 *****************************************************************************************************/
	/* All objects derived from this class exists in EV_Exec's process memory (i.e. not shared memory). */
class EVO_BaseMid;
class evm_BaseMethod;
class evm_BaseMidData : public evm_FundementalMid
{
   public:
    evm_BaseMidData(ev_MethodType,
		    int		class_rev,
		    const char*	name,
		    int		rev,
		    const char*	file,
		    const char*	date,
		    const char*	descr,
		    ExprFundementalType fund_type,
		    const char*	type,
		    EV_Enum*	elist,
		    int		elist_size,
		    EV_MidParam*	plist,
		    int		plist_size,
		    const char* filter	   = NULL,
		    method_siteType ms_type = SINGLE_SITE_METHOD,
		    const char* build_info = ev_GetBuildId(),
                    TM_Condition the_tm_cond = DEFAULT_TM_CONDITION,
                    int numPhases = 0 );
      // test method condition defaults to the original which has argument
      // switch,  instead of enhanced which allow condition visibility, so that
      // we don't need to update all the original test method.  The new test
      // method will always have this argument as VISIBILITY.

    virtual ~evm_BaseMidData();

    virtual void               DebugDump(FILE *fout=stderr, int indent=0);
    virtual boolean            CheckBuildInfomation();    
    virtual const char*        CompileDate() const          = 0;

    virtual evm_BaseMethod*    CreateMethodObject() = 0;
    
    virtual const char*GetName()	{ return Name; };
    int		GetUserRevision()	{ return UserRevision; };
    const char*	GetFile()		{ return ( File ? File : "" ); };
    const char*	GetDate()		{ return Date; };
    const char*	GetDescript()		{ return Descript; };
    const char*	GetFlavorFilter()	{ return FlavorFilter; };
    method_siteType GetMethodSiteType() { return MethodSiteType; };
    const char* GetBuildInfo()          { return BuildInfo; } ;

    ExprFundementalType	GetResultType()	{ return ResultType; };
    const char*	GetResultUnit()		{ return ResultUnit; };
    int		GetNumOfEnums()		{ return NumOfEnums; };
    EV_Enum*	GetEnumList()		{ return EnumList; };
    
    int		GetNumOfParams()	{ return NumOfParams; };
    EV_MidParam*	GetParamList()		{ return Param; };

      void	   SetSMMidPtr( EVO_BaseMid* the_mid ) { SM_Mid_ptr = the_mid; }
      EVO_BaseMid* get_SMMidPtr( void ) const   { return SM_Mid_ptr; }
      void         zap_SMMidPtr( void );

      int    location_in_table( void ) const    { return my_location; }

      void*  get_dll_handle( void ) const       { return my_dll_handle; }
      void   set_dll_handle( void* the_handle ) { my_dll_handle = the_handle; }

      void        set_dll_path( const char* the_dll_path );
      const char* get_dll_path( void )
            { return ( my_dll_path ? my_dll_path : "" ); }

      void set_tm_condition( TM_Condition the_tm_condition )
            { my_tm_condition = the_tm_condition; }
      TM_Condition get_tm_condition() { return my_tm_condition; }
      int NumPhases() const { return Phases; }

      void  set_save_as_extref( void )      { my_save_as_extref = 1; }
      void  reset_save_as_extref( void )    { my_save_as_extref = 0; }
      int   to_save_as_extref( void ) const { return my_save_as_extref; }

      int   add_method_address( const evm_BaseMethod* the_ptr );
      void  remove_method_address( const evm_BaseMethod* the_ptr );
      evm_BaseMethod* get_method_address( int the_index );

      static void squeeze( void );
      void destroy( void );

  private:
    
    const char*	Name;
    int		UserRevision;		/* Increment whenever TestMethod programmer makes a change. */
    char*	File;
    const char*	Date;
    const char*	Descript;
    
    ExprFundementalType ResultType;
    const char*	ResultUnit; // the result is ALWAYS an expression!!!!
    
    EV_Enum*	EnumList;
    int		NumOfEnums;
    
    EV_MidParam*	Param;
    int		NumOfParams;

    EVO_BaseMid*	SM_Mid_ptr;		/* Pointer to the mid in shared memory. */
    const char*	FlavorFilter;
    method_siteType MethodSiteType;
    const char* BuildInfo;
      int   my_location;
      void* my_dll_handle;
      char* my_dll_path;

      TM_Condition my_tm_condition; // ARG_SWITCH or VISIBILITY
      int Phases;

      // an indication whether to save as ext ref.  This variable is required
      // because when linking/unlinking, the information in gone in evo_mid.
      int   my_save_as_extref;

      PointerKeeper<evm_BaseMethod>* my_method_address;

    evm_BaseMidData();			/* Do not use */
    evm_BaseMidData(evm_BaseMidData&);	/* Do not use */
    evm_BaseMidData& operator=(evm_BaseMidData&);		/* Do not use */
};

#endif

/*****************************************************************************************************
				Method Classes
 *****************************************************************************************************/
#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM

class evm_FundementalMethod
{
	public:
		evm_FundementalMethod(ev_MethodType type, int version) : Type(type), Version(version) {};

		ev_MethodType	GetType()	{ return Type; };
		int		GetVersion()	{ return Version; };

	private:
		ev_MethodType	Type;
		int		Version;	/* Version of the class for Type. */

}; /* class evm_FundementalMethod */
class evm_MethodPtrRec;
class evm_BaseMethod : public evm_FundementalMethod
{
  public:
    evm_BaseMethod(ev_MethodType type, int version);
    
      virtual ~evm_BaseMethod();

    virtual     void    SetEVMMidDataPtr (evm_BaseMidData* ptr) { MidDataPtr = ptr;};
    virtual     evm_BaseMidData*    GetEVMMidDataPtr ()         { return MidDataPtr;};
    virtual     const char*         GetName() const;
    virtual	void	DebugDump(FILE *fout=stderr, int indent=0);
    
    void set_methodptr_rec( evm_MethodPtrRec * the_ptr );

    void SetUserRevision (int rev) { my_user_revision = rev; }
    int  GetUserRevision() const   { return my_user_revision; }

    static	const char*Indent(int indent);
  private:
    evm_BaseMidData* MidDataPtr;
    evm_MethodPtrRec* my_methodptr_record_address;
    int my_user_revision;
}; /* class evm_BaseMethod */

class evm_BaseMethod1dArray
{
  private:
    evm_BaseMethod** array;
    int real_array_size;
    int total_array_size;
    int increment_size;
  public:
    evm_BaseMethod1dArray (int start_array_size = 3, int incre_size = 1);
    ~evm_BaseMethod1dArray();

    int  GetArraySize() const;
    void PutPtr (evm_BaseMethod* ptr, int index=-1);

    evm_BaseMethod* GetPtr (int index) const;
    evm_BaseMethod* &operator[](int index); 

}; /* class evm_BaseMethod1dArray */

#endif

namespace UTL{
    class TMFamily;
    class DatalogMethod;
}

class evm_BaseMethod;
class evm_MethodPtrRec : public BaseSharedObject
{
  private:
    int Lghost_pid_index;        // local ghost pid index

    BaseSymbolPtr mid_ptr;       // these point to an EVO_BaseMid (in shared memory)
    void *method_void_ptr;       // and an evm_BaseMethod (in virtual memory) when
                                 // the session uses the legacy enVision test methods
                                 // and to their new counterparts in Unison
                                 // These two pointers have to be synchronous

    boolean dirty;               // indicator to method_ptr that args might
                                 // have changed

    bool dirty_locked;           // diana, 5/2011: If we are in a ParamCheck/Initialize
                                 // execution flow, and if the cache loading for 
                                 // ParamCheck reparses/reevaluates an expr, and if 
                                 // we are at a breakpoint in the IDE, with the 
                                 // semaphore released, TestTool will refresh and 
                                 // params that are not parsing will reparse again and
                                 // it will sneak in and the resulting SetExprChange
                                 // will set the flag back to dirty and then 
                                 // the call to Initialize will fail. Use this locking
                                 // mechanism to prevent that.


    // internal helper for casting the void* properly
    evm_BaseMethod* GetBaseMethodPtr();
    UTL::TMFamily* GetTmFamilyPtr();
    UTL::DatalogMethod *GetDatalogPtr();

    // called by PutMidPtr and PutUtlMidPtr -- I don't want to just change the API
    // of PutMidPtr to take a BaseSymbolPtr because only the respective mid
    // classes are permitted
    void PutBaseSymbolPtr(const BaseSymbolPtr&);
  
  public:

    evm_MethodPtrRec();
    ~evm_MethodPtrRec();
    evm_MethodPtrRec (const evm_MethodPtrRec&) : BaseSharedObject(){};
    void PutLghostPidIndex (int pid);
    int  GetLghostPidIndex ();
    void PutMidPtr(const EVO_BaseMidPtr& mid);
    const EVO_BaseMidPtr& GetMidPtr() const;

    // Returns true if this evm_MethodPtrRec holds a legacy test method, microflow
    // or a user function, When this is false, GetMidPtr and GetMethodPtr return NULL.
    bool IsaEvoBaseMid() const;

    // Returns true if this evm_MethodPtrRec holds a Unison test method
    // When this is false, GetUtlMidPtr and GetUtlMethodPtr return NULL.
    bool IsaUtlTMFamily() const;
    const UTL_TMFamilyPtr& GetUtlMidPtr() const;
    bool IsaUtlDatalogMethod() const;
    void PutUtlDatalogPtr(const UTL_DatalogMethodPtr& mid);
    const UTL_DatalogMethodPtr& GetUtlDatalogMethodPtr() const;

    // this version is so I can generalize some of the code in the FlowNode
    // the BaseSymbol passed in must either be a EVO_TMMid or a UTL_TMFamily
    void PutTestMethodPtr(const BaseSymbolPtr& mid);
  
    boolean IsDirty() const { return dirty; }
    void SetDirty (boolean is_dirty = ev_True);
    void LockDirtyFlag (bool lock = true) { dirty_locked = lock; }

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
    evm_BaseMethod* GetMethodPtr ();
    UTL::TMFamily* GetUtlMethodPtr ();
    UTL::DatalogMethod* GetUtlDatalogPtr ();
    void DeleteMethodPtr ();

    // If this is a Datalog rec, delete&clear the method_void_ptr and clear the mid_ptr:
    void ClearUtlDatalogMethodPtr();
    // If this is a Datalog rec, delete&clear the method_void_ptr:
    void DeleteUtlDatalogPtr();
#endif

      void zap_method_ptr( void ) { method_void_ptr = 0; }
}; /* class evm_MethodPtrRec */


// For the maintainance issue : define the function prototypes
// which are used in the TestMethods' LoadFields() and UnLoadFields(). - SJ 07/18/94
#if (PHASE_EXEC_LIB || PHASE_EXEC_TOOLS)
extern int initialize_array_args (EV_ArrayArg& array, const ev_ArrayOfExpr* shm_array);
extern void load_float_array_args (EV_FloatArray& array, const ev_ArrayOfExpr* shm_array, boolean input, ExprFundementalType expr_type, ExprValueConversionFn = NULL, int column = -1);
extern void load_int_array_args (EV_IntArray& array, const ev_ArrayOfExpr* shm_array, boolean input, int column = -1);
extern void load_str_array_args (EV_ArgStrArray& the_array, const ev_ArrayOfExpr* shm_array, boolean input, int column = -1);
extern void load_obj_array_args (EV_ObjectArray& array, ev_ArrayOfSymbols* shm_array, boolean input, int column = -1);
extern void load_int_arg (int& arg, const Expr* expr);
extern void load_bool_arg (boolean& arg, const Expr* expr);
extern void load_str_arg( EV_String& the_str, const Expr* the_expr );
extern void load_pin_arg (evc_Pgid& arg, const Expr* expr);
extern void unload_int_array_args (EV_IntArray& array, ev_ArrayOfExpr* shm_array, int column = -1);
/* The lib functions which used for the Multi-Site */
extern void ev_ms_unload_int32_arg (const ev_multi_int32& arg, Expr* expr);
//extern void ev_ms_unload_str_arg (const char* arg, Expr* expr);
#endif
#endif
