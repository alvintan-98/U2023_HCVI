/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "testerbus/hwaccess/HWContext.h"
#include "JTagMaster.h"
#include <iomanip>
#include <sstream>

using namespace LTXC;
using Core::JTagAccess;

namespace {
	Core::JTagPort &getPort(Core::JTagDeviceList &devList) {
		if (devList.begin() == devList.end())
			COSMOS_THROW(Cosmos::RuntimeError, "JTagAccess::No JTag Devices listed for access", "");
		return devList[0]->port();	
	}

	const char* _stateNames[] = { "Reset", "Idle", 
								  "DRSelect", "DRCapture", "DRShift", "DRExit1", "DRPause", "DRExit2", "DRUpdate", 
								  "IRSelect", "IRCapture", "IRShift", "IRExit1", "IRPause", "IRExit2", "IRUpdate" };

	const Cosmos::ConstArrayOfInt _nullBurst;
}

//----------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------
JTagAccess::JTagAccess(Core::HWContext &hwc, Core::JTagDeviceList &devList):
	_hwcontext(hwc), _devList(devList), _port(getPort(devList)),
	_master(_port.master()), _accessLock(_master.getMutex()),
	_clksPerMicroSec(0), _currState(Reset), _currInstr(0), _instrSize(0)
{
	JTagDevBase *firstDev = devList[0];
	for(JTagDeviceList::iterator itr(devList.begin()+1); itr != devList.end(); ++itr)
		if (!(*itr)->isCompatible(firstDev))
			COSMOS_THROW(Cosmos::RuntimeError, "JTagAccess:: Incompatible device list for JTag Access", 
						 ("Devices: "+firstDev->getName()+" not compatible with "+(*itr)->getName()));

	for(JTagDeviceList::iterator itr(devList.begin()+1); itr != devList.end(); ++itr)
		if (!(*itr)->isValid()) {
			if ((*itr)->isDangling()) {
				_hwcontext.getCOut() << "Warning:: Loading "<<(*itr)->master().getName()<<":"
									 << (*itr)->getName() << " blindly, device status not visible."<<std::endl;
			}
			else
				COSMOS_THROW(Cosmos::RuntimeError, 
							 "JTagAccess:: JTAG device chain not valid", 
							 ("Device:"+(*itr)->getName()));
		}

	_clksPerMicroSec = _port.init(_hwcontext, devList);
	_port.state(_hwcontext, Reset, Reset);
	_currState = Reset;

	for(JTagDeviceList::iterator itr(devList.begin()); itr != devList.end(); ++itr)
		_dataTbl.insert(DataTbl::value_type (*itr, ReadData()));
}

//-----------------------------------------------------------------------------
JTagAccess::~JTagAccess()
{
	std::string errStr;
	if (_port.hasError(_hwcontext, &errStr))
		_hwcontext.getCOut() << "Warning::JTagAccess Hw errors detected on port: "
							 <<_port.name()<<", errors= "<<errStr<<std::endl;

	_port.disable(_hwcontext);
}

const char* JTagAccess::getStateName(JTagAccess::State st) {
	int idx(st);
	if ((idx >= 0) && (idx < MaxState)) return _stateNames[idx];
	return "**ILLEGAL**";
}

//-----------------------------------------------------------------------------
void JTagAccess::initRdStatus()
{
	for(DataTbl::iterator itr(_dataTbl.begin()); itr != _dataTbl.end(); ++itr)
		itr->second.clearLog();
}

//-----------------------------------------------------------------------------
bool JTagAccess::getDevRdStatus(Core::JTagDevBase &dev, bool clear)
{
	DataTbl::iterator itr(_dataTbl.find(&dev));
	if (itr == _dataTbl.end()) 
		COSMOS_THROW(Cosmos::RuntimeError, "JTagAccess:: Device data not available for given device",
					 ("Device:"+dev.getName()));

	bool failed = itr->second.hasFail();
	if (clear) itr->second.clear();
	return failed;
}

//-----------------------------------------------------------------------------
JTagAccess::DataString &JTagAccess::getDevRdData(Core::JTagDevBase &dev)
{
	DataTbl::iterator itr(_dataTbl.find(&dev));
	if (itr != _dataTbl.end()) return itr->second.getData();
	COSMOS_THROW(Cosmos::RuntimeError,  "JTagAccess:: Device data not available for given device",
				 ("Device:"+dev.getName()));
}

//------------------------------------------------------------------------------------
bool JTagAccess::logDevRdError(std::ostream &ostr, Core::JTagDevBase &dev, std::string offs) const
{
	DataTbl::const_iterator itr(_dataTbl.find(&dev));
	if (itr == _dataTbl.end()) 
		COSMOS_THROW(Cosmos::RuntimeError, "JTagAccess:: Device data not available for given device",
					 ("Device:"+dev.getName()));

	return itr->second.logRdDataErr(ostr, dev, _instrSize, offs);
}

//------------------------------------------------------------------------------------
bool JTagAccess::logDevRdErrors(std::ostream &ostr, std::string offs) const
{
	bool failed = false;
	for(DataTbl::const_iterator itr(_dataTbl.begin()); itr != _dataTbl.end(); ++itr) 
		failed |= itr->second.logRdDataErr(ostr, *itr->first, _instrSize, offs);
	return failed;
}

//------------------------------------------------------------------------------------
void JTagAccess::logScanData(std::ostream &ostr, const JTagAccess::JTagData &data, 
							 const std::string &rname, std::string offs)
{
	const int lsize = 64; // Dump linesize in Bytes.
	int nBytes = (data.numBits()+7)/8;
	
	// CreateNames once only.
	offs = "  ";
	std::string fStr   = "**";
	std::string wrName = offs;
	for (size_t i = rname.length(); (i < 20); i++, wrName += ' ');
	wrName += rname;
	wrName += " == ";
	std::string expName = offs + "            RdExpect == ";
	std::string mskName = offs + "              RdMask == ";
	for(DataTbl::iterator itr(_dataTbl.begin()); itr != _dataTbl.end(); ++itr)
		if (itr->second.getName().empty()) {
			std::string mName  = itr->first->master().getName()+":"+itr->first->getName();
			std::string &dName = itr->second.getName();
			for(size_t i = mName.length(); (i < 20); i++, dName += ' ');
			dName += mName;
			dName += " :: ";
		}

	ostr << std::hex << std::setfill('0');
	for(int i = nBytes-1; (i >= 0); i -= lsize) {
		if (data.hasWrData()) {
			ostr << wrName;
			for(int j = i, k = i-lsize; ((j > k) && (j >= 0)); --j) 
				ostr << std::setw(2) << (((int) data.wrData(j)) & 0xff);
			ostr << std::endl;
		}
		if (data.hasExpMask()) {
			ostr << mskName;
			for(int j = i, k = i-lsize; ((j > k) && (j >= 0)); --j) 
				ostr << std::setw(2) << (((int) data.expData(j).msk) & 0xff);
			ostr << std::endl;
		}
		if (data.hasRdExpect()) {
			ostr << expName;
			for(int j = i, k = i-lsize; ((j > k) && (j >= 0)); --j) 
				ostr << std::setw(2) << (((int) data.expData(j).val) & 0xff);
			ostr << std::endl;
		}
		for(DataTbl::iterator itr(_dataTbl.begin()); itr != _dataTbl.end(); ++itr) {
			const DataString &bData = itr->second.getData();
			if (bData.empty()) continue; // No data read.
			int bByte = itr->second.getBadByte();
			ostr << (((bByte >= 0) && (bByte <= i) && (bByte > (i-lsize))) ? fStr : offs) << itr->second.getName();
			for(int j = i, k = i-lsize; ((j > k) && (j >= 0)); --j) 
				ostr << std::setw(2) << (((int) bData[j]) & 0xff);
			ostr << std::endl;
		}
	}
	ostr << std::dec << std::setfill(' ') << std::endl;
}

//-----------------------------------------------------------------------------
void JTagAccess::setFrequency(double freq)
{
}

//-----------------------------------------------------------------------------
void JTagAccess::setPadding(JTagAccess::PadType pad, const JTagAccess::JTagData &data)
{
	for(JTagDeviceList::iterator itr(_devList.begin()); itr != _devList.end(); ++itr) {
		switch(pad) {
		case Hir: (*itr)->setPadHir(data.numBits()); break;
		case Hdr: (*itr)->setPadHdr(data.numBits()); break;
		case Tir: (*itr)->setPadTir(data.numBits()); break;
		case Tdr: (*itr)->setPadTdr(data.numBits()); break;
		default: break;
		}
	}
}

//-----------------------------------------------------------------------------
int JTagAccess::getPadBits(JTagAccess::PadType pad) const
{
	switch(pad) {
	case Hir: return _devList[0]->getPadHir();
	case Hdr: return _devList[0]->getPadHdr();
	case Tir: return _devList[0]->getPadTir();
	case Tdr: return _devList[0]->getPadTdr();
	default: return 0;
	}
}

//-----------------------------------------------------------------------------
void JTagAccess::gotoState(JTagAccess::State state)
{
	if (!_port.state(_hwcontext, _currState, state))
		COSMOS_THROW(Cosmos::RuntimeError, "JTagAccess:: Invalid goto state", "");

	_currState = state;
}

//-----------------------------------------------------------------------------
void JTagAccess::updateDeviceIStat()
{
	_port.state(_hwcontext, _currState, IRShift);
	_master.scanDevIStat(_hwcontext, _devList);
	int nPad = (_devList[0]->getPadHir() + // Assure all devices are put in Bypass mode.
				_devList[0]->getPadTir() +				   
				_devList[0]->getInstLen());
	for(; (nPad > 8); nPad -=8) _port.write(_hwcontext, 0x800ff, true);
	_port.write(_hwcontext, 0x880ff, true);
	_port.state(_hwcontext, IRExit1, Reset); // Assure left in reset state.
	_currState = Reset;
}

//-----------------------------------------------------------------------------
void JTagAccess::genClk(int numClks, ClkType ctype, int freq)
{
	unsigned int data = 0x00ff;

	int mhzClk((freq < 0) ? _port.setSpeed(_hwcontext, -1) // Full speed.
			   : _port.setSpeed(_hwcontext, freq/1000000));

	if (_currState == JTagAccess::Reset) data = 0xffff;
	else if ((_currState != JTagAccess::Idle) &&
			 (_currState != JTagAccess::DRPause) &&
			 (_currState != JTagAccess::IRPause))
		COSMOS_THROW(Cosmos::RuntimeError, "JTagAccess::Invalid state for Tclk clock generation", "");

	if (ctype == MicroSec) numClks *= mhzClk; // convert clkCount to span proper time.
	Cosmos::ArrayOfInt fillData(numClks/8);
	for (int i = (numClks/8)-1;i >= 0;i--)
		fillData[i] = 0x80000 | data;
	_port.blockWrite(_hwcontext, fillData);
	if (numClks % 8)
		_port.write(_hwcontext, (((numClks % 8) << 16) | data), true);
	_port.setSpeed(_hwcontext, -1);
}

//-----------------------------------------------------------------------------
unsigned int JTagAccess::accessInstReg(const JTagAccess::JTagData &data, bool chkOnly, unsigned int lnum)
{
	if ((data.endState() < Reset) || (data.endState() >= MaxState))
		COSMOS_THROW(Cosmos::RuntimeError, "JTagAccess:: Invalid end state for accessInstReg", "");

	unsigned int nBits = data.numBits();
	unsigned int nBytes = (nBits+7)/8;
	if (nBits != _devList[0]->getInstLen()) {
		std::ostringstream extraDetail;
		extraDetail << "Device " << _devList[0]->getName() << " expects " << _devList[0]->getInstLen() 
					<<" bits, FPGA file is attempting " << nBits << " bits.";
		COSMOS_THROW(Cosmos::RuntimeError, "JTagAccess:: Invalid instruction length for device", 
					 extraDetail.str());
	}

	for(DataTbl::iterator itr(_dataTbl.begin()); itr != _dataTbl.end(); ++itr) {
		if (!chkOnly) itr->second.getData().resize(nBytes);
		itr->second.clear();
	}

	_instrSize = data.numBits();
	_currInstr = 0;
	if (data.hasWrData())
		for(int i = nBytes; (--i >= 0); ) 
			_currInstr <<= 8, _currInstr |= data.wrData(i);

	unsigned int failBits = 0;
	_port.state(_hwcontext, _currState, IRShift);
	if ((!chkOnly || data.hasRdExpect()) && !_hwcontext.getRegister().isSimMode()) {
		_master.scanDevIStat(_hwcontext, _devList);
		unsigned int rExp = 0, rMsk = 0;
		if (data.hasRdExpect())
			for(int i = nBytes; (--i >= 0); ) {
				JTagData::Expect exp(data.expData(i));
				rExp <<= 8, rExp |= exp.val;
				if (data.hasExpMask()) rMsk <<= 8, rMsk |= exp.msk;
			}
		for(DataTbl::iterator itr(_dataTbl.begin()); itr != _dataTbl.end(); ++itr) 
			if (itr->first->isValid()) { // Only check status on visible devices.
				unsigned int rval = itr->first->iStatus();
				unsigned int diff = ((rval ^ rExp) & rMsk);
				failBits |= diff;
				if ((diff != 0) && (!itr->second.isFail())) {
					int i(0);
					for(; ((i < 32) && ((diff & 1) == 0)); diff >>= 1, i++);
					itr->second.setFail(lnum, 0, i);
				}
				if (!chkOnly) 
					for(int i(nBytes); (--i >= 0); rval >>= 8) 
						itr->second.getData() += ((unsigned char ) (rval & 0xff));
			}
	}
	int idx = 0;
	unsigned int nPad = _devList[0]->getPadHir(); // Put following devices in Bypass mode. 
	if (nPad%8) {
		_port.write(_hwcontext, ((nPad%8) << 16) | 0xff, true); // Align to 8 bit boundary
		nPad -= (nPad%8);
	}
	for (; (nPad > 0); nPad -=8) _port.write(_hwcontext, 0x800ff, true); // Do byte aligned clocks

	for(int i = (nBits-1)/8; ((i > 0) && (nBits > 8)); i--, nBits -= 8, idx++)
		_port.write(_hwcontext, (0x80000 | data.wrData(idx)), true);

	nPad = _devList[0]->getPadTir();
	_port.write (_hwcontext, ((nBits << 16) | data.wrData(idx) | ((nPad<=0)?(1<<(nBits+7)):0)), true);
	if (nPad > 0) {				// Put preceding devices in Bypass mode.
		for(; (nPad > 8); nPad -=8) _port.write(_hwcontext, 0x800ff, true);
		_port.write(_hwcontext, ((nPad << 16) | (1 << (nPad+7)) | 0x00ff), true);
	}
	_port.state (_hwcontext, IRExit1, data.endState());
	_currState = data.endState();

	int fCnt = 0;
	for (int i = 32; (failBits && (--i >= 0)); failBits >>= 1)
		if (failBits & 1) fCnt++;
	return (fCnt);
}

//------------------------------------------------------------
unsigned int JTagAccess::_checkRdData(int nBits, bool chkOnly, JTagData::Expect expDat, 
									  int bitCnt, unsigned int lnum)
{
	unsigned int failBits = 0;
	for(DataTbl::iterator itr(_dataTbl.begin()); itr != _dataTbl.end(); ++itr) 
		if (itr->first->isValid()) { // Only check status on visible devices.
			unsigned char rval = itr->first->port().read(_hwcontext, nBits);
			if (!chkOnly) itr->second.getData() += rval;
			unsigned char diff(expDat.diff(rval));
			failBits |= diff;
			if ((diff != 0) && (!itr->second.isFail())) {
				int i(0);
				for(; ((i < 8) && ((diff & 1) == 0)); diff >>= 1, i++);
				itr->second.setFail(lnum, _currInstr, (bitCnt + i));
			}
		}
	int fCnt = 0;
	for(int i(8); (failBits && (--i >= 0)); failBits >>= 1)
		if (failBits & 1) fCnt++;
	return (fCnt);
}

//------------------------------------------------------------
unsigned int JTagAccess::accessDataReg(const JTagAccess::JTagData &data, bool chkOnly, unsigned int lnum)
{
	if ((data.endState() < Reset) || (data.endState() >= MaxState))
		COSMOS_THROW(Cosmos::RuntimeError, "JTagAccess:: Invalid end state for accessDataReg", 
					 "");

	int nBits  = data.numBits();
	int nBytes = (nBits+7)/8;
	for(DataTbl::iterator itr(_dataTbl.begin()); itr != _dataTbl.end(); ++itr) {
		if (!chkOnly && data.hasRdExpect()) itr->second.getData().resize(nBytes);
		itr->second.clear();
	}

	_port.state(_hwcontext, _currState, DRShift);
	int nPad = _devList[0]->getPadHdr(); // Put following devices in Bypass mode. 
	if (nPad%8) {
		_port.write(_hwcontext, ((nPad%8) << 16) | 0xff, true); // Align to 8 bit boundary
		nPad -= (nPad%8);
	}
	for (; (nPad > 0); nPad -=8) _port.write(_hwcontext, 0x800ff, true);

	int idx = 0;      // Do fast write of what is possible.
	const Cosmos::ConstArrayOfInt &bImage(data.burstImage());
	if (!data.hasRdExpect() && (bImage.size() > 0) && !_hwcontext.isSimMode()) {
		_port.blockWrite(_hwcontext, bImage);
		idx    = bImage.size();
		nBits -= idx*8;
	}
	int failBits = 0; // Byte transfer the remaining full bytes.
	for(int i = (nBits-1)/8; ((i > 0) && (nBits > 8)); i--, nBits -= 8, idx++) {
		_port.write(_hwcontext, (0x80000 | data.wrData(idx)), true);
		if (data.hasRdExpect() && !_hwcontext.isSimMode())
			failBits += _checkRdData(8, chkOnly, data.expData(idx), (idx*8), lnum);
	}

	nPad = _devList[0]->getPadTdr();
	_port.write (_hwcontext, ((nBits << 16) | data.wrData(idx) | ((nPad<=0)?(1<<(nBits+7)):0)), true);
	if (data.hasRdExpect() && !_hwcontext.getRegister().isSimMode())
		failBits += _checkRdData(nBits, chkOnly, data.expData(idx), (idx*8), lnum);

	if (nPad > 0) {				// Put preceding devices in Bypass mode.
		if (nPad > 8) nPad -=8, _port.write(_hwcontext, 0x800ff, true);
		for(; (nPad > 8); nPad -=8) _port.write(_hwcontext, 0x800ff, true);
		_port.write(_hwcontext, ((nPad << 16) | (1 << (nPad+7)) | 0x00ff), true);
	}
	_port.state (_hwcontext, DRExit1, data.endState());
	_currState = data.endState();

	return (failBits);
}

//------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------
const Cosmos::ConstArrayOfInt &JTagAccess::JTagData::burstImage() const 
{
	return _nullBurst;  // Default is null array.
}

void JTagAccess::JTagData::buildImage(Cosmos::ConstArrayOfInt &img) const 
{
	int nbytes((numBits()-1)/8);
	if (nbytes < 0) img.clear();
	else {
		Cosmos::ArrayOfInt bldData(nbytes);
		for(int idx(0); idx < nbytes; ++idx)
			bldData[idx] = 0x80000 | wrData(idx);
		img.take(bldData); // Switch data to const processed buffer handle
	}
}

//----------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------
JTagAccess::ReadData::ReadData():
	_bByte(-1)
{
}

//------------------------------------------------------------------------------------
JTagAccess::ReadData::ReadData(const JTagAccess::ReadData &rhs):
	_data(rhs._data), _name(rhs._name), _bByte(rhs._bByte), _errLog(rhs._errLog)
{
}

//------------------------------------------------------------------------------------
JTagAccess::ReadData &JTagAccess::ReadData::operator=(const JTagAccess::ReadData &rhs)
{
	if (this != &rhs) {
		_data   = rhs._data;
		_name   = rhs._name;
		_bByte  = rhs._bByte;
		_errLog = rhs._errLog;
	}
	return *this;
}

//------------------------------------------------------------------------------------
void JTagAccess::ReadData::clearLog()
{
	_errLog.clear();
	_name.clear();
	clear();
}

//------------------------------------------------------------------------------------
void JTagAccess::ReadData::clear()
{
	_data.clear();
	_bByte = -1;
}

//------------------------------------------------------------------------------------
void JTagAccess::ReadData::setFail(int lNum, int iReg, int bBit)
{
	_errLog.push_back(ErrItem(lNum, iReg, bBit));
	_bByte = bBit/8;
}

//------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------
bool JTagAccess::ReadData::logRdDataErr(std::ostream &ostr, const Core::JTagDevBase &dev, 
										int iSize, const std::string &offs) const
{
	if (!hasFail()) return false;

	ostr << offs << dev.master().getName()<< ":" << dev.getName() << ": failed verify ";
	int numErrs = _errLog.size();
	if (numErrs == 1) _errLog[0].log(ostr,iSize);
	else {
		ostr << " with "<< _errLog.size() << " errors."<< std::endl;
		if (numErrs > 10) numErrs = 10;
		for (int i = 0; (i < numErrs); ++i) {
			ostr << offs << offs;
			_errLog[i].log(ostr,iSize);
		}
	}
	return true;
}

//------------------------------------------------------------------------------------
JTagAccess::ErrItem::ErrItem(int l, int i, int b):
	_lNum(l), _iReg(i), _bBit(b)
{
}

//------------------------------------------------------------------------------------
JTagAccess::ErrItem::ErrItem(const JTagAccess::ErrItem &rhs):
	_lNum(rhs._lNum), _iReg(rhs._iReg), _bBit(rhs._bBit)
{
}

//------------------------------------------------------------------------------------
JTagAccess::ErrItem &JTagAccess::ErrItem::operator=(const JTagAccess::ErrItem &rhs)
{
	if (this != &rhs) {
		_lNum   = rhs._lNum;
		_iReg   = rhs._iReg;
		_bBit   = rhs._bBit;
	}
	return *this;
}

//------------------------------------------------------------------------------------
void JTagAccess::ErrItem::log(std::ostream &ostr, int iSize) const
{
	if (_lNum > 0) ostr << "line " << _lNum << ", ";
	if (_iReg == 0) ostr << "iscan, ";
	else ostr << "instr 0x"<<std::hex<<std::setfill('0') << std::setw((iSize+3)/4) 
			  << _iReg << std::dec <<std::setfill(' ')<< ", ";
	ostr << "bit " << _bBit << "." << std::endl;
}

//------------------------------------------------------------------------------------
