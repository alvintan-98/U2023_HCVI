#include "CSCDatalogDeviceInformationRecord.h"

using namespace CSC::Datalog;

void *DeviceInformationRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void DeviceInformationRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}
