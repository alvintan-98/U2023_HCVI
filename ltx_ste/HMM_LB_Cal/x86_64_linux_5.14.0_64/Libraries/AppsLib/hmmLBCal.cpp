/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/




#include "hmmLBCal.h"

using namespace std;

using namespace std;
 

TMResultM Calibrate_HMMLB(FloatS startFreq,FloatS stopFreq,FloatS freqStep, StringS boardSer )
{

TMResultM TestResult = TM_PASS;



FloatS srcLevel = 0.0;
FloatS  powerMeterVal;

const char* HMM_ports[9] =	{
									"M1", 
									"M2",
  								"M3",
									"M4",
									"M5",
                "M6",
  								"M7",
									"M8",           
									""};


const char* RF_ports[9] =	{
									"Slot228_RF_1", 
									"Slot229_RF_2",
  								    "Slot228_RF_3",
									"Slot229_RF_4",
									"Slot228_RF_5",
                                    "Slot229_RF_6",
  								    "Slot228_RF_7",
									"Slot229_RF_8",           
									""};
                                    
 const char* RF_S2P[9] =	{
									"RF_1",
  								"RF_2",
									"RF_3",
									"RF_4",
                "RF_5",
  								"RF_6",
									"RF_7", 
                "RF_8",                    
									""};                                   

StringS1D   HMMPorts(HMM_ports);
StringS1D   RFPorts(RF_ports);
StringS1D   RFS2P(RF_S2P);

StringS pathName = "/tmp";

StringS dLogString;    
IntS dlogID;    

        
        NhPowerMeter meter;
        
        if(!SYS.TesterSimulated()){
        
        int pmStatus =  meter.OpenPowerMeter();        
        
        RF.CloseAutoCalLoadBoard();
        TIME.Wait(1);
        RF.OpenAutoCalLoadBoard(); 
        TIME.Wait(1);
        RF.SetAutoCalLoadBoardExternalSource(0.0, startFreq);
        TIME.Wait(10);
        }
        
      for( IntS loop = 0; loop <=7; loop += 1){
        FloatS lastPowerReading = 0;
        
        IO.Print(IO.Stdout,"\n Connect Power Sensor to M%d --> Terminate all other ports with 50 ohm term \n", loop+9);
        GeneratorCalObject =  new RFUserCal(RFPorts[loop],1);
        GeneratorCalObject->turnOff();
       
        TIME.Wait(0.1);
        std::string message;
        IntS Result = PromptUserForOk(message);
        if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
        TestResult= TM_NOTEST;
        return TestResult;}
      
        // Do a dummy measurement to figure out the source level level
        RF.SetAutoCalLoadBoardExternalSource(srcLevel, startFreq); 
        TIME.Wait(0.5);
        powerMeterVal = meter.MeasurePowerDbm(startFreq, lastPowerReading);

        //Frequency Loop
        for (FloatS srcFrequency = startFreq; srcFrequency <=stopFreq; srcFrequency = srcFrequency + freqStep)
        {
                 RF.SetAutoCalLoadBoardExternalSource(srcLevel, srcFrequency); 
                 TIME.Wait(0.5);
                 if(!SYS.TesterSimulated()){
                 powerMeterVal = meter.MeasurePowerDbm(srcFrequency, lastPowerReading); }
                 else{
                 powerMeterVal = -40.0;}
                 
                 FloatS calValue = MATH.Pow(10.0, (powerMeterVal - srcLevel)/20.0); 
              
                lastPowerReading  = powerMeterVal;
                
                dlogID = 1000000000 + floor(srcFrequency/1e6);          
                dLogString = "HMM Generator Cal. Frequency: " + CONV.FloatToString( srcFrequency);
                TestResult = DLOG.Value 	(RFPorts[loop],powerMeterVal - srcLevel,-60.0,-30.0,"dB",dLogString,UTL_VOID,UTL_VOID,dlogID,ER_PASS,true );
                //TestResult = DLOG.Value 	("Slot228_RF_1",powerMeterVal - srcLevel,-60.0,-30.0,"dB",dLogString,UTL_VOID,UTL_VOID,dlogID,ER_PASS,true );

                GeneratorCalObject->SetRIPair(SITE_1, 0, srcFrequency, RF_S21, calValue, 0.0);
              
       } //Frequency Loop
       
       
      if(!SYS.TesterSimulated()){
        RF.CloseAutoCalLoadBoard(); }
        cout<< "Saving Generator Calfile"  <<endl;  
        pathName = "/tmp";
        //StringS pathName = CUSTOMER_DIR/calfiles
        GeneratorCalObject->Write(pathName, RF_RI);
        delete GeneratorCalObject;
}

        for(IntS i = 0 ; i<=8; ++i){
            StringS HmmCalStr = "HMM_"+boardSer+"_"+HMMPorts[i];
            StringS RF_Str = RFS2P[i];
       
            StringS Hmmcal = "/tmp/"+HmmCalStr+".s2p";
            StringS RF_S = "/tmp/"+RF_Str+".s2p";
               
            rename(RF_S , Hmmcal);
            
            TIME.Wait(0.1);
      
                }
    
    
       // delete GeneratorCalObject;
    
	return TestResult;

}






TMResultM Verify_HMMLB(IntS port,FloatS startFreq,FloatS stopFreq,FloatS freqStep)
{
       TMResultM TestResult = TM_PASS;
FloatS srcLevel = 0.0; //0.0;
FloatS  powerMeterVal;
PinM LBPin;
StringS dLogString;    
IntS dlogID;    

        NhPowerMeter meter;
        int pmStatus =  meter.OpenPowerMeter();        
        
        RF.CloseAutoCalLoadBoard();
        TIME.Wait(1);
        RF.OpenAutoCalLoadBoard(); 
        TIME.Wait(1);
        RF.SetAutoCalLoadBoardExternalSource(0.0, 10e9);
        TIME.Wait(10);

        switch (port) 
        {
        case 1:
           LBPin = "Slot228_RF_1";
           break;
        case 2:
           LBPin = "Slot229_RF_10";
           break;

        case 3:
           LBPin = "Slot228_RF_11";
           break;
        case 4:
           LBPin = "Slot229_RF_12";
           break;

        case 5:
           LBPin = "Slot228_RF_13";
           break;
        case 6:
           LBPin = "Slot229_RF_14";
           break;

        case 7:
           LBPin = "Slot228_RF_15";
           break;
        case 8:
           LBPin = "Slot229_RF_16";
           break;
        default:
           LBPin = "Slot228_RF_9";
           break;

        }


         FloatM1D HMMCalFactors;
         FloatM1D calFactorArray;
         FloatS lbCalFactor;
         FloatS verifyValue;
cout<<"Verify Level: " << srcLevel <<"dB"<<endl;

        // Dummy measurement, otherwise the first one is off
        meter.MeasurePowerDbm(startFreq, -40);   
        
        //Frequency Loop
        for (FloatS srcFrequency = startFreq; srcFrequency <=stopFreq; srcFrequency = srcFrequency + freqStep)
        {
           RF.ReadAutoCalLoadBoardFactors(LBPin, RF_AUTOCAL_EXTERNAL_SOURCE, srcFrequency, HMMCalFactors, UTL_VOID);
           
       //    cout<<"LB Real Imag "<< HMMCalFactors[0]   << " " << HMMCalFactors[1] << " " << HMMCalFactors[2]   << " " << HMMCalFactors[3] <<" " <<HMMCalFactors[4]   << " " << HMMCalFactors[5] <<" " <<HMMCalFactors[6]   << " " << HMMCalFactors[7] <<endl; 

           if (HMMCalFactors[SITE_1][2] == 0) HMMCalFactors[SITE_1][2] = 1e-10;
           if (HMMCalFactors[SITE_1][3] == 0) HMMCalFactors[SITE_1][3] = 1e-10;
           lbCalFactor =   10 * MATH.Log(HMMCalFactors[SITE_1][2] * HMMCalFactors[SITE_1][2] +  HMMCalFactors[SITE_1][3] * HMMCalFactors[SITE_1][3]);

         //  cout <<" LB and Generator CalFactor " << lbCalFactor <<endl; 

           RF.SetAutoCalLoadBoardExternalSource(srcLevel, srcFrequency); 
           TIME.Wait(0.5);
           powerMeterVal = meter.MeasurePowerDbm(srcFrequency, lbCalFactor + srcLevel);                          
      //           cout <<"Measured Value " << powerMeterVal <<endl; 

        verifyValue = powerMeterVal - lbCalFactor - srcLevel;
       dlogID = 1000000000 + floor(srcFrequency/1e6); 
       dLogString = "HMM LB Verify. Frequency: " + CONV.FloatToString( srcFrequency);
       TestResult = DLOG.Value 	(LBPin,verifyValue,-1.0,+1.0,"dB",dLogString,UTL_VOID,UTL_VOID,dlogID,ER_PASS,true );
       
       } //Frequency Loop

        RF.CloseAutoCalLoadBoard();    
	return TestResult;

}





TMResultM N1916_Verify(FloatS startFreq,FloatS stopFreq,FloatS freqStep)

{



TMResultM  TestResult;

FloatS srcLevel = 0.0;
FloatS  powerMeterVal;
PinM LBPin;


StringS dLogString;    
IntS dlogID;    
UnsignedS N1914Channel = 1;
         FloatM1D LBSimData,HMMCalFactors;
         FloatM1D calFactorArray;
         FloatS lbCalFactor;
         FloatS verifyValue;

        //Setup the N1914 power meter
        Initalise_N1914();
        CheckStatus_N1914();
        ClearErrors_N1914();
        RF.CloseAutoCalLoadBoard();
        TIME.Wait(1);
        RF.OpenAutoCalLoadBoard(); 
        TIME.Wait(1);
        RF.SetAutoCalLoadBoardExternalSource(0.0, 10e9);
        TIME.Wait(10);



        //Frequency Loop
        for (FloatS srcFrequency = startFreq; srcFrequency <=stopFreq; srcFrequency = srcFrequency + freqStep)
        {

                 RF.SetAutoCalLoadBoardExternalSource(srcLevel, srcFrequency); 
                 TIME.Wait(3);
 
 
  LBPin = "RF32_9";
            RF.ReadAutoCalLoadBoardFactors(LBPin, RF_AUTOCAL_EXTERNAL_SOURCE, srcFrequency, HMMCalFactors, LBSimData);
           
       //    cout<<"LB Real Imag "<< HMMCalFactors[0]   << " " << HMMCalFactors[1] << " " << HMMCalFactors[2]   << " " << HMMCalFactors[3] <<" " <<HMMCalFactors[4]   << " " << HMMCalFactors[5] <<" " <<HMMCalFactors[6]   << " " << HMMCalFactors[7] <<endl; 
           

           if (HMMCalFactors[SITE_1][2] == 0) HMMCalFactors[SITE_1][2] = 1e-10;
           if (HMMCalFactors[SITE_1][3] == 0) HMMCalFactors[SITE_1][3] = 1e-10;
           lbCalFactor =   10 * MATH.Log(HMMCalFactors[SITE_1][2] * HMMCalFactors[SITE_1][2] +  HMMCalFactors[SITE_1][3] * HMMCalFactors[SITE_1][3]);

           //cout <<" LB and Generator CalFactor " << lbCalFactor <<endl; 
 
 
 
 
 
 
 
 
 
                StringS powerMeterValString = ReadPower_N1914(N1914Channel);
                //Convert String To FloatS
                powerMeterVal = powerMeterValString;
                //cout<<srcFrequency << " , " << powerMeterVal<<endl;
                
                
                
                
                 
                 verifyValue = powerMeterVal - lbCalFactor - srcLevel;

       dlogID = 1000000000 + floor(srcFrequency/1e6); 
       dLogString = "HMM LB Verify. Frequency: " + CONV.FloatToString( srcFrequency);
       TestResult = DLOG.Value 	(LBPin,verifyValue,-1.0,+1.0,"dB",dLogString,UTL_VOID,UTL_VOID,dlogID,ER_PASS,true );

       
                
                
                
                
                
                
                
                
                
                
                
                
                
                
 
        }


return TestResult;
}




TMResultM Check_HMM_LBGen(FloatS startFreq,FloatS stopFreq,FloatS freqStep)
{

TMResultM TestResult = TM_PASS;

GeneratorCalObject =  new RFUserCal("Slot228_RF_1",1);
GeneratorCalObject->turnOff();

FloatS srcLevel = 0.0;
FloatS  powerMeterVal;


StringS dLogString;    
IntS dlogID;    

        NhPowerMeter meter;
        int pmStatus =  meter.OpenPowerMeter();        
        
        RF.CloseAutoCalLoadBoard();
        TIME.Wait(1);
        RF.OpenAutoCalLoadBoard(); 
        TIME.Wait(1);
        RF.SetAutoCalLoadBoardExternalSource(0.0, 10e9);
        TIME.Wait(10);


        FloatS lastPowerReading = -40;
        FloatS startLevel = 10;
        FloatS stopLevel = -20;
        FloatS srcStep = 1;
        

        for (srcLevel = startLevel; srcLevel >= stopLevel; srcLevel = srcLevel - srcStep)
        {
        cout<<endl<<"Source Level "<< srcLevel << endl;
                //Frequency Loop
                for (FloatS srcFrequency = startFreq; srcFrequency <=stopFreq; srcFrequency = srcFrequency + freqStep)
                {
                         RF.SetAutoCalLoadBoardExternalSource(srcLevel, srcFrequency); 
                         TIME.Wait(3);
                         powerMeterVal = meter.MeasurePowerDbm(srcFrequency, srcLevel);                          
                         cout<<srcFrequency <<" , "<< powerMeterVal <<endl;        
                      
               } //Frequency Loop
        }//levelLoop
        RF.CloseAutoCalLoadBoard(); 

	return TestResult;

}




TMResultM Check_HMM_LBGenLinearity(FloatS startFreq,FloatS stopFreq,FloatS freqStep)
{

TMResultM TestResult = TM_PASS;


FloatS srcLevel = 0.0;
FloatS  powerMeterVal;


StringS dLogString;    
IntS dlogID;    

        NhPowerMeter meter;
        int pmStatus =  meter.OpenPowerMeter();        
        
        RF.CloseAutoCalLoadBoard();
        TIME.Wait(1);
        RF.OpenAutoCalLoadBoard(); 
        TIME.Wait(1);
        RF.SetAutoCalLoadBoardExternalSource(0.0, 10e9);
        TIME.Wait(1);


        FloatS lastPowerReading = -40;
        FloatS startLevel = 10;
        FloatS stopLevel = -20;
        FloatS srcStep = 1;
        

        cout<<endl<<"Source Level "<< srcLevel << endl;
                //Frequency Loop
        for (FloatS srcFrequency = startFreq; srcFrequency <=stopFreq; srcFrequency = srcFrequency + freqStep)
        {
                 RF.SetAutoCalLoadBoardExternalSource(srcLevel, srcFrequency); 
                
                 if (srcFrequency == startFreq)
                    TIME.Wait(3);
                
                 cout<<endl <<"Frequency "<<srcFrequency <<endl;   
                 for(int n =0; n < 100; n++)
                 {
                        powerMeterVal = meter.MeasurePowerDbm(srcFrequency, srcLevel);                          
                        cout<< powerMeterVal <<endl;        
                 }
       } //Frequency Loop

        RF.CloseAutoCalLoadBoard(); 

	return TestResult;

}


























void MakeUnityGeneratorCalFile()
{






        //Frequency Loop
        for (FloatS srcFrequency = 50e6; srcFrequency <=18e9; srcFrequency = srcFrequency + 5e6)
        {

                GeneratorCalObject->SetRIPair(SITE_1, 0, srcFrequency, RF_S21, 1, 0.0);
              
       } //Frequency Loop

        cout<< "Saving Generator Calfile"  <<endl;  
        StringS pathName = "/tmp/";
        GeneratorCalObject->Write(pathName, RF_RI);

    
        delete GeneratorCalObject;


}





void ReadTemp()
{


   for (int n = 0; n < 2000;++n)  
   {
           cout<<     RFDIAG.ReadPortMonitor(1, 1, RF_PORT_TEMP_1)<<" , ";
           cout<<     RFDIAG.ReadPortMonitor(1, 2, RF_PORT_TEMP_1)<<" , ";
           cout<<     RFDIAG.ReadPortMonitor(1, 3, RF_PORT_TEMP_1)<<" , ";
           cout<<     RFDIAG.ReadPortMonitor(1, 4, RF_PORT_TEMP_1)<<" , ";
           cout<<     RFDIAG.ReadPortMonitor(2, 1, RF_PORT_TEMP_1)<<" , ";
           cout<<     RFDIAG.ReadPortMonitor(2, 2, RF_PORT_TEMP_1)<<" , ";
           cout<<     RFDIAG.ReadPortMonitor(2, 3, RF_PORT_TEMP_1)<<" , ";
           cout<<     RFDIAG.ReadPortMonitor(2, 4, RF_PORT_TEMP_1)<<endl;
           TIME.Wait(60);
   }       


}




void GetLoTable()
{

FloatS powerMeterVal;
   PinML pinHmmMeasure;
   FloatS sampleFrequency = 4.096e6;
   IntS numSamples = 4096;
   IntS measureAverages = 16;
   FloatM measureVal, simMeasureValue;
   FloatS LOOffset = 1.101e6;
   FloatS1D GenParam(2);















        RF.CloseAutoCalLoadBoard();
        TIME.Wait(1);
        RF.OpenAutoCalLoadBoard(); 
        TIME.Wait(1);
        RF.SetAutoCalLoadBoardExternalSource(0.0, 10e9);
        TIME.Wait(1);

        NhPowerMeter meter;
        int pmStatus =  meter.OpenPowerMeter();        



pinHmmMeasure = "RF32_9";


      RF.DefineSetup("HMMLOGen", pinHmmMeasure, RF_MEASURE_EXTENDED);  
      RF.ResolveSetup("HMMLOGen");
      RF.SelectSetup("HMMLOGen");



      RF.SetDigitizer(pinHmmMeasure, sampleFrequency, numSamples, measureAverages, RF_AVERAGE_UTP);
      RF.Prepare();

      FloatS testLevel = 0;


        //Frequency Loop
        for (FloatS srcFrequency = 8e9; srcFrequency <=18e9; srcFrequency = srcFrequency + 100e6)
        {




                for (FloatS srcLevel = 0; srcLevel <= 20; srcLevel = srcLevel + 1)
                {
                
                
                         RF.SetMeasureUser(pinHmmMeasure,  RF_REFLECTED,  0.0, srcFrequency/3, LOOffset, RF_FILTER_BAND_PASS, 1e6, 0, RF_PERFORMANCE_HIGH_SNR, RF_SYNC_MODE_SYNCHRONOUS, 3);
                         RFDIAG.SetHmmRcvIF(3, 1, 0, RF_HMM_IF_FILTER_50MHz);
                
                
                        GenParam[0] = (srcFrequency - LOOffset)/2;
                        GenParam[1] = srcLevel;
                      //  cout<< "Send Generator: Frequency " <<  GenParam[0]  <<  " and Level    " << GenParam[1]  << endl;
                        RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_FREQUENCY_AND_LEVEL, GenParam);
                      //  cout <<"Generator Response " <<RFDIAG.ReadGeneratorResponse(RF_GENERATOR_5)<< endl;;
                        


                       // cout <<"Generator Min Level " <<RFDIAG.GetGeneratorMinLevel(RF_GENERATOR_5)<< endl;
        
        
        
        
        
                        RF.SetAutoCalLoadBoardExternalSource(testLevel, srcFrequency); 
                        TIME.Wait(0.5);
                        powerMeterVal = meter.MeasurePowerDbm(srcFrequency/2, srcLevel);       
                        RF.StartMeasure(pinHmmMeasure);
                        
                        PinM pinHmmMeasure1 ="RF32_9";
                        
                        RF.ReadPower(pinHmmMeasure1, measureVal, simMeasureValue);
                
                        cout<< srcFrequency <<" , " <<srcLevel << " , " << powerMeterVal << " , " << measureVal <<endl;
                    //   cout<< srcFrequency <<" , " <<srcLevel << " , " << measureVal <<endl;

                
                
                
                }       
                
                cout<<endl;
                
                
                
              
       } //Frequency Loop



        RF.SetAutoCalLoadBoardExternalSource(0.0, 10e9);












}



void getLOinputValues()
{
 FloatS1D GenParam(2);
  // LO genarator levels in dB in steps of 100MHz for HMM measures. LO freq is doubled by HMM so these go from 4GHz to 9GHz
  const double hmm_levels[101] = {
                                               20	,20	,20	,20	,16	,14	,12	,12	,12	,10,    //8Ghz - 8.9Ghz
                                               12	,12	,12	,12	,12	,14	,14	,12	,12	,12,    //9Ghz
                                               12	,14	,10	,10	,10	,10	,10	,10	,4	,6,    //10GHZ
                                               6	,8	,8	,8	,8	,8	,8	,14	,14	,14,    //11Ghz
                                               10	,10	,10	,10	,10	,10	,12	,13	,14	,15,   //12Ghz         
                                               16	,16	,16	,16	,16	,16	,16	,16	,17	,18,   //13Ghz     
                                               16	,16	,16	,16	,16	,18	,18	,18	,18	,18,   //14Ghz    
                                               18	,18	,18	,16	,18	,18	,18	,18	,18	,18,   //15Ghz    
                                               18	,18	,18	,18	,18	,18	,18	,18	,18	,16,   //16Ghz
                                               16	,16	,16	,16	,16	,18	,18	,17	,18	,18,   //17Ghz
                                      	         19};   




        NhPowerMeter meter;
        int pmStatus =  meter.OpenPowerMeter();   



        RF.CloseAutoCalLoadBoard();
        TIME.Wait(1);
        RF.OpenAutoCalLoadBoard(); 
        TIME.Wait(1);
        RF.SetAutoCalLoadBoardExternalSource(0.0, 10e9);
        TIME.Wait(1);









int index = 0;
for (FloatS frequency = 8e9; frequency <=18.1e9; frequency = frequency+100e6)
{
                GenParam[0] = (frequency)/2;
                GenParam[1] = hmm_levels[index];
                RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_FREQUENCY_AND_LEVEL, GenParam);
                TIME.Wait(0.10);
                FloatS powerMeterVal = meter.MeasurePowerDbm(frequency/2, 0); 
                cout<<"Setting Level:"<< GenParam[1]  << ". Freq: " << frequency   <<". Level: "<< powerMeterVal <<endl;

        index++;
}






}

//******************Adding User input Prompts******************
IntS PromptUserForOk(std::string message)
{

    int returnval = 0;

    StringS stringval;
    IO.Print(IO.Stdout, "\n");
    IO.Print(IO.Stdout, "***********************************\n");
    IO.Print(IO.Stdout, StringS(message.c_str()));
    IO.Print(IO.Stdout, "***********************************\n");
    while(!(stringval=="ok" || stringval == "OK" || stringval == "q" || stringval == "Q"))
    {
        IO.Print(IO.Stdout, "Type \"OK\"  and hit ENTER to continue or \"Q\" to Quit\n");
        IO.Print(IO.Stdout, "");
        returnval = IO.Scan(IO.Stdin, "%s", stringval);
        if(stringval == "q" || stringval == "Q"){
        returnval = 0;}
     
        
    }
     
    return(returnval);
    
    
    
}


BoolS ContinueMessagePrompt(StringS OperatorString, BoolS NoNeedToPromptUser, BoolS& PreviousQuit)
{
	StringS 	MyReturnString;
	BoolS 		ContinueStatus = true;

	if(PreviousQuit)    /// NO NEED to Ask again if already quit
	{
		ContinueStatus = false;
		return ContinueStatus;
	}

	if (NoNeedToPromptUser)
	{
		ContinueStatus = true;
		return ContinueStatus;
	}

	IO.Flush(IO.Stdout);
	IO.Flush(IO.Stdin);

	DLOG.Text("\n");
	DLOG.Text(OperatorString);

	IO.Flush(IO.Stdout);
	
	IO.Scan(IO.Stdin, "%s",MyReturnString);
	
	if(MyReturnString == "q" || MyReturnString == "Q")
	{
		IO.Print(IO.Stdout, "Program Quit by Operator");
		ContinueStatus = false;
		PreviousQuit = true;
	}

	IO.Flush(IO.Stdout);
	IO.Flush(IO.Stdin);
	
	return ContinueStatus;
}


UnsignedS GetUserInputPowerdown(StringS OperatorString)
// Returns 0 when Continue with Power On
// Returns 1 when Power Off & Quit
// Returns 2 when Quit & Leave Power On
{
	StringS 	MyReturnString;
	UnsignedS	ContinueStatus = 0;
        
	IO.Flush(IO.Stdout);
	IO.Flush(IO.Stdin);

	cout << endl << OperatorString << endl;
	
	IO.Scan(IO.Stdin, "%s",MyReturnString);
	
	if(MyReturnString == "q" || MyReturnString == "Q")
	{
		cout<<"Program Quit by Operator";
		ContinueStatus = 1;
	}
	
	if(MyReturnString == "c" || MyReturnString == "C")
	{
		ContinueStatus = 2;
	}
   	IO.Flush(IO.Stdout);
	IO.Flush(IO.Stdin);

	return ContinueStatus;
}


//TMResultS ContinueTests_or_PowerDown()
TMResultS ContinueTests()
{
	TMResultS Test_Result = TM_FAIL;

	StringS CommandString = "Hit Enter to Continue with ModTest Program \n or,\nHit 'Q' To Exit";
	TMResultS           tst_rslt        = TM_FAIL;

	UnsignedS PowerDownUserInput = GetUserInputPowerdown(CommandString);
	if (!PowerDownUserInput)
	{
		tst_rslt = TM_PASS;
		cout << endl;
		cout << "Continuing with DUT Power ON", cout << endl;
		cout << endl;
	}
	if(PowerDownUserInput == 1)
	{
		tst_rslt = TM_FAIL;
		
	}
	if(PowerDownUserInput == 2)
	{
		tst_rslt = TM_FAIL;
//		cout << endl;
//		cout << "Return Fail & Leaving Power On", cout << endl;
//		cout << endl;
	}
                        
	TIME.Wait(100msec);  
	return tst_rslt;              
}




