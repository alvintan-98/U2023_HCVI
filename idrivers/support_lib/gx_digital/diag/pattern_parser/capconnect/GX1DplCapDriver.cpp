/*************************************************************************\    
* (c) Copyright 2002-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "GX1DplCapDriver.h" // 1st include to assure can compile standalone.
#include "cosmos/cosmlib/exception/BaseAbort.h"
#include "cosmos/cap/worker/driver/CapDriverCapability.h"
#include "../GX1DiagPatLoader.h"

using namespace LTXC;
using namespace GX1DiagPatPsr;
using GX1DiagPatPsr::FileCap;
//using GX1DiagPatPsr::GX1DplFactory;

namespace {
        Cosmos::CapImpl::DriverDesc filDescription("\
GX1DiagPattern.Parser.File: A handle to the GX1 Diag Pattern File to parse.");
  Cosmos::CapImpl::DriverDesc patDescription("\
GX11DiagPattern.Parser.Pattern: A handle to the GX1 Diag Parser Patterns.");
  Cosmos::CapImpl::DriverDesc timeDescription("\
GX1DiagPattern.Parser.Timing: A handle to the GX1 Diag Parser Timing.");
	Cosmos::CapImpl::CallbackToken tVectorImage      ("Vectors",   "Vector image memory array.");
	Cosmos::CapImpl::CallbackToken tTimingMrkr      ("Marker",   "Timing channel.");
	Cosmos::CapImpl::CallbackToken tTimingChan      ("Channel",   "Timing channel.");
	Cosmos::CapImpl::CallbackToken tTimingImage      ("Array",   "Timing memory array.");
	Cosmos::CapImpl::CallbackToken tPatternLabels    ("Labels",   "Pattern Labels.");
	Cosmos::CapImpl::CallbackToken tPatternAddresses ("Addresses",   "Pattern Addresses.");
	Cosmos::CapImpl::CallbackToken tLoadAddr ("LoadAddr",   "Pattern Load Address.");
	Cosmos::CapImpl::CallbackToken tName         ("Name",   "List of Known Patterns.");
	Cosmos::CapImpl::CallbackToken tSeqName         ("SeqName",   "List of Known Sequences.");
	Cosmos::CapImpl::CallbackToken tSeqStart         ("SeqStart",   "Get start pattern address of current sequence.");
	Cosmos::CapImpl::CallbackToken tSeqEnd         ("SeqEnd",   "Get end pattern address of current sequence.");
	Cosmos::CapImpl::CallbackToken tFilParse         ("Parse",   "Parse the current pattern file.");
	Cosmos::CapImpl::CallbackToken tAbort         ("Abort",   "Exit the server.");

	const std::string _emptyStr;

        static FileCap::Factory filFactory;    // Instanciate (register) the GX1DiagPattern.Parser.File factory
        static PattCap::Factory patFactory;    // Instanciate (register) the GX1DiagPattern.Parser.Pattern factory
        static TimeCap::Factory timeFactory;    // Instanciate (register) the GX1DiagPattern.Parser.Timing factory
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
FileCap::Factory::Factory():
	CapFactory("hw.GX1DiagPattern.Parser.File")
{
	// Factories main responsibilty is to register the tokens at instantiation time.

	add(new Cosmos::CapDriverSCallback<FileCap,FileCap::Factory> (tName,this, &FileCap::setPattFile, &FileCap::getPattFile)); // New
	add(new Cosmos::CapDriverInvokeCallback<FileCap,FileCap::Factory>(tFilParse, this, &FileCap::doParse));
	add(new Cosmos::CapDriverInvokeCallback<FileCap,FileCap::Factory>(tAbort, this, &FileCap::doAbort));
}

//--------------------------------------------------------------------------------------------
const Cosmos::CapImpl::DriverDesc &FileCap::Factory::getDescription() const
{
	return filDescription; 
}

FileCap *FileCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	FileCap *dvr = static_cast<FileCap*>(cxt.getDriver(this));
	if (!dvr) cxt.setDriver(this, dvr = new FileCap(cxt));
	return dvr;
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
FileCap::FileCap(Cosmos::CapContext &):
  CapDriver(filFactory)
{
}

// Get current pattern name
void FileCap::setPattFile(const Cosmos::Token &token, const std::string &sVal, Cosmos::CapContext &ccxt, bool)
{
  _currPattFile = sVal;
}
// Get current pattern name
void FileCap::getPattFile(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt)
{
  sVal = _currPattFile;
}
// Parse the file
void FileCap::doParse(const Cosmos::Token &token, Cosmos::CapContext &ccxt)
{
  GX1DiagPatLoader &parser = GX1DiagPatLoader::instance();
  parser.scanXmlFiles(_currPattFile);
}

// Parse the file
void FileCap::doAbort(const Cosmos::Token &token, Cosmos::CapContext &ccxt)
{
  Cosmos::BaseAbort::SetAbort(Cosmos::BaseAbort::GetActiveThreads());
}

PattCap::Factory::Factory():
	CapFactory("hw.GX1DiagPattern.Parser.Pattern")
{
	// Factories main responsibilty is to register the tokens at instantiation time.

	add(new Cosmos::CapDriverICallback<PattCap,PattCap::Factory> (tVectorImage,this, 0, &PattCap::getNumVectors, 0, &PattCap::getVectorImage)); // New
	add(new Cosmos::CapDriverICallback<PattCap,PattCap::Factory> (tPatternAddresses,this, 0, 0, 0, &PattCap::getLabelAddresses)); // New
	add(new Cosmos::CapDriverSCallback<PattCap,PattCap::Factory> (tPatternLabels,this, 0, 0, 0, &PattCap::getLabelNames)); // New
	add(new Cosmos::CapDriverSCallback<PattCap,PattCap::Factory> (tName,this, &PattCap::setCurrPattern,  &PattCap::getCurrPattern, 0, &PattCap::getPatternList)); // New
	add(new Cosmos::CapDriverICallback<PattCap,PattCap::Factory> (tLoadAddr,this, 0, &PattCap::getLoadAddr)); // New
	add(new Cosmos::CapDriverSCallback<PattCap,PattCap::Factory> (tSeqName,this, &PattCap::setCurrSequence,  &PattCap::getCurrSequence, 0, &PattCap::getSequenceList)); // New
	add(new Cosmos::CapDriverSCallback<PattCap,PattCap::Factory> (tSeqStart,this, 0, &PattCap::getSeqStart)); // New
	add(new Cosmos::CapDriverSCallback<PattCap,PattCap::Factory> (tSeqEnd,this, 0, &PattCap::getSeqEnd)); // New
}

//--------------------------------------------------------------------------------------------
const Cosmos::CapImpl::DriverDesc &PattCap::Factory::getDescription() const
{
	return patDescription; 
}

PattCap *PattCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	PattCap *dvr = static_cast<PattCap*>(cxt.getDriver(this));
	if (!dvr) cxt.setDriver(this, dvr = new PattCap(cxt));
	return dvr;
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
PattCap::PattCap(Cosmos::CapContext &):
  CapDriver(filFactory), _pattRec(NULL)
{
}

// Get list vector data
void PattCap::getVectorImage(const Cosmos::Token &token, Cosmos::ArrayOfInt &iVal, int addr, int len, Cosmos::CapContext &ccxt)
{
  GX1DiagPatLoader &parser = GX1DiagPatLoader::instance();
  std::string tmpStr(parser.getFirstPattern());
  setCurrPattern(token, tmpStr, ccxt, true);
  if (_pattRec)
    iVal = *_pattRec;
}

// Get list vector data
void PattCap::getNumVectors(const Cosmos::Token &token, int &iVal, Cosmos::CapContext &ccxt)
{
  GX1DiagPatLoader &parser = GX1DiagPatLoader::instance();
  std::string tmpStr(parser.getFirstPattern());
  setCurrPattern(token, tmpStr, ccxt, true);
  if (_pattRec)
    iVal = _pattRec->size() / sizeof(long long);
}

// Get list vector data
void PattCap::getLoadAddr(const Cosmos::Token &token, int &iVal, Cosmos::CapContext &ccxt)
{
  GX1DiagPatLoader &parser = GX1DiagPatLoader::instance();
  std::string tmpStr(parser.getFirstPattern());
  setCurrPattern(token, tmpStr, ccxt, true);
  if (_pattRec)
    iVal = _pattRec->getLoadAddr();
}

// Get list of pattern label addresses
void PattCap::getLabelAddresses(const Cosmos::Token &token, Cosmos::ArrayOfInt &iVal, int addr, int len, Cosmos::CapContext &ccxt)
{
  GX1DiagPatLoader &parser = GX1DiagPatLoader::instance();
  std::string tmpStr(parser.getFirstPattern());
  setCurrPattern(token, tmpStr, ccxt, true);
  if (_pattRec) {
    const LabelMap &labels(parser.getLabelMap(_currPattName));
    int i(0);
    iVal.resize(labels.size());
    for (LabelMap::const_iterator iter(labels.begin());iter != labels.end();iter++,i++) {
      iVal[i] = iter -> second;
    }
  }
}

// Get list of pattern label names
void PattCap::getLabelNames(const Cosmos::Token &token, Cosmos::ArrayOfString &sVal, int addr, int len, Cosmos::CapContext &ccxt)
{
  GX1DiagPatLoader &parser = GX1DiagPatLoader::instance();
  std::string tmpStr(parser.getFirstPattern());
  setCurrPattern(token, tmpStr, ccxt, true);
  if (_pattRec) {
    const LabelMap &labels(parser.getLabelMap(_currPattName));
    int i(0);
    sVal.resize(labels.size());
    for (LabelMap::const_iterator iter(labels.begin());iter != labels.end();iter++,i++) {
      sVal[i] = iter -> first;
    }
  }
}
// Get current pattern name
void PattCap::getCurrPattern(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt)
{
  GX1DiagPatLoader &parser = GX1DiagPatLoader::instance();

  if (_pattRec)
    sVal = _currPattName;
  else
    sVal = parser.getFirstPattern();
}
// Set current pattern name
void PattCap::setCurrPattern(const Cosmos::Token &token, const std::string &sVal, Cosmos::CapContext &ccxt, bool)
{
  GX1DiagPatLoader &parser = GX1DiagPatLoader::instance();
  const GX1DiagPatternRec *pattRec;
  pattRec = parser.getVecImage(sVal);
  if (pattRec) {
    _currPattName = sVal;
    _pattRec = pattRec;
  }
  else
    COSMOS_THROW(Cosmos::RuntimeError, 
		 "Unable to find requested pattern", "name = " + sVal);

}
// Get list of pattern names
void PattCap::getPatternList(const Cosmos::Token &token, Cosmos::ArrayOfString &sVal, int addr, int len, Cosmos::CapContext &ccxt)
{
  GX1DiagPatLoader &parser = GX1DiagPatLoader::instance();
  const PatternMap &patts(parser.getPatternMap());
  int i(0);
  sVal.resize(patts.size());
  for (PatternMap::const_iterator iter(patts.begin());iter != patts.end();iter++,i++) {
    sVal[i] = iter -> first;
  }
}
// Get current pattern name
void PattCap::getCurrSequence(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt)
{
  sVal = _currSeqName;
}
// Set current pattern name
void PattCap::setCurrSequence(const Cosmos::Token &token, const std::string &sVal, Cosmos::CapContext &ccxt, bool)
{
  if (sVal == _currSeqName)
    return;
  GX1DiagPatLoader &parser = GX1DiagPatLoader::instance();
  parser.getSeqBlk(sVal);
  _currSeqName = sVal;
}
// Get list of pattern names
void PattCap::getSequenceList(const Cosmos::Token &token, Cosmos::ArrayOfString &sVal, int addr, int len, Cosmos::CapContext &ccxt)
{
  GX1DiagPatLoader &parser = GX1DiagPatLoader::instance();
  const SequenceMap &seq(parser.getSeqMap());
  int i(0);
  sVal.resize(seq.size());
  for (SequenceMap::const_iterator iter(seq.begin());iter != seq.end();iter++,i++) {
    sVal[i] = iter -> first;
  }
}
// Get current pattern name
void PattCap::getSeqStart(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt)
{
  GX1DiagPatLoader &parser = GX1DiagPatLoader::instance();
  const GX1DiagSequenceBlk &seqBlk(parser.getSeqBlk(_currSeqName));
  sVal = seqBlk.getMainVec()[0]->getSegList()[0]->getStartAddr();
}
// Get current pattern name
void PattCap::getSeqEnd(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt)
{
  GX1DiagPatLoader &parser = GX1DiagPatLoader::instance();
  const GX1DiagSequenceBlk &seqBlk(parser.getSeqBlk(_currSeqName));
  sVal = seqBlk.getMainVec()[0]->getSegList()[0]->getEndAddr();
}
//-----------------------------------------------------------------------------

TimeCap::Factory::Factory():
	CapFactory("hw.GX1DiagPattern.Parser.Timing")
{
	// Factories main responsibilty is to register the tokens at instantiation time.

	add(new Cosmos::CapDriverICallback<TimeCap,TimeCap::Factory> (tTimingImage,this, 0, 0, 0, &TimeCap::getTimingImage)); // New
	add(new Cosmos::CapDriverICallback<TimeCap,TimeCap::Factory> (tTimingMrkr,this, &TimeCap::setCurrMrkr, &TimeCap::getCurrMrkr)); // New
	add(new Cosmos::CapDriverICallback<TimeCap,TimeCap::Factory> (tTimingChan,this, &TimeCap::setCurrChan, &TimeCap::getCurrChan)); // New
}

//--------------------------------------------------------------------------------------------
const Cosmos::CapImpl::DriverDesc &TimeCap::Factory::getDescription() const
{
	return timeDescription; 
}

TimeCap *TimeCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	TimeCap *dvr = static_cast<TimeCap*>(cxt.getDriver(this));
	if (!dvr) cxt.setDriver(this, dvr = new TimeCap(cxt));
	return dvr;
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
TimeCap::TimeCap(Cosmos::CapContext &):
  CapDriver(filFactory), _currChan(0), _currMarker(MrkrDrive)
{
}

// Get list vector data
void TimeCap::getTimingImage(const Cosmos::Token &token, Cosmos::ArrayOfInt &iVal, int addr, int len, Cosmos::CapContext &ccxt)
{
  GX1DiagPatLoader &parser = GX1DiagPatLoader::instance();
  const GX1DiagTimingBlk *timingBlk(parser.getTimingBlk(0));
  iVal = timingBlk->getMarkerArray(_currChan, _currMarker);
}

void TimeCap::getCurrChan(const Cosmos::Token &token, int &iVal, Cosmos::CapContext &ccxt)
{
    iVal = _currChan;
}
// Set current pattern name
void TimeCap::setCurrChan(const Cosmos::Token &token, int iVal, Cosmos::CapContext &ccxt, bool)
{
  _currChan = iVal;
}
void TimeCap::getCurrMrkr(const Cosmos::Token &token, int &iVal, Cosmos::CapContext &ccxt)
{
  iVal = _currMarker;
}
// Set current pattern name
void TimeCap::setCurrMrkr(const Cosmos::Token &token, int iVal, Cosmos::CapContext &ccxt, bool)
{
  _currMarker = (TimingMarker)iVal;
}
//-----------------------------------------------------------------------------
