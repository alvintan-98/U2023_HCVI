/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "testerbus/hwaccess/HWContext.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "JTagMaster.h"

using namespace LTXC;
using Core::JTagPort;

//-----------------------------------------------------------------------------
namespace {
	unsigned int stateMove[Core::JTagAccess::MaxState][Core::JTagAccess::MaxState] = { 
		{ 0x5ffff, 0x100ff, //  From Test-Logic-Reset.
		  0x202ff, 0x302ff, 0x402ff, 0x40aff, 0x50aff, 0x62aff, 0x51aff, 
		  0x306ff, 0x406ff, 0x506ff, 0x516ff, 0x616ff, 0x756ff, 0x636ff }, 

		{ 0x307ff, 0x100ff, //  From Run-Test/Idle
		  0x101ff, 0x201ff, 0x301ff, 0x305ff, 0x405ff, 0x515ff, 0x40dff, 
		  0x203ff, 0x303ff, 0x403ff, 0x40bff, 0x50bff, 0x62bff, 0x51bff }, 

		{ 0x203ff, 0x303ff, //  From DRSelect
		  0x40eff, 0x100ff, 0x200ff, 0x202ff, 0x302ff, 0x40aff, 0x306ff, 
		  0x101ff, 0x201ff, 0x301ff, 0x305ff, 0x405ff, 0x515ff, 0x40dff }, 

		{ 0x51fff, 0x303ff, //  From DRCapture
		  0x307ff, 0x407ff, 0x100ff, 0x101ff, 0x201ff, 0x305ff, 0x203ff, 
		  0x40fff, 0x50fff, 0x60fff, 0x62fff, 0x72fff, 0x8afff, 0x76fff }, 

		{ 0x51fff, 0x303ff, //  From DRShift
		  0x307ff, 0x407ff, 0x100ff, 0x101ff, 0x201ff, 0x305ff, 0x203ff, 
		  0x40fff, 0x50fff, 0x60fff, 0x62fff, 0x72fff, 0x8afff, 0x76fff }, 

		{ 0x40fff, 0x201ff, //  From DRExit1
		  0x203ff, 0x303ff, 0x403ff, 0x40bff, 0x100ff, 0x202ff, 0x101ff, 
		  0x307ff, 0x407ff, 0x507ff, 0x517ff, 0x617ff, 0x757ff, 0x637ff }, 

		{ 0x51fff, 0x303ff, //  From DRPause
		  0x307ff, 0x407ff, 0x201ff, 0x517ff, 0x617ff, 0x101ff, 0x203ff, 
		  0x40fff, 0x50fff, 0x60fff, 0x62fff, 0x72fff, 0x8afff, 0x76fff }, 

		{ 0x40fff, 0x201ff, //  From DRExit2
		  0x203ff, 0x303ff, 0x100ff, 0x40bff, 0x50bff, 0x62bff, 0x101ff, 
		  0x307ff, 0x407ff, 0x507ff, 0x517ff, 0x617ff, 0x757ff, 0x637ff }, 

		{ 0x307ff, 0x100ff, //  From DRUpdate
		  0x101ff, 0x201ff, 0x301ff, 0x305ff, 0x405ff, 0x515ff, 0x635ff, 
		  0x203ff, 0x303ff, 0x403ff, 0x40bff, 0x50bff, 0x62bff, 0x51bff }, 

		{ 0x101ff, 0x201ff, //  From IRSelect
		  0x305ff, 0x405ff, 0x505ff, 0x515ff, 0x615ff, 0x755ff, 0x635ff, 
		  0x40dff, 0x100ff, 0x200ff, 0x202ff, 0x302ff, 0x40aff, 0x306ff }, 

		{ 0x51fff, 0x303ff, //  From IRCapture
		  0x307ff, 0x407ff, 0x507ff, 0x517ff, 0x617ff, 0x757ff, 0x637ff, 
		  0x40fff, 0x50fff, 0x100ff, 0x101ff, 0x201ff, 0x305ff, 0x203ff }, 

		{ 0x51fff, 0x303ff, //  From IRShift
		  0x307ff, 0x407ff, 0x507ff, 0x517ff, 0x617ff, 0x757ff, 0x637ff, 
		  0x40fff, 0x50fff, 0x100ff, 0x101ff, 0x201ff, 0x305ff, 0x203ff }, 

		{ 0x40fff, 0x201ff, //  From IRExit1
		  0x203ff, 0x303ff, 0x403ff, 0x40bff, 0x50bff, 0x62bff, 0x51bff, 
		  0x307ff, 0x407ff, 0x507ff, 0x517ff, 0x100ff, 0x202ff, 0x101ff }, 

		{ 0x51fff, 0x303ff, //  From IRPause
		  0x307ff, 0x407ff, 0x507ff, 0x517ff, 0x617ff, 0x757ff, 0x637ff, 
		  0x40fff, 0x50fff, 0x60fff, 0x62fff, 0x72fff, 0x101ff, 0x203ff }, 

		{ 0x40fff, 0x201ff, //  From IRExit2
		  0x203ff, 0x303ff, 0x403ff, 0x40bff, 0x50bff, 0x62bff, 0x51bff, 
		  0x307ff, 0x407ff, 0x100ff, 0x517ff, 0x617ff, 0x757ff, 0x101ff }, 

		{ 0x307ff, 0x100ff, //  From IRUpdate
		  0x101ff, 0x201ff, 0x301ff, 0x305ff, 0x405ff, 0x515ff, 0x40dff, 
		  0x203ff, 0x303ff, 0x403ff, 0x40bff, 0x50bff, 0x62bff, 0x51bff }
	};
}

//-----------------------------------------------------------------------------
JTagPort::JTagPort(Core::JTagMaster &jTagMaster, int i, const std::string &nm)
	: _name(nm), _id(i), _myMaster(jTagMaster)
{
}

//-----------------------------------------------------------------------------
JTagPort::~JTagPort()
{
}

//-----------------------------------------------------------------------------
Cosmos::Mutex &JTagPort::getMutex() 
{
	return _myMaster.getMutex(); 
}

//-----------------------------------------------------------------------------
void JTagPort::registerPort()
{
	_myMaster.registerPort(this);
}

//-----------------------------------------------------------------------------
void JTagPort::registerDevice(Core::JTagDevice *device)
{
	_myMaster.registerDevice(device);
}

//-----------------------------------------------------------------------------
bool JTagPort::isValid()
{
	return _myMaster.isValid(this); 
}

bool JTagPort::init(HWContext &hwc, JTagDeviceList &dlist)
{
	if (dlist.size() <= 1) return init(hwc);

	COSMOS_THROW(Cosmos::RuntimeError, "JTagPort parallel loading not supported.", 
				 ("Port:"+name()+" devices("+dlist[0]->getName()+","+dlist[1]->getName()+")"));
}

//-----------------------------------------------------------------------------
bool JTagPort::state(Core::HWContext &cxt, Core::JTagAccess::State from, Core::JTagAccess::State to)
{
	if ((from < JTagAccess::Reset) || (from >= JTagAccess::MaxState) ||
	    (to   < JTagAccess::Reset) || (to   >= JTagAccess::MaxState)) return false;
	write(cxt, stateMove[from][to]);
	return true;
}

//-----------------------------------------------------------------------------
void JTagPort::scan(Core::HWContext &cxt, int hBits, int tBits, int nBits, 
					const unsigned char *wData, unsigned char *rData)
{
	int i;						// Put following devices in Bypass mode. 
	for(i = hBits; (i > 8); i -=8) write(cxt, 0x800ff);
	if (i > 0) write(cxt, ((i << 16) | 0x00ff));

	int wval =0;
	for(i = (nBits-1)/8; ((i > 0) && (nBits > 8)); i--, nBits -= 8) {
		if (wData) wval = *wData++;
		write (cxt, (0x80000 | wval));
		if (rData) *rData++ = read(cxt, 8);
	}
	if (wData) wval = *wData;
	if (nBits > 0) write (cxt, ((nBits << 16) | wval | ((tBits <= 0) ? (1 << (nBits+7)) : 0)));
	if (rData) *rData = read(cxt, nBits);

	if (tBits > 0) {			// Put preceding devices in Bypass mode.
		for (i = tBits; (i > 8); i -=8) write(cxt, 0x800ff);
		if (i > 0) write(cxt, ((i << 16) | (1 << (i+7)) | 0x00ff));
	}
}

// We only get here if the subclass doesn't implement a block write. Just default it to byte at a time
void JTagPort::blockWrite(Core::HWContext &_hwcontext, const Cosmos::ConstArrayOfInt& wrBuf)
{
  for (int i = 0;i < wrBuf.size();i++)
    write(_hwcontext, wrBuf[i], true);
}

//-----------------------------------------------------------------------------
namespace LTXC { namespace Core {
	std::ostream &operator<<(std::ostream &str, const JTagPort &rhs) 
	{
		if(Cosmos::OStreamFlags::isXml(str))
			str << "<Port name='"<<rhs._name<<"'/>";
		else 
			str << rhs._name;
		return str;
	}
}}
//-----------------------------------------------------------------------------
