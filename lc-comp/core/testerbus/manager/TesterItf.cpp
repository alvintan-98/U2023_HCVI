/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "BusManager.h"
#include "RegShadowFactory.h"
#include "ThreadInfo.h"
#include "cosmlib/autolog/AutoLog.h"

using namespace LTXC;
using Core::TesterBus::TesterItf;
using Core::TesterBus::RegShadowFactory;
using Core::TesterBus::ErrorStatus;

namespace {
	const ErrorStatus::ErrList _nullErrs;
}

//-----------------------------------------------------------------------------
//****REM All TesterItf methods are static ****
//-----------------------------------------------------------------------------
bool TesterItf::isSimMode() { 
	BusManager::getInstance().busDetect(); // The busInstr is needed to determine simMode or not.
	return BusManager::getInstance().isSimMode(); 
}
//-----------------------------------------------------------------------------
Core::TesterBus::ThreadInfo &TesterItf::getThreadInfo(Core::TesterBus::ThreadTag::Codes code, int tagVal) {
	return BusManager::getInstance().getThreadInfo(code,tagVal); }
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
unsigned int TesterItf::getDebugFlags() { return BusManager::getInstance().getDebugFlags(); }
//-----------------------------------------------------------------------------
void TesterItf::enableLog()        { BusManager::getInstance().enableTracing (Cosmos::AutoLog::TesterBus); }
void TesterItf::disableLog()       { BusManager::getInstance().disableTracing(Cosmos::AutoLog::TesterBus); }
bool TesterItf::isLoggingOn()      { return (BusManager::getInstance().isTracingOn(Cosmos::AutoLog::TesterBus) != 0); }
bool TesterItf::isLoggingAllowed() { return BusManager::getInstance().isLoggingAllowed(); }
//-----------------------------------------------------------------------------
// Cosmos::AutoLog compatible interfaces. Used so the lowest system level
//  is used to control the system logging since there are some low-level
//  dependencies involve with turning logging off / on.
void TesterItf::enableTracing(int eMsk)  { BusManager::getInstance().enableTracing(eMsk); }
void TesterItf::disableTracing(int eMsk) { BusManager::getInstance().disableTracing(eMsk); }
int  TesterItf::isTracingOn(int eMsk)    { return BusManager::getInstance().isTracingOn(eMsk); }
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
const Cosmos::BitMask     &TesterItf::getSites() { return getThreadInfo().getSites(); }
const Cosmos::BitMask &TesterItf::getSiteRsrcs() { return getThreadInfo().getSiteRsrcs(); }
unsigned int          TesterItf::getSiteUpdCnt() { return getThreadInfo().getSiteUpdCnt(); }
Cosmos::MicroSecDelay   &TesterItf::getHwDelay() { return getThreadInfo().getHwDelay(); }
//-----------------------------------------------------------------------------
bool TesterItf::isThreadEnabled() { return BusManager::getInstance().isThreadEnabled(); }
Core::TesterBus::ProcessingMode TesterItf::getProcessingMode() { 
	return BusManager::getInstance().getProcessingMode(); }
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void RegShadowFactory::installRegShadow() {
	BusManager::getInstance().installRegShadow(this);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
ErrorStatus::~ErrorStatus()
{
}

ErrorStatus::ErrorStatus():
	_readTime(0), _duration(0), _errAccum(0)
{
}

ErrorStatus::ErrorStatus(const ErrorStatus &rhs):
	_readTime(rhs._readTime),
	_duration(rhs._duration), 
	_errAccum(rhs._errAccum),
	_errs(rhs._errs)
{
}

ErrorStatus &ErrorStatus::operator=(const ErrorStatus &rhs)
{
	if (this != &rhs) {
		_readTime= rhs._readTime; 
		_duration= rhs._duration; 
		_errAccum= rhs._errAccum;
		_errs    = rhs._errs;
	}
	return *this;
}

void ErrorStatus::updateInit(double cTime)
{
	_errs.clear();
	_errAccum = 0;
	_duration = cTime - _readTime;
	_readTime = cTime;
}

bool ErrorStatus::hasSysError() const 
{
	return _errs.find(-1) != _errs.end();
}

const ErrorStatus::ErrList &ErrorStatus::errMessages(int id) const 
{
	const MsgMap::const_iterator itr(_errs.find(id));
	if (itr == _errs.end()) return _nullErrs;
	return itr->second;
}

void ErrorStatus::insertError(int id, unsigned int code, const std::string &msg)
{
	if (code == 0) {
		if (msg.empty()) return;
		code = UndefErr;
	}

	if (id >= 0) _errs[id].push_back(ErrMsg(code, msg));
	else
		_errs[-1].push_back(ErrMsg(code, msg));
	_errAccum |= code; // Accum error code.
}

//-----------------------------------------------------------------------------
