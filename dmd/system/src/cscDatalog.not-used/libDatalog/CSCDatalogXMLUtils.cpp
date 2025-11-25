#include <sstream>
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

namespace CSC {
namespace Datalog {
namespace XML {

void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const std::string& data)
{
	DOMElement *element = doc.createElement(X(tag));
	element->appendChild(doc.createTextNode(X(data)));
	node.appendChild(element);
}

void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const int data)
{
	std::ostringstream os;
	os << data;
	addElement(doc, node, tag, os.str());
}

void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const unsigned int data)
{
	std::ostringstream os;
	os << data;
	addElement(doc, node, tag, os.str());
}


void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const unsigned long long data)
{
	std::ostringstream os;
	os << data;
	addElement(doc, node, tag, os.str());
}


void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const double data)
{
	std::ostringstream os;
	os << data;
	addElement(doc, node, tag, os.str());
}

void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const char data)
{
	std::string stringData;
	stringData = data;
	addElement(doc, node, tag, stringData);
}

static const std::string boolTrue("True");
static const std::string boolFalse("False");

void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const bool data)
{
	std::string stringData = data == true ? boolTrue : boolFalse;
	addElement(doc, node, tag, stringData);
}

static const std::string binPass("Pass");
static const std::string binFail("Fail");

void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const BinType data)
{
	std::string stringData;
	switch (data) {
	  case NoBinType: stringData = "Unknown"; break;
	  case PassBin: stringData = binPass; break;
	  case FailBin: stringData = binFail; break;
	}
	addElement(doc, node, tag, stringData);
}

static const std::string orientationUp("Up");
static const std::string orientationDown("Down");
static const std::string orientationLeft("Left");
static const std::string orientationRight("Right");

void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const MapOrientation data)
{
	std::string stringData;
	switch (data) {
	  case NoMapOrientation: stringData = "None"; break;
	  case Up: stringData = orientationUp; break;
	  case Down: stringData = orientationDown; break;
	  case Left: stringData = orientationLeft; break;
	  case Right: stringData = orientationRight; break;
	}
	addElement(doc, node, tag, stringData);
}

static const std::string unitsInches("Inches");
static const std::string unitsCentimeters("Centimeters");
static const std::string unitsMillimeters("Millimeters");
static const std::string unitsMils("Mils");

void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const MapUnits data)
{
	std::string stringData;
	switch (data) {
	  case NoMapUnits: stringData = "None"; break;
	  case Inches: stringData = unitsInches; break;
	  case Centimeters: stringData = unitsCentimeters; break;
	  case Millimeters: stringData = unitsMillimeters; break;
	  case Mils: stringData = unitsMils; break;
	}
	addElement(doc, node, tag, stringData);
}

static const std::string measurementDC("DC");
static const std::string measurementAC("AC");
static const std::string measurementVariable("Variable");

void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const MeasurementType data)
{
	std::string stringData;
	switch (data) {
	  case NoMeasurementType: stringData = "None"; break;
	  case DC: stringData = measurementDC; break;
	  case AC: stringData = measurementAC; break;
	  case Variable: stringData = measurementVariable; break;
	}
	addElement(doc, node, tag, stringData);
}

static const std::string orderBySiteNumber("BySiteNumber");
static const std::string orderByTestNumber("ByTestNumber");

void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const Order data)
{
	std::string stringData;
	switch (data) {
	  case NoOrder: stringData = "None"; break;
	  case BySiteNumber: stringData = orderBySiteNumber; break;
	  case ByTestNumber: stringData = orderByTestNumber; break;
	}
	addElement(doc, node, tag, stringData);
}

static const std::string pinIn("In");
static const std::string pinOut("Out");
static const std::string pinInOut("InOut");
static const std::string pinSupply("Supply");
static const std::string pinPsuedo("Psuedo");
static const std::string pinScanIn("ScanIn");
static const std::string pinScanOut("ScanOut");
static const std::string pinScanMasterClock("ScanMasterClock");
static const std::string pinScanSlaveClock("ScanSlaveClock");

void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const PinType data)
{
	std::string stringData;
	switch (data) {
	 case NoPinType: stringData = "None"; break;
	 case In: stringData = pinIn; break;
	 case Out: stringData = pinOut; break;
	 case InOut: stringData = pinInOut; break;
	 case Supply: stringData = pinSupply; break;
	 case Psuedo: stringData = pinPsuedo; break;
	 case ScanIn: stringData = pinScanIn; break;
	 case ScanOut: stringData = pinScanOut; break;
	 case ScanMasterClock: stringData = pinScanMasterClock; break;
	 case ScanSlaveClock: stringData = pinScanSlaveClock; break;
	}
	addElement(doc, node, tag, stringData);
}

static const std::string recordBinMap("BinMap");
static const std::string recordDeviceInformation("DeviceInformation");
static const std::string recordDeviceResult("DeviceResult");
static const std::string recordDeviceSummary("DeviceSummary");
static const std::string recordEDAFeedback("EDAFeedback");
static const std::string recordEndGroup("EndGroup");
static const std::string recordFlush("Flush");
static const std::string recordFunctionalTest("FunctionalTest");
static const std::string recordHardBinSummary("HardBinSummary");
static const std::string recordLotInformation("LotInformation");
static const std::string recordLotResult("LotResult");
static const std::string recordMapConfiguration("MapConfiguration");
static const std::string recordMapInformation("MapInformation");
static const std::string recordMapResult("MapResult");
static const std::string recordParametricTest("ParametricTest");
static const std::string recordPinGroup("PinGroup");
static const std::string recordPinMap("PinMap");
static const std::string recordPrint("Print");
static const std::string recordSiteInformation("SiteInformation");
static const std::string recordSoftBinSummary("SoftBinSummary");
static const std::string recordSortOrder("SortOrder");
static const std::string recordSublotInformation("SublotInformation");
static const std::string recordSublotResult("SublotResult");
static const std::string recordTestSummary("TestSummary");
static const std::string recordText("Text");

void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const RecordType data)
{
	std::string stringData;
	switch (data) {
	  case NoRecordType: stringData = "None"; break;
	  case BinMap: stringData = recordBinMap; break;
	  case DeviceInformation: stringData = recordDeviceInformation; break;
	  case DeviceResult: stringData = recordDeviceResult; break;
	  case DeviceSummary: stringData = recordDeviceSummary; break;
	  case EDAFeedback: stringData = recordEDAFeedback; break;
	  case EndGroup: stringData = recordEndGroup; break;
	  case Flush: stringData = recordFlush; break;
	  case FunctionalTest: stringData = recordFunctionalTest; break;
	  case HardBinSummary: stringData = recordHardBinSummary; break;
	  case LotInformation: stringData = recordLotInformation; break;
	  case LotResult: stringData = recordLotResult; break;
	  case MapConfiguration: stringData = recordMapConfiguration; break;
	  case MapInformation: stringData = recordMapInformation; break;
	  case MapResult: stringData = recordMapResult; break;
	  case ParametricTest: stringData = recordParametricTest; break;
	  case PinGroup: stringData = recordPinGroup; break;
	  case PinMap: stringData = recordPinMap; break;
	  case Print: stringData = recordPrint; break;
	  case SiteInformation: stringData = recordSiteInformation; break;
	  case SoftBinSummary: stringData = recordSoftBinSummary; break;
	  case SortOrder: stringData = recordSortOrder; break;
	  case SublotInformation: stringData = recordSublotInformation; break;
	  case SublotResult: stringData = recordSublotResult; break;
	  case TestSummary: stringData = recordTestSummary; break;
	  case Text: stringData = recordText; break;
	}
	addElement(doc, node, tag, stringData);
}

static const std::string modeEngineering("Engineering");
static const std::string modeMaintenance("Maintenance");
static const std::string modeProduction("Production");
static const std::string modeQuality("Quality");

void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const TestMode data)
{
	std::string stringData;
	switch (data) {
	  case NoTestMode: stringData = "None"; break;
	  case Engineering: stringData = modeEngineering; break;
	  case Maintenance: stringData = modeMaintenance; break;
	  case Production: stringData = modeProduction; break;
	  case Quality: stringData = modeQuality; break;
	}
	addElement(doc, node, tag, stringData);
}

static const std::string scaleFemto("Femto");
static const std::string scalePico("Pico");
static const std::string scaleNano("Nano");
static const std::string scaleMicro("Micro");
static const std::string scaleMilli("Milli");
static const std::string scaleKilo("Kilo");
static const std::string scaleMega("Mega");
static const std::string scaleGiga("Giga");
static const std::string scaleTera("Tera");
static const std::string scalePercent("Percent");

void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const TestScale data)
{
	std::string stringData;
	switch (data) {
	  case NoTestScale: stringData = "None"; break;
	  case Femto: stringData = scaleFemto; break;
	  case Pico: stringData = scalePico; break;
	  case Nano: stringData = scaleNano; break;
	  case Micro: stringData = scaleMicro; break;
	  case Milli: stringData = scaleMilli; break;
	  case Kilo: stringData = scaleKilo; break;
	  case Mega: stringData = scaleMega; break;
	  case Giga: stringData = scaleGiga; break;
	  case Tera: stringData = scaleTera; break;
	  case Percent: stringData = scalePercent; break;
	}
	addElement(doc, node, tag, stringData);
}

static const std::string statusPass("Pass");
static const std::string statusFail("Fail");

void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const TestStatus data)
{
	std::string stringData;
	switch (data) {
	  case NoTestStatus: stringData = "None"; break;
	  case Pass: stringData = statusPass; break;
	  case Fail: stringData = statusFail; break;
	}
	addElement(doc, node, tag, stringData);
}

static const std::string typeFunctional("Functional");
static const std::string typeParametric("Parametric");
static const std::string typePmuTest("PmuTest");
static const std::string typeDpsTest("DpsTest");
static const std::string typeVisTest("VisTest");
static const std::string typeVariableTest("VariableTest");

void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const TestType data)
{
	std::string stringData;
	switch (data) {
	  case NoTestType: stringData = "None"; break;
	  case Functional: stringData = typeFunctional; break;
	  case Parametric: stringData = typeParametric; break;
	  case PmuTest: stringData = typePmuTest; break;
	  case DpsTest: stringData = typeDpsTest; break;
	  case VisTest: stringData = typeVisTest; break;
	  case VariableTest: stringData = typeVariableTest; break;
	}
	addElement(doc, node, tag, stringData);
}

static const std::string stateHigh("High");
static const std::string stateLow("Low");
static const std::string stateTriState("TriState");
static const std::string stateValid("Valid");
static const std::string stateDontCare("DontCare");
static const std::string stateFailState("FailState");

void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
  const VectorState data)
{
	std::string stringData;
	switch (data) {
	  case NoVectorState: stringData = "NoVectorState"; break;
	  case High: stringData = stateHigh; break;
	  case Low: stringData = stateLow; break;
	  case TriState: stringData = stateTriState; break;
	  case Valid: stringData = stateValid; break;
	  case DontCare: stringData = stateDontCare; break;
	  case FailState: stringData = stateFailState; break;
	}
	addElement(doc, node, tag, stringData);
}

std::string trim(const std::string& str)
{
	static const std::string whitespace(" \t\n\r\f\v");
	std::string::size_type fpos = str.find_first_not_of(whitespace);
	if (fpos == std::string::npos) {
		return "";
	}
	std::string::size_type rpos = str.find_last_not_of(whitespace);
	return str.substr(fpos, (rpos - fpos) + 1);
}

void getValue(DOMNode& node, std::string& data)
{
	data.clear();
	if (node.hasChildNodes() == true) {
		DOMNode *child = node.getFirstChild();
		if (child->getNodeType() == DOMNode::TEXT_NODE) {
			data = trim(Str(child->getNodeValue()));
		}
	}
}

void getValue(DOMNode& node, unsigned int& data)
{
	data = MissingUInt;
	std::string value;
	getValue(node, value);
	if (value.empty() == false) {
		std::istringstream is(value);
		is >> data;
	}
}


void getValue(DOMNode& node, long& data)
{
	data = MissingULong;
	std::string value;
	getValue(node, value);
	if (value.empty() == false) {
		std::istringstream is(value);
		is >> data;
	}
}

void getValue(DOMNode& node, unsigned long long& data)
{
	data = MissingULongLong;
	std::string value;
	getValue(node, value);
	if (value.empty() == false) {
		std::istringstream is(value);
		is >> data;
	}
}

void getValue(DOMNode& node, signed int& data)
{
	data = MissingLong;
	std::string value;
	getValue(node, value);
	if (value.empty() == false) {
		std::istringstream is(value);
		is >> data;
	}
}

void getValue(DOMNode& node, char& data)
{
	data = 0;
	std::string value;
	getValue(node, value);
	if (value.empty() == false) {
		data = value[0];
	}
}

void getValue(DOMNode& node, bool& data)
{
	data = false;
	std::string value;
	getValue(node, value);
	if (value == boolTrue) {
		data = true;
	}
}

void getValue(DOMNode& node, double& data)
{
	data = MissingDouble;
	std::string value;
	getValue(node, value);
	if (value.empty() == false) {
		std::istringstream is(value);
		is >> data;
	}
}

void getValue(DOMNode& node, BinType& data)
{
	data = NoBinType;
	std::string value;
	getValue(node, value);
	if (value == binPass) {
		data = PassBin;
	} else if (value == binFail) {
		data = FailBin;
	}
}

void getValue(DOMNode& node, MapOrientation& data)
{
	data = NoMapOrientation;
	std::string value;
	getValue(node, value);
	if (value == orientationUp) {
		data = Up;
	} else if (value == orientationDown) {
		data = Down;
	} else if (value == orientationLeft) {
		data = Left;
	} else if (value == orientationRight) {
		data = Right;
	}
}

void getValue(DOMNode& node, MapUnits& data)
{
	data = NoMapUnits;
	std::string value;
	getValue(node, value);
	if (value == unitsInches) {
		data = Inches;
	} else if (value == unitsCentimeters) {
		data = Centimeters;
	} else if (value == unitsMillimeters) {
		data = Millimeters;
	} else if (value == unitsMils) {
		data = Mils;
	}
}

void getValue(DOMNode& node, MeasurementType& data)
{
	data = NoMeasurementType;
	std::string value;
	getValue(node, value);
	if (value == measurementDC) {
		data = DC;
	} else if (value == measurementAC) {
		data = AC;
	} else if (value == measurementVariable) {
		data = Variable;
	}
}

void getValue(DOMNode& node, PinType& data)
{
	data = NoPinType;
	std::string value;
	getValue(node, value);
	if (value == pinIn) {
		data = In;
	} else if (value == pinOut) {
		data = Out;
	} else if (value == pinInOut) {
		data = InOut;
	} else if (value == pinSupply) {
		data = Supply;
	} else if (value == pinPsuedo) {
		data = Psuedo;
	} else if (value == pinScanIn) {
		data = ScanIn;
	} else if (value == pinScanOut) {
		data = ScanOut;
	} else if (value == pinScanMasterClock) {
		data = ScanMasterClock;
	} else if (value == pinScanSlaveClock) {
		data = ScanSlaveClock;
	}
}

void getValue(DOMNode& node, Order& data)
{
	data = NoOrder;
	std::string value;
	getValue(node, value);
	if (value == orderBySiteNumber) {
		data = BySiteNumber;
	} else if (value == orderByTestNumber) {
		data = ByTestNumber;
	}
}

void getValue(DOMNode& node, RecordType& data)
{
	data = NoRecordType;
	std::string value;
	getValue(node, value);
	if (value == recordBinMap) {
		data = BinMap;
	} else if (value == recordDeviceInformation) {
		data = DeviceInformation;
	} else if (value == recordDeviceResult) {
		data = DeviceResult;
	} else if (value == recordDeviceSummary) {
		data = DeviceSummary;
	} else if (value == recordEDAFeedback) {
		data = EDAFeedback;
	} else if (value == recordEndGroup) {
		data = EndGroup;
	} else if (value == recordFlush) {
		data = Flush;
	} else if (value == recordFunctionalTest) {
		data = FunctionalTest;
	} else if (value == recordHardBinSummary) {
		data = HardBinSummary;
	} else if (value == recordLotInformation) {
		data = LotInformation;
	} else if (value == recordLotResult) {
		data = LotResult;
	} else if (value == recordMapConfiguration) {
		data = MapConfiguration;
	} else if (value == recordMapInformation) {
		data = MapInformation;
	} else if (value == recordMapResult) {
		data = MapResult;
	} else if (value == recordParametricTest) {
		data = ParametricTest;
	} else if (value == recordPinGroup) {
		data = PinGroup;
	} else if (value == recordPinMap) {
		data = PinMap;
	} else if (value == recordPrint) {
		data = Print;
	} else if (value == recordSiteInformation) {
		data = SiteInformation;
	} else if (value == recordSoftBinSummary) {
		data = SoftBinSummary;
	} else if (value == recordSortOrder) {
		data = SortOrder;
	} else if (value == recordSublotInformation) {
		data = SublotInformation;
	} else if (value == recordSublotResult) {
		data = SublotResult;
	} else if (value == recordTestSummary) {
		data = TestSummary;
	} else if (value == recordText) {
		data = Text;
	}
}

void getValue(DOMNode& node, TestMode& data)
{
	data = NoTestMode;
	std::string value;
	getValue(node, value);
	if (value == modeEngineering) {
		data = Engineering;
	} else if (value == modeMaintenance) {
		data = Maintenance;
	} else if (value == modeProduction) {
		data = Production;
	} else if (value == modeQuality) {
		data = Quality;
	}
}

void getValue(DOMNode& node, TestScale& data)
{
	data = NoTestScale;
	std::string value;
	getValue(node, value);
	if (value == scaleFemto) {
		data = Femto;
	} else if (value == scalePico) {
		data = Pico;
	} else if (value == scaleNano) {
		data = Nano;
	} else if (value == scaleMicro) {
		data = Micro;
	} else if (value == scaleMilli) {
		data = Milli;
	} else if (value == scaleKilo) {
		data = Kilo;
	} else if (value == scaleMega) {
		data = Mega;
	} else if (value == scaleGiga) {
		data = Giga;
	} else if (value == scaleTera) {
		data = Tera;
	} else if (value == scalePercent) {
		data = Percent;
	}
}

void getValue(DOMNode& node, TestStatus& data)
{
	data = NoTestStatus;
	std::string value;
	getValue(node, value);
	if (value == statusPass) {
		data = Pass;
	} else if (value == statusFail) {
		data = Fail;
	}
}

void getValue(DOMNode& node, TestType& data)
{
	data = NoTestType;
	std::string value;
	getValue(node, value);
	if (value == typeFunctional) {
		data = Functional;
	} else if (value == typeParametric) {
		data = Parametric;
	} else if (value == typePmuTest) {
		data = PmuTest;
	} else if (value == typeDpsTest) {
		data = DpsTest;
	} else if (value == typeVisTest) {
		data = VisTest;
	} else if (value == typeVariableTest) {
		data = VariableTest;
	}
}

void getValue(DOMNode& node, VectorState& data)
{
	data = NoVectorState;
	std::string value;
	getValue(node, value);
	if (value == stateHigh) {
		data = High;
	} else if (value == stateLow) {
		data = Low;
	} else if (value == stateTriState) {
		data = TriState;
	} else if (value == stateValid) {
		data = Valid;
	} else if (value == stateDontCare) {
		data = DontCare;
	} else if (value == stateFailState) {
		data = FailState;
	}
}

} // namespace XML
} // namespace Datalog
} // namespace CSC
