#ifndef _EXAMPLE_PRODUCTION_HOOKS_HEADER_INCLUDED_

// This class can be modified, however, the public class, 
// the constructor and register functions
// found in dllEntry should not be modified.

#include <vate_user_production_interface.h>
#include <vate_user_production_hooks.h>

#if 1

class CesiLaser : 
	public isg::vate::production::CUserLaser {
public:
	CesiLaser(isg::vate::production::CUserInterface& ctrl) 
		: CUserLaser(ctrl)
	{}
};


class CgsiLaser : 
	public isg::vate::production::CUserLaser {
public:
	CgsiLaser(isg::vate::production::CUserInterface& ctrl) 
		: CUserLaser(ctrl)
	{}
};


class CsimecaLaser : 
	public isg::vate::production::CUserLaser {
public:
	CsimecaLaser(isg::vate::production::CUserInterface& ctrl) 
		: CUserLaser(ctrl)
	{}
};

#endif

class CUserModifiedHooks : public isg::vate::production::CUserHooks {
private:
	CesiLaser m_esiLaser;
	CgsiLaser m_gsiLaser;
	CsimecaLaser m_simecaLaser;
public:
	CUserModifiedHooks(isg::vate::production::CUserInterface& cCtrl, std::string& errStr, long& errCode,
                const std::string& name,
                const std::string& versionStr,
				long versionNum);

	~CUserModifiedHooks();

	bool equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);


	isg::vate::production::CUserLaser *getLaser(isg::vate::production::CUserInterface& cCtrl, const std::string& equipmentID, const std::string& driverID, const std::string& curiReference);
	bool clearLaser(isg::vate::production::CUserLaser *whichLaser);
};


#define _EXAMPLE_PRODUCTION_HOOKS_HEADER_INCLUDED_
#endif // _EXAMPLE_PRODUCTION_HOOKS_HEADER_INCLUDED_
