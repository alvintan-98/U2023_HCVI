//Cal File functions

#include "../../KestrelLibs/kestrel_IO.h"

using namespace std;

StringS  RFSysType = "NO RF SYSTEM FOUND";
enum 	rf_sys_type {RF16_TYPE, RF32_TYPE};
EnumS< rf_sys_type > 	RF_SYS_TYPE;


//*******************************************************
//**** BEGIN    Get current time and system info     ****
//*******************************************************
TMResultM SysInfo()
{
	UnsignedS Month, Day, Year, Hour, Minute, Second; 

	if(SYS.InventoryUnitPresent("rf16"))
	{
		RF_SYS_TYPE = RF16_TYPE;
		RFSysType = "RF16_";
	}

    if(SYS.InventoryUnitPresent("rf32"))
	{
		RF_SYS_TYPE = RF32_TYPE;
		RFSysType = "RF32_";
	}

	if(1)
	{
		StringS TesterName = SYS.GetTesterName();
		StringS TesterType = SYS.GetTestHeadType();
		StringS TesterOS = SYS.GetTesterOS();
		DLOG.Text("");
		DLOG.Text("Tester Info:");
		DLOG.Text("        TesterName = " + TesterName);
		DLOG.Text("        TesterType = " + TesterType);
		DLOG.Text("          TesterOS = " + TesterOS);
		DLOG.Text("   DUTBoardPowered = " + SYS.DUTBoardPowered());
		DLOG.Text("   DUTBoardPresent = " + SYS.DUTBoardPresent());
		DLOG.Text("GetProgramFileName = " + SYS.GetProgramFileName());
		DLOG.Text("    GetProgramPath = " + SYS.GetProgramPath());
		DLOG.Text("   TesterSimulated = " + SYS.TesterSimulated());
		DLOG.Text("");
		DLOG.Text("      RF16 Present = " + SYS.InventoryUnitPresent("rf16"));
		DLOG.Text("      RF32 Present = " + SYS.InventoryUnitPresent("rf32"));
		DLOG.Text("   RF System Found = " + RFSysType);
		DLOG.Text("       RF_SYS_TYPE = " + RF_SYS_TYPE.GetText());
		DLOG.Text("");

        TIME.GetDate(Month, Day, Year);
        TIME.GetTime(Hour, Minute, Second);
        
        DLOG.Text("DATE [YYYY/MM/DD] = " + Year.GetText() + "/" + Month.GetText() + "/" + Day.GetText());
        DLOG.Text("  TIME (HH:MM:SS) = " + Hour.GetText() + ":" + Minute.GetText() + ":" + Second.GetText());
        //DLOG.Text(" ELAPSED_TIME [s] = " + CumulativeSeconds.GetText());
        DLOG.Value(Hour, 0, 24, "", "TIME Hour");
        DLOG.Value(Minute, 0, 60, "", "TIME Minute");
        DLOG.Value(Second, 0, 60, "", "TIME Second");
        DLOG.Text("");
	}

    TMResultM TestResult = TM_PASS;

    return TestResult; 
}
        
//*******************************************************
//**** END      Get current time and system info     ****
//*******************************************************




void    KestrelInit()
{

}
   
   
   

TMResultM KestrelGetDutBoardInfo()
{
TMResultM   TestResult     = TM_PASS;

//Check DUT Power is Present. TODO is this present when power is off 
   if (!SYS.DUTBoardPresent ())
   {
      cout<<"DUT Board is not Present"<<endl;
      TestResult     |= TM_FAIL;
   }
   else
   {
      cout<<"DUT Board is Present"<<endl;
      TestResult     |= TM_PASS;
   }

//Check DUT Power is on 
   if (!SYS.DUTBoardPowered ())
   {
      cout<<"DUT Board Power is Off"<<endl;
      TestResult     |= TM_FAIL;
   }
   else
   {
      cout<<"DUT Board Power is On"<<endl;
      TestResult     |= TM_PASS;
   }


   //Check DUT EEProm
   if (TestResult == TM_PASS)
   {
      BoardInfoStruct DUTInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
      cout<<endl <<"DUT Board PartNumber: "<<DUTInfo.Prefix <<"-"<<DUTInfo.PartNumber <<endl;
      cout<< "DUT Board Variation: "<< DUTInfo.Variation <<endl;
      cout<< "DUT Board Revision: "<< DUTInfo.Revision <<endl;
      cout<< "DUT Board SerialNumber: "<< DUTInfo.SerialNumber <<endl;
   }




   return TestResult;
}



bool KestrelCheckCalfilesExist()
{
int pinIndex=0;
      BoardInfoStruct KestreLInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
      BoardInfoStruct DUTInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1);
      PinML EBandTestPins ="EBandSrc + EBandMeasure";
      PinML QBandTestPins = "QBandSrc + QBandMeasure";



        if   ( KestreLInfo.SerialNumber == "") 
        {
                cout<<"ERROR: No Serial number for Kestrel LB"<<endl;
                return (false);

        }
          cout<<"Serial number for Kestrel LB: "<< KestreLInfo.SerialNumber <<endl;
        
        
        if   ( DUTInfo.SerialNumber == "") 
        {
                cout<<"ERROR: No Serial number for Kestrel DUT Board"<<endl;
                DUTInfo.SerialNumber = "No_dut";
                
                //return (false);
        }
       if (debugPrint) cout<<"Serial number for DUT LB: "<< DUTInfo.SerialNumber <<endl;
         
      StringS fileName =  KestreLInfo.SerialNumber + "_" + DUTInfo.SerialNumber;


      StringS fullpath = calfilePath + fileName;

      if (debugPrint) cout<<"Opening Calfile directory: "<<  fullpath <<endl;;

      StringS Path;
      DIR *dir = opendir (fullpath);
      
      if ( dir == NULL )
      {
               cout<<"ERROR: Failed to open Calfile directory: "<<  fullpath <<  " directory does not exist"<<endl;
               cout<<"Creating Directory "<<fullpath <<endl;
               StringS fullString = "mkdir " + fullpath;
               SYS.Command(fullString);
               
               //Create the EBand Directories

               Path  =  "EBandCalFiles";
               fullString = "mkdir " + fullpath + "/" + "EBandCalFiles";
               SYS.Command(fullString);


               //Create QBand Directory
               Path  =  "QBandCalFiles";
               fullString = "mkdir " + fullpath + "/" + Path;
               SYS.Command(fullString);
      }
      TIME.Wait(5);
      StringS fullString;
             //Check if the EBand Directories were created
      Path  =  "EBandDutCalFiles";  
      fullString = fullpath + "/" + Path;
      DIR *dir1 = opendir (fullString);

      if ( dir1 == NULL )
      {
         cout<<"ERROR: Failed to open Calfile directory: "<<  fullString <<  " after creation: Exiting..."<<endl;
         return (false);
      }

      Path  =  "QBandDutCalFiles";
      fullString = fullpath + "/" + Path;
      DIR *dir2 = opendir (fullString);
      if ( dir2 == NULL )
      {
         cout<<"ERROR: Failed to open Calfile directory: "<<  fullString <<  " after creation: Exiting..."<<endl;
         return (false);
      }

      PinML EPins ="EBandSrc + EBandMeasure";
      PinML QPins = "QBandSrc + QBandMeasure";
      KestrelOpenCalfiles(EPins, QPins);

     FloatS1D module_RI;
     FloatS1D cable_RI;
      
     
      int numFreqs = frequencyList.GetSize();
      
      
      
      for (int pinIndex = 0;pinIndex < 1;pinIndex++) 
      {
         cout<< endl << " Index "<< pinIndex << endl;
         for (int freqIndex = 0; freqIndex < numFreqs;freqIndex++)
         {  //only process the frequencies sutiable for the EBand range    
            if (( frequencyList[freqIndex] < 76e9) ||  ( frequencyList[freqIndex] > 81e9))
                continue;    
                newEBandCalObject->SelectMuxLine(1);
             cout<<   newEBandCalObject ->GetRIPair (SITE_1,0, frequencyList[freqIndex], RF_S21)<< endl;

         }
      }

  
      combinedCalFile =  new RFUserCal(EBandTestPins,4);  
      for (int moduleIndex = 0;moduleIndex < 4;moduleIndex++) 
      {

         for (int freqIndex = 0; freqIndex < numFreqs;freqIndex++)
         {
            //only process the frequencies sutiable for the EBand range    
            if (( frequencyList[freqIndex] < 76e9) ||  ( frequencyList[freqIndex] > 81e9))
                continue; 
         
            for (pinIndex=0;pinIndex<2;pinIndex++)
            {  
               newEBandCalObject->SelectMuxLine(moduleIndex+1);
               module_RI = newEBandCalObject-> GetRIPair (SITE_1, pinIndex, frequencyList[freqIndex], RF_S21);
               cable_RI =  newEBandCalObject -> GetRIPair (SITE_1, pinIndex, frequencyList[freqIndex], RF_S21);
               if (debugPrint) cout <<"ModuleIndex:"  << moduleIndex <<"\tFrequency: "<< frequencyList[freqIndex] << "\tpinIndex: "<<pinIndex<<"\tModule RI: " << module_RI<< "\tCable RI: " << cable_RI<< endl;

               if ((cable_RI[0]==0.0) || ( module_RI[0] ==0.0))
               {
                   cout << "Real/Imaginary value = 0.0. Exiting..."<<endl;
                   return (false);
               }    
            
               FloatS mag = 20*MATH.Log(MATH.Sqrt(MATH.SumOfSquares(module_RI))) + 20*MATH.Log(MATH.Sqrt(MATH.SumOfSquares(cable_RI)));

               mag = MATH.Pow(10,(mag/20));   
               
               if (debugPrint) cout<<"Setting value in Combined calObject. PinIndex: " << pinIndex <<"\tValue: " << mag << "\tFrequency: " << frequencyList[freqIndex] << endl;
               
               combinedCalFile->SetRIPair(SITE_1, pinIndex, frequencyList[freqIndex], RF_S21, mag, 0.0);
            }



         }//for freqIndex
        Path  =  "EBandCalFiles";
        fullString =  fullpath + "/" + Path;
        combinedCalFile->Write(fullString , RF_RI);
        delete combinedCalFile;
      }//For moduleIndex




         //QBand
         combinedCalFile =  new RFUserCal(QBandTestPins);
         combinedCalFile->turnOff(); 
         for (int freqIndex = 0; freqIndex < numFreqs;freqIndex++)
         {
            //only process the frequencies sutiable for the QBand range    
            if (( frequencyList[freqIndex] <  38e9) ||  ( frequencyList[freqIndex] > 41e9))
                continue; 
         
            for (pinIndex=0;pinIndex<2;pinIndex++)
            {                          
               module_RI = QBandCalObject -> GetRIPair (SITE_1, pinIndex, frequencyList[freqIndex], RF_S21);
               cable_RI =  QBandCableCalObject -> GetRIPair (SITE_1, pinIndex, frequencyList[freqIndex], RF_S21);

               if (debugPrint) cout <<"Frequency: "<< frequencyList[freqIndex] << "\tpinIndex: "<<pinIndex<<"\tModule RI: " << module_RI<< "\tCable RI: " << cable_RI<< endl;

               if ((cable_RI[0]==0.0) || ( module_RI[0] ==0.0))
               {
                   cout << "Real/Imaginary value = 0.0. Exiting..."<<endl;
                   return (false);
               }    
            
               FloatS mag = 20*MATH.Log(MATH.Sqrt(MATH.SumOfSquares(module_RI))) + 20*MATH.Log(MATH.Sqrt(MATH.SumOfSquares(cable_RI)));

               mag = MATH.Pow(10,(mag/20));   
               combinedCalFile->SetRIPair(SITE_1, pinIndex, frequencyList[freqIndex], RF_S21, mag, 0.0);
            }



         }//for freqIndex  
 
         //Save the combined Calfile
        Path  =  "QBandMod";
        fullString =  fullpath + "/" + Path;
        combinedCalFile->Write(fullString , RF_RI);
        delete combinedCalFile;
        KestrelCloseCalfiles();


 return (true);
}




void Save_Calfiles(RFUserCal calObject,StringS CalFileDir)
{
    string fileName = "";
    calObject.Write (CalFileDir, RF_RI); // cartesian;
}






FloatS1D KestrelReadFrequencyFile(StringS Filename)
{

StringS svalue;
FloatS1D returnarray(1000); //max 1000 frequencies. change this if more cal frequencies are required
returnarray = -1;
IntS val;
UnsignedS n =0;
IntS file = IO.Open(Filename, "r");
   
   
   if (file !=0)
   {
        cout<<"Loading Frequency File from " << Filename  <<endl;
        do
           {
              val = IO.ReadLine(file, svalue);

              if (val != -1)
              {
                 //cout << "Read String " << svalue <<endl;
                 returnarray[n] = FloatS (svalue);
                 n=n+1;
              }
           }
        while (val != -1);
        returnarray.Resize (n,SV_CONTENT_KEEP);
   
        IO.Close(file);
   
   
        return (returnarray);
   }
   else
   {
        cout<<"Error: Cannot Find Frequency File: "<< Filename << endl; 
        return (UTL_VOID);
   }             
}




//Float Version
TMResultM Kestrel_Dlog(UnsignedS dlogID, PinM Pin,FloatS value,FloatS target, FloatS lowLimit, FloatS hiLimit,StringS units,StringS dlogString)
{
TMResultM result;
     result = DLOG.Value 	(Pin,value,lowLimit,hiLimit,units,dlogString,UTL_VOID,UTL_VOID,dlogID,ER_PASS,true );

return result;
}

//Unsigned Version
TMResultM Kestrel_Dlog(UnsignedS dlogID, PinM Pin,UnsignedS value,UnsignedS target, UnsignedS lowLimit, UnsignedS hiLimit,StringS units,StringS dlogString)
{
        return DLOG.Value 	(Pin,value,lowLimit,hiLimit,units,dlogString,UTL_VOID,UTL_VOID,dlogID,ER_PASS,true );
}




void KestrelSetEBandSource(PinM EBandSrcRFPin, int sourceIndex, FloatS freq, FloatS level, BoolS ApplyModuleFactor,BoolS ApplyDUTFactors,BoolS ApplyCableFactors)
{
   
   FloatS1D module_RI(8);
   FloatS1D cable_RI(8);
   FloatS1D temp_RI(2);
   FloatS1D DUT_RI(8);
   FloatS srcLevelAdj;
   FloatS inputLevel = level;


   //apply the module calfactors if enabled.
   if (ApplyModuleFactor) 
   {
     module_RI = KestrelGetRIPairEBandSource(sourceIndex,freq);
     temp_RI[0] = module_RI[2];
     temp_RI[1] = module_RI[3];
     FloatS mag = MATH.Sqrt(MATH.SumOfSquares(temp_RI));
     level = level - 20*MATH.Log(mag);
   }

   //apply the cable calfactors if enabled.
   if ((ApplyCableFactors)  && (!ApplyDUTFactors))
   {
      cable_RI =  KestrelGetRIPairEBandSourceCable(freq);
      temp_RI[0] = cable_RI[2];
      temp_RI[1] = cable_RI[3];
      FloatS mag = MATH.Sqrt(MATH.SumOfSquares(temp_RI));
      level = level - 20*MATH.Log(mag);
   }
   
   if (ApplyDUTFactors)
   {        
        //apply Source DUT CalFactors here
        DUT_RI =  KestrelGetRIPairEBandSourceDUT (sourceIndex,freq);
        temp_RI[0] = DUT_RI[2];
        temp_RI[1] = DUT_RI[3];
        FloatS mag = MATH.Sqrt(MATH.SumOfSquares(temp_RI));
        level = level - 20*MATH.Log(mag);
   }
   

   //Check Level
   if (( level > 18) || (level < -174))
   {
           cout << "RF Source Value out of range (Value  = "<< level << "Check Source Calfactors. Setting Source to -100dB"<<endl;
           level = -100.0;
   }

   FloatS testFreq = EBandBaseFreq - freq;
   


if( getenv("KESTREL_IO_DUMP") != NULL )
      cout<< "Kestrel. EB Src index: " << sourceIndex    <<".\tSrc SetLevel: " << inputLevel <<".\tSrc SetFreq: " << freq  << ".\tMod CalFact Real: "<< module_RI[2]    <<".\tImag: "<<  module_RI[3] << "\t.Cable CalFact. Real: "<< cable_RI[2] <<".\tImag: "<<cable_RI[3]   << ".\tDut CalFact. Real: "<< DUT_RI[2] << ".\tImag: "<< DUT_RI[3] << ".\tSetting RFLevel: "<<level<<".\tSetting RFFreq: "<< testFreq <<endl;

 
   RF.SetSource(EBandSrcRFPin, level,testFreq , RF_PERFORMANCE_HIGH_LINEARITY); 

 TIME.Wait(0.0);

}



void KestrelSetQBandSource(PinM QBandSrcRFPin,FloatS freq, FloatS level,  BoolS ApplyModuleFactor,BoolS ApplyDUTFactor,BoolS ApplyCableFactor)
{
   
   FloatS1D module_RI(8);
   FloatS1D cable_RI(8);
   FloatS1D temp_RI(2);
   FloatS1D DUT_RI(8);
   FloatS inputLevel = level;





   //apply the module calfactors if enabled.
   if (ApplyModuleFactor)
   {
     module_RI = KestrelGetRIPairQBandSource(freq);
     temp_RI[0] = module_RI[2];
     temp_RI[1] = module_RI[3];
     FloatS mag = MATH.Sqrt(MATH.SumOfSquares(temp_RI));
     level = level - 20*MATH.Log(mag);
   }

   //apply the cable calfactors if enabled.
   if (ApplyCableFactor)
   {
     cable_RI =  KestrelGetRIPairQBandSourceCable(freq);
     temp_RI[0] = cable_RI[2];
     temp_RI[1] = cable_RI[3];
     FloatS mag = MATH.Sqrt(MATH.SumOfSquares(temp_RI));
     level = level - 20*MATH.Log(mag);
      
      
   }

   //apply the cable calfactors if enabled.
  if (ApplyDUTFactor)
   {        
        //apply Source DUT CalFactors here
        DUT_RI =  KestrelGetRIPairQBandSourceDUT (freq);
        temp_RI[0] = DUT_RI[2];
        temp_RI[1] = DUT_RI[3];
        FloatS mag = MATH.Sqrt(MATH.SumOfSquares(temp_RI));
        level = level - 20*MATH.Log(mag);
   }












   //Check Level
   if (( level > 18) || (level < -174))
   {
           cout << "RF Source Value out of range:  = "<< level << "Check Source Calfactors. Setting Source to -100dB"<<endl;
           level = -100.0;
   }


FloatS testFreq = QBandBaseFreq- freq;

if( getenv("KESTREL_IO_DUMP") != NULL )
      cout<< "Kestrel. QB. Set Src Level " << inputLevel <<".\t Set Src Freq: " << freq  << ".\tMod CalFact Real: "<< module_RI[2]    <<".\tImag: "<<  module_RI[3] << "\t.Cable CalFact. Real: "<< cable_RI[2] <<".\tImag: "<<cable_RI[3]   << ".\tDut CalFact. Real: "<< DUT_RI[2] << ".\tImag: "<< DUT_RI[3] << ".\tSetting RFLevel: "<<level<<".\tSetting RFFreq: "<< testFreq <<endl;




   //Set the source
   RF.SetSource(QBandSrcRFPin, level,QBandBaseFreq- freq , RF_PERFORMANCE_HIGH_LINEARITY);






TIME.Wait(0.0);
}//SetQBandSource



FloatS      KestrelMeasureEBand (PinM EBandMsrRFPin, int measureIndex, FloatS freq,   BoolS ApplyModuleFactor, BoolS ApplyDUTFactor,    BoolS ApplyCableFactor)
{

FloatS1D module_RI(8);
FloatS1D cable_RI(8);
FloatM powerMeasurerVal;
FloatM simValue =0.0;
FloatS1D  dataArray;
FloatM1D timeArray;
UnsignedM carrierBin;
FloatM1D freqdomainarray;
FloatM1D simArray;
FloatS1D temp_RI(2);
FloatS1D DUT_RI(8);

 
   //Read Power
   
   BoolM OverRangeFlag;
   RF.ReadDigitizerOverrangeFlag(EBandMsrRFPin, OverRangeFlag);
   if (OverRangeFlag.AnyEqual(true))
   {
       cout << "OVERRANGE " << OverRangeFlag << endl;
   }
   else
   {
	   RF.ReadPower(EBandMsrRFPin, powerMeasurerVal, simValue);
   }

   FloatS rawMeasureLevel = powerMeasurerVal[SITE_1];
   
   if (1)
   {
        RF.ReadFrequencyDomain(EBandMsrRFPin, RF_LOG_DBM,RF_DATA_RAW,freqdomainarray,simArray);
	   if(0)
	   {
	       FloatS RawPwr_Bin1101 = freqdomainarray[SITE_1][1101];
	       StringS RawPwr_Str =  RawPwr_Bin1101.GetText();
	       cout << "Power (RAW) in Bin 1101: " << RawPwr_Str << endl;
	   }
        TIME.Wait(0.0);   // SET BREAKPOINT HERE FOR IF FREQ DOMAIN PLOT
   }
   //apply the module calfactors if enabled.
   if (ApplyModuleFactor)
   {
     module_RI = KestrelGetRIPairEBandMeasure(measureIndex,freq);
     temp_RI[0] = module_RI[2];
     temp_RI[1] = module_RI[3];
     FloatS mag = MATH.Sqrt(MATH.SumOfSquares(temp_RI));
     FloatS mag_dB = 20*MATH.Log(mag);
     powerMeasurerVal[SITE_1] = powerMeasurerVal[SITE_1] - mag_dB;
   }

   //apply the cable calfactors if enabled. 
   if (ApplyCableFactor)
   {
      cable_RI =  KestrelGetRIPairEBandMeasureCable(freq);
      temp_RI[0] = cable_RI[2];
      temp_RI[1] = cable_RI[3];
      FloatS mag = MATH.Sqrt(MATH.SumOfSquares(cable_RI));
      FloatS mag_dB = 20*MATH.Log(mag);
      powerMeasurerVal[SITE_1] = powerMeasurerVal[SITE_1] - mag_dB;
   }
   
   if (ApplyDUTFactor)
   {
     DUT_RI = KestrelGetRIPairEBandMeasureDUT (measureIndex,freq);
     temp_RI[0] = DUT_RI[2];
     temp_RI[1] = DUT_RI[3];
     FloatS mag = MATH.Sqrt(MATH.SumOfSquares(temp_RI));
     FloatS mag_dB = 20*MATH.Log(mag);
     powerMeasurerVal[SITE_1] = powerMeasurerVal[SITE_1] - mag_dB;
   }
   



if( getenv("KESTREL_IO_DUMP") != NULL )
      cout<< "Kestrel. EB Msr index: " << measureIndex    <<".\tMsr Raw Level: " << rawMeasureLevel <<".\tMsr Freq: " << freq  << ".\tMod CalFact Real: "<< module_RI[2]    <<".\tImag: "<<  module_RI[3] << "\t.Cable CalFact. Real: "<< cable_RI[2] <<".\tImag: "<<cable_RI[3]   << ".\tDut CalFact. Real: "<< DUT_RI[2] << ".\tImag: "<< DUT_RI[3] << ".\tCalibrated Msr Lvl: "<<powerMeasurerVal[SITE_1]<<endl;







   return powerMeasurerVal[SITE_1];


}

FloatS      KestrelMeasureQBand (PinM QBandMsrRFPin,  FloatS freq,    BoolS ApplyModuleFactor, BoolS ApplyDUTFactor ,BoolS ApplyCableFactor)
{

FloatS1D module_RI(8);
FloatS1D cable_RI(8);
FloatS1D DUT_RI(8);
FloatS1D temp_RI(2);
FloatS powerMeasurerVal;
FloatM m_powerMeasurerVal;
FloatS simValue =0.0;


   //Read Power
   RF.ReadPower(QBandMsrRFPin, m_powerMeasurerVal, simValue);
   powerMeasurerVal = m_powerMeasurerVal[SITE_1];
   FloatS rawMeasureLevel = powerMeasurerVal;

   //apply the module calfactors if enabled.
   if (ApplyModuleFactor)
   {
     module_RI = KestrelGetRIPairQBandMeasure(freq);
     temp_RI[0] = module_RI[2];
     temp_RI[1] = module_RI[3];
     powerMeasurerVal = powerMeasurerVal - 20*MATH.Log(temp_RI[0]);
   }

   //apply the cable calfactors if enabled.
   if (ApplyCableFactor)
   {
      cable_RI =  KestrelGetRIPairQBandMeasureCable(freq);
      temp_RI[0] = module_RI[2];
      temp_RI[1] = module_RI[3];
      powerMeasurerVal = powerMeasurerVal - 20*MATH.Log(temp_RI[0]);
   }


   if (ApplyDUTFactor)
   {
     DUT_RI = KestrelGetRIPairQBandMeasureDUT (freq);
     temp_RI[0] = DUT_RI[2];
     temp_RI[1] = DUT_RI[3];
     FloatS mag = MATH.Sqrt(MATH.SumOfSquares(temp_RI));
     FloatS mag_dB = 20*MATH.Log(mag);
     powerMeasurerVal = powerMeasurerVal - mag_dB;
   }


if( getenv("KESTREL_IO_DUMP") != NULL )
      cout<< "Kestrel.QB. Msr Raw Level: " << rawMeasureLevel <<".\tMsr Freq: " << freq  << ".\tMod CalFact Real: "<< module_RI[2]    <<".\tImag: "<<  module_RI[3] << "\t.Cable CalFact. Real: "<< cable_RI[2] <<".\tImag: "<<cable_RI[3]   << ".\tDut CalFact. Real: "<< DUT_RI[2] << ".\tImag: "<< DUT_RI[3] << ".\tCalibrated Msr Lvl: "<<powerMeasurerVal<<endl;

   return powerMeasurerVal;

}






void KestrelOpenCalfiles(PinML EBandPins, PinML QBandPins)
{

        //Get the LoadBoard Serial numbers
        BoardInfoStruct KestreLInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
        BoardInfoStruct DUTInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1);
        
        if   ( KestreLInfo.SerialNumber == "") 
        {
                cout<< "ERROR: No Kestrel Serial number Found"<<endl;
                return;
        }
        
        if   ( DUTInfo.SerialNumber == "") 
        {
                cout<< "ERROR: No DUT Serial number Found"<<endl;
                //return;  TODO reenable this when have DUT
        }
        
        
        StringS Kestrel_SN  = KestreLInfo.SerialNumber;      
        StringS pathName;
       

        pathName = calfilePath + Kestrel_SN + "/EBandCalFiles";
       
	   
DIR* dir = opendir(calfilePath);
if (dir)
{
    cout<< pathName << " directory is Present\n"<<endl;	   
    closedir(dir);
}
else
{
    /* Directory does not exist. */
	cout<< pathName << " Directory is not Present\n"<<endl;
	cout<<"Please create directory structure and rerun"<<endl;
	return;
}




	   
	   
	   
	newEBandCalObject =  new RFUserCal(EBandPins,4);
        newEBandCalObject -> turnOff();
        cout << "Loading  cal files from " << pathName <<endl;
        newEBandCalObject->Load(pathName);

        pathName = calfilePath + Kestrel_SN + "/EBandDutCalFiles";
        newEBandDutCalObject =  new RFUserCal(EBandPins,4);
        newEBandDutCalObject -> turnOff();
        cout << "Loading  cal files from " << pathName <<endl;
        newEBandDutCalObject->Load(pathName);
















 
        pathName = calfilePath + Kestrel_SN + "/QBandCalFiles";
        QBandCalObject =  new RFUserCal(QBandPins,1);
        QBandCalObject->turnOff();
        cout << "Loading  cal files from " << pathName <<endl;
        QBandCalObject->Load(pathName);

        pathName = calfilePath + Kestrel_SN + "/QBandDutCalFiles";
        QBandDutCalObject =  new RFUserCal(QBandPins,1);
        QBandDutCalObject->turnOff();
        cout << "Loading  cal files from " << pathName <<endl;
        QBandDutCalObject->Load(pathName);



        







	//Get the Frequency List
	//frequencyList = KestrelReadFrequencyFile(frequencyFilename);

}



void KestrelOpenCableCalfiles(PinML EBandPins,PinML QBandPins)
{
  
        StringS pathName;

        pathName = calfilePath + "EBandCableCalFile";
        EBandCableCalObject =  new RFUserCal(EBandPins[0],1);
        EBandCableCalObject->turnOff();
        cout << "Loading Cable Cal files from " << pathName <<endl;
        EBandCableCalObject->Load(pathName);
        
        pathName = calfilePath + "QBandCableCalFile";
        QBandCableCalObject =  new RFUserCal(QBandPins[0],1);
        QBandCableCalObject->turnOff();
        cout << "Loading Cable Cal files from " << pathName <<endl;
        QBandCableCalObject->Load(pathName);
}










void KestrelCloseCalfiles()
{

//Remove EBand calfiles
        delete newEBandCalObject;
        delete newEBandDutCalObject;
        delete EBandCableCalObject;
//Remove QBand calfiles
        delete QBandCalObject;
        delete QBandDutCalObject;
        delete QBandCableCalObject;

}



void KestrelSetRIPairEBandSource ( int sourceIndex,FloatS srcFrequency, FloatS calValue)
{
   newEBandCalObject->SelectMuxLine(sourceIndex);     
   newEBandCalObject->SetRIPair(SITE_1, 0, srcFrequency, RF_S21, calValue, 0.0);
}


void KestrelSetRIPairEBandSourceCable ( int sourceIndex,FloatS srcFrequency, FloatS calValue)
{
   newEBandCalObject->SelectMuxLine(sourceIndex);
   newEBandCalObject->SetRIPair(SITE_1, 0, srcFrequency, RF_S21, calValue, 0.0);
}



void KestrelSetRIPairEBandMeasure ( int measureIndex,FloatS srcFrequency, FloatS calValue)
{
   newEBandCalObject->SelectMuxLine(measureIndex);
   newEBandCalObject->SetRIPair(SITE_1, 1, srcFrequency, RF_S21, calValue, 0.0);
}



void KestrelSetRIPairEBandMeasureCable ( int measureIndex,FloatS srcFrequency, FloatS calValue)
{
   newEBandDutCalObject->SelectMuxLine(measureIndex);
   newEBandDutCalObject->SetRIPair(SITE_1, 1, srcFrequency, RF_S21, calValue, 0.0);
}










FloatS1D KestrelGetRIPairEBandSource(int sourceIndex,FloatS srcFrequency)
{

       // newEBandCalObject->SelectMuxLine(sourceIndex);
       // return ( newEBandCalObject->GetRIPair (SITE_1, 0, srcFrequency, RF_S21));        


   FloatS1D s2pData(8);
   FloatS1D tempData(2);
        newEBandCalObject->SelectMuxLine(sourceIndex);
        tempData = newEBandCalObject->GetRIPair (SITE_1, 0, srcFrequency, RF_S11); 
        s2pData[0] = tempData[0];
        s2pData[1] = tempData[1];
        tempData = newEBandCalObject->GetRIPair (SITE_1, 0, srcFrequency, RF_S21); 
        s2pData[2] = tempData[0];
        s2pData[3] = tempData[1];
        tempData = newEBandCalObject->GetRIPair (SITE_1, 0, srcFrequency, RF_S12); 
        s2pData[4] = tempData[0];
        s2pData[5] = tempData[1];
        tempData = newEBandCalObject->GetRIPair (SITE_1, 0, srcFrequency, RF_S22); 
        s2pData[6] = tempData[0];
        s2pData[7] = tempData[1];
        return s2pData;







}


FloatS1D KestrelGetRIPairEBandSourceDUT(int sourceIndex,FloatS srcFrequency)
{
        //newEBandDutCalObject->SelectMuxLine(sourceIndex);
        //return ( newEBandDutCalObject->GetRIPair (SITE_1, 0, srcFrequency, RF_S21));    
        
        
FloatS1D s2pData(8);
FloatS1D tempData(2);
        newEBandDutCalObject->SelectMuxLine(sourceIndex);
        tempData = newEBandDutCalObject->GetRIPair (SITE_1, 0, srcFrequency, RF_S11); 
        s2pData[0] = tempData[0];
        s2pData[1] = tempData[1];
        tempData = newEBandDutCalObject->GetRIPair (SITE_1, 0, srcFrequency, RF_S21); 
        s2pData[2] = tempData[0];
        s2pData[3] = tempData[1];
        tempData = newEBandDutCalObject->GetRIPair (SITE_1, 0, srcFrequency, RF_S12); 
        s2pData[4] = tempData[0];
        s2pData[5] = tempData[1];
        tempData = newEBandDutCalObject->GetRIPair (SITE_1, 0, srcFrequency, RF_S22); 
        s2pData[6] = tempData[0];
        s2pData[7] = tempData[1];
        return s2pData;
        
        
        
        
        
            
}

FloatS1D KestrelGetRIPairEBandSourceCable(FloatS srcFrequency)
{

// return ( EBandCableCalObject -> GetRIPair (SITE_1, 0, freq, RF_S21)); 

   FloatS1D s2pData(8);
   FloatS1D tempData(2);
   tempData = EBandCableCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S11);
   s2pData[0] = tempData[0];
   s2pData[1] = tempData[1];
   tempData = EBandCableCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S21);
   s2pData[2] = tempData[0];
   s2pData[3] = tempData[1];
   tempData = EBandCableCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S12);
   s2pData[4] = tempData[0];
   s2pData[5] = tempData[1];
   tempData = EBandCableCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S22);
   s2pData[6] = tempData[0];
   s2pData[7] = tempData[1];
   return (s2pData);

}
//KestrelGetRIPairEBandSourceCable



FloatS1D KestrelGetRIPairEBandMeasure (int measureIndex,FloatS srcFrequency)
{
   FloatS1D s2pData(8);
   FloatS1D tempData(2);
        newEBandCalObject->SelectMuxLine(measureIndex);
        tempData = newEBandCalObject->GetRIPair (SITE_1, 1, srcFrequency, RF_S11); 
        s2pData[0] = tempData[0];
        s2pData[1] = tempData[1];
        tempData = newEBandCalObject->GetRIPair (SITE_1, 1, srcFrequency, RF_S21); 
        s2pData[2] = tempData[0];
        s2pData[3] = tempData[1];
        tempData = newEBandCalObject->GetRIPair (SITE_1, 1, srcFrequency, RF_S12); 
        s2pData[4] = tempData[0];
        s2pData[5] = tempData[1];
        tempData = newEBandCalObject->GetRIPair (SITE_1, 1, srcFrequency, RF_S22); 
        s2pData[6] = tempData[0];
        s2pData[7] = tempData[1];
        return s2pData;



}



FloatS1D KestrelGetRIPairEBandMeasureDUT (int measureIndex,FloatS srcFrequency)
{
        //newEBandDutCalObject->SelectMuxLine(measureIndex);
        //return ( newEBandDutCalObject -> GetRIPair (SITE_1, 1, srcFrequency, RF_S21)); 




   FloatS1D s2pData(8);
   FloatS1D tempData(2);
        newEBandDutCalObject->SelectMuxLine(measureIndex);
        tempData = newEBandDutCalObject->GetRIPair (SITE_1, 1, srcFrequency, RF_S11); 
        s2pData[0] = tempData[0];
        s2pData[1] = tempData[1];
        tempData = newEBandDutCalObject->GetRIPair (SITE_1, 1, srcFrequency, RF_S21); 
        s2pData[2] = tempData[0];
        s2pData[3] = tempData[1];
        tempData = newEBandDutCalObject->GetRIPair (SITE_1, 1, srcFrequency, RF_S12); 
        s2pData[4] = tempData[0];
        s2pData[5] = tempData[1];
        tempData = newEBandDutCalObject->GetRIPair (SITE_1, 1, srcFrequency, RF_S22); 
        s2pData[6] = tempData[0];
        s2pData[7] = tempData[1];
        return s2pData;




}

FloatS1D KestrelGetRIPairEBandMeasureCable (FloatS srcFrequency)
{
 //return ( EBandCableCalObject -> GetRIPair (SITE_1, 0, Frequency, RF_S21)); 


   FloatS1D s2pData(8);
   FloatS1D tempData(2);
   tempData = EBandCableCalObject -> GetRIPair (SITE_1, 1, srcFrequency, RF_S11);
   s2pData[0] = tempData[0];
   s2pData[1] = tempData[1];
   tempData = EBandCableCalObject -> GetRIPair (SITE_1, 1, srcFrequency, RF_S21);
   s2pData[2] = tempData[0];
   s2pData[3] = tempData[1];
   tempData = EBandCableCalObject -> GetRIPair (SITE_1, 1, srcFrequency, RF_S12);
   s2pData[4] = tempData[0];
   s2pData[5] = tempData[1];
   tempData = EBandCableCalObject -> GetRIPair (SITE_1, 1, srcFrequency, RF_S22);
   s2pData[6] = tempData[0];
   s2pData[7] = tempData[1];

return(s2pData);





}


void KestrelSetRIPairQBandSource ( FloatS srcFrequency, FloatS calValue)
{

   QBandCalObject->SetRIPair(SITE_1, 0, srcFrequency, RF_S21, calValue, 0.0);
}


void KestrelSetRIPairQBandSourceCable ( FloatS srcFrequency, FloatS calValue)
{

   QBandDutCalObject->SetRIPair(SITE_1, 0, srcFrequency, RF_S21, calValue, 0.0);
}


void KestrelSetRIPairQBandMeasure ( FloatS srcFrequency, FloatS calValue)
{

  QBandCalObject->SetRIPair(SITE_1, 1, srcFrequency, RF_S21, calValue, 0.0);
}


void KestrelSetRIPairQBandMeasureCable ( FloatS srcFrequency, FloatS calValue)
{

   QBandDutCalObject->SetRIPair(SITE_1, 1, srcFrequency, RF_S21, calValue, 0.0);
}




FloatS1D KestrelGetRIPairQBandSource(FloatS srcFrequency)
{

   FloatS1D s2pData(8);
   FloatS1D tempData(2);
   tempData = QBandCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S11);
   s2pData[0] = tempData[0];
   s2pData[1] = tempData[1];
   tempData = QBandCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S21);
   s2pData[2] = tempData[0];
   s2pData[3] = tempData[1];
   tempData = QBandCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S12);
   s2pData[4] = tempData[0];
   s2pData[5] = tempData[1];
   tempData = QBandCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S22);
   s2pData[6] = tempData[0];
   s2pData[7] = tempData[1];
   return (s2pData);      
        
        
        
        
          
}


FloatS1D KestrelGetRIPairQBandSourceCable(FloatS srcFrequency)
{

        //return ( QBandCableCalObject->GetRIPair (SITE_1, 0, srcFrequency, RF_S21)); 
   FloatS1D s2pData(8);
   FloatS1D tempData(2);
   tempData = QBandCableCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S11);
   s2pData[0] = tempData[0];
   s2pData[1] = tempData[1];
   tempData = QBandCableCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S21);
   s2pData[2] = tempData[0];
   s2pData[3] = tempData[1];
   tempData = QBandCableCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S12);
   s2pData[4] = tempData[0];
   s2pData[5] = tempData[1];
   tempData = QBandCableCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S22);
   s2pData[6] = tempData[0];
   s2pData[7] = tempData[1];
        
        

        
        return (s2pData);
               
}



FloatS1D KestrelGetRIPairQBandSourceDUT(FloatS srcFrequency)
{
      
   FloatS1D s2pData(8);
   FloatS1D tempData(2);
   tempData = QBandDutCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S11);
   s2pData[0] = tempData[0];
   s2pData[1] = tempData[1];
   tempData = QBandDutCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S21);
   s2pData[2] = tempData[0];
   s2pData[3] = tempData[1];
   tempData = QBandDutCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S12);
   s2pData[4] = tempData[0];
   s2pData[5] = tempData[1];
   tempData = QBandDutCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S22);
   s2pData[6] = tempData[0];
   s2pData[7] = tempData[1];
   return (s2pData); 
        
        
         
}















FloatS1D KestrelGetRIPairQBandMeasure (FloatS srcFrequency)
{

      //  return ( QBandCalObject->GetRIPair (SITE_1, 1, srcFrequency, RF_S21)); 

  FloatS1D s2pData(8);
   FloatS1D tempData(2);
   tempData = QBandCalObject -> GetRIPair (SITE_1, 1, srcFrequency, RF_S11);
   s2pData[0] = tempData[0];
   s2pData[1] = tempData[1];
   tempData = QBandCalObject -> GetRIPair (SITE_1, 1, srcFrequency, RF_S21);
   s2pData[2] = tempData[0];
   s2pData[3] = tempData[1];
   tempData = QBandCalObject -> GetRIPair (SITE_1, 1, srcFrequency, RF_S12);
   s2pData[4] = tempData[0];
   s2pData[5] = tempData[1];
   tempData = QBandCalObject -> GetRIPair (SITE_1, 1, srcFrequency, RF_S22);
   s2pData[6] = tempData[0];
   s2pData[7] = tempData[1];
   return (s2pData); 




}


FloatS1D KestrelGetRIPairQBandMeasureCable (FloatS srcFrequency)
{

    //return ( QBandCableCalObject->GetRIPair (SITE_1, 1, srcFrequency, RF_S21)); 
   FloatS1D s2pData(8);
   FloatS1D tempData(2);
   tempData = QBandCableCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S11);
   s2pData[0] = tempData[0];
   s2pData[1] = tempData[1];
   tempData = QBandCableCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S21);
   s2pData[2] = tempData[0];
   s2pData[3] = tempData[1];
   tempData = QBandCableCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S12);
   s2pData[4] = tempData[0];
   s2pData[5] = tempData[1];
   tempData = QBandCableCalObject -> GetRIPair (SITE_1, 0, srcFrequency, RF_S22);
   s2pData[6] = tempData[0];
   s2pData[7] = tempData[1];
   return (s2pData);
}


FloatS1D KestrelGetRIPairQBandMeasureDUT (FloatS srcFrequency)
{

        //return ( QBandDutCalObject->GetRIPair (SITE_1, 1, srcFrequency, RF_S21)); 

   FloatS1D s2pData(8);
   FloatS1D tempData(2);
   tempData = QBandDutCalObject -> GetRIPair (SITE_1, 1, srcFrequency, RF_S11);
   s2pData[0] = tempData[0];
   s2pData[1] = tempData[1];
   tempData = QBandDutCalObject -> GetRIPair (SITE_1, 1, srcFrequency, RF_S21);
   s2pData[2] = tempData[0];
   s2pData[3] = tempData[1];
   tempData =  QBandDutCalObject -> GetRIPair (SITE_1, 1, srcFrequency, RF_S12);
   s2pData[4] = tempData[0];
   s2pData[5] = tempData[1];
   tempData  = QBandDutCalObject -> GetRIPair (SITE_1, 1, srcFrequency, RF_S22);
   s2pData[6] = tempData[0];
   s2pData[7] = tempData[1];
   return (s2pData); 

}







void KestrelWriteFileEBand ()
{
   //Get the LoadBoard Serial numbers
   BoardInfoStruct KestreLInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);

   if   ( KestreLInfo.SerialNumber == "") 
   {
          cout<< "ERROR: No Kestrel Serial number Found"<<endl;
          return;
   }
    StringS Kestrel_SN  = KestreLInfo.SerialNumber;    
  
    StringS pathName = calfilePath + Kestrel_SN + "/EBandCalFiles";
    cout<< "Saving Calfile  " << pathName <<endl;  
    newEBandCalObject->Write(pathName, RF_RI);
}



void KestrelWriteFileQBand ()
{
   //Get the LoadBoard Serial numbers
   BoardInfoStruct KestreLInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);

   if   ( KestreLInfo.SerialNumber == "") 
   {
       cout<< "ERROR: No Kestrel Serial number Found"<<endl;
       return;
   }
   StringS Kestrel_SN  = KestreLInfo.SerialNumber;
   cout<< "Saving Calfile Qband"  <<endl;  
   StringS pathName = calfilePath + Kestrel_SN + "/QBandCalFiles";
   QBandCalObject->Write(pathName, RF_RI);

}







void  KestrelCloseCBits(PinML ECBits)
{


PinML myCbit = ECBits;
    ECBIT_BUS0.SetModAddr (0x07);  //(0x00);  
    ECBIT_BUS0.Reset () ;
    //TIME.Wait (5.0ms) ;
    ECBIT_BUS0.Close (myCbit) ;
    //TIME.Wait (5.0ms) ;




}

void  KestrelOpenCBits(PinML ECBits)
{

    PinML myCbit = ECBits;
    ECBIT_BUS0.SetModAddr (0x07);  //(0x00);  
    ECBIT_BUS0.Reset () ;
    TIME.Wait (5.0ms) ;
    ECBIT_BUS0.Open (myCbit) ;
    TIME.Wait (5.0ms) ;
   


}



BoolS1D  KestrelReadCBits(PinML ECBits)
{

BoolS1D cbitValues;



    ECBIT_BUS0.SetModAddr (0x07);  //(0x00);  
   // ECBIT_BUS0.Reset () ;
    TIME.Wait (5.0ms) ;
    cbitValues = ECBIT_BUS0.ReadActual (ECBits) ;
    TIME.Wait (5.0ms) ;
    return (cbitValues);

return (cbitValues);

}




//ThermoCouple version
void ReadTemp()
{

PinM msrPin = "HCOVI_9";

UnsignedS device = 1;
UnsignedS offset = 1;
UnsignedS address = 239;
//FloatS result;
 StringS mystring;
 




   FloatS result1 = 0.0;

// result1 = UTL_SYSTEMDIAG::ReadTemperature    (1);
 DLOG.Value 	(msrPin,result1,15,40,"V","Temp 1",UTL_VOID,UTL_VOID,900000,ER_PASS,true );
   

// An average of 100 samples:
VI.InitializeMeasure (msrPin);
VI.SetMeasureVRange (msrPin, 5V);
VI.SetConfig (msrPin, 5V, 0.0001);
VI.SetMeasureSamples (msrPin,4096);


   VI.Connect (msrPin, VI_TO_DUT, VI_MODE_VM);
   FloatM result = 0.0;
   FloatM simArray = 0.0;
   VI.MeasureVAverage (msrPin, result, simArray);

  result = (result - 0.5)*100;
    DLOG.Value 	(msrPin,result,15,40,"V","Temp 1",UTL_VOID,UTL_VOID,900001,ER_PASS,true );

}






void KestrelGetTemp(IntS tempChan)
{
        PinM TemperatureCbit = UTL_VOID;
        PinM msrPin = UTL_VOID;
        


IntS startTemp;
IntS stopTemp;


if (tempChan == 0)
{
startTemp = 1;
stopTemp =4;
}
else
{
startTemp = tempChan;
stopTemp =tempChan;
}

        for (int tempIndex = startTemp; tempIndex <= stopTemp; tempIndex++)
        {
                if (tempIndex )
                {       msrPin = "OVI_8";
                        TemperatureCbit = "ECBIT_24";
                }
                if (tempIndex == 2)
                {       
                        msrPin = "OVI_8";
                        TemperatureCbit = "ECBIT_25";
                }
                if (tempIndex == 3)
                {
                        msrPin = "OVI_8";
                        TemperatureCbit = "ECBIT_26";
                }        
                if (tempIndex == 4)
                {       
                        msrPin = "OVI_8";
                        TemperatureCbit = "ECBIT_27";
                }        


                VI.InitializeMeasure (msrPin);
                VI.SetConfig (msrPin, 5.0, 0.01);
                VI.Gate (msrPin, VI_GATE_OFF_LOZ);
                VI.SetMeasureVRange (msrPin, 1.0);
                VI.SetMeasureDelay (msrPin, 10usec);
                VI.ClearMeasurements (msrPin);
                VI.SetMeasureSamples (msrPin,32);

                //VI.Connect (msrPin, VI_TO_DUT, VI_MODE_LOCAL);
                //VI.Connect (msrPin, VI_TO_DUT, VI_MODE_VM);
                VI.Connect (msrPin, VI_TO_DUT, VI_MODE_REMOTE);
                
                FloatM Temperature = 0.0;
                FloatM Vout = 0.0;
                FloatM simArray = 0.0;
                
                KestrelCloseCBits(TemperatureCbit);
                TIME.Wait(0.001);
                
                VI.MeasureVAverage (msrPin, Vout, simArray);

                Temperature = (Vout - 0.5)*100;
                DLOG.Value 	(msrPin,Vout,0,5,"V","Vout " + IntS(tempIndex).GetText() + " " + msrPin.GetText(),UTL_VOID,UTL_VOID,900000 + tempIndex,ER_PASS,true );
                DLOG.Value 	(msrPin,Temperature,15,40,"deg","Temp " + IntS(tempIndex).GetText() + " " + msrPin.GetText(),UTL_VOID,UTL_VOID,900100 + tempIndex,ER_PASS,true );
                
                KestrelOpenCBits(TemperatureCbit);
                VI.Disconnect (msrPin);

                if(0)
                {
                        DLOG.Text(TemperatureCbit.GetText());
                        //DLOG.Text(TempVIpin.GetText());
                        DLOG.Text(msrPin.GetText());
                }
        
        }

}
/*
void KestrelGetTemp(IntS tempChan)
{
        PinM TemperatureCbit = UTL_VOID;
        PinM msrPin = UTL_VOID;
        


IntS startTemp;
IntS stopTemp;


if (tempChan == 0)
{
startTemp = 1;
stopTemp =4;
}
else
{
startTemp = tempChan;
stopTemp =tempChan;
}

        for (int tempIndex = startTemp; tempIndex <= stopTemp; tempIndex++)
        {
                if (tempIndex )
                {       msrPin = "OVI_1";
                        TemperatureCbit = "ECBIT_1";
                }
                if (tempIndex == 2)
                {       
                        msrPin = "OVI_2";
                        TemperatureCbit = "ECBIT_5";
                }
                if (tempIndex == 3)
                {
                        msrPin = "OVI_6";
                        TemperatureCbit = "ECBIT_18";
                }        
                if (tempIndex == 4)
                {       
                        msrPin = "OVI_8";
                        TemperatureCbit = "ECBIT_21";
                }        


                VI.InitializeMeasure (msrPin);
                VI.SetConfig (msrPin, 5.0, 0.01);
                VI.Gate (msrPin, VI_GATE_OFF_LOZ);
                VI.SetMeasureVRange (msrPin, 1.0);
                VI.SetMeasureDelay (msrPin, 10usec);
                VI.ClearMeasurements (msrPin);
                VI.SetMeasureSamples (msrPin,32);

                //VI.Connect (msrPin, VI_TO_DUT, VI_MODE_LOCAL);
                //VI.Connect (msrPin, VI_TO_DUT, VI_MODE_VM);
                VI.Connect (msrPin, VI_TO_DUT, VI_MODE_REMOTE);
                
                FloatM Temperature = 0.0;
                FloatM Vout = 0.0;
                FloatM simArray = 0.0;
                
                KestrelCloseCBits(TemperatureCbit);
                TIME.Wait(0.001);
                
                VI.MeasureVAverage (msrPin, Vout, simArray);

                Temperature = (Vout - 0.5)*100;
                DLOG.Value 	(msrPin,Vout,0,5,"V","Vout " + IntS(tempIndex).GetText() + " " + msrPin.GetText(),UTL_VOID,UTL_VOID,900000 + tempIndex,ER_PASS,true );
                DLOG.Value 	(msrPin,Temperature,15,40,"deg","Temp " + IntS(tempIndex).GetText() + " " + msrPin.GetText(),UTL_VOID,UTL_VOID,900100 + tempIndex,ER_PASS,true );
                
                KestrelOpenCBits(TemperatureCbit);
                VI.Disconnect (msrPin);

                if(0)
                {
                        DLOG.Text(TemperatureCbit.GetText());
                        //DLOG.Text(TempVIpin.GetText());
                        DLOG.Text(msrPin.GetText());
                }
        
        }

}
*/

//Calculate the T Parameters from the S Parameters
FloatS1D KestrelCalc_TParameters(FloatS1D Sparameters)
{

FloatS1D S11(2); 
FloatS1D S21(2); 
FloatS1D S12(2); 
FloatS1D S22(2); 
FloatS1D T11(2); 
FloatS1D T21(2); 
FloatS1D T12(2); 
FloatS1D T22(2); 
FloatS1D Tparameters(8);
FloatS1D Unity;
FloatS1D determinantS(2);

        S11 = (Sparameters[0],Sparameters[1]);
        S21 = (Sparameters[2],Sparameters[3]);
        S12 = (Sparameters[4],Sparameters[5]);
        S22 = (Sparameters[6],Sparameters[7]);
        Unity= (1.0,1.0);
        determinantS = MATH.ComplexMultiply(S11, S22) - MATH.ComplexMultiply(S21, S12);

        T11 = -MATH.ComplexDivide(determinantS, S21);
        T12 = MATH.ComplexDivide(S11, S21);
        T21 = MATH.ComplexDivide(-S22, S21);
        T22 = -MATH.ComplexDivide(Unity, S21);

        Tparameters = (T11[0],T11[1],T21[0],T21[1],T12[0],T12[1],T22[0],T22[1]);
        return  Tparameters;
}//Calculate SParmateters




//Calculate the S Parameters from the T Parameters
FloatS1D KestrelCalc_SParameters(FloatS1D Tparameters)
{

FloatS1D S11(2); 
FloatS1D S21(2); 
FloatS1D S12(2); 
FloatS1D S22(2); 
FloatS1D T11(2); 
FloatS1D T21(2); 
FloatS1D T12(2); 
FloatS1D T22(2);
FloatS1D Unity(2);
FloatS1D Sparameters(8);
FloatS1D determinantT(2);

        T11 = (Tparameters[0],Tparameters[1]);
        T21 = (Tparameters[2],Tparameters[3]);
        T12 = (Tparameters[4],Tparameters[5]);
        T22 = (Tparameters[6],Tparameters[7]);
        Unity= (1.0,1.0);
        
        determinantT = MATH.ComplexMultiply(T11, T22) - MATH.ComplexMultiply(T21, T12);
        S11 = -MATH.ComplexDivide(T12, T22);
        S12 = MATH.ComplexDivide(determinantT, T22);
        S21 = MATH.ComplexDivide(Unity, T22);
        S22 = -MATH.ComplexDivide(-T21, T22);
        Tparameters = (S11[0],S11[1],S21[0],S21[1],S12[0],S12[1],S22[0],S22[1]);

        return  Sparameters;
}//Calculate SParmateters




