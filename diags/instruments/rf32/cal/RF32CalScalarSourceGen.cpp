// Copyright (C) Cohu Corporation 2024
//               All Rights Reserved
// Author: MK
// Date: Oct 31, 2024
// File: RF32CalScalarSourceGen.cpp
// Description: RF32 DCV source file
// 

#include "RF32CalScalarSourceGen.h"
#include "RF32CalTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace std;


void RF32CalScalarSourceGen::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

	// characterization parameters added here.
    AddCharParameter("SelectedRFGenerator",     "0 = All RF Source Generators, Num = GenNum", IntS(0));
    AddCharParameter("DebugFreq", "Single Frequency in Hertz (0 = default cal all freqs; 6e9 = 6GHz only)", FloatS(0));
    AddCharParameter("StartLevel", "RF Generator first level (-15dBm = default)", FloatS(-15));
    AddCharParameter("StopLevel", "RF Generator last level (+15dBm = default)", FloatS(15));
    AddCharParameter("LevelStep", "RF Generator level step size (0.01dB = default)", FloatS(0.01));
}

void RF32CalScalarSourceGen::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
    
    GetCharParams();
}

// **********************************************************************************************
void RF32CalScalarSourceGen::GetCharParams()
{

    //Get the frequency List
    GetCharParameter ("SelectedRFGenerator", SelectedRFGenerator);
    
    GetCharParameter("DebugFreq", DebugFreq);
    GetCharParameter("StartLevel", StartLevel);
    GetCharParameter("StopLevel", StopLevel);
    GetCharParameter("LevelStep", LevelStep);
}

void RF32CalScalarSourceGen::DCVTaskExecute()        // Used to execute a Task
{ 
    // Basic task attributes
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

    pDatalogger->useRegistry(localRegistry);

	// Remember Serial/Parallel measurement mode
	PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) after stage6 and in Cleanup


	// Turn off the 6-8 GHz source in the RF32AutoLoadBoard
	RF.SetAutoCalLoadBoardExternalSourceOff();

	// Remember the previous CalMode (Parallel or Serial)
	PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRF32CalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);
	
	pDatalogger->DLogTestTitle("RF32CalScalarSource_GenStep");

	// Reset the Sources and DSA'a to remove any artifacts from the cal of the last Port set
    RFDIAG.Initialize(); 
    
	// Use no cal factors
	RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
			
    // grab all ports/freqs
	RFCalPortFreqList*		pCalList = pRF32CalObj->GetPortList(RF_SOURCE_CW, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAbove6GHz);

    // port loop
    unsigned int portsIndex = 0;
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin(); 
       calListIter != pCalList->end();
       calListIter++, portsIndex++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML srcPins = calStruct.Ports;
        FloatM1D freqList = calStruct.FrequencyList;
        FloatS1D MsrFreqs = freqList[SITE_1];
        int NumFreqs = MsrFreqs.GetSize(); 
        int numPins = srcPins.GetNumPins(); 
        
        // allow port 1 only
        if (!srcPins.HasIntersection(GetGabPin(1)) ) continue; 
        
        // connect ALB
        RFDIAG.ConnectAutoCalLoadBoard(srcPins, RF_AUTOCAL_POWER_SENSOR);
        TIME.Wait(0.05);
        // TBD: not sure if srcPath matters much as long as we don't compress the src
        RFSrcPathS srcPath = RF_SRC_PATH_11;	

        // freq loop
        for( int i = 0; i < NumFreqs; i++ )
        {
            double testFreq = MsrFreqs[i]; 
            // only cal 5-6GHz
            bool isSelectedFreq = ( DebugFreq==testFreq );
            if( ( DebugFreq!=0  && !isSelectedFreq ) || (testFreq < 5e9) )
            {
                    cout << "Skipping Freq " << testFreq << endl;
                    continue;
            }   

            StringS setup("genCal");

            // genOption loop
            for (unsigned genOption = 1; genOption <= RFDIAG.GetNumGeneratorOptions(); genOption++)
            {
                bool isSelectedGenerator = ( SelectedRFGenerator==genOption );
                if( SelectedRFGenerator!=0  && !isSelectedGenerator )
                {
                    cout << "Skipping GenOption " << genOption << endl;
                    continue;
                }   
                
                RFDIAG.DefineSetup(setup, srcPins, RF_SOURCE_CW, RF_GEN_PER_PORT, genOption);
                RFDIAG.ResolveSetup(setup);
                BoolS setupResolved = RFDIAG.GetSetupResolved();
                if (!setupResolved) 
                {
                    cout << "Call to RFDIAG.ResolveSetup() failed at line " << __LINE__  << " of file: " << __FILE__ << endl;
                    continue;
                }
                          
                RFDIAG.SelectSetup(setup);
                // get abs error offset for src path 1 using all normal src calfactors
                RFDIAG.UseNominalCalFactor(RF_SRC_GEN_STEP_ERROR_NOMINAL);
                FloatS startLevel = -11;
                RFDIAG.SetSource(srcPins, RF_SRC_PATH_1, startLevel, testFreq);					
                TIME.Wait(ExtMeterDelay);
                FloatM1D genLevels(numPins, double(10));
                FloatM1D testFreqs(numPins, testFreq);
                FloatM1D MeasuredAbsPower(numPins, 0);
                RFDIAG.MeasureAutoCalLoadBoardPower(srcPins, genLevels, testFreqs, MeasuredAbsPower, MeasuredAbsPower);
                FloatS  absOffsetCorr = MeasuredAbsPower[SITE_1][0] - startLevel; 
                if (TaskTrace)
                {
                        // gen level should be around -15dBm at 6GHz
                        RF.SendGeneratorCommand(srcPins, ":SOUR:POW:LEV:IMM:AMPL?");
                        StringM1D genResp = RF.ReadGeneratorResponse(srcPins);
                        genResp.Print();  absOffsetCorr.Print();            
                }
                
                // no calfactors
                RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
                  
                IntS genLevelNum = 0;
                FloatS gainStep(0);
                FloatS nominalGain(0);
                
                std::vector<double> calFactors;
                // [0] = StartLevel; [1] = LevelStep; [2] = numLevels
                calFactors.push_back(StartLevel);
                calFactors.push_back(LevelStep);
                double numLevels = (StopLevel - StartLevel)/LevelStep;
                calFactors.push_back(numLevels);

                //gen level loop
                for (FloatS genLevel = StartLevel; genLevel < StopLevel; genLevel = genLevel + LevelStep)
                {
                    // src level same as gen level since using RF_NOMINAL_CAL_FACTOR_ALL
                    RFDIAG.SetSource(srcPins, srcPath, genLevel, testFreq);
                    TIME.Wait(SourceDelay);
                    FloatM1D MeasuredPower(numPins, 0);

					RFDIAG.MeasureAutoCalLoadBoardPower(srcPins, genLevels, testFreqs, MeasuredPower, MeasuredPower);
					
					FloatS gain = MeasuredPower[SITE_1][0] - genLevel;
					// first calfactor is offset , the rest offset+genStep
					if 	(genLevelNum > 0)
					{
                        gainStep = gain - nominalGain;
                        gainStep+= absOffsetCorr;
					}
					else
					{
                        nominalGain = gain;
                        gainStep = absOffsetCorr;
					}
					calFactors.push_back(gainStep);

                    if (TaskTrace)
                    { 
                        // check that srcLevel = genLevel:
                        RF.SendGeneratorCommand(srcPins, ":SOUR:POW:LEV:IMM:AMPL?");
                        StringM1D genResp = RF.ReadGeneratorResponse(srcPins);
                        genResp.Print();
                        cout << " srcPins="<<srcPins <<": genFreq=" <<testFreq << "  genOption=" << genOption << "  genLevel=" << genLevel << "  MeasuredPower="<<MeasuredPower << "  gain="<<gain <<"  gainStep="<<gainStep << endl;					
					}	
					
					// DLog
					for(int DLogIndex = 0; DLogIndex < numPins; DLogIndex++) 
					{
                        StringS commentString;// = "GenStep F=%14.1f genLevel=%14.1f GenOption%u", testFreq, genLevel, genOption); 
                        IntS genOptionInt = genOption;
						IO.Print(commentString, "GenStep F=%10.0fHz genLevel=%6.2fdBm GenOption%i", FloatS(testFreq), genLevel, genOptionInt);						
						int testID = genOption*10e5 + testFreq*10e4/1e9 + genLevelNum;
						TaskPass &= pDatalogger->DLog( testID, srcPins[DLogIndex], gainStep, 
														  0, -2, 2, DLOG_SCALE_NONE, DLOG_UNIT_DBM, 
														  commentString, 3, STDF_RATIO_LINEAR);
					} // End for(DLogIndex
					
					// Check for reset until generic datalogger or system throws an exception
					if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();				
												
                    ++genLevelNum;                   
                } // for genLevel
                
                RFGeneratorM1D genID = RFDIAG.GetGeneratorID(srcPins);                
                // store calfactors
                pRF32CalObj->Set(RF32_SOURCE_GEN_STEP_ERROR,  genID[SITE_1][0], testFreq, calFactors);

                RFDIAG.SetSource(srcPins, srcPath, -30, 6_GHz);
            } // for genOption
            
        } // for freq

    } // for port
    
    // TODO: for dual brick systems add a pass to avoid untested tag in smc+
    //if (RFDIAG.GetNumBricks() > 1)
    DatalogPassFailForRFBrick(TaskPass);
        
    // save calfile
    pRF32CalObj->Save(); 
	// restore cal mode
	pRF32CalObj->LoadEngineeringCalMode(PreviousCalMode);
    TaskIncomplete = false;
}


void RF32CalScalarSourceGen::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

	// Reset the Sources and DSA'a to remove any artifacts from the cal of the last Port set
	//RF.Initialize(RF_INITIALIZE_PARTIAL);
			
    //RF32Base::TaskGroupCleanup( is_reset, RF32_DIAG_TYPE_CAL );

}

void RF32CalScalarSourceGen::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParams();

}


UDSTASK_CLASS(RF32CalScalarSourceGen)

