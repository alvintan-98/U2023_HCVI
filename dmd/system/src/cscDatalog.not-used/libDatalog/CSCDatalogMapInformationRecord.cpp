#include "CSCDatalogMapInformationRecord.h"

using namespace CSC::Datalog;

void *MapInformationRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void MapInformationRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}
