#ifndef EXTINTFMID_INTERNAL_HXX
#define EXTINTFMID_INTERNAL_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: ExtImtfMid_internal.hxx - Header file for the External Interface
            Test Method Mid stuff that does not need to be seen by test methods.
            This file defines EVO_ExtIntfMid and its array of pointers. 
            EVO_ExtIntfMid is used by the MethodTool 

	Created: Ivy Chow  Sept 27, 1993

 ***************************************************************************/


#include <ExtIntfMid.hxx>
#include <Mid_internal.hxx>

/*****************************************************************************
				EVO_ExtIntfMid
 ****************************************************************************/

class evm_ExtIntfMidData;
class EVO_ExtIntfMid : public EVO_BaseMid
{

	public:
		EVO_ExtIntfMid(evm_ExtIntfMidData&);

		virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0, const char* selector = NULL) const;

		evm_ExtIntfMidData* GetMidPtr()	const	{ return (evm_ExtIntfMidData*) EVO_BaseMid::GetMidPtr(); };

		evm_BaseExtIntfMethod::ExtIntfFunction	GetFunctionFlags() const	{ return FunctionFlags; };
		int		NumOfFlagsSet() const		{ return evm_BaseExtIntfMethod::NumOfFlagsSet(FunctionFlags); };
		evm_BaseExtIntfMethod::ExtIntfFunction	GetFunctionFlag(int which) const { return evm_BaseExtIntfMethod::GetFlag(which); };



	private:
		evm_BaseExtIntfMethod::ExtIntfFunction	FunctionFlags;
};

#endif

