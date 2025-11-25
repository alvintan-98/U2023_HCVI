#include "CSCDatalogPrintRecord.h"

using namespace CSC::Datalog;

void *PrintRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	return rootNode;
}

void PrintRecord::fromXML(void *rootNode)
{
}
