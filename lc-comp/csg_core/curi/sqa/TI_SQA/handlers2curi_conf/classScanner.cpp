// classScanner.cpp : Defines the entry point for the console application.
//
#include <Qt/qapplication.h>

#include "curiConfigFile.h"
#include "compat.h"

#include <iostream>
#include <vector>
#include <map>
#include "HandlerDriver.hxx"

#include "HD_Advantest_LH4_RS232.hxx"
#include "HD_Aetrium_55V8_RS232.hxx"

#include "HD_DeltaCastleRS232.hxx"
#include "HD_DeltaEdgeRS232.hxx"
#include "HD_DeltaFlexRS232.hxx"
#include "HD_DeltaMatrixRS232.hxx"
#include "HD_DeltaSummitRS232.hxx"

#include "HD_EG2001ActiveController.hxx"
#include "HD_EG4080ActiveController.hxx"

#include "HD_MultiTest9308_RS232.hxx"
#include "HD_MultiTest9918_RS232.hxx"
#include "HD_MultiTestRS232.hxx"

#include "HD_Pentamaster_PM60_RS232.hxx"

#include "HD_Rasco_SO2000_RS232.hxx"
#include "HD_Rasco_SO3000_RS232.hxx"

#include "HD_Tesec_4170_RS232.hxx"
#include "HD_Tesec_4380_RS232.hxx"

#include "HD_TSKActiveController.hxx"

#include "HD_Yokogawa_HS2040_RS232.hxx"
#include "HD_Yokogawa_LT935_RS232.hxx"
#include "HD_Yokogawa_LT9730_RS232.hxx"
#include "HD_Yokogawa_LT9900_RS232.hxx"

//int GetGTRecategorizedTotalCount(int gtmode);
//int GetGTBinCounter(int bin, int gtmode);

int GetGTRecategorizedTotalCount(int gtmode) { return 0;}
int GetGTBinCounter(int bin, int gtmode) { return 0;}
// int atoi(const char *buffer) { int val = 0; sscanf(buffer, "%d", &val); return val; }


enum {
    SCAN_CORE,
    SCAN_OUTPUT,
    SCAN_CRITICAL
};

class CscanHandler {
private:
    std::string m_equipmentID;
    std::vector<std::string> m_coreJams;
    std::vector<std::string> m_outputJams;
    std::vector<std::string> m_criticalJams;
    std::map<std::string, std::string, std::less<std::string> > m_commands;

public:
    CscanHandler() : m_equipmentID("Unknown") {}
    virtual ~CscanHandler() {}

    bool scan(const std::string& equipmentID, HandlerDriver& theHandler, bool binWithSerial = false, const std::string& specialBinCmd = "");
    bool writeToCuriConfig(curi::ConfigurationFile& confFile);

private:
    size_t scanJams(HandlerDriver& theHandler, int jamType, unsigned int maxSize, std::vector<std::string>& outVec);

    bool setCommand(const std::string& cmd, const char* setTo) {
        if (NULL == setTo) return false;
        if (0 == strlen(setTo)) return false;
        m_commands[cmd] = std::string(setTo);

        return true;
    }

    bool setCommand(const std::string& cmd, int setTo) {
        char buffer[11024];
        sprintf(buffer, "%d", setTo);
        m_commands[cmd] = std::string(buffer);

        return true;
    }



};


void HandlerSet(const char * inquiry)
{
    if (NULL == inquiry) return;
    if (strlen(inquiry) > 0) std::cout << "HandlerSet: " << inquiry << std::endl;
}

void HandlerQuery(const char* inquiry, char* result, size_t buflen, bool emptyOK)
{
    if (NULL == inquiry) return;
    if (strlen(inquiry) > 0) std::cout << "HandlerQuery: " << inquiry << std::endl;
}

void LogError(const char * fmt, ...)
{
    if (NULL == fmt) return;

}

void TIWaitDelay(int delay)
{
    if (delay > 0) std::cout << "TIWaitDelay: " << delay << std::endl;
}

const char* TIHandlerTypeStr(int handType)
{
    if (handType > 0) std::cout << "TIHandlerTypeStr: " << handType << std::endl;
    return "";
}

boolean OnHardware(void) { return false;}

int ParseDeltaYieldString(const char *handlerstring, int* summary, int maxbin, bool binnumfirst){ return 0;}

int GetGTBinSummaryCounter(int bin, int gtmode) { return 0;}

int GetGTTotalSummaryCount(int gtmode) { return 0;}

int ParseMultiTestYieldString(const char *handlerstring, int *summary, int maxbin) { return 0;}


void WriteTIFile(const char* filename, const char* mode, const char* outstr, int checkrollover, int linefeed) {}

boolean     TWACQueryEQM(const char* inquiry, char* result, int resplen, bool emptyOK) { return true;}






int main(int argc, char* argv[], char *envp[])
{
//	QApplication a( argc, argv, false);

    HD_Advantest_LH4_RS232      Advantest_LH4           (Advantest_LH4_RS232);

    HD_Aetrium_55V8_RS232       Aetrium_55V8            (Aetrium_55V8_RS232);

    HD_DeltaCastleRS232         DeltaCastle             (DeltaCastleRS232);
    HD_DeltaEdgeRS232           DeltaEdge               (DeltaEdgeRS232);
    HD_DeltaFlexRS232           DeltaFlex               (DeltaFlexRS232);
    HD_DeltaMatrixRS232         DeltaMatrix             (DeltaMatrixRS232);
    HD_DeltaSummitRS232         DeltaSummit             (DeltaSummitRS232);

    HD_EG2001ActiveController   EG2001ActiveController  (EG2001ActiveController);
    HD_EG4080ActiveController   EG4080ActiveController  (EG4080ActiveController);

    HD_MultiTest9308_RS232      MultiTest9308           (MultiTest9308_RS232);
    HD_MultiTest9918_RS232      MultiTest9918           (MultiTest9918_RS232);
    HD_MultiTestRS232           MultiTest               (MultiTestRS232);

    HD_Pentamaster_PM60_RS232   Pentamaster_PM60        (Pentamaster_PM60_RS232);

    HD_Rasco_SO2000_RS232       Rasco_SO2000            (Rasco_SO2000_RS232);
    HD_Rasco_SO3000_RS232       Rasco_SO3000            (Rasco_SO3000_RS232);

    HD_Tesec_4170_RS232         Tesec_4170              (Tesec_4170_RS232);
    HD_Tesec_4380_RS232         Tesec_4380              (Tesec_4380_RS232);

    HD_TSKActiveController      TSKActiveController     (TSKActiveController);


    HD_Yokogawa_HS2040_RS232    Yokogawa_HS2040     (Yokogawa_HS2040_RS232);
    HD_Yokogawa_LT935_RS232     Yokogawa_LT935      (Yokogawa_LT935_RS232);
    HD_Yokogawa_LT9730_RS232    Yokogawa_LT9730     (Yokogawa_LT9730_RS232);
    HD_Yokogawa_LT9900_RS232    Yokogawa_LT9900     (Yokogawa_LT9900_RS232);

    CscanHandler outReview;
    std::string inFile("/opt/ateTools/curi/unison/config/curi_configuration.dtd");
    // std::string inFile("curi_conf.xml");
    curi::ConfigurationFile l_curiConf(inFile);

    outReview.scan("Advantest_LH4_RS232", Advantest_LH4, true);        outReview.writeToCuriConfig(l_curiConf);

    outReview.scan("Aetrium_55V8_RS232", Aetrium_55V8, true);        outReview.writeToCuriConfig(l_curiConf);

    outReview.scan("DeltaCastleRS232", DeltaCastle, true);         outReview.writeToCuriConfig(l_curiConf);
    outReview.scan("DeltaEdgeRS232", DeltaEdge, true);             outReview.writeToCuriConfig(l_curiConf);
    outReview.scan("DeltaFlexRS232", DeltaFlex, false);            outReview.writeToCuriConfig(l_curiConf);
    outReview.scan("DeltaMatrixRS232", DeltaMatrix, true);         outReview.writeToCuriConfig(l_curiConf);
    outReview.scan("DeltaSummitRS232", DeltaSummit, false, "AE");  outReview.writeToCuriConfig(l_curiConf);

    outReview.scan("EG2001ActiveController", EG2001ActiveController, true);  outReview.writeToCuriConfig(l_curiConf);
    outReview.scan("EG4080ActiveController", EG4080ActiveController, true);  outReview.writeToCuriConfig(l_curiConf);

    outReview.scan("MultiTest9308_RS232", MultiTest9308, true);     outReview.writeToCuriConfig(l_curiConf);
    outReview.scan("MultiTest9918_RS232", MultiTest9918, true);     outReview.writeToCuriConfig(l_curiConf);
    outReview.scan("MultiTestRS232", MultiTest, false);             outReview.writeToCuriConfig(l_curiConf);

    outReview.scan("Pentamaster_PM60_RS232", Pentamaster_PM60, true);        outReview.writeToCuriConfig(l_curiConf);

    outReview.scan("Rasco_SO2000_RS232", Rasco_SO2000, true);        outReview.writeToCuriConfig(l_curiConf);
    outReview.scan("Rasco_SO3000_RS232", Rasco_SO3000, true);        outReview.writeToCuriConfig(l_curiConf);

    outReview.scan("Tesec_4170_RS232", Tesec_4170, true);        outReview.writeToCuriConfig(l_curiConf);
    outReview.scan("Tesec_4380_RS232", Tesec_4380, true);        outReview.writeToCuriConfig(l_curiConf);

    outReview.scan("TSKActiveController", TSKActiveController, true);  outReview.writeToCuriConfig(l_curiConf);

    outReview.scan("Yokogawa_HS2040_RS232", Yokogawa_HS2040, false); outReview.writeToCuriConfig(l_curiConf);
    outReview.scan("Yokogawa_LT935_RS232", Yokogawa_LT935, true);  outReview.writeToCuriConfig(l_curiConf);
    outReview.scan("Yokogawa_LT9730_RS232", Yokogawa_LT9730, true);  outReview.writeToCuriConfig(l_curiConf);
    outReview.scan("Yokogawa_LT9900_RS232", Yokogawa_LT9900, true);  outReview.writeToCuriConfig(l_curiConf);

    l_curiConf.writeToFile();

    return 0;
}

bool CscanHandler::writeToCuriConfig(curi::ConfigurationFile& confFile)
{
    confFile.addEquipment(m_equipmentID, "p849");

    confFile.onEquipment(m_equipmentID).addCommunications("RS232_IF");
//	confFile.onEquipment(m_equipmentID).onCommunications("RS232_IF").setAtt("Library", "curi_comms_loopback");
//	confFile.onEquipment(m_equipmentID).onCommunications("RS232_IF").updateSetting("Loopback Mode", "p849");

    confFile.onEquipment(m_equipmentID).onCommunications("RS232_IF").updateSetting("PORT", "/dev/ttyS4");
    confFile.onEquipment(m_equipmentID).onCommunications("RS232_IF").updateSetting("BAUD", "9600");
    confFile.onEquipment(m_equipmentID).onCommunications("RS232_IF").updateSetting("Parity", "NONE");
    confFile.onEquipment(m_equipmentID).onCommunications("RS232_IF").updateSetting("StopBit", "ONE");
    confFile.onEquipment(m_equipmentID).onCommunications("RS232_IF").updateSetting("DataSize", "8");
    confFile.onEquipment(m_equipmentID).onCommunications("RS232_IF").updateSetting("Timeout", "500");
    confFile.onEquipment(m_equipmentID).onCommunications("RS232_IF").updateSetting("STX ETX", "TRUE");
    confFile.onEquipment(m_equipmentID).onCommunications("RS232_IF").updateSetting("Termination", "");

    // confFile.onEquipment(m_equipmentID).onCommunications("RS232_IF").removeSetting("Termination");


    confFile.addSettings(m_equipmentID, m_commands);
    confFile.addSettings(m_equipmentID, "Output Jams", "jam", m_outputJams);
    confFile.addSettings(m_equipmentID, "Core Jams", "jam", m_coreJams);
    confFile.addSettings(m_equipmentID, "Critical Jams", "jam", m_criticalJams);
    return true;
}


size_t CscanHandler::scanJams(HandlerDriver& theHandler, int jamType, unsigned int maxSize, std::vector<std::string>& outVec)
{
    if (outVec.size() > 0) outVec.clear();

    const char *l_jam = NULL;

    for (unsigned int idx = 0; idx < maxSize; idx++) {
        if (SCAN_CORE == jamType)     l_jam = theHandler.GetCoreJam(idx);
        else if (SCAN_OUTPUT == jamType)   l_jam = theHandler.GetOutputJam(idx);
        else if (SCAN_CRITICAL == jamType) l_jam = theHandler.GetCriticalJam(idx);
        else return outVec.size();

        if (NULL == l_jam) return outVec.size();
        if (0 == strlen(l_jam)) return outVec.size();

        outVec.push_back(l_jam);
    }

    return outVec.size();
}

bool CscanHandler::scan(const std::string& equipmentID, HandlerDriver& theHandler, bool binWithSerial, const std::string& specialBinCmd) 
{
    bool ok = true;

    std::cout << "Processing " << equipmentID << std::endl;

    m_equipmentID = equipmentID;
    try {
        m_commands.clear();

        scanJams(theHandler, SCAN_CORE, 256, m_coreJams); 
        scanJams(theHandler, SCAN_OUTPUT, 256, m_outputJams); 
        scanJams(theHandler, SCAN_CRITICAL, 256, m_criticalJams); 

        if (binWithSerial) setCommand("Bin with serial", "TRUE");
        if (specialBinCmd.length() > 0) setCommand("Binning Method", specialBinCmd.c_str());

        setCommand("SPC Type", theHandler.HandlerGetSPCTypeString());
        setCommand("Handler Type", theHandler.HandlerTypeString());
        setCommand("Start Handler", theHandler.HandlerGetStartString());
        setCommand("Stop Handler", theHandler.HandlerGetStopString());
        setCommand("Get Contactor Set Point", theHandler.HandlerGetContactorSetPointString());
        setCommand("Set Contactor Set Point", theHandler.HandlerSetContactorSetPointString());
        setCommand("Get Actual Temperature", theHandler.HandlerGetContactorActualTempString());
        setCommand("Get High GuardBand", theHandler.HandlerGetHighGuardbandString());
        setCommand("Get Low GuardBand", theHandler.HandlerGetLowGuardbandString());
        setCommand("Set High GuardBand", theHandler.HandlerSetHighGuardbandString());
        setCommand("Set Low GuardBand", theHandler.HandlerSetLowGuardbandString());
        setCommand("Get Soak Time", theHandler.HandlerGetSoakTimeString());
        setCommand("Set Soak Time", theHandler.HandlerSetSoakTimeString());
        setCommand("Contactor", theHandler.HandlerGetIntocontactorString());
        setCommand("Contactor Compare Enable", theHandler.HandlerGetIntocontactorCompareString(1));
        setCommand("Contactor Compare Disable", theHandler.HandlerGetIntocontactorCompareString(0));
        setCommand("Contactor ON", theHandler.HandlerSetIntocontactorString(1));
        setCommand("Contactor OFF", theHandler.HandlerSetIntocontactorString(0));
        setCommand("Get Yield Bin Number First", (theHandler.HandlerYieldBinNumFirst() ? "TRUE" : "FALSE"));
        setCommand("Get Yield", theHandler.HandlerGetYieldString());
        setCommand("Clear Yield", theHandler.HandlerClearYieldString());
        setCommand("Get Sort Yield", theHandler.HandlerGetSortYieldString());
        setCommand("Clear Sort Yield", theHandler.HandlerClearSortYieldString());
        setCommand("Get Auto Reprobe", theHandler.HandlerGetAutoReprobeString());
        setCommand("Retract", theHandler.HandlerRetractString());
        setCommand("Insert", theHandler.HandlerInsertString());
        setCommand("Jam Number", theHandler.HandlerGetJamNumberString());
        setCommand("Temperature Enabled", theHandler.HandlerGetTempEnableString());
        setCommand("Status", theHandler.HandlerGetStatusString());
        setCommand("Type", theHandler.HandlerGetTypeString());
        setCommand("Site Map", theHandler.HandlerGetSiteMapString());
        setCommand("Number of Sites", theHandler.HandlerGetNumSitesString());
        setCommand("Handler ID", theHandler.HandlerGetIDString());
        setCommand("Software Version", theHandler.HandlerGetSWVersionString());
        setCommand("Socket Delay", theHandler.HandlerGetSocketDelayString());
        setCommand("X Dimension", theHandler.HandlerGetXDimString());
        setCommand("Y Dimension", theHandler.HandlerGetYDimString());
        setCommand("Package", theHandler.HandlerGetPkgString());
        setCommand("GTR", theHandler.HandlerGetGTRString());
        setCommand("GTVR", theHandler.HandlerGetGTVRString());
        setCommand("GTR ON", theHandler.HandlerSetGTREnableString());
        setCommand("GTR OFF", theHandler.HandlerSetGTRDisableString());
        setCommand("GTR Enabled", theHandler.HandlerGetGTREnableString());
        setCommand("GTS", theHandler.HandlerGetGTSString());
        setCommand("HandlerRedLightON", theHandler.HandlerSetRedLightString(1));
        setCommand("HandlerRedLightOFF", theHandler.HandlerSetRedLightString(0));
        setCommand("Security Level", theHandler.HandlerGetSecurityLevelString());

        setCommand("Number of Temperature Zones", theHandler.HandlerNumberContactorTempZones());
        setCommand("Empty Status Check", theHandler.HandlerEmptyStatusCheckValue());
        setCommand("Handler Doors Status Check", theHandler.HandlerDoorsStatusCheckValue());

        setCommand("Max Handler Hard Bin", theHandler.GetMaxHandlerBin());
        setCommand("Max Hard Bin", theHandler.GetMaxLegalHardBin());
        setCommand("Retest Hard Bin", theHandler.GetHandlerRetestBin());
        setCommand("Poll For Parts", theHandler.GetPollForPartsQueryString());
        int maj = 0, min = 0;
        theHandler.HandlerGetMinSWRev(maj, min);

        setCommand("Minimum Software Major Revision", maj);
        setCommand("Minimum Software Minor Revision", min);
        setCommand("Operator Security Level", theHandler.HandlerOperatorSecurityLevelValue());
        setCommand("Max Handler Rule 10 Missing Units Allowed", theHandler.GetMaxHandlerRule10MissingUnitsAllowed());
        setCommand("Max Handler Rule 28 Missing Units Allowed", theHandler.GetMaxHandlerRule28MissingUnitsAllowed());
        setCommand("Handler Package", theHandler.HandlerGetPackage());
    } catch (...) {
        ok = false;
    }

    return ok;
}
