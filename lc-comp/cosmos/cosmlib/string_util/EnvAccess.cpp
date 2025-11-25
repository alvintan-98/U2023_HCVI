/*************************************************************************\
* (c) Copyright 2009-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "EnvAccess.h"
#include "cosmlib/thread_support/Mutex.h"
#include <set>

using namespace LTXC;
using Cosmos::EnvAccess;

namespace {
	class NameMgr {

        Cosmos::Mutex _theMutex;
		typedef std::set<std::string> NameSet;
		NameSet _envSset;
		NameSet _envIset;

		NameMgr(): _theMutex(__FILE__) {}
		~NameMgr() {}
		
	public:
		static NameMgr &get() {
            static NameMgr *self(new NameMgr); // Compiler assures thread-safe first time usage.
            return *self;
        }

		void sName(const char* n) {
            Cosmos::Mutex::Lock _lockit(_theMutex);
            _envSset.insert(n);
		}
		void iName(const char* n) {
            Cosmos::Mutex::Lock _lockit(_theMutex);
            _envIset.insert(n);
		}

		void getNames(const NameSet &set, Cosmos::ArrayOfString &envs) {
			Cosmos::Mutex::Lock _lockit(_theMutex);
			if (set.empty()) envs.clear();
			else {
				envs.resize(set.size());
				int i(0);
				for(NameSet::const_iterator itr(set.begin()); itr != set.end(); ++itr, ++i)
					envs[i] = *itr;
			}
		}

		void getINames(Cosmos::ArrayOfString &envs) { getNames(_envIset, envs); }
		void getSNames(Cosmos::ArrayOfString &envs) { getNames(_envSset, envs); }

	private: // Disallow copies of any kind
		NameMgr(const NameMgr&);
		NameMgr &operator=(const NameMgr&);
	};
}

//------------------------------------------------------------------------
//------------------------------------------------------------------------
void EnvAccess::initialize()
{
}

//------------------------------------------------------------------------
void EnvAccess::getKnownSEnvs(Cosmos::ArrayOfString &envs)
{
    NameMgr::get().getSNames(envs);
}
void EnvAccess::getKnownIEnvs(Cosmos::ArrayOfString &envs)
{
    NameMgr::get().getINames(envs);
}

//------------------------------------------------------------------------
std::string &EnvAccess::getStr(std::string &str, const char *envName, const char *dflt)
{
    std::string def = ((dflt == 0) ? "" : dflt);

	if (!envName || (envName[0]==0)) {
		str = def;
		return str;
	}
    NameMgr::get().sName(envName); // Save env name.

	char *env = getenv(envName);
	if (env) str = env;
	else str = def;

	return str;
}

std::string EnvAccess::getStr(const char *envName, const char *dflt)
{
	std::string str;
	return getStr(str, envName, dflt);
}

//------------------------------------------------------------------------
int EnvAccess::putStr(const std::string &str, const char *envName)
{
	if (!envName || (envName[0]==0)) return 0;

    NameMgr::get().sName(envName); // Save env name.

	if (str.empty()) {
		unsetenv(envName);
		return 0;
	}
	return setenv(envName, str.c_str(), true);
}

int EnvAccess::getInt(const char *envName, int dflt)
{
	if (!envName || (envName[0]==0)) return dflt;

    NameMgr::get().iName(envName); // Save env name.

	char *env = getenv(envName);
	if (env) return std::stoi(env,0,0);

	return dflt;
}

//------------------------------------------------------------------------
