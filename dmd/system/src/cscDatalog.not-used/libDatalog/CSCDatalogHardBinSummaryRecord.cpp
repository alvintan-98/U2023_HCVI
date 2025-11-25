#include "CSCDatalogHardBinSummaryRecord.h"

using namespace CSC::Datalog;

void *HardBinSummaryRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void HardBinSummaryRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}
