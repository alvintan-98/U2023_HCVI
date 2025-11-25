
/*************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <boost/lexical_cast.hpp>

#include "RFNH_Check_Timestamp.h"
#include "RFNHCheckTestIDRegistry.h"
#include "UnisonDlog.h"
#include "UDSDiagSupport.h"         // for DiagSupportLib
#include "rf/rfnh/DetectorCalfactor.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;

namespace {

	// Show additional information in the dataviewer window,
	// if the environment variable is set to non-zero
	bool debugPrint()
	{
		// static causes local variable to be "set on first call".
		// After first call, change this variable in the debugger
		static bool debug_enable = (getenv("LTXC_DEBUG_RFHF_CHECK") != 0);
		return debug_enable;
	}

}


void RFNH_Check_Timestamp::InitParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "RFNH_Check_Timestamp::InitParams(const utl_IPinML& iPins)" << std::endl; 
}

void RFNH_Check_Timestamp::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "RFNH_Check_Timestamp::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

LTXC::DCVAPI::DiagStatus RFNH_Check_Timestamp::Execute(const utl_IPinML& iPins)
{
	bool dlogPassed=true;
	using namespace UTL;
	using namespace std;
	if (debugPrint()) std::cout << "RFNH_Check_Timestamp::Execute()" << std::endl;
	
	static DCV::UnisonDlog* pDatalogger;
	pDatalogger->useRegistry(localRegistry);
	pDatalogger->DLogTestTitle("RFNH Check Cal Timestamp");

	int previousSlot = -1;
	for (utl_IPinMLIter iPinItr=iPins.Begin(); !iPinItr.End(); ++iPinItr) {
		int slot = (*iPinItr).GetBoardSlot();
		if (slot == previousSlot)
			continue;
		previousSlot = slot;
		Core::TesterBus::InstrumentTable &instTable = Core::TesterBus::InstrumentTable::getInstrumentTable();
		Core::Instrument *instr = instTable.getInstrument(slot);
		if (!instr) {
			COSMOS_THROW(Cosmos::RuntimeError, "no Core::Instrument found for slot ",
				boost::lexical_cast<std::string>(slot)); 
			return DCVAPI::DIAGSTATUS_FAIL;
		}
		const Core::InstrumentInfo & instrInfo = instr->getInstrInfo();
		const Core::InstrumentId & instrId = instrInfo.getId();
		const std::string &serial = instrId.serialNum();


		// Read cal interval from XML
		int calInterval=0;  // cal interval in hours
		DiagSupportLib::GetTaskParameter("CalInterval", calInterval, 0/*default*/);
		//time_t startTime;
		time_t stopTime;
		std::string filepathname  = "/opt/ltx/testers/";
		char *testerName = getenv("LTX_TESTER");
		if (testerName == 0) {
			COSMOS_THROW(Cosmos::RuntimeError, "RFNH_Check_Timestamp: ",
				"environment variable LTX_TESTER is undefined."); 
		}
		filepathname += testerName ;
		filepathname += "/calfiles/NightHawk_Calfactors_Factory_SN";
		filepathname += serial;
		filepathname += ".cal";
		{
			// Read last-calibrated date from RFNH instrument.
			// Adapted from NhcMainWindow.cpp.
			std::unique_ptr<NightHawkCalTable> caltable(new NightHawkCalTable);

			caltable->ReadFromFile(filepathname);
			//startTime = caltable->GetStartTime();
			stopTime = caltable->GetStopTime();
		}

		// get current date from Linux OS
		time_t currentTime;
		time(&currentTime);
		// Subtract lastCalDate from today's date and convert to hours.
		double elapsed = difftime(currentTime, stopTime) / 3600.0;
		// is cal expired?
		bool calExpired = false;
		if (elapsed > static_cast<double>(calInterval)) {
			calExpired = true;
		}

		char buff[2048];
		if (calExpired) {
			pDatalogger->DLogFailMessage(slot, 0 /*channel*/, 0 /*testId*/,
				"RFNH Calibration has expired.  Last cal was ", ctime_r(&stopTime, buff));
		}
		else {
			pDatalogger->DLogPassMessage(slot, 0 /*channel*/, 0 /*testId*/,
				"RFNH Calibration is current.  Last cal was ", ctime_r(&stopTime, buff));
		}

		// Override the timestamp for data to be written to PDB.
		// By default written time is the time returned by time() system function.
        // Instead of the current task execution time, store the calibration
        // time for this task.  This is used for cal expiration checking (see
        // UTLDriverManager.cpp).
		pDatalogger->setResultTime(DiagSupportAPI::GetInternalName(), slot, stopTime);
	}

	// Always return pass:  the DCV infrastructure does not actually look at
	// this return value.  The real pass/fail status is maintained by the
	// datalogger.
	return DCVAPI::DIAGSTATUS_PASS;
}

void RFNH_Check_Timestamp::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "RFNH_Check_Timestamp::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

void RFNH_Check_Timestamp::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "RFNH_Check_Timestamp::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}

