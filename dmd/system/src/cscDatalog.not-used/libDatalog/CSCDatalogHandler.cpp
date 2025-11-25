#include <ctype.h>
#include <stdlib.h>
#include "CSCDatalogHandler.h"

#include <dlfcn.h>	/* dlsym functions */

using namespace CSC::Datalog;

Handler *Handler::m_instance = 0;
std::string Handler::removeUserValue(const std::string& userKey)
{
	std::string value;
	std::map<std::string,std::string>::iterator pos;
	if ((pos = m_userValues.find(userKey)) != m_userValues.end()) {
		value = pos->second;
		m_userValues.erase(pos);
	}
	return value;
}

void Handler::removeTestFilter(unsigned int testNumber)
{
	for (std::map<ProcessorHandle,Processor*>::iterator
	  pos = m_processors.begin(); pos != m_processors.end(); ++pos) {
		pos->second->removeTestFilter(testNumber);
	}
}

void Handler::removeTestFilter(ProcessorHandle handle,
  unsigned int testNumber)
{
	Processor *processor = findProcessor(handle);
	if (processor != 0) {
		processor->removeTestFilter(testNumber);
	}
}

void Handler::removeTestFilter(unsigned int firstTestNumber,
  unsigned int lastTestNumber)
{
	for (std::map<ProcessorHandle,Processor*>::iterator
	  pos = m_processors.begin(); pos != m_processors.end(); ++pos) {
		pos->second->removeTestFilter(firstTestNumber, lastTestNumber);
	}
}

void Handler::removeTestFilter(ProcessorHandle handle,
  unsigned int firstTestNumber, unsigned int lastTestNumber)
{
	Processor *processor = findProcessor(handle);
	if (processor != 0) {
		processor->removeTestFilter(firstTestNumber, lastTestNumber);
	}
}

void Handler::removeTestFilter(const std::string& testName)
{
	for (std::map<ProcessorHandle,Processor*>::iterator
	  pos = m_processors.begin(); pos != m_processors.end(); ++pos) {
		pos->second->removeTestFilter(testName);
	}
}

void Handler::removeTestFilter(ProcessorHandle handle,
  const std::string& testName)
{
	Processor *processor = findProcessor(handle);
	if (processor != 0) {
		processor->removeTestFilter(testName);
	}
}

Processor *Handler::removeProcessor(ProcessorHandle handle)
{
	Processor *processor = 0;
	std::map<ProcessorHandle,Processor*>::iterator pos;
	if ((pos = m_processors.find(handle)) != m_processors.end()) {
		processor = pos->second;
		m_processors.erase(pos);
	}
	return processor;
}

Processor *Handler::findProcessor(ProcessorHandle handle) const
{
	Processor *processor = 0;
	std::map<ProcessorHandle,Processor*>::const_iterator pos;
	if ((pos = m_processors.find(handle)) != m_processors.end()) {
		processor = pos->second;
	}
	return processor;
}

Handler::Handler()
  : m_nextHandle({MaxReserveHandle.handle + 1}),
	m_enableQueuing(true),
	m_queueEnabled(false),
	m_serialBufferEnabled(false),
	m_lastUsedSerialBuffer(0),
	m_lotStartTime(0),
	m_lotFinishTime(0),
	m_serialNumber(1)
{
	bindUserValue("AuxiliaryFile", "AuxiliaryFile");
	bindUserValue("BurninTime", "BurninTime");
	bindUserValue("CableID", "CableID");
	bindUserValue("CableType", "CableType");
	bindUserValue("CommandModeCode", "CommandModeCode");
	bindUserValue("ContactorID", "ContactorID");
	bindUserValue("ContactorType", "ContactorType");
	bindUserValue("DateCode", "DateCode");
	bindUserValue("DesignRevision", "DesignRevision");
	bindUserValue("DIBBoardID", "DIBBoardID");
	bindUserValue("DIBBoardType", "DIBBoardType");
	bindUserValue("EngineeringID", "EngineeringID");
	bindUserValue("ExecutiveType", "ExecutiveType");
	bindUserValue("ExecutiveVersion", "ExecutiveVersion");
	bindUserValue("ExtraID", "ExtraID");
	bindUserValue("ExtraType", "ExtraType");
	bindUserValue("FamilyID", "FamilyID");
	bindUserValue("HandlerID", "HandlerID");
	bindUserValue("HandlerType", "HandlerType");
	bindUserValue("JobName", "JobName");
	bindUserValue("JobRevision", "JobRevision");
	bindUserValue("LaserID", "LaserID");
	bindUserValue("LaserType", "LaserType");
	bindUserValue("LoadBoardID", "LoadBoardID");
	bindUserValue("LoadBoardType", "LoadBoardType");
	bindUserValue("LotID", "LotID");
	bindUserValue("MapCenterX", "MapCenterX");
	bindUserValue("MapCenterY", "MapCenterY");
	bindUserValue("MapDieHeight", "MapDieHeight");
	bindUserValue("MapDieWidth", "MapDieWidth");
	bindUserValue("MapOrientation", "MapOrientation");
	bindUserValue("MapPositiveX", "MapPositiveX");
	bindUserValue("MapPositiveY", "MapPositiveY");
	bindUserValue("MapSize", "MapSize");
	bindUserValue("MapUnits", "MapUnits");
	bindUserValue("NodeName", "NodeName");
	bindUserValue("OperationFrequency", "OperationFrequency");
	bindUserValue("OperatorName", "OperatorName");
	bindUserValue("PackageType", "PackageType");
	bindUserValue("PartType", "PartType");
	bindUserValue("ProbeCardID", "ProbeCardID");
	bindUserValue("ProbeCardType", "ProbeCardType");
	bindUserValue("ProcessID", "ProcessID");
	bindUserValue("ProtectionCode", "ProtectionCode");
	bindUserValue("RetestCode", "RetestCode");
	bindUserValue("ROMCode", "ROMCode");
	bindUserValue("SpecificationName", "SpecificationName");
	bindUserValue("SpecificationVersion", "SpecificationVersion");
	bindUserValue("StationNumber", "StationNumber");
	bindUserValue("SublotID", "SublotID");
	bindUserValue("SupervisorName", "SupervisorName");
	bindUserValue("Temperature", "Temperature");
	bindUserValue("TestCode", "TestCode");
	bindUserValue("TesterSerialNumber", "TesterSerialNumber");
	bindUserValue("TesterType", "TesterType");
	bindUserValue("TestFacilityID", "TestFacilityID");
	bindUserValue("TestFloorID", "TestFloorID");
	bindUserValue("TestFlowID", "TestFlowID");
	bindUserValue("TestMode", "TestMode");
	bindUserValue("TestSetupID", "TestSetupID");
	bindUserValue("UserText", "UserText");
}

Handler::~Handler()
{
	for (std::map<ProcessorHandle,Processor*>::iterator
	  pos = m_processors.begin(); pos != m_processors.end(); ++pos) {
		pos->second->stop();
		delete pos->second;
	}
	m_processors.clear();
	for (std::vector<Record*>::iterator pos = m_queue.begin();
	  pos != m_queue.end(); ++pos) {
		delete *pos;
		*pos = 0;
	}
	m_queue.clear();
}

