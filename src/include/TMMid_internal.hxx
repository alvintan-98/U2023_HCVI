#ifndef TMMID_INTERNAL_HXX
#define TMMID_INTERNAL_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: TMMid_internal.hxx - Header file for the Test Method Mid
			stuff that does not need to be seen by test methods.

	Created: Don Organ  June 5, 1992

 ***************************************************************************/

#include <TMBaseMid.hxx>
#include <TMBaseMid_internal.hxx>
#include <TMMid.hxx>

#include <array_typedefs.hxx>



/*****************************************************************************************************
				EVO_TMMid
 *****************************************************************************************************/

class evm_TMMidData;

class EVO_TMMid : public EVO_TMBaseMid
{
    
  public:
    EVO_TMMid(evm_TMMidData&);
    EVO_TMMid(const char* name);
    
    int GetNumColumns();
    const char *GetColTitle(int which);
    virtual void DebugDump__vtl(FILE *file = stderr,
                                unsigned int indent = 0,
                                const char* selector = NULL) const;
    
    evm_TMMidData* GetMidPtr() const
	{
            return (evm_TMMidData*) EVO_TMBaseMid::GetMidPtr();
        }
    
    evm_BaseTestMethod::TMFunction GetFunctionFlags()
        {
            return FunctionFlags;
        }

    int NumOfFlagsSet()
        {
            return evm_BaseTestMethod::NumOfFlagsSet(FunctionFlags);
        }

    evm_BaseTestMethod::TMFunction GetFunctionFlag(int which)
        {
            return evm_BaseTestMethod::GetFlag(which);
        }
    
    bool HasColumnSupport() const { return ColumnSupport; }

  private:
    Chrptr1dArray ColTitle;
    evm_BaseTestMethod::TMFunction	FunctionFlags;

    // these refer to the ConcurrentTest column support and phases
    bool ColumnSupport;
  
    virtual void                        ResyncToProcId__vtl( int proc_id );
};


// Local Variables:
// c-file-style: "envision"
// End:
#endif

