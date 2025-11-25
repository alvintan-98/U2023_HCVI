/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "cosmlib/unit_test/UnitTest.h"

#include "externalbus/ExternalBusInterface.h"
#include "externalbus/BusInfo.h"
#include "externalbus/InstrumentIdQuery.h"
#include "externalbus/BusTypeController.h"
#include "externalbus/ExternalInstrument.h"
#include "externalbus/DataAccess.h"
#include "externalbus/BusAccess.h"
#include "externalbus/BusInstanceController.h"

#include <vector>
#include <algorithm>
#include <string>

using namespace LTXC;
using namespace LTXC::ExtItf;
class ExternalBusTest : public Cosmos::UnitTest {
public:
    ExternalBusTest(int argc, char **argv);
    ~ExternalBusTest() {};
    void Run();
private:
    bool testProbeInstr();
    bool testProbeInstrGpib();
    bool testProbeInstrUsb();
    bool testDataAccess(const ExternalInstrument &, const std::string &);
    bool testBusAccess(const ExternalInstrument&, const std::string &, const std::string &, const bool, const std::string);
    bool testGetControllers();
    bool testGetControllerNames();
    bool testGetInstanceTable(const BusTypeController&);
    bool testLogging(const ExternalInstrument&);
};

struct BusInfoInstrId {
    BusInfoInstrId(BusInfo &bI, InstrumentIdQuery &id)
        : busInfo(bI)
        , idQ(id) {}
    BusInfo &busInfo;
    InstrumentIdQuery &idQ;
};

namespace {
    const std::string stubPluginPath("/vobs/lc-comp/core/externalbus/unit_test/stubDrivers/libs");
    const std::string _utDir("/vobs/lc-comp/core/externalbus/unit_test/");
    /* should contain names of all BusTypeController plugins in stubPluginPath
     * note the last one does not exist, for negative testing
     */
    const std::vector<std::string > expectedStubPlugins {{ "stubGpib", "stubUsb", "Stub" }};


    BusInfo stubGpib22("stubGpib", 22);
    BusInfo stubGpib11("stubGpib", 11);
    BusInfo stubGpib15("stubGpib", 15);
    BusInfo stubGpib14("stubGpib", 14);
    InstrumentIdQuery anHpMeterId("An HP Meter", "?IDN");
    InstrumentIdQuery telP8Id("TEL P8", "?ID*");
    InstrumentIdQuery handlerId("Handler", "ID");
    InstrumentIdQuery invalidInstrId("notValidInstrument", "IDN");
    const std::vector<BusInfoInstrId> stubGpibBusInfoIds {{ 
        BusInfoInstrId (
            stubGpib22,
            anHpMeterId
        ),
        BusInfoInstrId (
            stubGpib11,
            telP8Id
        ),
        BusInfoInstrId (
            stubGpib15,
            handlerId
        ),
        BusInfoInstrId (
            stubGpib14,
            invalidInstrId
        )
    }};

    BusInfo stubUsb("stubUsb");
    InstrumentIdQuery anotherTELId("anotherTEL", "V2");
    InstrumentIdQuery hpMeterIdnId("HP Meter", "?IDN*");
    InstrumentIdQuery usbHandlerId("UsbHandler", "ID");
    const std::vector<BusInfoInstrId> stubUsbBusInfoIds {{     
        BusInfoInstrId (
            // don't care what serial device # we are
            stubUsb,
            anotherTELId
        ),
        BusInfoInstrId (
            stubUsb,
            hpMeterIdnId
        ),
        BusInfoInstrId (
            stubUsb,
            usbHandlerId
        )
    }};

    const std::string _gpibAddr("IbcPAD"); // 0-30 ok
    const std::string _IbcTMO("IbcTMO"); // 0-17 ok

    const std::string _serialBaud("BAUD"); // 110, 300, 600, 1200 ok values
    const std::string _serialDataSize("DataSize"); // 5-8 ok

    std::map<std::string, std::vector<std::string> > _instanceNames { {"stubGpib", {"gpib0", "gpib1", "gpib2"} }, {"stubUsb", {"Serial5", "Serial6", "Serial32", "USB-Serial7", "USB-Serial9", "USB-Serial34", "USB-TMC8", "USB-TMC10", "USB-TMC12"} } };

    const int numTimeStampChars(29);
    bool compareFiles(const std::string& p1, const std::string& p2) {
        //bool keepGoing(false), good(false);
        std::ifstream f1(p1, std::ifstream::ate);
        std::ifstream f2(p2, std::ifstream::ate);

        if (f1.fail() || f2.fail()) {
            return false; //file problem
        }

        if (f1.tellg() != f2.tellg()) {
            return false; //size mismatch
        }

        //seek back to beginning and use std::equal to compare contents
        f1.seekg(0, std::ifstream::beg);
        f2.seekg(0, std::ifstream::beg);

        std::string f1String(""), f2String(""), trimmedF1(""), trimmedF2("");        
        do {
            f1String.clear();
            f2String.clear();
            trimmedF1.clear();
            trimmedF2.clear();
            getline(f1, f1String);
            getline(f2, f2String);
            if (f1String.empty() && f2String.empty()) return true;
            if (f1String.empty() || f2String.empty()) return false;
            if ((f1String.length() > numTimeStampChars) && (f2String.length() > numTimeStampChars)) {
                f1String.erase(0, numTimeStampChars);
                f2String.erase(0, numTimeStampChars);
            } else if (f1String[0] == '\t' && f2String[0] == '\t') {
                return true;
            }
            if (f1String.compare(f2String) != 0) {
                return false;
            }
        } while (true);
        return false;
    }

    ExternalBusInterface &ebi(ExternalBusInterface::getInstance(stubPluginPath));
}


ExternalBusTest::ExternalBusTest(int argc, char **argv) {

}

void ExternalBusTest::Run() {
    UT_CONFIRM(testProbeInstr());
    UT_CONFIRM(testGetControllers());
    UT_CONFIRM(testGetControllerNames());
}

bool ExternalBusTest::testProbeInstrGpib() {
    bool success(false);
    const ExternalInstrument &gpibHpMeter(ebi.probeInstr(stubGpibBusInfoIds[0].busInfo, stubGpibBusInfoIds[0].idQ));

    success = (gpibHpMeter.getInstrumentIdQuery().getExpectedResponse().compare(stubGpibBusInfoIds[0].idQ.getExpectedResponse()) == 0);
    
    const ExternalInstrument &gpibTELP8(ebi.probeInstr(stubGpibBusInfoIds[1].busInfo, stubGpibBusInfoIds[1].idQ));
    success = (gpibTELP8.getInstrumentIdQuery().getExpectedResponse().compare(stubGpibBusInfoIds[1].idQ.getExpectedResponse()) == 0);

    const ExternalInstrument &gpibHandler(ebi.probeInstr(stubGpibBusInfoIds[2].busInfo, stubGpibBusInfoIds[2].idQ));

    success = (gpibHandler.getInstrumentIdQuery().getExpectedResponse().compare(stubGpibBusInfoIds[2].idQ.getExpectedResponse()) == 0);

    const ExternalInstrument &invalidGpibInstr(ebi.probeInstr(stubGpibBusInfoIds[3].busInfo, stubGpibBusInfoIds[3].idQ));

    success = success ? (invalidGpibInstr.getInstrumentIdQuery().getExpectedResponse().compare(stubGpibBusInfoIds[3].idQ.getExpectedResponse()) != 0) : success;

    success = success ? (invalidGpibInstr.getInstrumentIdQuery().getExpectedResponse().compare(ExternalInstrument::getNullExtInstr().getInstrumentIdQuery().getExpectedResponse()) == 0) : success;

    success = success ? testDataAccess(invalidGpibInstr, DataAccess::NullReadReturn) : success;
    success = success ? testDataAccess(gpibHpMeter, "successful read") : success;

    success = success ? testDataAccess(gpibTELP8, "successful read") : success;

    success = success ? testDataAccess(gpibHandler, "successful read") : success;

    success = success ? testBusAccess(gpibHpMeter, _gpibAddr, "31", false, "stubGpib") : success;

    success = success ? testBusAccess(gpibHpMeter, _gpibAddr, "29", true, "stubGpib") : success;

    success = success ? testLogging(gpibHpMeter) : success;

    success = success ? testLogging(gpibTELP8) : success;

    success = success ? testLogging(gpibHandler) : success;

    return success;
}

bool ExternalBusTest::testProbeInstrUsb() {
    bool success(false);

    const ExternalInstrument &usbTEL(ebi.probeInstr(stubUsbBusInfoIds[0].busInfo, stubUsbBusInfoIds[0].idQ));

    success = (usbTEL.getInstrumentIdQuery().getExpectedResponse().compare(stubUsbBusInfoIds[0].idQ.getExpectedResponse()) == 0);

    const ExternalInstrument &usbHpMeter(ebi.probeInstr(stubUsbBusInfoIds[1].busInfo, stubUsbBusInfoIds[1].idQ));

    success = (usbHpMeter.getInstrumentIdQuery().getExpectedResponse().compare(stubUsbBusInfoIds[1].idQ.getExpectedResponse()) == 0);


    success = success ? testDataAccess(usbTEL, "Successful Read") : success;

    success = success ? testDataAccess(usbHpMeter, "Successful Read") : success;

    success = success ? testBusAccess(usbTEL, _serialBaud, "110", true, "stubUsb") : success;

    success = success ? testBusAccess(usbHpMeter, _serialDataSize, "9", false, "stubUsb") : success;

    success = success ? testLogging(usbTEL) : success;

    success = success ? testLogging(usbHpMeter) : success;

    return success;
}

bool ExternalBusTest::testLogging(const ExternalInstrument &instr) {
    static int instNum(0);
    bool success(true);
    DataAccess &dataAccess(const_cast<DataAccess &>(instr.getDataAccess()));
    std::string instrName(instr.name());
    std::replace_if(instrName.begin(), instrName.end(), ::isspace, '_');
    std::stringstream fileName;
    fileName << _utDir << instrName << "_" << instNum;
    std::string fileNameStr(fileName.str());
    fileNameStr += ".txt";
    std::string goldFileNameStr(fileName.str());
    goldFileNameStr += ".gold";
    dataAccess.setTraceFileName(fileNameStr);
    dataAccess.enableTrace(true);

    dataAccess.write("first write");

    dataAccess.write("second write");

    dataAccess.enableTrace(false);

    dataAccess.write("should not see this write");

    dataAccess.enableTrace(true);

    dataAccess.read();

    dataAccess.write("final write");

    dataAccess.enableTrace(false);

    instNum++;

    success = compareFiles(fileNameStr, goldFileNameStr);

    return success;
}

bool ExternalBusTest::testProbeInstr() {
    bool success(true);

    UT_CONFIRM(testProbeInstrGpib());
    UT_CONFIRM(testProbeInstrUsb());

    return success;
}

bool ExternalBusTest::testDataAccess( const ExternalInstrument & extInstr
                                    , const std::string & expectedReadResponse) { 
    bool success(false);

    success = (extInstr.getDataAccess().read().compare(expectedReadResponse) == 0);

    return success;
}
bool ExternalBusTest::testBusAccess( const ExternalInstrument & extInstr 
                                   , const std::string &configItemName
                                   , const std::string &configItemValue
                                   , const bool successExpected
                                   , const std::string typeName) {
    bool success(false), found(false), typeSuccess(false);
    
    BusConfigList configList(extInstr.getBusAccess().getBusConfigList());

    auto endIt = configList.end();
    for (auto it = configList.begin(); it != endIt; ++it) {
        if ((*it).setting.compare(configItemName) == 0) {
            (*it).value = configItemValue;
            found = true;
            break;
        }
    }
    if (!found) { success = !successExpected; }
    else {
        try {
            // throws exception if a value is invalid for a given setting
            const_cast<BusAccess &>(extInstr.getBusAccess()).setBusConfig(configList);
            // no exception means the value was valid for this setting
            success = true;
        } catch (Cosmos::OutOfBounds &e) {
            success = false;
        }

        if (success) { // update done successfully, now let's verify it is set
            bool confirmationSuccess(false);
            configList = extInstr.getBusAccess().getBusConfigList();
            auto confirmEndIt = configList.end();
            for (auto confirmIt = configList.begin(); confirmIt != confirmEndIt; ++confirmIt) {
                if ((*confirmIt).setting.compare(configItemName) == 0) {
                    if ((*confirmIt).value.compare(configItemValue) == 0) confirmationSuccess = true;
                    break;
                }
            }
            success = confirmationSuccess;
        }
    }
    const std::string type(extInstr.getBusAccess().getType());
    typeSuccess = (type.compare(typeName) == 0);
    if (!typeSuccess) success = !successExpected;

    return success == successExpected;
}


bool ExternalBusTest::testGetControllers() {
    bool success(true);
    auto endIt = expectedStubPlugins.cend();
    for (auto it = expectedStubPlugins.cbegin(); success && (it != endIt); ++it) {
        const BusTypeController &thisPlugin(ebi.getController(*it));
        const std::string &pluginName(thisPlugin.getName());

        if (pluginName.compare(*it) != 0) {
            if ((*it).compare("Stub") != 0)
                success = false;
            break;
        }

        success = testGetInstanceTable(thisPlugin);
    }


    return success;
}

bool ExternalBusTest::testGetControllerNames() {
    bool success(false);

    const int numExpectedStubControllerLibraries(expectedStubPlugins.size());

    const std::vector<std::string> detectedLibraries(ebi.getControllerNames());
    const int numDetectedLibraries(detectedLibraries.size());

    // one of the expected controller libraries ("Stub") shouldn't exist
    success = numDetectedLibraries == (numExpectedStubControllerLibraries - 1);

    auto endIt = expectedStubPlugins.end();
    auto detectedIt = detectedLibraries.begin();
    auto detectedEndIt = detectedLibraries.end();
    //auto findDetectedIt = detectedLibraries.begin();
    for (auto it = expectedStubPlugins.cbegin(); success && (it != endIt); ++it) {
        success = (std::find(detectedIt, detectedEndIt, *it) != detectedEndIt);
        if (((*it).compare("Stub") == 0) && !success) success = true;
    }

    return success;
}

bool ExternalBusTest::testGetInstanceTable(const BusTypeController& typeController) {
    bool success(true);

    const std::string busName(typeController.getName());

    BusInstanceTable busInstanceTable;

    const_cast<BusTypeController &>(typeController).findInstances(busInstanceTable);

    int numInstances(0);
    std::vector<std::string> expectedInstances;

    try {
        expectedInstances = _instanceNames.at(busName);
        numInstances = expectedInstances.size();
    } catch (std::out_of_range &e) { success = false; }

    success = success ? (numInstances == busInstanceTable.size()) : success;

    if (success) {
        auto endIt = busInstanceTable.cend();
        for (auto it = busInstanceTable.cbegin(); success && (it != endIt); ++it) {
            auto found = std::find(expectedInstances.cbegin(), expectedInstances.cend(), (*it)->getInstanceName());
            if (found == expectedInstances.cend()) success = false;
        }
    }

    return success;
}

int main(int argc, char **argv) {
    ExternalBusTest eBTest(argc, argv);
    eBTest.DoRun();
    return 0;
}
