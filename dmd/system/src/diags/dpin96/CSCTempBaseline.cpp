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
#include "CDPin96BoardDiag.h"   // IC_RST_GLB
#include "PateDiag.h"
#include "CSCHostInfo.h"

#include "UtilImpl.h"

#include "CSCRelayBoard.h"
#include "CSCDPIN96TdrEngine.h"
#include "CSCTempBaseline.h"

//<SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
  #undef H
#endif
#include "TestIDRegistry_chk.h"

using namespace CSC::Diag::TempBaseline;

CSCTempBaseline::CSCTempBaseline():
    status(keTR_PASSED),
    incidentStatus(keTR_PASSED),
    simulation(false),
    bypassEEPROMSave(false),
    measureTref(false),
    debug(false)
{
//     debugMsg("\nCSCTempBaseline::CSCTempBaseline():\n");
}

CSCTempBaseline::~CSCTempBaseline()
{
//     debugMsg ("\n~CSCTempBaseline::CSCTempBaseline():\n");
}

int CSCTempBaseline::execute()
{
    debugMsg ("CSCTempBaseline::execute():\n");

    // These need to be re-initialized here for each slot.
    status = incidentStatus = keTR_PASSED;

    // Init and load the AcCal data for the card.
    Dpin96_init(iSlot, 0);
//     initForAlltestRuns(false);
//     pDPIN96->loadAcCal();

    // Parse the option to bypass the EEPROM cal result saving.
    UpdateCharParams();

    // This is used to dump out the content of the EEPROM TempBaseline
    // and Slot2SlotCal data.
//     readCalDataFromEEPROM();
//     return status;

    // Init the Tincident data of both TempBaseline & Slot2SlotCal
    // to zero and save it to the EEPROM.
    initCalData();

    // Read the PCB & Venus temperature sensors.
    readTemperatures();
    if (status == keTR_ABORTED)
        return status;

    // Disable temperature compensation during incident edge
    // measurements.
    pDPIN96->disableTincidentCorrection();
    pDPIN96->suspendVernierTemperatureCompensation();

    // Init and load the AcCal data for the card.
    initForAlltestRuns(false);
    pDPIN96->loadAcCal();

    // Read parameters to find out whether the new or old
    // Relay board is used.
    CSCDynamicFormatLogic::getParams();

    // Measure the the incident edges on all the channels
    // of the DPIN under cal.
    measureTDREdges();
    if (status == keTR_ABORTED)
        return status;

    // Re-enable temperature compensation.
    pDPIN96->enableTincidentCorrection();
    pDPIN96->reinstateVernierTemperatureCompensation();

    // Save the cal data to the on board EEPROM if the cal steps
    // all passed.
    if ((incidentStatus == keTR_PASSED) && !bypassEEPROMSave)
        saveCalResults();

    // Clean up after the cal.
    Diag_cleanup();

    return status;
}

void CSCTempBaseline::debugMsg(const std::string &msg)
{
    if (debug){
        m_dlog->DLogTestMessage(1, msg.c_str());
    }
}

bool CSCTempBaseline::checkFlowControl(
    const teTaskResult &currentStatus)
{
    bool reset_pushed = DiagSupportLib::DiagUserReset();
    if (reset_pushed)
    {
        string str = static_cast<string>(DiagSupportLib::GetExternalName());
        str += " Interrupted by User\n";
        m_dlog->DLogTestMessage(1,  str.c_str());

        // Put the tester in a safe state and...
        CSCDP96DiagUtil::disableMonitorAllChan(pDPIN96);
        CSCDP96DiagUtil::dp96DiagReset(IC_RST_GLB, pDPIN96);
    }

    return reset_pushed;
}

void CSCTempBaseline::readVenusSensors()
{
    // Reset the hw
    CSCDP96DiagUtil::dp96DiagReset(IC_RST_GLB, pDPIN96);

    pDPIN96->init(0);
    pDPIN96->setDriveModeHiZ(dpin96::SIG_SysAll);

    // Show test header.
    std::stringstream msg;
    msg << "ReadVenusSensors: Slot " << iSlot << std::endl;
    LogMessage(1,msg);

    // Disable the monitoring on all channels
    CSCDP96DiagUtil::disableMonitorAllChan(pDPIN96);

    // Close ADC Relay mux to monitor bus
    CSCDP96DiagUtil::dp96SetAdcMuxSelect(DP96_MONITOR, pDPIN96);
    CSCUtilImpl::DMD_wait(0.001);       // UtilImpl.h

    // Set all DACs to range 1
    pDPIN96->loadPateDataByBrdAll(A_PE_PPMU_VR,
                               PATE_DRIVE_VR1
                               | PATE_CMP_VR1
                               | PATE_FV_VR1
                               | PATE_PPMU_VR1);

    // Display the header of readVenusSensors

    // Read temperature on all 48 Venus chips (each controls 2 channels).
    // It may need to change to only read the Venus chips whose channels
    // are selected later.

    unsigned int seed(0);
    if (simulation) {
        time_t currTime;
        time(&currTime);
        struct tm gmtimeBuf;
        struct tm *time_data = gmtime_r(&currTime, &gmtimeBuf);
        seed = time_data->tm_year * 200 + (time_data->tm_mon + 1) * 100 + time_data->tm_mday;
    }
    double measValue;
    for (int sensor=0; sensor<NumVenusSensors; sensor++){
        bool failFlag = false;
        int channel = sensor*2;

        // Only need the general setup for the first sensor.
        CSCDP96DiagUtil::readVenusSensor(pDPIN96, channel, NumAvgs, measValue,
                                         (sensor == 0));
        calData.m_venusTemp[sensor] = static_cast<double>(measValue);

        // Fabricate some fake result for simulation mode.
        if (simulation){
            calData.m_venusTemp[sensor] = 25.0 + rand_r(&seed)%9 + (rand_r(&seed)%1000)/1000.0;
        }

        // Check the result against the low and high limits
        // of only the only going to used channels 6 & 7 (CSC00164927)
        if (((channel == 6) || (channel == 7))
            && ((calData.m_venusTemp[sensor] > HiTempLimit)
                || (calData.m_venusTemp[sensor] < LoTempLimit))){
            failFlag = true;
            status = keTR_FAILED;
        }

        // Check and handle the user flow control command.
        if (checkFlowControl(failFlag? keTR_FAILED : keTR_PASSED)){
            status = keTR_ABORTED;
            return;
        }

        // Log the result per DPIN channel (two channels share one sensor).
        for (int ch=0; ch<2; ch++){
		//  SPR 129185
		//	Since this test only uses the temperature sensor of channel 6 & 7 to determine the test status,
		//	DLog may violate the original test logic because it will automatically use every sensor's
		//  result to determine the test status.
		//  There is no good solution for that at this time and a revisit of this potion is required
          m_dlog->DLog(0, "ReadVenusSensors", calData.m_venusTemp[sensor], LoTempLimit,  HiTempLimit, U_deg_C, "", DiagSupportLib::GetSlotNumber(), channel+ch);
        }

        // Disable VS-100 from montitor bus before going to next Venus.
        CSCDP96DiagUtil::disableMonitorAllChan(pDPIN96);
    }

}

//
// readPCBSensors - Read two out of four PCB sensors of DPIN96
//
void CSCTempBaseline::readPCBSensors()
{
    // Show test header.
    std::stringstream msg;
    msg << "ReadPCBSensors: Slot " << iSlot << std::endl;

	LogMessage(1,msg);

    // Display the header of readVenusSensors
   m_dlog->DLogTestMessage(1, "Sensor(#) MeasTemp(C)");
//     LogMessage("Sensor(#) LoLimit(C) MeasTemp(C) HiLimit(C)    Status\n",
//                             keDCLOG_ALL);

    unsigned int seed(0);
    if (simulation) {
        time_t currTime;
        time(&currTime);
        struct tm gmtimeBuf;
        struct tm *time_data = gmtime_r(&currTime, &gmtimeBuf);
        seed = time_data->tm_year * 200 + (time_data->tm_mon + 1) * 100 + time_data->tm_mday;
    }
    double measValue;
    for (int sensor = 0; sensor < 4; sensor++){
//         bool failFlag = false;

        CSCDP96DiagUtil::readPCBSensor(pDPIN96, sensor, NumAvgs, measValue);

        // Fabricate some fake result for simulation mode.
        if (simulation){
            measValue = 25.0 + rand_r(&seed)%9 + (rand_r(&seed)%1000)/1000.0;
        }

        // Check the result against the low and high limits.
        // Omit the checkings per CSC00163589 (Oct. 20, 2008).
//         if (measValue > HiTempLimit
//             || measValue < LoTempLimit){
//             failFlag = true;
//             status = keTR_FAILED;
//         }

        // Check and handle the user flow control command.
        if (checkFlowControl(keTR_PASSED)){
            status = keTR_ABORTED;
            return;
        }

        // Record the temp readings into both TempBaseline
        // and Slot2SlotCal data structs.
        calData.m_calTemp[sensor] = measValue;
        slot2SlotCalData.m_calTemp[sensor] = measValue;

        std::stringstream msg;
        msg << std::setw(5) << sensor
            << setiosflags(std::ios::fixed) << std::setprecision(3)
//             << std::setw(12) << LoTempLimit
            << std::setw(12) << calData.m_calTemp[sensor]
//             << std::setw(11) << HiTempLimit << "     "
//             << std::setw((failFlag? 8:5))
//             << (failFlag? " ***FAILED***":" PASSED")
            << std::endl;
        LogMessage(1,msg);
    }
}


void CSCTempBaseline::readTemperatures()
{
    debugMsg ("\nCSCTempBaseline::readTemperatures():\n");

    // Read 2 PCB temperature sensors
    readPCBSensors();
    if (status == keTR_ABORTED)
        return;

    // Read 48 Venus temperature sensors
    // *** Look at CSCPeTemperatureDiag for code sample
    readVenusSensors();
}

void CSCTempBaseline::measureTDREdges()
{
    const int inc_gain = 10;

    debugMsg ("\nCSCTempBaseline::measureTDREdges():\n");

    csc::UINT32 channels[7] = {6, 0, 1, 2, 3, 4, 5};
    double results[6] = {0, 0, 0, 0, 0, 0};

    // Show test header.
   /* std::stringstream msg;
    msg << std::endl << "measureTDREdges: Slot " << iSlot << std::endl;
    LogMessage(1,msg);
*/
    // Create an object of CSCRelayBoard for relay mux control
    CSCRelayBoard relayBoard(getDibuCbits(), pDPIN96);
    if (relayBoard.promptPresent(this, keDlgType_OKCANCEL) == keDC_CANCEL){
       m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), "Relay board not found. Calibration aborted");
        status = keTR_FAILED;
	releaseDibuCbits();
        return;
    }
    CSCUtilImpl::DMD_wait(0.050);

    // Loop 1 measures the incident edges, and loop 2 measures
    // the reflected edges (user option)
    bool state;
    for (int loop=0; loop<2; loop++){

        // Display the header info
      /*  if (loop == 0){
            m_dlog->DLogTestMessage(1, "Channel(#) LoLimit(ns) Tincident(ns) HiLimit(ns)    Status\n");
        } else{
            // Display the header info
            m_dlog->DLogTestMessage(1, "Channel(#) LoLimit(ns) Treflected(ns) HiLimit(ns)    Status\n");
        }
*/
        // Create a TDR engine object.
        CSCDPIN96TdrEngine tdr(pDPIN96);

        // Iterate through 16 Tref connected groups containing six channels each
        for (int group=0; group<16; group++){
            // Command to make relay connections for the group
            relayBoard.connectTDR (group);
            CSCUtilImpl::DMD_wait(0.020);

            // Fill in the channels belonging to the group.
            for (int i=1; i<7; i++){
                channels[i] = (m_BoardOffset*96) + 16*(i-1) + group;
            }

            // Call TDR engine to make measurements
            state = tdr.measure_both (channels, results,
                                      ((loop == 0)?
                                       CSCDPIN96TdrEngine::TdrForwardEdge:
                                       CSCDPIN96TdrEngine::TdrReflectedEdge),
                                      2.0, 0);
            if (state == false){
                status = incidentStatus = keTR_FAILED;
            }

            // Parse the result of each channel
            for (int channel=0; channel<6; channel++){
                bool failFlag = false;

                // Check the result against the low and high limits.
                if ((loop == 0) && ((results[channel] > HiTincLimit)
                                    || (results[channel] < LoTincLimit))){
                    failFlag = true;
                    status = incidentStatus = keTR_FAILED;
                }

                // Check and handle the user flow control command.
                if (checkFlowControl(failFlag? keTR_FAILED:keTR_PASSED)){
                    status = keTR_ABORTED;
		    releaseDibuCbits();
                    return;
                }

                // Stick the result of the incident edge in the data structure
                // or compensate the reflected edges for the fixture path delays.
                if (loop == 0){
                    calData.m_tIncident[16*channel+group] = results[channel];
                    // Also save the Tincident data to the Slot2SlotCal
                    // data record so that, until the Slot2SlotCal is run,
                    // the delta Tincident is 0 which indirectly diable
                    // the Tincident-Temp corrections
                    slot2SlotCalData.m_slot2SlotCalIncident[16*channel+group] = results[channel];
                }
                else
                    results[channel] -= 2.0*relayBoard.delay(channel);

                // Log the result.
				stringstream ss;
				ss << "measureTDREdges group = "<<  group ;
                    m_dlog->DLog(inc_gain + group , ss.str().c_str(), results[channel]*1.0e9, LoTincLimit*1.0e9,  HiTincLimit*1.0e9, U_deg_C, "", DiagSupportLib::GetSlotNumber(), 16*channel);
            }
        }

        // Skip if the reflected edge option is disabled.
        if (!measureTref)
            break;
    }

    // Power off the Relay board.
    releaseDibuCbits();
}

void CSCTempBaseline::writeCalDataToEEPROM()
{
    debugMsg("\nCSCTempBaseline::writeCalResultsToEEPROM():\n");

    // Display the cal data for debug purpose.
    if (debug)
        showCalResults(calData);

    // Save the cal data to the on board EEPROM
    CSCSDPIN96Nvm *nvm = pDPIN96->getNvm();
//     calData.setVersion(2);
    //overwrite S2S sensor0 with BaseLine Venus sensor 3
    slot2SlotCalData.m_calTemp[0] =  calData.m_venusTemp[3];
    nvm->setTempBaselineCalData(calData);
    nvm->setSlot2SlotCalData(slot2SlotCalData);

    // Also save the Tincident data to the Slot2SlotCal
    // data record so that, until the Slot2SlotCal is run,
    // the delta Tincident is 0 which indirectly diable
    // the Tincident-Temp corrections
//     nvm->Slot2SlotCal.setSlotCalIncident(calData.m_tIncident);
//     nvm->Slot2SlotCal.setSlot2SlotFlag(true);

    nvm->setAcCalibratedState ( true );
    nvm->saveAcCalibrationData();

    // Back up the EEPROM structures allowing later recovery
    // when crashed by an older SW.
    nvm->mirror();
}

void CSCTempBaseline::saveCalResults()
{
    debugMsg("\nCSCTempBaseline::saveCalResults():\n");

    // Get the host name. Truncate it to 20 character long.
    std::string host = CSCHostInfo::getHostName();
    strncpy (calData.m_systemID, host.c_str(), 20);
    if (host.length() >= 20)
        calData.m_systemID[19] = '\0';

    // Fill in the other header info
    calData.m_version = 2;
    calData.m_timeDate = time(NULL);
    calData.m_slot = iSlot;

    // Write the cal results to the on board EEPROM.
    writeCalDataToEEPROM();

    // Read the cal results back from the on board EEPROM
    // for the verify purpose.
    readCalDataFromEEPROM();

//     // This is only to test the data struct and CRC
//     writeToBinFile();

//     // Read back to verify the contents.
//     readFromBinFile();
}

void CSCTempBaseline::readCalDataFromEEPROM()
{
    debugMsg("\nCSCTempBaseline::readCalDataFromEEPROM():\n");

    TempBaselineCalStruct readData;

    // Read the cal data from the on board EEPROM
    CSCSDPIN96Nvm *nvm = pDPIN96->getNvm();
//     nvm->get_eeprom();
    nvm->getTempBaselineCalData(readData);

    // Display the readback cal data for debug purpose.
    if (debug){
        showCalResults(readData);

        // Additionally verify the Slot2SlotCal Tincident data.
        float *slot2SlotIncident = nvm->Slot2SlotCal.getSlotCalIncident();
        std::stringstream msg;
        msg << std::endl << "Slot2SlotTinc: " << std::endl;
        for (int i=0; i<NumTincChannels; i++){
            if (i > 0 && i%8 == 0)
                msg << std::endl << 1.0e9*(*(slot2SlotIncident+i)) << " ";
            else
                msg << 1.0e9*(*(slot2SlotIncident+i)) << " ";
        }

        LogMessage(1,msg);
    }
}

void CSCTempBaseline::showCalResults(const TempBaselineCalStruct &theData)
{
    std::stringstream msg;
    msg << "Version = " << theData.m_version
        << " timeData = " << theData.m_timeDate
        << " hostName = " << theData.m_systemID << std::endl
        << " Slot = " << theData.m_slot
        << " CRC = " << theData.m_tempBLCrc << std::endl;

    msg << "PCBTemp: " << std::endl;
    for (int i=0; i<4; i++){
        msg << theData.m_calTemp[i] << " ";
    }

    msg << "VenusTemp: " << std::endl;
    for (int i=0; i<NumVenusSensors; i++){
        if (i > 0 && i%8 == 0)
            msg << std::endl << theData.m_venusTemp[i] << " ";
        else
            msg << theData.m_venusTemp[i] << " ";
    }
    msg << std::endl << "Tinc: " << std::endl;
    for (int i=0; i<NumTincChannels; i++){
        if (i > 0 && i%8 == 0)
            msg << std::endl << 1.0e9*theData.m_tIncident[i] << " ";
        else
            msg << 1.0e9*theData.m_tIncident[i] << " ";
    }

    LogMessage(1,msg);
}

//
// UpdateCharParams - parse the user option to bypass the EEPROM
//                       cal result saving.
//
void CSCTempBaseline::UpdateCharParams()
{
    CSCDynamicFormatLogic::getParams();
	CSCDynamicFormatLogic::UpdateCharParams();
    std::stringstream msg;
    std::string parameter;
    const char* str = 0;
    if (DiagSupportLib::GetCharParameter("BypassEEPROMSave",
                                       str)){
        parameter = str;
        if ((parameter == "Yes") || (parameter == "yes")
            || (parameter == "YES"))
            bypassEEPROMSave = true;
        msg << "BypassEEPROMSave = " << parameter << std::endl;
        LogMessage(1,msg);
    }
    if (DiagSupportLib::GetCharParameter("MeasureTref",
                                       str)){
        parameter = str;
        if ((parameter == "Yes") || (parameter == "yes")
            || (parameter == "YES"))
            measureTref = true;
        msg << "MeasureTref = " << parameter << std::endl;
        LogMessage(1,msg);
    }
}

//
// initCalData - initialize Tincident data of both TempBaseline
//               and Slot2SlotCal to zero.
void CSCTempBaseline::initCalData()
{
    if (!bypassEEPROMSave){
        pDPIN96->getNvm()->initTempBaselineCalData(calData);
        calData.init();
        pDPIN96->getNvm()->initSlot2SlotCalData(slot2SlotCalData);
        slot2SlotCalData.init();

        for (int i=0; i<4; ++i){
            slot2SlotCalData.m_calTemp[i] =  calData.m_calTemp[i] = 0;
        }

        saveCalResults();
    }
}

//
// register TempBaseline calibration task
//
void CSCTempBaseline::registerTask()
{
}

//
// TempBaseline calibration entry point
//
int CSCTempBaseline::runTask()
{
    using namespace CSC::Diag::TempBaseline;
   unsigned int resultPass = 0;
   unsigned int resultFail = 0;
    int result = keTR_FAILED;

//     setDCInterface(this) ;



	std::vector<int> vSlot;

   // Get Slot of the board being tested
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "Temperature Baseline";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots.
   for (int i = 0; i < vSlot.size();++ i) {
	   iSlot = vSlot[i];
	   DiagSupportLib::SetSlotNumber(iSlot);


    // Find out tester mode
    int testerMode = CSCTesterMode::getInstance()->getTesterMode();
    if (testerMode == csc::keOffline || testerMode == csc::keSimulation){
        m_dlog->DLogTestMessage(1, "Tester is in simulation mode");
        simulation = true;
    }

    try{
        if(execute() == keCalDiagPass)
            result = keTR_PASSED;
		else result = keTR_FAILED;

		  if (result == keTR_PASSED)
			  ++resultPass;
		  if (result == keTR_FAILED)
			++resultFail;
    }   // try
    catch (CSCErrorException  &e){
        cerr << e.getMessage().c_str();
        cerr << e.getInternalMessage().c_str();
    }
    catch (exception  &e){
        cerr << e.what() << endl;
    }
   }
  if ((resultFail + resultPass) != vSlot.size())
	  return keTR_ABORTED;
  if (resultFail)
	  return keTR_FAILED;
  else
	  return keTR_PASSED;
}
