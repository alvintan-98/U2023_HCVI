#include "CSCDatalogSoftBinSummaryRecord.h"

using namespace CSC::Datalog;

void *SoftBinSummaryRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void SoftBinSummaryRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}
