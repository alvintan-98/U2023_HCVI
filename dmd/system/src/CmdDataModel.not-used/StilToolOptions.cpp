#include <sstream>
#include "StilToolOptions.h"
#include "CSCCmdXMLUtils.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

using namespace cscCmdData;

void CSCStilToolOptions::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCStilToolOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(parent);

	DOMDocument *doc = parent->getOwnerDocument();

	XML::addNode(*doc, *parent, "ViewToolBar", m_options[ViewToolBar]);
	XML::addNode(*doc, *parent, "ViewPatExecExp", m_options[ViewPatExecExp]);
	XML::addNode(*doc, *parent, "ViewSpecBlkExp", m_options[ViewSpecBlkExp]);
	XML::addNode(*doc, *parent, "ViewLogWin", m_options[ViewLogWin]);
	XML::addNode(*doc, *parent, "SashPosition", m_sashPosition);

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
	m_modifiedTxtColor.toXML(*doc, *parent, "ModifiedTxtColor");
	m_modifiedBgdColor.toXML(*doc, *parent, "ModifiedBgdColor");
	m_afterExecuteTxtColor.toXML(*doc, *parent, "ExecutedTxtColor");
	m_afterExecuteBgdColor.toXML(*doc, *parent, "ExecutedBgdColor");
	m_dependTxtColor.toXML(*doc, *parent, "DependedTxtColor");
	m_dependBgdColor.toXML(*doc, *parent, "DependedBgdColor");
	m_searchedTxtColor.toXML(*doc, *parent, "SearchedTxtColor");
	m_searchedBgdColor.toXML(*doc, *parent, "SearchedBgdColor");
}

void CSCStilToolOptions::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCStilToolOptions::marshal - Null pointer");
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
			if (tag == "ViewToolBar") {
				XML::getNodeValue(*node, flag);
				m_options[ViewToolBar] = flag;
			} else if (tag == "ViewPatExecExp") {
				XML::getNodeValue(*node, flag);
				m_options[ViewPatExecExp] = flag;
			} else if (tag == "ViewSpecBlkExp") {
				XML::getNodeValue(*node, flag);
				m_options[ViewSpecBlkExp] = flag;
			} else if (tag == "ViewLogWin") {
				XML::getNodeValue(*node, flag);
				m_options[ViewLogWin] = flag;
			} else if (tag == "SashPosition") {
				XML::getNodeValue(*node, m_sashPosition);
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
			} else if (tag == "ModifiedTxtColor") {
				m_modifiedTxtColor.fromXML(*node);
			} else if (tag == "ModifiedBgdColor") {
				m_modifiedBgdColor.fromXML(*node);
			} else if (tag == "ExecutedTxtColor") {
				m_afterExecuteTxtColor.fromXML(*node);
			} else if (tag == "ExecutedBgdColor") {
				m_afterExecuteBgdColor.fromXML(*node);
			} else if (tag == "DependedTxtColor") {  
				m_dependTxtColor.fromXML(*node);
			} else if (tag == "DependedBgdColor") {
				m_dependBgdColor.fromXML(*node);
			} else if (tag == "SearchedTxtColor") {  
				m_searchedTxtColor.fromXML(*node);
			} else if (tag == "SearchedBgdColor") {
				m_searchedBgdColor.fromXML(*node);
			}
		}
	}
}

void CSCStilToolJobOptions::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCStilToolJobOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(parent);

	DOMDocument *doc = parent->getOwnerDocument();

	// Add the column widths
	DOMElement *node = doc->createElement(X("CategoryColumnWidths"));
	XML::addNode(*doc, *node, "Var", m_categoryVarWidth);
	XML::addNode(*doc, *node, "Selector", m_categorySelectorWidth);
	XML::addNode(*doc, *node, "SelectorName", m_categorySelectorNameWidth);
	XML::addNode(*doc, *node, "MeasValue", m_categoryMeasValueWidth);
	XML::addNode(*doc, *node, "MinExpr", m_categoryMinExprWidth);
	XML::addNode(*doc, *node, "MinVal", m_categoryMinValWidth);
	XML::addNode(*doc, *node, "TypExpr", m_categoryTypExprWidth);
	XML::addNode(*doc, *node, "TypVal", m_categoryTypValWidth);
	XML::addNode(*doc, *node, "MaxExpr", m_categoryMaxExprWidth);
	XML::addNode(*doc, *node, "MaxVal", m_categoryMaxValWidth);
	parent->appendChild(node);

	node = doc->createElement(X("DcLevelsColumnWidths"));
	XML::addNode(*doc, *node, "Signal", m_dclevelsSignalWidth);
	XML::addNode(*doc, *node, "VIHExpr", m_dclevelsVIHExprWidth);
	XML::addNode(*doc, *node, "VIHVal", m_dclevelsVIHValWidth);
	XML::addNode(*doc, *node, "VILExpr", m_dclevelsVILExprWidth);
	XML::addNode(*doc, *node, "VILVal", m_dclevelsVILValWidth);
	XML::addNode(*doc, *node, "VIHHExpr", m_dclevelsVIHHExprWidth);
	XML::addNode(*doc, *node, "VIHHVal", m_dclevelsVIHHValWidth);
	XML::addNode(*doc, *node, "VOHExpr", m_dclevelsVOHExprWidth);
	XML::addNode(*doc, *node, "VOHVal", m_dclevelsVOHValWidth);
	XML::addNode(*doc, *node, "VOLExpr", m_dclevelsVOLExprWidth);
	XML::addNode(*doc, *node, "VOLVal", m_dclevelsVOLValWidth);
	parent->appendChild(node);


	node = doc->createElement(X("HdviColumnWidths"));
	XML::addNode(*doc, *node, "Signal", m_hdviSignalWidth);
	XML::addNode(*doc, *node, "VisVForceExpr", m_hdviVisVForceExprWidth);
	XML::addNode(*doc, *node, "VisVForceVal", m_hdviVisVForceValWidth);
	XML::addNode(*doc, *node, "VisVForceRngExpr", m_hdviVisVForceRngExprWidth);
	XML::addNode(*doc, *node, "VisVForceRngVal", m_hdviVisVForceRngValWidth);
	XML::addNode(*doc, *node, "VisIForceExpr", m_hdviVisIForceExprWidth);
	XML::addNode(*doc, *node, "VisIForceVal", m_hdviVisIForceValWidth);
	XML::addNode(*doc, *node, "VisIForceRngExpr", m_hdviVisIForceRngExprWidth);
	XML::addNode(*doc, *node, "VisIForceRngVal", m_hdviVisIForceRngValWidth);
	XML::addNode(*doc, *node, "VisVClampHiExpr", m_hdviVisVClampHiExprWidth);
	XML::addNode(*doc, *node, "VisVClampHiVal", m_hdviVisVClampHiValWidth);
	XML::addNode(*doc, *node, "VisVClampHiRngExpr", m_hdviVisVClampHiRngExprWidth);
	XML::addNode(*doc, *node, "VisVClampHiRngVal", m_hdviVisVClampHiRngValWidth);
	XML::addNode(*doc, *node, "VisVClampLoExpr", m_hdviVisVClampLoExprWidth);
	XML::addNode(*doc, *node, "VisVClampLoVal", m_hdviVisVClampLoValWidth);
	XML::addNode(*doc, *node, "VisVClampLoRngExpr", m_hdviVisVClampLoRngExprWidth);
	XML::addNode(*doc, *node, "VisVClampLoRngVal", m_hdviVisVClampLoRngValWidth);
	XML::addNode(*doc, *node, "VisIClampSrcExpr", m_hdviVisIClampSrcExprWidth);
	XML::addNode(*doc, *node, "VisIClampSrcVal", m_hdviVisIClampSrcValWidth);
	XML::addNode(*doc, *node, "VisIClampSrcRngExpr", m_hdviVisIClampSrcRngExprWidth);
	XML::addNode(*doc, *node, "VisIClampSrcRngVal", m_hdviVisIClampSrcRngValWidth);
	XML::addNode(*doc, *node, "VisIClampSinkExpr", m_hdviVisIClampSinkExprWidth);
	XML::addNode(*doc, *node, "VisIClampSinkVal", m_hdviVisIClampSinkValWidth);
	XML::addNode(*doc, *node, "VisIClampSinkRngExpr", m_hdviVisIClampSinkRngExprWidth);
	XML::addNode(*doc, *node, "VisIClampSinkRngVal", m_hdviVisIClampSinkRngValWidth);
	XML::addNode(*doc, *node, "VisVLimitHiExpr", m_hdviVisVLimitHiExprWidth);
	XML::addNode(*doc, *node, "VisVLimitHiVal", m_hdviVisVLimitHiValWidth);
	XML::addNode(*doc, *node, "VisVLimitHiRngExpr", m_hdviVisVLimitHiRngExprWidth);
	XML::addNode(*doc, *node, "VisVLimitHiRngVal", m_hdviVisVLimitHiRngValWidth);
	XML::addNode(*doc, *node, "VisVLimitLoExpr", m_hdviVisVLimitLoExprWidth);
	XML::addNode(*doc, *node, "VisVLimitLoVal", m_hdviVisVLimitLoValWidth);
	XML::addNode(*doc, *node, "VisVLimitLoRngExpr", m_hdviVisVLimitLoRngExprWidth);
	XML::addNode(*doc, *node, "VisVLimitLoRngVal", m_hdviVisVLimitLoRngValWidth);
	XML::addNode(*doc, *node, "VisILimitHiExpr", m_hdviVisILimitHiExprWidth);
	XML::addNode(*doc, *node, "VisILimitHiVal", m_hdviVisILimitHiValWidth);
	XML::addNode(*doc, *node, "VisILimitHiRngExpr", m_hdviVisILimitHiRngExprWidth);
	XML::addNode(*doc, *node, "VisILimitHiRngVal", m_hdviVisILimitHiRngValWidth);
	XML::addNode(*doc, *node, "VisILimitLoExpr", m_hdviVisILimitLoExprWidth);
	XML::addNode(*doc, *node, "VisILimitLoVal", m_hdviVisILimitLoValWidth);
	XML::addNode(*doc, *node, "VisILimitLoRngExpr", m_hdviVisILimitLoRngExprWidth);
	XML::addNode(*doc, *node, "VisILimitLoRngVal", m_hdviVisILimitLoRngValWidth);
	XML::addNode(*doc, *node, "PasVForceExpr", m_hdviPasVForceExprWidth);
	XML::addNode(*doc, *node, "PasVForceVal", m_hdviPasVForceValWidth);
	XML::addNode(*doc, *node, "PasVForceRngExpr", m_hdviPasVForceRngExprWidth);
	XML::addNode(*doc, *node, "PasVForceRngVal", m_hdviPasVForceRngValWidth);
	XML::addNode(*doc, *node, "PasClockFreqExpr", m_hdviPasClockFreqExprWidth);
	XML::addNode(*doc, *node, "PasClockFreqVal", m_hdviPasClockFreqValWidth);
	parent->appendChild(node);

	node = doc->createElement(X("TimingColumnWidths"));
	XML::addNode(*doc, *node, "Wft", m_timingWftWidth);
	XML::addNode(*doc, *node, "PeriodExpr", m_timingPeriodExprWidth);
	XML::addNode(*doc, *node, "PeriodVal", m_timingPeriodValWidth);
	XML::addNode(*doc, *node, "Signal", m_timingSignalWidth);
	XML::addNode(*doc, *node, "Wfc", m_timingWfcWidth);
	XML::addNode(*doc, *node, "Evt0Expr", m_timingEvt0ExprWidth);
	XML::addNode(*doc, *node, "Evt0Val", m_timingEvt0ValWidth);
	XML::addNode(*doc, *node, "Evt0Event", m_timingEvt0EventWidth);

	XML::addNode(*doc, *node, "Evt1Expr", m_timingEvt1ExprWidth);
	XML::addNode(*doc, *node, "Evt1Val", m_timingEvt1ValWidth);
	XML::addNode(*doc, *node, "Evt1Event", m_timingEvt1EventWidth);

	XML::addNode(*doc, *node, "Evt2Expr", m_timingEvt2ExprWidth);
	XML::addNode(*doc, *node, "Evt2Val", m_timingEvt2ValWidth);
	XML::addNode(*doc, *node, "Evt2Event", m_timingEvt2EventWidth);

	XML::addNode(*doc, *node, "Evt3Expr", m_timingEvt3ExprWidth);
	XML::addNode(*doc, *node, "Evt3Val", m_timingEvt3ValWidth);
	XML::addNode(*doc, *node, "Evt3Event", m_timingEvt3EventWidth);
	parent->appendChild(node);

	node = doc->createElement(X("PatBurstColumnWidths"));
	XML::addNode(*doc, *node, "Pattern", m_patBurstPatternWidth);
	XML::addNode(*doc, *node, "StartAddr", m_patBurstStartAddrWidth);
	XML::addNode(*doc, *node, "Size", m_patBurstSizeWidth);
	XML::addNode(*doc, *node, "Label", m_patBurstLabelWidth);
	XML::addNode(*doc, *node, "Address", m_patBurstAddressWidth);
	parent->appendChild(node);
}

void CSCStilToolJobOptions::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCStilToolJobOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);

	DOMNodeList *nodeList = parent->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *node = nodeList->item(i);
		if (node->getNodeType() == DOMNode::ELEMENT_NODE) {
			std::string tag(Str(node->getNodeName()));
			if (tag == "CategoryColumnWidths") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t i = 0; i < childNodeList->getLength(); ++i) {
					DOMNode *childNode = childNodeList->item(i);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Var") {
							XML::getNodeValue(*childNode, m_categoryVarWidth);
						} else if (childTag == "Selector") {
							XML::getNodeValue(*childNode, m_categorySelectorWidth);
						} else if (childTag == "SelectorName") {
							XML::getNodeValue(*childNode, m_categorySelectorNameWidth);
						} else if (childTag == "MeasValue") {
							XML::getNodeValue(*childNode, m_categoryMeasValueWidth);
						} else if (childTag == "MinExpr") {
							XML::getNodeValue(*childNode, m_categoryMinExprWidth);
						} else if (childTag == "MinVal") {
							XML::getNodeValue(*childNode, m_categoryMinValWidth);
						} else if (childTag == "TypExpr") {
							XML::getNodeValue(*childNode, m_categoryTypExprWidth);
						} else if (childTag == "TypVal") {
							XML::getNodeValue(*childNode, m_categoryTypValWidth);
						} else if (childTag == "MaxExpr") {
							XML::getNodeValue(*childNode, m_categoryMaxExprWidth);
						} else if (childTag == "MaxVal") {
							XML::getNodeValue(*childNode, m_categoryMaxValWidth);
						}
					}
				}
			} else if (tag == "DcLevelsColumnWidths") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t i = 0; i < childNodeList->getLength(); ++i) {
					DOMNode *childNode = childNodeList->item(i);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Signal") {
							XML::getNodeValue(*childNode, m_dclevelsSignalWidth);
						} else if (childTag == "VIHExpr") {
							XML::getNodeValue(*childNode, m_dclevelsVIHExprWidth);
						} else if (childTag == "VIHVal") {
							XML::getNodeValue(*childNode, m_dclevelsVIHValWidth);
						} else if (childTag == "VOHExpr") {
							XML::getNodeValue(*childNode, m_dclevelsVOHExprWidth);
						} else if (childTag == "VOHVal") {
							XML::getNodeValue(*childNode, m_dclevelsVOHValWidth);
						} else if (childTag == "VIHHExpr") {
							XML::getNodeValue(*childNode, m_dclevelsVIHHExprWidth);
						} else if (childTag == "VIHHVal") {
							XML::getNodeValue(*childNode, m_dclevelsVIHHValWidth);
						} else if (childTag == "VOHExpr") {
							XML::getNodeValue(*childNode, m_dclevelsVOHExprWidth);
						} else if (childTag == "VOHVal") {
							XML::getNodeValue(*childNode, m_dclevelsVOHValWidth);
						} else if (childTag == "VOLExpr") {
							XML::getNodeValue(*childNode, m_dclevelsVOLExprWidth);
						} else if (childTag == "VOLVal") {
							XML::getNodeValue(*childNode, m_dclevelsVOLValWidth);
						}
					}
				}
			} else if (tag == "HdviColumnWidths") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t i = 0; i < childNodeList->getLength(); ++i) {
					DOMNode *childNode = childNodeList->item(i);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Signal") {
							XML::getNodeValue(*childNode, m_hdviSignalWidth);
						} else if (childTag == "VisVForceExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisVForceExprWidth);
						} else if (childTag == "VisVForceVal") {  
							XML::getNodeValue(*childNode, m_hdviVisVForceValWidth);
						} else if (childTag == "VisVForceRngExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisVForceRngExprWidth);
						} else if (childTag == "VisVForceRngVal") { 
							XML::getNodeValue(*childNode, m_hdviVisVForceRngValWidth);
						} else if (childTag == "VisIForceExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisIForceExprWidth);
						} else if (childTag == "VisIForceVal") { 
							XML::getNodeValue(*childNode, m_hdviVisIForceValWidth);
						} else if (childTag == "VisIForceRngExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisIForceRngExprWidth);
						} else if (childTag == "VisIForceRngVal") { 
							XML::getNodeValue(*childNode, m_hdviVisIForceRngValWidth);
						} else if (childTag == "VisVClampHiExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisVClampHiExprWidth);
						} else if (childTag == "VisVClampHiVal") { 
							XML::getNodeValue(*childNode, m_hdviVisVClampHiValWidth);
						} else if (childTag == "VisVClampHiRngExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisVClampHiRngExprWidth);
						} else if (childTag == "VisVClampHiRngVal") { 
							XML::getNodeValue(*childNode, m_hdviVisVClampHiRngValWidth);
						} else if (childTag == "VisVClampLoExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisVClampLoExprWidth);
						} else if (childTag == "VisVClampLoVal") { 
							XML::getNodeValue(*childNode, m_hdviVisVClampLoValWidth);
						} else if (childTag == "VisVClampLoRngExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisVClampLoRngExprWidth);
						} else if (childTag == "VisVClampLoRngVal") { 
							XML::getNodeValue(*childNode, m_hdviVisVClampLoRngValWidth);
						} else if (childTag == "VisIClampSrcExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisIClampSrcExprWidth);
						} else if (childTag == "VisIClampSrcVal") { 
							XML::getNodeValue(*childNode, m_hdviVisIClampSrcValWidth);
						} else if (childTag == "VisIClampSrcRngExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisIClampSrcRngExprWidth);
						} else if (childTag == "VisIClampSrcRngVal") { 
							XML::getNodeValue(*childNode, m_hdviVisIClampSrcRngValWidth);
						} else if (childTag == "VisIClampSinkExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisIClampSinkExprWidth);
						} else if (childTag == "VisIClampSinkVal") { 
							XML::getNodeValue(*childNode, m_hdviVisIClampSinkValWidth);
						} else if (childTag == "VisIClampSinkRngExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisIClampSinkRngExprWidth);
						} else if (childTag == "VisIClampSinkRngVal") { 
							XML::getNodeValue(*childNode, m_hdviVisIClampSinkRngValWidth);
						} else if (childTag == "VisVLimitHiExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisVLimitHiExprWidth);
						} else if (childTag == "VisVLimitHiVal") { 
							XML::getNodeValue(*childNode, m_hdviVisVLimitHiValWidth);
						} else if (childTag == "VisVLimitHiRngExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisVLimitHiRngExprWidth);
						} else if (childTag == "VisVLimitHiRngVal") { 
							XML::getNodeValue(*childNode, m_hdviVisVLimitHiRngValWidth);
						} else if (childTag == "VisVLimitLoExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisVLimitLoExprWidth);
						} else if (childTag == "VisVLimitLoVal") { 
							XML::getNodeValue(*childNode, m_hdviVisVLimitLoValWidth);
						} else if (childTag == "VisVLimitLoRngExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisVLimitLoRngExprWidth);
						} else if (childTag == "VisVLimitLoRngVal") { 
							XML::getNodeValue(*childNode, m_hdviVisVLimitLoRngValWidth);
						} else if (childTag == "VisILimitHiExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisILimitHiExprWidth);
						} else if (childTag == "VisILimitHiVal") { 
							XML::getNodeValue(*childNode, m_hdviVisILimitHiValWidth);
						} else if (childTag == "VisILimitHiRngExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisILimitHiRngExprWidth);
						} else if (childTag == "VisILimitHiRngVal") { 
							XML::getNodeValue(*childNode, m_hdviVisILimitHiRngValWidth);
						} else if (childTag == "VisILimitLoExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisILimitLoExprWidth);
						} else if (childTag == "VisILimitLoVal") { 
							XML::getNodeValue(*childNode, m_hdviVisILimitLoValWidth);
						} else if (childTag == "VisILimitLoRngExpr") { 
							XML::getNodeValue(*childNode, m_hdviVisILimitLoRngExprWidth);
						} else if (childTag == "VisILimitLoRngVal") { 
							XML::getNodeValue(*childNode, m_hdviVisILimitLoRngValWidth);
						} else if (childTag == "PasVForceExpr") { 
							XML::getNodeValue(*childNode, m_hdviPasVForceExprWidth);
						} else if (childTag == "PasVForceVal") { 
							XML::getNodeValue(*childNode, m_hdviPasVForceValWidth);
						} else if (childTag == "PasVForceRngExpr") { 
							XML::getNodeValue(*childNode, m_hdviPasVForceRngExprWidth);
						} else if (childTag == "PasVForceRngVal") { 
							XML::getNodeValue(*childNode, m_hdviPasVForceRngValWidth);
						} else if (childTag == "PasClockFreqExpr") { 
							XML::getNodeValue(*childNode, m_hdviPasClockFreqExprWidth);
						} else if (childTag == "PasClockFreqVal") { 
							XML::getNodeValue(*childNode, m_hdviPasClockFreqValWidth);
						}
					}
				}
			} else if (tag == "TimingColumnWidths") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t i = 0; i < childNodeList->getLength(); ++i) {
					DOMNode *childNode = childNodeList->item(i);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Wft") {
							XML::getNodeValue(*childNode, m_timingWftWidth);
						} else if (childTag == "PeriodExpr") {
							XML::getNodeValue(*childNode, m_timingPeriodExprWidth);
						} else if (childTag == "PeriodVal") {
							XML::getNodeValue(*childNode, m_timingPeriodValWidth);
						} else if (childTag == "Signal") {
							XML::getNodeValue(*childNode, m_timingSignalWidth);
						} else if (childTag == "Wfc") {
							XML::getNodeValue(*childNode, m_timingWfcWidth);
						} else if (childTag == "Evt0Expr") {
							XML::getNodeValue(*childNode, m_timingEvt0ExprWidth);
						} else if (childTag == "Evt0Val") {
							XML::getNodeValue(*childNode, m_timingEvt0ValWidth);
						} else if (childTag == "Evt0Event") {
							XML::getNodeValue(*childNode, m_timingEvt0EventWidth);
						} else if (childTag == "Evt1Expr") {
							XML::getNodeValue(*childNode, m_timingEvt1ExprWidth);
						} else if (childTag == "Evt1Val") {
							XML::getNodeValue(*childNode, m_timingEvt1ValWidth);
						} else if (childTag == "Evt1Event") {
							XML::getNodeValue(*childNode, m_timingEvt1EventWidth);
						} else if (childTag == "Evt2Expr") {
							XML::getNodeValue(*childNode, m_timingEvt2ExprWidth);
						} else if (childTag == "Evt2Val") {
							XML::getNodeValue(*childNode, m_timingEvt2ValWidth);
						} else if (childTag == "Evt2Event") {
							XML::getNodeValue(*childNode, m_timingEvt2EventWidth);
						} else if (childTag == "Evt3Expr") {
							XML::getNodeValue(*childNode, m_timingEvt3ExprWidth);
						} else if (childTag == "Evt3Val") {
							XML::getNodeValue(*childNode, m_timingEvt3ValWidth);
						} else if (childTag == "Evt3Event") {
							XML::getNodeValue(*childNode, m_timingEvt3EventWidth);
						}
					}
				}
			} else if (tag == "PatBurstColumnWidths") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t i = 0; i < childNodeList->getLength(); ++i) {
					DOMNode *childNode = childNodeList->item(i);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Pattern") {
							XML::getNodeValue(*childNode, m_patBurstPatternWidth);
						} else if (childTag == "StartAddr") {
							XML::getNodeValue(*childNode, m_patBurstStartAddrWidth);
						} else if (childTag == "Size") {
							XML::getNodeValue(*childNode, m_patBurstSizeWidth);
						} else if (childTag == "Label") {
							XML::getNodeValue(*childNode, m_patBurstLabelWidth);
						} else if (childTag == "Address") {
							XML::getNodeValue(*childNode, m_patBurstAddressWidth);
						}
					}
				}
			}
		}
	}
}
