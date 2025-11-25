/*************************************************************************\
* (c) Copyright 2013-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "MP1DiagPatternLoaderCap.h" // Assure can compile standalone.
#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include "testerbus/capconnect/TesterBusCap.h"
//#include <iomanip>

using namespace LTXC;
using namespace LTXC::MP1DiagPatLdr;
using namespace LTXC::MP1DiagPatLdr::Cap;
using LTXC::Core::TesterBusCap;

namespace {
  Cosmos::Token const filCapPath("hw.MP1DiagPattern.Loader.File");
  Cosmos::Token const seqCapPath("hw.MP1DiagPattern.Loader.Sequence");
  Cosmos::Token const patCapPath("hw.MP1DiagPattern.Loader.Pattern");
  //Cosmos::Token const flgCapPath("hw.MP1DiagPattern.Loader.Flag");

  Cosmos::CapImpl::DriverDesc filDescription("MP1DiagPattern.Loader.File: A handle to the MP1 Diag Pattern File to load.");
  Cosmos::CapImpl::DriverDesc seqDescription("MP1DiagPattern.Loader.Sequence: A handle to the MP1 Diag Pattern Sequences.");
  Cosmos::CapImpl::DriverDesc patDescription("MP1DiagPattern.Loader.Pattern: A handle to the MP1 Diag Pattern Patterns.");
  Cosmos::CapImpl::DriverDesc iosDescription("MP1DiagPattern.Loader.IOSet: A handle to the MP1 Diag Pattern IOSet.");

  Cosmos::CapImpl::CallbackToken tFilName  ("Name",   "MP1 Diag Pattern Filename to load");
  Cosmos::CapImpl::CallbackToken tPatClr   ("Clear",  "Clear previously loaded pattern data");
  Cosmos::CapImpl::CallbackToken tPar40    ("Parallel40", "set Parallel High Speed Reduced 40 Channels mode");
  Cosmos::CapImpl::CallbackToken tFilLoad  ("Load",   "Load MP1 Diag Pattern file");
  Cosmos::CapImpl::CallbackToken tFilUnload("Unload", "unload MP1 Diag Pattern file");
  Cosmos::CapImpl::CallbackToken tSeqName  ("Name",   "MP1 Diag Pattern Sequence name");
  Cosmos::CapImpl::CallbackToken tSeqStart ("Start",  "Start loaded MP1 Diag Pattern Sequence");
  Cosmos::CapImpl::CallbackToken tSeqAbort ("Abort",  "Abort started MP1 Diag Pattern Sequence");
  //Cosmos::CapImpl::CallbackToken tSeqDisp ("Display","Display Sequences.");
  Cosmos::CapImpl::CallbackToken tPatName  ("Name",  "MP1 Diag Pattern Pattern name");
  Cosmos::CapImpl::CallbackToken tPatSetKAP("SetKAP","Set loaded MP1 Diag Pattern as KAP pattern.");
  Cosmos::CapImpl::CallbackToken tPatClrKAP("ClrKAP","Clear loaded KAP MP1 Diag Pattern.");
  //Cosmos::CapImpl::CallbackToken tPatDisp ("Display","Display Patterns.");
  //Cosmos::CapImpl::CallbackToken tUsrFlag1 ("Flag1",  "set/get = Set/Get MP1 Diag Pattern User Flag1.");
  //Cosmos::CapImpl::CallbackToken tUsrFlagDisp("Display","Display User Flags.");

  FileCap::Factory filFactory;    // Instanciate (register) the MP1DiagPattern.Loader.File
  SequenceCap::Factory seqFactory; // Instanciate (register) the MP1DiagPattern.Loader.Sequence
  //PatternCap::Factory patFactory;  // Instanciate (register) the MP1DiagPattern.Loader.Pattern
  //UsrFlagCap::Factory flgFactory;  // Instanciate (register) the MP1DiagPattern.Loader.Flag
}

//-----------------------------------------------------------------------------
FileCap::Factory::Factory() : CapFactory(filCapPath.str())
{
  if (this != &filFactory)
    COSMOS_THROW(Cosmos::RuntimeError, "MP1DiagPattern::CapFactory(Loader.File) only supports singleton existence.", "Multiple existence requested");

  // Register our callbacks.
  add(new Cosmos::CapDriverSCallback<FileCap,FileCap::Factory>(tFilName,this,&FileCap::setName,&FileCap::getName,0,0));
  add(new Cosmos::CapDriverBCallback<FileCap,FileCap::Factory>(tPatClr, this,&FileCap::setPatternClear,&FileCap::isPatternClear,0,0));
  add(new Cosmos::CapDriverBCallback<FileCap,FileCap::Factory>(tPar40, this,&FileCap::setParallel40Mode, &FileCap::isParallel40Mode, 0, 0));
  // Invoke methods.
  add(new Cosmos::CapDriverInvokeCallback<FileCap,FileCap::Factory>(tFilLoad, this, &FileCap::doLoad));
  add(new Cosmos::CapDriverInvokeCallback<FileCap,FileCap::Factory>(tFilUnload, this, &FileCap::doUnload));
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

void FileCap::doLoad(const Cosmos::Token &t, Cosmos::CapContext &ccxt)
{
  MP1DiagPatternLoader &loader = *MP1DiagPatternLoader::instance();
  loader.load(filename.c_str(), TesterBusCap::getHWC(ccxt), isPatClear, isParallel40);
}

void FileCap::doUnload(const Cosmos::Token &t, Cosmos::CapContext &ccxt)
{
  MP1DiagPatternLoader &loader = *MP1DiagPatternLoader::instance();
  loader.unload(TesterBusCap::getHWC(ccxt));
}

//-----------------------------------------------------------------------------
SequenceCap::Factory::Factory() : CapFactory(seqCapPath.str())
{
  if (this != &seqFactory)
    COSMOS_THROW(Cosmos::RuntimeError, "MP1DiagPattern::CapFactory(Loader.Sequence) only supports singleton existence.", "Multiple existence requested");

  // Register our callbacks.
  add(new Cosmos::CapDriverSCallback<SequenceCap,SequenceCap::Factory>(tSeqName,this,&SequenceCap::setName,&SequenceCap::getName,0,&SequenceCap::getNames));
  //add(new Cosmos::CapDriverSCallback<SequenceCap,SequenceCap::Factory>(tSeqDisp,this,&SequenceCap::doDisplay,&SequenceCap::getDisplay));
  // Invoke methods.
  add(new Cosmos::CapDriverInvokeCallback<SequenceCap,SequenceCap::Factory>(tSeqStart,this,&SequenceCap::doStart));
  add(new Cosmos::CapDriverInvokeCallback<SequenceCap,SequenceCap::Factory>(tSeqAbort,this,&SequenceCap::doAbort));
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

SequenceCap::SequenceCap(Cosmos::CapContext &) : CapDriver(seqFactory)
{
}

void SequenceCap::setName(Cosmos::Token const &, std::string const &val, Cosmos::CapContext &, bool)
{
  sequenceName = val;
}

void SequenceCap::getName(Cosmos::Token const &, std::string &val, Cosmos::CapContext &)
{
  val = sequenceName;
}

void SequenceCap::getNames(Cosmos::Token const &, Cosmos::ArrayOfString &arr, int, int, Cosmos::CapContext &)
{
  MP1DiagPatPsr::SequenceMap const &sequences(MP1DiagPatternParser::currentParser()->sequences);
  int idx(0);
  arr.resize(sequences.size());
  for (MP1DiagPatPsr::SequenceMap::const_iterator itr(sequences.begin()), iEnd(sequences.end()); itr != iEnd; ++itr, ++idx)
    arr[idx] = itr->first;
}

void SequenceCap::doStart(const Cosmos::Token &t, Cosmos::CapContext &ccxt)
{
  MP1DiagPatternLoader &loader = *MP1DiagPatternLoader::instance();
  loader.start(sequenceName.c_str(), TesterBusCap::getHWC(ccxt));
}

void SequenceCap::doAbort(const Cosmos::Token &t, Cosmos::CapContext &ccxt)
{
  MP1DiagPatternLoader &loader = *MP1DiagPatternLoader::instance();
  loader.abort(TesterBusCap::getHWC(ccxt));
}
#if 0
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
#endif
