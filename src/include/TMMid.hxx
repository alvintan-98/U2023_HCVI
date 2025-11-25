#ifndef TMMID_HXX
#define TMMID_HXX

/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: TMMid.hxx - Header file for the Mid for Test Methods.

        Created: Don Organ  June 4, 1992 - basically broke out from the
		previous Mid.hxx.

 ***************************************************************************/

#include <TMBaseMid.hxx>
#include <BaseSharedObject.hxx>
#include <VirtArray.h>

#define EVM_VARIANCE_CHECKED 0x1
#define EVM_INVARIANT        0x2
#define EVM_PCHECK_PASSING   0x4
#define EVM_DURING_PCHECK    0x8
#define EVM_CALIBRATION_MID  0x10

class MethodStatusType {
public:
    MethodStatusType ();
    ~MethodStatusType ();

    boolean VarianceChecked () const;
    boolean Invariant () const;
    void SetInvariant (boolean invariant);
    void ClearInvariant ();


    void SetMethodStatus (unsigned32 status);
    void ResetMethodStatus (unsigned32 status);
    void ResetColumnMethodStatus (int col, unsigned32 status);
    unsigned32 GetMethodStatus () const;

    boolean IsCalMethod () const;
    void SetCalMethod ();

private:
    unsigned32 MethodStatus;
    VIntArray PerColumnMethodStatus;

    MethodStatusType (const MethodStatusType &other);			// Not implemented
    MethodStatusType &operator= (const MethodStatusType &other);	// Not implemented
};

/*****************************************************************************************************
				evm_BaseTestMethod
 *****************************************************************************************************/
#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
class evm_BaseTestMethod : public evm_BaseTMMethod
#else
class evm_BaseTestMethod
#endif
{
  public:
    
    enum TMFunction {		/* A set of bit-flags to indicate which entry points are being defined
				   by the user in the TestMethod.  Be sure to also update the
				   Name() and related stuff in TMMid.cxx */
	PROGRAM_LOAD	=0x0001,
	PROGRAM_UNLOAD	=0x0002,
	PROCESS_START	=0x0004,
	PROCESS_END	=0x0008,
	RESET_RECOVER	=0x0010,
	EXECUTE		=0x0020,
	STARTUP		=0x0040,
	PARAMCHECK	=0x0080,
	RESET		=0x0100,
	RELEASE		=0x0200,
	HELP		=0x0400,
	MAKE_READY	=0x0800,
	RT_PARAMCHECK	=0x1000,
        EXECUTE_PHASE   =0x2000,
	END_FUNCTIONS	=0x4000
    };
    struct TMfunction_names_struct {                                                           
	evm_BaseTestMethod::TMFunction function;               
	const char *name;                                                                           
	const char *function_name;                                               
	const char *prototype_name;                          
	const char *func_definition;                                           
    } ;
    static TMfunction_names_struct *function_names;

    enum EVt_MethodStages {
	EVt_PRE_SETUP,
	EVt_POST_ON_DEMAND,
	EVt_POST_ON_LOAD,
        EVt_INITIALIZE,      // Initialize was called from TestTool
        EVt_UTEST_EXECUTE    // Single node execution of a UTest from TestTool
    };
    static EVt_MethodStages current_stage;
    
    static	const char*	Name(TMFunction);		/* Gives name of the enumeration. Error if more than one flag is set. */
    static	const char*	FunctionName(TMFunction);	/* Gives name of the user-definable function. Error if more than one flag is set. */
    static	const char*	PrototypeName(TMFunction, const char* indent, const char* result_type, const char* conv_func);/* Gives C++ prototype. Error if more than one flag is set. */
    static	const char*	FunctionDefinition(TMFunction, const char* class_name, const char* result_type);/*Similar to PrototypeName(), but gives the actual definition used in cxx file */
    static	int		NumOfFlags();		/* How many of the bit flags exist. */
    static	int		NumOfFlagsSet(TMFunction);/* How many of the bit flags are set. */
    
    /* Returns the indicated single flag. 0 returns 1st, etc.  max legal which if NumOfFlagsSet() -1. 0 is returned on error. */
    static TMFunction GetFlag (int which) {
	return (((which >= 0) && (which < NumOfFlags ())) ?
		function_names[which].function :
		TMFunction (0));
    };                                     /* GetFlag() */
    
    static	int		Which(TMFunction);	/* Which bit flag is this Function? Return -1 if more than one flag is set. */
    static	boolean		IsFlagSet(TMFunction, int which);
    static	void		SetFlag(TMFunction&, int which);
    
    
#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
    evm_BaseTestMethod();
      virtual ~evm_BaseTestMethod( void );
    
    /* Any of the following virtual functions may be defined in the derived class's TestMethod. These
       correspond to the flags in enum Function. */
    virtual	evm_ReturnValue	ExecuteWrapper(void);
    virtual	evm_ReturnValue	ExecutePhaseWrapper(int);
    virtual	void		StartUp(void);
    virtual	boolean		ParamCheck(void);	/* True means all is OK. False means error. */
    virtual	evm_ReturnValue RTParamCheck(boolean &);
    virtual	void		Reset(void);
    virtual	void		Release(void);
    virtual	void		Help(void);
    virtual	void		MakeReady(EVt_MethodStages stage);
    
    /* The following virtual functions must be defined by Method Tool (reside in the Mid) */
    virtual void DebugDump(FILE *fout=stderr,int indent=0);
    virtual void LoadFields(Shmptr1dArray&) = 0;
    virtual void UnLoadFields(Shmptr1dArray&) = 0;

    // these versions of Load/UnLoad fields are only defined in methods that have
    // column support for ConcurrentTest - note that I could not just overload
    // Load/UnLoadFields because that would cause virtual hiding errors in existing tests
    virtual void LoadFieldsPerColumn(Shmptr1dArray&, int) { }
    virtual void UnLoadFieldsPerColumn(Shmptr1dArray&, int) { }

    // Add version of these with column number for LTXun09062.
    // I'm not making this pure virtual because I don't want existing
    // test methods or methods without the new action arg to have to
    // define this. Also not naming it "Load/UnLoadFields" for same reason
    // since there's already a virtual function with that name, overloading
    // it with an additional arg would still require all existing subclasses
    // to define it.
    virtual void LoadColumn(Shmptr1dArray &args, int column);
    virtual void UnLoadColumn(Shmptr1dArray &args, int column);

    virtual boolean LoadByColumn();

    boolean VarianceChecked() const
        { return MethodStatusObj.VarianceChecked (); }
    boolean Invariant() const
        { return MethodStatusObj.Invariant (); }
    void SetInvariant (boolean invariant);
    void ClearInvariant();

    boolean AreLoadedSites (ev_SiteInfo& sites) { return (sites == LoadedSites); }
    void SetLoadedSites (ev_SiteInfo& sites) { LoadedSites.SetSite(sites); }
    void ClearLoadedSites() { LoadedSites.RemoveSite(LoadedSites); }

    boolean AreInitSites (ev_SiteInfo& sites) { return ((sites&InitSites) == sites); }
    void AddInitSites (ev_SiteInfo& sites) { InitSites.AddSite(sites); }
    void ClearInitSites() { InitSites.RemoveSite(InitSites); }

    void SetCalMethod();

  private:
    MethodStatusType MethodStatusObj;
    ev_SiteInfo LoadedSites;
    ev_SiteInfo InitSites;

#endif
}; /* class evm_BaseTestMethod */

/***************************************************************************************
				evmTMMidData
 ***************************************************************************************/


#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
class evm_TMMidData : public evm_TMBaseMidData
{
   public:
    evm_TMMidData(	const char*	name,
			int		rev,
			const char*	file,
			const char*	date,
			const char*	descr,
			const ExprFundementalType fund_type,
			const char*	type,
			EV_Enum*	elist,
			int		elist_size,
			EV_MidParam*	plist,
			int		plist_size,
			const char*	icon_file,
			const EVM_FocusCal,
			const char**	column_titles,
			int		num_columns,
			evm_BaseTestMethod::TMFunction,
			const char*	filter,
			method_siteType ms_type,			
	                const char*     build_info,
                        TM_Condition the_tm_cond = ARG_SWITCH,
                        bool hasColumnSupport = false,
                        int numPhases = 0);
      // test method condition defaults to the original which has argument
      // switch,  instead of enhanced which allow condition visibility, so that
      // we don't need to update all the original test method.  The new test
      // method will always have this argument as VISIBILITY.
    
    int		GetNumColumns()			{ return NumColumns; };
    const char*	GetColTitle(int index)		{ return ColTitle[index]; };
    
    evm_BaseTestMethod::TMFunction GetFunctionFlags()	{ return FunctionFlags; };
    int		NumOfFlagsSet()			{ return evm_BaseTestMethod::NumOfFlagsSet(FunctionFlags); };
    evm_BaseTestMethod::TMFunction GetFunctionFlag(int which) { return evm_BaseTestMethod::GetFlag(which); };

    bool HasColumnSupport() const { return ColumnSupport; }
  
// remove SJ 1-14-94
//    evm_BaseTestMethod* GetMethodPtr()		{ return (evm_BaseTestMethod*) evm_TMBaseMidData::GetMethodPtr(); };
    
    virtual void DebugDump(FILE *fout=stderr, int indent=0);
    virtual boolean InstallIntoSharedMemory();
    virtual boolean VerifySharedMemory();
    
    virtual ev_type	GetType()			{ return EV_MID_TEST_METHOD; };

  private:
    const char**			ColTitle;
    int				NumColumns;
    evm_BaseTestMethod::TMFunction	FunctionFlags;

    // these refer to the ConcurrentTest column support and phases
    bool ColumnSupport;
};
#endif

#endif
