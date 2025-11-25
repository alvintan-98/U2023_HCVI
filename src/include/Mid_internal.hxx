#if !defined(MID_INTERNAL_HXX)
#define MID_INTERNAL_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: Mid_internal.hxx - Header file for the Mid stuff that does
			not need to be seen by test methods.

	Created: Don Organ  June 5, 1992

 ***************************************************************************/

#include <Mid.hxx>
#include <SharedString.hxx>

#include <array_typedefs.hxx>
/*****************************************************************************************************
				Parameters
 *****************************************************************************************************/
	/* This is the data structure in the Mid that describes to enVision, what the arguments
		of this TestMethod are. This data structure lives in shared memory.
	 */

class EVO_SharedMidParam : public BaseSharedObject
{
  private:
    SharedString Name;
    sm_chrptr Descript;
    sm_chrptr Default;
    sm_chrptr Condition;

    ExprType Type;

      // this is for used with the basic c++ data type.  Because it is just a
      // string to tell the basic data type, has nothing to do with the
      // expression itself, so it is not part of ExprType when setting unit.
      sm_chrptr my_basic_type;
      // this is only valid when Type of the parameter is EXPR_PARAMETRIC_TYPE
      // and the type of the test structure can be one of these --
      // EXPR_INTERGER, EXPR_REAL or EXPR_ANY_REAL.
      ExprType my_test_type;

    unsigned32 StatusFlags;
    ev_type ObjType;
    // this is only valid if the ExprFundementalType for this SharedMidParam is 
    // ARG_OBJECT, or ARG_OBJECT_ARRAY
    int MinIndex;
    int Length;
    // these are only valid fields if the IS_ARRAY status bit is set.

    const char *PrintStatus();
  public:
    EVO_SharedMidParam(unsigned32 status);
    ~EVO_SharedMidParam();

    unsigned32 GetStatus() { return StatusFlags; }
    boolean IsStatusSet(unsigned32 status) const {return boolean((StatusFlags & status) != 0); }
    // checks to see if a set of status is set in the StatusFlags field

    void PutName(const char *name);
    const char *GetName();

    void PutDescript(const char *descript);

    void PutExprType(const ExprType& type);
    const ExprType& GetExprType();

      void PutExprTestType( const ExprType& type );
      const ExprType& GetExprTestType();

    void PutUnit(const char *unit);
    const char *GetUnit();

    void PutObjType(ev_type type);
    ev_type GetObjType();

    void PutDefault(const char *deflt);
    const char *GetDefault();

    void PutCondition(const char *condition);
    void PutMin(int min);
    void PutLen(int max);
    int GetLen();
    // these deal with the MinIndex, and MaxIndex fields, which are used only if this
    // parameter is an array.

    void DebugDump(FILE *file = stderr, int indent = 0)const;

};


/*****************************************************************************************************
				EVO_BaseMid
 *****************************************************************************************************/
	/* This object lives in shared memory. It is copied over from the evm_BaseMidData when EV_Exec
		begins. */


class evm_BaseMidData;
#include <ShmBaseMid.hxx>
class EVO_BaseMid : public ShmBaseMid /* SHOULD BE AN ABSTRACT CLASS */
{
  public:
    static const char* LTX_DIAGS;


    EVO_BaseMid(evm_BaseMidData &mid, ev_type);
    EVO_BaseMid(const char* name, ev_type);
    
    ~EVO_BaseMid();

    int GetNumOfArgs() const;
    const char *GetArgName(int ii) const;
    const char *GetArgUnit(int ii) const;
    const char *GetArgDefault(int ii) const;

    // for the following two, the argument must be an array.
    int GetArgMinIndex(int ii) const;
    int GetArgLength(int ii) const;
	
    boolean IsStatusSet(int ii, unsigned32 status) const;
    unsigned32 GetStatus(int ii) const;

      ExprType GetArgType(int ii) const;
      ExprType GetArgTestType( int ii ) const; // only for Parametric test

    evm_BaseMidData* GetMidPtr() const
        { return MidPtr; }


    // returns TRUE if a Cadence method or Cadence routine is not callable
    // from enVision, either because it does not exist, something is wrong
    // with it (compile error in the signature), or it contains argument types
    // that enVision does not support in expressions (such as boolean arrays)

    evm_BaseMethod* CreateMethodObject() const;
    
    ev_type GetObjType(int ii) const;

    ExprFundementalType GetResultType() const;
    const char *GetResultUnit() const;
    // Result is always an expr
    ExprType&	GetResultExprType() { return ResultType; };

    method_siteType GetMethodSiteType() const { return MethodSiteType;};
    
    const char*	GetSourceFile()		const;
    const char*	GetMidDate()		const;
    const char*	GetMethodDate()		const;
    int		GetUserRevision()	const;
    void	SetUserRevision(int);
      TM_Condition Get_TM_Condition() const { return my_tm_condition; }
      void Set_TM_Condition( TM_Condition the_tm_cond )
            { my_tm_condition = the_tm_cond; }
      
    void	ZapMidPtr()			{ MidPtr = NULL; };
    void	SetMidPtr(evm_BaseMidData* ptr)	{ MidPtr = ptr; };

//       const char* get_dll_path( void ) const;
//       void        set_dll_path( const char* the_path );
//       int         linking_status( void ) const { return my_link_status; }
//       void        link_method( void )      { my_link_status = 1; }
//       void        unlink_method( void )    { my_link_status = -1; }
//       void        done_link_method( void ) { my_link_status = 0; }

    void        SyncToMidData(evm_BaseMidData* mid_ptr);
      // JT 06-18-98 to handle selected Cadence Modules information
      const char*   get_module_name( int the_index ) const;
      void          delete_all_module_name( void );
      int           get_total_modules( void ) const;
    int NumPhases() const { return Phases; }

      
  protected:
    virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0, const char* selector = NULL) const;
    virtual void ResyncToProcId__vtl(int) {};

  private:
        evm_BaseMidData* MidPtr;
    
    ExprType ResultType;

    EVO_SharedMidParamArray FormalArgs;
    // These should be only values of type ExprFundementalType

    sm_chrptr	SourceFile;
    sm_chrptr	MidDate;
    sm_chrptr	MethodDate;
    int		UserRevision;
      TM_Condition my_tm_condition;
    method_siteType MethodSiteType;

      // JT 06-18-98 for selected Cadence Modules information
      Chrptr1dArray my_modules; // names of selected modules only
      int32         my_checksum; // checksum of all selected modules
    unsigned32 my_arg_status; // bits set for all arguments
    unsigned32 my_mid_status; // bits set for this mid
    int Phases;
      
};


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif
