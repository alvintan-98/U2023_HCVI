#include "CSCDatalogLotInformationRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

const std::string LotInformationRecord::m_version = "1.0";
std::map<std::string,unsigned int>LotInformationRecord::m_tagMap;

void *LotInformationRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void LotInformationRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}

static const std::string setupTimeTag("SetupTimeUTC");
static const std::string stationNumberTag("StationNumber");
static const std::string testModeTag("TestMode");
static const std::string retestCodeTag("RetestCode");
static const std::string protectionCodeTag("ProtectionCode");
static const std::string burninTimeTag("BurninTime");
static const std::string commandModeCodeTag("CommandModeCode");
static const std::string partTypeTag("PartType");
static const std::string nodeNameTag("NodeName");
static const std::string testerTypeTag("TesterType");
static const std::string jobNameTag("JobName");
static const std::string jobRevisionTag("JobRevision");
static const std::string sublotIdTag("SublotID");
static const std::string operatorNameTag("OperatorName");
static const std::string executiveTypeTag("ExecutiveType");
static const std::string executiveVersionTag("ExecutiveVersion");
static const std::string testCodeTag("TestCode");
static const std::string temperatureTag("Temperature");
static const std::string userTextTag("UserText");
static const std::string auxiliaryFileTag("AuxiliaryFile");
static const std::string packageTypeTag("PackageType");
static const std::string familyIdTag("FamilyID");
static const std::string dateCodeTag("DateCode");
static const std::string testFacilityIdTag("TestFacilityID");
static const std::string testFloorIdTag("TestFloorID");
static const std::string processIdTag("ProcessID");
static const std::string operationFrequencyTag("OperationFrequency");
static const std::string specificationNameTag("SpecificationName");
static const std::string specificationVersionTag("SpecificationVersion");
static const std::string testFlowIdTag("TestFlowID");
static const std::string testSetupIdTag("TestSetupID");
static const std::string designRevisionTag("DesignRevision");
static const std::string engineeringIdTag("EngineeringID");
static const std::string romCodeTag("RomCode");
static const std::string testerSerialNumberTag("TesterSerialNumber");
static const std::string supervisorNameTag("SupervisorName");

void LotInformationRecord::copyData(const LotInformationRecord& source)
{
	m_setupTime = source.m_setupTime;
	m_stationNumber = source.m_stationNumber;
	m_testMode = source.m_testMode;
	m_retestCode = source.m_retestCode;
	m_protectionCode = source.m_protectionCode;
	m_burninTime = source.m_burninTime;
	m_commandModeCode = source.m_commandModeCode;
	m_partType = source.m_partType;
	m_nodeName = source.m_nodeName;
	m_testerType = source.m_testerType;
	m_jobName = source.m_jobName;
	m_jobRevision = source.m_jobRevision;
	m_sublotId = source.m_sublotId;
	m_operatorName = source.m_operatorName;
	m_executiveType = source.m_executiveType;
	m_executiveVersion = source.m_executiveVersion;
	m_testCode = source.m_testCode;
	m_temperature = source.m_temperature;
	m_userText = source.m_userText;
	m_auxiliaryFile = source.m_auxiliaryFile;
	m_packageType = source.m_packageType;
	m_familyId = source.m_familyId;
	m_dateCode = source.m_dateCode;
	m_testFacilityId = source.m_testFacilityId;
	m_testFloorId = source.m_testFloorId;
	m_processId = source.m_processId;
	m_operationFrequency = source.m_operationFrequency;
	m_specificationName = source.m_specificationName;
	m_specificationVersion = source.m_specificationVersion;
	m_testFlowId = source.m_testFlowId;
	m_testSetupId = source.m_testSetupId;
	m_designRevision = source.m_designRevision;
	m_engineeringId = source.m_engineeringId;
	m_romCode = source.m_romCode;
	m_testerSerialNumber = source.m_testerSerialNumber;
	m_supervisorName = source.m_supervisorName;
}

void LotInformationRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	LotRecord::marshal(doc, node);
	if (m_setupTime != 0) {
		XML::addElement(*doc, *node, setupTimeTag,
		  static_cast<unsigned int>(m_setupTime));
	}
	if (m_stationNumber != MissingUInt) {
		XML::addElement(*doc, *node, stationNumberTag, m_stationNumber);
	}
	if (m_testMode != NoTestMode) {
		XML::addElement(*doc, *node, testModeTag, m_testMode);
	}
	if (m_retestCode != ' ') {
		XML::addElement(*doc, *node, retestCodeTag, m_retestCode);
	}
	if (m_protectionCode != ' ') {
		XML::addElement(*doc, *node, protectionCodeTag, m_protectionCode);
	}
	if (m_burninTime != MissingUInt) {
		XML::addElement(*doc, *node, burninTimeTag, m_burninTime);
	}
	if (m_commandModeCode != ' ') {
		XML::addElement(*doc, *node, commandModeCodeTag, m_commandModeCode);
	}
	if (m_partType.empty() == false) {
		XML::addElement(*doc, *node, partTypeTag, m_partType);
	}
	if (m_nodeName.empty() == false) {
		XML::addElement(*doc, *node, nodeNameTag, m_nodeName);
	}
	if (m_testerType.empty() == false) {
		XML::addElement(*doc, *node, testerTypeTag, m_testerType);
	}
	if (m_jobName.empty() == false) {
		XML::addElement(*doc, *node, jobNameTag, m_jobName);
	}
	if (m_jobRevision.empty() == false) {
		XML::addElement(*doc, *node, jobRevisionTag, m_jobRevision);
	}
	if (m_sublotId.empty() == false) {
		XML::addElement(*doc, *node, sublotIdTag, m_sublotId);
	}
	if (m_operatorName.empty() == false) {
		XML::addElement(*doc, *node, operatorNameTag, m_operatorName);
	}
	if (m_executiveType.empty() == false) {
		XML::addElement(*doc, *node, executiveTypeTag, m_executiveType);
	}
	if (m_executiveVersion.empty() == false) {
		XML::addElement(*doc, *node, executiveVersionTag, m_executiveVersion);
	}
	if (m_testCode.empty() == false) {
		XML::addElement(*doc, *node, testCodeTag, m_testCode);
	}
	if (m_temperature.empty() == false) {
		XML::addElement(*doc, *node, temperatureTag, m_temperature);
	}
	if (m_userText.empty() == false) {
		XML::addElement(*doc, *node, userTextTag, m_userText);
	}
	if (m_auxiliaryFile.empty() == false) {
		XML::addElement(*doc, *node, auxiliaryFileTag, m_auxiliaryFile);
	}
	if (m_packageType.empty() == false) {
		XML::addElement(*doc, *node, packageTypeTag, m_packageType);
	}
	if (m_familyId.empty() == false) {
		XML::addElement(*doc, *node, familyIdTag, m_familyId);
	}
	if (m_dateCode.empty() == false) {
		XML::addElement(*doc, *node, dateCodeTag, m_dateCode);
	}
	if (m_testFacilityId.empty() == false) {
		XML::addElement(*doc, *node, testFacilityIdTag, m_testFacilityId);
	}
	if (m_testFloorId.empty() == false) {
		XML::addElement(*doc, *node, testFloorIdTag, m_testFloorId);
	}
	if (m_processId.empty() == false) {
		XML::addElement(*doc, *node, processIdTag, m_processId);
	}
	if (m_operationFrequency.empty() == false) {
		XML::addElement(*doc, *node, operationFrequencyTag,
		  m_operationFrequency);
	}
	if (m_specificationName.empty() == false) {
		XML::addElement(*doc, *node, specificationNameTag,
		  m_specificationName);
	}
	if (m_specificationVersion.empty() == false) {
		XML::addElement(*doc, *node, specificationVersionTag,
		  m_specificationVersion);
	}
	if (m_testFlowId.empty() == false) {
		XML::addElement(*doc, *node, testFlowIdTag, m_testFlowId);
	}
	if (m_testSetupId.empty() == false) {
		XML::addElement(*doc, *node, testSetupIdTag, m_testSetupId);
	}
	if (m_designRevision.empty() == false) {
		XML::addElement(*doc, *node, designRevisionTag, m_designRevision);
	}
	if (m_engineeringId.empty() == false) {
		XML::addElement(*doc, *node, engineeringIdTag, m_engineeringId);
	}
	if (m_romCode.empty() == false) {
		XML::addElement(*doc, *node, romCodeTag, m_romCode);
	}
	if (m_testerSerialNumber.empty() == false) {
		XML::addElement(*doc, *node, testerSerialNumberTag,
		  m_testerSerialNumber);
	}
	if (m_supervisorName.empty() == false) {
		XML::addElement(*doc, *node, supervisorNameTag, m_supervisorName);
	}

}

enum Tags {
	TagSetupTime = 0,
	TagStationNumber,
	TagTestMode,
	TagRetestCode,
	TagProtectionCode,
	TagBurninTime,
	TagCommandModeCode,
	TagPartType,
	TagNodeName,
	TagTesterType,
	TagJobName,
	TagJobRevision,
	TagSublotId,
	TagOperatorName,
	TagExecutiveType,
	TagExecutiveVersion,
	TagTestCode,
	TagTemperature,
	TagUserText,
	TagAuxiliaryFile,
	TagPackageType,
	TagFamilyId,
	TagDateCode,
	TagTestFacilityId,
	TagTestFloorId,
	TagProcessId,
	TagOperationFrequency,
	TagSpecificationName,
	TagSpecificationVersion,
	TagTestFlowId,
	TagTestSetupId,
	TagDesignRevision,
	TagEngineeringId,
	TagRomCode,
	TagTesterSerialNumber,
	TagSupervisorName,
};

void LotInformationRecord::unmarshal(void *rootNode)
{
	if (m_tagMap.size() == 0) {
		m_tagMap[setupTimeTag] = TagSetupTime;
		m_tagMap[stationNumberTag] = TagStationNumber;
		m_tagMap[testModeTag] = TagTestMode;
		m_tagMap[retestCodeTag] = TagRetestCode;
		m_tagMap[protectionCodeTag] = TagProtectionCode;
		m_tagMap[burninTimeTag] = TagBurninTime;
		m_tagMap[commandModeCodeTag] = TagCommandModeCode;
		m_tagMap[partTypeTag] = TagPartType;
		m_tagMap[nodeNameTag] = TagNodeName;
		m_tagMap[testerTypeTag] = TagTesterType;
		m_tagMap[jobNameTag] = TagJobName;
		m_tagMap[jobRevisionTag] = TagJobRevision;
		m_tagMap[sublotIdTag] = TagSublotId;
		m_tagMap[operatorNameTag] = TagOperatorName;
		m_tagMap[executiveTypeTag] = TagExecutiveType;
		m_tagMap[executiveVersionTag] = TagExecutiveVersion;
		m_tagMap[testCodeTag] = TagTestCode;
		m_tagMap[temperatureTag] = TagTemperature;
		m_tagMap[userTextTag] = TagUserText;
		m_tagMap[auxiliaryFileTag] = TagAuxiliaryFile;
		m_tagMap[packageTypeTag] = TagPackageType;
		m_tagMap[familyIdTag] = TagFamilyId;
		m_tagMap[dateCodeTag] = TagDateCode;
		m_tagMap[testFacilityIdTag] = TagTestFacilityId;
		m_tagMap[testFloorIdTag] = TagTestFloorId;
		m_tagMap[processIdTag] = TagProcessId;
		m_tagMap[operationFrequencyTag] = TagOperationFrequency;
		m_tagMap[specificationNameTag] = TagSpecificationName;
		m_tagMap[specificationVersionTag] = TagSpecificationVersion;
		m_tagMap[testFlowIdTag] = TagTestFlowId;
		m_tagMap[testSetupIdTag] = TagTestSetupId;
		m_tagMap[designRevisionTag] = TagDesignRevision;
		m_tagMap[engineeringIdTag] = TagEngineeringId;
		m_tagMap[romCodeTag] = TagRomCode;
		m_tagMap[testerSerialNumberTag] = TagTesterSerialNumber;
		m_tagMap[supervisorNameTag] = TagSupervisorName;
	}
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	DOMNodeList *nodeList = node->getChildNodes();
	LotRecord::unmarshal(node);
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *child = nodeList->item(i);
		std::string tag(Str(child->getNodeName()));
		std::map<std::string,unsigned int>::const_iterator pos = 
		  m_tagMap.find(tag);
		if (pos != m_tagMap.end()) {
			switch(pos->second) {
			  case TagSetupTime:
				XML::getValue(*child, m_setupTime);
				break;
			  case TagStationNumber:
				XML::getValue(*child, m_stationNumber);
				break;
			  case TagTestMode:
				XML::getValue(*child, m_testMode);
				break;
			  case TagRetestCode:
				XML::getValue(*child, m_retestCode);
				break;
			  case TagProtectionCode:
				XML::getValue(*child, m_protectionCode);
				break;
			  case TagBurninTime:
				XML::getValue(*child, m_burninTime);
				break;
			  case TagCommandModeCode:
				XML::getValue(*child, m_commandModeCode);
				break;
			  case TagPartType:
				XML::getValue(*child, m_partType);
				break;
			  case TagNodeName:
				XML::getValue(*child, m_nodeName);
				break;
			  case TagTesterType:
				XML::getValue(*child, m_testerType);
				break;
			  case TagJobName:
				XML::getValue(*child, m_jobName);
				break;
			  case TagJobRevision:
				XML::getValue(*child, m_jobRevision);
				break;
			  case TagSublotId:
				XML::getValue(*child, m_sublotId);
				break;
			  case TagOperatorName:
				XML::getValue(*child, m_operatorName);
				break;
			  case TagExecutiveType:
				XML::getValue(*child, m_executiveType);
				break;
			  case TagExecutiveVersion:
				XML::getValue(*child, m_executiveVersion);
				break;
			  case TagTestCode:
				XML::getValue(*child, m_testCode);
				break;
			  case TagTemperature:
				XML::getValue(*child, m_temperature);
				break;
			  case TagUserText:
				XML::getValue(*child, m_userText);
				break;
			  case TagAuxiliaryFile:
				XML::getValue(*child, m_auxiliaryFile);
				break;
			  case TagPackageType:
				XML::getValue(*child, m_packageType);
				break;
			  case TagFamilyId:
				XML::getValue(*child, m_familyId);
				break;
			  case TagDateCode:
				XML::getValue(*child, m_dateCode);
				break;
			  case TagTestFacilityId:
				XML::getValue(*child, m_testFacilityId);
				break;
			  case TagTestFloorId:
				XML::getValue(*child, m_testFloorId);
				break;
			  case TagProcessId:
				XML::getValue(*child, m_processId);
				break;
			  case TagOperationFrequency:
				XML::getValue(*child, m_operationFrequency);
				break;
			  case TagSpecificationName:
				XML::getValue(*child, m_specificationName);
				break;
			  case TagSpecificationVersion:
				XML::getValue(*child, m_specificationVersion);
				break;
			  case TagTestFlowId:
				XML::getValue(*child, m_testFlowId);
				break;
			  case TagTestSetupId:
				XML::getValue(*child, m_testSetupId);
				break;
			  case TagDesignRevision:
				XML::getValue(*child, m_designRevision);
				break;
			  case TagEngineeringId:
				XML::getValue(*child, m_engineeringId);
				break;
			  case TagRomCode:
				XML::getValue(*child, m_romCode);
				break;
			  case TagTesterSerialNumber:
				XML::getValue(*child, m_testerSerialNumber);
				break;
			  case TagSupervisorName:
				XML::getValue(*child, m_supervisorName);
				break;
			}
		}
	}
}
