//=============================================================================
//
// Classes
//	FixtureCal
//
// Description
//	This class is to provide the methods to measure fixture/dib path delays
//
// Copyright � Credence Systems Corporation, 2008,(2009).
//
// This program is the property of Credence Systems Corporation or others from
// whom Credence Systems has obtained a licensing right. It may not be used,
// copied or otherwise reproduced except in accordance with the Terms and
// Conditions of the Agreement.
//
//
// Hien Vu July 2008
//=============================================================================

#include <iomanip>
#include <fstream>


#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <time.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/time.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include "CDP96DiagUtil.h"
#include <string>
#include "CSCHostInfo.h"

#include <xercesc/dom/DOMDocument.hpp>
#include <xercesc/dom/DOMElement.hpp>
#include <sstream>
#include "xercesc/framework/LocalFileFormatTarget.hpp"

#include "UtilImpl.h"
#include "map"
#include "CSCRelayBoard.h"
#include "LoadBoardAccalEeprom.h"
#include "CSCCalibrationIOFactory.h"

#include "CSCDPIN96TdrEngine.h"
#include "Dpin96TimingTestBaseClass.h"
#include "CSCFixtureCal.h"

//<SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
  #undef H
#endif

#include "TestIDRegistry_chk.h"

#include "cosmlib/numeric/Random.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace CSC::Diag::FixtureCal;

CSCFixtureCal::CSCFixtureCal():
    status(keTR_PASSED),
    simulation(false),
    debug(false),
    calVerify(false),
    interconnectCalNeeded(false),
    fixtureCalFileName("FixtureCal.xml"),
    fixtureSerialNumber("xxx.yyy.xxx"),
	interconnectCalFileName("InterconnectCal.xml"),
    interconnectSerialNumber("yyy.xxx.yyy"),
    m_target(0),
    highTfixLimit(HiTfixLimit),
    lowTfixLimit(LoTfixLimit),
    m_parrTargets(0)

{}

CSCFixtureCal::~CSCFixtureCal()
{
   if (m_parrTargets != 0)
      delete []m_parrTargets;
//     debugMsg ("\n~CSCFixtureCal::CSCFixtureCal():\n");
}

//
// parseUserPathDelayLimits - parse the user path delay limits from the
//                          user parameter file. If the parameters don't
//                          exist, then the limits are left as the defaults
//

void CSCFixtureCal::UpdateCharParameter()
{
	CSCDynamicFormatLogic::UpdateCharParams();
	m_fixtureSerialNumberStatus = DiagSupportLib::GetCharParameter("FixtureSerialNumber", fixtureSerialNumber );
	m_fixtureCalFileNameStatus = DiagSupportLib::GetCharParameter("FixtureCalFileName", fixtureCalFileName );
	m_interconnectSerialNumberStatus = DiagSupportLib::GetCharParameter("InterconnectSerialNumber", interconnectSerialNumber);
	m_interconnectCalFileNameStatus = DiagSupportLib::GetCharParameter("InterconnectCalFileName", interconnectCalFileName );
	m_highTfixLimitStatus = DiagSupportLib::GetCharParameter("HiPathDelayLimit", highTfixLimit );
	m_lowTfixLimitStatus = DiagSupportLib::GetCharParameter("LoPathDelayLimit", lowTfixLimit );
	m_calVerifyStatus = DiagSupportLib::GetCharParameter("CalVerify",calVerify);
}

//void CSCFixtureCal::parseUserPathDelayLimits()
//{
//    //double limit;
//    std::stringstream msg;
//    std::string parameter;
//    if (m_fixtureSerialNumberStatus){
//        msg << "FixtureSerialNumber = " << fixtureSerialNumber << std::endl;
//        LogMessage(1,msg);
//    }
//    if (m_fixtureCalFileNameStatus){
//        msg << "FixtureCalFileName = " << fixtureCalFileName << std::endl;
//        LogMessage(1,msg);
//    }
//    if (m_interconnectSerialNumberStatus){
//        msg << "InterconnectSerialNumber = " << interconnectSerialNumber << std::endl;
//        LogMessage(1,msg);
//    }
//    if (m_interconnectCalFileNameStatus){
//		msg << "InterconnectCalFileName = " << interconnectCalFileName << std::endl;
//        LogMessage(1,msg);
//    }
//    if (m_highTfixLimitStatus){
//        msg << "UserHiPathDelayLimit = " << highTfixLimit << std::endl;
//        LogMessage(1,msg);
//    }
//    if (m_lowTfixLimitStatus){
//        msg << "UserLoPathDelayLimit = " << lowTfixLimit << std::endl;
//        LogMessage(1,msg);
//    }
//    if (m_calVerifyStatus){
//        msg << "CalVerify = " << parameter << std::endl;
//        LogMessage(1,msg);
//    }
//}

//
// promptForDIB: Generate the DIB prompt based on the existence
//                      of the Cal DIB
//
teDcAnswer CSCFixtureCal::promptForDIB(bool interconnectCal)
{
    bool calDibExistence = false;

    if (!simulation){
        LdbdEeprom eeprom;
        LoadBoardAccalEeprom accalEeprom;
        accalEeprom.read_Accal_Eeprom(LoadBoardAccalEeprom::PnSn, eeprom);

        if (eeprom.partNumber >= Accal4PnD10WS
            && eeprom.partNumber <= Accal4PnD40FT){
            calDibExistence = true;
        }
    }

    std::string promptMessage;
    if (interconnectCal){
        if (calDibExistence){
            promptMessage = "Please uninstall the ACCal. DIB and then install the Interconnect fixture.";
        }
        else
            promptMessage = "Please install the Interconnect fixture (no user DIB).";
    }
    else{
        promptMessage = "Please install the user DIB.";
        if (calDibExistence){
            promptMessage = "Please uninstall the ACCal. DIB and then install the user DIB.";
        }
    }
    return (GetAnswer(promptMessage.c_str(),
                      keDlgType_OKCANCEL, keDC_OK));
}

int CSCFixtureCal::execute()
{
    //debugMsg ("CSCFixtureCal::execute():\n");

    // Reset these flags at each execution.
    status = keTR_PASSED;
    interconnectCalNeeded = false;

    // Ask whether the user want to run InterconnectCal
    if(GetAnswer("Do you want to run InterconnectCal?",
				 keDlgType_YESNO, keDC_NO)){
    //if(/*GetAnswer("Do you want to run InterconnectCal?",
    //             keDlgType_YESNO, keDC_NO)*/ keDC_NO== keDC_YES){
        interconnectCalNeeded = true;
        CSCCalibrationIOFactory::setCalMode(
            CSCCalibrationIOFactory::InterconnectCal);
    }else{
        CSCCalibrationIOFactory::setCalMode(
            CSCCalibrationIOFactory::NoCal);
    }

    // First loop is for InterconnectCal if needed, and the
    // second loop is for FixtureCal.
		LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    for(int loop=0; loop<2; loop++){
        // Skip InterconnectCal if not needed.
        if (!interconnectCalNeeded && loop == 0)
            continue;

        // Promp for the correct fixture installed.
        if (promptForDIB(interconnectCalNeeded && (loop==0)) != keDC_OK){
            m_dlog->DLogTestMessage(1, "Incorrect DIB installed. Calibration aborted!");
            return keTR_ABORTED;
        }

        // Perform calibration on each selected DPIN instrument.
        for(m_target=0; m_target<m_numTargets; m_target++){
            iSlot = m_parrTargets[m_target].slotID;
            m_parrTargets[m_target].result = keTR_PASSED;
            int module;
            translator.systemSlot2physicalCageSlot(iSlot, module);
            ProcessModuleChange(module);
			DiagSupportLib::SetSlotNumber(iSlot);


            // Only run verifyTDR if calVerify flag is set
            if (calVerify && !interconnectCalNeeded){
                verifyTDR();
                continue;
            }

            // Only measure temperatures once in the loop 1.
            if (loop == 1){
                // Init and load the AcCal data for the card.
                Dpin96_init(iSlot, 0);

                // Read PCB temperature sensors
                readPCBSensors();
                if (status == keTR_ABORTED)
                    return status;
            }

            // Init and load the AcCal data for the card.
            Dpin96_init(iSlot, 0);
            initForAlltestRuns(false);
            pDPIN96->loadAcCal();

            // Measure the fixture/dib path delays
            measurePathDelays(interconnectCalNeeded && (loop==0));
            if (status == keTR_ABORTED)
                return status;

//         // Append the cal results of the DPIN under cal to the xml DOM.
//         putResultsToDOM();

            Diag_cleanup();
        }
    }

    // Save the cal results to xml files
    if (!calVerify){
        if (interconnectCalNeeded)
            saveInterconnectCalResults();
        saveFixtureCalResults();
    }

    if (interconnectCalNeeded){
        CSCCalibrationIOFactory::setCalMode(
            CSCCalibrationIOFactory::InterconnectCal);
    }

    return status;
}

//void CSCFixtureCal::debugMsg(const std::string &msg)
//{
//    if (debug){
//        m_dlog->DLogTestMessage(1, msg.c_str());
//    }
//}

teDcState CSCFixtureCal::checkFlowControl(
    const teTaskResult &currentStatus)
{
//     teDcState flowStatus = ReportMsrmntResult(status);
/*    teDcState flowStatus =
        ReportMsrmntResult(currentStatus);
    if (flowStatus == keCMD_REPEAT_MEASUREMENT) {
        m_dlog->DLogTestMessage(1, "Repeating the measurement\n"));
    }
    else if (flowStatus == keCMD_STOP || flowStatus == keCMD_MAX_FAIL) {
        std::string str = GetName();
        str += " Interrupted by User\n";
        m_dlog->DLogTestMessage(1,  str.c_str());

        // Put the tester in a safe state and...
        CSCDP96DiagUtil::disableMonitorAllChan(pDPIN96);
        CSCDP96DiagUtil::dp96DiagReset(IC_RST_GLB, pDPIN96);
    }
*/


	bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
			if (reset_pushed)
			{
				string str = DiagSupportLib::GetExternalName();
				str += " Interrupted by User\n";
				LogMessage(1,sout);
			}

	return keCMD_CONTINUE ;

}

//
// readPCBSensors - Read two out of four PCB sensors of DPIN96
//
void CSCFixtureCal::readPCBSensors()
{
    // Show test header.
/*  std::stringstream msg;
    msg << std::endl;

    LogMessage(1,msg);      // From dcInterfaceDef.h
*/

    // Display the header of readVenusSensors
   // LogMessage("Sensor(#) LoLimit(C) MeasTemp(C) HiLimit(C)    Status\n",
      //                      keDCLOG_ALL);

    //unsigned int seed = 0;
    if (simulation) {
        // Simulated results collected on the same day will be identical from run to run.
        time_t currTime;
        time(&currTime);
        struct tm gmtimeBuf;
        struct tm *time_data = gmtime_r(&currTime, &gmtimeBuf);
        //seed = time_data->tm_year * 200 + (time_data->tm_mon + 1) * 100 + time_data->tm_mday;
    }

    std::vector<double> temperatures (NumPCBSensors, 0);
    for (int sensor = 0; sensor < 4; sensor++){
        bool failFlag = false;

        // Read the temperature on the PCB sensor under cal.
        CSCDP96DiagUtil::readPCBSensor(pDPIN96, sensor, 3, temperatures[sensor]);

        // Fabricate some fake result for simulation mode.
        if (simulation){
            temperatures[sensor] = 25.0 + LTXC::Cosmos::rand_r()%9 + (LTXC::Cosmos::rand_r()%1000)/1000.0;
        }

        // Check the result against the low and high limits.
        if (temperatures[sensor] > HiTempLimit
            || temperatures[sensor] < LoTempLimit){
            failFlag = true;
            status = m_parrTargets[m_target].result = keTR_FAILED;
        }

        // Check and handle the user flow control command.
        int flowStatus = checkFlowControl(failFlag? keTR_FAILED:keTR_PASSED);
        if (flowStatus == keCMD_REPEAT_MEASUREMENT){
            sensor--;
            continue;
        }
        else if (flowStatus == keCMD_STOP){
            status = keTR_ABORTED;
            return;
        }

      /*  std::stringstream msg;
        msg << std::setw(5) << sensor
            << setiosflags(std::ios::fixed) << std::setprecision(3)
            << std::setw(12) << LoTempLimit
            << std::setw(12) << temperatures[sensor]
            << std::setw(11) << HiTempLimit << "     "
            << std::setw((failFlag? 8:5))
            << (failFlag? " ***FAILED***":" PASSED") << std::endl;
		LogMessage(1,msg);*/
		char buff[50];
		sprintf(buff,"PCB Sensor %d",sensor);
		// m_dlog->DLog(1 + sensor, buff , temperatures[sensor], LoTempLimit, HiTempLimit ,U_deg_C, "", DiagSupportLib::GetSlotNumber(), -1);
		m_dlog->DLog(
			/* int                   testINumber    */ 1 + sensor,
			/* int                   slot           */ DiagSupportLib::GetSlotNumber(),
			/* int                   channel        */ TR_NO_INT,
			/* double                value          */ temperatures[sensor],
			/* double                expected       */ TR_NO_FLOAT,
			/* double                loLimit        */ LoTempLimit,
			/* double                hiLimit        */ HiTempLimit,
			/* DCV::DLOG_SCALE_ENUM  displayScaling */ DLOG_SCALE_NONE,
			/* DCV::DLOG_UNIT_ENUM   baseUnit       */ DLOG_UNIT_DEGREE,
			/* const char           *comment        */ buff,
			/* int                   numDigits      */ 3
			/* DCV::STDF_RATIO_ENUM  stdfRatio      */ /* default*/
		);

    }

    // Store the temperature results of the slot
    calTemperatures[iSlot] = temperatures;
}

//
// fillSelectedChannels - Fill in the array with the user selected channels or
//                        all the 96 channels.
//
void CSCFixtureCal::fillSelectedChannels(csc::UINT32 *channels)
{
    int numChannels = GetNumberOfSelectedChannels();
    if (numChannels > 0){
        channels[0] = numChannels;
        int count = 1;
        int channel;
        do{
            if (count == 1)
                channel = GetFirstSelectedChannelID();
            else
                channel = GetNextSelectedChannelID(channel);
            channels[count++] = (m_BoardOffset*96) + channel;
        }while (channel != -1);
    }
    else{
        channels[0] = NumChannels;
        for (int i=1; i<=NumChannels; i++){
            channels[i] = (m_BoardOffset*96) + i-1;
        }
    }
}

void CSCFixtureCal::measurePathDelays(bool interConnectCal)
{
    //debugMsg ("\nCSCFixtureCal::measurePathDelays():\n");

//     Dpin96_init(iSlot, 0);
//     initForAlltestRuns(false);
//     pDPIN96->loadAcCal();

    // Initialize the path delay of all 96 channels with a
    // distintive value of 111s so that we could find out later
    // whether a channel got measured (selected).
    std::vector<double> paths(NumChannels, 111.0);

    // Fill in the array with the user selected channels or
    // all the 96 channels.
    csc::UINT32 channels[NumChannels+1];
    fillSelectedChannels(channels);

    // Show test header.
  /*  std::stringstream msg;
    msg << std::endl << "measurePathDelays: Slot " << iSlot << std::endl;
    LogMessage(1,msg);
*/
    // Create a TDR engine object.
    CSCDPIN96TdrEngine tdr(pDPIN96);

    // Display the header info
  //  LogMessage("Channel(#) LoLimit(ns) TfixDelay(ns) HiLimit(ns)    Status\n",
    //                        keDCLOG_ALL);

    // Call TDR engine to make measurements
    int numSelectedChannels = channels[0];
//     double results[numSelectedChannels];
    double results[NumChannels];
    bool state = tdr.measure_both (channels, results,
                                   CSCDPIN96TdrEngine::TdrReflectedEdge,
                                   2.0, 0);
    if (state == false){
        status = keTR_FAILED;
    }

    // Parse the result of each channel.
    for (int channel=0; channel<numSelectedChannels; channel++){
        bool failFlag = false;

        // Calculate the path delay as the Tref/2
        int calChannel = channels[channel+1] - (m_BoardOffset*96);
        paths[calChannel] = results[channel]/2.0;

        // Check the result against the low and high limits.
        if (paths[calChannel] > highTfixLimit
            || paths[calChannel] < lowTfixLimit){
            failFlag = true;
            status = m_parrTargets[m_target].result = keTR_FAILED;
        }

        // Check and handle the user flow control command.
        int flowStatus = checkFlowControl(failFlag? keTR_FAILED:keTR_PASSED);
        if (flowStatus == keCMD_REPEAT_MEASUREMENT){
            channel--;
            continue;
        }
        else if (flowStatus == keCMD_STOP){
            status = keTR_ABORTED;
            return;
        }

        // Log the result.
        /*std::stringstream msg;
        msg << std::setw(5) << calChannel
            << setiosflags(std::ios::fixed) << std::setprecision(3)
            << std::setw(14) << lowTfixLimit*1.0e9
            << std::setw(11) << paths[calChannel]*1.0e9
            << std::setw(13) << highTfixLimit*1.0e9
            << std::setw((failFlag? 18:15))
            << (failFlag? " ***FAILED***":" PASSED") << std::endl;
        LogMessage(1,msg);
		*/
		// m_dlog->DLog(0, "Measure path delays", paths[calChannel], lowTfixLimit,  highTfixLimit,U_ns, "", DiagSupportLib::GetSlotNumber(), calChannel);

		m_dlog->DLog(
			/* int                   testINumber    */ 0,
			/* int                   slot           */ DiagSupportLib::GetSlotNumber(),
			/* int                   channel        */ calChannel,
			/* double                value          */ paths[calChannel],
			/* double                expected       */ TR_NO_FLOAT,
			/* double                loLimit        */ lowTfixLimit,
			/* double                hiLimit        */ highTfixLimit,
			/* DCV::DLOG_SCALE_ENUM  displayScaling */ DLOG_SCALE_NANO,
			/* DCV::DLOG_UNIT_ENUM   baseUnit       */ DLOG_UNIT_SEC,
			/* const char           *comment        */ "Measure path delays",
			/* int                   numDigits      */ 3
			/* DCV::STDF_RATIO_ENUM  stdfRatio      */ /* default*/
		);

    }

    // Store the path delays of the slot in the appropriate container.
    if (interConnectCal)
        tInterconnect[iSlot] = paths;
    else
        tFixture[iSlot] = paths;
}

//
// putResultsToDOM - Append the cal results to the DOM
//
//void CSCFixtureCal::putResultsToDOM()
//{
//    item = m_doc->createElement(X("Instrument"));
//    setAttr(item, "serial",
//            GetSerialNumber(iSlot));
//    lbRoot->appendChild(item);
//
//    // Write the temperature readings to the XML doc.
//    for (int sensor=0; sensor<4; sensor++){
//        item = m_doc->createElement(X("Temp"));
//        setAttr(item, "sensor", sensor+1);
//        std::stringstream value;
//        value << calTemperatures[iSlot][sensor];
//        item->setTextContent(X(value.str().c_str()));
//        lbRoot->appendChild(item);
//    }
//
//    // Write the fixture delays to the XML doc.
//		LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
//    for (int channel=0; channel<NumChannels; channel++){
//        // Skip the non-selected channels
//        if (tFixture[iSlot][channel] == 111.0)
//            continue;
//
//        item = m_doc->createElement(X("Channel"));
//        int module;
//        int slotByModule(translator.systemSlot2physicalCageSlot(iSlot, module));
//        setAttr(item, "module", module);
//        setAttr(item, "slot", slotByModule);
//        setAttr(item, "pin", channel);
//        std::stringstream value;
//        value << (1.0e9*tFixture[iSlot][channel]);
//        item->setTextContent(X(value.str().c_str()));
//        lbRoot->appendChild(item);
//    }
//
////     docRoot->appendChild(lbRoot);
//}

//
// saveDOMtoFile- Save the created DOM to the specified file.
//
void CSCFixtureCal::saveDOMToFile(const std::string &calFileName)
{
    // Save the XML doc to the specified file.
    std::string calDataPath;
    if (getenv("DMD") == 0)  {
        calDataPath = "/usr/dmd/system";
    }
    else  {
        calDataPath = getenv("DMD");
    }
    std::string timeStamp;
    getFileTimeStamp(timeStamp);
    std::string fileName = calDataPath + "/cal/" +
        hostName + "/" + timeStamp + "_" + calFileName;

    try{
        save(fileName.c_str());
    }
    catch(CSCErrorFileNotAccessible &error){
        m_dlog->DLogTestMessage(1, error.getMessage().c_str());
        status = keTR_FAILED;
    }
    catch(const exception& error){
        m_dlog->DLogTestMessage(1, error.what());
        status = keTR_FAILED;
    }

    // Post a message about the cal file name and location (CSC00128831).
  /*  std::stringstream msg;
    if(calFileName.find("Interconnect") != std::string::npos)
        msg << std::endl << "Interconnect Calibration file has been written to: ";
    else
        msg << std::endl << "Fixture Calibration file has been written to: ";
    msg << std::endl << fileName << std::endl;
    LogMessage(1,msg);*/
}

//
// getTimeStamp - get the local time and convert it into
//                string. The last characters are displayed
//                as some bizarre ones when used as xml atrribute.
//                Thus they are chopped off.
void CSCFixtureCal::getTimeStamp(std::string &timeStamp)
{
    time_t currentTime = time(NULL);
    struct tm tmBuf;
    struct tm *ptm = localtime_r(&currentTime, &tmBuf);
    char strBuf[32];
    std::string str = asctime_r(ptm, strBuf);
    timeStamp = str.substr(0, 24);
}

//
// getFileTimeStamp - get the local time and convert it into
//                string with all white spaces replaced
//                with "_".
void CSCFixtureCal::getFileTimeStamp(std::string &timeStamp)
{
    std::string str;
    getTimeStamp(str);
    for (size_t i=0; i<str.length(); i++){
        if (str[i] == ' ')
            str[i] = '_';
    }
    timeStamp = str.substr(0, 24);
}

//
// register FixtureCal calibration task
//
void CSCFixtureCal::registerTask()
{
 /*   Register("Fixture Cal",
	     keTSKTYPE_CALIBRATION,
	     ((std::string(__FILE__) + std::string(__func__)).c_str()),
	     "REV000",
	     // description:
             "Fixture Path Delay Measurement");
    DeclareTargetType(csc::keInstrumentType_DPin96);
*/
}

//
// FixtureCal calibration entry point
//
int CSCFixtureCal::runTask()
{
    using namespace CSC::Diag::FixtureCal;

	int result = keTR_FAILED;
	//const char *fixtureSerialNumber;
	//m_fixtureSerialNumberStatus = DiagSupportLib::GetCharParameter("FixtureSerialNumber", fixtureSerialNumber );
	//cout << "-------------------FixtureSerialNumber" <<  fixtureSerialNumber << "	status"<< m_fixtureSerialNumberStatus <<endl;
    // Get the selected slots.


	 // Get Slot of the board being tested
   std::vector<int> vSlot;

   // Get Slot of the board being tested
   DiagSupportLib::GetTargetLocation(vSlot);
   UpdateCharParameter();
   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   m_dlog->DLogTestTitle("Fixture Cal");

   m_parrTargets = new STargetLocation [vSlot.size()];
   for (int i = 0 ; i < vSlot.size(); ++ i)
	{
		m_parrTargets[i].slotID = vSlot[i];
		m_numTargets= i+1;
	}

    // Find out tester mode
    int testerMode = CSCTesterMode::getInstance()->getTesterMode();
    if (testerMode == csc::keOffline || testerMode == csc::keSimulation){
        m_dlog->DLogTestMessage(1, "Tester is in simulation mode");
        simulation = true;
    }

//     setDCInterface(this) ;

    // Get the host name. Truncate it to 20 character long.
    hostName = CSCHostInfo::getHostName();

    // Parse the user parameters to set the path delay limits.
   // parseUserPathDelayLimits();

    try{
        result = execute();
    }
    catch (CSCErrorException  &e){
        cerr << e.getMessage().c_str()
             << e.getInternalMessage().c_str();
        result = keTR_ABORTED;
     }

    return(result);
}


//
// saveInterconnectCalResults - save the InterconnectCal results
//                              to the predifined xml format file.
void CSCFixtureCal::saveInterconnectCalResults()
{
    clear();

    DOMImplementation *impl = DOMImplementation::getImplementation();
    m_doc = impl->createDocument(0, X("DiamondInterconnectCal"), 0);
    DOMElement *docRoot = m_doc->getDocumentElement();

    std::string timeStamp;
    getTimeStamp(timeStamp);
    setAttr(docRoot, "serialNumber", interconnectSerialNumber);
    setAttr(docRoot, "calDate", timeStamp);

    DOMElement *interconnectCal = m_doc->createElement(X("InterconnectCal"));
    setAttr(interconnectCal, "Rev", 0.01);
    docRoot->appendChild(interconnectCal);

    // Unit and comments about unit.
    DOMComment *comment = m_doc->createComment(
        X("This is an optional element."));
    interconnectCal->appendChild(comment);
    comment = m_doc->createComment(
        X("The valid values are sec msec usec nsec psec."));
    interconnectCal->appendChild(comment);
    comment = m_doc->createComment(
        X("If it is not present the default is nsec."));
    interconnectCal->appendChild(comment);
    item = m_doc->createElement(X("Time"));
    setAttr(item, "scale", "nsec");
    interconnectCal->appendChild(item);

		LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    DOMElement *instrument;
    for(m_target=0; m_target<m_numTargets; m_target++){
        iSlot = m_parrTargets[m_target].slotID;

        instrument = m_doc->createElement(X("Instrument"));
        int module;
        int slotByModule(translator.systemSlot2physicalCageSlot(iSlot, module));
        setAttr(instrument, "module", module);
        setAttr(instrument, "slot", slotByModule);
        interconnectCal->appendChild(instrument);

        DOMElement *channel;
        for (int i=0; i<96; i++){
            // Skip the non-selected channels
            if (tInterconnect[iSlot][i] == 111.0)
                continue;

            channel =  m_doc->createElement(X("channel"));
            setAttr(channel, "number", i);
            std::stringstream value;
            value << (1.0e9*tInterconnect[iSlot][i]);
            channel->setTextContent(X(value.str().c_str()));
            instrument->appendChild(channel);
        }
    }

    saveDOMToFile(interconnectCalFileName);
}

//
// saveFixtureCalResults - save the InterconnectCal results
//                         to the predifined xml format file.
void CSCFixtureCal::saveFixtureCalResults()
{
    clear();
    DOMImplementation *impl = DOMImplementation::getImplementation();
    m_doc = impl->createDocument(0, X("DiamondLoadBoardCal"), 0);
    docRoot = m_doc->getDocumentElement();

    std::string timeStamp;
    getTimeStamp(timeStamp);
    setAttr(docRoot, "serialNumber", fixtureSerialNumber);
    setAttr(docRoot, "calDate", timeStamp);

    item = m_doc->createElement(X("Host"));
    setAttr(item, "name", hostName);
    docRoot->appendChild(item);

    lbRoot = m_doc->createElement(X("LoadBoardCal"));
    setAttr(lbRoot, "Rev", 0.01);
    docRoot->appendChild(lbRoot);

    // Unit and comments about unit.
    DOMComment *comment = m_doc->createComment(
        X("This is an optional element."));
    lbRoot->appendChild(comment);
    comment = m_doc->createComment(
        X("The valid values are sec msec usec nsec psec."));
    lbRoot->appendChild(comment);
    comment = m_doc->createComment(
        X("If it is not present the default is nsec."));
    lbRoot->appendChild(comment);
    item = m_doc->createElement(X("Time"));
    setAttr(item, "scale", "nsec");
    lbRoot->appendChild(item);

    for(m_target=0; m_target<m_numTargets; m_target++){
        iSlot = m_parrTargets[m_target].slotID;

        item = m_doc->createElement(X("Instrument"));
        setAttr(item, "serial", GetSerialNumber(iSlot));
        lbRoot->appendChild(item);

        // Write the temperature readings to the XML doc.
        for (int sensor=0; sensor<4; sensor++){
            item = m_doc->createElement(X("Temp"));
            setAttr(item, "sensor", sensor+1);
            std::stringstream value;
            value << calTemperatures[iSlot][sensor];
            item->setTextContent(X(value.str().c_str()));
            lbRoot->appendChild(item);
        }

        // Write the fixture delays to the XML doc.
        LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
        for (int channel=0; channel<NumChannels; channel++){
            // Skip the non-selected channels
            if (tFixture[iSlot][channel] == 111.0)
                continue;

            item = m_doc->createElement(X("Channel"));
            int module;
            int slotByModule(translator.systemSlot2physicalCageSlot(iSlot, module));
            setAttr(item, "module", module);
            setAttr(item, "slot", slotByModule);
            setAttr(item, "pin", channel);
            std::stringstream value;
            double tDib = tFixture[iSlot][channel];
            if (interconnectCalNeeded)
                tDib = tFixture[iSlot][channel]
                    - tInterconnect[iSlot][channel];
            value << (1.0e9*tDib);
            item->setTextContent(X(value.str().c_str()));
            lbRoot->appendChild(item);
        }
    }

    saveDOMToFile(fixtureCalFileName);
}

//
// verifyTDR - First measure the base reflected edges of the Paddle
//               Relay board, then prompt to insert a known length cable
//               to the Channel_Out, remeasure the edges then compute
//               the deltas between the first and second measurements.
void CSCFixtureCal::verifyTDR()
{
    //debugMsg ("\nCSCFixtureCal::validateFixtureCal():\n");
    if (PhxUtils::isPhoenixSystem()) // KRB SPR 133928
        return;

    csc::UINT32 channels[2] = {1, 0};
    double results[NumChannels];

    // Show test header.
    std::stringstream msg;
   /* msg << std::endl << "validateFixtureCal: Slot " << iSlot << std::endl;
    LogMessage(1,msg);
*/
    // Init and load the AcCal data for the card.
    Dpin96_init(iSlot, 0);
    initForAlltestRuns(false);
    pDPIN96->loadAcCal();

    // Read parameters to find out whether the new or old
    // Relay board is used.
    CSCDynamicFormatLogic::getParams();

    // Create an object of CSCRelayBoard for relay mux control
    CSCRelayBoard relayBoard(getDibuCbits(), pDPIN96);
    if (keDC_CANCEL==relayBoard.promptPresent(this, keDlgType_OKCANCEL))
        m_dlog->DLogTestMessage(1, "Relay board not found\n");
    CSCUtilImpl::DMD_wait(0.050);

    // Loop 1 measures the reflected edges of the Relay Paddle board,
    // and loop 2 measures the same edges with addional path length
    // added to the channel_out.
    bool state;
    for (int loop=0; loop<2; loop++){

        // Display the header info
        if (loop == 0){
            m_dlog->DLogTestMessage(1, "Channel(#) PathLength0(ns)\n");
        } else{
            // Prompt the user to attach the coaxial cable.
            if (GetAnswer("Attach cable to Channel_Out of Relay Paddle board.",
                          keDlgType_OKCANCEL, keDC_OK) != keDC_OK){
                return;
            }

            // Display the header info
            m_dlog->DLogTestMessage(1, "Channel(#) PathLength0(ns) PathLength1(ns) Delta(ns)");
        }

        // Create a TDR engine object.
        CSCDPIN96TdrEngine tdr(pDPIN96);

        // Iterate through the selected channel list
        for (int channel=0; channel<NumChannels; channel++){
            // Command to make relay connections for the channel
            channels[1] = (m_BoardOffset*96) + channel;
            relayBoard.connectDriveDeskew(channel);
            CSCUtilImpl::DMD_wait(0.020);

            // Call TDR engine to make measurement on the channel.
            double result;
            state = tdr.measure_both (channels, &result,
                                      CSCDPIN96TdrEngine::TdrReflectedEdge,
                                      2.0, 0);

            if (state == false){
                status = keTR_FAILED;
            }

            // Check and handle the user flow control command.
            int flowStatus = checkFlowControl(state? keTR_FAILED:keTR_PASSED);
            if (flowStatus == keCMD_REPEAT_MEASUREMENT){
                channel--;
                continue;
            }
            else if (flowStatus == keCMD_STOP){
                status = keTR_ABORTED;
                return;
            }

            // Log the result.
            result /= 2.0;
            std::stringstream msg;
            if (loop == 0){
                results[channel] = result;
                msg << std::setw(5) << channel
                    << setiosflags(std::ios::fixed) << std::setprecision(3)
                    << std::setw(15) << result*1.0e9
                    << std::endl;
            }
            else{
                double delta = result - results[channel];
                msg << std::setw(5) << channel
                    << setiosflags(std::ios::fixed) << std::setprecision(3)
                    << std::setw(15) << results[channel]*1.0e9
                    << std::setw(18) << result*1.0e9
                    << std::setw(13) << delta*1.0e9
                    << std::endl;
            }

            LogMessage(1,msg);
        }
    }

    releaseDibuCbits();
}
