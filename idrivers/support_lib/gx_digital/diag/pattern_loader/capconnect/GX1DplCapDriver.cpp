/*************************************************************************\    
* (c) Copyright 2002-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "GX1DplCapDriver.h" // 1st include to assure can compile standalone.
#include "cosmos/cap/worker/driver/CapDriverCapability.h"
#include "../GX1DiagPatternLoader.h"
#include "core/testerbus/eventbus/EventFolder.h"

using namespace LTXC;
using namespace GX1DiagPatPsr;
using GX1DiagPatPsr::LoadCap;

namespace {
        Cosmos::CapImpl::DriverDesc loadDescription("GX1DiagPattern.Loader: A handle to the GX1 Diag Pattern Loader.");
	Cosmos::CapImpl::CallbackToken tFile      ("File",   "Set file Name.");
	Cosmos::CapImpl::CallbackToken tSeq       ("Sequence",   "Set Sequence Name.");
	Cosmos::CapImpl::CallbackToken tLoad      ("Load",   "Load selected file.");
	Cosmos::CapImpl::CallbackToken tUnLoad    ("Unload",   "Unload patterns.");
	Cosmos::CapImpl::CallbackToken tStart     ("Start",   "Start selected sequence.");
	Cosmos::CapImpl::CallbackToken tResume    ("Resume",   "Resume selected sequence.");
	Cosmos::CapImpl::CallbackToken tWait      ("Wait",   "Wait for the pattern done.");
	Cosmos::CapImpl::CallbackToken tStop      ("Stop",   "Stop sequence.");
	Cosmos::CapImpl::CallbackToken tRsrc      ("Resource",   "Set Resource.");
	Cosmos::CapImpl::CallbackToken tTime      ("Timeout",   "Set pattern burst timeout (seconds).");
	Cosmos::CapImpl::CallbackToken tSetFlag   ("Set",   "Set pattern flag.");
	Cosmos::CapImpl::CallbackToken tClrFlag   ("Clear",   "Clear pattern flag.");
	unsigned int _inUseCount(0);
	unsigned int _sessionId(0);

	const std::string _emptyStr;

        static LoadCap::Factory loadFactory;    // Instanciate (register) the GX1DiagPattern.Loader
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
LoadCap::Factory::Factory():
	CapFactory("hw.GX1DiagPattern.Loader")
{
	// Factories main responsibilty is to register the tokens at instantiation time.

	add(new Cosmos::CapDriverSCallback<LoadCap,LoadCap::Factory> (tFile,this, &LoadCap::setLoadFile, &LoadCap::getLoadFile)); // New
	add(new Cosmos::CapDriverSCallback<LoadCap,LoadCap::Factory> (tSeq,this, &LoadCap::setSeqName, &LoadCap::getSeqName)); // New
	add(new Cosmos::CapDriverSCallback<LoadCap,LoadCap::Factory> (tRsrc,this, &LoadCap::setLoadRsrc, &LoadCap::getLoadRsrc)); // New
	add(new Cosmos::CapDriverDCallback<LoadCap,LoadCap::Factory> (tTime,this, &LoadCap::setRunTime, &LoadCap::getRunTime)); // New
	add(new Cosmos::CapDriverICallback<LoadCap,LoadCap::Factory> (tSetFlag,this, &LoadCap::setFlag, NULL)); // New
	add(new Cosmos::CapDriverICallback<LoadCap,LoadCap::Factory> (tClrFlag,this, &LoadCap::clearFlag, NULL)); // New
	add(new Cosmos::CapDriverInvokeCallback<LoadCap,LoadCap::Factory>(tLoad, this, &LoadCap::doLoad));
	add(new Cosmos::CapDriverInvokeCallback<LoadCap,LoadCap::Factory>(tStart, this, &LoadCap::doStart));
	add(new Cosmos::CapDriverInvokeCallback<LoadCap,LoadCap::Factory>(tResume, this, &LoadCap::doResume));
	add(new Cosmos::CapDriverInvokeCallback<LoadCap,LoadCap::Factory>(tWait, this, &LoadCap::doWait));
	add(new Cosmos::CapDriverInvokeCallback<LoadCap,LoadCap::Factory>(tStop, this, &LoadCap::doStop));
	add(new Cosmos::CapDriverInvokeCallback<LoadCap,LoadCap::Factory>(tUnLoad, this, &LoadCap::doUnload));
}

//--------------------------------------------------------------------------------------------
const Cosmos::CapImpl::DriverDesc &LoadCap::Factory::getDescription() const
{
	return loadDescription; 
}

LoadCap *LoadCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	LoadCap *dvr = static_cast<LoadCap*>(cxt.getDriver(this));
	if (!dvr) cxt.setDriver(this, dvr = new LoadCap(cxt));
	return dvr;
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
LoadCap::LoadCap(Cosmos::CapContext &):
  CapDriver(loadFactory), _runTimeout(0.5)
{
}

// Get current resource name
void LoadCap::setLoadRsrc(const Cosmos::Token &token, const std::string &sVal, Cosmos::CapContext &ccxt, bool)
{
  _currLoadRsrc = sVal;
}
// Get current resource name
void LoadCap::getLoadRsrc(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt)
{
  sVal = _currLoadRsrc;
}
// Get current resource name
void LoadCap::setRunTime(const Cosmos::Token &token, double dVal, Cosmos::CapContext &ccxt, bool)
{
  _runTimeout = dVal;
}
// Get current resource name
void LoadCap::getRunTime(const Cosmos::Token &token, double &dVal, Cosmos::CapContext &ccxt)
{
  dVal = _runTimeout;
}
// Set the pattern flag
void LoadCap::setFlag(const Cosmos::Token &token, int iVal, Cosmos::CapContext &ccxt, bool)
{
  GX1DiagPatternLoader::instance()->setFlag(iVal, _currLoadRsrc);
}
// Clear the pattern flag
void LoadCap::clearFlag(const Cosmos::Token &token, int iVal, Cosmos::CapContext &ccxt, bool)
{
  GX1DiagPatternLoader::instance()->clearFlag(iVal, _currLoadRsrc);

}
// Get current file name
void LoadCap::setLoadFile(const Cosmos::Token &token, const std::string &sVal, Cosmos::CapContext &ccxt, bool)
{
  _currLoadFile = sVal;
}
// Get current file name
void LoadCap::getLoadFile(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt)
{
  sVal = _currLoadFile;
}
// Get current sequence name
void LoadCap::setSeqName(const Cosmos::Token &token, const std::string &sVal, Cosmos::CapContext &ccxt, bool)
{
  _currSeqName = sVal;
}
// Get current pattern name
void LoadCap::getSeqName(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt)
{
  sVal = _currSeqName;
}
// Parse and load the file
void LoadCap::doLoad(const Cosmos::Token &token, Cosmos::CapContext &ccxt)
{
  if (_currLoadFile.empty()) {
    std::cout << "Load file not set." << std::endl;
    return;
  }
  if (_currLoadRsrc.empty()) {
    std::cout << "Load resource not set." << std::endl;
    return;
  }
  GX1DiagPatternLoader::instance()->load(_currLoadFile, _currLoadRsrc);
}
// Start the sequence
void LoadCap::doStart(const Cosmos::Token &token, Cosmos::CapContext &ccxt)
{
  if (_currSeqName.empty()) {
    std::cout << "Sequence name not set." << std::endl;
    return;
  }
  GX1DiagPatternLoader::instance()->start(_currSeqName, _currLoadRsrc, _runTimeout);
}
// Resume the sequence
void LoadCap::doResume(const Cosmos::Token &token, Cosmos::CapContext &ccxt)
{
  GX1DiagPatternLoader::instance()->resume(_currLoadRsrc);
}
// Wait for the sequence
void LoadCap::doWait(const Cosmos::Token &token, Cosmos::CapContext &ccxt)
{
  GX1DiagPatternLoader::instance()->waitDone(_currLoadRsrc, _runTimeout);
}
// Stop the sequence
void LoadCap::doStop(const Cosmos::Token &token, Cosmos::CapContext &ccxt)
{
  GX1DiagPatternLoader::instance()->stop(_currLoadRsrc);
}
// Parse and load the file
void LoadCap::doUnload(const Cosmos::Token &token, Cosmos::CapContext &ccxt)
{
  if (_currLoadRsrc.empty()) {
    std::cout << "Load resource not set." << std::endl;
    return;
  }
  GX1DiagPatternLoader::instance()->unloadPatterns(_currLoadRsrc);
}
//-----------------------------------------------------------------------------
