//
//******************************************************************************
//
//    CSCAcCalDefault2Eeprom.h
// 
//
//------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2007
//
//------------------------------------------------------------------------------


#if !defined( __CSC_ACCAL_DEF_2EEPROM_H__ )
#define __CSC_ACCAL_DEF_2EEPROM_H__



#include "CSCDynamicFormatLogic.h"

#define U32 csc::UINT32 
#define U64 csc::UINT64

namespace CSC {
	namespace Diag { 
		
		class CSCAcCalDefault2Eeprom  : public CSCDynamicFormatLogic{
		public:
			CSCAcCalDefault2Eeprom();
			~CSCAcCalDefault2Eeprom(); 
		private:
			
			int allPins ;
			///<SPR_128061> Why runTask is private?
			int runTask();
			///</SPR_128061>
			void UpdateCharParams();
			int m_Drv, m_Exp, m_Hiz ;

			void registerTask();
			teDiagResult Test();
			bool do_set_defaults();
			void setCalRam();
		};
	} // name space Diag
} // namespace CSC

#endif // __CSC_ACCAL_DEF_2EEPROM_H__ 

