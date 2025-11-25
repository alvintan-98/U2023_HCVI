// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: RAVENCheckRFGenerators.cpp
// Description: RAVEN DCV source file
//

#include "RAVENCheckRFGenerators.h"
#include "RAVENCheckTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;



void RAVENCheckRFGenerators::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter("EnableSelfTest", "TRUE=Enable Self-Test.", BoolS(false));
}

void RAVENCheckRFGenerators::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    GetCharParameters();
}

void RAVENCheckRFGenerators::DCVTaskExecute() // Used to execute a Task
{
    // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(!(AutoCalLbStatus == RF_AUTOCAL_OK  ||  ContinueOnCheckSetupFail == true)) return;

    // Basic task attributes
    if(DCVTrace)
    {
        cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
        cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
        cout << "\tInternalName: " << GetInternalName() << endl;
        cout << "\tExternalName: " << GetExternalName() << endl;
        cout << "\tDescription: " << GetDescription() << endl;
        cout << "\tStdfName: " << GetSTDFName() << endl;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    //UTL_RFDIAG      RFDIAG;
    PinM            rfPin;
    //RFGeneratorM1D  generatorID;
    UnsignedS       result = 0;
    UnsignedS       expected = 0;
    StringS         errorString;
    StringS         responseString;
    StringS         resultString;
    StringS         generatorIDString;
    int             crPos = -1;
    int             commaCount;
    StringS         expectedString;
    StringS         loLimitString;
    StringS         hiLimitString;
    int             testID;
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    DLOG_UNIT_ENUM  baseUnit = DLOG_UNIT_NONE;
    StringS         commentString = "";
    int             numDigits = 0;
    int             numBricks = RFDIAG.GetNumBricks();
    RFGeneratorM1D  generatorID;
    RF_GENERATOR    generator;
    UnsignedS       genIndex;

    CHECK_GENERATOR_INFO  GeneratorInfo[CHECK_MAX_GENS] =
    {
        { RF_GENERATOR_1,   "Generator 1",  false,  "Self-Test Passed", "RUNNING", "" },
        { RF_GENERATOR_2,   "Generator 2",  false,  "Self-Test Passed", "RUNNING", "" },
        { RF_GENERATOR_3,   "Generator 3",  false,  "Self-Test Passed", "RUNNING", "" },
        { RF_GENERATOR_4,   "Generator 4",  false,  "Self-Test Passed", "RUNNING", "" },
        { RF_GENERATOR_5,   "LO Generator", true,   "Self-Test Passed", "RUNNING", "" },
    };

    // find what generators are present
    for( int brickSrcNum = 1, ravenSrcBrick = 3-numBricks; brickSrcNum <= numBricks; ++brickSrcNum, ++ravenSrcBrick )
    {
        RAVEN_TRACE("Number of Bricks = ",  numBricks)

        rfPin = GetFirstPinForBrick(ravenSrcBrick);
        StringS rfPinS = rfPin.GetName();

        for( UnsignedS generatorOption = 1; generatorOption <= RFDIAG.GetNumGeneratorOptions(); ++generatorOption )
        {
            RAVEN_TRACE("generatorOption = ",  generatorOption)

            // Define Setups
            if(rfPin.Valid())
            {
                RFDIAG.DefineSetup("Setup", rfPin, RF_SOURCE_CW, RF_GEN_PER_PORT, generatorOption);
                RFDIAG.ResolveSetup("Setup");
            }
            else
            {
                throw TaskIncompleteException(rfPin.GetName() + " is not valid");
            }

            if(RFDIAG.GetSetupResolved() == false) continue;

            generatorID = RFDIAG.GetGeneratorID(rfPin);
            RAVEN_TRACE("\tgeneratorID ",  generatorID)

            genIndex = (unsigned short)(generatorID[SITE_1][0] - RF_GENERATOR_1);

            GeneratorInfo[genIndex].IsPresent = true;

        } // for( UnsignedS generatorOption

    } // for(int ravenSrcBrick

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // SelfTestMode, RAVENCheckGenerators
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    if(EnableSelfTest)
    {
        for( int brickSrcNum = 1, ravenSrcBrick = 3-numBricks; brickSrcNum <= numBricks; ++brickSrcNum, ++ravenSrcBrick )
        {
            pDatalogger->DLogTestTitle("RAVENCheckGenerators_SelfTestMode");

            IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)ravenSrcBrick);

            if(ravenSrcBrick == 1)
            {
                RunGeneratorsSelfTest(GeneratorInfo);

                // dlog SelfTest for all generators
                for( genIndex = 0; genIndex < CHECK_MAX_GENS; ++genIndex )
                {
                    if(GeneratorInfo[genIndex].IsPresent == false) continue;

                    testID = (genIndex + 1) * 1000;

                    // read and clear error queue
                    RFDIAG.SendGeneratorCommand(GeneratorInfo[genIndex].genEnum, RF_GENERATOR_SYSTEM_ERROR_ALL);
                    errorString = RFDIAG.ReadGeneratorResponse(GeneratorInfo[genIndex].genEnum);
                    TIME.Wait(0.1);
                    RAVEN_TRACE("\terrorString ",  errorString)

                    // get generator name and model number
                    RFDIAG.SendGeneratorCommand(GeneratorInfo[genIndex].genEnum, RF_GENERATOR_ID);
                    responseString = RFDIAG.ReadGeneratorResponse(GeneratorInfo[genIndex].genEnum);
                    RAVEN_TRACE("\tgeneratorIDString Raw ",  responseString)
                    for( commaCount = 0, crPos = 0; crPos < responseString.Length() && commaCount < 2; crPos++ )
                    {
                        if(responseString[crPos] == ',') commaCount++;
                    }
                    generatorIDString = responseString.Substring(0, crPos - 1);
                    RAVEN_TRACE("\tgeneratorIDString ",  generatorIDString)

                    // remove carriage return character
                    crPos = responseString.Find("\n");
                    if(crPos > 0) responseString.Erase(crPos, 1);

                    // Datalog
                    if(generatorIDString.Find("SGS100") >= 0) GetTaskLimits("RAVENCheckGenerators_SelfTestMode", expectedString, loLimitString, hiLimitString, expectedString, loLimitString, hiLimitString);
                    else GetTaskLimits("RAVENCheckGenerators_SelfTestMode_SMATE_SMA", expectedString, loLimitString, hiLimitString, expectedString, loLimitString, hiLimitString);
                    IO.Print(commentString, "SelfTest Response: %s, Expected: %s, %s, %s", GeneratorInfo[genIndex].responseString, expectedString, GeneratorInfo[genIndex].nameString, generatorIDString);

                    if(GeneratorInfo[genIndex].responseString == expectedString)
                    {
                        result = 0;
                        TaskPass &= pDatalogger->DLogPassMessage((int)slotNum, 0, testID, commentString, "");
                    }
                    else
                    {
                        result = 1;
                        TaskPass &= pDatalogger->DLogFailMessage((int)slotNum, 0, testID, commentString, "");
                        pDatalogger->DLogTestMessage(0, GeneratorInfo[genIndex].errorString);
                    }
                } // for( UnsignedS genIndex=0
            }
            else // 2nd brick
            {
                TaskPass &= pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
            }
        } // for( int ravenSrcBrick
    } // if(EnableSelfTest

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // ReferenceMode, RAVENCheckGenerators
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    for( int brickSrcNum = 1, ravenSrcBrick = 3-numBricks; brickSrcNum <= numBricks; ++brickSrcNum, ++ravenSrcBrick )
    {
        pDatalogger->DLogTestTitle("RAVENCheckGenerators_ReferenceMode");

        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)ravenSrcBrick);

        if(ravenSrcBrick == 1)
        {
            // for all generators
            for( genIndex = 0; genIndex < CHECK_MAX_GENS; ++genIndex )
            {
                if(GeneratorInfo[genIndex].IsPresent == false) continue;

                testID = (genIndex + 1) * 1000 + 100;

                RFDIAG.SendGeneratorCommand(GeneratorInfo[genIndex].genEnum, RF_GENERATOR_REFERENCE);
                responseString = RFDIAG.ReadGeneratorResponse(GeneratorInfo[genIndex].genEnum);
                TIME.Wait(0.1);

                RFDIAG.SendGeneratorCommand(GeneratorInfo[genIndex].genEnum, RF_GENERATOR_SYSTEM_ERROR_STATIC);
                errorString = RFDIAG.ReadGeneratorResponse(GeneratorInfo[genIndex].genEnum);
                if(RavenTrace) cout << GeneratorInfo[genIndex].nameString << "\terrorString " << errorString << endl;
                TIME.Wait(0.01);

                // remove carriage return character
                crPos = responseString.Find("\n");
                if(crPos > 0) responseString.Erase(crPos, 1);

                // Datalog
                GetTaskLimits("RAVENCheckGenerators_ReferenceMode", expectedString, loLimitString, hiLimitString, expectedString, loLimitString, hiLimitString);
                IO.Print(commentString, "ReferenceMode Response: %s, Expected: %s, %s", responseString, expectedString, GeneratorInfo[genIndex].nameString);

                if(responseString == expectedString && errorString.Find("PLL unlocked") == -1)
                {
                    result = 0;
                    TaskPass &= pDatalogger->DLogPassMessage((int)slotNum, 0, testID, commentString, "");
                }
                else
                {
                    result = 1;
                    TaskPass &= pDatalogger->DLogFailMessage((int)slotNum, 0, testID, commentString, "");
                    if(errorString.Find("PLL unlocked") != -1)
                    {
                        errorString += "\t*** Please Check 10MHz External Reference to " + GeneratorInfo[genIndex].nameString + " ***\n";
                        pDatalogger->DLogTestMessage(0, errorString);
                    }
                }
            } // for( UnsignedS genIndex=0
        }
        else // 2nd brick
        {
            TaskPass &= pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
        }
    } // for( int ravenSrcBrick

} // RAVENCheckRFGenerators::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENCheckRFGenerators::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
}

void RAVENCheckRFGenerators::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}
void RAVENCheckRFGenerators::RunGeneratorsSelfTest(CHECK_GENERATOR_INFO GeneratorInfo[])
{
    StringS         errorString;
    StringS         staticErrorString;
    BoolS           runningBool = true;
    //StringS         resultString;
    int             crPos = -1;

    if(!RavenTrace) cout << "\tSelf-Test in progress";

    RAVEN_TRACE("Set all generators to internal reference", "")

    // Set all generators to internal reference
    for( UnsignedS genIndex = 0; genIndex < CHECK_MAX_GENS; ++genIndex )
    {
        if(GeneratorInfo[genIndex].IsPresent == false) continue;

        RFDIAG.SendGeneratorCommand(GeneratorInfo[genIndex].genEnum, RF_GENERATOR_INTERNAL_REFERENCE);
        TIME.Wait(0.01);
        RFDIAG.SendGeneratorCommand(GeneratorInfo[genIndex].genEnum, RF_GENERATOR_REFERENCE);
        errorString = RFDIAG.ReadGeneratorResponse(GeneratorInfo[genIndex].genEnum);
        if(RavenTrace) cout << GeneratorInfo[genIndex].nameString << "\terrorString " << errorString << endl;

        RFDIAG.SendGeneratorCommand(GeneratorInfo[genIndex].genEnum, RF_GENERATOR_SYSTEM_ERROR_ALL);
        errorString = RFDIAG.ReadGeneratorResponse(GeneratorInfo[genIndex].genEnum);
        if(RavenTrace) cout << GeneratorInfo[genIndex].nameString << "\terrorString " << errorString << endl;
        TIME.Wait(0.1);

    }

    RAVEN_TRACE("\nStart Self-Test for all generators\n", "")

    // start SelfTest for all generators
    for( UnsignedS genIndex = 0; genIndex < CHECK_MAX_GENS; ++genIndex )
    {
        if(GeneratorInfo[genIndex].IsPresent == false) continue;

        RFDIAG.SendGeneratorCommand(GeneratorInfo[genIndex].genEnum, RF_GENERATOR_SYSTEM_ERROR_ALL);
        errorString = RFDIAG.ReadGeneratorResponse(GeneratorInfo[genIndex].genEnum);
        if(RavenTrace) cout << GeneratorInfo[genIndex].nameString << "\terrorString " << errorString << endl;
        TIME.Wait(0.1);

        RFDIAG.SendGeneratorCommand(GeneratorInfo[genIndex].genEnum, RF_GENERATOR_SELF_TEST_START);
        TIME.Wait(1);
        RFDIAG.SendGeneratorCommand(GeneratorInfo[genIndex].genEnum, RF_GENERATOR_SELF_TEST_RESULT);
        GeneratorInfo[genIndex].resultString = RFDIAG.ReadGeneratorResponse(GeneratorInfo[genIndex].genEnum);
        crPos = GeneratorInfo[genIndex].resultString.Find("\n");
        if(crPos > 0) GeneratorInfo[genIndex].resultString.Erase(crPos, 1); // remove carriage return character
        if(RavenTrace) cout <<  GeneratorInfo[genIndex].nameString << "\tRF_GENERATOR_SELF_TEST_RESULT: " << GeneratorInfo[genIndex].resultString << endl;
        TIME.Wait(0.1);

        RFDIAG.SendGeneratorCommand(GeneratorInfo[genIndex].genEnum, RF_GENERATOR_SYSTEM_ERROR_STATIC);
        staticErrorString = RFDIAG.ReadGeneratorResponse(GeneratorInfo[genIndex].genEnum);
        if(RavenTrace) cout << GeneratorInfo[genIndex].nameString << "\tstaticErrorString " << staticErrorString << endl;
        TIME.Wait(0.1);

        RFDIAG.SendGeneratorCommand(GeneratorInfo[genIndex].genEnum, RF_GENERATOR_SYSTEM_ERROR_ALL);
        errorString = RFDIAG.ReadGeneratorResponse(GeneratorInfo[genIndex].genEnum);
        if(RavenTrace) cout << GeneratorInfo[genIndex].nameString << "\terrorString " << errorString << endl << endl;
    } // start SelfTest for all generators


    RAVEN_TRACE("\nPoll all generators for SelfTest result", "")

    // poll all generators for SelfTest result and report any errors to the dataviewer
    while( runningBool )
    {
        runningBool = false;    //reset running to false
        for( UnsignedS genIndex = 0; genIndex < CHECK_MAX_GENS; ++genIndex )
        {
            // skip generators that are not present and generators that have completed the self-test
            if(GeneratorInfo[genIndex].IsPresent == false || GeneratorInfo[genIndex].resultString != "RUNNING") continue;

            TIME.Wait(5);
            RFDIAG.SendGeneratorCommand(GeneratorInfo[genIndex].genEnum, RF_GENERATOR_SELF_TEST_RESULT);
            GeneratorInfo[genIndex].resultString = RFDIAG.ReadGeneratorResponse(GeneratorInfo[genIndex].genEnum);
            crPos = GeneratorInfo[genIndex].resultString.Find("\n");
            if(crPos > 0) GeneratorInfo[genIndex].resultString.Erase(crPos, 1); // remove carriage return character
            if(RavenTrace) cout << "\n" <<  GeneratorInfo[genIndex].nameString << "\tRF_GENERATOR_SELF_TEST_RESULT: " << GeneratorInfo[genIndex].resultString << endl;
            TIME.Wait(0.1);

            RFDIAG.SendGeneratorCommand(GeneratorInfo[genIndex].genEnum, RF_GENERATOR_SYSTEM_ERROR_STATIC);
            staticErrorString = RFDIAG.ReadGeneratorResponse(GeneratorInfo[genIndex].genEnum);
            if(RavenTrace) cout << GeneratorInfo[genIndex].nameString << "\tstaticErrorString " << staticErrorString << endl;
            TIME.Wait(0.1);

            RFDIAG.SendGeneratorCommand(GeneratorInfo[genIndex].genEnum, RF_GENERATOR_SYSTEM_ERROR_ALL);
            errorString = RFDIAG.ReadGeneratorResponse(GeneratorInfo[genIndex].genEnum);
            if(RavenTrace) cout << GeneratorInfo[genIndex].nameString << "\terrorString " << errorString << endl << endl;
            if(GeneratorInfo[genIndex].resultString == "PASS" && staticErrorString != "0,\"No error\"" || GeneratorInfo[genIndex].resultString == "ERROR")
            {
                GeneratorInfo[genIndex].responseString = "Self-Test Failed";
                GeneratorInfo[genIndex].errorString = "\t" + GeneratorInfo[genIndex].nameString + " response: " + staticErrorString + "\n";
                if(GeneratorInfo[genIndex].errorString.Find("-300") != -1 && GeneratorInfo[genIndex].errorString.Find("PLL unlocked") != -1)
                {
                    GeneratorInfo[genIndex].errorString += "\t*** Please Check 10MHz External Reference to " + GeneratorInfo[genIndex].nameString + " ***\n";
                }
            }

            TIME.Wait(0.1);

            if(!RavenTrace) cout << ".";

            // if a generator is still running self-test the runningBool will be set to true
            runningBool |= GeneratorInfo[genIndex].IsPresent && GeneratorInfo[genIndex].resultString == "RUNNING";
        }
    } // while(runningBool)

    // Set all generators to external reference
    for( UnsignedS genIndex = 0; genIndex < CHECK_MAX_GENS; ++genIndex )
    {
        if(GeneratorInfo[genIndex].IsPresent == false) continue;

        RFDIAG.SendGeneratorCommand(GeneratorInfo[genIndex].genEnum, RF_GENERATOR_EXTERNAL_REFERENCE);
        TIME.Wait(0.01);
        RFDIAG.SendGeneratorCommand(GeneratorInfo[genIndex].genEnum, RF_GENERATOR_EXTERNAL_REFERENCE_FREQUENCY);
        RAVEN_TRACE(GeneratorInfo[genIndex].nameString,  "\tset to external reference ")
        TIME.Wait(0.01);

        // clear error queue
        RFDIAG.SendGeneratorCommand(GeneratorInfo[genIndex].genEnum, RF_GENERATOR_SYSTEM_ERROR_ALL);
        errorString = RFDIAG.ReadGeneratorResponse(GeneratorInfo[genIndex].genEnum);
        if(RavenTrace) cout << GeneratorInfo[genIndex].nameString << "\terrorString " << errorString << endl;
        TIME.Wait(0.01);
    }
    TIME.Wait(0.1);



    if(!RavenTrace) cout << endl;
} // RAVENCheckRFGenerators::RunGeneratorsSelfTest()

void RAVENCheckRFGenerators::GetCharParameters()
{
    // EnablePlot
    EnableSelfTest = false;
    if(!GetCharParameter("EnableSelfTest", EnableSelfTest))
    {
        cout << "Internal Error: Characaterization Parameter EnableSelfTest not found" << endl;
    }
    RAVEN_TRACE("EnableSelfTest = ",  EnableSelfTest)

} // RAVENCheckRFGenerators::GetCharParameters()


UDSTASK_CLASS(RAVENCheckRFGenerators)


