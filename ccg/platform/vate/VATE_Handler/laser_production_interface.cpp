// This just makes some of the includes easy, even though we do not use CURI here.
//
// This class will be moved into the CURI project at some point
//

#define CURI_PLATFORM_USE_WINDOWS_H

#include <cmos_curi_platform.h>
#include "vate_debug_module.h"
// The default implementation will always set the CLASS define to export
#ifndef ISG_PLATFORM_API_CLASS
#if (defined(WIN32) || defined(_WINDOWS))
#define ISG_PLATFORM_API_CLASS __declspec(dllexport)
#else
#define ISG_PLATFORM_API_CLASS
#endif // #if (defined(WIN32) || defined(_WINDOWS))
#endif // #ifndef ISG_PLATFORM_API_CLASS

#include "laser_production_interface.h"


// We want to use map for args to allow list to grow within normal memory restrictions,
// However, std::map cannot be part of an export class due to MFC STL implentations, so 
// we hide it and create it here in the cpp.

namespace isg {
	namespace platform_interface {
		namespace production {
			class CMapArgs {
			private:
				const std::string m_emptyStr;
				std::map<long, long> m_lArg;
				std::map<long, double> m_dArg;
				std::map<long, std::string> m_sArg;
			
			public:
				CMapArgs() : m_emptyStr("") {	sendToDebugStream("CMapArgs()", FUNCTION_TRACE);}
				virtual ~CMapArgs() {
					sendToDebugStream("~CMapArgs()", FUNCTION_TRACE);
					try { m_lArg.clear(); } catch (...) {}
					try { m_dArg.clear(); } catch (...) {}
					try { m_sArg.clear(); } catch (...) {}
				}

				long lArg(long whichArg) {
	sendToDebugStream("long CMapArgs::lArg(long whichArg)", FUNCTION_TRACE);
					std::map<long, long>::iterator iter = m_lArg.find(whichArg);
					if (iter != m_lArg.end()) return iter->second;
					return 0;
				}

				long lArg(long whichArg, long value) {
	sendToDebugStream("long CMapArgs::lArg(long whichArg, long value)", FUNCTION_TRACE);
					try {
						m_lArg[whichArg] = value;
					} catch (...) { value = -value; } // invert so test against set value returns false.
					return value;
				}

				double dArg(long whichArg) {
	sendToDebugStream("double CMapArgs::lArg(long whichArg)", FUNCTION_TRACE);
					std::map<long, double>::iterator iter = m_dArg.find(whichArg);
					if (iter != m_dArg.end()) return iter->second;
					return 0;
				}

				double dArg(long whichArg, double value) {
	sendToDebugStream("double CMapArgs::lArg(long whichArg, double value)", FUNCTION_TRACE);
					try {
						m_dArg[whichArg] = value;
					} catch (...) { value = -value; } // invert so test against set value returns false.
					return value;
				}

				const std::string& sArg(long whichArg) {
	sendToDebugStream("const std::string& CMapArgs::lArg(long whichArg)", FUNCTION_TRACE);
					std::map<long, std::string>::iterator iter = m_sArg.find(whichArg);
					if (iter != m_sArg.end()) return iter->second;
					return m_emptyStr;
				}

				const std::string& sArg(long whichArg, const std::string& value ) {
	sendToDebugStream("const std::string& CMapArgs::lArg(long whichArg, const std::string& value)", FUNCTION_TRACE);
					try {
						m_sArg[whichArg] = value;
					} catch (...) { return m_emptyStr; } // invert so test against set value returns false.
					return value;
				}

				bool test_lArg(long arg) { sendToDebugStream("bool CMapArgs::test_lArg(long arg)", FUNCTION_TRACE); return ( m_lArg.find(arg) != m_lArg.end()); }
				bool test_dArg(long arg) { sendToDebugStream("bool CMapArgs::test_dArg(long arg)", FUNCTION_TRACE); return ( m_dArg.find(arg) != m_dArg.end()); }
				bool test_sArg(long arg) { sendToDebugStream("bool CMapArgs::test_sArg(long arg)", FUNCTION_TRACE); return ( m_sArg.find(arg) != m_sArg.end()); }



			}; // end class CMapArgs
		}; // end namespace production
	}; // end namespace platform_interface
}; // end namespace isg

isg::platform_interface::production::CLaser::CLaser() : m_equipmentID(""), m_driverID(""), m_interfaceReference("")
{
	sendToDebugStream("isg::platform_interface::production::CLaser::CLaser() : m_equipmentID(""), m_driverID(""), m_interfaceReference("")", FUNCTION_TRACE);
}

isg::platform_interface::production::CLaser::~CLaser()
{
	sendToDebugStream("isg::platform_interface::production::CLaser::~CLaser()", FUNCTION_TRACE);
	m_equipmentID.erase(); // .clear();
	m_driverID.erase(); // .clear();
	m_interfaceReference.erase(); // .clear();
}


/////////////////////////////////////////////
/// Default Laser trim callback functions.

bool isg::platform_interface::production::CLaser::diePrep(const std::string& id, bool prepSwitch, double prepVal)
{
	sendToDebugStream("bool isg::platform_interface::production::CLaser::diePrep(const std::string& id, bool prepSwitch, double prepVal)", FUNCTION_TRACE);
	return false;
}

bool isg::platform_interface::production::CLaser::align(const std::string& id, bool alignSwitch, double alignVal)
{
	sendToDebugStream("bool isg::platform_interface::production::CLaser::align(const std::string& id, bool alignSwitch, double alignVal)", FUNCTION_TRACE);
	return false;
}

bool isg::platform_interface::production::CLaser::checkComplete(const std::string& id, bool checkSwitch, double checkVal)
{
	sendToDebugStream("bool isg::platform_interface::production::CLaser::checkComplete(const std::string& id, bool checkSwitch, double checkVal)", FUNCTION_TRACE);
	return false;
}


bool isg::platform_interface::production::CLaser::focus(const std::string& id, bool focusSwitch, double focusVal)
{
	sendToDebugStream("bool isg::platform_interface::production::CLaser::focus(const std::string& id, bool focusSwitch, double focusVal)", FUNCTION_TRACE);
	return false;
}


bool isg::platform_interface::production::CLaser::stop(const std::string& id, bool fast, double stopVal)
{
	sendToDebugStream("bool isg::platform_interface::production::CLaser::stop(const std::string& id, bool fast, double stopVal)", FUNCTION_TRACE);
	return false;
}

bool isg::platform_interface::production::CLaser::power(const std::string& id, bool onOff, double powerVal)
{
	sendToDebugStream("bool isg::platform_interface::production::CLaser::power(const std::string& id, bool onOff, double powerVal)", FUNCTION_TRACE);
	return false;
}


bool isg::platform_interface::production::CLaser::cut(CTrimParameters& params)
{
	sendToDebugStream("bool isg::platform_interface::production::CLaser::cut(CTrimParameters& params)", FUNCTION_TRACE);
	return false;
}

bool isg::platform_interface::production::CLaser::link_trim(CTrimParameters& params)
{
	sendToDebugStream("bool isg::platform_interface::production::CLaser::link_trim(CTrimParameters& params)", FUNCTION_TRACE);
	return false;
}

bool isg::platform_interface::production::CLaser::analog_trim(CTrimParameters& params)
{
	sendToDebugStream("bool isg::platform_interface::production::CLaser::analog_trim(CTrimParameters& params)", FUNCTION_TRACE);
	return false;
}


bool isg::platform_interface::production::CLaser::setup(CTrimParameters& params)
{
	sendToDebugStream("bool isg::platform_interface::production::CLaser::setup(CTrimParameters& params)", FUNCTION_TRACE);
	return false;
}

bool isg::platform_interface::production::CLaser::user1(CTrimParameters& params)
{
	sendToDebugStream("bool isg::platform_interface::production::CLaser::user1(CTrimParameters& params)", FUNCTION_TRACE);
	return false;
}

bool isg::platform_interface::production::CLaser::user2(CTrimParameters& params)
{
	sendToDebugStream("bool isg::platform_interface::production::CLaser::user2(CTrimParameters& params)", FUNCTION_TRACE);
	return false;
}

bool isg::platform_interface::production::CLaser::user3(CTrimParameters& params)
{
	sendToDebugStream("bool isg::platform_interface::production::CLaser::user3(CTrimParameters& params)", FUNCTION_TRACE);
	return false;
}

bool isg::platform_interface::production::CLaser::user4(CTrimParameters& params)
{
	sendToDebugStream("bool isg::platform_interface::production::CLaser::user4(CTrimParameters& params)", FUNCTION_TRACE);
	return false;
}

/////////////////////////////////////////////
/// Default Laser trim parameter functions.

void isg::platform_interface::production::CTrimParameters::common_init(const std::string& id, PASS_FUNCTION_FOR_LASER cbFunc, COMPAT_PASS_FUNCTION_FOR_LASER cbCfunc)
{
	sendToDebugStream("void isg::platform_interface::production::CTrimParameters::common_init(const std::string& id, PASS_FUNCTION_FOR_LASER cbFunc, COMPAT_PASS_FUNCTION_FOR_LASER cbCfunc)", FUNCTION_TRACE);
	m_argList = new isg::platform_interface::production::CMapArgs();
	m_callback = cbFunc;
	m_callbackCompat = cbCfunc;
}


isg::platform_interface::production::CTrimParameters::CTrimParameters() : m_emptyStr("")
{
	sendToDebugStream("isg::platform_interface::production::CTrimParameters::CTrimParameters() : m_emptyStr("")", FUNCTION_TRACE);
	common_init("", NULL, NULL);
}

isg::platform_interface::production::CTrimParameters::CTrimParameters(const std::string& id) : m_emptyStr("")
{
	sendToDebugStream("isg::platform_interface::production::CTrimParameters::CTrimParameters(const std::string& id) : m_emptyStr("")", FUNCTION_TRACE);
	common_init(id, NULL, NULL);
}

isg::platform_interface::production::CTrimParameters::CTrimParameters(const std::string& id, PASS_FUNCTION_FOR_LASER cbFunc) : m_emptyStr("")
{
	sendToDebugStream("isg::platform_interface::production::CTrimParameters::CTrimParameters(const std::string& id, PASS_FUNCTION_FOR_LASER cbFunc) : m_emptyStr("")", FUNCTION_TRACE);
	common_init(id, cbFunc, NULL);
}

isg::platform_interface::production::CTrimParameters::CTrimParameters(const std::string& id, COMPAT_PASS_FUNCTION_FOR_LASER cbFunc) : m_emptyStr("")
{
	sendToDebugStream("isg::platform_interface::production::CTrimParameters::CTrimParameters(const std::string& id, COMPAT_PASS_FUNCTION_FOR_LASER cbFunc) : m_emptyStr("")", FUNCTION_TRACE);
	common_init(id, NULL, cbFunc);
}

isg::platform_interface::production::CTrimParameters::CTrimParameters(const std::string& id, long Site, double Energy, long QRate, double BiteSize, bool Redo) : m_emptyStr("")
{
	sendToDebugStream("isg::platform_interface::production::CTrimParameters::CTrimParameters(const std::string& id, long Site, double Energy, long QRate, double BiteSize, bool Redo) : m_emptyStr("")", FUNCTION_TRACE);
	common_init(id, NULL, NULL);
	site(Site);
	energy(Energy);
	qRate(QRate);
	biteSize(BiteSize);
	redo(Redo);
}


isg::platform_interface::production::CTrimParameters::CTrimParameters(const std::string& id, PASS_FUNCTION_FOR_LASER cbFunc, long Site, double Energy, long QRate, double BiteSize, bool Redo) : m_emptyStr("")
{
	sendToDebugStream("isg::platform_interface::production::CTrimParameters::CTrimParameters(const std::string& id, PASS_FUNCTION_FOR_LASER cbFunc, long Site, double Energy, long QRate, double BiteSize, bool Redo) : m_emptyStr("")", FUNCTION_TRACE);
	common_init(id, cbFunc, NULL);
	site(Site);
	energy(Energy);
	qRate(QRate);
	biteSize(BiteSize);
	redo(Redo);
}

isg::platform_interface::production::CTrimParameters::CTrimParameters(const std::string& id, COMPAT_PASS_FUNCTION_FOR_LASER cbFunc, long Site, double Energy, long QRate, double BiteSize, bool Redo) : m_emptyStr("")
{
	sendToDebugStream("isg::platform_interface::production::CTrimParameters::CTrimParameters(const std::string& id, COMPAT_PASS_FUNCTION_FOR_LASER cbFunc, long Site, double Energy, long QRate, double BiteSize, bool Redo) : m_emptyStr("")", FUNCTION_TRACE);
	common_init(id, NULL, cbFunc);
	site(Site);
	energy(Energy);
	qRate(QRate);
	biteSize(BiteSize);
	redo(Redo);
}


isg::platform_interface::production::CTrimParameters::~CTrimParameters()
{
	sendToDebugStream("isg::platform_interface::production::CTrimParameters::~CTrimParameters()", FUNCTION_TRACE);
	if (m_argList != NULL) delete m_argList;
}

bool isg::platform_interface::production::CTrimParameters::test_lArg(long arg)
{
	sendToDebugStream("bool isg::platform_interface::production::CTrimParameters::test_lArg(long arg)", FUNCTION_TRACE);
	if (NULL == m_argList) return false;
	return m_argList->test_lArg(arg);
}

bool isg::platform_interface::production::CTrimParameters::test_dArg(long arg)
{
	sendToDebugStream("bool isg::platform_interface::production::CTrimParameters::test_dArg(long arg)", FUNCTION_TRACE);
	if (NULL == m_argList) return false;
	return m_argList->test_dArg(arg);
}

bool isg::platform_interface::production::CTrimParameters::test_sArg(long arg)
{
	sendToDebugStream("bool isg::platform_interface::production::CTrimParameters::test_sArg(long arg)", FUNCTION_TRACE);
	if (NULL == m_argList) return false;
	return m_argList->test_sArg(arg);
}


long isg::platform_interface::production::CTrimParameters::lArg(long arg)
{
	sendToDebugStream("long isg::platform_interface::production::CTrimParameters::lArg(long arg)", FUNCTION_TRACE);
	if (NULL == m_argList) return false;
	return m_argList->lArg(arg);
}

long isg::platform_interface::production::CTrimParameters::lArg(long arg, long value)
{
	sendToDebugStream("long isg::platform_interface::production::CTrimParameters::lArg(long arg, long value)", FUNCTION_TRACE);
	if (NULL == m_argList) return false;
	return m_argList->lArg(arg, value);
}

double isg::platform_interface::production::CTrimParameters::dArg(long arg)
{
	sendToDebugStream("double isg::platform_interface::production::CTrimParameters::dArg(long arg)", FUNCTION_TRACE);
	if (NULL == m_argList) return false;
	return m_argList->dArg(arg);
}

double isg::platform_interface::production::CTrimParameters::dArg(long arg, double value)
{
	sendToDebugStream("double isg::platform_interface::production::CTrimParameters::dArg(long arg, double value)", FUNCTION_TRACE);
	if (NULL == m_argList) return false;
	return m_argList->dArg(arg, value);
}


const std::string& isg::platform_interface::production::CTrimParameters::sArg(long arg)
{
	sendToDebugStream("const std::string& isg::platform_interface::production::CTrimParameters::sArg(long arg)", FUNCTION_TRACE);
	if (NULL == m_argList) return m_emptyStr;
	return m_argList->sArg(arg);
}

const std::string& isg::platform_interface::production::CTrimParameters::sArg(long arg, const std::string& value)
{
	sendToDebugStream("const std::string& isg::platform_interface::production::CTrimParameters::sArg(long arg, const std::string& value)", FUNCTION_TRACE);
	if (NULL == m_argList) return m_emptyStr;
	return m_argList->sArg(arg, value);
}


bool isg::platform_interface::production::CTrimParameters::runCallback(void)
{
	sendToDebugStream("bool isg::platform_interface::production::CTrimParameters::runCallback(void)", FUNCTION_TRACE);
	try {
	    if (NULL != m_callback) return m_callback(*this);
		else if (NULL != m_callbackCompat) return (m_callbackCompat(m_callbackArgs) ? true : false);
	} catch (...) {}

	return false;
}
