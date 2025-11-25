#include "CSCDatalogParametricResult.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

std::map<std::string,unsigned int>ParametricResult::m_tagMap;

static const std::string typeTag("Type");
static const std::string valueTag("Value");
static const std::string signalNameTag("SignalName");
static const std::string resultScaleTag("ResultScale");
static const std::string lowLimitScaleTag("LowLimitScale");
static const std::string highLimitScaleTag("HighLimitScale");
static const std::string forceScaleTag("ForceScale");
static const std::string unitsTag("Units");
static const std::string forceUnitsTag("ForceUnits");
static const std::string lowLimitTag("LowLimit");
static const std::string highLimitTag("HighLimit");
static const std::string lowSpecLimitTag("LowSpecLimit");
static const std::string highSpecLimitTag("HighSpecLimit");
static const std::string forceTag("Force");
static const std::string resultFormatTag("ResultFormat");
static const std::string lowLimitFormatTag("LowLimitFormat");
static const std::string highLimitFormatTag("HighLimitFormat");
static const std::string forceFormatTag("ForceFormat");
static const std::string valueReliableTag("ValueReliable");
static const std::string scaleErrorTag("ScaleError");
static const std::string driftErrorTag("DriftError");
static const std::string oscillationTag("Oscillation");

void ParametricResult::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	if (m_type != NoMeasurementType) {
		XML::addElement(*doc, *node, typeTag, m_type);
	}
	if (m_value != MissingDouble) {
		XML::addElement(*doc, *node, valueTag, m_value);
	}
	if (m_signalName.empty() == false) {
		XML::addElement(*doc, *node, signalNameTag, m_signalName);
	}
	if (m_resultScale != NoTestScale) {
		XML::addElement(*doc, *node, resultScaleTag, m_resultScale);
	}
	if (m_lowLimitScale != NoTestScale) {
		XML::addElement(*doc, *node, lowLimitScaleTag,
		  m_lowLimitScale);
	}
	if (m_highLimitScale != NoTestScale) {
		XML::addElement(*doc, *node, highLimitScaleTag,
		  m_highLimitScale);
	}
	if (m_forceScale != NoTestScale) {
		XML::addElement(*doc, *node, forceScaleTag, m_forceScale);
	}
	if (m_units.empty() == false) {
		XML::addElement(*doc, *node, unitsTag, m_units);
	}
	if (m_forceUnits.empty() == false) {
		XML::addElement(*doc, *node, forceUnitsTag, m_forceUnits);
	}
	if (m_lowLimit != MissingDouble) {
		XML::addElement(*doc, *node, lowLimitTag, m_lowLimit);
	}
	if (m_highLimit != MissingDouble) {
		XML::addElement(*doc, *node, highLimitTag, m_highLimit);
	}
	if (m_lowSpecLimit != MissingDouble) {
		XML::addElement(*doc, *node, lowSpecLimitTag, m_lowSpecLimit);
	}
	if (m_highSpecLimit != MissingDouble) {
		XML::addElement(*doc, *node, highSpecLimitTag, m_highSpecLimit);
	}
	if (m_force != MissingDouble) {
		XML::addElement(*doc, *node, forceTag, m_force);
	}
	if (m_resultFormat.empty() == false) {
		XML::addElement(*doc, *node, resultFormatTag, m_resultFormat);
	}
	if (m_lowLimitFormat.empty() == false) {
		XML::addElement(*doc, *node, lowLimitFormatTag,
		  m_lowLimitFormat);
	}
	if (m_highLimitFormat.empty() == false) {
		XML::addElement(*doc, *node, highLimitFormatTag,
		  m_highLimitFormat);
	}
	if (m_forceFormat.empty() == false) {
		XML::addElement(*doc, *node, forceFormatTag, m_forceFormat);
	}
	XML::addElement(*doc, *node, valueReliableTag, getValueReliable());
	if (getScaleError() == true) {
		XML::addElement(*doc, *node, scaleErrorTag, getScaleError());
	}
	if (getDriftError() == true) {
		XML::addElement(*doc, *node, driftErrorTag, getDriftError());
	}
	if (getOscillation() == true) {
		XML::addElement(*doc, *node, oscillationTag, getOscillation());
	}
}

enum Tags {
	TagType = 0,
	TagValue,
	TagSignalName,
	TagResultScale,
	TagLowLimitScale,
	TagHighLimitScale,
	TagForceScale,
	TagUnits,
	TagForceUnits,
	TagLowLimit,
	TagHighLimit,
	TagLowSpecLimit,
	TagHighSpecLimit,
	TagForce,
	TagResultFormat,
	TagLowLimitFormat,
	TagHighLimitFormat,
	TagForceFormat,
	TagValueReliable,
	TagScaleError,
	TagDriftError,
	TagOscillation,
};

void ParametricResult::unmarshal(void *rootNode)
{
	if (m_tagMap.size() == 0) {
		m_tagMap[typeTag] = TagType;
		m_tagMap[valueTag] = TagValue;
		m_tagMap[signalNameTag] = TagSignalName;
		m_tagMap[resultScaleTag] = TagResultScale;
		m_tagMap[lowLimitScaleTag] = TagLowLimitScale;
		m_tagMap[highLimitScaleTag] = TagHighLimitScale;
		m_tagMap[forceScaleTag] = TagForceScale;
		m_tagMap[unitsTag] = TagUnits;
		m_tagMap[forceUnitsTag] = TagForceUnits;
		m_tagMap[lowLimitTag] = TagLowLimit;
		m_tagMap[highLimitTag] = TagHighLimit;
		m_tagMap[lowSpecLimitTag] = TagLowSpecLimit;
		m_tagMap[highSpecLimitTag] = TagHighSpecLimit;
		m_tagMap[forceTag] = TagForce;
		m_tagMap[resultFormatTag] = TagResultFormat;
		m_tagMap[lowLimitFormatTag] = TagLowLimitFormat;
		m_tagMap[highLimitFormatTag] = TagHighLimitFormat;
		m_tagMap[forceFormatTag] = TagForceFormat;
		m_tagMap[valueReliableTag] = TagValueReliable;
		m_tagMap[scaleErrorTag] = TagScaleError;
		m_tagMap[driftErrorTag] = TagDriftError;
		m_tagMap[oscillationTag] = TagOscillation;
	}
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	DOMNodeList *nodeList = node->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *child = nodeList->item(i);
		std::string tag(Str(child->getNodeName()));
		std::map<std::string,unsigned int>::const_iterator pos = 
		  m_tagMap.find(tag);
		if (pos != m_tagMap.end()) {
			switch(pos->second) {
			  case TagType:
				XML::getValue(*child, m_type);
				break;
			  case TagValue:
				XML::getValue(*child, m_value);
				break;
			  case TagSignalName:
				XML::getValue(*child, m_signalName);
				break;
			  case TagResultScale:
				XML::getValue(*child, m_resultScale);
				break;
			  case TagLowLimitScale:
				XML::getValue(*child, m_lowLimitScale);
				break;
			  case TagHighLimitScale:
				XML::getValue(*child, m_highLimitScale);
				break;
			  case TagForceScale:
				XML::getValue(*child, m_forceScale);
				break;
			  case TagUnits:
				XML::getValue(*child, m_units);
				break;
			  case TagForceUnits:
				XML::getValue(*child, m_forceUnits);
				break;
			  case TagLowLimit:
				XML::getValue(*child, m_lowLimit);
				break;
			  case TagHighLimit:
				XML::getValue(*child, m_highLimit);
				break;
			  case TagLowSpecLimit:
				XML::getValue(*child, m_lowSpecLimit);
				break;
			  case TagHighSpecLimit:
				XML::getValue(*child, m_highSpecLimit);
				break;
			  case TagForce:
				XML::getValue(*child, m_force);
				break;
			  case TagResultFormat:
				XML::getValue(*child, m_resultFormat);
				break;
			  case TagLowLimitFormat:
				XML::getValue(*child, m_lowLimitFormat);
				break;
			  case TagHighLimitFormat:
				XML::getValue(*child, m_highLimitFormat);
				break;
			  case TagForceFormat:
				XML::getValue(*child, m_forceFormat);
				break;
			  case TagValueReliable: {
				bool flag;
				XML::getValue(*child, flag);
				setValueReliable(flag);
				break; }
			  case TagScaleError: {
				bool flag;
				XML::getValue(*child, flag);
				setScaleError(flag);
				break; }
			  case TagDriftError: {
				bool flag;
				XML::getValue(*child, flag);
				setDriftError(flag);
				break; }
			  case TagOscillation: {
				bool flag;
				XML::getValue(*child, flag);
				setOscillation(flag);
				break; }
			}
		}
	}
}

void ParametricResult::copyData(const ParametricResult& source)
{
	m_type = source.m_type;
	m_value = source.m_value;
	m_signalName = source.m_signalName;
	m_resultScale = source.m_resultScale;
	m_lowLimitScale = source.m_lowLimitScale;
	m_highLimitScale = source.m_highLimitScale;
	m_forceScale = source.m_forceScale;
	m_units = source.m_units;
	m_forceUnits = source.m_forceUnits;
	m_lowLimit = source.m_lowLimit;
	m_highLimit = source.m_highLimit;
	m_lowSpecLimit = source.m_lowSpecLimit;
	m_highSpecLimit = source.m_highSpecLimit;
	m_force = source.m_force;
	m_resultFormat = source.m_resultFormat;
	m_lowLimitFormat = source.m_lowLimitFormat;
	m_highLimitFormat = source.m_highLimitFormat;
	m_forceFormat = source.m_forceFormat;
	m_flags = source.m_flags;
}
