#include <sstream>
#include "VisualizeToolOptions.h"
#include "CSCCmdXMLUtils.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

using namespace cscCmdData;

void CSCVisualizeToolOptions::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCVisualizeToolOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(parent);

	DOMDocument *doc = parent->getOwnerDocument();

	XML::addNode(*doc, *parent, "DispSigID", m_options[DispSigID]);
	XML::addNode(*doc, *parent, "DispModule", m_options[DispModule]);
	XML::addNode(*doc, *parent, "DispSlot", m_options[DispSlot]);
	XML::addNode(*doc, *parent, "DispChannel", m_options[DispChannel]);
	XML::addNode(*doc, *parent, "DispType", m_options[DispType]);
	XML::addNode(*doc, *parent, "ViewTBstandard", m_options[ViewTBstandard]);
	XML::addNode(*doc, *parent, "ViewTBshow", m_options[ViewTBshow]);
	XML::addNode(*doc, *parent, "ViewWorkExp", m_options[ViewWorkExp]);
	XML::addNode(*doc, *parent, "ViewLogWin", m_options[ViewLogWin]);

	DOMElement *node = doc->createElement(X("Frame"));
	XML::addNode(*doc, *node, "X", m_frameX);
	XML::addNode(*doc, *node, "Y", m_frameY);
	XML::addNode(*doc, *node, "Width", m_frameWidth);
	XML::addNode(*doc, *node, "Height", m_frameHeight);
	parent->appendChild(node);

	m_readOnlyTxtColor.toXML(*doc, *parent, "ReadOnlyTxtColor");
	m_readOnlyBgdColor.toXML(*doc, *parent, "ReadOnlyBgdColor");
	m_editableTxtColor.toXML(*doc, *parent, "EditableTxtColor");
	m_editableBgdColor.toXML(*doc, *parent, "EditableBgdColor");
	m_modifiedNotSetTxtColor.toXML(*doc, *parent, "ChgNotStTxtColor");
	m_modifiedNotSetBgdColor.toXML(*doc, *parent, "ChgNotStBgdColor");
	m_modifiedSetTxtColor.toXML(*doc, *parent, "ChngdSetTxtColor");
	m_modifiedSetBgdColor.toXML(*doc, *parent, "ChngdSetBgdColor");
	m_failTxtColor.toXML(*doc, *parent, "ErrorValTxtColor");
	m_failBgdColor.toXML(*doc, *parent, "ErrorValBgdColor");
}

void CSCVisualizeToolOptions::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCVisualizeToolOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);

	DOMNodeList *nodeList = parent->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *node = nodeList->item(i);
		if (node->getNodeType() == DOMNode::ELEMENT_NODE) {
			std::string tag(Str(node->getNodeName()));
			bool flag;
			if (tag == "DispSigID") {
				XML::getNodeValue(*node, flag);
				m_options[DispSigID] = flag;
			} else if (tag == "DispModule") {
				XML::getNodeValue(*node, flag);
				m_options[DispModule] = flag;
			} else if (tag == "DispSlot") {
				XML::getNodeValue(*node, flag);
				m_options[DispSlot] = flag;
			} else if (tag == "DispChannel") {
				XML::getNodeValue(*node, flag);
				m_options[DispChannel] = flag;
			} else if (tag == "DispType") {
				XML::getNodeValue(*node, flag);
				m_options[DispType] = flag;
			} else if (tag == "ViewTBstandard") {
				XML::getNodeValue(*node, flag);
				m_options[ViewTBstandard] = flag;
			} else if (tag == "ViewTBshow") {
				XML::getNodeValue(*node, flag);
				m_options[ViewTBshow] = flag;
			} else if (tag == "ViewWorkExp") {
				XML::getNodeValue(*node, flag);
				m_options[ViewWorkExp] = flag;
			} else if (tag == "ViewLogWin") {
				XML::getNodeValue(*node, flag);
				m_options[ViewLogWin] = flag;
			} else if (tag == "Frame") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t j = 0; j < childNodeList->getLength(); ++j) {
					DOMNode *childNode = childNodeList->item(j);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "X") {
							XML::getNodeValue(*childNode, m_frameX);
						} else if (childTag == "Y") {
							XML::getNodeValue(*childNode, m_frameY);
						} else if (childTag == "Width") {
							XML::getNodeValue(*childNode, m_frameWidth);
						} else if (childTag == "Height") {
							XML::getNodeValue(*childNode, m_frameHeight);
						}
					}
				}
			} else if (tag == "ReadOnlyTxtColor") {
				m_readOnlyTxtColor.fromXML(*node);
			} else if (tag == "ReadOnlyBgdColor") {
				m_readOnlyBgdColor.fromXML(*node);
			} else if (tag == "EditableTxtColor") {
				m_editableTxtColor.fromXML(*node);
			} else if (tag == "EditableBgdColor") {
				m_editableBgdColor.fromXML(*node);
			} else if (tag == "ChgNotStTxtColor") {
				m_modifiedNotSetTxtColor.fromXML(*node);
			} else if (tag == "ChdNotStBgdColor") {
				m_modifiedNotSetBgdColor.fromXML(*node);
			} else if (tag == "ChngdSetTxtColor") {
				m_modifiedSetTxtColor.fromXML(*node);
			} else if (tag == "ChngdSetBgdColor") {
				m_modifiedSetBgdColor.fromXML(*node);
			} else if (tag == "ErrorValTxtColor") {
				m_failTxtColor.fromXML(*node);
			} else if (tag == "ErrorValBgdColor") {
				m_failBgdColor.fromXML(*node);
			}
		}
	}
}

// Class methods for Job Specific Options
void CSCVisualizeJobOptions::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCVisualizeJobOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(parent);

	DOMDocument *doc = parent->getOwnerDocument();

	// Add the column widths
	DOMElement *node = doc->createElement(X("GlobalColumnWidths"));
	XML::addNode(*doc, *node, "SignalId", m_globalSignalIdWidth);
	XML::addNode(*doc, *node, "Module", m_globalModWidth);
	XML::addNode(*doc, *node, "Slot", m_globalSlotWidth);
	XML::addNode(*doc, *node, "Channel", m_globalChanWidth);
	XML::addNode(*doc, *node, "Type", m_globalTypeWidth);
	parent->appendChild(node);

	node = doc->createElement(X("PinstateColumnWidths"));
	XML::addNode(*doc, *node, "Signal", m_pinstateSignalWidth);
	XML::addNode(*doc, *node, "Vih", m_pinstateVihWidth);
	XML::addNode(*doc, *node, "Vil", m_pinstateVilWidth);
	XML::addNode(*doc, *node, "Vihh", m_pinstateVihhWidth);
	XML::addNode(*doc, *node, "DriveRange", m_pinstateDRangeWidth);
	XML::addNode(*doc, *node, "DriveEnable", m_pinstateDEnableWidth);
	XML::addNode(*doc, *node, "State", m_pinstateStateWidth);
	XML::addNode(*doc, *node, "Mode", m_pinstateModeWidth);
	XML::addNode(*doc, *node, "Voh", m_pinstateVohWidth);
	XML::addNode(*doc, *node, "Vol", m_pinstateVolWidth);
	XML::addNode(*doc, *node, "CompareRange", m_pinstateCRangeWidth);
	XML::addNode(*doc, *node, "CompareEnable", m_pinstateCEnableWidth);
	parent->appendChild(node);

	node = doc->createElement(X("PinpmuColumnWidths"));
	XML::addNode(*doc, *node, "Signal", m_pinpmuSignalWidth);
	XML::addNode(*doc, *node, "Mode", m_pinpmuModeWidth);
	XML::addNode(*doc, *node, "Connect", m_pinpmuConnectWidth);
	XML::addNode(*doc, *node, "TurnOn", m_pinpmuTurnOnWidth);
	XML::addNode(*doc, *node, "VForce", m_pinpmuVForceWidth);
	XML::addNode(*doc, *node, "VLimitHi", m_pinpmuVLimitHiWidth);
	XML::addNode(*doc, *node, "VLimitLo", m_pinpmuVLimitLoWidth);
	XML::addNode(*doc, *node, "VRange", m_pinpmuVRangeWidth);
	XML::addNode(*doc, *node, "IForce", m_pinpmuIForceWidth);
	XML::addNode(*doc, *node, "ILimitHi", m_pinpmuILimitHiWidth);
	XML::addNode(*doc, *node, "ILimitLo", m_pinpmuILimitLoWidth);
	XML::addNode(*doc, *node, "IRange", m_pinpmuIRangeWidth);
	XML::addNode(*doc, *node, "ClampHi", m_pinpmuClampHiWidth);
	XML::addNode(*doc, *node, "ClampLo", m_pinpmuClampLoWidth);
	XML::addNode(*doc, *node, "ClampRange", m_pinpmuClampRangeWidth);
	XML::addNode(*doc, *node, "ClampEnable", m_pinpmuClampEnableWidth);
	XML::addNode(*doc, *node, "ADCCmpPFResult", m_pinpmuADCCmpPFResultWidth);
	XML::addNode(*doc, *node, "ADCConnect", m_pinpmuADCConnectWidth);
	XML::addNode(*doc, *node, "ADCDelay", m_pinpmuADCDelayWidth);
	XML::addNode(*doc, *node, "ADCMeasure", m_pinpmuADCMeasureWidth);
	parent->appendChild(node);

	node = doc->createElement(X("TimingColumnWidths"));
	XML::addNode(*doc, *node, "Timing", m_timingTimingWidth);
	XML::addNode(*doc, *node, "Wft", m_timingWftWidth);
	XML::addNode(*doc, *node, "Period", m_timingPeriodWidth);
	XML::addNode(*doc, *node, "Signal", m_timingSignalWidth);
	XML::addNode(*doc, *node, "Wfc", m_timingWfcWidth);
	XML::addNode(*doc, *node, "Evt0", m_timingEvt0Width);
	XML::addNode(*doc, *node, "Evt0Val", m_timingEvt0ValWidth);
	XML::addNode(*doc, *node, "Evt1", m_timingEvt1Width);
	XML::addNode(*doc, *node, "Evt1Val", m_timingEvt1ValWidth);
	XML::addNode(*doc, *node, "Evt2", m_timingEvt2Width);
	XML::addNode(*doc, *node, "Evt2Val", m_timingEvt2ValWidth);
	XML::addNode(*doc, *node, "Evt3", m_timingEvt3Width);
	XML::addNode(*doc, *node, "Evt3Val", m_timingEvt3ValWidth);
	parent->appendChild(node);


	node = doc->createElement(X("DpsColumnWidths"));
	XML::addNode(*doc, *node, "Signal", m_dpsSignalWidth);
	XML::addNode(*doc, *node, "Index", m_dpsIndexWidth);
	XML::addNode(*doc, *node, "Connect", m_dpsConnectWidth);
	XML::addNode(*doc, *node, "VForce", m_dpsVForceWidth);
	XML::addNode(*doc, *node, "VForceRange", m_dpsVForceRangeWidth);
	XML::addNode(*doc, *node, "Mode", m_dpsModeWidth);
	XML::addNode(*doc, *node, "Filter", m_dpsFilterWidth);
	XML::addNode(*doc, *node, "LimitHi", m_dpsLimitHiWidth);
	XML::addNode(*doc, *node, "LimitLo", m_dpsLimitLoWidth);
	XML::addNode(*doc, *node, "IRange", m_dpsIRangeWidth);
	XML::addNode(*doc, *node, "VRange", m_dpsVRangeWidth);
	XML::addNode(*doc, *node, "Sample", m_dpsSampleWidth);
	XML::addNode(*doc, *node, "Interval", m_dpsIntervalWidth);
	XML::addNode(*doc, *node, "Delay", m_dpsDelayWidth);
	XML::addNode(*doc, *node, "Clamp", m_dpsClampWidth);
	XML::addNode(*doc, *node, "ClampRange", m_dpsClampRangeWidth);
	XML::addNode(*doc, *node, "Result", m_dpsResultWidth);
	XML::addNode(*doc, *node, "PFResult", m_dpsPFResultWidth);
	parent->appendChild(node);

	node = doc->createElement(X("VisColumnWidths"));
	XML::addNode(*doc, *node, "Signal", m_visSignalWidth);
	XML::addNode(*doc, *node, "VGateState", m_visVGateStateWidth);
	XML::addNode(*doc, *node, "IGateState", m_visIGateStateWidth);
	XML::addNode(*doc, *node, "OGateHi", m_visOGateHiWidth);
	XML::addNode(*doc, *node, "OGateLo", m_visOGateLoWidth);
	XML::addNode(*doc, *node, "KelvinLink", m_visKelvinLinkWidth);
	XML::addNode(*doc, *node, "KelvinClamp", m_visKelvinClampWidth);
	XML::addNode(*doc, *node, "PowerAmp", m_visPwrAmpWidth);
	XML::addNode(*doc, *node, "VForce", m_visVForceWidth);
	XML::addNode(*doc, *node, "VForceRange", m_visVForceRangeWidth);
	XML::addNode(*doc, *node, "ClampPlus", m_visClampPlusWidth);
	XML::addNode(*doc, *node, "ClampMinus", m_visClampMinusWidth);
	XML::addNode(*doc, *node, "ClampRange", m_visClampRangeWidth);
	XML::addNode(*doc, *node, "IRange", m_visIRangeWidth);
	XML::addNode(*doc, *node, "MeasMode", m_visMeasModeWidth);
	XML::addNode(*doc, *node, "DiffVRange", m_visDiffVRangeWidth);
	XML::addNode(*doc, *node, "Filter", m_visFilterWidth);
	XML::addNode(*doc, *node, "SampleMode", m_visSampleModeWidth);
	XML::addNode(*doc, *node, "SampleNumber", m_visSampleNumberWidth);
	XML::addNode(*doc, *node, "Frequency", m_visFreqWidth);
	XML::addNode(*doc, *node, "Periodic", m_visPeriodicWidth);
	XML::addNode(*doc, *node, "SlewRate", m_visSlewRateWidth);
	XML::addNode(*doc, *node, "Compensation", m_visCompWidth);
	XML::addNode(*doc, *node, "Delay", m_visDelayWidth);
	XML::addNode(*doc, *node, "LimitHi", m_visLimitHiWidth);
	XML::addNode(*doc, *node, "LimitLo", m_visLimitLoWidth);
	XML::addNode(*doc, *node, "Result", m_visResultWidth);
	XML::addNode(*doc, *node, "PFResult", m_visPFResultWidth);
	parent->appendChild(node);

	node = doc->createElement(X("DibuColumnWidths"));
	XML::addNode(*doc, *node, "Signal", m_dibuSignalWidth);
	XML::addNode(*doc, *node, "ChannelType", m_dibuChanTypeWidth);
	XML::addNode(*doc, *node, "Status", m_dibuStatusWidth);
	XML::addNode(*doc, *node, "Connect", m_dibuConnectWidth);
	XML::addNode(*doc, *node, "SupplyStatus", m_dibuSupplyStatWidth);
	XML::addNode(*doc, *node, "SupplyMode", m_dibuSupplyModeWidth);
	XML::addNode(*doc, *node, "CBitsValue", m_dibuCBitsValWidth);
	XML::addNode(*doc, *node, "CBitsReadValue", m_dibuCBitsReadValWidth);
	parent->appendChild(node);

	node = doc->createElement(X("HdviColumnWidths"));
	XML::addNode(*doc, *node, "hdviSignalWidth", m_hdviSignalWidth);
	XML::addNode(*doc, *node, "hdviModeWidth", m_hdviModeWidth);
	XML::addNode(*doc, *node, "hdviConForceLoopWidth", m_hdviConForceLoopWidth);
	XML::addNode(*doc, *node, "hdviConSenseWidth", m_hdviConSenseWidth);
	XML::addNode(*doc, *node, "hdviForceModeWidth", m_hdviForceModeWidth);
	XML::addNode(*doc, *node, "hdviVForceWidth", m_hdviVForceWidth);
	XML::addNode(*doc, *node, "hdviVForceRangeWidth", m_hdviVForceRangeWidth);
	XML::addNode(*doc, *node, "hdviIForceWidth", m_hdviIForceWidth);
	XML::addNode(*doc, *node, "hdviIForceRangeWidth", m_hdviIForceRangeWidth);
	XML::addNode(*doc, *node, "hdviVClampStatusWidth", m_hdviVClampStatusWidth);
	XML::addNode(*doc, *node, "hdviVClampHiWidth", m_hdviVClampHiWidth);
	XML::addNode(*doc, *node, "hdviVClampHiRangeWidth", m_hdviVClampHiRangeWidth);
	XML::addNode(*doc, *node, "hdviVClampLoWidth", m_hdviVClampLoWidth);
	XML::addNode(*doc, *node, "hdviVClampLoRangeWidth", m_hdviVClampLoRangeWidth);
	XML::addNode(*doc, *node, "hdviIClampStatusWidth", m_hdviIClampStatusWidth);
	XML::addNode(*doc, *node, "hdviIClampSrcWidth", m_hdviIClampSrcWidth);
	XML::addNode(*doc, *node, "hdviIClampSrcRangeWidth", m_hdviIClampSrcRangeWidth);
	XML::addNode(*doc, *node, "hdviIClampSinkWidth", m_hdviIClampSinkWidth);
	XML::addNode(*doc, *node, "hdviIClampSinkRangeWidth", m_hdviIClampSinkRangeWidth);	
	XML::addNode(*doc, *node, "hdviVLimitHiWidth", m_hdviVLimitHiWidth);
	XML::addNode(*doc, *node, "hdviVLimitHiRangeWidth", m_hdviVLimitHiRangeWidth);
	XML::addNode(*doc, *node, "hdviVLimitLoWidth", m_hdviVLimitLoWidth);
	XML::addNode(*doc, *node, "hdviVLimitLoRangeWidth", m_hdviVLimitLoRangeWidth);
	XML::addNode(*doc, *node, "hdviILimitHiWidth", m_hdviILimitHiWidth);
	XML::addNode(*doc, *node, "hdviILimitHiRangeWidth", m_hdviILimitHiRangeWidth);
	XML::addNode(*doc, *node, "hdviILimitLoWidth", m_hdviILimitLoWidth);
	XML::addNode(*doc, *node, "hdviILimitLoRangeWidth", m_hdviILimitLoRangeWidth);
	XML::addNode(*doc, *node, "hdviSlewRateSettingWidth", m_hdviSlewRateSettingWidth);
	XML::addNode(*doc, *node, "hdviCaptureSampleCountWidth", m_hdviCaptureSampleCountWidth);
	XML::addNode(*doc, *node, "hdviLoopModeWidth", m_hdviLoopModeWidth);
	XML::addNode(*doc, *node, "hdviStartAddrWidth", m_hdviStartAddrWidth);
	XML::addNode(*doc, *node, "hdviStopAddrWidth", m_hdviStopAddrWidth);
	XML::addNode(*doc, *node, "hdviRunModeWidth", m_hdviRunModeWidth);
	XML::addNode(*doc, *node, "hdviClockFrequenceyWidth", m_hdviClockFrequenceyWidth);
	XML::addNode(*doc, *node, "hdviIsBusyWidth", m_hdviIsBusyWidth);
	XML::addNode(*doc, *node, "hdviHasAlarmWidth", m_hdviHasAlarmWidth);
	XML::addNode(*doc, *node, "hdviAlarmLimitWidth", m_hdviAlarmLimitWidth);
	XML::addNode(*doc, *node, "hdviAlarmCondWidth", m_hdviAlarmCondWidth);
	XML::addNode(*doc, *node, "hdviRealtimeAlarmWidth", m_hdviRealtimeAlarmWidth);
	XML::addNode(*doc, *node, "hdviLatchedAlarmWidth", m_hdviLatchedAlarmWidth);
	XML::addNode(*doc, *node, "hdviWaveformNumWidth", m_hdviWaveformNumWidth);
	XML::addNode(*doc, *node, "hdviWaveformNameWidth", m_hdviWaveformNameWidth);
	XML::addNode(*doc, *node, "hdviWaveformAddrWidth", m_hdviWaveformAddrWidth);
	XML::addNode(*doc, *node, "hdviWaveformSizeWidth", m_hdviWaveformSizeWidth);
	

	parent->appendChild(node);


	std::vector<std::string> name;
	std::vector<std::string>::iterator nameIter;

	for (std::map<std::string, CSCJobVisualizeSetting*>::const_iterator pos =
	       m_jobVisualizeSetting.begin(); pos != m_jobVisualizeSetting.end(); ++pos) {
		DOMElement *node = doc->createElement(X("Job"));
		node->setAttribute(X("Name"), X(pos->first.c_str()));
		CSCJobVisualizeSetting* setting = pos->second;

		// Pinstate Settings Dialog
		DOMElement *pinstatenode = doc->createElement(X("Pinstate"));
		name = setting->getPinstateSignalName();
		for (nameIter = name.begin(); 
		     nameIter != name.end(); ++nameIter) {
			XML::addNode(*doc, *pinstatenode, "Signal", *nameIter);
		}
		name = setting->getPinstateParamName();
		for (nameIter = name.begin(); 
		     nameIter != name.end(); ++nameIter) {
			XML::addNode(*doc, *pinstatenode, "Parameter", *nameIter);
		}
		node->appendChild(pinstatenode);

		// Pinpmu Settings Dialog
		DOMElement *pinpmunode = doc->createElement(X("Pinpmu"));
		name = setting->getPinpmuSignalName();
		for (nameIter = name.begin(); 
		     nameIter != name.end(); ++nameIter) {
			XML::addNode(*doc, *pinpmunode, "Signal", *nameIter);
		}
		name = setting->getPinpmuParamName();
		for (nameIter = name.begin(); 
		     nameIter != name.end(); ++nameIter) {
			XML::addNode(*doc, *pinpmunode, "Parameter", *nameIter);
		}
		node->appendChild(pinpmunode);

		// Timing Settings Dialog
		DOMElement *timingnode = doc->createElement(X("Timing"));
		std::vector<CSCJobVisualizeSetting::timingTriplet*>timingName = setting->getTimingName();
		std::vector<CSCJobVisualizeSetting::timingTriplet*>::iterator timingIter;
		for (timingIter = timingName.begin(); 
		     timingIter != timingName.end(); ++timingIter) {
		  DOMElement *timingname = doc->createElement(X("Name"));
		  timingname->setAttribute(X("TimingName"), X((*timingIter)->timingName.c_str()));
		  timingname->setAttribute(X("WftName"), X((*timingIter)->wftName.c_str()));
		  timingname->setAttribute(X("SignalName"), X((*timingIter)->signalName.c_str()));
		  timingnode->appendChild(timingname);
		}
		name = setting->getTimingParamName();
		for (nameIter = name.begin(); 
		     nameIter != name.end(); ++nameIter) {
			XML::addNode(*doc, *timingnode, "Parameter", *nameIter);
		}
		node->appendChild(timingnode);

		// Dps Settings Dialog
		DOMElement *dpsnode = doc->createElement(X("Dps"));
		name = setting->getDpsSignalName();
		for (nameIter = name.begin(); 
		     nameIter != name.end(); ++nameIter) {
			XML::addNode(*doc, *dpsnode, "Signal", *nameIter);
		}
		name = setting->getDpsParamName();
		for (nameIter = name.begin(); 
		     nameIter != name.end(); ++nameIter) {
			XML::addNode(*doc, *dpsnode, "Parameter", *nameIter);
		}
		node->appendChild(dpsnode);

		// Vis Settings Dialog
		DOMElement *visnode = doc->createElement(X("Vis"));
		name = setting->getVisSignalName();
		for (nameIter = name.begin(); 
		     nameIter != name.end(); ++nameIter) {
			XML::addNode(*doc, *visnode, "Signal", *nameIter);
		}
		name = setting->getVisParamName();
		for (nameIter = name.begin(); 
		     nameIter != name.end(); ++nameIter) {
			XML::addNode(*doc, *visnode, "Parameter", *nameIter);
		}
		node->appendChild(visnode);

		// Dibu Settings Dialog
		DOMElement *dibunode = doc->createElement(X("Dibu"));
		name = setting->getDibuSignalName();
		for (nameIter = name.begin(); 
		     nameIter != name.end(); ++nameIter) {
			XML::addNode(*doc, *dibunode, "Signal", *nameIter);
		}
		name = setting->getDibuParamName();
		for (nameIter = name.begin(); 
		     nameIter != name.end(); ++nameIter) {
			XML::addNode(*doc, *dibunode, "Parameter", *nameIter);
		}
		node->appendChild(dibunode);

		// Hdvi Settings Dialog
		DOMElement *hdvinode = doc->createElement(X("Hdvi"));
		name = setting->getHdviSignalName();
		for (nameIter = name.begin(); 
		     nameIter != name.end(); ++nameIter) {
			XML::addNode(*doc, *hdvinode, "Signal", *nameIter);
		}
		name = setting->getHdviParamName();
		for (nameIter = name.begin(); 
		     nameIter != name.end(); ++nameIter) {
			XML::addNode(*doc, *hdvinode, "Parameter", *nameIter);
		}
		node->appendChild(hdvinode);


		parent->appendChild(node);
	}
}

void CSCVisualizeJobOptions::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCVisualizeJobOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);

	DOMNodeList *nodeList = parent->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *node = nodeList->item(i);
		if (node->getNodeType() == DOMNode::ELEMENT_NODE) {
			std::string tag(Str(node->getNodeName()));
			if (tag == "Job") {
				std::string jobName;
				CSCJobVisualizeSetting *setting;
				if (node->hasAttributes() == false) {
					continue;
				}
				DOMNamedNodeMap *attributes = node->getAttributes();
				for (XMLSize_t j = 0; j < attributes->getLength(); ++j) {
					DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(j));
					std::string name(Str(attr->getName()));
					std::string value(Str(attr->getValue()));
					if (name == "Name") {
						jobName = value;
					}
				}

				if (jobName.empty() == true) {
					continue;
				} else {
				  setting = new CSCJobVisualizeSetting(jobName);
				  m_jobVisualizeSetting.insert(std::make_pair(jobName, setting));
				}

				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t j = 0; j < childNodeList->getLength(); ++j) {
					DOMNode *childNode = childNodeList->item(j);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Pinstate") {
						  DOMNodeList *pinstateNodeList = childNode->getChildNodes();
						  for (XMLSize_t i = 0; i < pinstateNodeList->getLength(); ++i) {
						    DOMNode *pinstateNode = pinstateNodeList->item(i);
						    if (pinstateNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						      std::string pinstateTag(Str(pinstateNode->getNodeName()));
						      if (pinstateTag == "Signal") {
							std::string signalName;
							XML::getNodeValue(*pinstateNode, signalName);
							setting->addPinstateSignalName(signalName);
						      } else if (pinstateTag == "Parameter") {
							std::string paramName;
							XML::getNodeValue(*pinstateNode, paramName);
							setting->addPinstateParamName(paramName);
						      }
						    }
						  }
						} else if (childTag == "Pinpmu") {
						  DOMNodeList *pinpmuNodeList = childNode->getChildNodes();
						  for (XMLSize_t i = 0; i < pinpmuNodeList->getLength(); ++i) {
						    DOMNode *pinpmuNode = pinpmuNodeList->item(i);
						    if (pinpmuNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						      std::string pinpmuTag(Str(pinpmuNode->getNodeName()));
						      if (pinpmuTag == "Signal") {
							std::string signalName;
							XML::getNodeValue(*pinpmuNode, signalName);
							setting->addPinpmuSignalName(signalName);
						      } else if (pinpmuTag == "Parameter") {
							std::string paramName;
							XML::getNodeValue(*pinpmuNode, paramName);
							setting->addPinpmuParamName(paramName);
						      }
						    }
						  }
						} else if (childTag == "Timing") {
						  DOMNodeList *timingNodeList = childNode->getChildNodes();
						  for (XMLSize_t i = 0; i < timingNodeList->getLength(); ++i) {
						    DOMNode *timingNode = timingNodeList->item(i);
						    if (timingNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						      std::string timingTag(Str(timingNode->getNodeName()));
						      if (timingTag == "Name") {
							if (timingNode->hasAttributes() == false) {
							  continue;
							}
							std::string timingName, wftName, signalName;
							DOMNamedNodeMap *attributes = timingNode->getAttributes();
							for (XMLSize_t j = 0; j < attributes->getLength(); ++j) {
							  DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(j));
							  std::string name(Str(attr->getName()));
							  std::string value(Str(attr->getValue()));
							  if (name == "TimingName") {
							    timingName = value;
							  } else if (name == "WftName") {
							    wftName = value;
							  } else if (name == "SignalName") {
							    signalName = value;
							  }
							}
							if ((timingName.empty() == true) ||
							    (wftName.empty() == true) ||
							    (signalName.empty() == true)) {
							  continue;
							}
							setting->addTimingName(timingName, wftName, signalName);
						      } else if (timingTag == "Parameter") {
							std::string paramName;
							XML::getNodeValue(*timingNode, paramName);
							setting->addTimingParamName(paramName);
						      }
						    }
						  }
						} else if (childTag == "Dps") {
						  DOMNodeList *dpsNodeList = childNode->getChildNodes();
						  for (XMLSize_t i = 0; i < dpsNodeList->getLength(); ++i) {
						    DOMNode *dpsNode = dpsNodeList->item(i);
						    if (dpsNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						      std::string dpsTag(Str(dpsNode->getNodeName()));
						      if (dpsTag == "Signal") {
							std::string signalName;
							XML::getNodeValue(*dpsNode, signalName);
							setting->addDpsSignalName(signalName);
						      } else if (dpsTag == "Parameter") {
							std::string paramName;
							XML::getNodeValue(*dpsNode, paramName);
							setting->addDpsParamName(paramName);
						      }
						    }
						  }
						} else if (childTag == "Vis") {
						  DOMNodeList *visNodeList = childNode->getChildNodes();
						  for (XMLSize_t i = 0; i < visNodeList->getLength(); ++i) {
						    DOMNode *visNode = visNodeList->item(i);
						    if (visNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						      std::string visTag(Str(visNode->getNodeName()));
						      if (visTag == "Signal") {
							std::string signalName;
							XML::getNodeValue(*visNode, signalName);
							setting->addVisSignalName(signalName);
						      } else if (visTag == "Parameter") {
							std::string paramName;
							XML::getNodeValue(*visNode, paramName);
							setting->addVisParamName(paramName);
						      }
						    }
						  }
						} else if (childTag == "Dibu") {
						  DOMNodeList *dibuNodeList = childNode->getChildNodes();
						  for (XMLSize_t i = 0; i < dibuNodeList->getLength(); ++i) {
						    DOMNode *dibuNode = dibuNodeList->item(i);
						    if (dibuNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						      std::string dibuTag(Str(dibuNode->getNodeName()));
						      if (dibuTag == "Signal") {
							std::string signalName;
							XML::getNodeValue(*dibuNode, signalName);
							setting->addDibuSignalName(signalName);
						      } else if (dibuTag == "Parameter") {
							std::string paramName;
							XML::getNodeValue(*dibuNode, paramName);
							setting->addDibuParamName(paramName);
						      }
						    }
						  }
						} else if (childTag == "Hdvi") {
						  DOMNodeList *hdviNodeList = childNode->getChildNodes();
						  for (XMLSize_t i = 0; i < hdviNodeList->getLength(); ++i) {
						    DOMNode *hdviNode = hdviNodeList->item(i);
						    if (hdviNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						      std::string hdviTag(Str(hdviNode->getNodeName()));
						      if (hdviTag == "Signal") {
							std::string signalName;
							XML::getNodeValue(*hdviNode, signalName);
							setting->addHdviSignalName(signalName);
						      } else if (hdviTag == "Parameter") {
							std::string paramName;
							XML::getNodeValue(*hdviNode, paramName);
							setting->addHdviParamName(paramName);
						      }
						    }
						  }
						}
					}
				}
			} else if (tag == "GlobalColumnWidths") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t i = 0; i < childNodeList->getLength(); ++i) {
					DOMNode *childNode = childNodeList->item(i);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "SignalId") {
							XML::getNodeValue(*childNode, m_globalSignalIdWidth);
						} else if (childTag == "Module") {
							XML::getNodeValue(*childNode, m_globalModWidth);
						} else if (childTag == "Slot") {
							XML::getNodeValue(*childNode, m_globalSlotWidth);
						} else if (childTag == "Channel"){
							XML::getNodeValue(*childNode, m_globalChanWidth);
						} else if (childTag == "Type") {
							XML::getNodeValue(*childNode, m_globalTypeWidth);
						}
					}
				}
			} else if (tag == "PinstateColumnWidths") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t i = 0; i < childNodeList->getLength(); ++i) {
					DOMNode *childNode = childNodeList->item(i);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Signal") {
							XML::getNodeValue(*childNode, m_pinstateSignalWidth);
						} else if (childTag == "Vih") {
							XML::getNodeValue(*childNode, m_pinstateVihWidth);
						} else if (childTag == "Vil") {
							XML::getNodeValue(*childNode, m_pinstateVilWidth);
						} else if (childTag == "Vihh") {
							XML::getNodeValue(*childNode, m_pinstateVihhWidth);
						} else if (childTag == "DriveRange") {
							XML::getNodeValue(*childNode, m_pinstateDRangeWidth);
						} else if (childTag == "DriveEnable") {
							XML::getNodeValue(*childNode, m_pinstateDEnableWidth);
						} else if (childTag == "State") {
							XML::getNodeValue(*childNode, m_pinstateStateWidth);
						} else if (childTag == "Mode") {
							XML::getNodeValue(*childNode, m_pinstateModeWidth);
						} else if (childTag == "Voh") {
							XML::getNodeValue(*childNode, m_pinstateVohWidth);
						} else if (childTag == "Vol") {
							XML::getNodeValue(*childNode, m_pinstateVolWidth);
						} else if (childTag == "CompareRange") {
							XML::getNodeValue(*childNode, m_pinstateCRangeWidth);
						} else if (childTag == "CompareEnable") {
							XML::getNodeValue(*childNode, m_pinstateCEnableWidth);
						}
					}
				}
			} else if (tag == "PinpmuColumnWidths") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t i = 0; i < childNodeList->getLength(); ++i) {
					DOMNode *childNode = childNodeList->item(i);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Signal") {
							XML::getNodeValue(*childNode, m_pinpmuSignalWidth);
						} else if (childTag == "Mode") {
							XML::getNodeValue(*childNode, m_pinpmuModeWidth);
						} else if (childTag == "Connect") {
							XML::getNodeValue(*childNode, m_pinpmuConnectWidth);
						} else if (childTag == "TurnOn") {
							XML::getNodeValue(*childNode, m_pinpmuTurnOnWidth);
						} else if (childTag == "VForce") {
							XML::getNodeValue(*childNode, m_pinpmuVForceWidth);
						} else if (childTag == "VLimitHi") {
							XML::getNodeValue(*childNode, m_pinpmuVLimitHiWidth);
						} else if (childTag == "VLimitLo") {
							XML::getNodeValue(*childNode, m_pinpmuVLimitLoWidth);
						} else if (childTag == "VRange") {
							XML::getNodeValue(*childNode, m_pinpmuVRangeWidth);
						} else if (childTag == "IForce") {
							XML::getNodeValue(*childNode, m_pinpmuIForceWidth);
						} else if (childTag == "ILimitHi") {
							XML::getNodeValue(*childNode, m_pinpmuILimitHiWidth);
						} else if (childTag == "ILimitLo") {
							XML::getNodeValue(*childNode, m_pinpmuILimitLoWidth);
						} else if (childTag == "IRange") {
							XML::getNodeValue(*childNode, m_pinpmuIRangeWidth);
						} else if (childTag == "ClampHi") {
							XML::getNodeValue(*childNode, m_pinpmuClampHiWidth);
						} else if (childTag == "ClampLo") {
							XML::getNodeValue(*childNode, m_pinpmuClampLoWidth);
						} else if (childTag == "ClampRange") {
							XML::getNodeValue(*childNode, m_pinpmuClampRangeWidth);
						} else if (childTag == "ClampEnable") {
							XML::getNodeValue(*childNode, m_pinpmuClampEnableWidth);
						} else if (childTag == "ADCCmpPFResult") {
							XML::getNodeValue(*childNode, m_pinpmuADCCmpPFResultWidth);
						} else if (childTag == "ADCConnect") {
							XML::getNodeValue(*childNode, m_pinpmuADCConnectWidth);
						} else if (childTag == "ADCDelay") {
							XML::getNodeValue(*childNode, m_pinpmuADCDelayWidth);
						} else if (childTag == "ADCMeasure") {
							XML::getNodeValue(*childNode, m_pinpmuADCMeasureWidth);
						}
					}
				}
			} else if (tag == "TimingColumnWidths") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t i = 0; i < childNodeList->getLength(); ++i) {
					DOMNode *childNode = childNodeList->item(i);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Timing") {
							XML::getNodeValue(*childNode, m_timingTimingWidth);
						} else if (childTag == "Wft") {
							XML::getNodeValue(*childNode, m_timingWftWidth);
						} else if (childTag == "Period") {
							XML::getNodeValue(*childNode, m_timingPeriodWidth);
						} else if (childTag == "Signal") {
							XML::getNodeValue(*childNode, m_timingSignalWidth);
						} else if (childTag == "Wfc") {
							XML::getNodeValue(*childNode, m_timingWfcWidth);
						} else if (childTag == "Evt0") {
							XML::getNodeValue(*childNode, m_timingEvt0Width);
						} else if (childTag == "Evt0Val") {
							XML::getNodeValue(*childNode, m_timingEvt0ValWidth);
						} else if (childTag == " Evt1") {
							XML::getNodeValue(*childNode, m_timingEvt1Width);
						} else if (childTag == "Evt1Val") {
							XML::getNodeValue(*childNode, m_timingEvt1ValWidth);
						} else if (childTag == "Evt2") {
							XML::getNodeValue(*childNode, m_timingEvt2Width);
						} else if (childTag == "Evt2Val") {
							XML::getNodeValue(*childNode, m_timingEvt2ValWidth);
						} else if (childTag == "Evt3") {
							XML::getNodeValue(*childNode, m_timingEvt3Width);
						} else if (childTag == "Evt3Val") {
							XML::getNodeValue(*childNode, m_timingEvt3ValWidth);
						}
					}
				}
			} else if (tag == "DpsColumnWidths") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t i = 0; i < childNodeList->getLength(); ++i) {
					DOMNode *childNode = childNodeList->item(i);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Signal") {
							XML::getNodeValue(*childNode, m_dpsSignalWidth);
						} else if (childTag == "Index") {
							XML::getNodeValue(*childNode, m_dpsIndexWidth);
						} else if (childTag == "Connect") {
							XML::getNodeValue(*childNode, m_dpsConnectWidth);
						} else if (childTag == "VForce") {
							XML::getNodeValue(*childNode, m_dpsVForceWidth);
						} else if (childTag == "VForceRange") {
							XML::getNodeValue(*childNode, m_dpsVForceRangeWidth);
						} else if (childTag == "Mode") {
							XML::getNodeValue(*childNode, m_dpsModeWidth);
						} else if (childTag == "Filter") {
							XML::getNodeValue(*childNode, m_dpsFilterWidth);
						} else if (childTag == "LimitHi") {
							XML::getNodeValue(*childNode, m_dpsLimitHiWidth);
						} else if (childTag == "LimitLo") {
							XML::getNodeValue(*childNode, m_dpsLimitLoWidth);
						} else if (childTag == "IRange") {
							XML::getNodeValue(*childNode, m_dpsIRangeWidth);
						} else if (childTag == "VRange") {
							XML::getNodeValue(*childNode, m_dpsVRangeWidth);
						} else if (childTag == "Sample") {
							XML::getNodeValue(*childNode, m_dpsSampleWidth);
						} else if (childTag == "Interval") {
							XML::getNodeValue(*childNode, m_dpsIntervalWidth);
						} else if (childTag == "Delay") {
							XML::getNodeValue(*childNode, m_dpsDelayWidth);
						} else if (childTag == "Clamp") {
							XML::getNodeValue(*childNode, m_dpsClampWidth);
						} else if (childTag == "ClampRange") {
							XML::getNodeValue(*childNode, m_dpsClampRangeWidth);
						} else if (childTag == "Result") {
							XML::getNodeValue(*childNode, m_dpsResultWidth);
						} else if (childTag == "PFResult") {
							XML::getNodeValue(*childNode, m_dpsPFResultWidth);
						}
						
					}
				}
			} else if (tag == "VisColumnWidths") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t i = 0; i < childNodeList->getLength(); ++i) {
					DOMNode *childNode = childNodeList->item(i);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Signal") {
							XML::getNodeValue(*childNode, m_visSignalWidth);
						} else if (childTag == "VGateState") {
							XML::getNodeValue(*childNode, m_visVGateStateWidth);
						} else if (childTag == "IGateState") {
							XML::getNodeValue(*childNode, m_visIGateStateWidth);
						} else if (childTag == "OGateHi") {
							XML::getNodeValue(*childNode, m_visOGateHiWidth);
						} else if (childTag == "OGateLo") {
							XML::getNodeValue(*childNode, m_visOGateLoWidth);
						} else if (childTag == "KelvinLink") {
							XML::getNodeValue(*childNode, m_visKelvinLinkWidth);
						} else if (childTag == "KelvinClamp") {
							XML::getNodeValue(*childNode, m_visKelvinClampWidth);
						} else if (childTag == "PowerAmp") {
							XML::getNodeValue(*childNode, m_visPwrAmpWidth);
						} else if (childTag == "VForce") {
							XML::getNodeValue(*childNode, m_visVForceWidth);
						} else if (childTag == "VForceRange") {
							XML::getNodeValue(*childNode, m_visVForceRangeWidth);
						} else if (childTag == "ClampPlus") {
							XML::getNodeValue(*childNode, m_visClampPlusWidth);
						} else if (childTag == "ClampMinus") {
							XML::getNodeValue(*childNode, m_visClampMinusWidth);
						} else if (childTag == "ClampRange") {
							XML::getNodeValue(*childNode, m_visClampRangeWidth);
						} else if (childTag == "IRange") {
							XML::getNodeValue(*childNode, m_visIRangeWidth);
						} else if (childTag == "MeasMode") {
							XML::getNodeValue(*childNode, m_visMeasModeWidth);
						} else if (childTag == "DiffVRange") {
							XML::getNodeValue(*childNode, m_visDiffVRangeWidth);
						} else if (childTag == "Filter") {
							XML::getNodeValue(*childNode, m_visFilterWidth);
						} else if (childTag == "SampleMode") {
							XML::getNodeValue(*childNode, m_visSampleModeWidth);
						} else if (childTag == "SampleNumber") {
							XML::getNodeValue(*childNode, m_visSampleNumberWidth);
						} else if (childTag == "Frequency") {
							XML::getNodeValue(*childNode, m_visFreqWidth);
						} else if (childTag == "Periodic") {
							XML::getNodeValue(*childNode, m_visPeriodicWidth);
						} else if (childTag == "SlewRate") {
							XML::getNodeValue(*childNode, m_visSlewRateWidth);
						} else if (childTag == "Compensation") {
							XML::getNodeValue(*childNode, m_visCompWidth);
						} else if (childTag == "Delay") {
							XML::getNodeValue(*childNode, m_visDelayWidth);
						} else if (childTag == "LimitHi") {
							XML::getNodeValue(*childNode, m_visLimitHiWidth);
						} else if (childTag == "LimitLo") {
							XML::getNodeValue(*childNode, m_visLimitLoWidth);
						} else if (childTag == "Result") {
							XML::getNodeValue(*childNode, m_visResultWidth);
						} else if (childTag == "PFResult") {
							XML::getNodeValue(*childNode, m_visPFResultWidth);
						}
					}
				}
			} else if (tag == "DibuColumnWidths") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t i = 0; i < childNodeList->getLength(); ++i) {
					DOMNode *childNode = childNodeList->item(i);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Signal") {
							XML::getNodeValue(*childNode, m_dibuSignalWidth);
						} else if (childTag == "ChannelType") {
							XML::getNodeValue(*childNode, m_dibuChanTypeWidth);
						} else if (childTag == "Status") {
							XML::getNodeValue(*childNode, m_dibuStatusWidth);
						} else if (childTag == "Connect") {
							XML::getNodeValue(*childNode, m_dibuConnectWidth);
						} else if (childTag == "SupplyStatus") {
							XML::getNodeValue(*childNode, m_dibuSupplyStatWidth);
						} else if (childTag == "SupplyMode") {
							XML::getNodeValue(*childNode, m_dibuSupplyModeWidth);
						} else if (childTag == "CBitsValue") {
							XML::getNodeValue(*childNode, m_dibuCBitsValWidth);
						} else if (childTag == "CBitsReadValue") {
							XML::getNodeValue(*childNode, m_dibuCBitsReadValWidth);
						}
					}
				}
			} else if (tag == "HdviColumnWidths") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t i = 0; i < childNodeList->getLength(); ++i) {
					DOMNode *childNode = childNodeList->item(i);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "hdviSignalWidth") {
							XML::getNodeValue(*childNode, m_hdviSignalWidth);
						} else if (childTag == "hdviModeWidth") {
							XML::getNodeValue(*childNode, m_hdviModeWidth);
						} else if (childTag == "hdviConForceLoopWidth") {
							XML::getNodeValue(*childNode, m_hdviConForceLoopWidth);
						} else if (childTag == "hdviConSenseWidth") {
							XML::getNodeValue(*childNode, m_hdviConSenseWidth);
						} else if (childTag == "hdviForceModeWidth") {
							XML::getNodeValue(*childNode, m_hdviForceModeWidth);
						} else if (childTag == "hdviVForceWidth") {
							XML::getNodeValue(*childNode, m_hdviVForceWidth);
						} else if (childTag == "hdviVForceRangeWidth") {
							XML::getNodeValue(*childNode, m_hdviVForceRangeWidth);
						} else if (childTag == "hdviIForceWidth") {
							XML::getNodeValue(*childNode, m_hdviIForceWidth);
						} else if (childTag == "hdviIForceRangeWidth") {
							XML::getNodeValue(*childNode, m_hdviIForceRangeWidth);
						} else if (childTag == "hdviVClampStatusWidth") {
							XML::getNodeValue(*childNode, m_hdviVClampStatusWidth);
						} else if (childTag == "hdviVClampHiWidth") {
							XML::getNodeValue(*childNode, m_hdviVClampHiWidth);
						} else if (childTag == "hdviVClampHiRangeWidth") {
							XML::getNodeValue(*childNode, m_hdviVClampHiRangeWidth);
						} else if (childTag == "hdviVClampLoWidth") {
							XML::getNodeValue(*childNode, m_hdviVClampLoWidth);
						} else if (childTag == "hdviVClampLoRangeWidth") {
							XML::getNodeValue(*childNode, m_hdviVClampLoRangeWidth);
						} else if (childTag == "hdviIClampStatusWidth") {
							XML::getNodeValue(*childNode, m_hdviIClampStatusWidth);
						} else if (childTag == "hdviIClampSrcWidth") {
							XML::getNodeValue(*childNode, m_hdviIClampSrcWidth);
						} else if (childTag == "hdviIClampSrcRangeWidth") {
							XML::getNodeValue(*childNode, m_hdviIClampSrcRangeWidth);
						} else if (childTag == "hdviIClampSinkWidth") {
							XML::getNodeValue(*childNode, m_hdviIClampSinkWidth);
						} else if (childTag == "hdviIClampSinkRangeWidth") {
							XML::getNodeValue(*childNode, m_hdviIClampSinkRangeWidth);
						} else if (childTag == "hdviVLimitHiWidth") {
							XML::getNodeValue(*childNode, m_hdviVLimitHiWidth);
						} else if (childTag == "hdviVLimitHiRangeWidth") {
							XML::getNodeValue(*childNode, m_hdviVLimitHiRangeWidth);
						} else if (childTag == "hdviVLimitLoWidth") {
							XML::getNodeValue(*childNode, m_hdviVLimitLoWidth);
						} else if (childTag == "hdviVLimitLoRangeWidth") {
							XML::getNodeValue(*childNode, m_hdviVLimitLoRangeWidth);
						} else if (childTag == "hdviILimitHiWidth") {
							XML::getNodeValue(*childNode, m_hdviILimitHiWidth);
						} else if (childTag == "hdviILimitHiRangeWidth") {
							XML::getNodeValue(*childNode, m_hdviILimitHiRangeWidth);
						} else if (childTag == "hdviILimitLoRangeWidth") {
							XML::getNodeValue(*childNode, m_hdviILimitLoRangeWidth);
						} else if (childTag == "hdviSlewRateSettingWidth") {
							XML::getNodeValue(*childNode, m_hdviSlewRateSettingWidth);
						} else if (childTag == "hdviCaptureSampleCountWidth") {
							XML::getNodeValue(*childNode, m_hdviCaptureSampleCountWidth);
						} else if (childTag == "hdviLoopModeWidth") {
							XML::getNodeValue(*childNode, m_hdviLoopModeWidth);
						} else if (childTag == "hdviStartAddrWidth") {
							XML::getNodeValue(*childNode, m_hdviStartAddrWidth);
						} else if (childTag == "hdviStopAddrWidth") {
							XML::getNodeValue(*childNode, m_hdviStopAddrWidth);
						} else if (childTag == "hdviRunModeWidth") {
							XML::getNodeValue(*childNode, m_hdviRunModeWidth);
						} else if (childTag == "hdviClockFrequenceyWidth") {
							XML::getNodeValue(*childNode, m_hdviClockFrequenceyWidth);
						} else if (childTag == "hdviIsBusyWidth") {
							XML::getNodeValue(*childNode, m_hdviIsBusyWidth);
						} else if (childTag == "hdviHasAlarmWidth") {
							XML::getNodeValue(*childNode, m_hdviHasAlarmWidth);
						} else if (childTag == "hdviAlarmLimitWidth") {
							XML::getNodeValue(*childNode, m_hdviAlarmLimitWidth);
						} else if (childTag == "hdviAlarmCondWidth") {
							XML::getNodeValue(*childNode, m_hdviAlarmCondWidth);
						} else if (childTag == "hdviRealtimeAlarmWidth") {
							XML::getNodeValue(*childNode, m_hdviRealtimeAlarmWidth);
						} else if (childTag == "hdviLatchedAlarmWidth") {
							XML::getNodeValue(*childNode, m_hdviLatchedAlarmWidth);
						} else if (childTag == "hdviWaveformNumWidth") {
							XML::getNodeValue(*childNode, m_hdviWaveformNumWidth);
						} else if (childTag == "hdviWaveformNameWidth") {
							XML::getNodeValue(*childNode, m_hdviWaveformNameWidth);
						} else if (childTag == "hdviWaveformAddrWidth") {
							XML::getNodeValue(*childNode, m_hdviWaveformAddrWidth);
						} else if (childTag == "hdviWaveformSizeWidth") {
							XML::getNodeValue(*childNode, m_hdviWaveformSizeWidth);
						}
					}
				}
			}
		}
	}
}

