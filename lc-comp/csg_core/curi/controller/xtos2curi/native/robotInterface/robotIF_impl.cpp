#include "stdafx.h"

#include <stdio.h>
#include <time.h>
#include <process.h>

#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_types.h>
#include <cmos_curi_ctrl.h>
#include <cmos_curi_internal.h>
#include <cmos_curi_compat.h>

#include "robotIF_impl.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


// To debug with java phIF/curiInterface use:
//
// /m _XTOS_TO_CURI_INTERFACE_MUTEX_ /b _XTOS_TO_CURI_INTERFACE_INTERNAL_SEND_MESSAGE_BRIDGE_


// Using for exception reporting...
bool shortForm = false;

void handle_exceptions(CMOS_CURI_exception & e, const char *funcName, const char *fileName = __FILE__, int32_t line = __LINE__);
void handle_invoke_token(CMOS_CURI_token & e, const char *funcName, const char *fileName = __FILE__, int32_t line = __LINE__);
int getEvent(InterfaceControlEvent inEvt);
void handle_invokeReturn(const commandSequence &cs, NS_IF::commandSequence_var &result, std::ofstream& m_dbgStream);


/******* FUNCTION *************************************************************\
*
*    FUNCTION   :
*
*    PURPOSE    :
*    
*    INPUTS     : 
*
*    RETURNS    :
*
*    EXCEPTIONS :
*
*    IDL        :
*
*    IDL Info   :
*
*    REMARKS    :
*
*    EXAMPLE    :
*
\******************************************************************************/

void handle_exceptions(CMOS_CURI_exception & e, const char *funcName, const char *fileName, int32_t line)
{
	if (e.isFatal()) {
		//			throw com::credence::apps::isg::longForm(e.isFatal(), e.type(), CORBA::string_dup(e.usrMsg()), CORBA::string_dup(e.file()), CORBA::string_dup(e.funcID()), line);
		throw com::credence::apps::isg::longForm(e.isFatal(), e.type(), e.usrMsg().c_str(), e.file().c_str(), e.funcID().c_str(), line);
	}
	else {
		if (shortForm)
			throw com::credence::apps::isg::shortForm(e.type());
		else
			//			throw com::credence::apps::isg::longForm(e.isFatal(), e.type(), CORBA::string_dup(e.usrMsg()), CORBA::string_dup(fileName), CORBA::string_dup(funcName), line);
			throw com::credence::apps::isg::longForm(e.isFatal(), e.type(), e.usrMsg().c_str(), fileName, funcName, line);
	}
}

/******* FUNCTION *************************************************************\
*
*    FUNCTION   :
*
*    PURPOSE    :
*    
*    INPUTS     : 
*
*    RETURNS    :
*
*    EXCEPTIONS :
*
*    IDL        :
*
*    IDL Info   :
*
*    REMARKS    :
*
*    EXAMPLE    :
*
\******************************************************************************/

void handle_invokeReturn(const commandSequence &cs, NS_IF::commandSequence_var &result, std::ofstream& m_dbgStream)
{
	int i;
	result = new NS_IF::commandSequence;
	result->length(cs.size());
	
	commandSequence::const_iterator iter;
	for (iter = cs.begin(), i = 0; iter != cs.end(); iter++, i++) {
		result[i].evt = getEvent((*iter).evt());
		result[i].tokenID = (*iter).tokenID();
		result[i].cmd = CORBA::string_dup((*iter).cmd().c_str());
		result[i].cmdResponse = CORBA::string_dup((*iter).cmdResponse().c_str());
		
		const _TIMEVAL_ &tStamp = iter->timeStamp();
		result[i].eventTime.tv_sec = tStamp.tv_sec;
		result[i].eventTime.tv_usec = tStamp.tv_usec;
		
		const _TIMEVAL_ &tRun = iter->runTime();
		result[i].markTime.tv_sec = tRun.tv_sec;
		result[i].markTime.tv_usec = tRun.tv_usec;

		// Hard coding for the moment....
		result[i].referenceCounter = iter->referenceCounter();
		result[i].referenceNumber = iter->referenceNumber();
		result[i].referenceBoolean = false;

#ifdef DEBUG
		if (m_dbgStream.is_open()) {
			m_dbgStream << "    " << (*iter).evt() << " : ";
			m_dbgStream << (*iter).cmd().c_str() << " : ";
			m_dbgStream << (*iter).cmdResponse().c_str() << std::endl;
		}

#endif
	}
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : ~robotIF()
*
*    PURPOSE    : Constructor function for class
*    
*    INPUTS     : None
*
*    RETURNS    : None
*
*    EXCEPTIONS : None
*
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

//robotIF::robotIF()
//{
//}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : ~robotIF()
*
*    PURPOSE    : Destructor function for class
*    
*    INPUTS     : None
*
*    RETURNS    : None
*
*    EXCEPTIONS : None
*
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

robotIF::~robotIF()
{
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : terminate_curi_server()
*
*    PURPOSE    : Tell the interface to shutdown
*    
*    INPUTS     : Time to wait for shutdown signal
*
*    RETURNS    : None
*
*    EXCEPTIONS : None
*
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/
#if 1
void _startTimeout(PVOID param)
#else
unsigned int _startTimeout(PVOID param)
#endif
{
	int timeout = 10; // default 10 second timeout
	if (param != NULL) timeout = (int)(param); // NULL all represents a timeout of 0 or default

	if (timeout < 0) timeout = 10; // Just make sure.

	Sleep(timeout*1000);


	exit(0); // Will replace with better orb shutdown routine later.

#if 1
	_endthread();
#else
	return 0;
#endif

}


void robotIF::terminate_curi_server(int timeToShutdown)
{
#ifdef DEBUG
   	if (m_dbgStream.is_open()) m_dbgStream << "terminate_curi_server " << timeToShutdown << std::endl;
#endif

	int tmo = timeToShutdown;


#if 1
	_beginthread(_startTimeout, 0, (void *)tmo);
#else
	_beginthreadex(NULL, 0, _startTimeout, (void *)tmo, 0, NULL);
#endif

}


/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : setL()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token : Lookup reference of variable to set
*                 value : value to set
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
*
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/


void robotIF::setL(const char *token, CORBA::Long value)
{
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "setL : " << token << " : " << value << std::endl;
#endif
	
	try {
		isg_set(token, (int32_t) value);
	}
	catch (CMOS_CURI_exception &  e) {
		handle_exceptions(e, "setL");
	}
	catch (...) {} // Should not get here...
	
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : setL_site()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*                 value    : value to set
*                 site     : Site to set the value, it is upto the
*                            native interface to decide if site resolution is
*                            allowed
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

void robotIF::setL_site(const char *token, CORBA::Long value, CORBA::Long site)
{
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "setL Site : " << token << " : " << value << " : " << site << std::endl;
#endif
	
	try {
		isg_set(token, (int32_t) value, (int32_t) site);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "setL_site", __FILE__, __LINE__);
	}
	catch (...) {} // Should not get here...
}



/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : setL_siteList()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*                 value    : value to set
*                 siteList : List of sites to set the value, it is upto the
*                            native interface to decide if site resolution is
*                            allowed
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

void robotIF::setL_siteList(const char *token, CORBA::Long value, const NS_IF::siteArray& siteList)
{

#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "setL SiteList : " << token << " : " << value << std::endl;
#endif
	

	int saLen = siteList.length();
	if (saLen < 1) { // No sites set, report this
		CMOS_CURI_exception e("void robotIF::setL_siteList(const char *token, CORBA::Long value, const NS_IF::siteArray& siteList)", __FILE__, __LINE__);
		e.errorType(false, ILLIGAL_SITE, __LINE__);
		handle_exceptions(e, "setL_siteList");
		return;
	}
	
	int i;
	
	i2iMap iim;
	for (i = 0; i < saLen; i++) iim[i] = siteList[i];
	
	
	i2iMap::iterator iter;
	
	for (iter = iim.begin(); (iter != iim.end()); iter++ ) {
		i = (*iter).second;
		int b = i;
	}
	
	try {
		isg_set(token, (int32_t) value, iim);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "setL_siteList", __FILE__, __LINE__);
	}
	catch (...) {} // Should not get here...
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : setS()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*                 value    : value to set
*                 siteList : List of sites to set the value, it is upto the
*                            native interface to decide if site resolution is
*                            allowed
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

void robotIF::setS(const char *token, const char *value)
{
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "setS : " << token << " : " << value << std::endl;
#endif
	
	try {
		isg_set(token, value);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "setS", __FILE__, __LINE__);
	}
	catch (...) {} // Should not get here...
	
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : setS_site()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*                 value    : value to set
*                 site     : Site to set the value, it is upto the
*                            native interface to decide if site resolution is
*                            allowed
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

void robotIF::setS_site(const char *token, const char *value, CORBA::Long site)
{
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "setS Site : " << token << " : " << value << " : " << site << std::endl;
#endif
	
	try {
		isg_set(token, value, (int32_t) site);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "setS_site", __FILE__, __LINE__);
	}
	catch (...) {} // Should not get here...
	
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : setS_siteList()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*                 value    : value to set
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

void robotIF::setS_siteList(const char *token, const char *value, const NS_IF::siteArray& siteList)
{
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "setS SiteList : " << token << " : " << value << std::endl;
#endif
	
	int saLen = siteList.length();
	if (saLen < 1) { // No sites set, report this
		CMOS_CURI_exception e("void robotIF::setS_siteList(const char *token, const char *value, const NS_IF::siteArray& siteList)", __FILE__, __LINE__);
		e.errorType(false, ILLIGAL_SITE, __LINE__);
		handle_exceptions(e, "setS_siteList");
		return;
	}
	
	int i;
	
	
	i2iMap iim;
	for (i = 0; i < saLen; i++) {
		int a = siteList[i];
		iim[i] = siteList[i];
	}
	
	try {
		isg_set(token, value, iim);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "setS_siteList", __FILE__, __LINE__);
	}
	catch (...) {} // Should not get here...
	
}


/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : getS()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*
*    RETURNS    : String value of token, Empty string "" if error
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

char* robotIF::getS(const char *token)
{

#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "GetS : " << token << " : ";
#endif
	

	std::string retStr;
	
	try { 
		retStr = isg_get(token);
	}
	catch (CMOS_CURI_exception& e) {
#ifdef DEBUG
		if (m_dbgStream.is_open()) m_dbgStream << "Sent to exception handler" << std::endl;
#endif
		
		handle_exceptions(e, "getS", __FILE__, __LINE__);
		retStr = "";
	}
	catch (...) {} // Should not get here...
	
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << retStr.c_str() << std::endl;
#endif
	
	
	return CORBA::string_dup((const char *)retStr.c_str());
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : getS_site()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*
*    RETURNS    : String value of token, Empty string "" if error
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

char* robotIF::getS_site(const char *token, CORBA::Long site)
{
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "GetS Site : " << token << " : " << site << " : ";
#endif
	std::string retStr;
	
	try { 
		retStr = isg_get(token, (int32_t) site);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "getS_site", __FILE__, __LINE__);
		retStr = "";
	}
	catch (...) {} // Should not get here...
	
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << retStr.c_str() << std::endl;
#endif
	
	return CORBA::string_dup((const char *)retStr.c_str());
}


/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : getS_allSites()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*
*    RETURNS    : Array of Strings for value of token, Empty array if error
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/


NS_IF::siteStrArray* robotIF::getS_allSites(const char *token)
{
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "GetS allSites: " << token << std::endl;
#endif

	int nLen = 0, i = 0;
	NS_IF::siteStrArray_var result;
	
	try {
		const int2Str &sa = isg_get_allSites(token);  // Prevent copy in return by reference
		nLen = sa.size();
		result = new NS_IF::siteStrArray;
		result->length(nLen);
		
		int2Str::const_iterator iter;
		for (iter = sa.begin(), i = 0; iter != sa.end(); iter++, i++) {
			result[i].siteNumber = (*iter).first;
			result[i].str = CORBA::string_dup((*iter).second.c_str());
		}
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "getS_allSites", __FILE__, __LINE__);
	}
	catch (...) {} // Should not get here...
	
	return result._retn();
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : getS_siteList()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*                 siteList : List of sites to set the value, it is upto the
*                            native interface to decide if site resolution is
*                            allowed
*
*    RETURNS    : Array of Strings for value of token, Empty array if error
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/


NS_IF::siteStrArray* robotIF::getS_siteList(const char *token, const NS_IF::siteArray& siteList)
{
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "GetS siteList: " << token << std::endl;
#endif

	
	int saLen = siteList.length();
	if (saLen < 1) { return getS_allSites(token); }
	
	NS_IF::siteStrArray_var result;
	
	int nLen = 0, i = 0;
	
	i2iMap iim;
	
	
	for (i = 0; i < saLen; i++) iim[i] = siteList[i];
	
	try {
		const int2Str &sa = isg_get(token, iim); // Prevent copy in return by reference
		result = new NS_IF::siteStrArray;
		result->length(sa.size());
		
		int2Str::const_iterator iter;
		for (iter = sa.begin(), i = 0; iter != sa.end(); iter++, i++) {
			result[i].siteNumber = (*iter).first;
			result[i].str = CORBA::string_dup((*iter).second.c_str());
		}
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "getS_siteList", __FILE__, __LINE__);
	}
	catch (...) {} // Should not get here...
	
	
	return result._retn();
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : getSarray()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

NS_IF::strArray* robotIF::getSarray(const char* token)
{
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "GetSarray: " << token << std::endl;
#endif


	NS_IF::strArray_var result;
	
	try {
		const strArray & sa = isg_getSarray(token);
		result = new NS_IF::strArray;
		int saSize = sa.size();
		result->length(saSize);
		strArray::const_iterator iter;
		int i;
		for (iter = sa.begin(), i = 0; iter != sa.end(); iter++, i++) {
			result[i] = CORBA::string_dup((*iter).c_str());
		}
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "getSarray", __FILE__, __LINE__);
	}
	catch (...) {} // Should not get here...
	
	return result._retn();
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : getSarray_site()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*                 site     : Site to get the value, it is upto the
*                            native interface to decide if site resolution is
*                            allowed
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

NS_IF::strArray* robotIF::getSarray_site(const char* token, CORBA::Long site)
{
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "GetSarray site: " << token << " : " << site << std::endl;
#endif


	NS_IF::strArray_var result;
	
	try {
		const strArray & sa = isg_getSarray(token, (int32_t) site);
		result = new NS_IF::strArray;
		int saSize = sa.size();
		result->length(saSize);
		strArray::const_iterator iter;
		int i;
		for (iter = sa.begin(), i = 0; iter != sa.end(); iter++, i++) {
			result[i] = CORBA::string_dup((*iter).c_str());
		}
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "getSarray_site", __FILE__, __LINE__);
	}
	catch (...) {} // Should not get here...
	
	return result._retn();
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : getSarray_siteList()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*                 siteList : List of sites to set the value, it is upto the
*                            native interface to decide if site resolution is
*                            allowed
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/


NS_IF::siteStrsArray* robotIF::getSarray_siteList(const char* token, const NS_IF::siteArray& siteList)
{
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "GetSarray siteList: " << token << std::endl;
#endif

	int saLen = siteList.length();
	if (saLen < 1) { 
		CMOS_CURI_exception e("getSarray_siteList", __FILE__, __LINE__);
		e.errorType(true, ILLIGAL_SITE, __LINE__, "Bad site list passed");
		handle_exceptions(e, "getSarray_siteList");
	}
	
	int i = 0;
	i2iMap iim;
	for (i = 0; i < saLen; i++) iim[i] = siteList[i];
	
	NS_IF::siteStrsArray_var result;
	
	try {
		const strArrayMap & sa = isg_getSarray(token, iim);
		int saSize = sa.size();
		result = new NS_IF::siteStrsArray;
		result->length(saSize);
		
		strArrayMap::const_iterator iter;
		for (iter = sa.begin(), i = 0; iter != sa.end(); iter++, i++) {
			result[i].siteNumber = (*iter).first;
			NS_IF::strArray_var strA = new NS_IF::strArray;
			const strArray &seqA = (*iter).second;
			strA->length(seqA.size());
			strArray::const_iterator strIter;
			int j;
			for (strIter = seqA.begin(), j = 0; strIter != seqA.end(); strIter++, j++) {
				strA[j] = CORBA::string_dup((*strIter).c_str());
			}
			result[i].strList = strA;
		}
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "getSarray_siteList", __FILE__, __LINE__);
	}
	catch (...) {} // Should not get here...
	
	return result._retn();
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : getSarray_allSites()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*
*    RETURNS    : Strings linked to reference token for all sites.
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

NS_IF::siteStrsArray* robotIF::getSarray_allSites(const char* token)
{
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "GetSarray allSites: " << token << std::endl;
#endif

	int i = 0;
	NS_IF::siteStrsArray_var result;
	
	try {
		const strArrayMap & sa = isg_getSarray_allSites(token);
		int saSize = sa.size();
		result = new NS_IF::siteStrsArray;
		result->length(saSize);
		
		strArrayMap::const_iterator iter;
		for (iter = sa.begin(), i = 0; iter != sa.end(); iter++, i++) {
			result[i].siteNumber = (*iter).first;
			NS_IF::strArray_var strA = new NS_IF::strArray;
			const strArray &seqA = (*iter).second;
			strA->length(seqA.size());
			strArray::const_iterator strIter;
			int j;
			for (strIter = seqA.begin(), j = 0; strIter != seqA.end(); strIter++, j++) {
				strA[j] = CORBA::string_dup((*strIter).c_str());
			}
			result[i].strList = strA;
		}
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "getSarray_allSites", __FILE__, __LINE__);
	}
	catch (...) {} // Should not get here...
	
	return result._retn();
}




/******* FUNCTION *************************************************************\
*
*    FUNCTION   :
*
*    PURPOSE    :
*    
*    INPUTS     : 
*
*    RETURNS    :
*
*    EXCEPTIONS :
*
*    IDL        :
*
*    IDL Info   :
*
*    REMARKS    :
*
*    EXAMPLE    :
*
\******************************************************************************/

int getEvent(InterfaceControlEvent inEvt)
{
	switch (inEvt) {
	case STARTUP_EQUIPMENT:            return com::credence::apps::isg::interfaceControl::invokeFlags::START_EQUIPMENT;
	case START_LOT:                    return com::credence::apps::isg::interfaceControl::invokeFlags::START_LOT;
	case START_SUB_LOT:                return com::credence::apps::isg::interfaceControl::invokeFlags::START_SUB_LOT;
	case START_MAP:                    return com::credence::apps::isg::interfaceControl::invokeFlags::START_MAP;
	case START_DEVICE:                 return com::credence::apps::isg::interfaceControl::invokeFlags::START_DEVICE;
	case END_DEVICE:                   return com::credence::apps::isg::interfaceControl::invokeFlags::END_DEVICE;
	case END_MAP:                      return com::credence::apps::isg::interfaceControl::invokeFlags::END_MAP;
	case END_SUB_LOT:                  return com::credence::apps::isg::interfaceControl::invokeFlags::END_SUB_LOT;
	case END_LOT:                      return com::credence::apps::isg::interfaceControl::invokeFlags::END_LOT;
	case SHUTDOWN_EQUIPMENT:           return com::credence::apps::isg::interfaceControl::invokeFlags::END_EQUIPMENT;
	case NOT_SUPPORTED:                return com::credence::apps::isg::interfaceControl::invokeFlags::NOT_SUPPORTED;
	case MAP_INFO_AVAILABLE:           return com::credence::apps::isg::interfaceControl::invokeFlags::MAP_INFO_AVAILABLE;
	case COMMAND_INVOKED:              return com::credence::apps::isg::interfaceControl::invokeFlags::COMMAND_INVOKED;
	case DATALOG_UPDATE:               return com::credence::apps::isg::interfaceControl::invokeFlags::DATALOG_UPDATE;
	case INFORMATION_UPDATE_AVAILABLE: return com::credence::apps::isg::interfaceControl::invokeFlags::INFORMATION_UPDATE_AVAILABLE;
	case CURRENT_STATE:                return com::credence::apps::isg::interfaceControl::invokeFlags::CURRENT_STATE;
		
	default: return com::credence::apps::isg::interfaceControl::invokeFlags::NOT_SUPPORTED;
	}
	
	return com::credence::apps::isg::interfaceControl::invokeFlags::NOT_SUPPORTED;
}

/******* FUNCTION *************************************************************\
*
*    FUNCTION   :
*
*    PURPOSE    :
*    
*    INPUTS     : 
*
*    RETURNS    :
*
*    EXCEPTIONS :
*
*    IDL        :
*
*    IDL Info   :
*
*    REMARKS    :
*
*    EXAMPLE    :
*
\******************************************************************************/

void handle_invoke_token(CMOS_CURI_token & e, const char *funcName, const char *fileName, int32_t line)
{
#if 0 // For reference only, will replace with real code later.
	if (e.isFatal()) {
		throw com::credence::apps::isg::longForm(e.isFatal(), e.type(), CORBA::string_dup(e.usrMsg()), CORBA::string_dup(e.file()), CORBA::string_dup(e.funcID()), line);
	}
	else {
		if (shortForm)
			throw com::credence::apps::isg::shortForm(e.type());
		else
			throw com::credence::apps::isg::longForm(e.isFatal(), e.type(), CORBA::string_dup(e.usrMsg()), CORBA::string_dup(fileName), CORBA::string_dup(funcName), line);
	}
#endif
}


/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : invoke()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*                 value    : value to set
*                 siteList : List of sites to set the value, it is upto the
*                            native interface to decide if site resolution is
*                            allowed
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
IDL return type information:

  enum InterfaceControlEvent {
		START_LOT,
		START_SUB_LOT,
		START_MAP,
		START_DEVICE,
		END_DEVICE,
		END_MAP,
		END_SUB_LOT,
		END_LOT,
		NOT_SUPPORTED,
		MAP_INFO_AVAILABLE,
		COMMAND_INVOKED,
		CURRENT_STATE
		};
		
		  struct invokeReturn {
		  InterfaceControlEvent evt;
		  string cmd;
		  string cmdResponse;
		  long timeStamp;
		  long completeTime;
		  };
		  
			typedef sequence<invokeReturn> commandSequence;
			* 
			*    REMARKS    : None 
			*
			*    EXAMPLE    : None
			*
\******************************************************************************/

// enum InterfaceControlEvent 
// { START_LOT, START_SUB_LOT, START_MAP, START_DEVICE, 
//   END_DEVICE, END_MAP, END_SUB_LOT, END_LOT, NOT_SUPPORTED, 
//   MAP_INFO_AVAILABLE, COMMAND_INVOKED, CURRENT_STATE };


NS_IF::commandSequence* robotIF::invoke(const char* token)
{
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "Invoke : " << token << std::endl;
#endif

	NS_IF::commandSequence_var result;
	
	int nLen = 0, i = 0;
	
	try { 
		handle_invokeReturn(isg_invoke(token), result, m_dbgStream);
	}
	catch (CMOS_CURI_token& e) {
		handle_invoke_token(e, "invoke", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "invoke", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown e) {
		handle_invokeReturn(isg_get_commandSequence(), result, m_dbgStream);
		 // Tell to terminate in 20 seconds, this should allow any
		 // commands to be returned safely.
		terminate_curi_server(20);
		exit(0);
	}
	catch (...) {} // Should not get here...
	
	return result._retn();
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : invoke_site()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*                 value    : value to set
*                 siteList : List of sites to set the value, it is upto the
*                            native interface to decide if site resolution is
*                            allowed
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

NS_IF::commandSequence* robotIF::invoke_site(const char* token, CORBA::Long site)
{
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "Invoke site : " << token << " : " << site << std::endl;
#endif
	NS_IF::commandSequence_var result;
	
	int nLen = 0, i = 0;
	
	try { 
		handle_invokeReturn(isg_invoke(token, (int32_t) site), result, m_dbgStream);
	}
	catch (CMOS_CURI_token& e) {
		handle_invoke_token(e, "invoke_site", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "invoke_site", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown e) {
		handle_invokeReturn(isg_get_commandSequence(), result, m_dbgStream);
		 // Tell to terminate in 20 seconds, this should allow any
		 // commands to be returned safely.
		terminate_curi_server(20);
		exit(0);
	}
	catch (...) {} // Should not get here...
	
	return result._retn();
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : invoke_siteList()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*                 value    : value to set
*                 siteList : List of sites to set the value, it is upto the
*                            native interface to decide if site resolution is
*                            allowed
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

NS_IF::commandSequence* robotIF::invoke_siteList(const char* token, const NS_IF::siteArray& siteList)
{
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "Invoke siteList : " << token << std::endl;
#endif
	int saLen = siteList.length();
	if (saLen < 1) { 
		CMOS_CURI_exception e("invoke_siteList", __FILE__, __LINE__);
		e.errorType(true, ILLIGAL_SITE, __LINE__, "Bad site list passed");
		handle_exceptions(e, "invoke_siteList");
	}
	
	
	int i = 0;
	i2iMap iim;
	for (i = 0; i < saLen; i++) iim[i] = siteList[i];
	
	
	NS_IF::commandSequence_var result;
	
	try { 
		handle_invokeReturn(isg_invoke(token, iim), result, m_dbgStream);
	}
	catch (CMOS_CURI_token& e) {
		handle_invoke_token(e, "invoke_siteList", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "invoke_siteList", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown e) {
		handle_invokeReturn(isg_get_commandSequence(), result, m_dbgStream);
		 // Tell to terminate in 20 seconds, this should allow any
		 // commands to be returned safely.
		terminate_curi_server(20);
		exit(0);
	}
	catch (...) {} // Should not get here...
	
	return result._retn();
}



/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : invoke_param()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*                 value    : value to set
*                 siteList : List of sites to set the value, it is upto the
*                            native interface to decide if site resolution is
*                            allowed
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

NS_IF::commandSequence* robotIF::invoke_param(const char* token, const char* param)
{
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "Invoke param : " << token << " : " << param << std::endl;
#endif

	NS_IF::commandSequence_var result;
	
	try { 
		handle_invokeReturn(isg_invoke(token, param), result, m_dbgStream);
	}
	catch (CMOS_CURI_token& e) {
		handle_invoke_token(e, "invoke_param", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "invoke_param", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown e) {
		handle_invokeReturn(isg_get_commandSequence(), result, m_dbgStream);
		 // Tell to terminate in 20 seconds, this should allow any
		 // commands to be returned safely.
		terminate_curi_server(20);
		exit(0);
	}
	catch (...) {} // Should not get here...
	
	return result._retn();
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : invoke_site_param()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*                 value    : value to set
*                 siteList : List of sites to set the value, it is upto the
*                            native interface to decide if site resolution is
*                            allowed
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

NS_IF::commandSequence* robotIF::invoke_site_param(const char* token, const char* param, CORBA::Long site)
{
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "Invoke site param : " << token << " : " << param << " : " << site << std::endl;
#endif

	NS_IF::commandSequence_var result;
	
	try { 
		handle_invokeReturn(isg_invoke(token, (int32_t) site), result, m_dbgStream);
	}
	catch (CMOS_CURI_token& e) {
		handle_invoke_token(e, "invoke_site_param", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "invoke_site_param", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown e) {
		handle_invokeReturn(isg_get_commandSequence(), result, m_dbgStream);
		 // Tell to terminate in 20 seconds, this should allow any
		 // commands to be returned safely.
		terminate_curi_server(20);
		exit(0);
	}
	catch (...) {} // Should not get here...
	
	return result._retn();
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : invoke_siteList_param()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*                 value    : value to set
*                 siteList : List of sites to set the value, it is upto the
*                            native interface to decide if site resolution is
*                            allowed
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

NS_IF::commandSequence* robotIF::invoke_siteList_param(const char* token, const char* param, const NS_IF::siteArray& siteList)
{
#ifdef DEBUG
	if (m_dbgStream.is_open()) m_dbgStream << "Invoke site list param : " << token << " : " << param << std::endl;
#endif

	int saLen = siteList.length();
	if (saLen < 1) { 
		CMOS_CURI_exception e("invoke_siteList_param", __FILE__, __LINE__);
		e.errorType(true, ILLIGAL_SITE, __LINE__, "Bad site list passed");
		handle_exceptions(e, "invoke_siteList");
	}
	
	
	int i = 0;
	i2iMap iim;
	for (i = 0; i < saLen; i++) iim[i] = siteList[i];
	
	
	NS_IF::commandSequence_var result;
	
	try { 
		handle_invokeReturn(isg_invoke(token, iim), result, m_dbgStream);
	}
	catch (CMOS_CURI_token& e) {
		handle_invoke_token(e, "invoke_siteList_param", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "invoke_siteList_param", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown e) {
		handle_invokeReturn(isg_get_commandSequence(), result, m_dbgStream);
		 // Tell to terminate in 20 seconds, this should allow any
		 // commands to be returned safely.
		terminate_curi_server(20);
		exit(0);
	}
	catch (...) {} // Should not get here...
	
	return result._retn();
}




/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : getSitesReady()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*                 value    : value to set
*                 siteList : List of sites to set the value, it is upto the
*                            native interface to decide if site resolution is
*                            allowed
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

NS_IF::sitesReady* robotIF::getSitesReady()
{
	NS_IF::sitesReady_var result;
	NS_IF::siteArray_var siteResult;
	NS_IF::commandSequence_var cmdResult;

	
	int i = 0;
	
	try { 
		i2iMap sa;
		handle_invokeReturn(isg_getSitesReady(sa), cmdResult, m_dbgStream);
		siteResult = new NS_IF::siteArray;
		siteResult->length(sa.size());
		
		i2iMap::iterator iter;
		for (iter = sa.begin(), i = 0; iter != sa.end(); iter++, i++) {
			siteResult[i] = (*iter).second;
		}

		result = new NS_IF::sitesReady;
		result->sites = siteResult;
		result->invokeStatus = cmdResult;

	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "getSitesReady", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown e) {
		handle_invokeReturn(isg_get_commandSequence(), cmdResult, m_dbgStream);
		 // Tell to terminate in 20 seconds, this should allow any
		 // commands to be returned safely.
		siteResult = new NS_IF::siteArray;
		siteResult->length(0);

		result = new NS_IF::sitesReady;
		result->sites = siteResult;
		result->invokeStatus = cmdResult;

		terminate_curi_server(20);
		exit(0);
	}
	catch (...) {} // Should not get here...
	
	return result._retn();
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : testingSites
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 siteList : List of sites to mark in test
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

NS_IF::commandSequence* robotIF::testingSites(const NS_IF::siteArray& siteList)
{
	int saLen = siteList.length();
	if (saLen < 1) { 
		CMOS_CURI_exception e("testingSites", __FILE__, __LINE__);
		e.errorType(true, ILLIGAL_SITE, __LINE__, "Bad site list passed");
		handle_exceptions(e, "testingSites");
	}
	
	
	int i = 0;
	i2iMap iim;
	for (i = 0; i < saLen; i++) iim[i] = siteList[i];
	
	
	NS_IF::commandSequence_var result;
	
	
	try { 
		handle_invokeReturn(isg_testingSites(iim), result, m_dbgStream);
	}
	catch (CMOS_CURI_token& e) {
		handle_invoke_token(e, "testingSites", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "testingSites", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown e) {
		handle_invokeReturn(isg_get_commandSequence(), result, m_dbgStream);
		 // Tell to terminate in 20 seconds, this should allow any
		 // commands to be returned safely.
		terminate_curi_server(20);
		exit(0);
	}
	catch (...) {} // Should not get here...
	
	return result._retn();
}


/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : testingSite
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 site : Site to mark in test
*                 serialNumber : serial number of device under test
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

NS_IF::commandSequence* robotIF::testingSite(CORBA::Long site, CORBA::Long serialNumber)
{
	NS_IF::commandSequence_var result;
	
	
	try { 
		handle_invokeReturn(isg_testingSite((int32_t) site, (int32_t) serialNumber), result, m_dbgStream);
	}
	catch (CMOS_CURI_token& e) {
		handle_invoke_token(e, "testingSite", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "testingSite", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown e) {
		handle_invokeReturn(isg_get_commandSequence(), result, m_dbgStream);
		 // Tell to terminate in 20 seconds, this should allow any
		 // commands to be returned safely.
		terminate_curi_server(20);
		exit(0);
	}
	catch (...) {} // Should not get here...
	
	return result._retn();
}


/******* FUNCTION *************************************************************\
*
*    FUNCTION   :
*
*    PURPOSE    :
*    
*    INPUTS     : 
*
*    RETURNS    :
*
*    EXCEPTIONS :
*
*    IDL        :
*
*    IDL Info   :
*
*    REMARKS    :
*
*    EXAMPLE    :
*
\******************************************************************************/


endTestStatus getEndTestStatus(int inEvt)
{
	switch (inEvt) {
	case com::credence::apps::isg::interfaceControl::testStatusFlags::TEST_PASS:    return TEST_PASS;
	case com::credence::apps::isg::interfaceControl::testStatusFlags::TEST_FAIL:    return TEST_FAIL;
	case com::credence::apps::isg::interfaceControl::testStatusFlags::TEST_OVER:    return TEST_OVER;
	case com::credence::apps::isg::interfaceControl::testStatusFlags::TEST_SKIP:    return TEST_SKIP;
		
	default: return TEST_ERROR;
	}
	
	return TEST_ERROR;
}


/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : setEndTest()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

// enum InterfaceControlEvent 
// { START_LOT, START_SUB_LOT, START_MAP, START_DEVICE, 
//   END_DEVICE, END_MAP, END_SUB_LOT, END_LOT, NOT_SUPPORTED, 
//   MAP_INFO_AVAILABLE, COMMAND_INVOKED, CURRENT_STATE };


NS_IF::commandSequence* robotIF::setEndTest(const NS_IF::binInfoArray& bins)
{
	int bLen = bins.length();
	if (bLen < 1) { 
		CMOS_CURI_exception e("setEndTest", __FILE__, __LINE__);
		e.errorType(true, ILLIGAL_SITE, __LINE__, "Bad site list passed");
		handle_exceptions(e, "setEndTest");
	}
	
	
	int i = 0;
	int curSite = 0;
	binInfoArray reBins;
	for (i = 0; i < bLen; i++) {
		binInfo bi;
		curSite = bi.siteNumber = bins[i].siteNumber;
		bi.status = getEndTestStatus(bins[i].status);
		bi.hardBin = bins[i].hardBin;
		bi.softBin = bins[i].softBin;
		bi.retest = (bins[i].retest == 0 ? false : true);
		bi.hardBinID = bins[i].hardBinName;
		bi.softBinID = bins[i].softBinName;
		reBins[curSite] = bi;
	}
	
	
	NS_IF::commandSequence_var result;
	
	
	try { 
		handle_invokeReturn(isg_setEndTest(reBins), result, m_dbgStream);
	}
	catch (CMOS_CURI_token& e) {
		handle_invoke_token(e, "setEndTest", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "setEndTest", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown e) {
		handle_invokeReturn(isg_get_commandSequence(), result, m_dbgStream);
		 // Tell to terminate in 20 seconds, this should allow any
		 // commands to be returned safely.
		terminate_curi_server(20);
		exit(0);
	}
	catch (...) {} // Should not get here...
	
	return result._retn();
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : setEndTestSite()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/


NS_IF::commandSequence* robotIF::setEndTestSite(CORBA::Long site, CORBA::Long status, CORBA::Long softBin, CORBA::Long hardBin, CORBA::Boolean retest, const char* softBinName, const char* hardBinName)
{
	NS_IF::commandSequence_var result;
	
	
	try { 
		handle_invokeReturn(isg_setEndTest((int32_t)site, (endTestStatus)status, (int32_t)softBin, (int32_t)hardBin, (bool)retest, softBinName, hardBinName), result, m_dbgStream);
	}
	catch (CMOS_CURI_token& e) {
		handle_invoke_token(e, "setEndTestSite", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "setEndTestSite", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown e) {
		handle_invokeReturn(isg_get_commandSequence(), result, m_dbgStream);
		 // Tell to terminate in 20 seconds, this should allow any
		 // commands to be returned safely.
		terminate_curi_server(20);
		exit(0);
	}
	catch (...) {} // Should not get here...
	
	return result._retn();
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : getMapInfo()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*                 value    : value to set
*                 siteList : List of sites to set the value, it is upto the
*                            native interface to decide if site resolution is
*                            allowed
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

NS_IF::mapInfoArray* robotIF::getMapInfo(const NS_IF::siteArray& siteList)
{
	int saLen = siteList.length();
	if (saLen < 1) { 
		CMOS_CURI_exception e("getMapInfo", __FILE__, __LINE__);
		e.errorType(true, ILLIGAL_SITE, __LINE__, "Bad site list passed");
		handle_exceptions(e, "getMapInfo");
	}
	
	
	int i = 0;
	i2iMap iim;
	for (i = 0; i < saLen; i++) iim[i] = siteList[i];
	
	
	NS_IF::mapInfoArray_var result;
	
	
	try { 
		
		const mapInfoArray &mi = isg_getMapCoOrdinates(iim); // Prevent copy in return by reference
		result = new NS_IF::mapInfoArray;
		result->length(mi.size());
		
		mapInfoArray::const_iterator iter;
		for (iter = mi.begin(), i = 0; iter != mi.end(); iter++, i++) {
			result[i].siteNumber = (*iter).siteNumber;
			result[i].x = (*iter).x;
			result[i].y = (*iter).y;
			result[i].z = (*iter).z;
		}
	}
	catch (CMOS_CURI_token& e) {
		handle_invoke_token(e, "getMapInfo", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "getMapInfo", __FILE__, __LINE__);
	}
	catch (...) {} // Should not get here...
	
	return result._retn();
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : setTesterSiteInfo()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*                 value    : value to set
*                 siteList : List of sites to set the value, it is upto the
*                            native interface to decide if site resolution is
*                            allowed
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

void robotIF::setTesterSiteInfo(const NS_IF::siteInfoArray& testerSiteInfo)
{
	int bLen = testerSiteInfo.length();
	if (bLen < 1) { 
		CMOS_CURI_exception e("setTesterSiteInfo", __FILE__, __LINE__);
		e.errorType(true, ILLIGAL_SITE, __LINE__, "Bad siteInfo list passed");
		handle_exceptions(e, "setTesterSiteInfo");
	}
	
	
	int i = 0;
	siteInfoArray reInfo;
	reInfo.clear();
	
	for (i = 0; i < bLen; i++) {
		siteInfo si(testerSiteInfo[i].siteNumber, testerSiteInfo[i].asyncID, testerSiteInfo[i].syncID, testerSiteInfo[i].deviceNumber);
		reInfo.push_back(si);
	}
	
	
	try { 
		isg_setTesterSiteInfo(reInfo);  // Prevent copy in return by reference
	}
	catch (CMOS_CURI_token& e) {
		handle_invoke_token(e, "setTesterSiteInfo", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "setTesterSiteInfo", __FILE__, __LINE__);
	}
	catch (...) {} // Should not get here...
	
}

/******* CLASS: robotIF ********************************************************\
*
*    FUNCTION   : getSiteInfo()
*
*    PURPOSE    : Pass through function from CORBA interface to native interface
*    
*    INPUTS     : 
*                 token    : Lookup reference of variable to set
*                 value    : value to set
*                 siteList : List of sites to set the value, it is upto the
*                            native interface to decide if site resolution is
*                            allowed
*
*    RETURNS    : None
*
*    EXCEPTIONS : Basic - Thrown if it is a new token.
*
*    IDL        : implements robotInterface.idl
*
*    IDL Info   :
* 
*    REMARKS    : None 
*
*    EXAMPLE    : None
*
\******************************************************************************/

NS_IF::siteInfoArray* robotIF::getSiteInfo(const NS_IF::siteArray& siteList)
{
	int saLen = siteList.length();
	if (saLen < 1) { 
		CMOS_CURI_exception e("getSiteInfo", __FILE__, __LINE__);
		e.errorType(true, ILLIGAL_SITE, __LINE__, "Bad site list passed");
		handle_exceptions(e, "getSiteInfo");
	}
	
	
	int i = 0;
	i2iMap iim;
	for (i = 0; i < saLen; i++) iim[i] = siteList[i];
	
	NS_IF::siteInfoArray_var result;
	
	
	try { 
		
		const siteInfoArray &si = isg_getSiteInfo(iim); // Prevent copy in return by reference
		result = new NS_IF::siteInfoArray;
		result->length(si.size());
		
		siteInfoArray::const_iterator iter;
		for (iter = si.begin(), i = 0; iter != si.end(); iter++, i++) {
			result[i].siteNumber = (*iter).siteNumber;
			result[i].asyncID = (*iter).asyncID;
			result[i].syncID = (*iter).syncID;
			result[i].deviceNumber = (*iter).deviceNumber;
		}
	}
	catch (CMOS_CURI_token& e) {
		handle_invoke_token(e, "getSiteInfo", __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception& e) {
		handle_exceptions(e, "getSiteInfo", __FILE__, __LINE__);
	}
	catch (...) {} // Should not get here...
	
	return result._retn();
}
