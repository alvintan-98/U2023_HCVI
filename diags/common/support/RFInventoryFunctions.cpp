#include "RFInventoryFunctions.h"
#include "RFCommonFunctions.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "Source/IDrivers/DigHsb/DigHsb.h"
#include "core/instrument_generic/generic/InstrumentModule.h"
#include "Source/IDrivers/InitTester.h"
#include "common/support/RFMacrosFunctions.h"


using namespace std;

namespace RFFunctions
{

    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    void Inventory()
    {
        if(Trace) cout << "\nInventory( ) ENTER" << endl;
     
        // Inventory

        cout << endl << 
        endl << "********************************************************************************" << endl;
        cout <<    "*************************    System Inventory    **************************"   << endl;
        cout << "********************************************************************************" << endl << endl;
        StringS dlogMessage = "";
        StringS ManuFactureString = "";
        StringS GeneratorTypeString = "";
        StringS GeneratorIDString = "";
        StringS GeneratorFirmWare = "";
        StringS GeneratorSerialNumber = "";
        StringS readString = "";
        StringS readPN = "";
        int commaCount, lastComma;
        int crPos;
        
        BoolS SWGsAreCalibrated;
        BoolS DIGHSBsAreCalibrated;

        BoolS SWGsAreInstalled;
        float SGSKernalVersion;

        const int maxNumAwgSlots = 2; // One Source, not including the LO
        SWGsAreCalibrated = true;
        bool foundFirstAWG = false;

        for( int awgSlotIndex = 1; awgSlotIndex <=maxNumAwgSlots; awgSlotIndex++ )
        {
            //Skip empty slots
            IntS  awgTesterBusSlot = 1;
            IF_TESTER awgTesterBusSlot = RFDIAG.GetAWGSlot(awgSlotIndex);  // RF32 xseries slots {9,10,13,21};

            if(awgTesterBusSlot < 0 || IS_SIM)
            {
                continue;
            }
            //found Valid AWG
            SWGsAreInstalled = true;

            //Only dlog header for First AWG found
            if(!foundFirstAWG)
            {
                dlogMessage = StringS("***************************          SWGHSB          ***************************\n");
                DLOG_MESSAGE(1, dlogMessage);
                foundFirstAWG = true;
            }

            readString = SYSTEMDIAG.ReadPartNumber(awgTesterBusSlot);
            readPN   = readString.Substring(0, 8);

            dlogMessage = StringS("Slot ") + awgTesterBusSlot + StringS("\n");
            DLOG_MESSAGE(1, dlogMessage);

            // Part Number
            dlogMessage = StringS("\tSWGHSB Part Number    ") + SYSTEMDIAG.ReadPartNumber(awgTesterBusSlot) + StringS("\n");
            DLOG_MESSAGE(1, dlogMessage);

            // Serial Number
            dlogMessage = StringS("\tSWGHSB Serial Number  ") + SYSTEMDIAG.ReadSerialNumber(awgTesterBusSlot) + StringS("\n");
            DLOG_MESSAGE(1, dlogMessage);

            //Board Version
            dlogMessage = StringS("\tSWGHSB Board Version  ") + SYSTEMDIAG.ReadBoardVersion(awgTesterBusSlot) + StringS("\n");
            DLOG_MESSAGE(1, dlogMessage);

            //Board Revision
            dlogMessage = StringS("\tSWGHSB Board Revision ") + SYSTEMDIAG.ReadBoardRevision(awgTesterBusSlot) + StringS("\n");
            DLOG_MESSAGE(1, dlogMessage);

            //FPGA Revisiom
            LTXC::Core::Instrument *awg(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(awgTesterBusSlot));
            unsigned int FPGA_Revision = awg->getModule("AWGHSB").getFpga("AWGHSB_BI").getDesignRev();
            char message[256] ="";
            sprintf( message, "\tSWGHSB FPGA Revision  %d\n", FPGA_Revision);
            DLOG_MESSAGE(1, message);

            //Calibration State
            StiAwgHsb *awghsbDriver = (StiAwgHsb *)GetIDriverPointer(TH_SLOT_AWGHSB);
            StiAwgHsbBoard *awghsbboard  = awghsbDriver->GetBoard(awgTesterBusSlot);
            CCV_STATE  SWGCalStatus = awghsbboard->GetCalibrated();
            if(SWGCalStatus == CCV_PASSED)
            {
                dlogMessage = StringS("\tSWGHSB Cal State      CALIBRATED") + StringS("\n\n");
            }
            else
            {
                dlogMessage = StringS("\tSWGHSB Cal State      NOT Calibrated") + StringS("\n\n");
                SWGsAreCalibrated = false;
            }
            DLOG_MESSAGE(1, dlogMessage);
        } // for awgSlotIndex

    dlogMessage = StringS("***************************          DIG HSB or HB          ***************************\n");
    DLOG_MESSAGE(1, dlogMessage);

    StringS digType = "";
    StringS digPN = "";
    BoolS IsDIGHB = true;
    IF_TESTER IsDIGHB = RFDIAG.IsHummingbird();
    if(IsDIGHB)
    {
        digType = "DIGHB";
        digPN = "974-XXXX";
    }
    else
    {
        digType = "DIGHSB";
        digPN = "974-1004";
        DIGHSBsAreCalibrated = true;
    }

    int maxNumDigSlots = 0;
    IF_TESTER maxNumDigSlots = (int)RFDIAG.GetNumDIGs();  // DIGHSB<=4(2 per slot) DIGHB<=2(4 per slot)
    for( int digSlotIndex = 0; digSlotIndex < maxNumDigSlots; digSlotIndex++ )
    {
        // Skip empty slots
        IntS  digTesterBusSlot = RFDIAG.GetDIGSlot(digSlotIndex); // x-series DIGHSB slots {12,11,21,13};
        if( ( digTesterBusSlot < 0) || IS_SIM )
        {
            continue;
        }

        // Identify slots with wrong instrumets
        readString = SYSTEMDIAG.ReadPartNumber(digTesterBusSlot);
        readPN   = readString.Substring(0, 8);

        dlogMessage = StringS("Slot ") + digTesterBusSlot +  StringS("\n");
        DLOG_MESSAGE(1, dlogMessage);

        // Part Number
        dlogMessage = StringS("\t") + digType + StringS(" Part Number     ") + SYSTEMDIAG.ReadPartNumber(digTesterBusSlot) + StringS("\n");
        DLOG_MESSAGE(1, dlogMessage);

        // Serial Number
        dlogMessage = StringS("\t") + digType + StringS(" Serial Number   ") + SYSTEMDIAG.ReadSerialNumber(digTesterBusSlot) + StringS("\n");
        DLOG_MESSAGE(1, dlogMessage);

        //Board Version
        dlogMessage = StringS("\t") + digType + StringS(" Board Version   ") + SYSTEMDIAG.ReadBoardVersion(digTesterBusSlot) + StringS("\n");
        DLOG_MESSAGE(1, dlogMessage);

        //Board Revision
        dlogMessage = StringS("\t") + digType + StringS(" Board Revision  ") + SYSTEMDIAG.ReadBoardRevision(digTesterBusSlot) + StringS("\n");
        DLOG_MESSAGE(1, dlogMessage);

        //FPGA Revision
        LTXC::Core::Instrument *dig = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(digTesterBusSlot);
        if(IsDIGHB)
        {
            // DIGHB revision format is MM.NN.BB (MAJ_REV.MIN_REV.BLD_REV)
            unsigned int FPGA_Revision = dig->getModule("SEG1").getFpga("DIGHB").getDesignRev();
            IO.Print(dlogMessage, "\tDIGHB FPGA Revision   %hu.%hu.%hu", (UnsignedS)((FPGA_Revision >> 16) & 0xFF), (UnsignedS)((FPGA_Revision >> 8) & 0xFF), (UnsignedS)(FPGA_Revision & 0xFF));
            DLOG_MESSAGE(1, dlogMessage);
        }
        else
        {
            unsigned int FPGA_Revision = dig->getModule("DIGHSB").getFpga("DIGHSB_BI").getDesignRev();
            char message[256] ="";
            sprintf( message, "\tDIGHSB FPGA Revision   %d\n", FPGA_Revision);
            DLOG_MESSAGE(1, message);
        }

        //Digitizer Calibration State
        if(IsDIGHB)
        {
            // DIGHB does not require Calibration
        }
        else
        {
            // DIGHSB must be calibrated
            StiDigHsb *dighsbDriver = (StiDigHsb *)GetIDriverPointer(TH_SLOT_DIGHSB);
            StiDigHsbBoard *dighsbboard  = dighsbDriver->GetBoard(digTesterBusSlot);
            CCV_STATE  DIGHSBCalStatus = dighsbboard->GetCalibrated();
            if(DIGHSBCalStatus == CCV_PASSED)
            {
                dlogMessage = StringS("\tDIGHSB Cal State       CALIBRATED") + StringS("\n\n");
            }
            else
            {
                dlogMessage = StringS("\tDIGHSB Cal State       NOT CALIBRATED") + StringS("\n\n");
                DIGHSBsAreCalibrated = false;
            }
            DLOG_MESSAGE(1, dlogMessage);
        }
    } // for digSlotIndex

    //********************************************************************************************************************************************
    //***********************************                        RF Generators                          ******************************************
    //********************************************************************************************************************************************

    IF_TESTER dlogGeneratorInfo();

    //********************************************************************************************************************************************
    //***********************************                        LO Generator                           ******************************************
    //********************************************************************************************************************************************

    //Generator options
    IF_TESTER RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_ID);

    IF_TESTER readString = RFDIAG.ReadGeneratorResponse(RF_GENERATOR_5);

    //Parse the generator string
    for( commaCount = 0, crPos = 0; crPos < readString.Length() && commaCount < 3; crPos++ )
    {
        if(readString[crPos] == ',')
        {
            commaCount++;
            switch( commaCount )
            {
            case 1:
                ManuFactureString   = readString.Substring(0, crPos);  lastComma = crPos; break;
            case 2:
                GeneratorTypeString = readString.Substring(lastComma + 1, crPos - lastComma - 1); lastComma = crPos; break;
            case 3:
                GeneratorIDString   = readString.Substring(lastComma + 1, crPos - lastComma - 1);
                GeneratorFirmWare   = readString.Substring(crPos + 1, readString.Length()); break;
            } //Switch
        } //if = ","
    } //for commaCount

    //parse the serial number
    for( int charcount = 0; charcount < GeneratorIDString.Length(); charcount++ )
    {
        if(GeneratorIDString[charcount] == '/') GeneratorSerialNumber = GeneratorIDString.Substring(charcount + 1, GeneratorIDString.Length());
    }

    std::string const& systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    BoolS IsDMDx = systemType.compare("PHX") == 0;
    
    //Generator options
    PinM rfPin = IsDMDx ? "Slot21_RF_2" : "Slot229_RF_2";
    IF_TESTER RF.DefineSetup("TestSetup", rfPin, RF_MEASURE);
    IF_TESTER RF.ResolveSetup("TestSetup");

    IF_TESTER RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_OPTIONS_ID);
    StringS optString = "";
    IF_TESTER optString = RFDIAG.ReadGeneratorResponse(RF_GENERATOR_5);

    cout << "Generator ID 5" << endl;
    cout << "\tManufacture               " << ManuFactureString << endl;
    cout << "\tGenerator Type            " << GeneratorTypeString << endl;
    //cout<< "\tGeneratorIDString       " <<GeneratorIDString <<endl;
    cout << "\tGenerator FirmWare        " << GeneratorFirmWare << endl;
    cout << "\tGenerator Serial Number   " << GeneratorSerialNumber << endl;
    cout << "\tGenerator Options         " << optString << endl << endl;


    //****************************************************************************************************************************************
    //***********************************                    SGS Kernal Version                           ************************************
    //****************************************************************************************************************************************
    // Collect the SGS Kernal information in a file and read it
    // Line1: Description string
    // Line2: Version number
    system("modinfo sgshost | grep description | sed 's/description: *TODORemoveThis//' > /tmp/SGSVersionInfo.txt");
    system("modinfo sgshost | grep description | sed 's/.*v//' >> /tmp/SGSVersionInfo.txt");

    DLOG_MESSAGE(1, "SGS Kernal Information:");

    bool removeTempFile = true;
    char sgsDescription[512] = "Error - No SGS Host Info Found\n";
    FILE *fp;
    fp = fopen("/tmp/SGSVersionInfo.txt", "r");
    if(fp)
    {
        fgets(sgsDescription, 511, fp);
        fscanf(fp, "%f", &SGSKernalVersion); 
        fclose(fp);
    }
    else
    {
        // datalog message that temporary file could not be opened.
        DLOG_MESSAGE(1, "Internal Software error: Could not find or open temporary file /tmp/SGSVersionInfo.txt");
        removeTempFile = false;
    }
    if(SGSKernalVersion < 3.0)
    {
        removeTempFile = false;
    }
    if(removeTempFile)
    {
        system("rm -f /tmp/SGSVersionInfo.txt");
    }

    dlogMessage = StringS("\t") + StringS(sgsDescription) + StringS("\n");
    DLOG_MESSAGE(1, dlogMessage);

    //*********************************************************************************************************************************************
    //***********************************                        Bricks                                  ******************************************
    //*********************************************************************************************************************************************
    dlogMessage = StringS("**************************            Bricks          **********************\n");
    DLOG_MESSAGE(1, dlogMessage);
    UnsignedS CAGE = 7;         /* Default Values For Brick / Module / Cage */
    static UnsignedS Slot, Offset, Module;
    static StringS  SerialNum, PartNum, BoardVer, BoardRev;


    for( UnsignedS brickIndex = 2; brickIndex <= 2; ++brickIndex )
    {

        UnsignedS brickTesterBusSlot = UTL_VOID;
        IF_TESTER brickTesterBusSlot = RFDIAG.GetBrickSlot((RF_BRICK)((int)brickIndex));
        if( brickTesterBusSlot==UTL_VOID )
        {
            continue;                   //	if the slot is not there, then don't try for it
        }

        UnsignedS PortmoduleIndex = 1;
        UnsignedS MuxmoduleIndex = 1;

        //*********************************************************************************************************************************************
        //***********************************                   Module Support Board                         ******************************************
        //*********************************************************************************************************************************************

        dlogMessage = StringS("Brick Number ") + brickIndex;
        DLOG_MESSAGE(1, dlogMessage);

        // Part Number
        dlogMessage = StringS("\tBrick Part Number ") + SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot) + StringS("\n");
        DLOG_MESSAGE(1, dlogMessage);

        // Serial Number
        dlogMessage = StringS("\tBrick Serial Number ") + SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot) + StringS("\n");
        DLOG_MESSAGE(1, dlogMessage);

        //Board Version
        dlogMessage = StringS("\tBrick Version ") + SYSTEMDIAG.ReadBoardVersion(brickTesterBusSlot) + StringS("\n");
        DLOG_MESSAGE(1, dlogMessage);

        //Board Revisiom
        dlogMessage = StringS("\tBrick Revision ") + SYSTEMDIAG.ReadBoardRevision(brickTesterBusSlot) + StringS("\n");
        DLOG_MESSAGE(1, dlogMessage);

        // FPGA Revisiom
        dlogMessage = StringS("\tModule Controller FPGA Revision ") + RFDIAG.GetFPGARevision(brickIndex) + StringS("\n\n");
        DLOG_MESSAGE(1, dlogMessage);


        //**********************************************************************************************************************************************
        //***********************************                        Modules                              **********************************************
        //**********************************************************************************************************************************************

        for( UnsignedS moduleIndex = 1; moduleIndex <= 6; ++moduleIndex )
        {

            IntS brickTesterBusSlot = RFDIAG.GetBrickSlot( (RF_BRICK)((int)brickIndex) );

            if(moduleIndex == 1 || moduleIndex == 2 || moduleIndex == 4 || moduleIndex == 5)  //port module
            {

                Offset = 0x10 + moduleIndex;
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex + StringS(" Serial Number  ") + SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot, Offset) + StringS("\n");
                DLOG_MESSAGE(1, dlogMessage);
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex + StringS(" Part Number    ") +  SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot, Offset) + StringS("\n");
                DLOG_MESSAGE(1, dlogMessage);
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex + StringS(" Board Version  ") + SYSTEMDIAG.ReadBoardVersion(brickTesterBusSlot, Offset) + StringS("\n");
                DLOG_MESSAGE(1, dlogMessage);
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex + StringS(" Board Revsion  ") + SYSTEMDIAG.ReadBoardRevision(brickTesterBusSlot, Offset) + StringS("\n");
                DLOG_MESSAGE(1, dlogMessage);
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex + StringS(" CPLD Revision  ") + RFDIAG.GetPortCPLDRevision(brickIndex, PortmoduleIndex) + StringS("\n\n");
                DLOG_MESSAGE(1, dlogMessage);
                ++PortmoduleIndex;
            }
            else if(moduleIndex == 3)
            {
                Offset = 0x10 + moduleIndex;
                dlogMessage = StringS("\tLO Mux Module ") + StringS(" Serial Number  ") + SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot, Offset) + StringS("\n");
                DLOG_MESSAGE(1, dlogMessage);
                dlogMessage = StringS("\tLO Mux Module ") + StringS(" Part Number    ") +  SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot, Offset) + StringS("\n");
                DLOG_MESSAGE(1, dlogMessage);
                dlogMessage = StringS("\tLO Mux Module ") + StringS(" Board Version  ") + SYSTEMDIAG.ReadBoardVersion(brickTesterBusSlot, Offset) + StringS("\n");
                DLOG_MESSAGE(1, dlogMessage);
                dlogMessage = StringS("\tLO Mux Module ") + StringS(" Board Revision ") + SYSTEMDIAG.ReadBoardRevision(brickTesterBusSlot, Offset) + StringS("\n");
                DLOG_MESSAGE(1, dlogMessage);
                dlogMessage = StringS("\tLO Mux Module ") + StringS(" CPLD Revision  ") + RFDIAG.GetMuxCPLDRevision(brickIndex, MuxmoduleIndex) + StringS("\n\n");
                DLOG_MESSAGE(1, dlogMessage);
                ++MuxmoduleIndex;
            }
            else  //mux module
            {
                Offset = 0x10 + moduleIndex;
                dlogMessage = StringS("\tSrc Mux Module ") + StringS(" Serial Number  ") + SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot, Offset) + StringS("\n");
                DLOG_MESSAGE(1, dlogMessage);
                dlogMessage = StringS("\tSrc Mux Module ") + StringS(" Part Number    ") +  SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot, Offset) + StringS("\n");
                DLOG_MESSAGE(1, dlogMessage);
                dlogMessage = StringS("\tSrc Mux Module ") + StringS(" Board Version  ") + SYSTEMDIAG.ReadBoardVersion(brickTesterBusSlot, Offset) + StringS("\n");
                DLOG_MESSAGE(1, dlogMessage);
                dlogMessage = StringS("\tSrc Mux Module ") + StringS(" Board Revision ") + SYSTEMDIAG.ReadBoardRevision(brickTesterBusSlot, Offset) + StringS("\n");
                DLOG_MESSAGE(1, dlogMessage);
                dlogMessage = StringS("\tSrc Mux Module ") + StringS(" CPLD Revision  ") + RFDIAG.GetMuxCPLDRevision(brickIndex, MuxmoduleIndex) + StringS("\n\n");
                DLOG_MESSAGE(1, dlogMessage);
                ++MuxmoduleIndex;
            }
        }
    } //For Brick

    dlogMessage = StringS("********************************************************************************\n\n");
    DLOG_MESSAGE(1, dlogMessage);

    if(Trace) cout << "\nInventory( ) END" << endl;
    } // Inventory



    // Called by RFInventory()
    void dlogGeneratorInfo()
    {
        StringS dlogMessage = StringS("\n***************************       RF Generators      ***************************\n");
        DLOG_MESSAGE(1, dlogMessage);
        PinM rfPin;
        StringS ManuFactureString;
        StringS GeneratorTypeString;
        StringS GeneratorIDString;
        StringS GeneratorFirmWare;
        StringS GeneratorSerialNumber;

        bool generator1 = false;
        bool generator2 = false;
        bool generator3 = false;
        bool generator4 = false;

        int numBricks = RFDIAG.GetNumBricks();

        for( int BrickNum = 2; BrickNum <= 2; BrickNum++ )
        {
            rfPin = getFirstPinForBrick(BrickNum);

            StringS rfPinS = rfPin.GetName();

            for( UnsignedS generatorOption = 1; generatorOption <= RFDIAG.GetNumGeneratorOptions(); ++generatorOption )
            {
                // Define Setups
                if(rfPin.Valid())
                {
                    RFDIAG.DefineSetup("Setup", rfPin, RF_SOURCE_CW, RF_GEN_PER_PORT, generatorOption);
                    RFDIAG.ResolveSetup("Setup");
                }
                else
                {
                    cout << "Setup is not valid" << endl;
                }

                if(RFDIAG.GetSetupResolved())
                {
                    RFGeneratorM1D generatorID = RFDIAG.GetGeneratorID(rfPin);
                    //skip generators that were already done
                    if((generatorID[SITE_1][0] == RF_GENERATOR_1 && generator1) || (generatorID[SITE_1][0] == RF_GENERATOR_2 && generator2) || (generatorID[SITE_1][0] == RF_GENERATOR_3 && generator3) || (generatorID[SITE_1][0] == RF_GENERATOR_4 && generator4)) continue;

                    switch( generatorID[SITE_1][0] )
                    {
                    case RF_GENERATOR_1:
                        generator1 = true; break;
                    case RF_GENERATOR_2:
                        generator2 = true; break;
                    case RF_GENERATOR_3:
                        generator3 = true; break;
                    case RF_GENERATOR_4:
                        generator4 = true; break;
                    } //Switch

                    // get generator name and model number
                    RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_ID);
                    StringS readString = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);

                    // parse the generator string
                    for( int commaCount = 0, lastComma = 0, crPos = 0; crPos < readString.Length() && commaCount < 3; crPos++ )
                    {
                        if(readString[crPos] == ',')
                        {
                            commaCount++;
                            switch( commaCount )
                            {
                            case 1:
                                ManuFactureString   = readString.Substring(0, crPos);  lastComma = crPos; break;
                            case 2:
                                GeneratorTypeString = readString.Substring(lastComma + 1, crPos - lastComma - 1); lastComma = crPos; break;
                            case 3:
                                GeneratorIDString   = readString.Substring(lastComma + 1, crPos - lastComma - 1);
                                GeneratorFirmWare   = readString.Substring(crPos + 1, readString.Length()); break;
                            } //Switch
                        } //if = ","
                    } //if ReadString =","

                    //Strip out the serial number
                    for( int charcount = 0; charcount < GeneratorIDString.Length(); charcount++ )
                    {
                        if(GeneratorIDString[charcount] == '/') GeneratorSerialNumber = GeneratorIDString.Substring(charcount + 1, GeneratorIDString.Length());
                    }

                    // get the generator option 
                    rfPin = getFirstPinForBrick(BrickNum);

                    IF_TESTER RF.DefineSetup("TestSetup", rfPin, RF_MEASURE);
                    IF_TESTER RF.ResolveSetup("TestSetup");

                    IF_TESTER RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_OPTIONS_ID);
                    StringS optString = "";
                    IF_TESTER optString = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);

                    cout << "Generator ID " << generatorID[SITE_1][0] << endl;
                    cout << "\tManuFacture               " << ManuFactureString << endl;
                    cout << "\tGenerator Type            " << GeneratorTypeString << endl;
                    //cout<< "\tGeneratorIDString       " <<GeneratorIDString <<endl;
                    cout << "\tGenerator FirmWare        " << GeneratorFirmWare << endl;
                    cout << "\tGenerator Serial Number   " << GeneratorSerialNumber << endl;
                    cout << "\tGenerator Options         " << optString << endl;
/* not supported SGS --- only on SGU
                    // Get Generator relay switch counts and errors
                    FloatS1D relayS1D(2);
                    StringS relayCountStr;
                    for (int relayNum = 1; relayNum <= 5; ++relayNum)
                    {
                      relayS1D[0] = relayNum;
                      RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_EVENT_COUNTER, relayS1D);
                      relayCountStr = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);
                      if (relayNum > 0)
                      {
                        std::cout << "\tRelay" << relayNum-0 << " switch count : " << relayCountStr << std::endl;
                      }
                    }
*/
                    RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_SYSTEM_ERROR_ALL);
                    StringS errorStr = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);
                    std::cout << "\tGenerator Errors          " << errorStr << std::endl;

                    RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_SYSTEM_ERROR_ALL);
                    errorStr = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);
                    std::cout << "\tGenerator Errors 2nd read " << errorStr << std::endl << std::endl;

                } //if resolved
                else
                {
                }
            } //for generator option
        } //for Brick
    } // void dlogGeneratorInfo()

    // Called by dlogGeneratorInfo()
    PinM getFirstPinForBrick(int brickNum)
    {
        PinML rfPins("ALL_RAVEN"); // TODO --- not generic
        PinM rfPin = rfPins[0];

        if(2 == RFDIAG.GetNumBricks()) // TODO ---Is this generic
        {
            brickNum == 1 ? rfPin = rfPins[1] : rfPin = rfPins[0]; // for 2 bricks first even pin 2 at index 1
        }
        else 
        {
            rfPin = rfPins[0]; // even pins only.  first even pin is 2 at index 0
        }

        return rfPin;
    }


} // namespace RFFunctions
