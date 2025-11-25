/*************************************************************************\    
* (c) Copyright 2009-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "AllCommands.h" // Assure can build standalone
#include "cosmlib/string_util/EnvAccess.h"
#include "cap/worker/driver/CapFactory.h"
#include "cap/worker/driver/CapFactoryCapability.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include "cap/worker/server/CapWorker.h"
#include "cap/worker/server/CapServer.h"
#include <string>
#include <iomanip>

using namespace LTXC;
//-------------------------------------------------------------------------------------------
namespace {

	class DebugDvr;
	class DebugCmds : public Cosmos::CommonCapFactory {
		void getNumEAreas     (const Cosmos::Token&, int&, Cosmos::CapContext&);
		void getNumCAreas     (const Cosmos::Token&, int&, Cosmos::CapContext&);
		void dispExistAreas   (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void dispServerInfo   (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);        
		void getExistAreas    (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void getServerInfo    (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
        
		void setTraceFile     (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void enableTracing    (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void disableTracing   (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void outputTraceMsg   (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getTraceFile     (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void getTraceEnable   (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void outputMsg        (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

		void getEnvSNames     (const Cosmos::Token&, Cosmos::ArrayOfString&, int, int, Cosmos::CapContext&);
		void getEnvINames     (const Cosmos::Token&, Cosmos::ArrayOfString&, int, int, Cosmos::CapContext&);

		int _parseTracingMask(const Cosmos::Token &t, const std::string &value);

		Cosmos::CapImpl::DriverDesc _myDescription;

	public:
		DebugCmds();
		~DebugCmds() {
		};
				
		const Cosmos::CapImpl::DriverDesc &getDescription() const { return _myDescription; };

		DebugCmds    *factoryTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*) { return this; }
		DebugDvr     *driverTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);

	private: // Disallow any copies.
		DebugCmds(const DebugCmds&);
		DebugCmds &operator=(const DebugCmds&);
	};

	class DebugDvr : public Cosmos::CapDriver {
		std::string _envName;
	public:
		~DebugDvr() {};
		DebugDvr(DebugCmds&, Cosmos::CapContext&);

		void setEnvName(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void setEnvVal (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getEnvVal (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

	private: // Disallow any copies.
		DebugDvr(const DebugDvr&);
		DebugDvr &operator=(const DebugDvr&);
	};

	// Debug area Tokens:
	Cosmos::CapImpl::CallbackToken tTraceFile   ("Debug.Trace.File",    "set TraceFile name. EmptyString disables tracing");
	Cosmos::CapImpl::CallbackToken tTraceMessage("Debug.Trace.Message", "output string to Trace file if enabled");
	Cosmos::CapImpl::CallbackToken tTraceEnable ("Debug.Trace.Enable",  "enable tracing of: Cap,Prop,TesterBus,All");
	Cosmos::CapImpl::CallbackToken tTraceDisable("Debug.Trace.Disable", "disable tracing of: Cap,Prop,TesterBus,All");
	Cosmos::CapImpl::CallbackToken tOutputMsg   ("Debug.Output.Message","output string to standard output and tracefile (if enabled).");

	Cosmos::CapImpl::CallbackToken tNCAreas ("Debug.NumCreatedAreas",      "Num of CapAreas created since testProgram startup");
	Cosmos::CapImpl::CallbackToken tNEAreas ("Debug.NumExistingAreas",     "Num of CapAreas existing in testProgram");
	Cosmos::CapImpl::CallbackToken tDEAreas ("Debug.DisplayExistingAreas", "Display available info for existing CapAreas");
    Cosmos::CapImpl::CallbackToken tDCapSInf("Debug.DisplayCapServerInfo", "Display available info for the CapServer");

	Cosmos::CapImpl::CallbackToken tKnownSEnv("Debug.Env.SVars",  "Return list of system accessed environment variables for String.");
	Cosmos::CapImpl::CallbackToken tKnownIEnv("Debug.Env.IVars",  "Return list of system accessed environment variables for Integer.");
	Cosmos::CapImpl::CallbackToken tEnvName  ("Debug.Env.Name",   "Env.Name to access.");
	Cosmos::CapImpl::CallbackToken tEnvValue ("Debug.Env.Value",  "[Env.Name]= value.");
		
	DebugCmds   *self(0); // Instanciate (register) the calls.
}

//-------------------------------------------------------------------------------------------
void Cosmos::CapImpl::CapDebugCmdsInitialize()
{ // Called at DLL init time prior to anything else, no need for locking.
	self = new DebugCmds();
}

//-------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------		
DebugCmds::DebugCmds():
	CommonCapFactory("DebugCmds")	// DebugCmds are on the CommonCap token tree.
{
	add(new Cosmos::CapFactorySCallback<DebugCmds>(tTraceFile,   this, &DebugCmds::setTraceFile,   &DebugCmds::getTraceFile));
	add(new Cosmos::CapFactorySCallback<DebugCmds>(tTraceMessage,this, &DebugCmds::outputTraceMsg, 0));
	add(new Cosmos::CapFactorySCallback<DebugCmds>(tTraceEnable, this, &DebugCmds::enableTracing,  &DebugCmds::getTraceEnable));
	add(new Cosmos::CapFactorySCallback<DebugCmds>(tTraceDisable,this, &DebugCmds::disableTracing, &DebugCmds::getTraceEnable));

	add(new Cosmos::CapFactoryICallback<DebugCmds>(tNCAreas,     this, 0, &DebugCmds::getNumCAreas));
	add(new Cosmos::CapFactoryICallback<DebugCmds>(tNEAreas,     this, 0, &DebugCmds::getNumEAreas));
	add(new Cosmos::CapFactorySCallback<DebugCmds>(tDEAreas,     this, &DebugCmds::dispExistAreas, &DebugCmds::getExistAreas));
    add(new Cosmos::CapFactorySCallback<DebugCmds>(tDCapSInf,    this, &DebugCmds::dispServerInfo, &DebugCmds::getServerInfo));
        
	add(new Cosmos::CapFactorySCallback<DebugCmds>(tOutputMsg,   this, &DebugCmds::outputMsg, 0));

	add(new Cosmos::CapFactorySCallback<DebugCmds>(tKnownSEnv,   this, 0,0,0, &DebugCmds::getEnvSNames));
	add(new Cosmos::CapFactorySCallback<DebugCmds>(tKnownIEnv,   this, 0,0,0, &DebugCmds::getEnvINames));
	add(new Cosmos::CapDriverSCallback<DebugDvr,DebugCmds>(tEnvName, this, &DebugDvr::setEnvName,0));
	add(new Cosmos::CapDriverSCallback<DebugDvr,DebugCmds>(tEnvValue,this, &DebugDvr::setEnvVal, &DebugDvr::getEnvVal));
}

//--------------------------------------------------------------------------------------------		
DebugDvr *DebugCmds::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	DebugDvr *dvr = static_cast<DebugDvr*>(cxt.getDriver(this));
	if (!dvr) cxt.setDriver(this, dvr = new DebugDvr(*this, cxt));
	return dvr;
}

//--------------------------------------------------------------------------------------------		
void DebugCmds::setTraceFile(const Cosmos::Token &, const std::string &value, Cosmos::CapContext &, bool validate)
{
	if (!validate) 
		Cosmos::AutoLog::setTraceFile(value);
}

void DebugCmds::getTraceFile(const Cosmos::Token &, std::string &value, Cosmos::CapContext &)
{
	value = Cosmos::AutoLog::getTraceFile().getLogName();
}

void DebugCmds::outputTraceMsg(const Cosmos::Token &, const std::string &value, Cosmos::CapContext &, bool validate)
{
	if (!validate)
		if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::Any)) {
			Cosmos::AutoLog log;
			log << value;
		}
}

void DebugCmds::outputMsg(const Cosmos::Token &t, const std::string &value, Cosmos::CapContext &cxt, bool validate)
{
	std::cout << value;
	outputTraceMsg(t, value, cxt, false);
}

void DebugCmds::enableTracing(const Cosmos::Token &t, const std::string &value, Cosmos::CapContext &, bool validate)
{
	int eMsk = _parseTracingMask(t,value);
	if (!validate)
		Cosmos::AutoLog::enableTraceLevel(Cosmos::AutoLog::Any, eMsk);
}

void DebugCmds::disableTracing(const Cosmos::Token &t, const std::string &value, Cosmos::CapContext &, bool validate)
{
	int eMsk = _parseTracingMask(t,value);
	if (!validate)
		Cosmos::AutoLog::enableTraceLevel(Cosmos::AutoLog::AlogNone, eMsk);
}

void DebugCmds::getTraceEnable(const Cosmos::Token &t, std::string &value, Cosmos::CapContext &)
{
	value.clear();
	int eMsk = Cosmos::AutoLog::getTraceLevel();
	const Cosmos::TokenCodeSet &cSet(Cosmos::AutoLog::getLogLevelCodes());
	const Cosmos::TokenCode *code(cSet.find(eMsk));
	if (code) value = code->name();
	else if (eMsk > 0)			// Create list of enabled flags.
		for(int bit(1); (eMsk != 0); bit*=2) 
			if (bit & eMsk) {
				code = cSet.find(bit);
				if (code) {
					if (!value.empty()) value += ',';
					value += code->name();
				}
				eMsk &= ~bit;		// Knock bit out of mask.
			}
}

int DebugCmds::_parseTracingMask(const Cosmos::Token &t, const std::string &value)
{
	int eMsk = 0;
	std::string badToken;
	const Cosmos::TokenCodeSet &cSet(Cosmos::AutoLog::getLogLevelCodes());
	for(Cosmos::TokenParser tval(value.c_str(),","); !tval.atEnd(); tval.next()) {
		const Cosmos::TokenCode *code(cSet.find(tval));
		if (code) eMsk |= code->code();
		else if(badToken.empty()) tval.extractName(badToken);
		else badToken += (", " + tval.getPrintable(true));
	}
	if (!badToken.empty()) {
		std::string tstr;
		COSMOS_THROW(Cosmos::RuntimeError,
					 (t.extractFull(tstr)+".setS: Undefined trace modes"),
					 ("Unknown tokens: "+badToken+", Handled tokens: "+cSet.list()));
	}
	return eMsk;
}

//--------------------------------------------------------------------------------------------		
void DebugCmds::getNumCAreas(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	val = cxt.getParentWorker().getNumAreas(false);
}
void DebugCmds::getNumEAreas(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	val = cxt.getParentWorker().getNumAreas(true);
}
void DebugCmds::dispExistAreas(const Cosmos::Token&, const std::string&, Cosmos::CapContext &cxt, bool)
{
	cxt.getParentWorker().displayAreas(std::cout);
}
void DebugCmds::getExistAreas(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	std::stringstream sstr;
	cxt.getParentWorker().displayAreas(sstr);
	val = sstr.str();
}
void DebugCmds::dispServerInfo(const Cosmos::Token&, const std::string&, Cosmos::CapContext &cxt, bool)
{
    Cosmos::CapServer::displayConfig(std::cout);
}
void DebugCmds::getServerInfo(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	std::stringstream sstr;
    Cosmos::CapServer::displayConfig(sstr);
	val = sstr.str();
}

//--------------------------------------------------------------------------------------------		
void DebugCmds::getEnvSNames(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int, int, Cosmos::CapContext&)
{
	Cosmos::EnvAccess::getKnownSEnvs(arr);
}
void DebugCmds::getEnvINames(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int, int, Cosmos::CapContext&)
{
	Cosmos::EnvAccess::getKnownIEnvs(arr);
}

//--------------------------------------------------------------------------------------------		
DebugDvr::DebugDvr(DebugCmds &parent, Cosmos::CapContext &cxt): 
	CapDriver(parent)
{
}

void DebugDvr::setEnvName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	_envName = val;
}

void DebugDvr::setEnvVal(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	if (val.empty()) unsetenv(_envName.c_str());
	else setenv(_envName.c_str(), val.c_str(), 1);
}

void DebugDvr::getEnvVal(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	char *env = getenv(_envName.c_str());
	if (env) val = env;
}
