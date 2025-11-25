//Linux Style EOL
#ifndef __HDVI_EVENTCHECK_DIAGNOSTIC_TASKS__H__
#define __HDVI_EVENTCHECK_DIAGNOSTIC_TASKS__H__
#include "CSCHDVITaskBase.h"

#define BI_TRG_ADD  0x400
#define BI_TRG_DAT  0x800
#define BI_TRG_BKPL 0x148
#define BI_TRG_ARM  0xA0

// Revision: $Rev: 855 $

class Event_Check_Diagnostics:
	public CSCHDVITaskBase
{
public:
	// Construction/destruction
	Event_Check_Diagnostics() {}
	~Event_Check_Diagnostics() {}
// Overrided:
	virtual void registerTask()
	{
	}
	virtual bool test();
	virtual void UpdateCharParams();

	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();

protected:
	CSC::Services::Dibu::DIBUCardImp* m_dibuCardImp;
private:
};


#endif //      __HDVI_EVENTCHECK_DIAGNOSTIC_TASKS__H__
