/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "JTagDevChain.h" // Assure can build standalone.
#include "testerbus/hwaccess/HWContext.h"
#include "JTagMaster.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include <iomanip>

using namespace LTXC;
using Core::JTagDevChain;

namespace {
	std::string itos(int v) {
		std::stringstream sstr;
		sstr<<v;
		return sstr.str();
	}
}

//-----------------------------------------------------------------------------
JTagDevChain::JTagDevChain(const Core::JTagChain &devList):
	_chain(devList)
{
	_validateList();
}

//-----------------------------------------------------------------------------
JTagDevChain::~JTagDevChain()
{
}

//-----------------------------------------------------------------------------
void JTagDevChain::_validateList()
{
	if (_chain.size() < 2)
		COSMOS_THROW(Cosmos::RuntimeError, "JTagDevChain:: Not valid for less than 2 devices.",
					 ("Size="+itos(_chain.size())));

	_name="Chain[";
	JTagDevice *pDev = 0;
	for(JTagChain::iterator itr(_chain.begin()); (itr != _chain.end()); ++itr) {
		if (pDev != 0) {
			if (&((*itr)->port()) != &(pDev->port())) 
				COSMOS_THROW(Cosmos::RuntimeError, "JTagDevChain:: Incompatible ports",
							 ((*itr)->port().name()+"!="+pDev->port().name()));

			if ((*itr)->getChainIndex() != (pDev->getChainIndex()+1))
				COSMOS_THROW(Cosmos::RuntimeError, "JTagDevChain:: Non sequential devices.",
							 ("Chain["+itos((*itr)->getChainIndex())+"]!=Chain["+itos(pDev->getChainIndex()+1)+"]"));

			_name+=",";
		}
		pDev = *itr;
		_name += pDev->getName();
	}
	_name += "]";

	_padHir = 0;
	_padHdr = 0;
	_padTir = 0;
	_padTdr = 0;
}

//-----------------------------------------------------------------------------
void JTagDevChain::updateInfo(Core::HWContext &cxt)
{
	for(JTagChain::iterator itr(_chain.begin()); (itr != _chain.end()); ++itr)
		(*itr)->updateInfo(cxt);
}

//-----------------------------------------------------------------------------
bool JTagDevChain::isValid() const
{
	for(JTagChain::const_iterator itr(_chain.begin()); (itr != _chain.end()); ++itr) 
		if (!(*itr)->isValid()) return false;
	return true;
}

//-----------------------------------------------------------------------------
bool JTagDevChain::isProgrammed() const
{
	for(JTagChain::const_iterator itr(_chain.begin()); (itr != _chain.end()); ++itr)
		if (!(*itr)->isProgrammed()) return false;
	return true;
}

//-----------------------------------------------------------------------------
bool JTagDevChain::isCompatible(const JTagDevBase *other) const
{
	const JTagDevChain *rhs = dynamic_cast<const JTagDevChain *>(other);
	if (this == rhs) return true;
	unsigned int num = _chain.size();
	if (!rhs || (num != rhs->getNumDev())) return false;
	for(unsigned int i(0); (i < num); ++i)
		if (!_chain[i]->isCompatible(rhs->_chain[i])) return false;
	return true;
}

//-----------------------------------------------------------------------------
bool JTagDevChain::isDangling() const
{
	for(JTagChain::const_iterator itr(_chain.begin()); (itr != _chain.end()); ++itr)
		if ((*itr)->isDangling()) return true;
	return false;
}

//-----------------------------------------------------------------------------
unsigned int JTagDevChain::iStatus() const
{
	unsigned int stat = 0;
	for(JTagChain::const_iterator itr(_chain.begin()); (itr != _chain.end()); ++itr) {
		stat <<= (*itr)->getInstLen();
		stat  |= (*itr)->iStatus();
	}
	stat >>= _padHir;
	return stat;
}

//-----------------------------------------------------------------------------
Core::JTagDevice *JTagDevChain::getDevN(unsigned int idx)
{
	if (idx < _chain.size()) return _chain[idx];
	COSMOS_THROW(Cosmos::RuntimeError, "JTagDevChain:: illegalIndex",
				 ("Index:"+itos(idx)+" >= "+itos(_chain.size())));
}

//-----------------------------------------------------------------------------
unsigned int JTagDevChain::getInstLen() const 
{ 
	unsigned int iLen = 0;		// Must compute at runtime, since devIlen is not valid at init time.
	for(JTagChain::const_iterator itr(_chain.begin()); (itr != _chain.end()); ++itr)
		iLen += (*itr)->getInstLen();
	return (iLen - _padHir - _padTir);
}

//-----------------------------------------------------------------------------
unsigned int JTagDevChain::getPadHir() const
{ 
	return _chain[_chain.size()-1]->getPadHir() + _padHir;
}

//-----------------------------------------------------------------------------
unsigned int JTagDevChain::getPadHdr() const
{ 
	return _chain[_chain.size()-1]->getPadHdr() + _padHdr;
}

//-----------------------------------------------------------------------------
unsigned int JTagDevChain::getPadTir() const
{ 
	return _chain[0]->getPadTir() + _padTir;
}

//-----------------------------------------------------------------------------
unsigned int JTagDevChain::getPadTdr() const
{ 
	return _chain[0]->getPadTdr() + _padTdr;
}

//-----------------------------------------------------------------------------
void JTagDevChain::print(std::ostream &str) const
{
	if(Cosmos::OStreamFlags::isXml(str)) {
		str << "<DevChain name='"<<_name<<"'>";
		if (isDangling()) str << "<isHidden/>";
		else {
			str << std::hex 
				<< "<Id>0x"<<devId()<<"</Id>"
				<< "<UserCode>0x"<<userCode()<<"</UserCode>"
				<< "<Status>0x"<<iStatus()<<"</Status>"
				<< std::dec;
		}
		str << "</DevChain>";
	}
	else {
		str << _name;
		if (isDangling()) str << ", **** is hidden ****";
		else {
			str << std::hex << std::setfill('0')
				<< ", DevID:0x"    << std::setw(8) << devId()
				<< ", UserCode:0x" << std::setw(8) << userCode()
				<< ", Status:0x"   << std::setw((getInstLen()+3)/2) << iStatus()
				<< std::setfill(' ') << std::dec;
		}
	}
}

//-----------------------------------------------------------------------------
