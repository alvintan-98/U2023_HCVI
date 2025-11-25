/*************************************************************************\
* (c) Copyright 2013-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "MP1DiagPatternParserCap.h" // Assure can compile standalone.
#include "support_lib/mp_digital/diag/patternParser/MP1DiagPatternParser.h"
#include "cap/worker/driver/CapDriverCapability.h"
//#include <iomanip>

using namespace LTXC;
using namespace LTXC::MP1DiagPatPsr;
using namespace LTXC::MP1DiagPatPsr::Cap;

namespace {
  Cosmos::Token const filCapPath("hw.MP1DiagPattern.Parser.File");
  Cosmos::Token const seqCapPath("hw.MP1DiagPattern.Parser.Sequence");
  Cosmos::Token const patCapPath("hw.MP1DiagPattern.Parser.Pattern");
  Cosmos::Token const iosCapPath("hw.MP1DiagPattern.Parser.IOSet");

  Cosmos::CapImpl::DriverDesc filDescription("\
MP1DiagPattern.Parser.File: A handle to the MP1 Diag Pattern File to parse.");
  Cosmos::CapImpl::DriverDesc seqDescription("\
MP1DiagPattern.Parser.Sequence: A handle to the MP1 Diag Pattern Sequences.");
  Cosmos::CapImpl::DriverDesc patDescription("\
MP1DiagPattern.Parser.Pattern: A handle to the MP1 Diag Pattern Patterns.");
  Cosmos::CapImpl::DriverDesc iosDescription("\
MP1DiagPattern.Parser.IOSet: A handle to the MP1 Diag Pattern IOSet.");

  Cosmos::CapImpl::CallbackToken tFilName ("Name",  "MP1 Diag Pattern Filename to parse");
  Cosmos::CapImpl::CallbackToken tFilParse("Parse", "Parse MP1 Diag Pattern file");
  Cosmos::CapImpl::CallbackToken tPatClr  ("Clear", "Clear previous pattern data");
  Cosmos::CapImpl::CallbackToken tPar40   ("Parallel40", "set Parallel High Speed Reduced 40 Channels mode");
  Cosmos::CapImpl::CallbackToken tSeqName ("Name",  "MP1 Diag Pattern Sequence name");
  Cosmos::CapImpl::CallbackToken tSeqSegMa("MainSegments","getI = Get number of Main Parallel Segments, getIArray = Retrieve Main Parallel Segments.");
  Cosmos::CapImpl::CallbackToken tSeqSegSc("ScanSegments","getI = Get number of Scan Segments, getIArray = Retrieve Scan Segments.");
  Cosmos::CapImpl::CallbackToken tSeqDisp ("Display","Display Sequences.");
  Cosmos::CapImpl::CallbackToken tPatName ("Name",  "MP1 Diag Pattern Pattern name");
  Cosmos::CapImpl::CallbackToken tPatVect ("Vectors","getI = Get number of Sequencer Vector Sets, getIArray = Retrieve Sequencer Vector Sets.");
  Cosmos::CapImpl::CallbackToken tPatDisp ("Display","Display Patterns.");
  Cosmos::CapImpl::CallbackToken tIosName ("Name",   "setS/getS = Set/Get MP1 Diag Pattern IOS name.");
  Cosmos::CapImpl::CallbackToken tIosNamed("Named",  "getIArray = Retrieve named IOSets.");
  Cosmos::CapImpl::CallbackToken tIosCurr ("Current","getIArray = Retrieve current IOSets.");
  Cosmos::CapImpl::CallbackToken tIosGene ("Generated","getIArray = Retrieve IOSets Generated from Pattern.");
  Cosmos::CapImpl::CallbackToken tIosDisp ("Display","Display named (or current if name is not provided) IOSets.");

  FileCap::Factory filFactory;    // Instanciate (register) the MP1DiagPattern.Parser.File
  SequenceCap::Factory seqFactory; // Instanciate (register) the MP1DiagPattern.Parser.Sequence
  PatternCap::Factory patFactory;  // Instanciate (register) the MP1DiagPattern.Parser.Pattern
  IOSetCap::Factory iosFactory;  // Instanciate (register) the MP1DiagPattern.Parser.IOSet

  MP1DiagPatternParser parser;
}

//-----------------------------------------------------------------------------
FileCap::Factory::Factory() : CapFactory(filCapPath.str())
{
  if (this != &filFactory)
    COSMOS_THROW(Cosmos::RuntimeError, "MP1DiagPattern::CapFactory(Parser.File) only supports singleton existence.", "Multiple existence requested");

  // Register our callbacks.
  add(new Cosmos::CapDriverSCallback<FileCap,FileCap::Factory>(tFilName,this,&FileCap::setName,&FileCap::getName,0,0));
  add(new Cosmos::CapDriverBCallback<FileCap,FileCap::Factory>(tPatClr, this,&FileCap::setPatternClear, &FileCap::isPatternClear, 0, 0));
  add(new Cosmos::CapDriverBCallback<FileCap,FileCap::Factory>(tPar40, this,&FileCap::setParallel40Mode, &FileCap::isParallel40Mode, 0, 0));
  // Invoke methods.
  add(new Cosmos::CapDriverInvokeCallback<FileCap,FileCap::Factory>(tFilParse, this, &FileCap::doParse));
}

Cosmos::CapImpl::DriverDesc const &FileCap::Factory::getDescription() const 
{
  return filDescription;
}

FileCap *FileCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack *) 
{
  FileCap *dvr(static_cast<FileCap *>(cxt.getDriver(this)));
  if (!dvr)
    cxt.setDriver(this, dvr = new FileCap(cxt));
  return dvr;
}

FileCap::FileCap(Cosmos::CapContext &) : CapDriver(filFactory)
{
}

void FileCap::setName(Cosmos::Token const &, std::string const &val, Cosmos::CapContext &, bool)
{
  filename = val;
}

void FileCap::getName(Cosmos::Token const &, std::string &val, Cosmos::CapContext &)
{
  val = filename;
}

void FileCap::setPatternClear(Cosmos::Token const &, bool val, Cosmos::CapContext &, bool)
{
  isPatClear = val;
}

void FileCap::isPatternClear(Cosmos::Token const &, bool &val, Cosmos::CapContext &)
{
  val = isPatClear;
}

void FileCap::setParallel40Mode(Cosmos::Token const &, bool val, Cosmos::CapContext &, bool)
{
  isParallel40 = val;
}

void FileCap::isParallel40Mode(Cosmos::Token const &, bool &val, Cosmos::CapContext &)
{
  val = isParallel40;
}

void FileCap::doParse(const Cosmos::Token &t, Cosmos::CapContext &)
{
  parser.parse(filename.c_str(), isPatClear, isParallel40);
}

//-----------------------------------------------------------------------------
SequenceCap::Factory::Factory() : CapFactory(seqCapPath.str())
{
  if (this != &seqFactory)
    COSMOS_THROW(Cosmos::RuntimeError, "MP1DiagPattern::CapFactory(Parser.Sequence) only supports singleton existence.", "Multiple existence requested");

  // Register our callbacks.
  add(new Cosmos::CapDriverSCallback<SequenceCap,SequenceCap::Factory>(tSeqName,this,&SequenceCap::setName,&SequenceCap::getName,0,&SequenceCap::getNames));
  add(new Cosmos::CapDriverICallback<SequenceCap,SequenceCap::Factory>(tSeqSegMa,this,0,&SequenceCap::getNumPages,0,&SequenceCap::getSegments));
  add(new Cosmos::CapDriverICallback<SequenceCap,SequenceCap::Factory>(tSeqSegSc,this,0,&SequenceCap::getNumPages,0,&SequenceCap::getSegments));
  add(new Cosmos::CapDriverSCallback<SequenceCap,SequenceCap::Factory>(tSeqDisp,this,&SequenceCap::doDisplay,&SequenceCap::getDisplay));
}

Cosmos::CapImpl::DriverDesc const &SequenceCap::Factory::getDescription() const 
{
  return seqDescription;
}

SequenceCap *SequenceCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack *) 
{
  SequenceCap *dvr(static_cast<SequenceCap *>(cxt.getDriver(this)));
  if (!dvr)
    cxt.setDriver(this, dvr = new SequenceCap(cxt));
  return dvr;
}

SequenceCap::SequenceCap(Cosmos::CapContext &) : CapDriver(seqFactory), selectedCap(0)
{
}

void SequenceCap::setName(Cosmos::Token const &, std::string const &val, Cosmos::CapContext &, bool)
{
  selectedCap = parser.sequences.find(val);
}

void SequenceCap::getName(Cosmos::Token const &, std::string &val, Cosmos::CapContext &)
{
  if (!selectedCap) val.clear();
  else val = selectedCap->name;
}

void SequenceCap::getNames(Cosmos::Token const &, Cosmos::ArrayOfString &arr, int, int, Cosmos::CapContext &)
{
  int idx(0);
  arr.resize(parser.sequences.size());
  for (SequenceMap::const_iterator itr(parser.sequences.begin()), iEnd(parser.sequences.end()); itr != iEnd; ++itr, ++idx)
    arr[idx] = itr->first;
}

void SequenceCap::getNumPages(Cosmos::Token const &tok, int &val, Cosmos::CapContext &)
{
  if (!selectedCap) val = 0;
  else {
    Playlist *playlist(parser.playlists.find((tok == tSeqSegSc) ? selectedCap->scanPlaylistName : selectedCap->mainPlaylistName));
    if (!playlist) val = 0;
    else val = playlist->segments.size();
  }
}

void SequenceCap::getSegments(Cosmos::Token const &tok, Cosmos::ArrayOfInt &arr, int offset, int length, Cosmos::CapContext &)
{
  if (!selectedCap) arr.clear();
  else {
    Playlist *playlist(parser.playlists.find((tok == tSeqSegSc) ? selectedCap->scanPlaylistName : selectedCap->mainPlaylistName));
    if (!playlist) arr.clear();
    else playlist->getIArray(arr, offset, length);
  }
}

void SequenceCap::doDisplay(Cosmos::Token const &, std::string const &, Cosmos::CapContext &, bool)
{
  if (!selectedCap)
    return;
  std::cout << *selectedCap;
}

void SequenceCap::getDisplay(Cosmos::Token const &, std::string &val, Cosmos::CapContext &)
{
  if (!selectedCap)
    return;
  std::ostringstream sstr;
  sstr << *selectedCap;
  val = sstr.str();
}

//-----------------------------------------------------------------------------
PatternCap::Factory::Factory() : CapFactory(patCapPath.str())
{
  if (this != &patFactory)
    COSMOS_THROW(Cosmos::RuntimeError, "MP1DiagPattern::CapFactory(Parser.Pattern) only supports singleton existence.", "Multiple existence requested");

  //Cosmos::CapDriverAnyCallback<PatternCap,PatternCap::Factory> *selCb;
  add(new Cosmos::CapDriverSCallback<PatternCap,PatternCap::Factory>(tPatName,this,&PatternCap::setName,&PatternCap::getName,0,&PatternCap::getNames));
  add(new Cosmos::CapDriverICallback<PatternCap,PatternCap::Factory>(tPatVect,this,0,&PatternCap::getNumPages,0,&PatternCap::getVectors));
  add(new Cosmos::CapDriverSCallback<PatternCap,PatternCap::Factory>(tPatDisp,this,&PatternCap::doDisplay,&PatternCap::getDisplay));
}

Cosmos::CapImpl::DriverDesc const &PatternCap::Factory::getDescription() const 
{
  return patDescription;
}

PatternCap *PatternCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack *) 
{
  PatternCap *dvr(static_cast<PatternCap *>(cxt.getDriver(this)));
  if (!dvr)
    cxt.setDriver(this, dvr = new PatternCap(cxt));
  return dvr;
}

PatternCap::PatternCap(Cosmos::CapContext &) : CapDriver(patFactory), selectedCap(0)
{
}

void PatternCap::setName(Cosmos::Token const &, std::string const &val, Cosmos::CapContext &, bool)
{
  selectedCap = 0;
  for (PatternMap::const_iterator itr(parser.patterns.begin()), iEnd(parser.patterns.end()); !selectedCap && itr != iEnd; ++itr)
    if (val == itr->second->name)
      selectedCap = itr->second;
}

void PatternCap::getName(Cosmos::Token const &, std::string &val, Cosmos::CapContext &)
{
  if (!selectedCap) val.clear();
  else val = selectedCap->name;
}

void PatternCap::getNames(Cosmos::Token const &, Cosmos::ArrayOfString &arr, int, int, Cosmos::CapContext &)
{
  int idx(0);
  arr.resize(parser.patterns.size());
  for (PatternMap::const_iterator itr(parser.patterns.begin()), iEnd(parser.patterns.end()); itr != iEnd; ++itr, ++idx)
    arr[idx] = itr->second->name;
}

void PatternCap::getNumPages(Cosmos::Token const &, int &val, Cosmos::CapContext &)
{
  if (!selectedCap) val = 0;
  else val = selectedCap->vectors.size();
}

void PatternCap::getVectors(Cosmos::Token const &, Cosmos::ArrayOfInt &arr, int offset, int length, Cosmos::CapContext &)
{
  if (!selectedCap) arr.clear();
  else selectedCap->getIArray(arr, offset, length);
}

void PatternCap::doDisplay(Cosmos::Token const &, std::string const &name, Cosmos::CapContext &cxt, bool)
{
  if (!selectedCap)
    return;
  std::cout << *selectedCap;
}

void PatternCap::getDisplay(Cosmos::Token const &, std::string &val, Cosmos::CapContext &cxt)
{
  if (!selectedCap)
    return;
  std::ostringstream sstr;
  sstr << *selectedCap;
  val = sstr.str();
}

//-----------------------------------------------------------------------------
IOSetCap::Factory::Factory() : CapFactory(iosCapPath.str())
{
  if (this != &iosFactory)
    COSMOS_THROW(Cosmos::RuntimeError, "MP1DiagPattern::CapFactory(Parser.IOSet) only supports singleton existence.", "Multiple existence requested");

  add(new Cosmos::CapDriverSCallback<IOSetCap,IOSetCap::Factory>(tIosName,this,&IOSetCap::setName,&IOSetCap::getName,0,&IOSetCap::getNames));
  add(new Cosmos::CapDriverICallback<IOSetCap,IOSetCap::Factory>(tIosNamed,this,0,0,0,&IOSetCap::getIOS));
  add(new Cosmos::CapDriverICallback<IOSetCap,IOSetCap::Factory>(tIosCurr,this,0,0,0,&IOSetCap::getIOS));
  add(new Cosmos::CapDriverICallback<IOSetCap,IOSetCap::Factory>(tIosGene,this,0,0,0,&IOSetCap::getIOS));
  add(new Cosmos::CapDriverSCallback<IOSetCap,IOSetCap::Factory>(tIosDisp,this,&IOSetCap::doDisplay,&IOSetCap::getDisplay));
}

Cosmos::CapImpl::DriverDesc const &IOSetCap::Factory::getDescription() const 
{
  return iosDescription;
}

IOSetCap *IOSetCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack *) 
{
  IOSetCap *dvr(static_cast<IOSetCap *>(cxt.getDriver(this)));
  if (!dvr)
    cxt.setDriver(this, dvr = new IOSetCap(cxt));
  return dvr;
}

IOSetCap::IOSetCap(Cosmos::CapContext &) : CapDriver(iosFactory), selectedCap(0)
{
}

void IOSetCap::setName(Cosmos::Token const &, std::string const &val, Cosmos::CapContext &, bool)
{
  selectedCap = parser.ioss.find(val);
}

void IOSetCap::getName(Cosmos::Token const &, std::string &val, Cosmos::CapContext &)
{
  if (!selectedCap) val.clear();
  else val = selectedCap->name;
}

void IOSetCap::getNames(Cosmos::Token const &, Cosmos::ArrayOfString &arr, int, int, Cosmos::CapContext &)
{
  int idx(0);
  arr.resize(parser.ioss.size());
  for (IOSMap::const_iterator itr(parser.ioss.begin()), iEnd(parser.ioss.end()); itr != iEnd; ++itr, ++idx)
    arr[idx] = itr->first;
}

void IOSetCap::getIOS(Cosmos::Token const &tok, Cosmos::ArrayOfInt &arr, int offset, int length, Cosmos::CapContext &)
{
  if      (tok == tIosNamed && selectedCap)
    selectedCap       ->getIArray(arr, offset, length);
  else if (tok == tIosCurr && parser.iosCurrent)
    parser.iosCurrent ->getIArray(arr, offset, length);
  else if (tok == tIosGene)
    parser.iosGenerated.getIArray(arr, offset, length);
  else arr.clear();
}

void IOSetCap::doDisplay(Cosmos::Token const &, std::string const &name, Cosmos::CapContext &cxt, bool)
{
  if (selectedCap)
    std::cout << *selectedCap;
  else if (parser.iosCurrent)
    std::cout << *(parser.iosCurrent);
  //std::cout << parser.iosGenerated;
}

void IOSetCap::getDisplay(Cosmos::Token const &, std::string &val, Cosmos::CapContext &cxt)
{
  std::ostringstream sstr;
  if (selectedCap)
    sstr << *selectedCap;
  else if (parser.iosCurrent)
    sstr << *(parser.iosCurrent);
  //sstr << parser.iosGenerated;
  val = sstr.str();
}
