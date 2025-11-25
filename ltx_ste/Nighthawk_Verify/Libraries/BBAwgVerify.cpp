#include "BBAwgVerify.h"
#include "BBCommon.h"
#include "RFCommon.h"
#include "RFTrace.h"
#include "rf_generator.h"
#include "relayBoard.h"

extern RFS::GENERATOR* RFGen;
//extern USB_RELAY_BOARD *pRelayBoard;

// BB Variables Initialization
USB_RELAY_BOARD *pRelayBoard = NULL;
static float AlbConnectTime = 100.0e-3;


bool BBAwgAcAccuracy( PinML& awgPins, PinML& digPins, StringS& acSpecFileName, IntS specNum, IntS fNum, IntS vNum, IntS oNum, BoolS EnablePlots)
{
    bool rtnBool = true;


    // TODO:  REFACTOR TO TEST AWG ACCURACY INSTEAD OF DIG.

    // The RFGen is Measured at each Freq, Vlevel, and Voffset using the power meter
    // The RFGen is the connected to a DigPin and loops over Freq, Level & Offset for a Filter and Voltage Range setting.
    // Accuracy is calculated by taking the Digitizer reading and subtracting the Power Meter reading.
    // Spec: Freqstart, Freqstop, Freqstep, VPeakstart, VPeakstop, VPeakstep, VOffstart, VOffstop, VOffstep, FilterPath, FilterFreq, VRange, SampleRate, Samples, AvgMode, AvgNum, AccuracyLimit

    ////////////////////
    // Open Autocal
    ////////////////////
    bool  autoCalLoadboardOpened = false;
    RFAutoCalTypeS lbType = RF.GetAutoCalLoadBoardType();
    if( lbType == RF_AUTOCAL_NONE )
    {
        printf("-------------------------------------------------------\n");
        printf("-----                                             -----\n");
        printf("----- REQUIRES AUTOCAL LOAD BOARD TO RUN          -----\n");
        printf("-----                                             -----\n");
        printf("-------------------------------------------------------\n");
        //ERR.ReportError(ERR_INTERNAL, "REQUIRES AUTOCAL LOAD BOARD TO RUN");
    }
    else
    {
        // open loadboard
        RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard(false);
        autoCalLoadboardOpened = true;
        std::cout << std::endl;
    }

    ////////////////////
    // Get Accuracy Spec
    ////////////////////

    AwgAccSpecList accSpecList;
    IntS specSize = BBAwgGetAccSpec( acSpecFileName, accSpecList );     
    APP_TRACE( "accSpecList.size()", accSpecList.size() )
    if( rtnBool==false)
    {
        ERR.ReportError(ERR_INTERNAL, "Accuracy Spec File is Empty, size = ", specSize, SITE_1, UTL_VOID);
    }

    ////////////////////
    // Measure Accuracy
    ////////////////////

    /////////////////////////
    // Loop through Spec List
    /////////////////////////
    for( IntS specIndex=0; specIndex<specSize; ++specIndex )
    {
        // Skip all but selected SpecNum
        if( specNum!=0  && specNum!=specIndex+1 )
        {
                APP_TRACE( "Skipping specIndex", specIndex )
                continue;
         }
         APP_TRACE( "specIndex", specIndex )
         AwgAccSpecStruct accSpecStruct = accSpecList[specIndex];

         ////////////////////////////////////////////////////////////////////////
         // Get the Frequencies, Voltages and Offsets from the Spec
         ////////////////////////////////////////////////////////////////////////

         FloatS1D freqsS1D;  
         IntS numFreqs = BBAwgGetAccSpecFreqs( accSpecStruct, freqsS1D );
         APP_TRACE( "freqsS1D", freqsS1D )

         FloatS1D voltagesS1D; 
         IntS numVoltages = BBAwgGetAccSpecVoltages( accSpecStruct, voltagesS1D );
         APP_TRACE( "voltagesS1D", voltagesS1D )

         FloatS1D offsetsS1D;
         IntS numOffsets = BBAwgGetAccSpecOffsets( accSpecStruct, offsetsS1D );
         APP_TRACE( "offsetsS1D", offsetsS1D )


         // Connect RFGen to Power Sensor on loadboard
         RF.ConnectAutoCalLoadBoard("Slot216_RF_1", RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR); //rf pin is only used to specify RFNH driver. Pin number is irrelevant as long as it is a valid RFNH pin
         TIME.Wait(AlbConnectTime);

         ////////////////////////////////////////////////////////////
         // measure actual power level - at freq, voltage and offset
         ////////////////////////////////////////////////////////////
         FloatS3D actualVotagesS3D = BBAwgMeasureActualAwgAcVoltages( freqsS1D, voltagesS1D, offsetsS1D );

         // Set Filter     **TODO**

         ///////////////////////
         // loop through DigIns
         ///////////////////////
         for( IntS pinIndex=0; pinIndex<digPins.GetNumPins(); ++pinIndex)
         {
             APP_TRACE( "pinIndex", pinIndex )

             PinM digPin = digPins[pinIndex];
             PinM awgPin = awgPins[pinIndex];

             // Connect RFGen to DigIn   
             RF.ConnectAutoCalLoadBoard( digPin, RF_AUTOCAL_EXTERNAL_SOURCE);
             // Connect relay board   **TODO**

             //////////////
             // Loop Freqs
             //////////////
             for( IntS fIndex=0; fIndex<numFreqs; ++fIndex )
             {
                 // Skip all but selected fNum
                 if( fNum!=0  && fNum!=fIndex+1 )
                 {
                  APP_TRACE( "Skipping fIndex", fIndex )
                  continue;
                 }
                 APP_TRACE( "fIndex", fIndex )
                 APP_TRACE( "freqsS1D[fIndex]", freqsS1D[fIndex] )

                 FloatS freqS = freqsS1D[fIndex];
           
                 ////////////////
                 // Loop Voltage
                 ////////////////
                 for( IntS vIndex=0; vIndex<numVoltages; ++vIndex)
                 {
                     // Skip all but selected vNum
                     if( vNum!=0  && vNum!=vIndex+1 )
                     {
                      APP_TRACE( "Skipping vIndex", vIndex )
                      continue;
                     }
                     APP_TRACE( "vIndex", vIndex )
                     APP_TRACE( "voltagesS1D[vIndex]", voltagesS1D[vIndex] )

                     FloatS voltageS = voltagesS1D[vIndex];
                     FloatS powerS = CONV.VoltsTodBm ((voltageS/(MATH.Sqrt(2))), 50.0);
                    
                     //////////////
                     // Loop Offset
                     //////////////
                     IntS oNumS =0;
                     for( IntS oIndex=0; oIndex<numOffsets; ++oIndex)
                     {
                         // Skip all but selected vNum
                         if( oNum!=0  && oNum!=oIndex+1 )
                         {
                          APP_TRACE( "Skipping oIndex", oIndex )
                          continue;
                         }
                         APP_TRACE( "oIndex", oIndex )
                         APP_TRACE( "offsetsS1D[oIndex]", voltagesS1D[oIndex] )

                         FloatS offsetS = offsetsS1D[oIndex];

                         // Set RFGen Freq, Voltage and Offset    **TODO** offset?????
                         if( !SYS.TesterSimulated() )
                         {
                             // SetSource to rfFreqsS1D[rfFreqIndex] rfLevelsS1D[rfLevelIndex]
                             RFGen->SetFrequencyAndLevel(freqS, powerS );
                         }

                         // Measure with Digitizer
                         BoolS dig50ohms = true;
                         FloatS digRateS = accSpecStruct.digRate;
                         UnsignedS samplesS= accSpecStruct.digSamples;
                         UnsignedM samplesM = accSpecStruct.digSamples;
                         BoolS srcIsDcS = false;
                         IntS digAvgsS = accSpecStruct.digAvgs;
                         RFAverageModeS digAvgMode = RF_AVERAGE_UTP;
                         if( accSpecStruct.digAvgMode == 'P')
                         {
                             digAvgMode = RF_AVERAGE_POWER;
                         }
                         FloatS digWaitS = digRateS * samplesS + 10.0e-6;
                         FloatM vM = 0.0;
                         FloatM pwrM = 0.0;
                         FloatM1D tDomainM1D;
                         FloatM1D fDomainM1D;
                         StringS conditionStrS = "Accuracy: " + digPin.GetText() + " " + freqS.GetText() + " " + digRateS.GetText() + " " + samplesM[SITE_1].GetText() + " "
                                                              + voltageS.GetText() + " " + digAvgMode.GetText() + " " + digWaitS.GetText();
                         BBComDigMeasure( digPin, dig50ohms , freqS, digRateS , samplesM, voltageS, offsetS, srcIsDcS, digAvgsS, digAvgMode, digWaitS, vM,  pwrM, tDomainM1D, fDomainM1D, conditionStrS );

                         // Calculate Accuracy
                         FloatS accErrorS = vM[SITE_1] = actualVotagesS3D[fIndex][vIndex][oIndex];

                         // If expanded data print measurements    **TODO**

                         // Datalog with unique TestID for freq, level and offset
                         FloatS loLimitS = -accSpecStruct.tolerance;
                         FloatS hiLimitS = +accSpecStruct.tolerance;    
                         IntS minorIdS = BBAwgGetAcMinorID( specIndex, fIndex, vIndex );
                         StringS dlogStringS = "ACC Spec" + specIndex.GetText() + ": " + conditionStrS;

                         APP_TRACE( "DLOG.Value", 0 )
                         TMResultM testResultM = DLOG.Value( digPin, accErrorS , loLimitS , hiLimitS ,"", dlogStringS , UTL_VOID , UTL_VOID , minorIdS ,ER_PASS,true );
                         TMResultS testResultS = testResultM[SITE_1];
                         if( testResultS != TM_PASS )
                             rtnBool = false;  // TODO: change return to be TMResultS

                         // If expanded data plot Freq Response    **TODO** 

                     } // for( IntS oIndex=
                 } // for( IntS vIndex
             } // for( IntS fIndex
         } // for( IntS pinIndex
    } // for( IntS specIndex

    return( rtnBool);
} // BBAwgAcAccuracy

bool BBAwgDcAccuracy( PinML& awgPins, PinML& digPins, StringS& dcSpecFileName, IntS specNum, IntS fNum, IntS vNum, IntS oNum, BoolS EnablePlots)
{
     bool rtnBool = true;

     // TODO: add test code
     PinM dmmPinM = PinML("ALL_DMM34401A")[0];
     FloatM resultM;
     FloatM simValM(0.1234567);
     FloatM voltageDC = 0.9;


     // Configure DMM 
     DMM.Initialize(dmmPinM);
     DMM.SetMeasureMode    (dmmPinM, DMM_MODE_MEASURE_V);
     DMM.SetMeasureSamples (dmmPinM, 10);

     //Initialize AWG
     DSP.Initialize(awgPins);
     FloatM Zout = 50.0;
     DSP.SetDUTImpedance(awgPins,Zout);
     DSP.SetOffsetMode      (awgPins, DSP_OFFSET_INTERNAL);
     DSP.SetCommonModeOffset(awgPins, 0.0);
     DSP.SetStaticDCOutput  (awgPins, 0.0);


     ////////////////////
     // Get Accuracy Spec
     ////////////////////

     AwgAccSpecList accSpecList;
     IntS specSize = BBAwgGetAccSpec( dcSpecFileName, accSpecList );     
     APP_TRACE( "accSpecList.size()", accSpecList.size() )
     if( rtnBool==false)
     {
         ERR.ReportError(ERR_INTERNAL, "Accuracy Spec File is Empty, size = ", specSize, SITE_1, UTL_VOID);
     }

     ////////////////////
     // Measure Accuracy
     ////////////////////

     /////////////////////////
     // Loop through Spec List
     /////////////////////////
     for( IntS specIndex=0; specIndex<specSize; ++specIndex )
     {
         // Skip all but selected SpecNum
         if( specNum!=0  && specNum!=specIndex+1 )
         {
                 APP_TRACE( "Skipping specIndex", specIndex )
                 continue;
          }
          APP_TRACE( "specIndex", specIndex )
          AwgAccSpecStruct accSpecStruct = accSpecList[specIndex];

          ////////////////////////////////////////////////////////////////////////
          // Get the DC Voltages and Offsets from the Spec
          ////////////////////////////////////////////////////////////////////////

          FloatS1D voltagesS1D; 
          IntS numVoltages = BBAwgGetAccSpecVoltages( accSpecStruct, voltagesS1D );
          APP_TRACE( "voltagesS1D", voltagesS1D )

          FloatS1D offsetsS1D;
          IntS numOffsets = BBAwgGetAccSpecOffsets( accSpecStruct, offsetsS1D );
          APP_TRACE( "offsetsS1D", offsetsS1D )

          ///////////////////////
          // loop through Awg pins
          ///////////////////////
          IntS numAwgPins = 2; // TODO replace 2 with awgPins.GetNumPins(). Use 2 until number of awg resources in NH driver is fixed.
          for( IntS pinIndex=0; pinIndex < numAwgPins; ++pinIndex) 
          {
              APP_TRACE( "pinIndex", pinIndex )

              PinM awgPin = awgPins[pinIndex];
              RF_DMM_SELECTOR awgDmmConn = (pinIndex%2 == 0 ? AWG1_DMM : AWG2_DMM);

              // Connect AWG to DMM
              DSP.SetCommonModeOffset(awgPin, 0.0);
              DSP.SetStaticDCOutput  (awgPins, 0.0);
              DSP.Connect(awgPin, DSP_TO_DUT, DSP_MODE_SE);
              pRelayBoard->ConnectionMake(awgDmmConn);


              //////////////
              // Loop Offset
              //////////////
              IntS oNumS = 0;
              for( IntS oIndex=0; oIndex<numOffsets; ++oIndex)
              {
                  // Skip all but selected vNum
                  if( oNum!=0  && oNum!=oIndex+1 )
                  {
                   APP_TRACE( "Skipping oIndex", oIndex )
                   continue;
                  }
                  APP_TRACE( "oIndex", oIndex )
                  APP_TRACE( "offsetsS1D[oIndex]", offsetsS1D[oIndex] )

                  FloatS offsetS = offsetsS1D[oIndex];

                  // Set Common Mode voltage
                  DSP.SetCommonModeOffset(awgPin, offsetS);
                  TIME.Wait(10ms);

                   // Measure with range 5.0V
                  simValM = offsetS;
                  DMM.Measure (dmmPinM, FloatS(5.0), FloatS(0.0001), resultM, simValM);

                  // Calculate Accuracy
                  FloatS accErrorS = 2*offsetS-resultM[SITE_1];
                  //std::cout << awgPin << "\tresultM = " << resultM << "\taccErrorS = " << accErrorS << std::endl;

                  // Datalog with unique TestID for level and offset
                  StringS conditionStrS = "Accuracy: " + awgPin.GetText() + " " + offsetS.GetText();
                  FloatS loLimitS = -accSpecStruct.tolerance;
                  FloatS hiLimitS = +accSpecStruct.tolerance;
                  IntS vIndex = 0;    
                  IntS minorIdS = BBAwgGetDcMinorID( specIndex, oIndex, vIndex );
                  StringS dlogStringS = "ACC Spec" + specIndex.GetText() + ": " + conditionStrS;

                  APP_TRACE( "DLOG.Value", 0 )
                  TMResultM testResultM = DLOG.Value( awgPin, accErrorS , loLimitS , hiLimitS ,"", dlogStringS , UTL_VOID , UTL_VOID , minorIdS ,ER_PASS,true );
                  TMResultS testResultS = testResultM[SITE_1];
                  if( testResultS != TM_PASS )
                      rtnBool = false;  // TODO: change return to be TMResultS

                  // If expanded data plot Freq Response    **TODO** 

              } // for( IntS oIndex=
              DSP.SetCommonModeOffset(awgPin, 0.0);


              ////////////////
              // Loop Voltage
              ////////////////
              for( IntS vIndex=0; vIndex<numVoltages; ++vIndex)
              {
                  // Skip all but selected vNum
                  if( vNum!=0  && vNum!=vIndex+1 )
                  {
                   APP_TRACE( "Skipping vIndex", vIndex )
                   continue;
                  }
                  APP_TRACE( "vIndex", vIndex )
                  APP_TRACE( "voltagesS1D[vIndex]", voltagesS1D[vIndex] )

                  FloatS voltageS = voltagesS1D[vIndex];

                  // Set DC voltage
                  DSP.SetStaticDCOutput (awgPin, voltageS);
                  TIME.Wait(10ms);

                   // Measure with range 5.0V
                  simValM = voltageS;
                  DMM.Measure (dmmPinM, FloatS(5.0), FloatS(0.0001), resultM, simValM);

                  // Calculate Accuracy
                  FloatS accErrorS = voltageS-resultM[SITE_1];
                  //std::cout << awgPin << "\tresultM = " << resultM << "\taccErrorS = " << accErrorS << std::endl;

                  // Datalog with unique TestID for level and offset
                  StringS conditionStrS = "Accuracy: " + awgPin.GetText() + " " + voltageS.GetText();
                  FloatS loLimitS = -accSpecStruct.tolerance;
                  FloatS hiLimitS = +accSpecStruct.tolerance;
                  IntS oIndex = 100;    
                  IntS minorIdS = BBAwgGetDcMinorID( specIndex, oIndex, vIndex );
                  StringS dlogStringS = "ACC Spec" + specIndex.GetText() + ": " + conditionStrS;

                  APP_TRACE( "DLOG.Value", 0 )
                  TMResultM testResultM = DLOG.Value( awgPin, accErrorS , loLimitS , hiLimitS ,"", dlogStringS , UTL_VOID , UTL_VOID , minorIdS ,ER_PASS,true );
                  TMResultS testResultS = testResultM[SITE_1];
                  if( testResultS != TM_PASS )
                      rtnBool = false;  // TODO: change return to be TMResultS

                  // If expanded data plot Freq Response    **TODO** 


              } // for( IntS vIndex
              DSP.SetCommonModeOffset(awgPin, 0.0);

          } // for( IntS pinIndex
     } // for( IntS specIndex

     // Disconnect meter
     DMM.SetMeasureMode(dmmPinM, DMM_DISCONNECTED);

     return( rtnBool);
} // BBAwgDcAccuracy


IntS BBAwgGetAccSpec( const StringS &specFileName, AwgAccSpecList &offSpecList )
{
    int lineIndex   = 0;
    int lineNum     = lineIndex+1;
    int count       = 0;
    std::ifstream ifs(specFileName);
    std::string lineString;

    // Make sure the SpecList is empty
    offSpecList.clear();

    if( ifs.is_open() )
    {
        while( getline(ifs, lineString) )
	    {
            APP_TRACE( "lineString", lineString )
            std::vector<std::string> lineVector = split_string( lineString );
            int count = lineVector.size();

            // process spec lines
            if( count>0 && lineVector[0]!="#")
            {
                if( count == 17)
                {// Valid number of spec parameters on line to process

                    // process the spec line
                          AwgAccSpecStruct specStruct;
                          //#   FMIN,   FMAX,     FSTP,   VPKMIN,  VPKMAX, VPKSTEP, VOMIN,  VOMAX,  VOSTEP, DIGFLT, DIGFLTFREQ, DIGVRNG, DIGRATE, DIGSAMPS, DIGAVGS, DIGAVGMODE,   TOL,
                          sscanf(lineVector[0].c_str(), "%lf", &specStruct.fMin);         // Hz
                          sscanf(lineVector[1].c_str(), "%lf", &specStruct.fMax);         // Hz
                          sscanf(lineVector[2].c_str(), "%lf", &specStruct.fStep);        // Hz
                          sscanf(lineVector[3].c_str(), "%lf", &specStruct.vPkMin);       // V
                          sscanf(lineVector[4].c_str(), "%lf", &specStruct.vPkMax);       // V
                          sscanf(lineVector[5].c_str(), "%lf", &specStruct.vPkStep);      // V
                          sscanf(lineVector[6].c_str(), "%lf", &specStruct.vOffMin);      // V
                          sscanf(lineVector[7].c_str(), "%lf", &specStruct.vOffMax);      // V
                          sscanf(lineVector[8].c_str(), "%lf", &specStruct.vOffStep);     // V
                          sscanf(lineVector[9].c_str(), "%lf", &specStruct.digFltType);   // B=Bypass L=LowPass P=BandPass N=Noise R=BandReject
                          sscanf(lineVector[10].c_str(), "%lf", &specStruct.digFltFreq);  // Hz
                          sscanf(lineVector[11].c_str(), "%lf", &specStruct.digVRng);     // Voltage Range
                          sscanf(lineVector[12].c_str(), "%lf", &specStruct.digRate);     // Hz
                          sscanf(lineVector[13].c_str(), " %c", &specStruct.digSamples);  // N
                          sscanf(lineVector[14].c_str(), " %c", &specStruct.digAvgs);     // N
                          sscanf(lineVector[15].c_str(), "%lf", &specStruct.digAvgMode);  // U=UTP P=Power
                          sscanf(lineVector[16].c_str(), "%lf", &specStruct.tolerance);   // V
                          
                          // add each struct for each line to the list
                          offSpecList.push_back( specStruct );
  
                }
                else
                {// Incorrect number of spec parameters
                    std::cout << "Incorrect number of spec parameters on line " << lineNum << "of Spec file " << specFileName << std::endl;
                }          
            } // if( count> 
            ++lineIndex;
            lineNum = lineIndex+1;      
        } // while( getline
    }
    else
    {
       std::cout << "Could not open file: " << specFileName << std::endl;
    }

  return( offSpecList.size() );
} // BBAwgGetAccSpec


std::vector<std::string> split_string(const std::string &st )
{ 
    std::vector<std::string> tokens;
    size_t comment_found = 0;
    size_t delimiter_found = 0;
    unsigned long string_stop =st.size()-1; //This marks the last element of the string that we can use
    unsigned long string_start =0;
    
    comment_found = st.find("#");  //Find a comment on the line
    if(comment_found == std::string::npos)    //We didnt find a comment
    {
       // printf("            No Comment on line\n");
        string_stop = st.size(); 
    }
    else
    {
        string_stop = comment_found;
        //  printf("        Comment found at: %u\n", string_stop);
    }
    
    if(string_start == string_stop) //All comment line, just return nothing
    {
        //printf("        All Comment, returning\n");
        return(tokens);  
    }
    const char* delims = ",";
    std::string no_comment_string = st.substr(string_start, string_stop-string_start);
    no_comment_string+="\n";
    // printf("%s\n", no_comment_string.c_str());
    delimiter_found = no_comment_string.find_first_of(delims );    
    while(delimiter_found != std::string::npos)
    {
       // printf("        start %i   stop %i   delim loc %i\n", string_start, string_stop, delimiter_found);
        tokens.push_back(no_comment_string.substr(string_start, delimiter_found-string_start));
       // printf("            token = %s\n", tokens[tokens.size()-1].c_str());
        string_start =  delimiter_found  +1;
        delimiter_found = no_comment_string.find_first_of(delims, string_start); // string_stop-string_start+1);
    }
    
    // Remove whitespace from the tokens vector
    // Any token that is entirely whitespace gets removed
    // Whitespace from individual tokens remain. 
    unsigned num_tokens = tokens.size();
    for(int i = 0;i<num_tokens;i++)
    {
        delimiter_found = tokens[i].find_first_not_of("\t\n\v\f\r " );    
        if(delimiter_found == std::string::npos)
        {
            tokens.erase (tokens.begin()+i);
            i--;
            num_tokens = tokens.size();
        }  
    }
    
    if(0)
    {
        //Debug print this stuff off
        num_tokens = tokens.size();
        for(int i = 0;i<num_tokens;i++)
        {
            printf("           new token = %s\n", tokens[i].c_str());
        }
    }
    return(tokens);
} // split_string



IntS BBAwgGetAccSpecFreqs( AwgAccSpecStruct &accSpecStruct, FloatS1D &freqsS1D )
{
    IntS numFreqs = 1;
    if( (accSpecStruct.fMax<=accSpecStruct.fMin) || (accSpecStruct.fMax==0) || (accSpecStruct.fStep==0) )
    {
        // Just one frequency specified
        freqsS1D.Resize(numFreqs, SV_CONTENT_LOSE);
        freqsS1D[0] = accSpecStruct.fMin;
    }
    else
    {
        // More than one frequency specified
        numFreqs = ( accSpecStruct.fMax - accSpecStruct.fMin ) / accSpecStruct.fStep + 1;
        if( (accSpecStruct.fMin + numFreqs * accSpecStruct.fStep) < accSpecStruct.fMax ) ++numFreqs;
        freqsS1D.Resize(numFreqs, SV_CONTENT_LOSE);
        int fIndex=0;
        for( double freq=accSpecStruct.fMin; freq<=accSpecStruct.fMax; freq+=accSpecStruct.fStep, ++fIndex )
        {
            freqsS1D[fIndex] = freq;
        }
    }
    return( numFreqs );
} // GetAccSpecFreqs


IntS BBAwgGetAccSpecVoltages( AwgAccSpecStruct &accSpecStruct, FloatS1D &voltagesS1D )
{
    IntS numVoltages = 1;
     if( (accSpecStruct.vPkMax<=accSpecStruct.vPkMin) || (accSpecStruct.vPkMax==0) || (accSpecStruct.vPkStep==0) )
    {
        // Just one voltage specified
        voltagesS1D.Resize(numVoltages, SV_CONTENT_LOSE);
        voltagesS1D[0] = accSpecStruct.vPkMin;
    }
    else
    {
        // More than one voltage specified
        numVoltages = ( accSpecStruct.vPkMax - accSpecStruct.vPkMin ) / accSpecStruct.vPkStep + 1;
        if( (accSpecStruct.vPkMin + numVoltages * accSpecStruct.vPkStep) < accSpecStruct.vPkMax ) ++numVoltages;
        voltagesS1D.Resize(numVoltages, SV_CONTENT_LOSE);
        int vIndex=0;
        for( double voltage=accSpecStruct.vPkMin; voltage<=accSpecStruct.vPkMax; voltage+=accSpecStruct.vPkStep, ++vIndex )
        {
            voltagesS1D[vIndex] = voltage;
        }
    }
    return( numVoltages );
} // BBAwgGetAccSpecVoltages


IntS BBAwgGetAccSpecOffsets( AwgAccSpecStruct &accSpecStruct, FloatS1D &offsetsS1D )
{
    IntS numOffsets = 1;
     if( (accSpecStruct.vOffMax<=accSpecStruct.vOffMin) || (accSpecStruct.vOffMax==0) || (accSpecStruct.vOffStep==0) )
    {
        // Just one offset specified
        offsetsS1D.Resize(numOffsets, SV_CONTENT_LOSE);
        offsetsS1D[0] = accSpecStruct.vOffMin;
    }
    else
    {
        // More than one offset specified
        numOffsets = ( accSpecStruct.vOffMax - accSpecStruct.vOffMin ) / accSpecStruct.vOffStep + 1;
        if( (accSpecStruct.vOffMin + numOffsets * accSpecStruct.vOffStep) < accSpecStruct.vOffMax ) ++numOffsets;
        offsetsS1D.Resize(numOffsets, SV_CONTENT_LOSE);
        int oIndex=0;
        for( double offset=accSpecStruct.vOffMin; offset<=accSpecStruct.vOffMax; offset+=accSpecStruct.vOffStep, ++oIndex )
        {
            offsetsS1D[oIndex] = offset;
        }
    }
    return( numOffsets );
} // BBAwgGetAccSpecOffsets


IntS BBAwgGetDcMinorID( IntS specIndex, IntS &oIndex, IntS &vIndex )
{
    IntS MinorID = 1000000000 + 1000000000*specIndex + oIndex + 1000000*vIndex ;
    return( MinorID );
}


IntS BBAwgGetAcMinorID( IntS specIndex, IntS &fIndex, IntS &vIndex )
{
    IntS MinorID = 2000000000 + 1000000000*specIndex + fIndex + 1000000*vIndex ;
    return( MinorID );
}


FloatS3D BBAwgMeasureActualAwgAcVoltages( FloatS1D& freqsS1D, FloatS1D& voltagesS1D, FloatS1D& offsetsS1D )
{
    IntS numFreqs = freqsS1D.GetSize();
    IntS numVoltages = voltagesS1D.GetSize();
    IntS numOffsets = offsetsS1D.GetSize();

    FloatS3D rtnActualVoltagesS3D( numFreqs, numVoltages, numOffsets, 0.0);

    // Connect RFGen to Power Sensor on loadboard
    RF.ConnectAutoCalLoadBoard("Slot216_RF_1", RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR); //rf pin is only used to specify RFNH driver. Pin number is irrelevant as long as it is a valid RFNH pin
    TIME.Wait(AlbConnectTime);

    // loop frequencies
    for(IntS fIndex=0; fIndex<numFreqs; ++fIndex)
    {
        // loop voltages
        for( IntS vIndex=0; vIndex<numVoltages; ++vIndex)
        {
            // loop offsets
            for( IntS oIndex=0; oIndex<numOffsets; ++oIndex)
            {
                // set RFGen to frequency, voltage and offset

                if( SYS.TesterSimulated() )
                {
                    rtnActualVoltagesS3D[fIndex][vIndex][oIndex] = voltagesS1D[vIndex];
                }
                else
                {
                    // measure actual RFGen with power sensor    **TODO**
                    FloatS measDigVoltage = 0.0; // TODO measure with Power Sensor

                    rtnActualVoltagesS3D[fIndex][vIndex][oIndex] = measDigVoltage;
                }
            } // for( IntS oIndex
        } // for( IntS vIndex
    } // for(IntS fIndex

    return( rtnActualVoltagesS3D);
}


