#ifndef UFMID_HXX
#define UFMID_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: UFMid.hxx - Header file for the Mid for User Functions.

        Created: Don Organ  June 4, 1992

 ***************************************************************************/

#include <Mid.hxx>

/*****************************************************************************************************
				evm_BaseUFMethod
 *****************************************************************************************************/

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
class evm_BaseUFMethod
  : public evm_BaseMethod
#else
class evm_BaseUFMethod
#endif
{
  public:
    enum UFFunction {			/* Bit flags to indicate which entry points are
                                           are being defined in the UserFunction. */
        PROGRAM_LOAD	= 1,
        PROGRAM_UNLOAD	= 2,
        PROCESS_START	= 4,
        PROCESS_END	= 8,
        RESET_RECOVER	=16,
        EXECUTE		=32,
        END_FUNCTIONS	=64
    };

    struct UFfunction_names_struct {
        evm_BaseUFMethod::UFFunction function;
        const char *name;
        const char *function_name;
        const char *prototype_name;
        const char *func_definition;
    };
    static UFfunction_names_struct *function_names;

    static	const char*	Name(UFFunction);		/* Gives name of the enumeration. Error if more than one flag is set. */
    static	const char*	FunctionName(UFFunction);	/* Gives name of the user-definable function. Error if more than one flag is set. */
    static	const char*	PrototypeName(UFFunction, const char* indent, const char* result_type, const char* conv_func);/* Gives C++ prototype. Error if more than one flag is set. */
    static	const char*	FunctionDefinition(UFFunction, const char* class_name, const char* result_type);/*Similar to PrototypeName(), but gives the actual definition to use in the .cxx file */
    static	int		NumOfFlags();		/* How many of the bit flags exist. */
    static	int		NumOfFlagsSet(UFFunction);/* How many of the bit flags are set. */

    static UFFunction GetFlag (int which) {
        return (((which >= 0) && (which < NumOfFlags ())) ?
                function_names[which].function :
                UFFunction (0));
    };				       /* GetFlag() */
    /* Returns the indicated single flag. 0 returns 1st, etc.  max legal which if NumOfFlagsSet() -1. 0 is returned on error. */
    static	int		Which(UFFunction);	/* Which bit flag is this Function? Return -1 if more than one flag is set. */
    static	boolean		IsFlagSet(UFFunction, int which);
    static	void		SetFlag(UFFunction&, int which);



#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
    evm_BaseUFMethod();
      virtual ~evm_BaseUFMethod( void );

    /* The following virtual function should be defined in the derived class's User Function. */
    virtual evm_ReturnValue ExecuteWrapper(void);

    /* The following virtual functions must be defined by Method Tool (reside in the Mid) */
    virtual	void		DebugDump(FILE *fout=stderr,int indent=0);
    virtual	void		LoadFields(expression_stack*)			= 0;

    void			SetReturnValue(const evm_ReturnValue& rv)	{ ReturnValue = rv; };
    const evm_ReturnValue&	GetReturnValue()				{ return ReturnValue; };
  private:
    evm_ReturnValue	ReturnValue;
	
#endif
};	/* class evm_BaseUFMethod */

/*****************************************************************************************************
				evm_UFMidData
 *****************************************************************************************************/
#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
class evm_UFMidData : public evm_BaseMidData
{
  public:
    evm_UFMidData(  const char*     name,
		    int             rev,
		    const char*     file,
		    const char*     date,
		    const char*     descr,
		    ExprFundementalType fund_type,
		    const char*     type,
		    EV_Enum*        elist,
		    int             elist_size,
		    EV_MidParam*    plist,
		    int             plist_size,
		    evm_BaseUFMethod::UFFunction,
		    const char*	filter,
		    method_siteType ms_type,		    
		    const char* build_info );

    evm_BaseUFMethod::UFFunction GetFunctionFlags()	{ return FunctionFlags; };
    int 		NumOfFlagsSet()			{ return evm_BaseUFMethod::NumOfFlagsSet(FunctionFlags) ; };
    evm_BaseUFMethod::UFFunction GetFunctionFlag(int which) { return evm_BaseUFMethod::GetFlag(which); };



    virtual void DebugDump(FILE *fout=stderr, int indent=0);
    virtual boolean InstallIntoSharedMemory();
    virtual boolean VerifySharedMemory();
    
    virtual ev_type GetType()               { return EV_MID_USER_FUNC; };


  private:
    evm_BaseUFMethod::UFFunction	FunctionFlags;
};
#endif


//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif
