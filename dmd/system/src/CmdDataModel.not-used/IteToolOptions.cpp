#include <map>
#include "IteToolOptions.h"
#include "CSCCmdXMLUtils.h"
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"


using namespace cscCmdData;

// These are the options in the ~/.credence/ITE.properties file
void CSCIteToolOptions::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCIteToolOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(parent);

	DOMDocument *doc = parent->getOwnerDocument();

	XML::addNode(*doc, *parent, "ShowJobTreeJobEdit",
	  m_options[ShowJobTreeJobEdit]);
	XML::addNode(*doc, *parent, "ShowJobTreeJobLoad",
	  m_options[ShowJobTreeJobLoad]);
	XML::addNode(*doc, *parent, "UseJobTestSetups", m_options[UseJobSetups]);
	XML::addNode(*doc, *parent, "DidDoScripts", m_options[DidDoScripts]);
	XML::addNode(*doc, *parent, "InitialDirectory", m_initialDir);
	XML::addNode(*doc, *parent, "SashPosition", m_sashPosition);
	XML::addNode(*doc, *parent, "TestSashProportion", m_testSashProportion);

	DOMElement *node = doc->createElement(X("Frame"));
	XML::addNode(*doc, *node, "X", m_frameX);
	XML::addNode(*doc, *node, "Y", m_frameY);
	XML::addNode(*doc, *node, "Width", m_frameWidth);
	XML::addNode(*doc, *node, "Height", m_frameHeight);
	parent->appendChild(node);

	node = doc->createElement(X("Editors"));
	XML::addNode(*doc, *node, "Prog", m_progEditor);
	XML::addNode(*doc, *node, "Include", m_includeEditor);
	XML::addNode(*doc, *node, "Stil", m_stilEditor);
	parent->appendChild(node);

	node = doc->createElement(X("JobPaths"));
	for (std::vector<std::string>::const_iterator pos = m_JobPaths.begin(); pos != m_JobPaths.end(); ++pos)
	{
		XML::addNode(*doc, *node, "Path", *pos);
	}
	parent->appendChild(node);

}

// These are the options in the ~/.credence/ITE.properties file
void CSCIteToolOptions::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCIteToolOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);

	DOMNodeList *nodeList = parent->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *node = nodeList->item(i);
		if (node->getNodeType() == DOMNode::ELEMENT_NODE) {
			std::string tag(Str(node->getNodeName()));
			if (tag == "ShowJobTreeJobEdit") {
				bool flag;
				XML::getNodeValue(*node, flag);
				m_options[ShowJobTreeJobEdit] = flag;
			} else if (tag == "ShowJobTreeJobLoad") {
				bool flag;
				XML::getNodeValue(*node, flag);
				m_options[ShowJobTreeJobLoad] = flag;
			} else if (tag == "UseJobTestSetups") {
				bool flag;
				XML::getNodeValue(*node, flag);
				m_options[UseJobSetups] = flag;
			} else if (tag == "DidDoScripts") {
				bool flag;
				XML::getNodeValue(*node, flag);
				m_options[DidDoScripts] = flag;
			} else if (tag == "InitialDirectory") {
				XML::getNodeValue(*node, m_initialDir);
			} else if (tag == "SashPosition") {
				XML::getNodeValue(*node, m_sashPosition);
			} else if (tag == "TestSashProportion") {
				XML::getNodeValue(*node, m_testSashProportion);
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
			} else if (tag == "Editors") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t j = 0; j < childNodeList->getLength(); ++j) {
					DOMNode *childNode = childNodeList->item(j);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Prog") {
							XML::getNodeValue(*childNode, m_progEditor);
						} else if (childTag == "Include") {
							XML::getNodeValue(*childNode, m_includeEditor);
						} else if (childTag == "Stil") {
							XML::getNodeValue(*childNode, m_stilEditor);
						}
					}
				}
			} else if (tag == "JobPaths"){
				clearJobPaths();
				std::string strPath;
				DOMNodeList *childNodeList = node->getChildNodes();

				for (XMLSize_t j = 0; j < childNodeList->getLength(); ++j) {
					DOMNode *childNode = childNodeList->item(j);

					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Path") {
							XML::getNodeValue(*childNode, strPath);
							addJobPath(strPath);
						}
					}
				}
			}
		}
	}
}

// For the Job Specific Options in the <job dir>/.credence/<username>.properties file
void CSCIteJobOptions::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCIteJobOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(parent);

	DOMDocument *doc = parent->getOwnerDocument();

	for (std::map<std::string, CSCJobTestSetup*>::const_iterator pos =
	       m_jobTestSetup.begin(); pos != m_jobTestSetup.end(); ++pos) {
		DOMElement *node = doc->createElement(X("Job"));
		node->setAttribute(X("Name"), X(pos->first.c_str()));
		CSCJobTestSetup* setup = pos->second;

		std::vector<std::string> testName;
		std::vector<std::string>::iterator nameIter;
		std::vector<unsigned int> testNumber;
		std::vector<unsigned int>::iterator numIter;
		std::map<unsigned int, unsigned int> testRange;
		std::map<unsigned int, unsigned int>::iterator rangeIter;
		std::vector<std::string> api;
		std::vector<std::string>::iterator apiIter;

		// save stil options
		CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
		CSCStilInfo* stilInfo = setup->getSaveStilSettings();
		if (stilInfo){
			std::string saveStilName = nodeFactory->getObjName(stilInfo->getObjType());
			DOMDocument *tmpdoc = node->getOwnerDocument();
			DOMElement *elem = tmpdoc->createElement(X(saveStilName.c_str()));
			stilInfo->marshal(elem);
			node->appendChild(elem);
		}

		// Pause Options
		XML::addNode(*doc, *node, "PauseMode", setup->getPauseMode());
		testName = setup->getPauseTestName();
		for (nameIter = testName.begin(); 
		     nameIter != testName.end(); ++nameIter) {
			XML::addNode(*doc, *node, "PauseTestName", *nameIter);
		}
		testNumber = setup->getPauseTestNumber();
		for (numIter = testNumber.begin(); 
		     numIter != testNumber.end(); ++numIter) {
			XML::addNode(*doc, *node, "PauseTestNumber", *numIter);
		}
		const std::vector<std::string>&pauseObjects = setup->
		  getPauseTestObjects();
		for (std::vector<std::string>::const_iterator pos =
		  pauseObjects.begin(); pos != pauseObjects .end(); ++pos) {
			XML::addNode(*doc, *node, "PauseTestObject", *pos);
		}
		const std::vector<std::string>&pauseFlowNodes = setup->
		  getPauseFlowNodes();
		for (std::vector<std::string>::const_iterator pos =
		  pauseFlowNodes.begin(); pos != pauseFlowNodes .end(); ++pos) {
			XML::addNode(*doc, *node, "PauseFlowNode", *pos);
		}
		api = setup->getPauseAPI();
		for (apiIter = api.begin(); apiIter != api.end(); ++apiIter) {
		  // Replace -> with .
		  std::string str = *apiIter;
		  size_t idx;
		  while((idx = str.find("->")) != std::string::npos) {
		    str.replace(idx, 2, ".");
		  }
		  XML::addNode(*doc, *node, "PauseAPI", str);
		}

		// Global Datalog Options
		XML::addNode(*doc, *node, "DatalogCount", setup->getDatalogCount());
		XML::addNode(*doc, *node, "DatalogSource",
		  static_cast<unsigned int>(setup->getDatalogSource()));
		XML::addNode(*doc, *node, "DatalogQueue", setup->getDatalogQueue());
		XML::addNode(*doc, *node, "DatalogCaptureTests", setup->getDatalogCaptureTests());
		XML::addNode(*doc, *node, "DatalogExpandMode", setup->getDatalogExpandMode());
		
		// RealTime Datalog Options
		XML::addNode(*doc, *node, "RealTimeDatalogMode", setup->getRealTimeDatalogMode());
		testName = setup->getRealTimeDatalogTestName();
		for (nameIter = testName.begin(); 
		     nameIter != testName.end(); ++nameIter) {
			XML::addNode(*doc, *node, "RealTimeDatalogTestName", *nameIter);
		}
		testRange = setup->getRealTimeDatalogTestNumber();
		for (rangeIter = testRange.begin(); 
		     rangeIter != testRange.end(); ++rangeIter) {
			char range[64];
			sprintf(range,"%d-%d", (*rangeIter).first, (*rangeIter).second);
			std::string str = range;
		  	XML::addNode(*doc, *node, "RealTimeDatalogTestNumber", str);
		}

		// STDF Datalog Options
		XML::addNode(*doc, *node, "STDFDatalogMode", setup->getSTDFDatalogMode());
		testName = setup->getSTDFDatalogTestName();
		for (nameIter = testName.begin(); 
		     nameIter != testName.end(); ++nameIter) {
			XML::addNode(*doc, *node, "STDFDatalogTestName", *nameIter);
		}
		testRange = setup->getSTDFDatalogTestNumber();
		for (rangeIter = testRange.begin(); 
		     rangeIter != testRange.end(); ++rangeIter) {
			char range[64];
			sprintf(range,"%d-%d", (*rangeIter).first, (*rangeIter).second);
			std::string str = range;
		  	XML::addNode(*doc, *node, "STDFDatalogTestNumber", str);
		}

		// Override Options
		XML::addNode(*doc, *node, "OverrideMode", setup->getOverrideMode());
		testName = setup->getOverrideTestName();
		for (nameIter = testName.begin(); 
		     nameIter != testName.end(); ++nameIter) {
			XML::addNode(*doc, *node, "OverrideTestName", *nameIter);
		}
		testNumber = setup->getOverrideTestNumber();
		for (numIter = testNumber.begin(); 
		     numIter != testNumber.end(); ++numIter) {
			XML::addNode(*doc, *node, "OverrideTestNumber", *numIter);
		}

		// Profile Options
		XML::addNode(*doc, *node, "ProfileMode", setup->getProfileMode());
		XML::addNode(*doc, *node, "ProfileQueue", setup->getProfileQueue());

		// Site Options
		std::vector<unsigned int> disabledSite = setup->getDisabledSite();
		for (numIter = disabledSite.begin(); 
		     numIter != disabledSite.end(); ++numIter) {
			XML::addNode(*doc, *node, "DisabledSite", *numIter);
		}


		parent->appendChild(node);
	}
}

void CSCIteJobOptions::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCIteJobOptions::marshal - Null pointer");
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
				CSCJobTestSetup *setup;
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
				  setup = new CSCJobTestSetup(jobName);
				  m_jobTestSetup.insert(std::make_pair(jobName, setup));
				}

				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t j = 0; j < childNodeList->getLength(); ++j) {
					DOMNode *childNode = childNodeList->item(j);

					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));

						// save stil options
						CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
						char *name = XMLString::transcode(((DOMElement *)childNode)->getTagName());
						CSCCmdResult *param = nodeFactory->getObject(name);
						if (param) {
							param->unmarshal((DOMElement *)childNode);
							if (dynamic_cast<CSCStilInfo*>(param) != 0) {
								setup->setSaveStilSettings(dynamic_cast<CSCStilInfo*>(param));
							}
						} 

						if (childTag == "PauseMode") {
						  unsigned int pauseMode;
						  XML::getNodeValue(*childNode, pauseMode);
						  setup->setPauseMode(pauseMode);
						} else if (childTag == "PauseTestName") {
						  std::string pauseTestName;
						  XML::getNodeValue(*childNode, pauseTestName);
						  setup->addPauseTestName(pauseTestName);
						} else if (childTag == "PauseTestNumber") {
						  unsigned int pauseTestNumber;
						  XML::getNodeValue(*childNode, pauseTestNumber);
						  setup->addPauseTestNumber(pauseTestNumber);
						} else if (childTag == "PauseTestObject") {
						  std::string pauseTestObject;
						  XML::getNodeValue(*childNode, pauseTestObject);
						  setup->addPauseTestObject(pauseTestObject);
						} else if (childTag == "PauseFlowNode") {
						  std::string pauseFlowNode;
						  XML::getNodeValue(*childNode, pauseFlowNode);
						  setup->addPauseFlowNode(pauseFlowNode);
						} else if (childTag == "PauseAPI") {
						  std::string pauseAPI;
						  XML::getNodeValue(*childNode, pauseAPI);
						  size_t idx;
						  while((idx = pauseAPI.find(".")) != std::string::npos) {
						    pauseAPI.replace(idx, 1, "->");
						  }						  
						  setup->addPauseAPI(pauseAPI);
						} else if (childTag == "DatalogCount") {
						  unsigned int datalogCount;
						  XML::getNodeValue(*childNode, datalogCount);
						  setup->setDatalogCount(datalogCount);
						} else if (childTag == "DatalogSource") {
						  unsigned int datalogSource;
						  XML::getNodeValue(*childNode, datalogSource);
						  setup->setDatalogSource(
						    static_cast<CSC::DMD::CSCCaptureSource>(
						    datalogSource));
						} else if (childTag == "DatalogQueue") {
						  bool datalogQueue;
						  XML::getNodeValue(*childNode, datalogQueue);
						  setup->setDatalogQueue(datalogQueue);
						} else if (childTag == "DatalogCaptureTests") {
						  bool datalogCaptureTests;
						  XML::getNodeValue(*childNode, datalogCaptureTests);
						  setup->setDatalogCaptureTests(datalogCaptureTests);
						} else if (childTag == "DatalogExpandMode") {
						  bool datalogExpandMode;
						  XML::getNodeValue(*childNode, datalogExpandMode);
						  setup->setDatalogExpandMode(datalogExpandMode);
						} else if (childTag == "RealTimeDatalogMode") {
						  unsigned int datalogMode;
						  XML::getNodeValue(*childNode, datalogMode);
						  setup->setRealTimeDatalogMode(datalogMode);
						} else if (childTag == "RealTimeDatalogTestName") {
						  std::string datalogTestName;
						  XML::getNodeValue(*childNode, datalogTestName);
						  setup->addRealTimeDatalogTestName(datalogTestName);
						} else if (childTag == "RealTimeDatalogTestNumber") {
						  std::string datalogTestNumberRange;
						  XML::getNodeValue(*childNode, datalogTestNumberRange);
						  size_t idx = datalogTestNumberRange.find("-");
						  unsigned int start, end;
						  start = atol(datalogTestNumberRange.substr(0,idx).c_str());
						  end = atol(datalogTestNumberRange.substr(idx+1).c_str());
						  setup->addRealTimeDatalogTestNumber(start, end);
						} else if (childTag == "STDFDatalogMode") {
						  unsigned int datalogMode;
						  XML::getNodeValue(*childNode, datalogMode);
						  setup->setSTDFDatalogMode(datalogMode);
						} else if (childTag == "STDFDatalogTestName") {
						  std::string datalogTestName;
						  XML::getNodeValue(*childNode, datalogTestName);
						  setup->addSTDFDatalogTestName(datalogTestName);
						} else if (childTag == "STDFDatalogTestNumber") {
						  std::string datalogTestNumberRange;
						  XML::getNodeValue(*childNode, datalogTestNumberRange);
						  size_t idx = datalogTestNumberRange.find("-");
						  unsigned int start, end;
						  start = atol(datalogTestNumberRange.substr(0,idx).c_str());
						  end = atol(datalogTestNumberRange.substr(idx+1).c_str());
						  setup->addSTDFDatalogTestNumber(start, end);
						} else if (childTag == "OverrideMode") {
						  unsigned int overrideMode;
						  XML::getNodeValue(*childNode, overrideMode);
						  setup->setOverrideMode(overrideMode);
						} else if (childTag == "OverrideTestName") {
						  std::string overrideTestName;
						  XML::getNodeValue(*childNode, overrideTestName);
						  setup->addOverrideTestName(overrideTestName);
						} else if (childTag == "OverrideTestNumber") {
						  unsigned int overrideTestNumber;
						  XML::getNodeValue(*childNode, overrideTestNumber);
						  setup->addOverrideTestNumber(overrideTestNumber);
						} else if (childTag == "ProfileMode") {
						  unsigned int profileMode;
						  XML::getNodeValue(*childNode, profileMode);
						  setup->setProfileMode(profileMode);
						} else if (childTag == "ProfileQueue") {
						  bool profileQueue;
						  XML::getNodeValue(*childNode, profileQueue);
						  setup->setProfileQueue(profileQueue);
						} else if (childTag == "DisabledSite") {
						  unsigned int disabledSite;
						  XML::getNodeValue(*childNode, disabledSite);
						  setup->addDisabledSite(disabledSite);
						}
					}
				}
			}
		}
	}
}


