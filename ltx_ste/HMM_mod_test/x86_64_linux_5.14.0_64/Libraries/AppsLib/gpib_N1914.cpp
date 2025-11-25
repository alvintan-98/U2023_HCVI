#include "gpib_N1914.h"
using namespace std;
UnsignedS  N1914Address = 20;
 



StringS Talk_N1914(UnsignedS GPIBAddress,StringS outbuf1)
{
    StringS readResultString;
 

           
    GPIB.Talk(GPIBAddress,outbuf1);
    TIME.Wait(.01);    

    //Check if command sent wants an answer
    int pos = outbuf1.Find("?");
    if (pos > -1) 
    {
       if (debugPrint_N1914) cout <<"Expecting response so listen" << endl;
       readResultString = GPIB.Listen(GPIBAddress);
    }

   if (debugPrint_N1914) cout<<" Agilent N1914  Talk = "<< outbuf1 <<"\tListen = "<< readResultString<<endl;

   return readResultString;

}



bool Initalise_N1914(void)
{
                //prints debug information

         UnsignedS EosMode = GPIB.GetEosMode(N1914Address);
         if (debugPrint_N1914) cout<<"Agilent N1914 EosMode  = "<< EosMode  <<endl;
         
         UnsignedS EOSChar = GPIB.GetEosChar(N1914Address);
         if (debugPrint_N1914) cout<<"Agilent N1914 EOSChar  = "<< EOSChar  <<endl;
         
         GPIB.Initialize(N1914Address,EosMode,EOSChar);
          
         bool isPresent = GPIB.Detect(N1914Address);
         if (debugPrint_N1914) cout<<"Agilent N1914 Detected  = "<< isPresent  <<endl;
         return isPresent;
}



StringS  ReadPower_N1914(UnsignedS channel)
{
                  //prints debug information

         StringS  returnString;
         StringS talkString;

         if (channel==1)
            talkString = "FETC1:POW:AC?";
         else 
            talkString = "FETC2:POW:AC?";




        returnString = Talk_N1914(N1914Address,talkString);
        if (debugPrint_N1914) cout<<"Agilent N1914 return string from read power  = "<< returnString  <<endl;
        return returnString;
}







    

StringS ReadError_N1914()
{
        
        StringS returnString,talkString;
        talkString = "SYST:ERR?";
        returnString = Talk_N1914(N1914Address,talkString);
        if (debugPrint_N1914) cout<<"Agilent N1914 error String  = "<< returnString  <<endl;
        return returnString;
}



//Level = 0 => lower Range. Level = 1 => upper range
void Configure_N1914(FloatS frequency ,IntS level, UnsignedS averages, UnsignedS displayDigits)
{
       
        StringS talkString;
        //N1914Channel 1 
        talkString = "DISP:WIND1:NUM1:RES "+ displayDigits;
        GPIB.Talk(N1914Address,talkString);
        talkString = "SENSe1:FREQuency "+ frequency;
        GPIB.Talk(N1914Address,talkString);


if (debugPrint_N1914) cout <<"Configure N1914. ReadError: " << ReadError_N1914() <<endl;


        talkString = "SENSe1:POW:AC:RANG " + level ;
        GPIB.Talk(N1914Address,talkString);


        if (debugPrint_N1914) cout<<"Configured  N1914"<<endl;
}


StringS  Zero_N1914()
{

        StringS talkString;
 
        //channel 1 
        talkString = "CAL1:ZERO:AUTO?";
        GPIB.Talk(N1914Address,talkString);

        StringS readResultString = GPIB.Listen(N1914Address);

        

        return (readResultString);
        


}


void ClearErrors_N1914()
{
       
        StringS talkString;
        talkString = "*CLS";     //Clears all errors in the N1914
        GPIB.Talk(N1914Address,talkString);
        if (debugPrint_N1914) cout<<"clear Errors  N1914"<<endl;
}



void Reset_N1914()
{

       
        StringS talkString;
        talkString = "*RST";     //Clears all errors in the N1914
        GPIB.Talk(N1914Address,talkString);
        if (debugPrint_N1914) cout<<"Reset  N1914"<<endl;
}


TMResultM CheckStatus_N1914()
{
        
         StringS talkString,retString;
         bool initResult;


         initResult = Initalise_N1914();

         //Check the Power meeter identity
         talkString = "*IDN? ";   //power meter identy
         retString = Talk_N1914(N1914Address,talkString);
         if (debugPrint_N1914) cout<<talkString << " retString " << retString<<endl;
         IntS Pos = retString.Find ("N1914A"); 
         if (Pos == -1)
           cout <<"Error Agilient N1914 not Found." <<endl;



         //Check the status 
         talkString = "STATus:DEVice:CONDition?";
         retString = Talk_N1914(N1914Address,talkString);
         if (debugPrint_N1914) cout<<talkString << " retString " << retString<<endl;
         Pos = retString.Find ("+0");
         if (Pos == 0)
             cout <<"Agilient N1914 Device Status Failed. No Power Sensor Attached. "<< retString  <<endl;
/*
         if (Pos == 0)
             cout <<"Agilient N1914 Device Status: Power Sensor Attached to Channel A. "<< retString  <<endl;
         Pos = retString.Find ("+6");
         if (Pos == 0)
             cout <<"Agilient N1914 Device Status: Power Sensors Attached to Channel A and Channel B. "<< retString  <<endl;
*/
         //Check for error String
         retString = ReadError_N1914();
         Pos = retString.Find ("No error");
         if (Pos== -1) 
            cout <<"Agilent N1914 Device Error. Code: "<<  retString  <<endl;
 //         else
 //           cout <<cout <<"Agilient N1914 Device Status Passed"<< endl;

return TM_PASS;

}

TMResultM CheckCalibration_N1914()
{
      
      StringS talkString,retString;
      bool initResult;

      //Check the status 
      talkString = "STAT:QUES:CAL:SUMM?";

      retString = Talk_N1914(N1914Address,talkString);
      if (debugPrint_N1914) cout<<talkString << " retString " << retString<<endl;
      IntS Pos = retString.Find ("+0"); 
      if (Pos < 0) 
      {
         cout<<"Calibration Status Register Check Failed. Error Code: " << retString  <<endl;
         return TM_FAIL;
      }
      else
      {
         cout<<"Calibration Status Register Check Passed. " << retString  <<endl;
         return TM_PASS;
      }

}




TMResultM Calibrate_N1914()
{
      StringS talkString,retString;
      bool initResult;
      StringS N1914_Error;
      IntS Pos;

      StringS userString;

    

      IO.Print(IO.Stdout, "Connect Calibration Source to Power Sensor and hit <Enter> \n");
      IO.Scan(IO.Stdin, "%s", userString);
      initResult = Initalise_N1914();


      N1914_Error = ReadError_N1914();
      Pos = N1914_Error.Find("No error");
      if (Pos == -1)
      {
         cout<< "After Initialise. N1914 Error: " <<  N1914_Error << endl;
         ClearErrors_N1914();
      }    

      talkString = "CAL1:ALL";   //Cal Power sensor Channel A
      retString = Talk_N1914(N1914Address,talkString);
      Pos = 0;
      cout<< endl << "Calibrating N1914..... "<< retString    <<endl;
      //Calibrating wait for it to finish
      while (Pos !=-1) 
      {
        talkString = "STAT:OPER:CAL:COND?";   //Cal operation condition
        retString = Talk_N1914(N1914Address,talkString);
        if (debugPrint_N1914) cout<< "Wait for Cal to Finish"<< retString  <<endl;
        Pos = retString.Find ("+2"); 
      }

      N1914_Error = ReadError_N1914();
      Pos = N1914_Error.Find("No error");
      if (Pos == -1)
      {
         cout<< "N1914 Error: " <<  N1914_Error << endl;
         ClearErrors_N1914();
      }    

      cout << "Calibration N1914 Passed "<<endl;

return TM_PASS;

}

