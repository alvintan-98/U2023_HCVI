#include "CSCDatalog.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

const std::string Record::BinMapName("BinningMap");
const std::string Record::DeviceInformationName("DeviceInformation");
const std::string Record::DeviceResultName("DeviceResult");
const std::string Record::DeviceSummaryName("DeviceSummary");
const std::string Record::EDAFeedbackName("EDAFeedback");
const std::string Record::EndGroupName("EndGroup");
const std::string Record::FlushName("Flush");
const std::string Record::FunctionalTestName("FunctionalTest");
const std::string Record::HardBinSummaryName("HardBinSummary");
const std::string Record::LotInformationName("LotInformation");
const std::string Record::LotResultName("LotResult");
const std::string Record::MapConfigurationName("MapConfiguration");
const std::string Record::MapInformationName("MapInformation");
const std::string Record::MapResultName("MapResult");
const std::string Record::ParametricTestName("ParametricTest");
const std::string Record::PinGroupName("PinGroup");
const std::string Record::PinMapName("PinMap");
const std::string Record::PrintName("Print");
const std::string Record::SiteInformationName("SiteInformation");
const std::string Record::SoftBinSummaryName("SoftBinSummary");
const std::string Record::SortOrderName("SortOrder");
const std::string Record::SublotInformationName("SublotInformation");
const std::string Record::SublotResultName("SublotResult");
const std::string Record::TestSummaryName("TestSummary");
const std::string Record::TextName("Text");

std::map<std::string,RecordType>Record::m_tagMap;

void *Record::createRootNode(void *DOMdoc) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMElement *rootNode = doc->createElement(X(m_recordName));
	return rootNode;
}
