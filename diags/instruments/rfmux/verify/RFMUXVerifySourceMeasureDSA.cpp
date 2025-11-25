/*
 * @file RFMUXVerifySourceMeasureDSA.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Hussain Valiuddin         08/10/2023           Created.
 *
 */

#include "RFMUXVerifySourceMeasureDSA.h"
#include "RFMUXVerifyTestIDRegistry.h"      // for localRegistry[]
#define ONE_MHZ 1e6


using namespace DCV;
//using namespace Plottable;

void RFMUXVerifySourceMeasureDSA::InitParams()               // Used to initialize Task data
{
    RFMUX_TRACE("RFMUXVerifySourceMeasureDSA::InitParams", "ENTER")

    // characterization parameters added here.
    AddCharParameter("FreqStart", "Frequency Start MHz , should be >= 10MHz", FloatS(10));
    AddCharParameter("FreqStop", "Frequency Stop  MHz, should be <= 8500MHz", FloatS(8500));
    AddCharParameter("FreqStep", "Frequency Step  MHz, use FFF freqs when StepFreq = 0 otherwise run  freq sweep from StartFreq to StopFreq", FloatS(0.0));
    AddCharParameter("SourceDSAVerify", "Run Source DSA Verify", BoolS(true));
    AddCharParameter("MeasureDSAVerify", "Run Measure DSA Verify", BoolS(true));
    AddCharParameter("SelectedPerformanceMode", "(0=High Linearity,1= High SNR)", IntS(0));
    AddCharParameter("PlotData", "Plot error over DSA at each frequency or Not", BoolS(false));
    AddCharParameter("Resband","RBW to use for measure", FloatS(1e3));
    AddCharParameter("UTPAvg","UTP to use for measure", FloatS(1.0));
    AddCharParameter("srcVrfLevel","Source Level to set for Src Vrf", FloatS(-32));
    AddCharParameter("msrVrfLevel","Source Level to ser for Msr Vrf", FloatS(0));
    AddCharParameter("LimitScale", "Scale certain limits up or down; min 0.1, max 10", FloatS(1));

    RFMUX_TRACE("RFMUXVerifySourceMeasureDSA::InitParams", "EXIT")
}

void RFMUXVerifySourceMeasureDSA::TaskSetup()                // Hardware setup
{
    RFMUX_TRACE("RFMUXVerifySourceMeasureDSA::TaskSetup", "ENTER")

    // Hardware setup should be done here.
    GET_CHAR_PARAM_FLOAT(FreqStart, 10, 10, 8500);
    GET_CHAR_PARAM_FLOAT(FreqStop,  10, 10, 8500);
    GET_CHAR_PARAM_FLOAT(FreqStep, 0.0, 0.0,8490);
    GET_CHAR_PARAM_BOOL(SourceDSAVerify, false);
    GET_CHAR_PARAM_BOOL(MeasureDSAVerify, false);
    GET_CHAR_PARAM_INT(SelectedPerformanceMode, 0, 0, 1);
    GET_CHAR_PARAM_BOOL(PlotData, false);
    GET_CHAR_PARAM_FLOAT( Resband, 1e3, 0, 100e3)
    GET_CHAR_PARAM_FLOAT( UTPAvg, 1, 1, 5000)
    GET_CHAR_PARAM_FLOAT( srcVrfLevel, -30, -60, 10)
    GET_CHAR_PARAM_FLOAT( msrVrfLevel, 0, -60, 10)
    GET_CHAR_PARAM_FLOAT(LimitScale, 2.0, 0.1, 10);


    RFMUX_TRACE("RFMUXVerifySourceMeasureDSA::TaskSetup", "EXIT")
}

void RFMUXVerifySourceMeasureDSA::DCVTaskExecute()        // Used to execute a Task
{
    RFMUX_TRACE("RFMUXVerifySourceMeasureDSA::DCVTaskExecute", "ENTER")

    //skip if setup failed unless Continue on Fail is true
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXVerifySourceMeasureDSA::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }
    RF.Initialize();
    TIME.Wait(InitializeDelay);
    
    
    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // Open the AutoCalLoadBoard for use if it is not open
    RFMUX_TRACE("AutoCalLbStatus=",  AutoCalLbStatus)
    if (AutoCalLbStatus != RF_AUTOCAL_OK)
    {
        RFMUX_TRACE("OpenAutoCalLoadBoard", "")
        if (!using_sim)
            AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        if (RfmuxTrace)
            cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    if ((AutoCalLbStatus != RF_AUTOCAL_OK) && !using_sim)
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "RFMUXVerifySourceMeasureDSA Auto Cal Loadboard Not Open", "");

    pDatalogger->DLogTestTitle("RFMUXVerifySourceMeasureDSA");
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);
    // Get port list
    pRFMUXCalObj = (RFMUX::RFMUX_CAL_OBJECT *)RFDIAG.GetCalObject(RF_SYSTEM_RFMUX);
    pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time
    
    //Initialize DSA for plotting
    numDSACodes = 64;
    DSAS1D.Resize(numDSACodes);
    for (FloatS DSA = 0, i = 0; DSA <= 31.5; DSA = DSA + 0.5, i=i+1)
    {
        DSAS1D[i] = DSA;
    }
    
    if(SourceDSAVerify)
        VerifySourceUserDsa();
        
    if(MeasureDSAVerify)
        VerifyMeasureUserDsa();
    

    RFMUX_TRACE("RFMUXVerifySourceMeasureDSA::DCVTaskExecute", "EXIT")
}

void RFMUXVerifySourceMeasureDSA::VerifySourceUserDsa()
{
    RFMUX_TRACE("RFMUXVerifySourceMeasureDSA::VerifySourceUserDsa", "ENTER")
    PinML srcPins;
    PinML msrPins;
    IntS numPins;
    FloatS1D testedPorts(RF_PORT_NUM - 1, 0);
    FloatS2D plotArraySourceError;
    FloatS limitTarget, limitLow, limitHigh;

    
    RFCalPortFreqList *pCalList = pRFMUXCalObj->GetPortList(RF_SOURCE_CW, RF_AUTOCAL_THRU_10DB, FREQUENCIES_ONLY, &(RFMUXFunctions::MapFFFRemoveNonRFMUXPorts));
    UnsignedS numPinSets = pCalList->size();
    if (numPinSets < 1)
        cout << "VerifyUserDSA Port List Has No Ports" << endl;
        
    std::vector<double> freqList;
    buildFreqList(freqList, (*pCalList->begin()));
    int numFreqs = freqList.size();
    int numPlots = numFreqs + 2 + 1; //+High and low limits +1 for offset
    plotLables.Resize(numPlots);
    plotArraySourceError.Resize(numPlots, numDSACodes);
    
    //Keep srcLevel low to allow generator to reach source level with max DSA setting of 31.5
    double srcLevel = srcVrfLevel;    
    RFPerformanceS rfPerfomanceMode = SelectedPerformanceMode == 0 ? RF_PERFORMANCE_HIGH_LINEARITY : RF_PERFORMANCE_HIGH_SNR;
    
    int pinIndex = 1;
            
    for (RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         ++calListIter)
    {
        TestFreqPortStructure calStruct = (*calListIter);
        srcPins = calStruct.Ports; // srcPins.Print();
        msrPins = calStruct.PairedPort;
        numPins = srcPins.GetNumPins();
        FloatM1D srcLvlM1D(numPins, srcLevel);
        FloatM1D lowPwr(numPins, -99);
        FloatM1D resband( numPins, double(Resband));
        
        // allow for selecting an individual port (skip non-selected ports)
        for (int pinIdx = numPins - 1; pinIdx >= 0; pinIdx--)
        {
            IntS PortNum = IntS(GetChanFromPinM(srcPins[pinIdx]));
            if (!RFMUXBase::isPortSelected(PortNum))
            {
                cout << "Source port " << PortNum << " not selected, skipping." << endl;
                srcPins = srcPins - srcPins[pinIdx];
                msrPins = msrPins - msrPins[pinIdx];
            }
        }
        numPins = srcPins.GetNumPins();
        if (numPins == 0)
            continue;   

        // define/select src setup
        RF.DefineSetup("srcDsaSetup", srcPins,RF_SOURCE_CW);
        RF.DefineSetup("srcDsaSetup", msrPins,RF_MEASURE);
        RF.ResolveSetup("srcDsaSetup");          
        RF.SelectSetup("srcDsaSetup");

        RFMUX_TRACE_COUT << "RF.ConnectAutoCalLoadBoard(srcPins, msrPins, RF_AUTOCAL_THRU_10DB);" << endl;
        RF.ConnectAutoCalLoadBoard(srcPins, msrPins, RF_AUTOCAL_THRU_10DB);

        
        //-----------------
        // LOOP FREQUENCIES
        //-----------------
        FloatM1D lb_factors(8,0);
        FloatS1D lb_s12Mag(numPins, 0);
        FloatM1D simData(8, 0);
        FloatM1D powerM1D;
        FloatS1D refSrcError(numPins, 0);
        int freqIdx = 0;
        FloatS3D srcError(numPins, numFreqs, numDSACodes);
        for (FloatS freq : freqList)
        {
        
            //Get Ref Msrments
            RFMUX_TRACE_COUT << "Freq " << freq << endl;
            plotLables[freqIdx + 1] = "Freq " + freq.GetText();
            FloatM1D srcFreq(numPins, double(freq));
            //Set to low Power to not affect the digitizer
            RF.SetSource(srcPins, lowPwr, srcFreq, rfPerfomanceMode);
            
            // Keep measure setup the same to eliminate measure error
            RFMUX_TRACE_COUT << "RF.SetMeasure(msrPins, RF_SCALAR, srcLvlM1D, srcFreq, resband, UTPAvg.GetUnsignedS());" << endl;
            RF.SetMeasure(msrPins, RF_SCALAR, srcLvlM1D, srcFreq, resband, UTPAvg.GetUnsignedS());
            RF.Prepare();
            
            //Get LB Calfactors
            for (int pinIdx = 0; pinIdx < numPins; ++pinIdx)
            {            
                RF.ReadAutoCalLoadBoardFactors(srcPins[pinIdx], msrPins[pinIdx], RF_AUTOCAL_THRU_10DB, srcFreq[pinIdx], lb_factors, simData);
                lb_s12Mag[pinIdx] = 10.0*MATH.Log((lb_factors[2][SITE_1] * lb_factors[2][SITE_1] + lb_factors[3][SITE_1] * lb_factors[3][SITE_1]));
            }

            //-----------------
            // LOOP DSAs
            //-----------------
            int dsaIdx = 0;    
            for(FloatS DSA = 0; DSA <= 31.5; DSA = DSA + 0.5)
            {
                RFMUX_TRACE_COUT << "RF.SetAttenUser( " << srcPins << ", " << DSA << " );" << endl;
                RF.SetAttenUser(srcPins,DSA);
                RF.SetSource(srcPins, srcLvlM1D, srcFreq, rfPerfomanceMode);
                
                //Use digitizer
                RF.StartMeasure(msrPins);
                RF.ReadPower(msrPins, powerM1D, simData);
                CheckForOverrange(msrPins);
                      
                for (int pinIdx = 0; pinIdx < numPins; ++pinIdx)
                {
                    //-----------------
                    // Datalog
                    //-----------------
                    srcError[pinIdx][freqIdx][dsaIdx] = srcLvlM1D[pinIdx][SITE_1] - powerM1D[pinIdx][SITE_1] + lb_s12Mag[pinIdx] ;

                    //datalog comment
                    StringS dlogComment = "";
                    dlogComment  +=  StringS("RFMux Source UserDSA Error: ") + StringS("Freq: ") + freq.GetText() +
                                     StringS(" SourceLevel: ") + srcLvlM1D[0][SITE_1].GetText() + StringS("dBm") + StringS(" UserDSA: ") + DSA.GetText() + StringS("dBm"); 
                    unsigned int dlogTestID = 10000000 + (freq/1e7)*10000 + DSA*100;
                    
                    GetTaskLimits("RF_PORTEXP_SourceDSA", limitTarget, limitLow, limitHigh,  0.0, -2.5, 2.5);
                    

                    // DLog error
                    bool thisPass = false;
                    TaskPass &= thisPass = pDatalogger->DLog(dlogTestID,
                                                             srcPins[pinIdx],
                                                             srcError[pinIdx][freqIdx][dsaIdx],
                                                             limitTarget,
                                                             limitLow*LimitScale,
                                                             limitHigh*LimitScale,
                                                             DLOG_SCALE_NONE,
                                                             DLOG_UNIT_DB,
                                                             dlogComment,
                                                             2, // numDigits
                                                             STDF_RATIO_LINEAR);
                                                             
                    plotArraySourceError[numFreqs + 1][dsaIdx] = limitLow*LimitScale;
                    plotArraySourceError[numFreqs + 2][dsaIdx] = limitHigh*LimitScale;
                }// for pinIdx
                ++dsaIdx;
            } // For DSA
            freqIdx++;
        }//for freqs
        

        if(PlotData)
        {
            for( int pinIdx = 0; pinIdx < numPins; ++pinIdx)
            {
                for (int freqIdx = 0; freqIdx < numFreqs; freqIdx++)
                {
                    plotArraySourceError[freqIdx + 1] = srcError[pinIdx][freqIdx];
                }
                int port = GetChanFromPinM(srcPins[pinIdx]);
                StringS testerName = getenv("LTX_TESTER");
                testerName = testerName + " Port " + CONV.IntToString(port);
                plotLables[0] = "DSAs";
                structSourceError.xLabel = "PortExp DSA";
                structSourceError.yLabel = "dB";
                structSourceError.name = testerName + "_SourceError.";
                plotArraySourceError[0] = DSAS1D;
                plotLables[plotLables.GetSize() - 2] = "Low Limit";
                plotLables[plotLables.GetSize() - 1] = "High Limit";
                plotResults(structSourceError, plotArraySourceError, plotLables);

            }
        }
               
        RF.DeleteSetup("srcDsaSetup");
    }//For CalIter
    
    RFMUX_TRACE("RFMUXVerifySourceMeasureDSA::VerifySourceUserDsa", "EXIT")
}


void RFMUXVerifySourceMeasureDSA::VerifyMeasureUserDsa()
{
    RFMUX_TRACE("RFMUXVerifySourceMeasureDSA::VerifyMeasureUserDsa", "ENTER")
    
    PinML srcPins;
    PinML msrPins;
    IntS numPins;
    FloatS limitTarget, limitLow, limitHigh;
    //Keep srcLevel low to allow generator to reach source level with max DSA setting of 31.5
    double srcLevel = msrVrfLevel;
    Limit_struct tempLims(GetLimits("RF_PORTEXP_SourceDSA"));    
    RFPerformanceS rfPerfomanceMode = SelectedPerformanceMode == 0 ? RF_PERFORMANCE_HIGH_LINEARITY : RF_PERFORMANCE_HIGH_SNR;
    FloatS2D plotArrayMeasureError;
    
    RFCalPortFreqList *pCalList = pRFMUXCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU, FREQUENCIES_ONLY, &(RFMUXFunctions::MapFFFRemoveNonRFMUXPorts));
    UnsignedS numPinSets = pCalList->size();
    if (numPinSets < 1)
        cout << "VerifyUserDSA Port List Has No Ports" << endl;
        
    std::vector<double> freqList;
    buildFreqList(freqList, (*pCalList->begin()));
    int numFreqs = freqList.size();
    int numPlots = numFreqs + 2 + 1; //+High and low limits +1 for offset
    plotLables.Resize(numPlots);
    plotArrayMeasureError.Resize(numPlots, numDSACodes);
  
    
    int pinIndex = 1;
    for (RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         ++calListIter)
    {
        TestFreqPortStructure calStruct = (*calListIter);
        msrPins = calStruct.Ports; // srcPins.Print();
        srcPins = calStruct.PairedPort;
        numPins = msrPins.GetNumPins();
        FloatM1D srcLvlM1D(numPins, srcLevel);
        FloatM1D lowPwr(numPins, -99);
        FloatM1D resband( numPins, double(Resband));
              
        // allow for selecting an individual port (skip non-selected ports)
        for (int pinIdx = numPins - 1; pinIdx >= 0; pinIdx--)
        {
            IntS PortNum = IntS(GetChanFromPinM(msrPins[pinIdx]));
            if (!RFMUXBase::isPortSelected(PortNum))
            {
                cout << "Source port " << PortNum << " not selected, skipping." << endl;
                srcPins = srcPins - srcPins[pinIdx];
                msrPins = msrPins - msrPins[pinIdx];
            }
        }
        numPins = msrPins.GetNumPins();
        if (numPins == 0)
            continue;   

        // define/select src setup
        RF.DefineSetup("msrDsaSetup", srcPins,RF_SOURCE_CW);
        RF.DefineSetup("msrDsaSetup", msrPins,RF_MEASURE);
        RF.ResolveSetup("msrDsaSetup");          
        RF.SelectSetup("msrDsaSetup");
        
        RF.ConnectAutoCalLoadBoard(srcPins, msrPins, RF_AUTOCAL_THRU_10DB);
 
        //-----------------
        // LOOP FREQUENCIES
        //-----------------
        FloatM1D lb_factors(8,0);
        FloatM1D simData(8, 0);
        FloatS1D lb_s12Mag(numPins);
        FloatM1D powerM1D;
        int freqIdx = 0;
        FloatS3D msrError(numPins, numFreqs, numDSACodes);
        FloatS1D refMsrError(numPins, 0);
        for (FloatS freq : freqList)
        {
            plotLables[freqIdx + 1] = "Freq " + freq.GetText();
            FloatM1D srcFreq(numPins, double(freq));
      
            //-----------------
            // LOOP DSAs
            //-----------------
            int dsaIdx = 0; 
            RF.SetSource(srcPins, srcLvlM1D, srcFreq, rfPerfomanceMode);
            
            //Get LB Calfactors
            for (int pinIdx = 0; pinIdx < numPins; ++pinIdx)
            {
                RF.ReadAutoCalLoadBoardFactors(srcPins[pinIdx], msrPins[pinIdx], RF_AUTOCAL_THRU_10DB, srcFreq[pinIdx], lb_factors, simData);
                lb_s12Mag[pinIdx] = 10.0*MATH.Log((lb_factors[2][SITE_1] * lb_factors[2][SITE_1] + lb_factors[3][SITE_1] * lb_factors[3][SITE_1]));
            }
                       
            for(FloatS DSA = 0; DSA <= 31.5; DSA = DSA + 0.5)
            {
                RF.SetAttenUser(msrPins,DSA);
                RF.SetMeasure(msrPins, RF_SCALAR, srcLvlM1D, srcFreq, resband, UTPAvg.GetUnsignedS());
                RF.Prepare();
                //Use digitizer
                RF.StartMeasure(msrPins);
                RF.ReadPower(msrPins, powerM1D, simData);
                CheckForOverrange(msrPins);
                
                for (int pinIdx = 0; pinIdx < numPins; ++pinIdx)
                {                    
                    //-----------------
                    // Datalog
                    //-----------------
                    msrError[pinIdx][freqIdx][dsaIdx] = srcLvlM1D[pinIdx][SITE_1] - powerM1D[pinIdx][SITE_1] + lb_s12Mag[pinIdx];
                    
                    //datalog comment
                    StringS dlogComment = "";
                    dlogComment  +=  StringS("RFMux Measure UserDSA Error: ") + StringS("Freq: ") + freq.GetText() +
                                     StringS(" MeasureLevel: ") + srcLvlM1D[0][SITE_1].GetText() + StringS("dBm") + StringS(" UserDSA: ") + DSA.GetText() + StringS("dBm"); 
                    unsigned int dlogTestID = 40000000 + (freq/1e7)*1000 + DSA*100;
                    GetTaskLimits("RF_PORTEXP_MeasureDSA", limitTarget, limitLow, limitHigh,  0.0, -2.5, 2.5);

                    
                    // DLog error
                    bool thisPass = false;
                    TaskPass &= thisPass = pDatalogger->DLog(dlogTestID,
                                                             msrPins[pinIdx],
                                                             msrError[pinIdx][freqIdx][dsaIdx],
                                                             limitTarget,
                                                             limitLow*LimitScale,
                                                             limitHigh*LimitScale,
                                                             DLOG_SCALE_NONE,
                                                             DLOG_UNIT_DB,
                                                             dlogComment,
                                                             2, // numDigits
                                                             STDF_RATIO_LINEAR);
                                                             
                    plotArrayMeasureError[numFreqs + 1][dsaIdx] = limitLow*LimitScale;
                    plotArrayMeasureError[numFreqs + 2][dsaIdx] = limitHigh*LimitScale;
                }// for pinIdx
                ++dsaIdx;

            } // For DSA
            freqIdx++;
                    
        }//for freqs
        

        if(PlotData)
        {
            for( int pinIdx = 0; pinIdx < numPins; ++pinIdx)
            {
                for (int freqIdx = 0; freqIdx < numFreqs; freqIdx++)
                {
                    plotArrayMeasureError[freqIdx + 1] = msrError[pinIdx][freqIdx];
                }
                int port = GetChanFromPinM(msrPins[pinIdx]);
                StringS testerName = getenv("LTX_TESTER");
                testerName = testerName + " Port " + CONV.IntToString(port);
                plotLables[0] = "DSAs";
                structMeasureError.xLabel = "DSA";
                structMeasureError.yLabel = "dB";
                structMeasureError.name = testerName + "_MeasureDSAError.";
                plotArrayMeasureError[0] = DSAS1D;
                plotLables[plotLables.GetSize() - 2] = "Low Limit";
                plotLables[plotLables.GetSize() - 1] = "High Limit";
                plotResults(structMeasureError, plotArrayMeasureError, plotLables);
            }
        }
        RF.DeleteSetup("msrDsaSetup");
    }//For CalIter
    
    RFMUX_TRACE("RFMUXVerifySourceMeasureDSA::VerifyMeasureUserDsa", "EXIT")
}


void RFMUXVerifySourceMeasureDSA::buildFreqList(std::vector<double> &freqList, const TestFreqPortStructure &calStruct)
{
    // Build frequency list based on char params
    const double fstart = FreqStart * ONE_MHZ;
    const double fstop  = FreqStop  * ONE_MHZ;
    if (FreqStep > 0)
    {
        const double fstep = FreqStep * ONE_MHZ;
        for (double freq = fstart; freq <= fstop; freq += fstep)
            freqList.push_back(freq);
        // Make sure sweep ends on lastFreq
        double lastFreq = *freqList.rbegin();
        if (lastFreq < fstop)
        {
            if (lastFreq > fstop - fstep/2)
                // Avoid situation where 0.33 + 0.33 + 0.33 = 0.99 and lastFreq is 1.0
                *freqList.rbegin() = fstop;
            else
                freqList.push_back(fstop);
        }
    }
    else
    {
        int numFreqs = calStruct.FrequencyList.GetSize();
        for (int freqIndex = 0; freqIndex < numFreqs; freqIndex++)
        {
            double freq = calStruct.FrequencyList[freqIndex][SITE_1];
            if (freq >= fstart && freq <= fstop)
                freqList.push_back(freq);
        }
    }
}

void RFMUXVerifySourceMeasureDSA::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    RFMUX_TRACE("RFMUXVerifySourceMeasureDSA::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    pRFMUXCalObj->LoadEngineeringCalMode(PreviousCalMode);

    RFMUX_TRACE("RFMUXVerifySourceMeasureDSA::TaskCleanup", "EXIT")
}

void RFMUXVerifySourceMeasureDSA::UpdateCharParams()         // Used to update Char parameters
{
    RFMUX_TRACE("RFMUXVerifySourceMeasureDSA::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    RFMUX_TRACE("RFMUXVerifySourceMeasureDSA::UpdateCharParams", "EXIT")
}

BoolM1D RFMUXVerifySourceMeasureDSA::CheckForOverrange(const PinML &msrPins)
{
    // check overrangeM1D
    BoolM1D overrangeM1D, overrangeSimM1D(UTL_VOID);
    RF.ReadDigitizerOverrangeFlag(msrPins, overrangeM1D, overrangeSimM1D);
    if (overrangeM1D.AnyEqual(true))
    {
        int overRangeCount = 0;
        for(int i=0; i < overrangeM1D.GetSize(); ++i)
        {              
            if (overrangeM1D[i] == true )
                ++overRangeCount;
        }
        cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << endl;
        throw TaskIncompleteException( "ReadDigitizerOverrangeFlag returned TRUE" );
    } 

    return(overrangeM1D);
}


UDSTASK_CLASS(RFMUXVerifySourceMeasureDSA)