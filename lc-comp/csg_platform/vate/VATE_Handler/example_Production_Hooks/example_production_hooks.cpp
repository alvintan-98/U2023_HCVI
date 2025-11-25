#include "dllEntry.h"
#include "example_production_hooks.h"

#include <iostream>

CUserModifiedHooks::CUserModifiedHooks(isg::vate::production::CUserInterface& cCtrl, std::string& errStr, long& errCode, 
                const std::string& name,
                const std::string& versionStr,
				long versionNum) : isg::vate::production::CUserHooks(cCtrl, errStr, errCode, name, versionStr, versionNum),
				m_esiLaser(cCtrl), m_gsiLaser(cCtrl), m_simecaLaser(cCtrl)
{
}


CUserModifiedHooks::~CUserModifiedHooks()
{
}

bool CUserModifiedHooks::equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	std::cout << equipmentID << " is being " << (loadStatus ? "loaded" : "unloaded") << std::endl;
	return true;
}



isg::vate::production::CUserLaser *CUserModifiedHooks::getLaser(isg::vate::production::CUserInterface& cCtrl, const std::string& equipmentID, const std::string& driverID, const std::string& interfaceReference)
{

	// If we use "new" here to create a laser, then the clearLaser function should delete it.
	// The cCtrl is passed to allow "new" lasers to be created. Member laser variables use the CUserModifiedHooks() constructor to init this.

	// We used the driverID as it is hard coded in the equipment module, equipmentID can be changed in the curi_conf.xml file
	if (_STRNICMP_("esi", driverID.c_str()) == 0) {
		m_esiLaser.setInfo(equipmentID, driverID, interfaceReference);
		return m_esiLaser.getPtr();
	}
	else if (_STRNICMP_("gsi", driverID.c_str()) == 0) {
		m_gsiLaser.setInfo(equipmentID, driverID, interfaceReference);
		return m_gsiLaser.getPtr();
	}
	else if (_STRNICMP_("simeca", driverID.c_str()) == 0) {
		m_simecaLaser.setInfo(equipmentID, driverID, interfaceReference);
		return m_simecaLaser.getPtr();
	}

	else if (_STRNICMP_("simulator", driverID.c_str()) == 0) {
		m_simecaLaser.setInfo(equipmentID, driverID, interfaceReference);
		return m_simecaLaser.getPtr();
	}

	return NULL; // Don't know what type of laser it is.
}

bool CUserModifiedHooks::clearLaser(isg::vate::production::CUserLaser *whichLaser)
{
	// If we use new to create the laser, then the following type casting is required to
	// properly delete the object.
	// if (NULL != whichLaser) delete whichLaser;
	return true;
}
