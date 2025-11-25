#include "CSCDatalogSublotInformationRecord.h"

using namespace CSC::Datalog;

void *SublotInformationRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void SublotInformationRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}
