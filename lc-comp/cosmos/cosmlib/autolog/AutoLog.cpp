/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "AutoLog.h" // Assure can build standalone.
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/string_util/EnvAccess.h"

// TODO:  Merge thread_support/ThreadTagger and this together.  
//         AutoLog is more generic of the two interfaces.

using namespace LTXC;
using Cosmos::AutoLog;

namespace {

    typedef std::vector<Cosmos::PooledString> MatchList;
    typedef std::map<Cosmos::PooledString, bool> CheckedNamesMap;

    // Class to manage first usage initialization.
    class AutoLogRoot {

        Cosmos::TokenCodeSet _levelCodes; // CodeSet for AutoLog levels
        bool _isActivated  = false;
        int  _enabledLevel = 0;

        std::string _debugTraceFile;
        std::string _simTraceFile;
        std::string _traceFile;

        Cosmos::ManagedObjectPointer<AutoLog::LogFile> _theLog;

        int  _selectedLevel;
        bool _processActive;
        bool _traceActive;
        bool _startupStateCtl;
        Cosmos::PooledString _globalStateTag;
        Cosmos::PooledString _stateOnTag;
        Cosmos::PooledString _stateOffTag;

        MatchList _matchList; // This is a list of names to find in match names.

        CheckedNamesMap _checkedNames;

        //--------------------------------------------------------------

        std::string _getCodeNames(int msk) {
            msk &= 0x7fffffff; // Assure sign bit knocked out.
            std::string names;
            for(int bit(1); (msk != 0); bit*=2)
                if (bit & msk) {
                    const Cosmos::TokenCode *code = _levelCodes.find(bit);
                    if (code) {
                        if (!names.empty()) names += ',';
                        names += code->name();
                    }
                    msk &= ~bit;		// Knock bit out of mask.
                }
            return names;
        }

        const std::string &_buildThreadName(std::string &tval)
        {
            tval='T';
            const char *hexdig="0123456789ABCDEF";
            int ofs(28);
            unsigned int msk(0xf0000000);
            pthread_t tid(pthread_self());
            while (((tid & msk) == 0) && ofs>0) {
                msk >>= 4;
                ofs -= 4;
            }
            for(; ofs>=0; ofs-=4)
                tval+=hexdig[(tid>>ofs)&0xf];
            tval+=':';
            return tval;
        }

        void _openLog()
        {
            std::string lfile;
            if (!_simTraceFile.empty())   lfile = _simTraceFile; // Priority is simTraceFile name.
            if (!_debugTraceFile.empty()) lfile = _debugTraceFile;
            if (!_traceFile.empty())      lfile = _traceFile;
            
            if ((!lfile.empty() || _theLog->isActive(AutoLog::Any)) &&
                (lfile != _theLog->getLogName())) { // Change to log
                
                if (_theLog->isActive(AutoLog::Any))
                    std::cout << "Cosmos::AutoLog::LogFile detached"<<_theLog->getLogName()<<std::endl;
                
                if (!lfile.empty()) { // Open new named logFile.
                    std::string pname(Cosmos::ProcessInfo::getProcessName());
                    if ((pname.size() > 0) && pname[pname.size()-1] == '.') 
                        pname.resize(pname.size()-1);
                    std::stringstream sstr;
                    sstr<<lfile<<"_"<<pname<<Cosmos::ProcessInfo::getProcessId();
                    
                    _theLog = new AutoLog::LogFile(sstr.str().c_str());
                    
                    if (_theLog->isActive(AutoLog::Any)) {
                        _isActivated = true;	// isActivated is sticky in that once used the system has been activated.
                        std::cout << "Cosmos::AutoLog::Logging transactions to: "<<_theLog->getLogName()<<std::endl;
                    }
                    else {
                        _theLog = new AutoLog::LogFile(0);	// Null out the created log file.
                        std::cerr << "Cosmos::AutoLog::Error opening LogFile: " << sstr.str() << std::endl;
                    }
                }
                else 
                    _theLog = new AutoLog::LogFile(0);	// Null out the prior log file.
                
                if (!_theLog->isActive(AutoLog::Any)) {
                    if (_enabledLevel != AutoLog::AlogNone)
                        std::cout << "Cosmos::AutoLog::Logging disabled."<<std::endl;
                    _enabledLevel = AutoLog::AlogNone;	// Assure enable is off if no file to log to.
                }
            }
        }

        // Return parse error token number or'd with errcode, or 0.
        enum { BadTypeErr=0x10000, NoValueErr=0x20000, ToManyStateErr=0x40000 };
        int parseCondition(const std::string &sval) 
        {
            if (sval.empty()) return 0;
            
            int tnum(0), prcCnt(0), sttCnt(0);
            std::string val;
            const char *cptr(sval.c_str());
            char c, *eptr(0);
            _selectedLevel = (strtol(cptr, &eptr, 0));
            size_t idx = eptr - sval.c_str(); // Find num parsed characters.
            if (idx < 0) idx = 0;
            if (idx > 0) _traceActive = (_selectedLevel != 0);
            while(idx < sval.size()) {
                while(idx<sval.size()) 
                    if (!isspace(c = sval[idx++]) && (c != ',')) 
                        break;
                if (idx>=sval.size()) break; // Nothing else to parse.

                tnum++; // Bump to next token index.
                val=tolower(c); // Start new token.
                while(idx<sval.size()) 
                    if (!isspace(c=sval[idx++]) && (c != '='))
                        val += tolower(c); // Accumulate header codes in lower-case.
                    else break;
                if (c=='=') {
                    int code(0);
                    if      (val == "process") code=1;
                    else if (val == "state>")  code=2;
                    else if (val == "state<")  code=3;
                    else if (val == "match")   code=4;
                    else return tnum | BadTypeErr;
                    
                    val = "";
                    while(idx<sval.size()) 
                        if (!isspace(c=sval[idx++]) && (c != ','))
                            val += c; // Accumulate value in given case.
                        else break;
                    if (val.empty()) return tnum | NoValueErr;
                    else if (code == 1) {
                        if (val == Cosmos::ProcessInfo::getProcessName())
                            _processActive = true; // Set process active.
                        else if (prcCnt == 0)
                            _processActive = false;	// If first process not match, deactivate logging.
                        ++prcCnt;
                    }
                    else if (code == 4) {
                        _matchList.push_back(Cosmos::PooledString(val.c_str()));
                        _selectedLevel |= AutoLog::NameMatch;
                    }
                    else if (code > 0) {
                        _startupStateCtl = true;
                        if (code == 3)
                            _stateOffTag = Cosmos::PooledString(val.c_str());
                        else {
                            if (!sttCnt) _traceActive = false;
                            _stateOnTag  = Cosmos::PooledString(val.c_str());
                        }
                        if (++sttCnt > 2) return tnum | ToManyStateErr;
                    }
                }
                else 
                    return tnum | NoValueErr;
            }
            return 0;
        }

        bool strContains(const char *s1, const char *s2) {
            if (!s1 || !s2 || !*s2) return false;
            char c1, c2;
            while((c1 = *s1++) != 0) {
                const char *m1(s1);
                const char *m2(s2); // Check for substring match.
                while(((c2=*m2++) != 0) && (c1 != 0) && (c2 == c1))
                    c1 = *m1++;
                if (c2 == 0) return true; // Found substring match.
            }
            return false;
        }

        AutoLogRoot():
            _levelCodes(false),
            _isActivated(false), // Default to no logging.
            _enabledLevel(0),    // Default to no levels enabled.
            _startupStateCtl(false),
            _theLog(new AutoLog::LogFile(0)),
            _selectedLevel(AutoLog::All),
            _processActive(true), // Default process active.
            _traceActive(true)    // Default to on state.
        {
            new Cosmos::TokenCode("None", AutoLog::AlogNone,  _levelCodes);
            new Cosmos::TokenCode("All",  AutoLog::All,       _levelCodes);
            new Cosmos::TokenCode("TBUS", AutoLog::TesterBus, _levelCodes);
            new Cosmos::TokenCode("HRt",  AutoLog::HwRuntime, _levelCodes);
            new Cosmos::TokenCode("PROP", AutoLog::Property,  _levelCodes);
            new Cosmos::TokenCode("SRt",  AutoLog::SwRuntime, _levelCodes);
            new Cosmos::TokenCode("CAP",  AutoLog::Cap,       _levelCodes);
            new Cosmos::TokenCode("OSys", AutoLog::OSystem,   _levelCodes);

            Cosmos::EnvAccess::getStr(_debugTraceFile, "COSMOS_DEBUG_TRACE_FILE");
            Cosmos::EnvAccess::getStr(_simTraceFile,   "SIM_TRACE_FILE");

            std::string enableCondition;
            Cosmos::EnvAccess::getStr(enableCondition, "SIM_TRACE_ENABLE");
            int state(-1); // Auto enable all 
            if (!enableCondition.empty()) {
                int err(parseCondition(enableCondition));
                state = _selectedLevel;
                if (err) {
                    std::cout<<"Cosmos::AutoLog Error parsing SIM_TRACE_ENABLE, token "<<(err&0xff);
                    if (err & BadTypeErr)     std::cout<<", Bad type";
                    if (err & NoValueErr)     std::cout<<", No value";
                    if (err & ToManyStateErr) std::cout<<", To many states";
                    std::cout<<std::endl;
                }
            }

            _isActivated = (_processActive && ((state >= 0) || !_debugTraceFile.empty() || !_simTraceFile.empty()));
            if (_isActivated) _openLog();
            else _traceActive = false;
            int tval = AutoLog::AlogNone;
            if (_theLog->isActive(AutoLog::Any)) {
                if ((state >= 0) && ((state & 0xffff) != 0)) tval = state;
                else if (!_simTraceFile.empty())   tval = AutoLog::Default | AutoLog::TesterBus;
                else if (!_debugTraceFile.empty()) tval = AutoLog::Default;
                if ((_selectedLevel & 0xffff) == 0) 
                    _selectedLevel |= tval;
            }
            _enabledLevel = _traceActive ? _selectedLevel : 0;
            
            if (_theLog->isActive(AutoLog::Any)) {
                std::cout << "Cosmos::AutoLog::";
                if (_enabledLevel == AutoLog::AlogNone) std::cout << "Activated, use CAP.TesterBus.TracingEnable to enable.";
                else {
                    std::cout << "Enabled for ";
                    bool p = false;
                    if (_enabledLevel & AutoLog::Level8)    std::cout << (p?",":"") << "Lev8",      p = true;
                    if (_enabledLevel & AutoLog::Level7)    std::cout << (p?",":"") << "Lev7",      p = true;
                    if (_enabledLevel & AutoLog::OSystem)   std::cout << (p?",":"") << "OSys",      p = true;
                    if (_enabledLevel & AutoLog::Cap)       std::cout << (p?",":"") << "Cap",       p = true;
                    if (_enabledLevel & AutoLog::SwRuntime) std::cout << (p?",":"") << "SwRT",      p = true;
                    if (_enabledLevel & AutoLog::Property)  std::cout << (p?",":"") << "Prop",      p = true;
                    if (_enabledLevel & AutoLog::HwRuntime) std::cout << (p?",":"") << "HwRT",      p = true;
                    if (_enabledLevel & AutoLog::TesterBus) std::cout << (p?",":"") << "TesterBus", p = true;
                    if (!p) std::cout << "Unknown"; 
                    std::cout << " activity.";
                }
                std::cout << std::endl;
            }
        }
        ~AutoLogRoot() { }

    public:
        static AutoLogRoot &get() {
            static AutoLogRoot *self(new AutoLogRoot); // Compiler assures one-time thread safe instantiation
            return *self;
        }

        //-----------------------------------------------------------------------------------

        const Cosmos::TokenCodeSet  &getLevelCodes() const { return _levelCodes; }
        int                           enabledLevel() const { return _enabledLevel; }
        bool                           isActivated() const { return _isActivated; }
        AutoLog::LogFile                   &theLog() const { return *_theLog.get(); }
        const Cosmos::PooledString &globalStateTag() const { return _globalStateTag; }

        //-----------------------------------------------------------------------------------
        //-----------------------------------------------------------------------------------
        // onOffBits:     specifies the Trace Levels to turn On/Off.
        // bitsToControl: specifies which Trace Levels to control.
        void enableTraceLevel(int onOffBits, int bitsToControl) {
            if (!_isActivated)
                return; // Not activated, ignore all control.

            Cosmos::Mutex::Lock lock(_theLog->getMutex());
            _startupStateCtl = false; // Manual control wipes out startup state control.
            int newLevel = _enabledLevel;
            newLevel &= ~bitsToControl;
            newLevel |= onOffBits;
            int diff = _enabledLevel ^ newLevel;
            if (diff) {
                std::cout << "Cosmos::AutoLog::Logging ";
                int tOff = diff & _enabledLevel;
                int tOn  = diff & newLevel;
                
                if (tOff)
                    std::cout<<_getCodeNames(tOff)<<" disabled";
                if (tOn) {
                    if (tOff) std::cout << ", ";
                    std::cout<<_getCodeNames(tOff)<<" enabled";
                }
                std::cout << "." << std::endl;
            }
            _enabledLevel = newLevel;
        }

        //-----------------------------------------------------------------------------------
        void setGlobalTag(const Cosmos::PooledString &tagName) {
            if (tagName.empty() || !_isActivated || !_theLog->isValid())
                return; // Empty / not activated, ignore all control.

            Cosmos::Mutex::Lock lock(_theLog->getMutex());
            _globalStateTag = tagName;
            if (_startupStateCtl) {
                _traceActive  = _traceActive ? !strContains(tagName,_stateOffTag) : strContains(tagName,_stateOnTag);
                _enabledLevel = _traceActive ? _selectedLevel : 0;
            }
            
            std::string tid; // Log the tag checked names so they are always visible.
            std::ostream &ost(*_theLog->getFile());
            ost<<"#<AutoLog:"<<_buildThreadName(tid)<<" GlobalTag="<<tagName;
            if (_startupStateCtl) ost<<" enableFlags="<<std::hex<<_enabledLevel<<std::dec;
            ost<<"/>"<<std::endl;
        }

        //-----------------------------------------------------------------------------------
        void setTraceFile(const std::string &fname) {
            if (fname.empty()) _traceFile.clear();
            else               _traceFile = fname;
            _openLog();
            if (_theLog->isActive(AutoLog::Any)) {
                if (_enabledLevel != 0)
                    std::cout << "Cosmos::AutoLog::Logging enabled."<<std::endl;
            }
        }

        //-----------------------------------------------------------------------------------
        bool isEnabled(int checkLevel, const Cosmos::PooledString &matchName) {
            if (!_theLog->isValid()) return false;

            int currLevel(_enabledLevel);
            if (!(currLevel & checkLevel)) return false;
            if (!(currLevel & AutoLog::NameMatch))  return true;

            Cosmos::Mutex::Lock lock(_theLog->getMutex());
            auto itr(_checkedNames.find(matchName));
            if (itr != _checkedNames.end()) return itr->second;

            // New unchecked name, see if enabled and add to map.
            bool enabled(false);
            for(int i(_matchList.size()); --i >= 0; )
                if (strContains(matchName.cString(), _matchList.at(i).cString())) {
                    enabled = true;
                    break;
                }
            _checkedNames[matchName] = enabled; // Insert in table so not checked again.

            std::string tid; // Log the name-check names so they are always visible.
            *_theLog->getFile()<<"#<AutoLog:"<<_buildThreadName(tid)
                               <<" NameMatch="<<matchName
                               <<" enabled="<<enabled
                               <<"/>"<<std::endl;

            return enabled;
        }

        //-----------------------------------------------------------------------------------
        AutoLogRoot(const AutoLogRoot&)            = delete; // No copies
        AutoLogRoot &operator=(const AutoLogRoot&) = delete; // No assignment.
    };

    AutoLogRoot &forceInit(AutoLogRoot::get()); // Forced instantiation on load.
}


//----------------------------------------------------------------------
void AutoLog::initialize()
{
    AutoLogRoot::get(); // Forced instantiation on init if not already done.
    forceInit.enabledLevel();
}

//----------------------------------------------------------------------
AutoLog::LogFile::LogFile(const char *fname):
	TagFile(fname)
{
}

AutoLog::LogFile::~LogFile()
{
}

bool AutoLog::LogFile::isActive(int traceMask) const
{
	return isValid() && ((traceMask == AutoLog::Any) || isEnabled(traceMask));
}

//----------------------------------------------------------------------
// Static methods:
const Cosmos::TokenCodeSet &AutoLog::getLogLevelCodes() 
{
	return AutoLogRoot::get().getLevelCodes();
}

int AutoLog::getTraceLevel()
{
	return AutoLogRoot::get().enabledLevel();
}

bool AutoLog::isEnabled(int level)
{
	return (level & getTraceLevel()) != 0;
}

bool AutoLog::isActivated()
{
	return AutoLogRoot::get().isActivated();
}

void AutoLog::enableTraceLevel(int onOffBits, int bitsToControl)
{
    AutoLogRoot::get().enableTraceLevel(onOffBits, bitsToControl);
}

void AutoLog::setTraceFile(const std::string &fname) 
{
    AutoLogRoot::get().setTraceFile(fname);
}

AutoLog::LogFile &AutoLog::getTraceFile()
{
	return AutoLogRoot::get().theLog();
}

Cosmos::PooledString AutoLog::getGlobalTag()
{
	return AutoLogRoot::get().globalStateTag();
}

void AutoLog::setGlobalTag(const Cosmos::PooledString &tagName) 
{
    AutoLogRoot::get().setGlobalTag(tagName);
}

bool AutoLog::isEnabled(int checkLevel, const Cosmos::PooledString &matchName)
{
    return AutoLogRoot::get().isEnabled(checkLevel, matchName);
}

//----------------------------------------------------------------------
//----------------------------------------------------------------------
AutoLog::AutoLog(int mask, LogFile &log):
	std::ostream(ThreadTagger::TagBuff::allocateBuffer(log.isActive(mask),log))
{
}

AutoLog::~AutoLog()
{
	ThreadTagger::TagBuff::releaseBuffer(rdbuf());
}

bool AutoLog::isNull() const 
{
	return rdbuf() == ThreadTagger::TagBuff::nullLogBuff();
}

void AutoLog::newTagLine()
{
	ThreadTagger::TagBuff *tbuf(dynamic_cast<ThreadTagger::TagBuff*>(rdbuf()));
	if (tbuf) tbuf->timeTag(true);
}

void AutoLog::writeBlock(const char *blk, int len)
{
	ThreadTagger::TagBuff *tbuf(dynamic_cast<ThreadTagger::TagBuff*>(rdbuf()));
	if (tbuf == 0 || (len <= 0)) return;
	tbuf->writeBlock(blk, len);
}

//----------------------------------------------------------------------
