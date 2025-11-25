/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CPIxJTag.h" // Assure can compile standalone.
#include "instrument_generic/jtag/JTagMaster.h"

#include "registers/PHX_XADAPTER.h"

using namespace LTXC;
using Phoenix::CPIxJTag;

using namespace PHX_XADAPTER::SEG1; // For register XMISC define

namespace {
	int validatePort(int id) {
		if ((id & ~0x79) == 0)
			return (id & 1) +1;

		std::stringstream detail;
		detail<<"RequestedId: 0x"<<std::hex<<id<<std::dec;
		COSMOS_THROW(Cosmos::RuntimeError, "CPIxJTag Illegal portId", detail.str());
	}

	Phoenix::CPIxJTag &parentRef(Core::JTagPort &par, int id) {
		CPIxJTag *cp(dynamic_cast<CPIxJTag*>(&par));
		if ((cp != 0) && (cp->id() == validatePort(id)))
			return *cp;

		COSMOS_THROW(Cosmos::RuntimeError, "CPIxJTag Illegal parent", 
					 (par.master().getName()+"."+par.name()));
	}
}

//-----------------------------------------------------------------------------
CPIxJTag::CPIxJTag(Core::JTagMaster &jm, int id, const std::string &name, Core::RegisterBus &bus):
	CpiJTagPort(jm, validatePort(id), name, bus), 
	_xmiscCtl(((id & 0x70) << (CPIX::XMISC_JTAGSEL_OFFSET-4)) | CPIX::XMISC_JTAGSEL_WE |
			  ((id & 0x08) << (CPIX::XMISC_JTAGEN_OFFSET-3))  | CPIX::XMISC_JTAGEN_WE)
{
}

CPIxJTag::CPIxJTag(Core::JTagPort &p, int id, const std::string &name):
	CpiJTagPort(p.master(), validatePort(id), name, parentRef(p,id)._regBus), 
	_xmiscCtl(((id & 0x70) << (CPIX::XMISC_JTAGSEL_OFFSET-4)) | CPIX::XMISC_JTAGSEL_WE |
			  ((id & 0x08) << (CPIX::XMISC_JTAGEN_OFFSET-3))  | CPIX::XMISC_JTAGEN_WE)
{
}

CPIxJTag::~CPIxJTag()
{
}

//-----------------------------------------------------------------------------
bool CPIxJTag::isCompatible(Core::JTagPort *other) const
{
	if (!CpiJTagPort::isCompatible(other)) return false;
	CPIxJTag *rhs(dynamic_cast<CPIxJTag*>(other));
	return 	(rhs != 0) && (_xmiscCtl == rhs->_xmiscCtl);
}

//-----------------------------------------------------------------------------
int CPIxJTag::init(Core::HWContext &hwc)
{
	int mySpeed(CpiJTagPort::init(hwc)); // This sets up registerBus in HWC.
	hwc.getRegister().write(CPIX::XMISC, _xmiscCtl);
	return mySpeed;
}

bool CPIxJTag::init(Core::HWContext &hwc, Core::JTagDeviceList &devList)
{
	bool mySpeed(Core::JTagPort::init(hwc, devList)); // This sets up registerBus in HWC.
	hwc.getRegister().write(CPIX::XMISC, _xmiscCtl);
	return mySpeed;
}

void CPIxJTag::disable(Core::HWContext &hwc)
{
	CpiJTagPort::disable(hwc); // This sets up registerBus in HWC.
	hwc.getRegister().write(CPIX::XMISC, CPIX::XMISC_JTAGSEL_WE | CPIX::XMISC_JTAGEN_WE);
}

//-----------------------------------------------------------------------------
