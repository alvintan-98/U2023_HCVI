#include "CSCDatalogFlushRecord.h"

using namespace CSC::Datalog;

void *FlushRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	return rootNode;
}

void FlushRecord::fromXML(void *rootNode)
{
}
