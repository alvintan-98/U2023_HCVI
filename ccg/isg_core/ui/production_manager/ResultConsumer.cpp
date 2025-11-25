//-----------------------------------------------------------------------------
/*
 * (c) Copyright 2003-2006 Credence Systems Corporation, Inc.
 * This computer program includes Confidential, Proprietary Information
 * and is a trade secret of Credence Systems Corporation. All use, disclosure, and/or
 * reproduction is prohibited unless authorized in writing by an officer
 * of Credence Systems Corporation. All Rights Reserved.
*/
//-----------------------------------------------------------------------------

#ifdef _WINDOWS
// Make sure we have the afx versions now.
#include "stdafx.h"
#else
#include <stdlib.h>
#include <unistd.h>
#endif

#include "curi_manager.h"
#include "ResultConsumer.h"
#include "Error.h"
#ifdef _EVAL_XTOS_BUILD_
#include <ResultConsumerHelper.cpp.h>
#else
#include "ResultConsumerHelper.h"
#endif

#ifdef _DEBUG
#define new DEBUG_NEW
#endif



using namespace Sapphire::CAP;

void showSiteList(const Sapphire::lib::util::LongSeq& siteList, std::ostream& output);


void showSiteList(const Sapphire::lib::util::LongSeq& siteList, std::ostream& output)
{
	output << "Site" << ((siteList.length() > 1) ? "s : " : " : ");
	for (unsigned int i = 0; i < siteList.length(); i++) output << (long) siteList[i] << " ";
}

//-----------------------------------------------------------------------------
/*!
 *  The class implements the Result Consumer CORBA object which the Result
 *  Manager will call to send results. The constructor activates the object as
 *  a CORBA object.
 *  @par
 *  Note that the application must have initialised the Corba software
 *  (orbV->init) before constructing a CResultConsumer object.
 *  @param cap CORBA object reference of the Common Access Port
 *  @param corbaCap top-level CAP area used by this application
 *  @param poa CORBA Portable Object Adaptor needed to create a Corba servant
 */
//-----------------------------------------------------------------------------
CResultConsumer::CResultConsumer(Sapphire::CAP::CommonAccessPort_var cap,
								 Sapphire::CAP::CapArea_var corbaCap,
                                 PortableServer::POA_var poa,
								 curi_manager& cMgr,
								 long& refID)
  : m_pCorbaCap(corbaCap),
    m_pResultManager(cap->getResultManager()),
    m_poa(poa),
	m_cMgr(cMgr),
	m_resultConsumerID(refID)
{
	bool ok = false;
	try
	{
		// Activate the CORBA object for the callback interface
		m_ObjectId = m_poa->activate_object(this);
		m_ResultConsumer = _this();
		ok = true;
	}
	CATCH_TESTER_EXCEPTIONS("Error activating result consumer")

	m_subscribedDevice = false;

	if (ok)
	{
		// Subscribe to the main flow execution results - this gives
		// per-site pass/fail
		// subscribe("FlowResult:flow.Flow", "*", "*");

		// Subscribe to the device results - this gives binning
		// information (if the the test program supports it)
		subscribe("FlowResult:NODE:DEVICE:flow.Device", "*", "*");
		m_subscribedDevice = true;
	}
}

//-----------------------------------------------------------------------------
/*!
 *  Destructor.
 */
//-----------------------------------------------------------------------------
CResultConsumer::~CResultConsumer()
{
	// Do not delete this object directly! Because this object is
	// derived from RefCountServantBase, CORBA will delete it when all
	// activity on the interface has finished
}

//-----------------------------------------------------------------------------
/*!
 *  This method informs the Result Manager of the type of results that this
 *  consumer wants to receive.
 *
 *  @param Type type of result to receive
 *  @param FlowContext which part(s) of the flow to receive results for
 *  @param Site which site(s) to receive results for
 */
//-----------------------------------------------------------------------------
void CResultConsumer::subscribe(const char *ResultType, const char *FlowContext, const char *Site)
{
	try
	{
		m_pResultManager->subscribe(ResultType, m_ResultConsumer,
	                                    FlowContext, Site, true);
	}
	CATCH_TESTER_EXCEPTIONS("Error subscribing for results")
}

//-----------------------------------------------------------------------------
/*!
 *  This method informs the Result Manager that this consumer no longer wants to
 *  receive a particular type of results.
 *
 *  @param Type type of result to receive
 *  @param FlowContext which part(s) of the flow to receive results for
 *  @param Site which site(s) to receive results for
 */
//-----------------------------------------------------------------------------
void CResultConsumer::unsubscribe(const char *ResultType, const char *FlowContext, const char *Site)
{
	try
	{
		m_pResultManager->unsubscribe(ResultType, m_ResultConsumer,
	                                      FlowContext, Site);
	}
	CATCH_TESTER_EXCEPTIONS("Error unsubscribing results")
}

//-----------------------------------------------------------------------------
/*!
 *  This method destroys the result consumer.
 */
//-----------------------------------------------------------------------------
void CResultConsumer::quit(CORBA::Boolean shutdown)
{
//	Lock rcLock(m_rcCritical);
	// Unsubscribe from everything
	// unsubscribe("FlowResult:flow.Flow", "*", "*");
	// TBD: for some reason the second unsubscribe fails
	if (m_subscribedDevice) {
		m_subscribedDevice = false;
		unsubscribe("FlowResult:NODE:DEVICE:flow.Device", "*", "*");
	}

	if ( !CORBA::is_nil(m_ResultConsumer) )
	{
		try
		{
			// Deactivate the CORBA object
			m_poa->deactivate_object(m_ObjectId);
			_remove_ref();
			// NB CORBA will delete this object when all activity
			// on the interface has finished
		}
		CATCH_TESTER_EXCEPTIONS("Error deactivating result consumer")
	}
}
//-----------------------------------------------------------------------------

void CResultConsumer::handleResult(Sapphire::CAP::ResultData const & result)
{
	switch (result.elementContext)
	{
	case Sapphire::CAP::PUSH_ELEMENT:
		if ( (strcmp(result.type, "FlowResult:NODE:DEVICE:flow.Device") == 0) &&
			 (strcmp(result.element.name, "Device") == 0) ) device(result, true);
		break;
	case Sapphire::CAP::POP_ELEMENT:
	case Sapphire::CAP::POP_TO_ELEMENT:
		if ( (strcmp(result.type, "FlowResult:NODE:DEVICE:flow.Device") == 0) &&
			 (strcmp(result.element.name, "Device") == 0) )
		{
			device(result);
		}
		break;
	case Sapphire::CAP::ADD_ELEMENT:
		break;
	default:
		break;
	}
}

//-----------------------------------------------------------------------------
/*!
 *  This is an override of the base class virtual function (defined by the Corba
 *  IDL interface file), so see the base  class documentation for details.
 *  The Result Manager will call this function to send results from a Result
 *  Producer to this consumer.
 *  @par
 *  Note that the function will be executed in a thread created by CORBA.
 *  @par result the result data sent from a Result Producer
 */
//-----------------------------------------------------------------------------
void CResultConsumer::updateResult(Sapphire::CAP::ResultData const &result)
{
//	Lock lock(m_SiteDataLock);
	const std::string compactData(result.compactData);
	if ( ! compactData.empty() ) {
		// the expanded result data
		Sapphire::CAP::ResultData resultData;
		resultData.type = CORBA::string_dup(result.type); // Is this being free'd?
		resultData.elementContext = result.elementContext;
		resultData.flowContext = CORBA::string_dup(result.flowContext);
		resultData.site = result.site;

		std::string::size_type pos(0);
		while ( expandElement(compactData, resultData.element, pos) ) {
			handleResult(resultData);
		}

	} else {
		handleResult(result);
	}
}

//-----------------------------------------------------------------------------
/*!
 *  Process a result for the end of the execution of a flow
 *
 *  @param result result data generated by the test program
 */
//-----------------------------------------------------------------------------

void CResultConsumer::device(Sapphire::CAP::ResultData const &result, bool isStartDevice)
{
	CDeviceData dd(result.element, m_cMgr.errorHardBin(), m_cMgr.errorSoftBin());
	try {
		for (unsigned int i = 0; i < result.site.length(); i++) {
			long site = result.site[i];
			if (isStartDevice) { // Just tell CURI we are testing this device
				m_cMgr.rcStartTest(site);
				// m_cMgr.testingSite(site); // As we do not have the serial number, we cannot add it here...
			}
			else { // Add this result for all sites.
//				m_cMgr.setEndTest(site, dd.testDecision(), dd.softBin(), dd.hardBin(), dd.retest(), dd.softBinName(), dd.hardBinName());
				m_cMgr.rcEndTest(site, dd.testDecision(), dd.softBin(), dd.hardBin(), dd.retest(), dd.softBinName(), dd.hardBinName());
			}
		}
	} catch (...) {};
}


//-----------------------------------------------------------------------------
/*!
 *  Process a result for the end of a device
 *
 *  @param result result data generated by the test program
 */
//-----------------------------------------------------------------------------

CResultConsumer::CDeviceData::CDeviceData(Sapphire::CAP::ResultElement const & element, long hBin, long sBin)
: m_hardBinName(""), m_softBinName(""), m_hardBinType(""), m_softBinType(""), m_hardBin(hBin), m_softBin(sBin)
{
	m_retest = false;
	m_testDecision = TEST_ERROR;
	m_time_ms = 0;

	const char *tmpStr;
	try {
		int numSubElem = element.elements.length();
		for (int i = 0; i < numSubElem; i++) {
			ResultElement const & se = element.elements[i];
			std::string elemName((const char *)se.name);
			if      (elemName.compare("HardBinId") == 0) { se.value >>= tmpStr; sscanf(tmpStr, "%ld", &m_hardBin); }
			else if (elemName.compare("SoftBinId") == 0) { se.value >>= tmpStr; sscanf(tmpStr, "%ld", &m_softBin); }

			else if (elemName.compare("HardBinName") == 0) { se.value >>= tmpStr; m_hardBinName = std::string(tmpStr); } 
			else if (elemName.compare("SoftBinName") == 0) { se.value >>= tmpStr; m_softBinName = std::string(tmpStr); }  

			else if (elemName.compare("HardBinType") == 0) { se.value >>= tmpStr; m_hardBinType = std::string(tmpStr); }  
			else if (elemName.compare("SoftBinType") == 0) { se.value >>= tmpStr; m_softBinType = std::string(tmpStr); } 

			else if ((elemName.compare("StartTimeMilliSecond") == 0) || (elemName.compare("EndTimeMilliSecond") == 0)) {
				se.value >>= tmpStr;
				if (tmpStr) sscanf(tmpStr, "%I64d", &m_time_ms);
				else m_time_ms = 0;
			}

			else if (elemName.compare("TestDecision") == 0) {
				se.value >>= tmpStr; 
				if (stricmp("Pass", tmpStr) == 0) m_testDecision = TEST_PASS;
				else m_testDecision = TEST_FAIL; // if (l_tDec.compare("Fail") == 0) m_testDecision = TEST_FAIL;
			}
			else if (elemName.compare("Retest") == 0) {
				se.value >>= tmpStr; 
				if (stricmp("TRUE", tmpStr) == 0) m_retest = true;
			}
		}
	} catch (...) {}
}
