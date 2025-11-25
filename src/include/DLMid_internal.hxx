#ifndef DLMID_INTERNAL_HXX
#define DLMID_INTERNAL_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: DLMid_internal.hxx - Header file for the Test Method Mid
			stuff that does not need to be seen by test methods.

	Created: Don Organ  June 5, 1992

 ***************************************************************************/


#include <Mid.hxx>
#include <DLMid.hxx>
#include <Mid_internal.hxx>
#include <array_typedefs.hxx>

/*****************************************************************************************************
				EVO_DLMid
 *****************************************************************************************************/
class evm_DLMidData;
class EVO_DLMid : public EVO_BaseMid
{

	public:
		EVO_DLMid(evm_DLMidData&);

		virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0, const char* selector = NULL) const;

		evm_DLMidData* GetMidPtr() const		{ return (evm_DLMidData*) EVO_BaseMid::GetMidPtr(); };

		evm_BaseDlogMethod::DLEntryFlags	GetFunctionFlags()	{ return FunctionFlags; };
		int		NumOfFlagsSet()				{ return evm_BaseDlogMethod::NumOfFlagsSet(FunctionFlags); };
		evm_BaseDlogMethod::DLEntryFlags	GetFunctionFlag(int which){ return evm_BaseDlogMethod::GetFlag(which); };



	private:
		evm_BaseDlogMethod::DLEntryFlags	FunctionFlags;
};

#endif

