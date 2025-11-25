#ifndef UFMID_INTERNAL_HXX
#define UFMID_INTERNAL_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: UFMid_internal.hxx - Header file for the User Function
			Mid stuff that does not need to be seen by
			customers.

	Created: Don Organ  June 5, 1992

 ***************************************************************************/

#include <UFMid.hxx>
#include <Mid_internal.hxx>

/************************************************************************************
				EVO_UFMid
 ************************************************************************************/

class evm_UFMidData;
class EVO_UFMid
  : public EVO_BaseMid
{
  public:
    EVO_UFMid(evm_UFMidData&);
    EVO_UFMid(const char* name); // used for cadence procedures
    ~EVO_UFMid();

    virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0, const char* selector = NULL) const;

    evm_BaseUFMethod::UFFunction	GetFunctionFlags()		const;
    int				NumOfFlagsSet()			const;
    evm_BaseUFMethod::UFFunction	GetFunctionFlag(int which)	const;

    evm_UFMidData* 			GetMidPtr()			const;

    void				RemoveClientExpression(Expr*);

    void                                unlinked_client_expression( const EVO_UFMid* the_ptr = NULL );

    boolean IsMultiSite() const { return isMultiSite; }
  
  private:
    evm_BaseUFMethod::UFFunction	FunctionFlags;
    ExprArray			ClientExpressions;	/* A list of expressions that call this. */
    boolean isMultiSite;

    void				NotifyClientExpressions();
    virtual void                        ResyncToProcId__vtl( int proc_id );
};

 


/*****************************************************************************************************
				inlines
 *****************************************************************************************************/

inline evm_BaseUFMethod::UFFunction EVO_UFMid::
GetFunctionFlags()
const
{
	return FunctionFlags;
};

inline int EVO_UFMid::
NumOfFlagsSet()
const
{
	return evm_BaseUFMethod::NumOfFlagsSet(FunctionFlags);
};

inline evm_BaseUFMethod::UFFunction	EVO_UFMid::
GetFunctionFlag(int which)
const
{
	return evm_BaseUFMethod::GetFlag(which);
};

inline evm_UFMidData* EVO_UFMid::
GetMidPtr()
const
{
	return (evm_UFMidData*) EVO_BaseMid::GetMidPtr();
};

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

