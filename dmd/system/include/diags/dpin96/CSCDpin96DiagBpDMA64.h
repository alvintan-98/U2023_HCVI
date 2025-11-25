#pragma once
#if !defined ( __DPIN96DIAGBPDMA64_H___)
#define __DPIN96DIAGBPDMA64_H___

#include <sstream>
//#include <string>
// #include <vector>

#include "DPIN96CardImp.h"
#include "system/include/rtlib/ktypes_64.h"
#include <set>
#include <vector>
#include <map>
#include "dcTaskBase.h"

namespace CSC {
	namespace Diag {
		namespace Dpin96 {

	class CSCDpin96DiagBpDMA64 : public CTaskBase 
	{

 	public:

    		CSCDpin96DiagBpDMA64 ();
    		~CSCDpin96DiagBpDMA64( );

    		void registerTask();

    		int runTask();

 	protected:
		int runTest();

	protected:

   		CSCMessageDriverInterface * m_MsgIf ;
    		csc::UINT32                 p_slot;
		std::stringstream    	    sout;
   
    		void init(unsigned int p_slot);

   	 	CSCDPIN96CardImp* m_dpin96CardImp;

	};

	} // namespace dibu
    } // namespace Diags
} // namespace CSC

#endif // __DPIN96DIAGBPDMA64_H__
