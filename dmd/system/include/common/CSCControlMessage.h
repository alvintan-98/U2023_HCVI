#ifndef  _CSC_CONTROL_MESSAGE_H_

#include <string>

namespace CSC {
namespace ControlMessage {

// NOTE: Messages CANNOT contain a '^'.
const std::string state("State");
const std::string init("Init");
const std::string initError("!Init");
const std::string lotStart("LotStart");
const std::string busy("Busy");
const std::string notBusy("!Busy");
const std::string loading("Loading");
const std::string loadCompleted("Load");
const std::string loadError("!Load");
const std::string loadAborted("LoadAborted");
const std::string loadProgCompleted("LoadProg");
const std::string running("Running");
const std::string runCompleted("Run");
const std::string runError("!Run");
const std::string runStopping("RunStopping");
const std::string runStopped("RunStopped");
const std::string runPausing("RunPausing");
const std::string runPaused("RunPaused");
const std::string runContinued("RunContinued");
const std::string patternRunning("PatRunning");
const std::string patternRunCompleted("PatRun");
const std::string patternRunError("!PatRun");
const std::string patternRunAborted("PatRunAbort");
const std::string patternRunStopped("PatRunStopped");
const std::string patternLearnStarted("PatLearn");
const std::string patternLearnCompleted("PatLearned");
const std::string patternLearnError("!PatLearn");
const std::string patternLearnStopped("PatLearnStopped");
const std::string eot("Eot");
const std::string cmdResult("CmdResult");
const std::string enableSite("EnableSite");
const std::string disableSite("DisableSite");
const std::string readySites("ReadySites");
const std::string siteStatus("SiteStatus");
const std::string sysAlarm("SysAlarm");
const std::string equipAlarm("EquipAlarm");
const std::string clearAlarm("ClearAlarm");
const std::string comparatorStatus("ComparatorStatus");
const std::string TSETcontrolMode("TSEMmode");
const std::string datalogRecord("DatalogRecord");
const std::string toolInit("ToolInit");
const std::string closeTool("CloseTool");
const std::string raiseTool("RaiseTool");

const std::string seqStartAddress("SeqStartAddress");
const std::string datalogCount("DlogCount");
const std::string datalogQueue("DlogQueue");
const std::string datalogCaptureTests("DlogCapture");
const std::string datalogExpandMode("DlogExpand");
const std::string datalogSource("dlogSource");
const std::string realTimeDatalogMode("RTDMode");
const std::string realTimeDatalogTestNumber("RTDNum");
const std::string realTimeDatalogTestName("RTDName");
const std::string stdfDatalogMode("STDFMode");
const std::string stdfDatalogTestNumber("STDFNum");
const std::string stdfDatalogTestName("STDFName");
const std::string xmlDatalogMode("XMLMode");
const std::string xmlDatalogTestNumber("XMLNum");
const std::string xmlDatalogTestName("XMLName");
const std::string overrideMode("OverrideMode");
const std::string overrideTest("OverrideTest");
const std::string overrideOff("OverrideOff");
const std::string pauseMode("PauseMode");
const std::string pauseAPI("PauseAPI");
const std::string pauseTest("PauseTest");
const std::string pauseObject("PauseObject");
const std::string pauseFlowNode("PauseFlowNode");
const std::string pauseOff("PauseOff");
const std::string profileMode("ProfileMode");
const std::string profileQueue("ProfileQueue");
const std::string fixtureCalCompleted("FixtureCalCompleted");

inline std::string form(const std::string& key, const std::string& data) {
	return key + '^' + data;;
}

inline void extract(const std::string& message, std::string& key,
  std::string& data)
{
	std::string::size_type pos = message.find_first_of('^');
	if (pos == std::string::npos) {
		key = message;
		data.clear();
	} else {
		key = message.substr(0, pos);
		data = message.substr(pos + 1);
	}
}

} // namespace CSC
} // namespace ControlMessage

#define   _CSC_CONTROL_MESSAGE_H_
#endif // _CSC_CONTROL_MESSAGE_H_
