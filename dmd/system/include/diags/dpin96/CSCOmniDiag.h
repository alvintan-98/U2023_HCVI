//
//******************************************************************************
//
//    CSCOmniDiag.h
// 	Diag class that contains diag routines to go after (as needed) OMNI 
// 	coverage
//
//------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2007
//
//------------------------------------------------------------------------------


#if !defined( __CSC_OMNI_DIAG_H__ )
#define __CSC_OMNI_DIAG_H__



#include "CSCDynamicFormatLogic.h"

#define U32 csc::UINT32 
#define U64 csc::UINT64
#define CHAN_PER_LINE 8


namespace CSC {
	namespace Diag { 
		
		class CSCOmniDiag  : public CSCDynamicFormatLogic{
			public:
				CSCOmniDiag();
				~CSCOmniDiag();
				teDiagResult Test();
			private:
				int setup_uram();
				void timingAndFormats();
				bool TsetOmniOnly();
				int runTask();
				void registerTask();
				void Diag_cleanup();
		};
	} // name space Diag
} // namespace CSC

#endif // __CSC_OMNI_DIAG_H__ 

