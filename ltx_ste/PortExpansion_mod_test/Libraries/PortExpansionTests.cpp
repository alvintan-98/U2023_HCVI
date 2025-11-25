#include "PortExpansionTests.h"
#include <UnisonDiag.h>


ViSession defaultRM, instr;             // Communication channels

/*
float StartFreq = 10e6;
float StopFreq = 20e9;
float StepFreq = 10e6; 
const int NOP = ((StopFreq-StartFreq)/StepFreq)+1;                           // Number of measurement points
*/

float StartFreq;
float StopFreq;
float StepFreq; 
int NOP;

//StringS VNAIPAddress = "159.75.112.28";
StringS PNAIPAddress = "10.6.17.55";
//StringS FSWIPAddress = "159.75.112.33";

StringS VNAIPAddress;
//StringS PNAIPAddress;
StringS FSWIPAddress;
StringS SavePath;
BoolS OpenSoftware = 1;


void SetGlobals(FloatS FreqStart, FloatS FreqStop, FloatS FreqStep, StringS SaveDirectory, StringS VNA_IPAddress)
{
    VNAIPAddress = VNA_IPAddress;
   // PNAIPAddress = PNA_IPAddress;
      
    StartFreq = FreqStart;
    StopFreq = FreqStop;
    StepFreq = FreqStep;
    SavePath = SaveDirectory;
    
    
    NOP = ((StopFreq-StartFreq)/StepFreq)+1;
    
    ViStatus status; 

    status = viClose(defaultRM);
    status = viClose(instr);
    //status = viOpenDefaultRM(&defaultRM);
    

}

TMResultS KeysightInitializePNA()        //Runs VNA Initialization with Calibration (execute on first run)
{
  TMResultS TestResult;
  
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
    
  ViStatus status;                        // Error checking
	
	status = viOpenDefaultRM(&defaultRM);

	if (status < VI_SUCCESS)
	{
    printf("Can't initialize VISA\n");
    return TM_FAIL;
	}
    StringS addressCmd = "TCPIP0::"+PNAIPAddress+"::INSTR";
	status = viOpen(defaultRM, (char*)((const char*)addressCmd), VI_NULL, VI_NULL, &instr);

	if (status < VI_SUCCESS)
	{
    printf("Failed to establish a conenction with VNA\n");
    return TM_FAIL;
	}  
  //EstablishPNAConnection();
    
	//
	// Set timeout
	//
	viSetAttribute(instr, VI_ATTR_TMO_VALUE, 20000);
	//
	// Enable terminal character
	//
	viSetAttribute(instr, VI_ATTR_TERMCHAR_EN, VI_TRUE);
	viSetAttribute(instr, VI_ATTR_TERMCHAR, '\n');
  //
	// Set buffer size for data transfer
	//
	viSetBuf(instr, VI_READ_BUF, 50000);  
	//
	// Read ID string from Analyzer
	//
	viPrintf(instr, (char*)"*IDN?\n");
	viRead(instr, buffer, sizeof(buffer), &retCount);
	printf("\n*IDN? Returned %d bytes: %.*s\n\n", retCount, retCount, buffer);
    
	//
	// Set up the Analyzer
	//
	
	viPrintf(instr, (char*)"SYST:PRES\n");                      //Pre-set VNA to default settings   
  viPrintf(instr, (char*)"DISP:WIND1:STATe OFF\n");
  viPrintf(instr, (char*)"DISP:WIND1:STATe ON\n");
  //viPrintf(instr, "DISP:WIND2:STATe ON\n");
  //viPrintf(instr, "DISP:WIND3:STATe ON\n");
  //viPrintf(instr, "DISP:WIND4:STATe ON\n");

  viPrintf(instr, (char*)"SENS1:SWE:POIN %d\n", NOP);         //Set number of sweep points
	viPrintf(instr, (char*)"SENS1:FREQ:STAR %f\n", StartFreq);		//Set Start Freq
	viPrintf(instr, (char*)"SENS1:FREQ:STOP %f\n", StopFreq);		//Set Stop Freq
	viPrintf(instr, (char*)"CALC:PAR:DEF:EXT 'InsertionLoss1',S21\n");            //Define S21 trace
  //viPrintf(instr, (char*)"CALC:PAR:DEF:EXT 'InsertionLoss2',S12\n");            //Define S12 trace
  viPrintf(instr, (char*)"CALC:PAR:DEF:EXT 'InputReturnLoss',S11\n");            //Define S11 trace
  viPrintf(instr, (char*)"CALC:PAR:DEF:EXT 'OutputReturnLoss',S22\n");            //Define S22 trace
  
  viPrintf(instr, (char*)"DISP:WIND1:TRAC1:FEED 'InsertionLoss1'\n"); 
 // viPrintf(instr, "DISP:WIND2:TRAC1:FEED 'InsertionLoss2'\n"); 
  viPrintf(instr, (char*)"DISP:WIND1:TRAC2:FEED 'InputReturnLoss'\n");
  viPrintf(instr, (char*)"DISP:WIND1:TRAC3:FEED 'OutputReturnLoss'\n");
  
  viPrintf(instr, (char*)"CALC:PAR:MNUM 1\n");
	viPrintf(instr, (char*)"CALC:FORM MLOG\n");
  //viPrintf(instr, "SENS1:BAND 15e3\n"); 
  //viPrintf(instr, "SENS1:BAND 5e3\n"); 
  viPrintf(instr, (char*)"SENS1:BAND 1e3\n"); 
  viPrintf(instr, (char*)"SOUR:POW1:LEV 10 \n");   //Sets source power to 10dBm
  
  viPrintf(instr, (char*)"CALC:PAR:SEL 'InsertionLoss1'\n");      //Sets smoothing aperature to .95% for each trace
  viPrintf(instr, (char*)"CALC:SMO ON\n");     //Turns on smoothing
	viPrintf(instr, (char*)"CALC:SMO:APER .95\n");
    
  viPrintf(instr, (char*)"CALC:PAR:SEL 'InputReturnLoss'\n");
  viPrintf(instr, (char*)"CALC:SMO ON\n");     //Turns on smoothing
	viPrintf(instr, (char*)"CALC:SMO:APER .95\n");
    
  viPrintf(instr, (char*)"CALC:PAR:SEL 'OutputReturnLoss'\n");
  viPrintf(instr, (char*)"CALC:SMO ON\n");     //Turns on smoothing
	viPrintf(instr, (char*)"CALC:SMO:APER .95\n");
 

  TestResult= TM_NOTEST;
  return TestResult;
}

TMResultS KeysightCalibratePNA()
{
    TMResultS TestResult;
    ViUInt32 retCount;                      // Return count from string I/O
	  ViByte buffer[255];                     // Buffer for string I/O
    
    std::string cal_option;
    cal_option = "Run VNA Calibration?";
    BoolS CalOptionResult = PromptUserForYesNo(cal_option);
    
    switch(CalOptionResult)      //Give user the option to calibrate the VNA or skip
    {
        case 0:     //Skip Calibration
          DLOG.Text("Skipping Calibration\n");  
          AllDIO_Off(); 
          TestResult = TM_PASS;  
          return TestResult;           
            
        break;
        
        case 1:     //Run Calibration
        
        /*
            for (IntS Port=1; Port<=1; Port+=1)     //Run Calibration for module 1 
            {
                WriteVNARelay(1);
                //WritePortRelay(1, Port);           //Sets the path necessary for calibration
                WritePortRelay(1, 1);           //Sets the path necessary for calibration
                //viPrintf(instr, (char*)"SENS1:CORR:CSET:DEL 'PortExpFixture_Mod1'\n");
                viPrintf(instr, (char*)"SENS1:CORR:CSET:DEL 'PortExp_Mod1Port"+Port.GetText()+"'\n");
                viQueryf(instr, (char*)"*OPC?\n", "%*t");
                
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CONN:PORT1 'APC 3.5 female'\n");    //Specify DUT connectors
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CONN:PORT2 'APC 3.5 female'\n"); 

                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CKIT:PORT1 'N4691D ECal'\n");      //Specify the ECal module being used
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CKIT:PORT2 'N4691D ECal'\n");
                
                ViUInt32 numSteps;
                //viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:INIT 'PortExpFixture_Mod1'\n");
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:INIT\n");
                
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:STEP?\n");
                viRead(instr, buffer, sizeof(buffer), &numSteps);
                for(IntS i=1; i<=1; i+=1)                          //Loop that prompts and performs each step of the ECal
                {

                       DLOG.Text("Connect Module 1 Input and Port "+Port.GetText()+" Output to ECal Module"); 
                       //DLOG.Text("Connect Module 1 Input and Port 1 Output to ECal Module");
                       IntS CalStep = PromptUserForOk_NoBanner();               //Waits for user to make connection
                       if(!CalStep){ DLOG.Text("Program Quit by Operator\n"); 
                       TestResult= TM_NOTEST;
                       return TestResult;}  
                       
                       viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:ACQ STAN"+i.GetText()+"\n");   
                       viQueryf(instr, "*OPC?\n", "%*t");
                 }
                
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:SAVE:IMMEDIATE 1\n");     //Saves the calibration
                viQueryf(instr, (char*)"*OPC?\n", "%*t");
                //viPrintf(instr, (char*)"SENS1:CORR:CSET:NAME 'PortExpFixture_Mod1'\n");     //Saves the calibration
                viPrintf(instr, (char*)"SENS1:CORR:CSET:NAME 'PortExp_Mod1Port"+Port.GetText()+"'\n");     //Saves the calibration
                viQueryf(instr, (char*)"*OPC?\n", "%*t");
       
                DLOG.Text("\n");
                //DLOG.Text("Calibration for Port Exp Module 1 Complete\n"); 
                DLOG.Text("Calibration for Module 1 Port "+Port.GetText()+" Complete\n"); 
                AllDIO_Off();
            }
           */  
                //Bypass Port 1 Calibration        
          
                WriteVNARelay(1);
                //WritePortRelay(1, Port);           //Sets the path necessary for calibration
                WritePortRelay(1, 5);           //Sets the path necessary for calibration
                //viPrintf(instr, "SENS1:CORR:CSET:DEL 'PortExpFixture_Bypass1'\n");
                viPrintf(instr, (char*)"SENS1:CORR:CSET:DEL 'PortExp_Mod1Port5'\n");
                viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
                
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CONN:PORT1 'APC 3.5 female'\n");    //Specify DUT connectors
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CONN:PORT2 'APC 3.5 female'\n"); 

                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CKIT:PORT1 'N4691D ECal'\n");      //Specify the ECal module being used
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CKIT:PORT2 'N4691D ECal'\n");
                
                ViUInt32 numSteps;
                //viPrintf(instr, "SENS1:CORR:COLL:GUID:INIT 'PortExpFixture_Mod1'\n");
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:INIT\n");
                
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:STEP?\n");
                viRead(instr, buffer, sizeof(buffer), &numSteps);
                for(IntS i=1; i<=1; i+=1)                          //Loop that prompts and performs each step of the ECal
                {
                      /* 
                       viPrintf(instr, "SENS1:CORR:COLL:GUID:DESC? "+i.GetText()+"\n");     //Prompt the user to make connection
                     //  viPrintf(instr, "SENS1:CORR:COLL:GUID:DESC? 1\n");     //Prompt the user to make connection
                       viRead(instr, buffer, sizeof(buffer), &retCount);
                       DLOG.Text("\n"); 
                         printf("%.*s\n\n", retCount, buffer);
                     */
                       //DLOG.Text("Connect Calibration Module 1 and Port "+Port.GetText()+" to ECal Module"); 
                       DLOG.Text("Connect Module 1 Input and Bypass Port 1 Output to ECal Module");
                       IntS CalStep = PromptUserForOk_NoBanner();               //Waits for user to make connection
                       if(!CalStep){ DLOG.Text("Program Quit by Operator\n"); 
                       TestResult= TM_NOTEST;
                       return TestResult;}  
                       
                       StringS viPrintInput = "SENS1:CORR:COLL:GUID:ACQ STAN"+i.GetText()+"\n";
                       viPrintf(instr, (char*)((const char*)viPrintInput));   
                       viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
                 }
                
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:SAVE:IMMEDIATE 1\n");     //Saves the calibration
                viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
                //viPrintf(instr, "SENS1:CORR:CSET:NAME 'PortExpFixture_Bypass1'\n");     //Saves the calibration
                viPrintf(instr, (char*)"SENS1:CORR:CSET:NAME 'PortExp_Mod1Port5'\n");     //Saves the calibration
                viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
       
                DLOG.Text("\n");
                DLOG.Text("Calibration for Bypass Port 1 Complete\n"); 
                //DLOG.Text("Calibration for Module 1 Port "+Port.GetText()+" Complete\n"); 
                AllDIO_Off();
           /* 
            for (IntS Port=1; Port<=1; Port+=1)     //Run Calibration for module 2
            {
                WriteVNARelay(1);
                WritePortRelay(2, Port);           //Sets the path necessary for calibration
               //WritePortRelay(2, 1);
                //viPrintf(instr, "SENS1:CORR:CSET:DEL 'PortExpFixture_Mod2'\n");
                viPrintf(instr, "SENS1:CORR:CSET:DEL 'PortExp_Mod2Port"+Port.GetText()+"'\n");
                viQueryf(instr, "*OPC?\n", "%*t");
                
                viPrintf(instr, "SENS1:CORR:COLL:GUID:CONN:PORT1 'APC 3.5 female'\n");    //Specify DUT connectors
                viPrintf(instr, "SENS1:CORR:COLL:GUID:CONN:PORT2 'APC 3.5 female'\n"); 

                viPrintf(instr, "SENS1:CORR:COLL:GUID:CKIT:PORT1 'N4691D ECal'\n");      //Specify the ECal module being used
                viPrintf(instr, "SENS1:CORR:COLL:GUID:CKIT:PORT2 'N4691D ECal'\n");
                
                ViUInt32 numSteps;
                //viPrintf(instr, "SENS1:CORR:COLL:GUID:INIT 'PortExpFixture_Mod2'\n");
                viPrintf(instr, "SENS1:CORR:COLL:GUID:INIT\n");
                
                viPrintf(instr, "SENS1:CORR:COLL:GUID:STEP?\n");
                viRead(instr, buffer, sizeof(buffer), &numSteps);
                for(IntS i=1; i<=1; i+=1)                          //Loop that prompts and performs each step of the ECal
                {

                       DLOG.Text("Connect Module 2 Input and Port "+Port.GetText()+" Output to ECal Module"); 
                       //DLOG.Text("Connect Module 2 Input and Port 4 Output to ECal Module"); 
                       IntS CalStep = PromptUserForOk_NoBanner();               //Waits for user to make connection
                       if(!CalStep){ DLOG.Text("Program Quit by Operator\n"); 
                       TestResult= TM_NOTEST;
                       return TestResult;}  
                       
                       viPrintf(instr, "SENS1:CORR:COLL:GUID:ACQ STAN"+i.GetText()+"\n");   
                       viQueryf(instr, "*OPC?\n", "%*t");
                 }
                
                viPrintf(instr, "SENS1:CORR:COLL:GUID:SAVE:IMMEDIATE 1\n");     //Saves the calibration
                viQueryf(instr, "*OPC?\n", "%*t");
                //viPrintf(instr, "SENS1:CORR:CSET:NAME 'PortExpFixture_Mod2'\n");     //Saves the calibration
                viPrintf(instr, "SENS1:CORR:CSET:NAME 'PortExp_Mod2Port"+Port.GetText()+"'\n");     //Saves the calibration
                viQueryf(instr, "*OPC?\n", "%*t");
                DLOG.Text("\n");
                DLOG.Text("Calibration for Port Exp Module 2 Complete\n"); 
                //DLOG.Text("Calibration for Module 2 Port "+Port.GetText()+" Complete\n"); 
                AllDIO_Off();
            }
          */
          
          //Bypass Path 2 Calibration
            WriteVNARelay(1);
           // WritePortRelay(2, Port);           //Sets the path necessary for calibration
            WritePortRelay(2, 5);
            //viPrintf(instr, "SENS1:CORR:CSET:DEL 'PortExpFixture_Bypass2'\n");
            viPrintf(instr, (char*)"SENS1:CORR:CSET:DEL 'PortExp_Mod2Port5'\n");
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            
            viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CONN:PORT1 'APC 3.5 female'\n");    //Specify DUT connectors
            viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CONN:PORT2 'APC 3.5 female'\n"); 

            viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CKIT:PORT1 'N4691D ECal'\n");      //Specify the ECal module being used
            viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CKIT:PORT2 'N4691D ECal'\n");
            
            //ViUInt32 numSteps;
            //viPrintf(instr, "SENS1:CORR:COLL:GUID:INIT 'PortExpFixture_Mod2'\n");
            viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:INIT\n");
            
            viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:STEP?\n");
            viRead(instr, buffer, sizeof(buffer), &numSteps);
            for(IntS i=1; i<=1; i+=1)                          //Loop that prompts and performs each step of the ECal
            {
                  /* 
                   viPrintf(instr, "SENS1:CORR:COLL:GUID:DESC? "+i.GetText()+"\n");     //Prompt the user to make connection
                 //  viPrintf(instr, "SENS1:CORR:COLL:GUID:DESC? 1\n");     //Prompt the user to make connection
                   viRead(instr, buffer, sizeof(buffer), &retCount);
                   DLOG.Text("\n"); 
                     printf("%.*s\n\n", retCount, buffer);
                 */
                  // DLOG.Text("Connect Module 2 Input and Port "+Port.GetText()+" to ECal Module"); 
                   DLOG.Text("Connect Module 2 Input and Bypass 2 Output to ECal Module"); 
                   IntS CalStep = PromptUserForOk_NoBanner();               //Waits for user to make connection
                   if(!CalStep){ DLOG.Text("Program Quit by Operator\n"); 
                   TestResult= TM_NOTEST;
                   return TestResult;}  
                   
                   // cast to const char* to get C pointer, then cast to char* to avoid write-string warning
                   StringS viPrintInput = "SENS1:CORR:COLL:GUID:ACQ STAN"+i.GetText()+"\n";
                   viPrintf(instr, (char*)((const char*)viPrintInput));   
                   viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
             }
            
            viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:SAVE:IMMEDIATE 1\n");     //Saves the calibration
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            //viPrintf(instr, "SENS1:CORR:CSET:NAME 'PortExpFixture_Bypass2'\n");     //Saves the calibration
            viPrintf(instr, (char*)"SENS1:CORR:CSET:NAME 'PortExp_Mod2Port5'\n");     //Saves the calibration
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            DLOG.Text("\n");
            DLOG.Text("Calibration for Bypass Port 2 Complete\n"); 
            //DLOG.Text("Calibration for Module 2 Port "+Port.GetText()+" Complete\n"); 
            AllDIO_Off();
        
      TestResult = TM_PASS;  
      return TestResult;
    
    break;
    
}
  TestResult= TM_NOTEST;
  return TestResult;
}

void PNAReconnect()        //Runs VNA Initialization if communication is lost
{
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
    
  ViStatus status;                        // Error checking
	
	status = viOpenDefaultRM(&defaultRM);

	if (status < VI_SUCCESS)
	{
    printf("Can't initialize VISA\n");
	}
   
    StringS addrCmd = "TCPIP0::"+PNAIPAddress+"::INSTR";
	status = viOpen(defaultRM, (char*)((const char*)addrCmd), VI_NULL, VI_NULL, &instr);

	if (status < VI_SUCCESS)
	{
    printf("Failed to establish a conenction with VNA\n");
	}  
    
	//
	// Set timeout
	//
	viSetAttribute(instr, VI_ATTR_TMO_VALUE, 20000);
	//
	// Enable terminal character
	//
	viSetAttribute(instr, VI_ATTR_TERMCHAR_EN, VI_TRUE);
	viSetAttribute(instr, VI_ATTR_TERMCHAR, '\n');
  //
	// Set buffer size for data transfer
	//
	viSetBuf(instr, VI_READ_BUF, 50000);  
	//
	// Read ID string from Analyzer
	//
	viPrintf(instr, (char*)"*IDN?\n");
	viRead(instr, buffer, sizeof(buffer), &retCount);
	printf("*IDN? Returned %d bytes: %.*s\n\n", retCount, retCount, buffer);
}

TMResultS CloseInstrument()
{
  TMResultS TestResult;  
  ViStatus status;                        // Error checking
  
  status = viClose(instr);
	status = viClose(defaultRM);
  
  if (status < VI_SUCCESS)
      TestResult= TM_FAIL;    
  else
      TestResult= TM_PASS;  
      
	return TestResult;
}

TMResultS GeneratorTest(FloatS Freq, FloatS Level)
{
  TMResultS TestResult = TM_PASS;
  
  //RFDIAG.SetRFSystem(RF_SYSTEM_HMM);
  /*
  RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
  RF.CloseAutoCalLoadBoard();
  RF.OpenAutoCalLoadBoard();
  RF.SetAutoCalLoadBoardExternalSource(Level, Freq);
  */
      
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
      RFGeneratorS RFGeneratorID = RF_GENERATOR_1;
      FloatS1D    rfFreqLevel(2);
      rfFreqLevel[0] = Freq;
      rfFreqLevel[1] = Level;
      RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
      RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_ON);
      
      //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
      /*
      RFGeneratorS RFGeneratorID = RF_GENERATOR_HMM;
      FloatS1D    rfFreqLevel(2);
      rfFreqLevel[0] = Freq;
      rfFreqLevel[1] = Level;
      RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
      RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
      RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
        */
	return TestResult;
}

TMResultS GeneratorOff()
{
  TMResultS TestResult = TM_PASS;
  
  //RFDIAG.SetRFSystem(RF_SYSTEM_HMM);
  /*
  RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
  RF.CloseAutoCalLoadBoard();
  RF.OpenAutoCalLoadBoard();
  RF.SetAutoCalLoadBoardExternalSource(Level, Freq);
  */
      
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
      RFGeneratorS RFGeneratorID = RF_GENERATOR_1;
      RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_OFF);
      
      //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
      /*
      RFGeneratorS RFGeneratorID = RF_GENERATOR_HMM;
      FloatS1D    rfFreqLevel(2);
      rfFreqLevel[0] = Freq;
      rfFreqLevel[1] = Level;
      RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
      RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
      RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
        */
	return TestResult;
}

TMResultS GeneratorCal()
{
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = ""; 
  double ResultPower;
  FloatS Result;
  
  FloatS FreqStart = .5GHz;
  FloatS FreqStop = 20GHz;
  FloatS FreqStep = 500MHz;
  FloatS NumFreq = ((FreqStop-FreqStart)/FreqStep)+1; 

  
  //FloatS LevStart = 5;        //Use these values if no amplifier is used
 // FloatS LevStop  = 25;
  FloatS LevStart = -5;        //Use these values if using an external amplifier
  FloatS LevStop  = 15;
  FloatS LevStep  = .5; 
  FloatS Level = LevStart;
  FloatS NumLevels = ((LevStop-LevStart)/LevStep)+1; 
  
  FloatS2D OutputFile(NumLevels,2);
  StringS1D Headers(2);
  Headers[0] = "Set Level (dBm)";
  Headers[1] = "Calfactor (dB)";
  
  FloatS1D Freqs(5);
  Freqs[0] = 900e6;
  Freqs[1] = 2.4e9;
  Freqs[2] = 5.8e9;
  Freqs[3] = 8e9;
  Freqs[4] = 8.5e9;
  
  double AnalyzerMaxLevel=25;
  double AnalyzerCenterFreq;
  double ReferenceLevel = LevStop;
  int    AnalyzerAddr = 18;
  STISTATUS status;
  printf("Initializing Analyzer\n"); 
  if(!GpibInit() ) printf("ERROR: GPIB not initilized\n");
  
  status = Set_spectrum_analyzer_RBW (AnalyzerAddr, 100e3);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer RBW. Status 0x%x\n", status);
  
  status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, ReferenceLevel);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
  
  status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, FreqStart);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
  
  Set_spectrum_analyzer_freq_span(AnalyzerAddr, 2e6);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq. Span 0x%x\n", status);
  
  
  for(IntS i=0; i<Freqs.GetSize(); i+=1)
  {
      //FloatS Frequency =  FreqStart+i*FreqStep;
      FloatS Frequency = Freqs[i];
      
      status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Frequency);
      if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
      
     for(IntS j=0; j<NumLevels; j+=1)
     {    
          Level = LevStart+j*LevStep;          
            
          status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, Level+15);
          if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
            
          RFGeneratorS RFGeneratorID = RF_GENERATOR_1;
          FloatS1D    rfFreqLevel(2);
          rfFreqLevel[0] = Frequency;
          rfFreqLevel[1] = Level;
          RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
          RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_ON);
          //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
          
          // Trigger measurement and wait for completion
         
           //TIME.Wait(200msec);
           //status = Read_max_level_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
           status = Read_marker_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
           TIME.Wait(200msec);
           
           status = Read_marker_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
           TIME.Wait(200msec);
           
        //Print collected data  

           Result = ResultPower;
           DLOG.Value(Result-Level, -25, 15, "dB", "Calfactor @ Input Level = "+ Level.GetText()  +"dB, "+(Frequency/1e9).GetText()+"GHz", bin, Test_Failed, ++TNum);
          
          OutputFile[j][0] = Level;
          OutputFile[j][1] = Result-Level;
   }
   StringS OutputFileName = "/u/jebbs/PortExpansion/PortExpansion_ModTest/Calfiles/GeneratorCal_"+(Frequency/1e9).GetText()+"GHz.txt";
   WriteSVArray(OutputFile, Headers, OutputFileName);
   RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_OFF);
  }
	return TestResult;
}

TMResultS GeneratorFixtureInputCal()
{
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = ""; 
  double ResultPower;
  FloatS Result;
  RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
  
  FloatS FreqStart = .5GHz;
  FloatS FreqStop = 13GHz;
  FloatS FreqStep = 500MHz;
  FloatS NumFreq = ((FreqStop-FreqStart)/FreqStep)+1; 
  
  FloatS1D Freqs(15);
  Freqs[0] = 900e6;
  Freqs[1] = 2.4e9;
  Freqs[2] = 5.8e9;
  Freqs[3] = 8e9;
  Freqs[4] = 8.5e9;
  Freqs[5] = 9e9;
  Freqs[6] = 10e9;
  Freqs[7] = 11e9;
  Freqs[8] = 12e9;
  Freqs[9] = 13e9;
  Freqs[10] = 14e9;
  Freqs[11] = 15e9;
  Freqs[12] = 16e9;
  Freqs[13] = 17e9;
  Freqs[14] = 18e9;

  //FloatS LevStart = 5;        //Use these values if no amplifier is used
 // FloatS LevStop  = 25;
  FloatS LevStart = -5;        //Use these values if using an external amplifier
  FloatS LevStop  = 18;
  FloatS LevStep  = .5; 
  FloatS Level = LevStart;
  FloatS NumLevSteps = ((LevStop-LevStart)/LevStep)+1; 
  
  FloatS2D OutputFile(NumLevSteps,2);
  StringS1D Headers(2);
  Headers[0] = "Set Level(dBm)";
  Headers[1] = "Calfactor(dB)";
  
  double AnalyzerMaxLevel=25;
  double AnalyzerCenterFreq;
  double ReferenceLevel = LevStop;
  int    AnalyzerAddr = 18;
  STISTATUS status;
  printf("Initializing Analyzer\n"); 
  if(!GpibInit() ) printf("ERROR: GPIB not initilized\n");
  
  status = Set_spectrum_analyzer_RBW (AnalyzerAddr, 100e3);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer RBW. Status 0x%x\n", status);
  
  status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, ReferenceLevel);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
  
  status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Freqs[0]);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
  
  Set_spectrum_analyzer_freq_span(AnalyzerAddr, 2e6);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq. Span 0x%x\n", status);

  for(IntS Module=1; Module<=2; Module+=1)
  {      
      WriteVNARelay(0);     //Sets relays to the generator/analyzer path
      WriteModuleRelay(Module-1);
     
      DLOG.Text("Please connect the module "+Module.GetText()+" input cable directly into to the spectrum analyzer\n");   
     
      IntS ConnectionMade = PromptUserForOk_NoBanner();               //Waits for user to make connection
      if(!ConnectionMade){ DLOG.Text("Program Quit by Operator\n"); 
      TestResult= TM_FAIL;
      return TestResult;}  

      for(IntS i=0; i<Freqs.GetSize(); i+=1)
      {
          FloatS Frequency =  Freqs[i];
          FloatS1D    rfFreqLevel(2);
          
          rfFreqLevel[0] = Frequency;
          rfFreqLevel[1] = LevStart;
          
          status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Frequency);
          if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
          TIME.Wait(200msec);
          
          RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
          RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_ON);
          TIME.Wait(200msec);
                  
          status = Read_max_level_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
          TIME.Wait(200msec);
          
          for(IntS j=0; j<NumLevSteps; j+=1)
          {
              Level = LevStart+j*LevStep;
              rfFreqLevel[0] = Frequency;
              rfFreqLevel[1] = Level;
              RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
         
              // Trigger measurement and wait for completion
             
               //TIME.Wait(200msec);
               //status = Read_max_level_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
               //status = Read_marker_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
               TIME.Wait(200msec);
               
               //status = Read_marker_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
               status = Read_max_level_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
               TIME.Wait(200msec);
               
            //Print collected data  

               Result = ResultPower;
               DLOG.Value(Result, -25, 30, "dBm", "Actual Input Level @ "+Level.GetText()+"dBm, "+(Frequency/1e9).GetText()+"GHz", bin, Test_Failed, ++TNum);
              
               OutputFile[j][0] = Level;
               OutputFile[j][1] = Result;
              
               if (Result>=29.5)     //Do not allow generator input to surpass 30dBm
               {
                    break;
               }
              
               
               StringS OutputFileName = "/RF_DATA/PortExpansionFiles/Calfiles/GeneratorCal_Mod"+Module.GetText()+"_"+(Frequency/1e9).GetText()+"GHz.txt";
               WriteSVArray(OutputFile, Headers, OutputFileName);
          }
          DLOG.Text("\n");
     }
       
 }
RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_OFF); 
RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
return TestResult;
}

TMResultS GeneratorFixtureOutputCal()
{
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = ""; 
  double ResultPower;
  FloatS Result;
  RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
  
  FloatS FreqStart = .5GHz;
  FloatS FreqStop = 13GHz;
  FloatS FreqStep = 500MHz;
  FloatS NumFreq = ((FreqStop-FreqStart)/FreqStep)+1; 
  
  FloatS1D Freqs(15);
  Freqs[0] = 900e6;
  Freqs[1] = 2.4e9;
  Freqs[2] = 5.8e9;
  Freqs[3] = 8e9;
  Freqs[4] = 8.5e9;
  Freqs[5] = 9e9;
  Freqs[6] = 10e9;
  Freqs[7] = 11e9;
  Freqs[8] = 12e9;
  Freqs[9] = 13e9;
  Freqs[10] = 14e9;
  Freqs[11] = 15e9;
  Freqs[12] = 16e9;
  Freqs[13] = 17e9;
  Freqs[14] = 18e9;

  //FloatS LevStart = 5;        //Use these values if no amplifier is used
 // FloatS LevStop  = 25;
  FloatS LevStart = -5;        //Use these values if using an external amplifier
  FloatS LevStop  = 18;
  FloatS LevStep  = .5; 
  FloatS Level = 0;
  FloatS NumLevSteps = ((LevStop-LevStart)/LevStep)+1; 
  
  FloatS2D OutputFile(Freqs.GetSize(),2);
  StringS1D Headers(2);
  Headers[0] = "Freq(Hz)";
  Headers[1] = "Calfactor(dB)";
  
  double AnalyzerMaxLevel=25;
  double AnalyzerCenterFreq;
  double ReferenceLevel = LevStop;
  int    AnalyzerAddr = 18;
  STISTATUS status;
  printf("Initializing Analyzer\n\n"); 
  if(!GpibInit() ) printf("ERROR: GPIB not initilized\n");
  
       status = Set_spectrum_analyzer_RBW (AnalyzerAddr, 100e3);
      if(status != STISTATUS_OK) printf("Error Setting Analyzer RBW. Status 0x%x\n", status);
      
      status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, ReferenceLevel);
      if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
      
      status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Freqs[0]);
      if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
      
      Set_spectrum_analyzer_freq_span(AnalyzerAddr, 2e6);
      if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq. Span 0x%x\n", status);
      
      DLOG.Text("Connect the spectrum analyzer to the fixture relay port labeled 'Spec An'\n");
      DLOG.Text("Connect the module 1 input cable directly to the P1 bullet\n");   
      DLOG.Text("Connect the module 2 input cable directly to the P5 bullet\n"); 
     
      IntS ConnectionMade = PromptUserForOk_NoBanner();               //Waits for user to make connection
      if(!ConnectionMade){ DLOG.Text("Program Quit by Operator\n"); 
      TestResult= TM_NOTEST;
      return TestResult;}  
  
  for(IntS Module=1; Module<=2; Module+=1)
  {      
      WriteVNARelay(0);     //Sets relays to the generator/analyzer path
      WritePortRelay(Module,1);
      
      for(IntS i=0; i<Freqs.GetSize(); i+=1)
      {
          FloatS Frequency =  Freqs[i];
          FloatS1D    rfFreqLevel(2);
          
          rfFreqLevel[0] = Frequency;
          rfFreqLevel[1] = Level;
           
          StringS CalFile = "/RF_DATA/PortExpansionFiles/Calfiles/GeneratorCal_Mod"+Module.GetText()+"_"+(Frequency/1e9).GetText()+"GHz.txt";
          FloatS ActualInputPower = FindCalFactor(Level, CalFile);
          
          status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Frequency);
          if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
          TIME.Wait(200msec);
          
          RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
          RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_ON);
          TIME.Wait(200msec);
                  
          status = Read_max_level_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
          TIME.Wait(200msec);
          
          OutputFile[i][0] = Frequency;
          rfFreqLevel[0] = Frequency;
          rfFreqLevel[1] = Level;
          RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
          
          // Trigger measurement and wait for completion
         
           //TIME.Wait(200msec);
           //status = Read_max_level_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
           //status = Read_marker_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
           TIME.Wait(200msec);
           
           //status = Read_marker_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
           status = Read_max_level_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
           TIME.Wait(200msec);
           
        //Print collected data  

           Result = ResultPower;
           DLOG.Value(Result-ActualInputPower, -15, 0, "dB", "Module "+Module.GetText()+" Fixture Output Loss @ "+(Frequency/1e9).GetText()+"GHz", bin, Test_Failed, ++TNum);          
         
          OutputFile[i][1] = Result-ActualInputPower;
          
          if (Result>=29.5)     //Do not allow generator input to surpass 30dBm
          {
                break;
          }
          
     }
       StringS OutputFileName = "/RF_DATA/PortExpansionFiles/Calfiles/FixtureOutputCableCal_Mod"+Module.GetText()+".txt";
       WriteSVArray(OutputFile, Headers, OutputFileName);
       DLOG.Text("\n");
 }
RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_OFF); 
RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
return TestResult;
}

TMResultS FixtureOutput_Cal()
{ 
    TMResultS TestResult;
    BoolM Test_Failed = false;
    UnsignedS TNum = 0;
    StringS bin = "Fail";
    StringS DatalogString = "";

    UnsignedS BRICK = 3;
    UnsignedS MUX = 1;

    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
    
    StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);
    
    FloatS1D Freqs(15);
    Freqs[0] = 900e6;
    Freqs[1] = 2.4e9;
    Freqs[2] = 5.8e9;
    Freqs[3] = 8e9;
    Freqs[4] = 8.5e9;
    Freqs[5] = 9e9;
    Freqs[6] = 10e9;
    Freqs[7] = 11e9;
    Freqs[8] = 12e9;
    Freqs[9] = 13e9;
    Freqs[10] = 14e9;
    Freqs[11] = 15e9;
    Freqs[12] = 16e9;
    Freqs[13] = 17e9;
    Freqs[14] = 18e9;
    
    FloatS Frequency;
    double Calfactor;

    StringS1D Headers(2);
    StringS OutputFileName;
    FloatS2D OutputFile(2, Freqs.GetSize());
 
    Headers[0] = "Freq(Hz)";
    Headers[1] = "Calfactor(dB)";

    FloatS LowLimit;
    FloatS HighLimit;

    ViUInt32 retCount;                      // Return count from string I/O
    ViByte buffer[255];                     // Buffer for string I/O
    
    for(IntS Module=1; Module<=2; Module+=1)
    {
        DLOG.Text("Please connect the VNA Port 1 Cable to Port "+((MATH.Pow(Module,3)-MATH.Pow(Module,2))+1).GetText()+" bullet\n"); 
        DLOG.Text("Please connect the VNA Port 2 Cable to the Spectrum Analyzer cable (analyzer end)\n");   
     
        IntS ConnectionMade = PromptUserForOk_NoBanner();               //Waits for user to make connection
        if(!ConnectionMade){ DLOG.Text("Program Quit by Operator\n"); 
        TestResult= TM_NOTEST;
        return TestResult;}  

        viPrintf(instr, (char*)"DISP:WIND1:TRAC1 ON\n"); 
        viPrintf(instr, (char*)"DISP:WIND1:TRAC2 OFF\n"); 
        
        AllDIO_Off();         
        WriteVNARelay(0);         //Sets relays for VNA path vs. spectrum analyzer
        WritePortRelay(Module, 1);
           
        viPrintf(instr, (char*)"DISP:WIND1:TRAC1:SEL\n");       //Select S21 trace 
        viPrintf(instr, (char*)"CALC:PAR:SEL 'InsertionLoss1'\n");       //Select S21 trace  
     
        OutputFileName = "FixtureOutputCableCal_Mod"+(Module).GetText(); 

        // Trigger measurement and wait for completion
        viPrintf(instr, (char*)"SENS1:SWE:MODE SING\n");
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

        //
        // Read out measurement data
        //

        viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
        retCount = NOP; 
        
        viPrintf(instr, (char*)"CALC:MARK ON\n");
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
        
        for (int i = 0; i < Freqs.GetSize(); i++)
        {  
            Frequency = Freqs[i];
            OutputFile[0][i] = Frequency;
            
            StringS viPrintInput = "CALC:MARK:X "+Frequency.GetText()+"\n";
            viPrintf(instr, (char*)((const char*)viPrintInput));
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            
            viQueryf(instr, (char*)"CALC:MARK:Y?\n", (char*)"%lf", &Calfactor);
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            
            LowLimit = -25;
            HighLimit = 5;   
            Frequency.SetPrecision(4);
            OutputFile[1][i] = Calfactor;
            DLOG.Value(Calfactor, LowLimit, HighLimit, "dB", "Fixture Module "+Module.GetText()+" Output Calfactor "+ (Frequency/1e9).GetText() + "GHz", bin, Test_Failed, ++TNum);
        }

        
        OutputFileName = SavePath+""+OutputFileName+".txt";
        WriteSVArray(OutputFile, Headers, OutputFileName);
        AllDIO_Off();      
    }

    if (Test_Failed == true)
    TestResult= TM_FAIL;    
    else
    TestResult= TM_PASS;  

    return TestResult;
}

TMResultS CMT_FixtureOutput_Cal()
{ 
    TMResultS TestResult;
    BoolM Test_Failed = false;
    UnsignedS TNum = 0;
    StringS bin = "Fail";
    StringS DatalogString = "";
    
    //Calibrate the VNA
    ViUInt32 retCount;                      // Return count from string I/O
	  ViByte buffer[255];                     // Buffer for string I/O
              /*  
    DLOG.Text("\n");
    std::string setup_cal;
    setup_cal = "Please make the following connections:\n VNA Port 1 Cable --> AutoCal Port A\n Vna Port 2 Cable --> AutoCal Port B";       
    IntS SetupCalResult = PromptUserForOk(setup_cal);
    
    if(!SetupCalResult)
    { 
        DLOG.Text("Program Quit by Operator\n"); 
        TestResult= TM_NOTEST;
        return TestResult;
    }   
    
    viPrintf(instr, "SENS1:CORR:COLL:ECAL:SOLT2 1,2\n");  //Executes full two-port calibration between the specified 2 ports
    viQueryf(instr, "*OPC?\n", "%*t");

    DLOG.Text("\n");
    std::string complete_cal;
    complete_cal = "Complete Calibration before continuing";       //This prompt is to ensure program does not continue while calibrating
    IntS CalResult = PromptUserForOk(complete_cal);
    if(!CalResult){ DLOG.Text("Program Quit by Operator\n"); 
    TestResult= TM_NOTEST;
    return TestResult;}                   
*/
    UnsignedS BRICK = 3;
    UnsignedS MUX = 1;

    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
    
    StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);
    
    FloatS1D Freqs(6);
    Freqs[0] = 900e6;
    Freqs[1] = 2.4e9;
    Freqs[2] = 5.8e9;
    Freqs[3] = 8e9;
    Freqs[4] = 8.5e9;
    Freqs[5] = 9e9;
    /*
    Freqs[6] = 10e9;
    Freqs[7] = 11e9;
    Freqs[8] = 12e9;
    Freqs[9] = 13e9;
    Freqs[10] = 14e9;
    Freqs[11] = 15e9;
    Freqs[12] = 16e9;
    Freqs[13] = 17e9;
    Freqs[14] = 18e9;
    */
    FloatS Frequency;
    double Calfactor;

    StringS1D Headers(2);
    StringS OutputFileName;
    FloatS2D OutputFile(2, Freqs.GetSize());
 
    Headers[0] = "Freq(Hz)";
    Headers[1] = "Calfactor(dB)";

    FloatS LowLimit;
    FloatS HighLimit;
    
    for(IntS Module=1; Module<=2; Module+=1)
    {
        DLOG.Text("Please connect the VNA Port 1 Cable to Port "+((MATH.Pow(Module,3)-MATH.Pow(Module,2))+1).GetText()+" bullet\n"); 
        DLOG.Text("Please connect the VNA Port 2 Cable to the Spectrum Analyzer cable (analyzer end)\n");   
        TIME.Wait(100msec);
        
        IntS ConnectionMade = PromptUserForOk_NoBanner();               //Waits for user to make connection
        if(!ConnectionMade){ DLOG.Text("Program Quit by Operator\n"); 
        TestResult= TM_NOTEST;
        return TestResult;}  

        viPrintf(instr, (char*)"CALC:PAR1:SEL\n");     //Select S21 trace  
        
        AllDIO_Off();         
        WriteVNARelay(0);         //Sets relays for VNA path vs. spectrum analyzer
        WritePortRelay(Module, 1);
                  
        OutputFileName = "FixtureOutputCableCal_Mod"+(Module).GetText(); 

        // Trigger measurement and wait for completion
        viPrintf(instr, (char*)"TRIG:SOUR BUS\n");
	      viPrintf(instr, (char*)"TRIG:SING\n");
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

        //
        // Read out measurement data
        //

        viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
        retCount = NOP; 
        
        viPrintf(instr, (char*)"CALC:MARK ON\n");
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
        
        for (int i = 0; i < Freqs.GetSize(); i++)
        {  
            Frequency = Freqs[i];
            OutputFile[0][i] = Frequency;
            
            StringS viPrintInput = "CALC:MARK:X "+Frequency.GetText()+"\n";
            viPrintf(instr, (char*)((const char*)viPrintInput));
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            
            viQueryf(instr, (char*)"CALC:MARK:Y?\n", (char*)"%lf", &Calfactor);
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            
            LowLimit = -25;
            HighLimit = 5;   
            Frequency.SetPrecision(4);
            OutputFile[1][i] = Calfactor;
            DLOG.Value(Calfactor, LowLimit, HighLimit, "dB", "Fixture Module "+Module.GetText()+" Output Calfactor "+ (Frequency/1e9).GetText() + "GHz", bin, Test_Failed, ++TNum);
        }

        
        OutputFileName = SavePath+""+OutputFileName+".txt";
        WriteSVArray(OutputFile, Headers, OutputFileName);
        AllDIO_Off();      
    }

    if (Test_Failed == true)
    TestResult= TM_FAIL;    
    else
    TestResult= TM_PASS;  

    return TestResult;
}



TMResultS GeneratorTest2Tone(FloatS Freq, FloatS Level)
{
TMResultS TestResult = TM_PASS;
      RFDIAG.SetRFSystem(RF_SYSTEM_HMM);
      RFGeneratorS RFGeneratorID = RF_GENERATOR_1;
      RF.CloseAutoCalLoadBoard();
      RF.OpenAutoCalLoadBoard();
      FloatS1D    rfFreqLevel(2);
      RF.SetAutoCalLoadBoardExternalSource(Level, Freq);
      rfFreqLevel[0] = Freq+10MHz;
      rfFreqLevel[1] = Level;
      RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
      RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_ON);
      //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);

	return TestResult;
}



TMResultS KeysightPNATest_S11(BoolS Gain)
{ 
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = "";

/*  
  UnsignedS BRICK = 3;
  UnsignedS MUX = 1;
  
  RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
  RFDIAG.SetIFFilter(BRICK, 1, RF_MSB_FILTER_LP_2400MHZ);
  RFDIAG.SetIFFilter(BRICK, 2, RF_MSB_FILTER_LP_2400MHZ); 
  RFDIAG.ProbeTestModule();
*/
  StringS1D Headers(2);
  FloatS1D S11(NOP); 
  FloatS2D OutputFile(2, NOP);

  //string Headers[2];
  //double OutputFile[NOP][2];
  Headers[0] = "Freq(Hz)";
  Headers[1] = "S11(dB)";
  
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/LimitsTest.csv";

  double Data[NOP];
	double Freq[NOP];                    // Frequency array
  
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O

/*
  RFDIAG.ResetMux (BRICK, MUX);
  BoolS isMux = RFDIAG.IsMuxValid(BRICK, MUX);
  
  RFDIAG.SetMuxInput(BRICK, MUX, RF_MUX_INPUT_A, 0.0);
  RFDIAG.SetMuxOutput(BRICK, MUX, 1, 0.0, Gain); 
*/
// Trigger measurement and wait for completion
    viPrintf(instr, (char*)"SENS1:SWE:MODE SING\n");
    viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

//
// Read out measurement data
//
    viPrintf(instr, (char*)"DISP:WIND2:TRAC1:SEL\n");       //Select S11 trace 
    viPrintf(instr, (char*)"CALC:PAR:SEL 'InputReturnLoss'\n");       //Select S11 trace 
    viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
    retCount = NOP; 
    viQueryf(instr, (char*)"CALC:X?\n", (char*)"%,#lf", &retCount, Freq);
    viQueryf(instr, (char*)"CALC:DATA? FDATA\n", (char*)"%,#lf", &retCount, Data);
 
	for (int i = 0; i < NOP; i++)
	{
     //OutputFile[i][0] = Freq[i]/1e9;
    // OutputFile[i][1] = Data[i];
     
     OutputFile[0][i] = Freq[i];
     S11[i] = Data[i];
    
    LowLimit = GetLimitFromFile(Freq[i], LimitsFile, 0);
    HighLimit = GetLimitFromFile(Freq[i], LimitsFile, 1);   
    FloatS FreqLog = Freq[i];
    DLOG.Value(Data[i], LowLimit, HighLimit, "dB", "S11 @ "+ (FreqLog/1e9).GetText() + "GHz", bin, Test_Failed, ++TNum);
	}

/*    
   StringS Amp; 
   if(!Gain)
        {Amp = "_MUXAmpOff";}
   else
        {Amp = "_MUXAmpOn";}
*/        
        
   OutputFile[1]=S11;
   //const char OutputFileName[] = SavePath+"KeysightTest.txt";
   //WriteArrayToFile(OutputFileName, OutputFile, Headers);
   //StringS OutputFileName = SavePath+"KeysightPNATest"+Amp+".txt";
   StringS OutputFileName = SavePath+"KeysightPNATest_S11.txt";
   WriteSVArray(OutputFile, Headers, OutputFileName);

  
  if (Test_Failed == true)
      TestResult= TM_FAIL;    
  else
      TestResult= TM_PASS;  
      
  
	return TestResult;
}

TMResultS KeysightPNATest(BoolS Gain)
{ 
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = "";

/*  
  UnsignedS BRICK = 3;
  UnsignedS MUX = 1;
  
  RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
  RFDIAG.SetIFFilter(BRICK, 1, RF_MSB_FILTER_LP_2400MHZ);
  RFDIAG.SetIFFilter(BRICK, 2, RF_MSB_FILTER_LP_2400MHZ); 
  RFDIAG.ProbeTestModule();
*/
  StringS1D Headers(2);
  FloatS1D S21(NOP); 
  FloatS2D OutputFile(2, NOP);

  //string Headers[2];
  //double OutputFile[NOP][2];
  Headers[0] = "Freq(Hz)";
  Headers[1] = "S21(dB)";
  
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/LimitsTest.csv";

  double Data[NOP];
	double Freq[NOP];                    // Frequency array
  
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O

/*
  RFDIAG.ResetMux (BRICK, MUX);
  BoolS isMux = RFDIAG.IsMuxValid(BRICK, MUX);
  
  RFDIAG.SetMuxInput(BRICK, MUX, RF_MUX_INPUT_A, 0.0);
  RFDIAG.SetMuxOutput(BRICK, MUX, 1, 0.0, Gain); 
*/
// Trigger measurement and wait for completion
    viPrintf(instr, (char*)"SENS1:SWE:MODE SING\n");
    viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

//
// Read out measurement data
//
    viPrintf(instr, (char*)"DISP:WIND1:TRAC1:SEL\n");       //Select S21 trace 
    viPrintf(instr, (char*)"CALC:PAR:SEL 'InsertionLoss1'\n");       //Select S21 trace 
    viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
    retCount = NOP; 
    viQueryf(instr, (char*)"CALC:X?\n", (char*)"%,#lf", &retCount, Freq);
    viQueryf(instr, (char*)"CALC:DATA? FDATA\n", (char*)"%,#lf", &retCount, Data);
 
	for (int i = 0; i < NOP; i++)
	{
     //OutputFile[i][0] = Freq[i]/1e9;
    // OutputFile[i][1] = Data[i];
     
     OutputFile[0][i] = Freq[i];
     S21[i] = Data[i];
    
    LowLimit = GetLimitFromFile(Freq[i], LimitsFile, 0);
    HighLimit = GetLimitFromFile(Freq[i], LimitsFile, 1);   
    FloatS FreqLog = Freq[i];
    DLOG.Value(Data[i], LowLimit, HighLimit, "dB", "S21 @ "+ (FreqLog/1e9).GetText() + "GHz", bin, Test_Failed, ++TNum);
	}

/*    
   StringS Amp; 
   if(!Gain)
        {Amp = "_MUXAmpOff";}
   else
        {Amp = "_MUXAmpOn";}
*/        
        
   OutputFile[1]=S21;
   //const char OutputFileName[] = SavePath+"KeysightTest.txt";
   //WriteArrayToFile(OutputFileName, OutputFile, Headers);
   //StringS OutputFileName = SavePath+"KeysightPNATest"+Amp+".txt";
   StringS OutputFileName = SavePath+"KeysightPNATest.txt";
   WriteSVArray(OutputFile, Headers, OutputFileName);

  
  if (Test_Failed == true)
      TestResult= TM_FAIL;    
  else
      TestResult= TM_PASS;  
      
  
	return TestResult;
}



//----------------------------------Here are the module test functions----------------------------------------------------------------//
TMResultS PortExpMSBBoardInfo()
{ 
    TMResultS TestResult;
    BoolM Test_Failed = false;
    UnsignedS TNum = 0;
    UnsignedS BRICK = 3;
    StringS bin = "Fail";
    StringS DatalogString = "";

    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
    
    StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x0001);
    StringS PartNum = SYSTEMDIAG.ReadPartNumber(230, 0x0001);
    StringS BoardVersion = SYSTEMDIAG.ReadBoardVersion(230, 0x0001);
    StringS BoardRevision = SYSTEMDIAG.ReadBoardRevision(230, 0x0001);

    DLOG.Text("Port Expansion MSB");
    DLOG.Text("Serial Number: " + SerialNum);
    DLOG.Text("Part Number: " + PartNum);
    DLOG.Text("Board Version: " + BoardVersion);
    DLOG.Text("Board Revision: " + BoardRevision);

    if (Test_Failed == true)
    TestResult= TM_FAIL;    
    else
    TestResult= TM_PASS;  
    return TestResult;
}

TMResultS PortExpMSBMonitors()
{ 
    TMResultS TestResult;
    BoolM Test_Failed = false;
    UnsignedS TNum = 0;
    StringS bin = "Fail";
    StringS DatalogString = "";

    FloatS LowLimit;
    FloatS HighLimit;
    //StringS LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/MSBMonitors.csv";
    StringS LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/MSBMonitors.csv";
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);

    UnsignedS BRICK = 3;
    StringS1D monNames(10);   

    monNames[0] = "PORTEXP_BRICK_P3.3V_Monitor"; 
    monNames[1] = "PORTEXP_BRICK_P2.5V_Monitor";
    monNames[2] = "PORTEXP_BRICK_P1.2V_Monitor";
    monNames[3] = "PORTEXP_BRICK_P6V_Monitor";
    monNames[4] = "PORTEXP_BRICK_N7.5V_M1_Monitor";
    monNames[5] = "PORTEXP_BRICK_N7.5V_M2_Monitor";
    monNames[6] = "PORTEXP_BRICK_N7.5V_M3_Monitor";
    monNames[7] = "PORTEXP_BRICK_N7.5V_M4_Monitor";
    monNames[8] = "PORTEXP_BRICK_ADC_Temp_Monitor";
    monNames[9] = "PORTEXP_BRICK_Temp_Monitor";
    
    StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x0);
    StringS PartNum = SYSTEMDIAG.ReadPartNumber(230, 0x0);
    StringS BoardVersion = SYSTEMDIAG.ReadBoardVersion(230, 0x0);
    StringS BoardRevision = SYSTEMDIAG.ReadBoardRevision(230, 0x0);
   
    DLOG.Text("Port Expansion MSB");
    DLOG.Text("Serial Number: " + SerialNum);
    DLOG.Text("Part Number: " + PartNum);
    DLOG.Text("Board Version: " + BoardVersion);
    DLOG.Text("Board Revision: " + BoardRevision);

    FloatS monVal(0);
    RFBrickMonitorS monitor;
    
    for (int monIndex = 0; monIndex < 10; ++monIndex)
    {
        StringS Units;
        monitor = (RFBrickMonitorS) monIndex;
        UnsignedS testID =  1000000  + monIndex;
        monVal = RFDIAG.ReadBrickMonitor(BRICK, monitor);
        
        LowLimit = GetLimitFromFile(monIndex, LimitsFile, 0);
        HighLimit = GetLimitFromFile(monIndex, LimitsFile, 1);  
        
        if(monIndex<8)
        {
            Units = "V";
        }
        else
        {
            Units = "Deg";
        }
        
        DLOG.Value(monVal, LowLimit, HighLimit, Units, monNames[monIndex], bin, Test_Failed, ++TNum); 
    }


    if (Test_Failed == true)
    TestResult= TM_FAIL;    
    else
    TestResult= TM_PASS;  
    return TestResult;
}

TMResultS MSBDigitalCheck() 
{
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
    UnsignedS BRICK = 3; 
    
    int n;
    UnsignedS tReg1;
    UnsignedS i, ii;
    i=1;

    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed       = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;
    
    DLOG.Text("");
    DLOG.Text("Testing MSB Test Registers");
    DLOG.Text("Walking 1's TEST");
    DLOG.Text(""); 
    
    for (n=0; n<16; n++)
    {
        ii = ~i;

        RFDIAG.WriteRegister(BRICK, 0x0020, i);
        
        tReg1 = RFDIAG.ReadRegister(BRICK, 0x0020);
        tReg1 = RFDIAG.ReadRegister(BRICK, 0x0020);
        BoolS Data1 = (i == tReg1);       
        DLOG.Value(IntS(Data1),1,1, "Boolean", "Test Register 1 (0x0020) "+i.GetText(), bin, Test_Failed, ++TNum); 

        i = i << 1;
    }
    

    DLOG.Text("");
    DLOG.Text("Testing MSB Test Registers");
    DLOG.Text("Walking 0's TEST");
    DLOG.Text("");    
	
    i = 1;
    for (n =0; n<16; n++)
    {
        ii = (~i & 0x0000FFFF);
               
        RFDIAG.WriteRegister(BRICK, 0x0020, ii);
                
        tReg1 = RFDIAG.ReadRegister(BRICK, 0x0020);
        BoolS Data1 = (ii == tReg1);       
        DLOG.Value(IntS(Data1),1,1, "Boolean", "Test Register 1 (0x0020)"+ ii.GetText(), bin, Test_Failed, ++TNum);     

        i = i << 1;
    }

    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of MSB Digital Tests");
    DLOG.Text("");

    return TestResult;        
}

TMResultS PortExpModuleMonitors()
{ 
    TMResultS TestResult;
    BoolM Test_Failed = false;
    UnsignedS TNum = 0;
    UnsignedS BRICK = 3;
    StringS bin = "Fail";
    StringS DatalogString = "";

    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
    
    StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);
    StringS PartNum = SYSTEMDIAG.ReadPartNumber(230, 0x11);
    StringS BoardVersion = SYSTEMDIAG.ReadBoardVersion(230, 0x11);
    StringS BoardRevision = SYSTEMDIAG.ReadBoardRevision(230, 0x11);
    
    FloatS LowLimit;
    FloatS HighLimit;

    DLOG.Text("Port Expansion Module");
    DLOG.Text("Serial Number: " + SerialNum);
    DLOG.Text("Part Number: " + PartNum);
    DLOG.Text("Board Version: " + BoardVersion);
    DLOG.Text("Board Revision: " + BoardRevision);
    

    FloatS monVal(0);

    monVal = RFDIAG.ReadMuxMonitor(BRICK, RF_MODULE_1, RF_MUX_TEMP_1);   
    DLOG.Value(monVal, 20, 50, "Deg", "RF_MUX_TEMP_1", bin, Test_Failed, ++TNum); 
    
    monVal = RFDIAG.ReadMuxMonitor(BRICK, RF_MODULE_1, RF_MUX_TEMP_2);   
    DLOG.Value(monVal, 20, 50, "Deg", "RF_MUX_TEMP_2", bin, Test_Failed, ++TNum); 
    
    monVal = RFDIAG.ReadMuxMonitor(BRICK, RF_MODULE_1, RF_MUX_HUMIDITY_1);   
    DLOG.Value(monVal, 10, 100, "%", "RF_MUX_HUMIDITY_1", bin, Test_Failed, ++TNum); 
    
    monVal = RFDIAG.ReadMuxMonitor(BRICK, RF_MODULE_1, RF_MUX_HUMIDITY_2);   
    DLOG.Value(monVal, 10, 100, "%", "RF_MUX_HUMIDITY_2", bin, Test_Failed, ++TNum); 

    if (Test_Failed == true)
    TestResult= TM_FAIL;    
    else
    TestResult= TM_PASS;  
    return TestResult;
}

TMResultS PortExpModulePathSet(IntS Module, IntS Port, BoolS Mux_Split, FloatS DSA) 
{
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
    UnsignedS BRICK = 3;

    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed       = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;
    
    RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
    RF_PORT Pins[8] = {RF_PORT_61, RF_PORT_53, RF_PORT_45, RF_PORT_37, RF_PORT_57, RF_PORT_49, RF_PORT_41, RF_PORT_33};
    RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};
    RF_MUX_MODE GainModes[3] = {RF_MUX_MUX_PATH, RF_MUX_SPLIT_PATH, RF_MUX_BYPASS};

    RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
    RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
    
    if(!Mux_Split)
    {
        RFDIAG.SetMux(BRICK, Modules[Module-1], RF_MUX_MUX_PATH, 0, Ports[Port-1], DSA, 0);   //Sets Port Exp Path
    }
    else if(Mux_Split)
    {
        BoolS1D SplitPorts(4);
        SplitPorts[Port-1] = 1;      //Port1/5
        RFDIAG.SetMux(BRICK, Modules[Module-1], RF_MUX_SPLIT_PATH, 0, SplitPorts, DSA, 0);   //Sets Port Exp Path
    }
    
    if(Port == 5)
    {
        RFDIAG.SetMuxInput(BRICK, Modules[Module-1], RF_MUX_BYPASS, 0);
    }
    
    
    //RFDIAG.SetMux(BRICK, RF_MODULE_1, RF_MUX_MUX_PATH, 0, RF_PORT_1, 0, 0);   //Sets Port Exp Path
    //RFDIAG.SetMux(BRICK, RF_MODULE_1, RF_MUX_MUX_PATH, 0, RF_PORT_1, 31.5, 0);   //Sets Port Exp Path
    //RFDIAG.SetMux(BRICK, RF_MODULE_2, RF_MUX_MUX_PATH, 0, RF_PORT_63, 0, 0);   //Sets Port Exp Path
    //RFDIAG.SetMux(BRICK, RF_MODULE_1, RF_MUX_SPLIT_PATH, 0, SplitPorts, 0, 0);   //Sets Port Exp Path
    //RFDIAG.SetMuxInput(BRICK, RF_MODULE_1, RF_MUX_BYPASS, 0);
    
    // RFDIAG.SetMuxOutputTerminated(BRICK, RF_MODULE_1, RF_PORT_1);
 /*   
   switch(Port)
   {
   
     case 5:    //Bypass Port
        RFDIAG.SetMuxInput(BRICK, Modules[Module-1], RF_MUX_BYPASS, 0);         
     break; 
     
     default:
        if(!Split_Mux)      //If Split path
        {
            SplitPorts[Port-1] = 1;          
            RFDIAG.SetMux(BRICK, Modules[Module-1], GainModes[Split_Mux], 0, SplitPorts, 0, 0);   //Sets Port Exp Path
        }
        else if(Split_Mux)      //If MUX path
        {
            RFDIAG.SetMux(BRICK, Modules[Module-1], GainModes[Split_Mux], 0, Ports[Port-1], 0, 0);   //Sets Port Exp Path
        }

    }
  */
   

    return TestResult;        
}

TMResultS PortExpModulePathSet_NathanielLoop() 
{
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
    UnsignedS BRICK = 3;

    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed       = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;
    
    RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
    RF_PORT Pins[8] = {RF_PORT_61, RF_PORT_53, RF_PORT_45, RF_PORT_37, RF_PORT_57, RF_PORT_49, RF_PORT_41, RF_PORT_33};
    RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};
    RF_MUX_MODE GainModes[3] = {RF_MUX_MUX_PATH, RF_MUX_SPLIT_PATH, RF_MUX_BYPASS};

    RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
    RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
    
    //BoolS SplitPorts[4] = {1, 0, 0, 0};
    BoolS1D SplitPorts(4);
    SplitPorts[0] = 1;      //Port1/5
    SplitPorts[1] = 0;      //Port2/6
    SplitPorts[2] = 0;      //Port3/7  
    SplitPorts[3] = 0;      //Port4/8
    
    //RFDIAG.SetMux(BRICK, RF_MODULE_1, RF_MUX_MUX_PATH, 0, RF_PORT_1, 0, 0);   //Sets Port Exp Path
    //RFDIAG.SetMux(BRICK, RF_MODULE_2, RF_MUX_MUX_PATH, 0, RF_PORT_63, 0, 0);   //Sets Port Exp Path
    
    do{
    RFDIAG.SetMux(BRICK, RF_MODULE_1, RF_MUX_SPLIT_PATH, 0, SplitPorts, 30, 0);   //Sets Port Exp Path
    }while(1);
    //RFDIAG.SetMuxInput(BRICK, RF_MODULE_1, RF_MUX_BYPASS, 0);
    
    //RFDIAG.SetMuxOutputTerminated(BRICK, RF_MODULE_1, RF_PORT_2);
   

    return TestResult;        
}

TMResultS InstallModule()
{
    TMResultS TestResult;
    DLOG.Text("\nConnect fixture cables to their appropriately labeled ports \nInstall Port Expansion Module into Test Fixture Now\n");
    TIME.Wait(150msec);
    IntS InstallModule = PromptUserForOk_NoBanner();               //Waits for user to make connection
    if(!InstallModule){ DLOG.Text("Program Quit by Operator\n"); 
    TestResult= TM_FAIL;
    return TestResult;}
    
    TestResult = TM_PASS;
    return TestResult;
}

TMResultS PortExpGain()
{ 
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = "";

  UnsignedS BRICK = 3;
  UnsignedS MUX = 1;
  
  RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
  
  StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);

  StringS1D Headers(9);
  FloatS2D OutputFile(9, NOP);
  StringS1D BPHeaders(3);
  FloatS2D BPOutputFile(3, NOP);
  FloatS1D S21(NOP); 

  Headers[0] = "Freq(Hz)";
  Headers[1] = "Port1 S21(dB)";
  Headers[2] = "Port2 S21(dB)";
  Headers[3] = "Port3 S21(dB)";
  Headers[4] = "Port4 S21(dB)";
  Headers[5] = "Port5 S21(dB)";
  Headers[6] = "Port6 S21(dB)";
  Headers[7] = "Port7 S21(dB)";
  Headers[8] = "Port8 S21(dB)";
  
  BPHeaders[0] = "Freq(Hz)";
  BPHeaders[1] = "Bypass Port1 S21(dB)";;
  BPHeaders[2] = "Bypass Port2 S21(dB)";
  
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile; 

  double Data[NOP];
	double Freq[NOP];                    // Frequency array
  
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
    
  viPrintf(instr, (char*)"DISP:WIND1:TRAC1 ON\n"); 
  viPrintf(instr, (char*)"DISP:WIND1:TRAC2 OFF\n"); 
  viPrintf(instr, (char*)"DISP:WIND1:TRAC3 OFF\n");
    
  RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
  RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};
  RF_MUX_MODE GainModes[3] = {RF_MUX_MUX_PATH, RF_MUX_SPLIT_PATH, RF_MUX_BYPASS};

  RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
        
  WriteVNARelay(1);         //Sets relays for VNA path vs. spectrum analyzer

for (IntS m=0; m<=1; m+=1)          //Split/Mux mode loop
{
    StringS AmpString;
    for (IntS j=0; j<=1; j+=1)      //Module loop
    {
       // LoadCalSet(j+1);
       LoadCalSet(j+1, 5);
        
        for (IntS p=0; p<=3; p+=1)   //Port loop
        {
           //LoadCalSet(j+1, p+1);
           
           RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
           RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
           
           //StringS CalFile = "/u/jebbs/PortExpansion/PortExpansion_ModTest/Calfiles/Port"+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(p+1)).GetText()+"_Cal.txt";
           
           viPrintf(instr, (char*)"DISP:WIND1:TRAC1:SEL\n");       //Select S21 trace 
           viPrintf(instr, (char*)"CALC:PAR:SEL 'InsertionLoss1'\n");       //Select S21 trace  
           AllPortsOff();
           WritePortRelay(j+1, p+1); 
           
           if(m==0)      //Mux path
           {
                AmpString = "MuxPath";
                RFDIAG.SetMux(BRICK, Modules[j], RF_MUX_MUX_PATH, 0, Ports[p], 0, 0);   //Sets Port Exp Path
                LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/MuxGain.csv";
           }
           else if(m!=0)        //Split path
           {
                AmpString = "SplitPath";
                BoolS1D SplitPorts(4);
                SplitPorts[p] = 1;    
                RFDIAG.SetMux(BRICK, Modules[j], RF_MUX_SPLIT_PATH, 0, SplitPorts, 0, 0);   //Sets Port Exp Path
                LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/SplitGain.csv";
           }
        // Trigger measurement and wait for completion
            viPrintf(instr, (char*)"SENS1:SWE:MODE SING\n");
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

        //
        // Read out measurement data
        //

            viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
            retCount = NOP; 
            viQueryf(instr, (char*)"CALC:X?\n", (char*)"%,#lf", &retCount, Freq);
            viQueryf(instr, (char*)"CALC:DATA? FDATA\n", (char*)"%,#lf", &retCount, Data);
         
            for (int i = 0; i < NOP; i++)
            {  
                //FloatS CalFactor = FindCalFactor(Freq[i], CalFile);
                
                OutputFile[0][i] = Freq[i];
                S21[i] = Data[i];
                //S21[i] = Data[i]-CalFactor;
                
                LowLimit = GetLimitFromFile(Freq[i], LimitsFile, 0);
                HighLimit = GetLimitFromFile(Freq[i], LimitsFile, 1);   
                FloatS FreqLog = (Freq[i])/1e9;
                FreqLog.SetPrecision(4);
                DLOG.Value(Data[i], LowLimit, HighLimit, "dB", AmpString+" Gain Port "+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(p+1)).GetText()+", "+ FreqLog.GetText() + "GHz", bin, Test_Failed, ++TNum);
            }
           
           //OutputFile[1]=S21;

           OutputFile[(MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(p+1)] = S21; 
    }
  }  

     StringS OutputFileName = SavePath+"GainTest_"+AmpString+"_"+SerialNum+".txt";         //Save output file for each gain mode
     WriteSVArray(OutputFile, Headers, OutputFileName);
}

  RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
  
for (IntS j=0; j<=1; j+=1)   //Loop for two bypass paths
{
 
   //StringS CalFile = "/u/jebbs/PortExpansion/PortExpansion_ModTest/Calfiles/BypassPort"+(j+1).GetText()+"_Cal.txt";
   LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/BypassGain.csv";
   //LoadCalSet(j+1);
   LoadCalSet(j+1, 5);
   AllPortsOff();
   WritePortRelay(j+1, 5); 
   RFDIAG.SetMuxInput(BRICK, Modules[j], RF_MUX_BYPASS, 0);
      
    // Trigger measurement and wait for completion
        viPrintf(instr, (char*)"SENS1:SWE:MODE SING\n");
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

    //
    // Read out measurement data
    //
        viPrintf(instr, (char*)"DISP:WIND1:TRAC1:SEL\n");       //Select S21 trace 
        viPrintf(instr, (char*)"CALC:PAR:SEL 'InsertionLoss1'\n");  

        viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
        retCount = NOP; 
        viQueryf(instr, (char*)"CALC:X?\n", (char*)"%,#lf", &retCount, Freq);
        viQueryf(instr, (char*)"CALC:DATA? FDATA\n", (char*)"%,#lf", &retCount, Data);
     
        for (int i = 0; i < NOP; i++)
        {  
            //FloatS CalFactor = FindCalFactor(Freq[i], CalFile);
            
            BPOutputFile[0][i] = Freq[i];
            //S21[i] = Data[i]-CalFactor;
            S21[i] = Data[i];
            
            LowLimit = GetLimitFromFile(Freq[i], LimitsFile, 0);
            HighLimit = GetLimitFromFile(Freq[i], LimitsFile, 1);   
            FloatS FreqLog = Freq[i];
            FreqLog.SetPrecision(4);
            DLOG.Value(Data[i], LowLimit, HighLimit, "dB", "Bypass "+(j+1).GetText()+" Gain @ "+ (FreqLog/1e9).GetText() + "GHz", bin, Test_Failed, ++TNum);
        }

       //OutputFile[1]=S21;

       BPOutputFile[(j+1)] = S21; 
}

     StringS BPOutputFileName = SavePath+"GainTest_BypassPaths_"+SerialNum+".txt";         //Save output file for bypass paths
     WriteSVArray(BPOutputFile, BPHeaders, BPOutputFileName);
     
     AllDIO_Off();   

if (Test_Failed == true)
TestResult= TM_FAIL;    
else
TestResult= TM_PASS;  


return TestResult;
}


TMResultS PortMuxInputReturnLoss()
{ 
TMResultS TestResult;
BoolM Test_Failed = false;
UnsignedS TNum = 0;
StringS bin = "Fail";
StringS DatalogString = "";

UnsignedS BRICK = 3;
UnsignedS MUX = 1;

  RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
  
  StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);

  StringS1D Headers(9);
  FloatS2D OutputFile(9, NOP);
  FloatS1D S11(NOP); 
  StringS1D BPHeaders(3);
  FloatS2D BPOutputFile(3, NOP);

  Headers[0] = "Freq(Hz)";
  Headers[1] = "Port1 S11(dB)";
  Headers[2] = "Port2 S11(dB)";
  Headers[3] = "Port3 S11(dB)";
  Headers[4] = "Port4 S11(dB)";
  Headers[5] = "Port5 S11(dB)";
  Headers[6] = "Port6 S11(dB)";
  Headers[7] = "Port7 S11(dB)";
  Headers[8] = "Port8 S11(dB)";
  
  BPHeaders[0] = "Freq(Hz)";
  BPHeaders[1] = "Bypass Port1 S11(dB)";
  BPHeaders[2] = "Bypass Port2 S11(dB)";

  viPrintf(instr, (char*)"DISP:WIND1:TRAC1 OFF\n"); 
  viPrintf(instr, (char*)"DISP:WIND1:TRAC2 ON\n"); 
  viPrintf(instr, (char*)"DISP:WIND1:TRAC3 OFF\n");
    
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile;

  double Data[NOP];
	double Freq[NOP];                    // Frequency array
  
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O

  RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
  RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};
  RF_MUX_MODE GainModes[3] = {RF_MUX_MUX_PATH, RF_MUX_SPLIT_PATH, RF_MUX_BYPASS};

  RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
         
  WriteVNARelay(1);         //Sets relays for VNA path vs. spectrum analyzer

for (IntS m=0; m<=1; m+=1)          //Gain mode loop (mux and split)
{

   StringS AmpString;
   
    for (IntS j=0; j<=1; j+=1)      //Module Loop
    {
      //  LoadCalSet(j+1);
      LoadCalSet(j+1, 5);
        for (IntS p=0; p<=3; p+=1)   //Port loop
        {
            //LoadCalSet(j+1, p+1);
            RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
            RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
            AllPortsOff();
            //WritePortRelay(j+1, p+1); 
            WriteModuleRelay(j); //Only set relay at the input of the module, keep the output ports terminated
            
            if(m==0)      //Mux path
            {
                AmpString = "MuxPath";
                RFDIAG.SetMux(BRICK, Modules[j], RF_MUX_MUX_PATH, 0, Ports[p], 0, 0);   //Sets Port Exp Path
                LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/MuxReturnLoss.csv";
            }
            else if(m!=0)        //Split path
            {
                AmpString = "SplitPath";
                BoolS1D SplitPorts(4);
                SplitPorts[p] = 1;    
                RFDIAG.SetMux(BRICK, Modules[j], RF_MUX_SPLIT_PATH, 0, SplitPorts, 0, 0);   //Sets Port Exp Path
                LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/SplitReturnLoss.csv";
            }
            
            RFDIAG.SetMuxOutputTerminated(BRICK, Modules[j], Ports[p]);

            // Trigger measurement and wait for completion
                viPrintf(instr, (char*)"SENS1:SWE:MODE SING\n");
                viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

            //
            // Read out measurement data
            //
                viPrintf(instr, (char*)"DISP:WIND1:TRAC2:SEL\n");       //Select S11 trace 
                viPrintf(instr, (char*)"CALC:PAR:SEL 'InputReturnLoss'\n");       //Select S11 trace 
                viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
                retCount = NOP; 
                viQueryf(instr, (char*)"CALC:X?\n", (char*)"%,#lf", &retCount, Freq);
                viQueryf(instr, (char*)"CALC:DATA? FDATA\n", (char*)"%,#lf", &retCount, Data);
             
                for (int i = 0; i < NOP; i++)
                {  
                    OutputFile[0][i] = Freq[i];
                    S11[i] = Data[i];
                    
                    //LowLimit = GetLimitFromFile(Freq[i], LimitsFile, 0);
                    HighLimit = GetLimitFromFile(Freq[i], LimitsFile, 1);   
                    FloatS FreqLog = (Freq[i])/1e9;
                    FreqLog.SetPrecision(4);
                    DLOG.Value(Data[i], -100, HighLimit, "dB", AmpString+" Input Return Loss Port "+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(p+1)).GetText()+", "+ FreqLog.GetText() + "GHz", bin, Test_Failed, ++TNum);
                }

               //OutputFile[1]=S21;

               OutputFile[(MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(p+1)] = S11; 
               //OutputFile[j+1] = S11; 
        }
        
    }
    
     StringS OutputFileName = SavePath+"InputReturnLoss_"+AmpString+"_"+SerialNum+".txt";
     WriteSVArray(OutputFile, Headers, OutputFileName);
}

  RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
  
for (IntS j=0; j<=1; j+=1)   //Loop for two bypass paths
{
   StringS BypassString;
   switch(j)
   {
       case 0:
            BypassString = "Path1";
       break;
       case 1:
            BypassString = "Path2";
       break;
   } 
  //LoadCalSet(j+1);
   LoadCalSet(j+1, 5);
   AllPortsOff();
   WritePortRelay(j+1, 5);
   RFDIAG.SetMuxInput(BRICK, Modules[j], RF_MUX_BYPASS, 0);
   LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/BypassReturnLoss.csv";
      
    // Trigger measurement and wait for completion
        viPrintf(instr, (char*)"SENS1:SWE:MODE SING\n");
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

    //
    // Read out measurement data
    //
        viPrintf(instr, (char*)"DISP:WIND1:TRAC2:SEL\n");       //Select S11 trace 
        viPrintf(instr, (char*)"CALC:PAR:SEL 'InputReturnLoss'\n");       //Select S11 trace 
        viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
        retCount = NOP; 
        viQueryf(instr, (char*)"CALC:X?\n", (char*)"%,#lf", &retCount, Freq);
        viQueryf(instr, (char*)"CALC:DATA? FDATA\n", (char*)"%,#lf", &retCount, Data);
     
        for (int i = 0; i < NOP; i++)
        {  
            BPOutputFile[0][i] = Freq[i];
            S11[i] = Data[i];
            
            //LowLimit = GetLimitFromFile(Freq[i], LimitsFile, 0);
            HighLimit = GetLimitFromFile(Freq[i], LimitsFile, 1);   
            FloatS FreqLog = Freq[i];
            FreqLog.SetPrecision(2);
            DLOG.Value(Data[i], -100, HighLimit, "dB", "Bypass "+BypassString+" Input Return Loss @ "+ (FreqLog/1e9).GetText() + "GHz", bin, Test_Failed, ++TNum);
        }

       //OutputFile[1]=S21;

       BPOutputFile[(j+1)] = S11; 
}

     StringS BPOutputFileName = SavePath+"InputReturnLoss_BypassPaths_"+SerialNum+".txt";         //Save output file for bypass paths
     WriteSVArray(BPOutputFile, BPHeaders, BPOutputFileName);
     
     AllDIO_Off();
  
  if (Test_Failed == true)
      TestResult= TM_FAIL;    
  else
      TestResult= TM_PASS;  
      
  
	return TestResult;
}

TMResultS PortMuxOutputReturnLoss()
{ 
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = "";

  UnsignedS BRICK = 3;
  UnsignedS MUX = 1;

  RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
  
  StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);

  StringS1D Headers(9);
  FloatS2D OutputFile(9, NOP);
  FloatS1D S22(NOP); 
  StringS1D BPHeaders(3);
  FloatS2D BPOutputFile(3, NOP);
  
  BPHeaders[0] = "Freq(Hz)";
  BPHeaders[1] = "Bypass Port1 S22(dB)";
  BPHeaders[2] = "Bypass Port2 S22(dB)";

  Headers[0] = "Freq(Hz)";
  Headers[1] = "Port1 S22(dB)";
  Headers[2] = "Port2 S22(dB)";
  Headers[3] = "Port3 S22(dB)";
  Headers[4] = "Port4 S22(dB)";
  Headers[5] = "Port5 S22(dB)";
  Headers[6] = "Port6 S22(dB)";
  Headers[7] = "Port7 S22(dB)";
  Headers[8] = "Port8 S22(dB)";

  viPrintf(instr, (char*)"DISP:WIND1:TRAC1 OFF\n"); 
  viPrintf(instr, (char*)"DISP:WIND1:TRAC2 OFF\n"); 
  viPrintf(instr, (char*)"DISP:WIND1:TRAC3 ON\n"); 
    
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile;

  double Data[NOP];
	double Freq[NOP];                    // Frequency array
  
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O

  RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
  RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};
  RF_MUX_MODE GainModes[3] = {RF_MUX_MUX_PATH, RF_MUX_SPLIT_PATH, RF_MUX_BYPASS};

  RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
         
  WriteVNARelay(1);         //Sets relays for VNA path vs. spectrum analyzer

for (IntS m=0; m<=1; m+=1)          //Gain mode loop (mux and split)
{

   StringS AmpString;
   
    for (IntS j=0; j<=1; j+=1)      //Module Loop
    {
      //  LoadCalSet(j+1);
      LoadCalSet(j+1, 5);
        for (IntS p=0; p<=3; p+=1)   //Port loop
        {
            //LoadCalSet(j+1, p+1);
            RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
            RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
            AllPortsOff();
            WritePortRelay(j+1, p+1); 
           // WriteModuleRelay(j); //Only set relay at the input of the module, keep the output ports terminated
            
            if(m==0)      //Mux path
            {
                AmpString = "MuxPath";
                RFDIAG.SetMux(BRICK, Modules[j], RF_MUX_MUX_PATH, 0, Ports[p], 0, 0);   //Sets Port Exp Path
                LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/MuxReturnLoss.csv";
            }
            else if(m!=0)        //Split path
            {
                AmpString = "SplitPath";
                BoolS1D SplitPorts(4);
                SplitPorts[p] = 1;    
                RFDIAG.SetMux(BRICK, Modules[j], RF_MUX_SPLIT_PATH, 0, SplitPorts, 0, 0);   //Sets Port Exp Path
                LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/SplitReturnLoss.csv";
            }
            
            //RFDIAG.SetMuxOutputTerminated(BRICK, Modules[j], Ports[p]);

            // Trigger measurement and wait for completion
                viPrintf(instr, (char*)"SENS1:SWE:MODE SING\n");
                viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

            //
            // Read out measurement data
            //
                viPrintf(instr, (char*)"DISP:WIND1:TRAC3:SEL\n");       //Select S22 trace 
                viPrintf(instr, (char*)"CALC:PAR:SEL 'OutputReturnLoss'\n");       //Select S22 trace 
                viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
                retCount = NOP; 
                viQueryf(instr, (char*)"CALC:X?\n", (char*)"%,#lf", &retCount, Freq);
                viQueryf(instr, (char*)"CALC:DATA? FDATA\n", (char*)"%,#lf", &retCount, Data);
             
                for (int i = 0; i < NOP; i++)
                {  
                    OutputFile[0][i] = Freq[i];
                    S22[i] = Data[i];
                    
                    //LowLimit = GetLimitFromFile(Freq[i], LimitsFile, 0);
                    //HighLimit = GetLimitFromFile(Freq[i], LimitsFile, 1);   
                    HighLimit = -5;  
                    FloatS FreqLog = (Freq[i])/1e9;
                    FreqLog.SetPrecision(4);
                    DLOG.Value(Data[i], -100, HighLimit, "dB", AmpString+" Output Return Loss Port "+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(p+1)).GetText()+", "+ FreqLog.GetText() + "GHz", bin, Test_Failed, ++TNum);
                }

               OutputFile[(MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(p+1)] = S22;               
        }
        
    }
    
     StringS OutputFileName = SavePath+"OutputReturnLoss_"+AmpString+"_"+SerialNum+".txt";
     WriteSVArray(OutputFile, Headers, OutputFileName);
}

  RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
  
  for (IntS j=0; j<=1; j+=1)   //Loop for two bypass paths
{
   StringS BypassString;
   switch(j)
   {
       case 0:
            BypassString = "Path1";
       break;
       case 1:
            BypassString = "Path2";
       break;
   } 
  //LoadCalSet(j+1);
   LoadCalSet(j+1, 5);
   AllPortsOff();
   WritePortRelay(j+1, 5);
   RFDIAG.SetMuxInput(BRICK, Modules[j], RF_MUX_BYPASS, 0);
   //LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/BypassReturnLoss.csv";
      
    // Trigger measurement and wait for completion
        viPrintf(instr, (char*)"SENS1:SWE:MODE SING\n");
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

    //
    // Read out measurement data
    //
        viPrintf(instr, (char*)"DISP:WIND1:TRAC3:SEL\n");       //Select S11 trace 
        viPrintf(instr, (char*)"CALC:PAR:SEL 'OutputReturnLoss'\n");       //Select S11 trace 
        viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
        retCount = NOP; 
        viQueryf(instr, (char*)"CALC:X?\n", (char*)"%,#lf", &retCount, Freq);
        viQueryf(instr, (char*)"CALC:DATA? FDATA\n", (char*)"%,#lf", &retCount, Data);
     
        for (int i = 0; i < NOP; i++)
        {  
            BPOutputFile[0][i] = Freq[i];
            S22[i] = Data[i];
            
            LowLimit = -100;
            HighLimit = -5;   
            FloatS FreqLog = Freq[i];
            FreqLog.SetPrecision(2);
            DLOG.Value(Data[i], LowLimit, HighLimit, "dB", "Bypass "+BypassString+" Output Return Loss @ "+ (FreqLog/1e9).GetText() + "GHz", bin, Test_Failed, ++TNum);
        }

       //OutputFile[1]=S21;

       BPOutputFile[(j+1)] = S22; 
}

     StringS BPOutputFileName = SavePath+"OutputReturnLoss_BypassPaths_"+SerialNum+".txt";         //Save output file for bypass paths
     WriteSVArray(BPOutputFile, BPHeaders, BPOutputFileName);
    
  AllDIO_Off();
  
  if (Test_Failed == true)
      TestResult= TM_FAIL;    
  else
      TestResult= TM_PASS;  
      
  
	return TestResult;
}

TMResultS PortExpDSATest()      //This tests only the major bits of the DSA
{ 
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = "";

  UnsignedS BRICK = 3;
  UnsignedS MUX = 1;
  
  RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
  
  StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);
  
  FloatS DSALevel = 0;
  FloatS StartLevel = 0;
  FloatS StopLevel = 31.5;
  FloatS StepLevel = .5;
  int NumSteps = int((StopLevel-StartLevel)/StepLevel)+1;
  
  FloatS1D DSAStep(7);
  DSAStep[0]=.5;
  DSAStep[1]= 1;
  DSAStep[2]= 2;
  DSAStep[3]= 4;
  DSAStep[4]= 8;
  DSAStep[5]= 16;
  DSAStep[6]= 31.5;
  
  //StringS1D Headers(NumSteps+1);
  //FloatS2D OutputFile(NumSteps+1, NOP);
  StringS1D Headers(DSAStep.GetSize()+2);
  FloatS2D OutputFile(DSAStep.GetSize()+2, NOP);
  FloatS1D S21(NOP); 
  FloatS1D RefMeasurement(NOP);

  Headers[0] = "Freq(Hz)";
  Headers[1] = "Reference";
  /*
  for(IntS i=1; i<=NumSteps; i+=1)
  {
      Headers[i] = (StartLevel+.5*(i-1)).GetText()+"dB";
  }
  */
  for(IntS i=0; i<DSAStep.GetSize(); i+=1)
  {
      FloatS HeaderString = DSAStep[i];  
      Headers[i+2] = HeaderString.GetText()+"dB";
  }
  
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/DSA.csv";

  double Data[NOP];
  double Freq[NOP];                    // Frequency array

	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
    
  viPrintf(instr, (char*)"DISP:WIND1:TRAC1 ON\n"); 
  viPrintf(instr, (char*)"DISP:WIND1:TRAC2 OFF\n");
  viPrintf(instr, (char*)"DISP:WIND1:TRAC3 OFF\n");

  RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
  RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};
  RF_MUX_MODE GainModes[3] = {RF_MUX_MUX_PATH, RF_MUX_SPLIT_PATH, RF_MUX_BYPASS};

  RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
          
  WriteVNARelay(1);         //Sets relays for VNA path vs. spectrum analyzer
 
    
for (IntS j=0; j<=1; j+=1)   //Module loop
{
    //LoadCalSet(j+1);
    LoadCalSet(j+1, 5);
    
    for (IntS i=0; i<=3; i+=1)   //Port loop
    {
       //LoadCalSet(j+1, i+1); 
       viPrintf(instr, (char*)"DISP:WIND1:TRAC1:SEL\n");       //Select S21 trace 
       viPrintf(instr, (char*)"CALC:PAR:SEL 'InsertionLoss1'\n");       //Select S21 trace
       AllPortsOff();
       WritePortRelay(j+1, i+1); 
       
       RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
       RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
       RFDIAG.SetMux(BRICK, Modules[j], RF_MUX_MUX_PATH, 0, Ports[i], 0, 0);   //Sets Port Exp Path
       RFDIAG.SetMuxOutputDSA(BRICK, Modules[j], Ports[i], 0);              //Set DSA
          
        // Trigger reference measurement and wait for completion
        viPrintf(instr, (char*)"SENS1:SWE:MODE SING\n");
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            
        //
        // Read out measurement data
        //

         viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
         retCount = NOP; 
         viQueryf(instr, (char*)"CALC:X?\n", (char*)"%,#lf", &retCount, Freq);
         viQueryf(instr, (char*)"CALC:DATA? FDATA\n", (char*)"%,#lf", &retCount, Data);
         
         for (int m = 0; m < NOP; m++)
         {  
            OutputFile[0][m] = Freq[m];
            RefMeasurement[m] = Data[m];
            
            //LowLimit = GetLimitFromFile(Freq[i], LimitsFile, 0);
            HighLimit = 10;   
            FloatS FreqLog = (Freq[m])/1e9;
            FreqLog.SetPrecision(4);
            DLOG.Value(Data[m], -100, HighLimit, "dB", "Port "+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(i+1)).GetText()+" Ref. Measurement , "+ FreqLog.GetText() + "GHz", bin, Test_Failed, ++TNum);
         }

         viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
         OutputFile[1] = RefMeasurement;

        for(IntS n=0; n<DSAStep.GetSize(); n+=1)     //DSA Step sweep
        {
            //DSALevel = StartLevel + StepLevel*n;
            DSALevel = DSAStep[n];
            RFDIAG.SetMuxOutputDSA(BRICK, Modules[j], Ports[i], DSALevel);              //Set DSA
            
            // Trigger measurement and wait for completion
            viPrintf(instr, (char*)"SENS1:SWE:MODE SING\n");
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            
            //
            // Read out measurement data
            //

             viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
             retCount = NOP; 
             viQueryf(instr, (char*)"CALC:X?\n", (char*)"%,#lf", &retCount, Freq);
             viQueryf(instr, (char*)"CALC:DATA? FDATA\n", (char*)"%,#lf", &retCount, Data);
             
             for (int m = 0; m < NOP; m++)
             {  
                //OutputFile[0][i] = Freq[i];
                FloatS Attenuation = Data[m]-OutputFile[1][m];
                S21[m] = Attenuation;
                
                //LowLimit = -.9;
                //HighLimit = -.3;   
                LowLimit = GetLimitFromFile(DSALevel, LimitsFile, 0);
                HighLimit = GetLimitFromFile(DSALevel, LimitsFile, 1);
                FloatS FreqLog = (Freq[m])/1e9;
                FreqLog.SetPrecision(4);
                DLOG.Value(Attenuation, LowLimit, HighLimit, "dB", "Port "+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(i+1)).GetText()+" Attenuation @ DSA = "+DSALevel.GetText()+"dB"+" , "+ FreqLog.GetText() + "GHz", bin, Test_Failed, ++TNum);
             }
            
             viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
             OutputFile[n+2] = S21;
         } 

        StringS OutputFileName = SavePath+"DSATest_Port"+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(i+1)).GetText()+"_"+SerialNum+".txt";         //Save output file for each gain mode
        WriteSVArray(OutputFile, Headers, OutputFileName);
    }
}  

AllDIO_Off();
if (Test_Failed == true)
TestResult= TM_FAIL;    
else
TestResult= TM_PASS;  


return TestResult;
}

TMResultS PortExpDSATest_Linearity()      //This tests all steps of the DSA
{ 
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = "";

  UnsignedS BRICK = 3;
  UnsignedS MUX = 1;
  
  RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
  
  StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);
  
  FloatS DSALevel = 0;
  FloatS StartLevel = 0;
  FloatS StopLevel = 31.5;
  FloatS StepLevel = .5;
  int NumSteps = int((StopLevel-StartLevel)/StepLevel)+1;
  
  StringS1D Headers(NumSteps+1);
  FloatS2D OutputFile(NumSteps+1, NOP);
  FloatS1D S21(NOP); 
  FloatS1D RefMeasurement(NOP);

  Headers[0] = "Freq(Hz)";
  Headers[1] = "Reference";
  
  for(IntS i=1; i<=NumSteps; i+=1)
  {
      Headers[i] = (StartLevel+.5*(i-1)).GetText()+"dB";
  }
  
  
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/DSA.csv";

  double Data[NOP];
  double Freq[NOP];                    // Frequency array

	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
    
  viPrintf(instr, (char*)"DISP:WIND1:TRAC1 ON\n"); 
  viPrintf(instr, (char*)"DISP:WIND1:TRAC2 OFF\n"); 

  RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
  RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};
  RF_MUX_MODE GainModes[3] = {RF_MUX_MUX_PATH, RF_MUX_SPLIT_PATH, RF_MUX_BYPASS};

  RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
          
  WriteVNARelay(1);         //Sets relays for VNA path vs. spectrum analyzer
 
    
for (IntS j=0; j<=1; j+=1)   //Module loop
{
//    LoadCalSet(j+1);
    
    for (IntS i=0; i<=3; i+=1)   //Port loop
    {
       LoadCalSet(j+1, i+1); 
       viPrintf(instr, (char*)"DISP:WIND1:TRAC1:SEL\n");       //Select S21 trace 
       viPrintf(instr, (char*)"CALC:PAR:SEL 'InsertionLoss1'\n");       //Select S21 trace
       AllPortsOff();
       WritePortRelay(j+1, i+1); 
       
       RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
       RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
       RFDIAG.SetMux(BRICK, Modules[j], RF_MUX_MUX_PATH, 0, Ports[i], 0, 0);   //Sets Port Exp Path
       RFDIAG.SetMuxOutputDSA(BRICK, Modules[j], Ports[i], 0);              //Set DSA
          
        // Trigger reference measurement and wait for completion
        viPrintf(instr, (char*)"SENS1:SWE:MODE SING\n");
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            
        //
        // Read out measurement data
        //

         viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
         retCount = NOP; 
         viQueryf(instr, (char*)"CALC:X?\n", (char*)"%,#lf", &retCount, Freq);
         viQueryf(instr, (char*)"CALC:DATA? FDATA\n", (char*)"%,#lf", &retCount, Data);
         
         for (int m = 0; m < NOP; m++)
         {  
            OutputFile[0][m] = Freq[m];
            RefMeasurement[m] = Data[m];
            
            //LowLimit = GetLimitFromFile(Freq[i], LimitsFile, 0);
            HighLimit = 10;   
            FloatS FreqLog = (Freq[m])/1e9;
            FreqLog.SetPrecision(4);
            DLOG.Value(Data[m], -100, HighLimit, "dB", "Port "+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(i+1)).GetText()+" Ref. Measurement , "+ FreqLog.GetText() + "GHz", bin, Test_Failed, ++TNum);
         }

         viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
         OutputFile[1] = RefMeasurement;

        for(IntS n=1; n<NumSteps; n+=1)     //DSA Step sweep
        {
            DSALevel = StartLevel + StepLevel*n;
            RFDIAG.SetMuxOutputDSA(BRICK, Modules[j], Ports[i], DSALevel);              //Set DSA
            
            // Trigger measurement and wait for completion
            viPrintf(instr, (char*)"SENS1:SWE:MODE SING\n");
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            
            //
            // Read out measurement data
            //

             viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
             retCount = NOP; 
             viQueryf(instr, (char*)"CALC:X?\n", (char*)"%,#lf", &retCount, Freq);
             viQueryf(instr, (char*)"CALC:DATA? FDATA\n", (char*)"%,#lf", &retCount, Data);
             
             for (int m = 0; m < NOP; m++)
             {  
                //OutputFile[0][i] = Freq[i];
                S21[m] = Data[m];
                
                LowLimit = -.9;
                HighLimit = -.3;   
                FloatS FreqLog = (Freq[m])/1e9;
                FreqLog.SetPrecision(4);
                DLOG.Value(Data[m]-OutputFile[n][m], LowLimit, HighLimit, "dB", "Port "+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(i+1)).GetText()+" Attenuation @ DSA = "+DSALevel.GetText()+"dB"+" , "+ FreqLog.GetText() + "GHz", bin, Test_Failed, ++TNum);
                OutputFile[n+1][m] = Data[m]-OutputFile[n][m];
             }
            
             viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
             
         } 

        StringS OutputFileName = SavePath+"DSATest_Port"+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(i+1)).GetText()+"_"+SerialNum+".txt";         //Save output file for each gain mode
        WriteSVArray(OutputFile, Headers, OutputFileName);
    }
}  

AllDIO_Off();
if (Test_Failed == true)
TestResult= TM_FAIL;    
else
TestResult= TM_PASS;  


return TestResult;
}

TMResultS PortExpDSATest_AllSteps()      //This tests all steps of the DSA
{ 
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = "";

  UnsignedS BRICK = 3;
  UnsignedS MUX = 1;
  
  RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
  
  StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);
  
  FloatS DSALevel = 0;
  FloatS StartLevel = 0;
  FloatS StopLevel = 31.5;
  FloatS StepLevel = .5;
  int NumSteps = int((StopLevel-StartLevel)/StepLevel)+1;
  
  StringS1D Headers(NumSteps+1);
  FloatS2D OutputFile(NumSteps+1, NOP);
  FloatS1D S21(NOP); 
  FloatS1D RefMeasurement(NOP);

  Headers[0] = "Freq(Hz)";
  Headers[1] = "Reference";
  
  for(IntS i=1; i<=NumSteps; i+=1)
  {
      Headers[i] = (StartLevel+.5*(i-1)).GetText()+"dB";
  }
  
  
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/DSA.csv";

  double Data[NOP];
  double Freq[NOP];                    // Frequency array

	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
    
  viPrintf(instr, (char*)"DISP:WIND1:TRAC1 ON\n"); 
  viPrintf(instr, (char*)"DISP:WIND1:TRAC2 OFF\n"); 

  RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
  RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};
  RF_MUX_MODE GainModes[3] = {RF_MUX_MUX_PATH, RF_MUX_SPLIT_PATH, RF_MUX_BYPASS};

  RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
          
  WriteVNARelay(1);         //Sets relays for VNA path vs. spectrum analyzer
 
    
for (IntS j=0; j<=1; j+=1)   //Module loop
{
//    LoadCalSet(j+1);
    
    for (IntS i=0; i<=3; i+=1)   //Port loop
    {
       LoadCalSet(j+1, i+1); 
       viPrintf(instr, (char*)"DISP:WIND1:TRAC1:SEL\n");       //Select S21 trace 
       viPrintf(instr, (char*)"CALC:PAR:SEL 'InsertionLoss1'\n");       //Select S21 trace
       AllPortsOff();
       WritePortRelay(j+1, i+1); 
       
       RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
       RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
       RFDIAG.SetMux(BRICK, Modules[j], RF_MUX_MUX_PATH, 0, Ports[i], 0, 0);   //Sets Port Exp Path
       RFDIAG.SetMuxOutputDSA(BRICK, Modules[j], Ports[i], 0);              //Set DSA
          
        // Trigger reference measurement and wait for completion
        viPrintf(instr, (char*)"SENS1:SWE:MODE SING\n");
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            
        //
        // Read out measurement data
        //

         viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
         retCount = NOP; 
         viQueryf(instr, (char*)"CALC:X?\n", (char*)"%,#lf", &retCount, Freq);
         viQueryf(instr, (char*)"CALC:DATA? FDATA\n", (char*)"%,#lf", &retCount, Data);
         
         for (int m = 0; m < NOP; m++)
         {  
            OutputFile[0][m] = Freq[m];
            RefMeasurement[m] = Data[m];
            
            //LowLimit = GetLimitFromFile(Freq[i], LimitsFile, 0);
            HighLimit = 10;   
            FloatS FreqLog = (Freq[m])/1e9;
            FreqLog.SetPrecision(4);
            DLOG.Value(Data[m], -100, HighLimit, "dB", "Port "+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(i+1)).GetText()+" Ref. Measurement , "+ FreqLog.GetText() + "GHz", bin, Test_Failed, ++TNum);
         }

         viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
         OutputFile[1] = RefMeasurement;

        for(IntS n=1; n<NumSteps; n+=1)     //DSA Step sweep
        {
            DSALevel = StartLevel + StepLevel*n;
            RFDIAG.SetMuxOutputDSA(BRICK, Modules[j], Ports[i], DSALevel);              //Set DSA
            
            // Trigger measurement and wait for completion
            viPrintf(instr, (char*)"SENS1:SWE:MODE SING\n");
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            
            //
            // Read out measurement data
            //

             viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
             retCount = NOP; 
             viQueryf(instr, (char*)"CALC:X?\n", (char*)"%,#lf", &retCount, Freq);
             viQueryf(instr, (char*)"CALC:DATA? FDATA\n", (char*)"%,#lf", &retCount, Data);
             
             for (int m = 0; m < NOP; m++)
             {  
                //OutputFile[0][i] = Freq[i];
                S21[m] = Data[m];
                
                LowLimit = -.9;
                HighLimit = -.3;   
                FloatS FreqLog = (Freq[m])/1e9;
                FreqLog.SetPrecision(4);
                DLOG.Value(Data[m]-OutputFile[n][m], LowLimit, HighLimit, "dB", "Port "+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(i+1)).GetText()+" Attenuation @ DSA = "+DSALevel.GetText()+"dB"+" , "+ FreqLog.GetText() + "GHz", bin, Test_Failed, ++TNum);
             }
            
             viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
             OutputFile[n+1] = S21;
         } 

        StringS OutputFileName = SavePath+"DSATest_Port"+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(i+1)).GetText()+"_"+SerialNum+".txt";         //Save output file for each gain mode
        WriteSVArray(OutputFile, Headers, OutputFileName);
    }
}  

AllDIO_Off();
if (Test_Failed == true)
TestResult= TM_FAIL;    
else
TestResult= TM_PASS;  


return TestResult;
}

TMResultS CMT_PortExpGain()
{ 
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = "";

  UnsignedS BRICK = 3;
  UnsignedS MUX = 1;
  
  RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
  
  StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);

  StringS1D Headers(9);
  FloatS2D OutputFile(9, NOP);
  StringS1D BPHeaders(3);
  FloatS2D BPOutputFile(3, NOP);
  FloatS1D S21(NOP); 

  Headers[0] = "Freq(Hz)";
  Headers[1] = "Port1 S21(dB)";
  Headers[2] = "Port2 S21(dB)";
  Headers[3] = "Port3 S21(dB)";
  Headers[4] = "Port4 S21(dB)";
  Headers[5] = "Port5 S21(dB)";
  Headers[6] = "Port6 S21(dB)";
  Headers[7] = "Port7 S21(dB)";
  Headers[8] = "Port8 S21(dB)";
  
  BPHeaders[0] = "Freq(Hz)";
  BPHeaders[1] = "Bypass Port1 S21(dB)";;
  BPHeaders[2] = "Bypass Port2 S21(dB)";
  
  BoolS1D SplitPorts(4);
  
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile; 

  double Data[NOP*2];
	double Freq[NOP];                    // Frequency array
  
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
    
  RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
  RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};
  RF_MUX_MODE GainModes[3] = {RF_MUX_MUX_PATH, RF_MUX_SPLIT_PATH, RF_MUX_BYPASS};

  RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
        
  WriteVNARelay(1);         //Sets relays for VNA path vs. spectrum analyzer

for (IntS m=0; m<=1; m+=1)          //Split/Mux mode loop
{
    StringS AmpString;
    for (IntS j=0; j<=1; j+=1)      //Module loop
    {
       // LoadCalSet(j+1);
       LoadCalSet_CMT(j+1, 5);
        
        for (IntS p=0; p<=3; p+=1)   //Port loop
        {
           //LoadCalSet(j+1, p+1);
           
           RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
           RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
           
           //StringS CalFile = "/u/jebbs/PortExpansion/PortExpansion_ModTest/Calfiles/Port"+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(p+1)).GetText()+"_Cal.txt";
           
        //   viPrintf(instr, "DISP:WIND1:TRAC1:SEL\n");       //Select S21 trace 
           viPrintf(instr, (char*)"CALC:PAR1:SEL\n");       //Select S21 trace  
           AllPortsOff();
           WritePortRelay(j+1, p+1); 
           
           if(m==0)      //Mux path
           {
                AmpString = "MuxPath";
                RFDIAG.SetMux(BRICK, Modules[j], RF_MUX_MUX_PATH, 0, Ports[p], 0, 0);   //Sets Port Exp Path
                LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/MuxGain.csv";
           }
           else if(m!=0)        //Split path
           {
                AmpString = "SplitPath";
                BoolS1D SplitPorts(4);
                SplitPorts[p] = 1;    
                RFDIAG.SetMux(BRICK, Modules[j], RF_MUX_SPLIT_PATH, 0, SplitPorts, 0, 0);   //Sets Port Exp Path
                LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/SplitGain.csv";
           }
        // Trigger measurement and wait for completion
            //viPrintf(instr, "SENS1:SWE:MODE SING\n");
            viPrintf(instr, (char*)"TRIG:SOUR BUS\n");
	          viPrintf(instr, (char*)"TRIG:SING\n");
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

        //
        // Read out measurement data
        //

            viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
            retCount = NOP; 
            viQueryf(instr, (char*)"SENS:FREQ:DATA?\n", (char*)"%,#lf", &retCount, Freq);
            retCount = NOP*2; 
            viQueryf(instr, (char*)"CALC:DATA:FDAT?\n", (char*)"%,#lf", &retCount, Data);
         
            for (int i = 0; i < NOP; i++)
            {  
                //FloatS CalFactor = FindCalFactor(Freq[i], CalFile);
                
                OutputFile[0][i] = Freq[i];
                S21[i] = Data[i*2];
                //S21[i] = Data[i]-CalFactor;
                
                LowLimit = GetLimitFromFile(Freq[i], LimitsFile, 0);
                HighLimit = GetLimitFromFile(Freq[i], LimitsFile, 1);   
                FloatS FreqLog = (Freq[i])/1e9;
                FreqLog.SetPrecision(4);
                DLOG.Value(Data[i*2], LowLimit, HighLimit, "dB", AmpString+" Gain Port "+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(p+1)).GetText()+", "+ FreqLog.GetText() + "GHz", bin, Test_Failed, ++TNum);
            }
           viPrintf(instr, (char*)"TRIG:SOUR INT\n"); // change trigger source back to internal
           //OutputFile[1]=S21;

           OutputFile[(MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(p+1)] = S21; 
    }
  }  

     StringS OutputFileName = SavePath+"GainTest_"+AmpString+"_"+SerialNum+".txt";         //Save output file for each gain mode
     WriteSVArray(OutputFile, Headers, OutputFileName);
}

  RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
  
for (IntS j=0; j<=1; j+=1)   //Loop for two bypass paths
{
 
   //StringS CalFile = "/u/jebbs/PortExpansion/PortExpansion_ModTest/Calfiles/BypassPort"+(j+1).GetText()+"_Cal.txt";
   LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/BypassGain.csv";
   //LoadCalSet(j+1);
   LoadCalSet_CMT(j+1, 5);
   AllPortsOff();
   WritePortRelay(j+1, 5); 
   RFDIAG.SetMuxInput(BRICK, Modules[j], RF_MUX_BYPASS, 0);
      
    // Trigger measurement and wait for completion
        //viPrintf(instr, "SENS1:SWE:MODE SING\n");
        viPrintf(instr, (char*)"TRIG:SOUR BUS\n");
	      viPrintf(instr, (char*)"TRIG:SING\n");
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

    //
    // Read out measurement data
    //
       // viPrintf(instr, "DISP:WIND1:TRAC1:SEL\n");       //Select S21 trace 
        viPrintf(instr, (char*)"CALC:PAR1:SEL\n");  

        viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
        retCount = NOP; 
        viQueryf(instr, (char*)"SENS:FREQ:DATA?\n", (char*)"%,#lf", &retCount, Freq);
        retCount = NOP*2; 
        viQueryf(instr, (char*)"CALC:DATA:FDAT?\n", (char*)"%,#lf", &retCount, Data);
     
        for (int i = 0; i < NOP; i++)
        {  
            //FloatS CalFactor = FindCalFactor(Freq[i], CalFile);
            
            BPOutputFile[0][i] = Freq[i];
            //S21[i] = Data[i]-CalFactor;
            S21[i] = Data[i*2];
            
            LowLimit = GetLimitFromFile(Freq[i], LimitsFile, 0);
            HighLimit = GetLimitFromFile(Freq[i], LimitsFile, 1);   
            FloatS FreqLog = Freq[i];
            FreqLog.SetPrecision(4);
            DLOG.Value(Data[i*2], LowLimit, HighLimit, "dB", "Bypass "+(j+1).GetText()+" Gain @ "+ (FreqLog/1e9).GetText() + "GHz", bin, Test_Failed, ++TNum);
        }

       //OutputFile[1]=S21;
       viPrintf(instr, (char*)"TRIG:SOUR INT\n"); // change trigger source back to internal 
       BPOutputFile[(j+1)] = S21; 
}
    
     StringS BPOutputFileName = SavePath+"GainTest_BypassPaths_"+SerialNum+".txt";         //Save output file for bypass paths
     WriteSVArray(BPOutputFile, BPHeaders, BPOutputFileName);
     
     AllDIO_Off();   

if (Test_Failed == true)
TestResult= TM_FAIL;    
else
TestResult= TM_PASS;  


return TestResult;
}


TMResultS CMT_InputReturnLoss()
{ 
TMResultS TestResult;
BoolM Test_Failed = false;
UnsignedS TNum = 0;
StringS bin = "Fail";
StringS DatalogString = "";

UnsignedS BRICK = 3;
UnsignedS MUX = 1;

  RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
  
  StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);

  StringS1D Headers(9);
  FloatS2D OutputFile(9, NOP);
  FloatS1D S11(NOP); 
  StringS1D BPHeaders(3);
  FloatS2D BPOutputFile(3, NOP);

  Headers[0] = "Freq(Hz)";
  Headers[1] = "Port1 S11(dB)";
  Headers[2] = "Port2 S11(dB)";
  Headers[3] = "Port3 S11(dB)";
  Headers[4] = "Port4 S11(dB)";
  Headers[5] = "Port5 S11(dB)";
  Headers[6] = "Port6 S11(dB)";
  Headers[7] = "Port7 S11(dB)";
  Headers[8] = "Port8 S11(dB)";
  
  BPHeaders[0] = "Freq(Hz)";
  BPHeaders[1] = "Bypass Port1 S11(dB)";
  BPHeaders[2] = "Bypass Port2 S11(dB)";
    
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile;

  double Data[NOP*2];
	double Freq[NOP];                    // Frequency array
  
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O

  RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
  RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};
  RF_MUX_MODE GainModes[3] = {RF_MUX_MUX_PATH, RF_MUX_SPLIT_PATH, RF_MUX_BYPASS};

  RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
         
  WriteVNARelay(1);         //Sets relays for VNA path vs. spectrum analyzer

for (IntS m=0; m<=1; m+=1)          //Gain mode loop (mux and split)
{

   StringS AmpString;
   
    for (IntS j=0; j<=1; j+=1)      //Module Loop
    {
      //  LoadCalSet(j+1);
      LoadCalSet_CMT(j+1, 5);
        for (IntS p=0; p<=3; p+=1)   //Port loop
        {
            //LoadCalSet(j+1, p+1);
            RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
            RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
            AllPortsOff();
            //WritePortRelay(j+1, p+1); 
            WriteModuleRelay(j); //Only set relay at the input of the module, keep the output ports terminated
            
            if(m==0)      //Mux path
            {
                AmpString = "MuxPath";
                RFDIAG.SetMux(BRICK, Modules[j], RF_MUX_MUX_PATH, 0, Ports[p], 0, 0);   //Sets Port Exp Path
                LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/MuxReturnLoss.csv";
            }
            else if(m!=0)        //Split path
            {
                AmpString = "SplitPath";
                BoolS1D SplitPorts(4);
                SplitPorts[p] = 1;    
                RFDIAG.SetMux(BRICK, Modules[j], RF_MUX_SPLIT_PATH, 0, SplitPorts, 0, 0);   //Sets Port Exp Path
                LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/SplitReturnLoss.csv";
            }
            
            RFDIAG.SetMuxOutputTerminated(BRICK, Modules[j], Ports[p]);

            // Trigger measurement and wait for completion
              //  viPrintf(instr, "SENS1:SWE:MODE SING\n");
                viPrintf(instr, (char*)"TRIG:SOUR BUS\n");
	              viPrintf(instr, (char*)"TRIG:SING\n");
                viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

            //
            // Read out measurement data
            //
             //   viPrintf(instr, "DISP:WIND1:TRAC2:SEL\n");       //Select S11 trace 
                viPrintf(instr, (char*)"CALC:PAR2:SEL\n");       //Select S11 trace 
                viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
                retCount = NOP; 
                viQueryf(instr, (char*)"SENS:FREQ:DATA?\n", (char*)"%,#lf", &retCount, Freq);
                retCount = NOP*2; 
                viQueryf(instr, (char*)"CALC:DATA:FDAT?\n", (char*)"%,#lf", &retCount, Data);
             
                for (int i = 0; i < NOP; i++)
                {  
                    OutputFile[0][i] = Freq[i];
                    S11[i] = Data[i*2];
                    
                    //LowLimit = GetLimitFromFile(Freq[i], LimitsFile, 0);
                    HighLimit = GetLimitFromFile(Freq[i], LimitsFile, 1);   
                    FloatS FreqLog = (Freq[i])/1e9;
                    FreqLog.SetPrecision(4);
                    DLOG.Value(Data[i*2], -100, HighLimit, "dB", AmpString+" Input Return Loss Port "+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(p+1)).GetText()+", "+ FreqLog.GetText() + "GHz", bin, Test_Failed, ++TNum);
                }

               //OutputFile[1]=S21;
                viPrintf(instr, (char*)"TRIG:SOUR INT\n"); // change trigger source back to internal 
               OutputFile[(MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(p+1)] = S11; 
               //OutputFile[j+1] = S11; 
        }
        
    }
    
     StringS OutputFileName = SavePath+"InputReturnLoss_"+AmpString+"_"+SerialNum+".txt";
     WriteSVArray(OutputFile, Headers, OutputFileName);
}

  RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
  
for (IntS j=0; j<=1; j+=1)   //Loop for two bypass paths
{
   StringS BypassString;
   switch(j)
   {
       case 0:
            BypassString = "Path1";
       break;
       case 1:
            BypassString = "Path2";
       break;
   } 
  //LoadCalSet(j+1);
   LoadCalSet_CMT(j+1, 5);
   AllPortsOff();
   WritePortRelay(j+1, 5);
  // WriteModuleRelay(j);
   RFDIAG.SetMuxInput(BRICK, Modules[j], RF_MUX_BYPASS, 0);
   LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/BypassReturnLoss.csv";
      
    // Trigger measurement and wait for completion
     //   viPrintf(instr, "SENS1:SWE:MODE SING\n");
        viPrintf(instr, (char*)"CALC:SMO:APER 5\n");
        viPrintf(instr, (char*)"TRIG:SOUR BUS\n");
	      viPrintf(instr, (char*)"TRIG:SING\n");
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

    //
    // Read out measurement data
    //
       // viPrintf(instr, "DISP:WIND1:TRAC2:SEL\n");       //Select S11 trace 
        viPrintf(instr, (char*)"CALC:PAR2:SEL\n");       //Select S11 trace 
        viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
        retCount = NOP; 
        viQueryf(instr, (char*)"SENS:FREQ:DATA?\n", (char*)"%,#lf", &retCount, Freq);
        retCount = NOP*2; 
        viQueryf(instr, (char*)"CALC:DATA:FDAT?\n", (char*)"%,#lf", &retCount, Data);
     
        for (int i = 0; i < NOP; i++)
        {  
            BPOutputFile[0][i] = Freq[i];
            S11[i] = Data[i*2];
            
            //LowLimit = GetLimitFromFile(Freq[i], LimitsFile, 0);
            HighLimit = GetLimitFromFile(Freq[i], LimitsFile, 1);   
            FloatS FreqLog = Freq[i];
            FreqLog.SetPrecision(2);
            DLOG.Value(Data[i*2], -100, HighLimit, "dB", "Bypass "+BypassString+" Input Return Loss @ "+ (FreqLog/1e9).GetText() + "GHz", bin, Test_Failed, ++TNum);
        }

       //OutputFile[1]=S21;
       viPrintf(instr, (char*)"TRIG:SOUR INT\n"); // change trigger source back to internal 
       BPOutputFile[(j+1)] = S11; 
}

     StringS BPOutputFileName = SavePath+"InputReturnLoss_BypassPaths_"+SerialNum+".txt";         //Save output file for bypass paths
     WriteSVArray(BPOutputFile, BPHeaders, BPOutputFileName);
     
     AllDIO_Off();
     	viPrintf(instr, (char*)"CALC:SMO:APER 3\n");
  
  if (Test_Failed == true)
      TestResult= TM_FAIL;    
  else
      TestResult= TM_PASS;  
      
  
	return TestResult;
}

TMResultS CMT_OutputReturnLoss()
{ 
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = "";

  UnsignedS BRICK = 3;
  UnsignedS MUX = 1;

  RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
  
  StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);

  StringS1D Headers(9);
  FloatS2D OutputFile(9, NOP);
  FloatS1D S22(NOP); 

  Headers[0] = "Freq(Hz)";
  Headers[1] = "Port1 S22(dB)";
  Headers[2] = "Port2 S22(dB)";
  Headers[3] = "Port3 S22(dB)";
  Headers[4] = "Port4 S22(dB)";
  Headers[5] = "Port5 S22(dB)";
  Headers[6] = "Port6 S22(dB)";
  Headers[7] = "Port7 S22(dB)";
  Headers[8] = "Port8 S22(dB)";
    
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile;

  double Data[NOP*2];
	double Freq[NOP];                    // Frequency array
  
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O

  RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
  RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};
  RF_MUX_MODE GainModes[3] = {RF_MUX_MUX_PATH, RF_MUX_SPLIT_PATH, RF_MUX_BYPASS};

  RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
         
  WriteVNARelay(1);         //Sets relays for VNA path vs. spectrum analyzer

for (IntS m=0; m<1; m+=1)          //Gain mode loop (mux only for output return loss)
{

   StringS AmpString;
   
    for (IntS j=0; j<=1; j+=1)      //Module Loop
    {
      //  LoadCalSet(j+1);
      LoadCalSet_CMT(j+1, 5);
        for (IntS p=0; p<=3; p+=1)   //Port loop
        {
            //LoadCalSet(j+1, p+1);
            RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
            RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
            //AllPortsOff();
            WritePortRelay(j+1, p+1); 
            
            
            if(m==0)      //Mux path
            {
                AmpString = "MuxPath";
                RFDIAG.SetMux(BRICK, Modules[j], RF_MUX_MUX_PATH, 0, Ports[p], 0, 0);   //Sets Port Exp Path
                LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/MuxReturnLoss.csv";
            }
            else if(m!=0)        //Split path
            {
                AmpString = "SplitPath";
                BoolS1D SplitPorts(4);
                SplitPorts[p] = 1;    
                RFDIAG.SetMux(BRICK, Modules[j], RF_MUX_SPLIT_PATH, 0, SplitPorts, 0, 0);   //Sets Port Exp Path
                LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/SplitReturnLoss.csv";
            }
            
            RFDIAG.SetMuxOutputTerminated(BRICK, Modules[j], Ports[p]);

            // Trigger measurement and wait for completion
                viPrintf(instr, (char*)"TRIG:SOUR BUS\n");
	              viPrintf(instr, (char*)"TRIG:SING\n");
                viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

            //
            // Read out measurement data
            //
                viPrintf(instr, (char*)"CALC:PAR3:SEL\n");       //Select S22 trace 
                viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
                retCount = NOP; 
                viQueryf(instr, (char*)"SENS:FREQ:DATA?\n", (char*)"%,#lf", &retCount, Freq);
                retCount = NOP*2; 
                viQueryf(instr, (char*)"CALC:DATA:FDAT?\n", (char*)"%,#lf", &retCount, Data);
             
                for (int i = 0; i < NOP; i++)
                {  
                    OutputFile[0][i] = Freq[i];
                    S22[i] = Data[i*2];
                    
                    //LowLimit = GetLimitFromFile(Freq[i], LimitsFile, 0);
                    HighLimit = GetLimitFromFile(Freq[i], LimitsFile, 1);   
                    FloatS FreqLog = (Freq[i])/1e9;
                    FreqLog.SetPrecision(4);
                    DLOG.Value(Data[i*2], -100, HighLimit, "dB", AmpString+" Output Return Loss Port "+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(p+1)).GetText()+", "+ FreqLog.GetText() + "GHz", bin, Test_Failed, ++TNum);
                }

               //OutputFile[1]=S21;
                viPrintf(instr, (char*)"TRIG:SOUR INT\n"); // change trigger source back to internal 
               OutputFile[(MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(p+1)] = S22; 
               //OutputFile[j+1] = S11; 
        }
        
    }
    
     StringS OutputFileName = SavePath+"OutputReturnLoss_"+AmpString+"_"+SerialNum+".txt";
     WriteSVArray(OutputFile, Headers, OutputFileName);
}

  RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
     
  AllDIO_Off();
 	viPrintf(instr, (char*)"CALC:SMO:APER 3\n");
  
  if (Test_Failed == true)
      TestResult= TM_FAIL;    
  else
      TestResult= TM_PASS;  
      
  
	return TestResult;
}

TMResultS CMT_DSATest()      //This tests only the major bits of the DSA
{ 
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = "";

  UnsignedS BRICK = 3;
  UnsignedS MUX = 1;
  
  RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
  
  StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);
  
  FloatS DSALevel = 0;
  FloatS StartLevel = 0;
  FloatS StopLevel = 31.5;
  FloatS StepLevel = .5;
  int NumSteps = int((StopLevel-StartLevel)/StepLevel)+1;
  
  FloatS1D DSAStep(7);
  DSAStep[0]=.5;
  DSAStep[1]= 1;
  DSAStep[2]= 2;
  DSAStep[3]= 4;
  DSAStep[4]= 8;
  DSAStep[5]= 16;
  DSAStep[6]= 31.5;
  
  //StringS1D Headers(NumSteps+1);
  //FloatS2D OutputFile(NumSteps+1, NOP);
  StringS1D Headers(DSAStep.GetSize()+2);
  FloatS2D OutputFile(DSAStep.GetSize()+2, NOP);
  FloatS1D S21(NOP); 
  FloatS1D RefMeasurement(NOP);

  Headers[0] = "Freq(Hz)";
  Headers[1] = "Reference";
  /*
  for(IntS i=1; i<=NumSteps; i+=1)
  {
      Headers[i] = (StartLevel+.5*(i-1)).GetText()+"dB";
  }
  */
  for(IntS i=0; i<DSAStep.GetSize(); i+=1)
  {
      FloatS HeaderString = DSAStep[i];  
      Headers[i+2] = HeaderString.GetText()+"dB";
  }
  
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/DSA.csv";

  double Data[NOP*2];
  double Freq[NOP];                    // Frequency array

	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
    
//  viPrintf(instr, "DISP:WIND1:TRAC1 ON\n"); 
//  viPrintf(instr, "DISP:WIND1:TRAC2 OFF\n"); 

  RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
  RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};
  RF_MUX_MODE GainModes[3] = {RF_MUX_MUX_PATH, RF_MUX_SPLIT_PATH, RF_MUX_BYPASS};

  RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
          
  WriteVNARelay(1);         //Sets relays for VNA path vs. spectrum analyzer
 
    
for (IntS j=0; j<=1; j+=1)   //Module loop
{
    //LoadCalSet(j+1);
    LoadCalSet_CMT(j+1, 5);
    
    for (IntS i=0; i<=3; i+=1)   //Port loop
    {
       //LoadCalSet(j+1, i+1); 
  //     viPrintf(instr, "DISP:WIND1:TRAC1:SEL\n");       //Select S21 trace 
       viPrintf(instr, (char*)"CALC:PAR1:SEL\n");       //Select S21 trace
       AllPortsOff();
       WritePortRelay(j+1, i+1); 
       
       RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
       RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2
       RFDIAG.SetMux(BRICK, Modules[j], RF_MUX_MUX_PATH, 0, Ports[i], 0, 0);   //Sets Port Exp Path
       RFDIAG.SetMuxOutputDSA(BRICK, Modules[j], Ports[i], 0);              //Set DSA
          
        // Trigger reference measurement and wait for completion
     //   viPrintf(instr, "SENS1:SWE:MODE SING\n");
        viPrintf(instr, (char*)"TRIG:SOUR BUS\n");
	      viPrintf(instr, (char*)"TRIG:SING\n");
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            
        //
        // Read out measurement data
        //

         viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
         retCount = NOP; 
         viQueryf(instr, (char*)"SENS:FREQ:DATA?\n", (char*)"%,#lf", &retCount, Freq);
         retCount = NOP*2; 
         viQueryf(instr, (char*)"CALC:DATA:FDAT?\n", (char*)"%,#lf", &retCount, Data);
         
         for (int m = 0; m < NOP; m++)
         {  
            OutputFile[0][m] = Freq[m];
            RefMeasurement[m] = Data[m*2];
            
            //LowLimit = GetLimitFromFile(Freq[i], LimitsFile, 0);
            HighLimit = 10;   
            FloatS FreqLog = (Freq[m])/1e9;
            FreqLog.SetPrecision(4);
            DLOG.Value(Data[m*2], -100, HighLimit, "dB", "Port "+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(i+1)).GetText()+" Ref. Measurement , "+ FreqLog.GetText() + "GHz", bin, Test_Failed, ++TNum);
         }

         viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
         OutputFile[1] = RefMeasurement;

        for(IntS n=0; n<DSAStep.GetSize(); n+=1)     //DSA Step sweep
        {
            //DSALevel = StartLevel + StepLevel*n;
            DSALevel = DSAStep[n];
            RFDIAG.SetMuxOutputDSA(BRICK, Modules[j], Ports[i], DSALevel);              //Set DSA
            
            // Trigger measurement and wait for completion
          //  viPrintf(instr, "SENS1:SWE:MODE SING\n");
            viPrintf(instr, (char*)"TRIG:SOUR BUS\n");
	          viPrintf(instr, (char*)"TRIG:SING\n");
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            
            //
            // Read out measurement data
            //

             viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
             retCount = NOP; 
             viQueryf(instr, (char*)"SENS:FREQ:DATA?\n", (char*)"%,#lf", &retCount, Freq);
             retCount = NOP*2; 
             viQueryf(instr, (char*)"CALC:DATA:FDAT?\n", (char*)"%,#lf", &retCount, Data);
             
             for (int m = 0; m < NOP; m++)
             {  
                //OutputFile[0][i] = Freq[i];
                FloatS Attenuation = Data[m*2]-OutputFile[1][m];
                S21[m] = Attenuation;
                
                //LowLimit = -.9;
                //HighLimit = -.3;   
                LowLimit = GetLimitFromFile(DSALevel, LimitsFile, 0);
                HighLimit = GetLimitFromFile(DSALevel, LimitsFile, 1);
                FloatS FreqLog = (Freq[m])/1e9;
                FreqLog.SetPrecision(4);
                DLOG.Value(Attenuation, LowLimit, HighLimit, "dB", "Port "+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(i+1)).GetText()+" Attenuation @ DSA = "+DSALevel.GetText()+"dB"+" , "+ FreqLog.GetText() + "GHz", bin, Test_Failed, ++TNum);
             }
             viPrintf(instr, (char*)"TRIG:SOUR INT\n"); // change trigger source back to internal
             viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
             OutputFile[n+2] = S21;
         } 

        StringS OutputFileName = SavePath+"DSATest_Port"+((MATH.Pow(j+1,3)-MATH.Pow(j+1,2))+(i+1)).GetText()+"_"+SerialNum+".txt";         //Save output file for each gain mode
        WriteSVArray(OutputFile, Headers, OutputFileName);
    }
}  

AllDIO_Off();
if (Test_Failed == true)
TestResult= TM_FAIL;    
else
TestResult= TM_PASS;  


return TestResult;
}

TMResultS CMT_Isolation()
{ 
    TMResultS TestResult;
    BoolM Test_Failed = false;
    UnsignedS TNum = 0;
    StringS bin = "Fail";
    StringS DatalogString = "";
    FloatS DSA = 0;
    BoolS Split_Mux = 0;

    UnsignedS BRICK = 3;
    UnsignedS MUX = 1;
    
    StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);

    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);

    StringS1D Headers(2);
    StringS OutputFileName;
    FloatS2D OutputFile(2,NOP);
    FloatS1D S21(NOP); 

    Headers[0] = "Freq(Hz)";
    Headers[1] = "S21(dB)";

    FloatS LowLimit;
    FloatS HighLimit;
    StringS LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/LimitsTest.csv";

    double Data[NOP*2];
    double Freq[NOP];                    // Frequency array

    ViUInt32 retCount;                      // Return count from string I/O
    ViByte buffer[255];                     // Buffer for string I/O

 //   viPrintf(instr, "DISP:WIND1:TRAC1 ON\n"); 
 //   viPrintf(instr, "DISP:WIND1:TRAC2 OFF\n"); 
    viPrintf(instr, (char*)"DISP:WIND:TRAC1:Y:RLEV -70\n");       //Lowers the reference level
    
    AllDIO_Off();
    WriteVNARelay(1);         //Sets relays for VNA path vs. spectrum analyzer
    
    RF32AutoCal_DIO IOCard;
    IOCard.ConnectDevice("/dev/usb/hiddev%d");
    IOCard.Open();
    
    IntS MeasModule;
    IntS SrcPort = 1;
    IntS MeasPort = 2;
    
    for(IntS SrcModule = 1; SrcModule<=2; SrcModule+=1)    
    {    
        MeasModule = SrcModule;
        LoadCalSet_CMT(MeasModule, 5);
        int DIOPort = 0;
        int value = 0; 
        
          
          if (SrcModule == 1)           
          {
               IOCard.Write(5, 0); //Choose DIO port and on/off value 
          }
          if (SrcModule == 2)             //If module = 1, relays switch to first half of port exp module
          { 
               IOCard.Write(5, 1); //Choose DIO port and on/off value
          }      
          if (MeasModule == 1)              
          {
               IOCard.Write(6, 0); //Choose DIO port and on/off value
          }
          
          if (MeasModule == 2) 
          {
               IOCard.Write(6, 1); //Choose DIO port and on/off value
          }
          if (MeasModule == 1 && MeasPort == 1)           //This section controls the relay for the first half of the port expansion module
          {
            DIOPort = 0;
            value = 1;
          }
          if (MeasModule == 1 && MeasPort == 2) 
          {
            DIOPort = 0;
            value = 2;
          }
          if (MeasModule == 1 && MeasPort == 3) 
          {
            DIOPort = 0;
            value = 4;
          }
          if (MeasModule == 1 && MeasPort == 4) 
          {
            DIOPort = 0;
            value = 8;
          }
          if (MeasModule == 1 && MeasPort == 5) 
          {
            DIOPort = 1;
            value = 1;
          }
          
          if (MeasModule == 2 && MeasPort == 1)           //This section controls the relay for the second half of the port expansion module
          {
            DIOPort = 1;
            value = 4;
          }
          if (MeasModule == 2 && MeasPort == 2) 
          {
            DIOPort = 1;
            value = 8;
          }
          if (MeasModule == 2 && MeasPort == 3) 
          {
            DIOPort = 2;
            value = 1;
          }
          if (MeasModule == 2 && MeasPort == 4) 
          {
            DIOPort = 2;
            value = 2;
          }
          if (MeasModule == 2 && MeasPort == 5) 
          {
            DIOPort = 2;
            value = 4;
          }

          IOCard.Write(DIOPort, value); 
          

        //viPrintf(instr, "DISP:WIND1:TRAC1:FEED 'MyMeas'\n"); 

        RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
        RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};
        RF_MUX_MODE GainModes[3] = {RF_MUX_SPLIT_PATH, RF_MUX_MUX_PATH, RF_MUX_BYPASS};

        RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
        RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2

        StringS AmpString;
           
  //      viPrintf(instr, "DISP:WIND1:TRAC1:SEL\n");       //Select S21 trace 
        viPrintf(instr, (char*)"CALC:PAR1:SEL\n");       //Select S21 trace  
    for(IntS M=0; M<=1; M+=1)
    {
        Split_Mux = !Split_Mux;
        for(IntS D=0; D<=1; D+=1)
        {
            switch(D)
            {
                case 0:
                    DSA = 0;
                break;
                case 1:
                    DSA = 31.5;
                break;
            }
           switch(SrcPort)
           {
           
             case 5:    //Bypass Port
                RFDIAG.SetMuxInput(BRICK, Modules[SrcModule-1], RF_MUX_BYPASS, 0);
                OutputFileName = "GainTest_BypassPort"+(SrcModule).GetText();         
             break; 
             
             default:
                if(!Split_Mux)      //If Split path
                {
                    BoolS1D SplitPorts(4);
    
                    SplitPorts[SrcPort-1] = 1;
                    AmpString = "SplitPath";
                    RFDIAG.SetMux(BRICK, Modules[SrcModule-1], GainModes[Split_Mux], 0, SplitPorts, DSA, 0);   //Sets Port Exp Path
                    RFDIAG.SetMuxOutputTerminated(BRICK, Modules[MeasModule-1], Ports[MeasPort-1]); //Terminates a single port. Output dsa will be set to 31.75dBm
                }
                else if(Split_Mux)      //If MUX path
                {
                    AmpString = "MuxPath";
                    RFDIAG.SetMux(BRICK, Modules[SrcModule-1], GainModes[Split_Mux], 0, Ports[SrcPort-1], DSA, 0);   //Sets Port Exp Path
                    RFDIAG.SetMuxOutputTerminated(BRICK, Modules[MeasModule-1], Ports[MeasPort-1]);  //Terminates a single port. Output dsa will be set to 31.75dBm
                   // RFDIAG.SetMux(BRICK, RF_MODULE_5, RF_MUX_MUX_PATH, 0, RF_PORT_1, 0, 0);   //Sets Port Exp Path
                }

                 OutputFileName = "Isolation_"+AmpString+"_Port"+((MATH.Pow(SrcModule,3)-MATH.Pow(SrcModule,2))+SrcPort).GetText()+"toPort"+((MATH.Pow(MeasModule,3)-MATH.Pow(MeasModule,2))+MeasPort).GetText()+"_DSA"+DSA.GetText()+"_"+SerialNum+".txt"; 
               //OutputFileName = "Isolation_"+AmpString+"_Port"+((MATH.Pow(SrcModule,3)-MATH.Pow(SrcModule,2))+SrcPort).GetText()+"toPort"+((MATH.Pow(MeasModule,3)-MATH.Pow(MeasModule,2))+MeasPort).GetText()+"_DSA"+DSA.GetText()+"_"+SerialNum+".s2p"; 
            }
            // Trigger measurement and wait for completion
          //  viPrintf(instr, "SENS1:SWE:MODE SING\n");
             viPrintf(instr, (char*)"TRIG:SOUR BUS\n");
	           viPrintf(instr, (char*)"TRIG:SING\n");
             viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

            //
            // Read out measurement data
            //

            viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
            retCount = NOP; 
            viQueryf(instr, (char*)"SENS:FREQ:DATA?\n", (char*)"%,#lf", &retCount, Freq);
            retCount = NOP*2; 
            viQueryf(instr, (char*)"CALC:DATA:FDAT?\n", (char*)"%,#lf", &retCount, Data);

            for (int i = 0; i < NOP; i++)
            {  
                OutputFile[0][i] = Freq[i];
                OutputFile[1][i] = Data[i*2];
                
                LowLimit = -200;
                HighLimit = -70;  
                
                FloatS FreqLog = (Freq[i])/1e9;
                FreqLog.SetPrecision(4);
                DLOG.Value(Data[i*2], LowLimit, HighLimit, "dB", AmpString+" Isolation Port "+((MATH.Pow(SrcModule,3)-MATH.Pow(SrcModule,2))+SrcPort).GetText()+" to Port "+((MATH.Pow(MeasModule,3)-MATH.Pow(MeasModule,2))+MeasPort).GetText()+", DSA="+DSA.GetText()+" , "+ FreqLog.GetText() + "GHz", bin, Test_Failed, ++TNum);
            }
            
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            
           // viPrintf(instr, "MMEM:STOR:TRAC:FORM:SNP DB\n");
            //viPrintf(instr, "CALC:DATA:SNP:PORTs:Save '1,2', 'F:\\PortExpModuleData\\"+OutputFileName+".s2p'\n");
            //viPrintf(instr, "CALC:DATA:SNP:PORTs:Save '1,2', 'E:\\PortExpModuleData\\"+OutputFileName+".s2p'\n");
           // viPrintf(instr, "CALC:DATA:SNP:PORTs:Save '1,2', 'G:\\PortExpModuleData\\"+OutputFileName+".s2p'\n");
          //  viQueryf(instr, "*OPC?\n", "%*t");
            
            viPrintf(instr, (char*)"TRIG:SOUR INT\n"); // change trigger source back to internal
            //OutputFile[1] = S21; 
            OutputFileName = SavePath+OutputFileName;
            WriteSVArray(OutputFile, Headers, OutputFileName);
        }
    }

        AllDIO_Off();
}    
    if (Test_Failed == true)
    TestResult= TM_FAIL;    
    else
    TestResult= TM_PASS;  

    return TestResult;
}

TMResultS CMT_Isolation_SinglePort(IntS SrcModule, IntS SrcPort, IntS MeasModule, IntS MeasPort)
{ 
    TMResultS TestResult;
    BoolM Test_Failed = false;
    UnsignedS TNum = 0;
    StringS bin = "Fail";
    StringS DatalogString = "";
    FloatS DSA = 0;
    BoolS Split_Mux = 0;

    UnsignedS BRICK = 3;
    UnsignedS MUX = 1;
    
    StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);

    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);

    StringS1D Headers(2);
    StringS OutputFileName;
    FloatS2D OutputFile(2,NOP);
    FloatS1D S21(NOP); 
    
    BoolS1D SplitPorts(4);

    Headers[0] = "Freq(Hz)";
    Headers[1] = "S21(dB)";

    FloatS LowLimit;
    FloatS HighLimit;
    StringS LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/LimitsTest.csv";

    double Data[NOP*2];
    double Freq[NOP];                    // Frequency array

    ViUInt32 retCount;                      // Return count from string I/O
    ViByte buffer[255];                     // Buffer for string I/O

 //   viPrintf(instr, "DISP:WIND1:TRAC1 ON\n"); 
 //   viPrintf(instr, "DISP:WIND1:TRAC2 OFF\n"); 
    viPrintf(instr, (char*)"DISP:WIND:TRAC1:Y:RLEV -70\n");       //Lowers the reference level
    
    AllDIO_Off();
    WriteVNARelay(1);         //Sets relays for VNA path vs. spectrum analyzer
    
    RF32AutoCal_DIO IOCard;
    IOCard.ConnectDevice("/dev/usb/hiddev%d");
    IOCard.Open();
      
        LoadCalSet_CMT(MeasModule, 1);
        int DIOPort = 0;
        int value = 0; 
        
          if (SrcModule == 1)           
          {
               IOCard.Write(5, 0); //Choose DIO port and on/off value 
          }
          if (SrcModule == 2)             //If module = 1, relays switch to first half of port exp module
          { 
               IOCard.Write(5, 1); //Choose DIO port and on/off value
          }      
          if (MeasModule == 1)              
          {
               IOCard.Write(6, 0); //Choose DIO port and on/off value
          }
          
          if (MeasModule == 2) 
          {
               IOCard.Write(6, 1); //Choose DIO port and on/off value
          }
          if (MeasModule == 1 && MeasPort == 1)           //This section controls the relay for the first half of the port expansion module
          {
            DIOPort = 0;
            value = 1;
          }
          if (MeasModule == 1 && MeasPort == 2) 
          {
            DIOPort = 0;
            value = 2;
          }
          if (MeasModule == 1 && MeasPort == 3) 
          {
            DIOPort = 0;
            value = 4;
          }
          if (MeasModule == 1 && MeasPort == 4) 
          {
            DIOPort = 0;
            value = 8;
          }
          if (MeasModule == 1 && MeasPort == 5) 
          {
            DIOPort = 1;
            value = 1;
          }
          
          if (MeasModule == 2 && MeasPort == 1)           //This section controls the relay for the second half of the port expansion module
          {
            DIOPort = 1;
            value = 4;
          }
          if (MeasModule == 2 && MeasPort == 2) 
          {
            DIOPort = 1;
            value = 8;
          }
          if (MeasModule == 2 && MeasPort == 3) 
          {
            DIOPort = 2;
            value = 1;
          }
          if (MeasModule == 2 && MeasPort == 4) 
          {
            DIOPort = 2;
            value = 2;
          }
          if (MeasModule == 2 && MeasPort == 5) 
          {
            DIOPort = 2;
            value = 4;
          }

          IOCard.Write(DIOPort, value); 
          

        //viPrintf(instr, "DISP:WIND1:TRAC1:FEED 'MyMeas'\n"); 

        RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
        RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};
        RF_MUX_MODE GainModes[3] = {RF_MUX_SPLIT_PATH, RF_MUX_MUX_PATH, RF_MUX_BYPASS};

        RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
        RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2

        StringS AmpString;
           
  //      viPrintf(instr, "DISP:WIND1:TRAC1:SEL\n");       //Select S21 trace 
        viPrintf(instr, (char*)"CALC:PAR1:SEL\n");       //Select S21 trace  
    for(IntS M=0; M<=1; M+=1)
    {
        Split_Mux = !Split_Mux;
        for(IntS D=0; D<=1; D+=1)
        {
            switch(D)
            {
                case 0:
                    DSA = 0;
                break;
                case 1:
                    DSA = 31.5;
                break;
            }
           switch(SrcPort)
           {
           
             case 5:    //Bypass Port
                RFDIAG.SetMuxInput(BRICK, Modules[SrcModule-1], RF_MUX_BYPASS, 0);
                OutputFileName = "GainTest_BypassPort"+(SrcModule).GetText();         
             break; 
             
             default:
                if(!Split_Mux)      //If Split path
                {
                    SplitPorts[0] = 0;      //Port1/5
                    SplitPorts[1] = 0;      //Port2/6
                    SplitPorts[2] = 0;      //Port3/7  
                    SplitPorts[3] = 0;      //Port4/8
    
                    SplitPorts[SrcPort-1] = 1;
                    AmpString = "SplitPath";
                    RFDIAG.SetMux(BRICK, Modules[SrcModule-1], GainModes[Split_Mux], 0, SplitPorts, DSA, 0);   //Sets Port Exp Path
                    RFDIAG.SetMuxOutputTerminated(BRICK, Modules[MeasModule-1], Ports[MeasPort-1]); //Terminates a single port. Output dsa will be set to 31.75dBm
                }
                else if(Split_Mux)      //If MUX path
                {
                    AmpString = "MuxPath";
                    RFDIAG.SetMux(BRICK, Modules[SrcModule-1], GainModes[Split_Mux], 0, Ports[SrcPort-1], DSA, 0);   //Sets Port Exp Path
                    RFDIAG.SetMuxOutputTerminated(BRICK, Modules[MeasModule-1], Ports[MeasPort-1]);  //Terminates a single port. Output dsa will be set to 31.75dBm
                   // RFDIAG.SetMux(BRICK, RF_MODULE_5, RF_MUX_MUX_PATH, 0, RF_PORT_1, 0, 0);   //Sets Port Exp Path
                }

                OutputFileName = "Isolation_"+AmpString+"_Port"+((MATH.Pow(SrcModule,3)-MATH.Pow(SrcModule,2))+SrcPort).GetText()+"toPort"+((MATH.Pow(MeasModule,3)-MATH.Pow(MeasModule,2))+MeasPort).GetText()+"_DSA"+DSA.GetText()+"_"+SerialNum+".txt"; 
               //OutputFileName = "Isolation_"+AmpString+"_Port"+((MATH.Pow(SrcModule,3)-MATH.Pow(SrcModule,2))+SrcPort).GetText()+"toPort"+((MATH.Pow(MeasModule,3)-MATH.Pow(MeasModule,2))+MeasPort).GetText()+"_DSA"+DSA.GetText()+"_"+SerialNum+".s2p"; 
            }
            // Trigger measurement and wait for completion
          //  viPrintf(instr, "SENS1:SWE:MODE SING\n");
             viPrintf(instr, (char*)"TRIG:SOUR BUS\n");
	           viPrintf(instr, (char*)"TRIG:SING\n");
             viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

            //
            // Read out measurement data
            //

            viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
            retCount = NOP; 
            viQueryf(instr, (char*)"SENS:FREQ:DATA?\n", (char*)"%,#lf", &retCount, Freq);
            retCount = NOP*2; 
            viQueryf(instr, (char*)"CALC:DATA:FDAT?\n", (char*)"%,#lf", &retCount, Data);

            for (int i = 0; i < NOP; i++)
            {  
                OutputFile[0][i] = Freq[i];
                OutputFile[1][i] = Data[i*2];
                
                LowLimit = -200;
                HighLimit = -55;  
                
                FloatS FreqLog = (Freq[i])/1e9;
                FreqLog.SetPrecision(4);
                DLOG.Value(Data[i*2], LowLimit, HighLimit, "dB", AmpString+" Isolation Port "+((MATH.Pow(SrcModule,3)-MATH.Pow(SrcModule,2))+SrcPort).GetText()+" to Port "+((MATH.Pow(MeasModule,3)-MATH.Pow(MeasModule,2))+MeasPort).GetText()+", DSA="+DSA.GetText()+" , "+ FreqLog.GetText() + "GHz", bin, Test_Failed, ++TNum);
            }
            
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            
           // viPrintf(instr, "MMEM:STOR:TRAC:FORM:SNP DB\n");
            //viPrintf(instr, "CALC:DATA:SNP:PORTs:Save '1,2', 'F:\\PortExpModuleData\\"+OutputFileName+".s2p'\n");
            //viPrintf(instr, "CALC:DATA:SNP:PORTs:Save '1,2', 'E:\\PortExpModuleData\\"+OutputFileName+".s2p'\n");
           // viPrintf(instr, "CALC:DATA:SNP:PORTs:Save '1,2', 'G:\\PortExpModuleData\\"+OutputFileName+".s2p'\n");
          //  viQueryf(instr, "*OPC?\n", "%*t");
            
            viPrintf(instr, (char*)"TRIG:SOUR INT\n"); // change trigger source back to internal
            //OutputFile[1] = S21; 
            OutputFileName = SavePath+OutputFileName;
            WriteSVArray(OutputFile, Headers, OutputFileName);
        }
    }

    AllDIO_Off(); 
    if (Test_Failed == true)
    TestResult= TM_FAIL;    
    else
    TestResult= TM_PASS;  

    return TestResult;
}


TMResultS PortExpP1dBFSW()
{ 
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = ""; 
  double ResultPower;
  FloatS Result;
  
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/LimitsTest.csv";
  
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
  
  IntS j=0;     //Power loop iterator
  IntS i=0;     //Frequency loop iterator
 
  FloatS Frequency;
  FloatS LevStart = 5;
  FloatS LevStop  = 20;
  FloatS LevStep  = .5; 
  FloatS Level = LevStart;
  FloatS FreqStart= 2GHz; 
  FloatS FreqStop = 12GHz;  
  FloatS FreqStep = 2GHz; 
  float FSWWindowStart; 
  float FSWWindowStop;  
  FloatS OutputP1dB;
  FloatS InputP1dB;
  FloatS1D rfFreqLevel(2);
  
  IntS PowerStepNum=(LevStop-LevStart)/LevStep+1;
  IntS FreqStepNum = (FreqStop-FreqStart)/FreqStep+1;
  
  FloatS2D P1dBOutputFile(FreqStepNum,2);
  StringS1D OutputFileHeaders(2);
  FloatS2D PowerSweep(PowerStepNum, 3);
  StringS1D PowerSweepHeader(3);
   
  OutputFileHeaders[0] = "Frequency (GHz)"; 
  OutputFileHeaders[1] = "Output P1dB (dBm)";
   
  PowerSweepHeader[0]="Source Level (dBm)";
  PowerSweepHeader[1]="Output Level (dBm)";
  PowerSweepHeader[2]="Gain (dB)";
  
  REInitializeFSW();
  
  /*
  WritePortRelay(1,1);
  WriteVNARelay(0);         //Switch relays to generator/spectrum analyzer path
  
  UnsignedS BRICK = 3;
  UnsignedS MUX = 1;
  
  RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
  RFDIAG.ResetMux(BRICK, RF_MODULE_1);
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);
  RFDIAG.SetMux(BRICK, RF_MODULE_1, RF_MUX_MUX_PATH, 0, RF_PORT_1, 0, 0);       //Sets port 1 of module 1
    */
   // RFDIAG.SetRFSystem(RF_SYSTEM_HMM);
  RF.OpenAutoCalLoadBoard();  

for(Frequency=FreqStart; Frequency<=FreqStop; Frequency=Frequency+FreqStep)
{
       FloatS1D P1dBSearch(PowerStepNum,0.0);
       j=0;
       DLOG.Text("Measuring P1dB at "+(Frequency/1e9).GetText()+" GHz\n");
       FSWWindowStart = Frequency-1e6;
       FSWWindowStop = Frequency+1e6;
       
       P1dBOutputFile[i][0] = Frequency/1e9;
       
       viPrintf(instr, (char*)"SENS:FREQ:STAR %f\n", FSWWindowStart);		//Set Start Freq to be .5GHz below freq
	     viPrintf(instr, (char*)"SENS:FREQ:STOP %f\n", FSWWindowStop);		//Set Stop Freq to be .5GHz above freq
       viPrintf(instr, (char*)"SENS:BAND:RES 100e3\n");                //RBW of 100kHz
       //viPrintf(instr, "DISP:TRAC:Y:RLEV "+(LevStop+10).GetText()+"dBm\n");             //Set reference level
       StringS viPrintInput = "DISP:TRAC:Y:RLEV "+(LevStop+10).GetText()+"dBm\n";
       viPrintf(instr, (char*)((const char*)viPrintInput));
       
       for(Level=LevStart; Level<=LevStop; Level=Level+LevStep)
       {
           //RF.SetAutoCalLoadBoardExternalSource(Level, Frequency);        //Command to set generator
           
           rfFreqLevel[0] = Frequency;      //Gen 2 frequency
           rfFreqLevel[1] = Level;                      //Gen 2 level
           RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);  //Command to set generator 2
           RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_ON);
           TIME.Wait(200msec);
        // Trigger measurement and wait for completion

            viPrintf(instr, (char*)"INIT:CONT OFF\n");
            StringS viPrintInput = "CALC:MARK:X "+Frequency.GetText()+"\n";
            viPrintf(instr, (char*)((const char*)viPrintInput));
            viPrintf(instr, (char*)"INIT:IMM\n");
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            //viQueryf(instr, "CALC:MARK:Y?\n", "%,#lf", &retCount, ResultPower);  
            viQueryf(instr, (char*)"CALC:MARK:Y?\n", (char*)"%lf", &ResultPower);
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
          /* 
            viPrintf(instr, "CALC:MARK:Y?\n");
            viRead(instr, buffer, sizeof(buffer), &retCount);
              printf("*IDN? Returned %d bytes: %.*s\n\n", retCount, retCount, buffer);
        */
        //Print collected data  

            Result = ResultPower;
            DLOG.Value(Result-Level, UTL_VOID, UTL_VOID, "dB", "Gain @ Input Level = "+ Level.GetText()  +"dB", bin, Test_Failed, ++TNum);
            
            PowerSweep[j][0]= Level;
            PowerSweep[j][1]= Result;
            PowerSweep[j][2]= Result-Level;
            P1dBSearch[j] = fabs(PowerSweep[j][2]-(PowerSweep[0][2]-1.0)); //Minimum of this array is 1dB compressed 
            
            j=j+1;
        }   //End of level loop
        
        UnsignedS minDex = VP.IndexMin(P1dBSearch, 1, P1dBSearch.GetSize());
        OutputP1dB = PowerSweep[minDex][1]; 
        InputP1dB = PowerSweep[minDex][0]; 
        DLOG.Text("Output P1dB = "+OutputP1dB.GetText()+"dBm @ input level "+InputP1dB+"dB\n");
        P1dBOutputFile[i][1] = OutputP1dB;
        i=i+1;
        
}   //End of frequency loop
  
  //RF.CloseAutoCalLoadBoard();
  
  StringS P1dBOutputFileName = SavePath+"OutputP1dB.txt";         //Save output file
  WriteSVArray(P1dBOutputFile, OutputFileHeaders, P1dBOutputFileName);
  
  rfFreqLevel[1] = -20;                      //Gen 2 level
  RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
  
  if (Test_Failed == true)
      TestResult= TM_FAIL;    
  else
      TestResult= TM_PASS;  
      
	return TestResult;
}

TMResultS PortExpP1dB_SinglePort(IntS Module, IntS Port)
{ 
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = ""; 
  double ResultPower;
  FloatS Result;
  
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/LimitsTest.csv";
  
  StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);
  
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
  
  FloatS Frequency;
  FloatS LevStart = 0;
  FloatS LevStop  = 15;
  FloatS LevStep  = .5; 
  IntS NumSteps = ((LevStop-LevStart)/LevStep)+1;
  FloatS Level = LevStart;
  FloatS FreqStart= .5GHz; 
  FloatS FreqStop = 13GHz;  
  FloatS FreqStep = .5GHz; 
  IntS NumFreqs = ((FreqStop-FreqStart)/FreqStep)+1;
  FloatS OutputP1dB;
  FloatS InputP1dB;
  FloatS1D rfFreqLevel(2);
  IntS SearchSize;
  
  FloatS OutputCableCalFactor;
  FloatS GenCalFactor;
  
  double AnalyzerMaxLevel=0;
  double AnalyzerCenterFreq;
  double ReferenceLevel = LevStop;
  int    AnalyzerAddr = 18;
  STISTATUS status;
  printf("Initializing Analyzer\n"); 
  if(!GpibInit() ) printf("ERROR: GPIB not initilized\n");
  
  FloatS2D P1dBOutputFile(NumFreqs,4);
  StringS1D OutputFileHeaders(4);
  FloatS2D PowerSweep(NumSteps, 4);
  StringS1D PowerSweepHeader(4);
   
  OutputFileHeaders[0] = "Frequency (GHz)"; 
  OutputFileHeaders[1] = "Input P1dB (dBm)";
  OutputFileHeaders[2] = "Output P1dB (dBm)";
  OutputFileHeaders[3] = "Gen. Level @ Compression (dBm)";
   
  PowerSweepHeader[0]="Source Level (dBm)";
  PowerSweepHeader[1]="Output Level (dBm)";
  PowerSweepHeader[2]="Gain (dB)";
  PowerSweepHeader[3]="Gen Set Level (dBm)";
  
  FloatS1D Freqs(5);
  Freqs[0] = 900e6;
  Freqs[1] = 2.4e9;
  Freqs[2] = 5.8e9;
  Freqs[3] = 8e9;
  Freqs[4] = 8.5e9;
  
  BoolS1D SplitPorts(4);
  SplitPorts[0] = 0;      //Port1/5
  SplitPorts[1] = 0;      //Port2/6
  SplitPorts[2] = 0;      //Port3/7  
  SplitPorts[3] = 0;      //Port4/8
  
  RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
  RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};
  
 // WritePortRelay(1,1);
 // WriteVNARelay(0);         //Switch relays to generator/spectrum analyzer path
  
  UnsignedS BRICK = 3;
  
  RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
  RFDIAG.ResetMux(BRICK, RF_MODULE_1);
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);
  StringS ModeString;
  
 // if(!Split_Mux)
 // {
    SplitPorts[Port-1] = 1;
    RFDIAG.SetMux(BRICK, Modules[Module-1], RF_MUX_SPLIT_PATH, 0, SplitPorts, 0, 0);  
    ModeString = "Split";
 // } 
 // else if(Split_Mux)
 // {
 //   RFDIAG.SetMux(BRICK, Modules[Module-1], RF_MUX_MUX_PATH, 0, RF_PORT_1, 0, 0); 
 //   ModeString = "Mux";
  //}

  RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON); //For generator control 
  
  //status = Set_spectrum_analyzer_RBW (AnalyzerAddr, 100e3);
  //if(status != STISTATUS_OK) printf("Error Setting Analyzer RBW. Status 0x%x\n", status);
  
  status = Set_spectrum_analyzer_sweep_time (AnalyzerAddr, 0.100);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
  
  status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, ReferenceLevel);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
  
  status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, FreqStart);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
  
  Set_spectrum_analyzer_freq_span(AnalyzerAddr, .1e3);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq. Span 0x%x\n", status);

for(int i=0; i<Freqs.GetSize(); i++)
{
       //Frequency = FreqStart+(i*FreqStep);
       Frequency = Freqs[i];
       
       status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Frequency);
       if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
       
       FloatS1D P1dBSearch(NumSteps,0.0);
       DLOG.Text("Measuring P1dB at "+(Frequency/1e9).GetText()+" GHz\n");
       
       rfFreqLevel[0] = Frequency;      //Genfrequency
       rfFreqLevel[1] = LevStart;                      //Gen level
       RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);  //Command to set generator 2
       RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_ON);
       TIME.Wait(500msec);      //Gen settling time
       P1dBOutputFile[i][0] = Frequency/1e9;
       
       StringS CableCalFile = "/RF_DATA/PortExpansionFiles/Calfiles/FixtureOutputCableCal_Mod"+Module.GetText()+".txt";
       OutputCableCalFactor = FindCalFactor(Frequency, CableCalFile);
       
       StringS CalFile = "/RF_DATA/PortExpansionFiles/Calfiles/GeneratorCal_Mod"+Module.GetText()+"_"+(Frequency/1e9).GetText()+"GHz.txt";     
       
       
       cout<<left<<setw(20)<<"Set Level(dBm)"<<setw(20)<<"Input Power(dBm)"<<setw(20)<<"Output Power(dBm)"<<setw(20)<<"Gain(dB)"<<endl;
       for(int j = 0; j<=NumSteps; j++)
       {
           Level=LevStart+(j*LevStep);     
           //StringS CalFile = SavePath+"Generator/GeneratorCal_"+Level.GetText()+"dB.txt";
           GenCalFactor = FindCalFactor(Level, CalFile);
            
           rfFreqLevel[0] = Frequency;      //Gen 2 frequency
           rfFreqLevel[1] = Level;                      //Gen 2 level
           RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);  //Command to set generator 2
           //RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_ON);
           //TIME.Wait(200msec);
           
          // status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Frequency);
          // if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
          
        // Trigger measurement and wait for completion
         
            TIME.Wait(300msec);
            status = Read_max_level_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
           
        //Print collected data  
          //  TIME.Wait(150msec);
            Result = ResultPower+OutputCableCalFactor;
         
            
           // DLOG.Value(Result-(Level+GenCalFactor), UTL_VOID, UTL_VOID, "dB", "Gain @ Input Level = "+ Level.GetText()  +"dB", bin, Test_Failed, ++TNum);
            cout<<left<<setw(20)<<Level<<setw(20)<<Level+GenCalFactor<<setw(20)<<Result<<setw(20)<<Result-(Level+GenCalFactor)<<endl;
            
            PowerSweep[j][0]= Level+GenCalFactor;
            PowerSweep[j][1]= Result;
            PowerSweep[j][2]= Result-(Level+GenCalFactor);
            PowerSweep[j][3]= Level;
            P1dBSearch[j] = fabs(PowerSweep[j][2]-(PowerSweep[0][2]-1.0)); //Minimum of this array is 1dB compressed 
            
            if(PowerSweep[j][2] < PowerSweep[0][2]-1)   //If the gain has dropped by 1dB, end the power loop
            {
                SearchSize = j+1;
                break;
            }
           SearchSize = NumSteps;
        }   //End of level loop
        
        UnsignedS minDex = VP.IndexMin(P1dBSearch, 1, SearchSize);
        OutputP1dB = PowerSweep[minDex][1]; 
        InputP1dB = PowerSweep[minDex][0];
        IntS Size = PowerSweep.GetSize();
        FloatS InputGenComp = PowerSweep[minDex][3];

        DLOG.Text("Output P1dB = "+OutputP1dB.GetText()+"dBm @ input level "+InputP1dB+"dB\n");
        
        if(fabs(PowerSweep[NumSteps-1][2]-PowerSweep[0][2]) < 1)       //If the gain hasn't decreased by 1 at the end of the power sweep
        {
            DLOG.Text("** WARNING: Signal may not have compressed, P1dB may be inaccurate. **\n");
        }
        P1dBOutputFile[i][1] = InputP1dB;
        P1dBOutputFile[i][2] = OutputP1dB;
        P1dBOutputFile[i][3] = InputGenComp;
        
        
}   //End of frequency loop
  
  
  StringS P1dBOutputFileName = SavePath+"P1dB_Port"+((MATH.Pow(Module,3)-MATH.Pow(Module,2))+Port).GetText()+"_"+SerialNum+".txt";         //Save output file
  WriteSVArray(P1dBOutputFile, OutputFileHeaders, P1dBOutputFileName);
  
  rfFreqLevel[1] = -20;                      //Gen 2 level
  RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
    
  if (Test_Failed == true)
      TestResult= TM_FAIL;    
  else
      TestResult= TM_PASS;  
      
	return TestResult;
}

TMResultS PortExpP1dB()
{ 
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = ""; 
  double ResultPower;
  FloatS ReferenceMeasurement;
  FloatS Result;
  
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/P1dB.csv";
  
  StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);
  
  FloatS Frequency;
  FloatS LevStart = 4;
  FloatS LevStop  = 18;
  FloatS LevStep  = .5; 
  IntS NumSteps = ((LevStop-LevStart)/LevStep)+1;
  FloatS Level = LevStart;

  FloatS OutputP1dB;
  FloatS InputP1dB;
  FloatS1D rfFreqLevel(2);
  IntS SearchSize;
  
  FloatS OutputCableCalFactor;
  FloatS ActualInputPower;
  
  double AnalyzerMaxLevel=0;
  double AnalyzerCenterFreq;
  double ReferenceLevel = LevStop;
  int    AnalyzerAddr = 18;
  STISTATUS status;
  printf("Initializing Analyzer\n"); 
  if(!GpibInit() ) printf("ERROR: GPIB not initilized\n");
    
  FloatS1D Freqs(7);
  Freqs[0] = 900e6;
  Freqs[1] = 2.4e9;
  Freqs[2] = 5.8e9;
  Freqs[3] = 8e9;
  Freqs[4] = 8.5e9;
  Freqs[5] = 11e9;
  Freqs[6] = 13e9;
  
  FloatS2D P1dBOutputFile(Freqs.GetSize(),9);
  StringS1D OutputFileHeaders(9);
  FloatS2D PowerSweep(NumSteps+1, 4);
  StringS1D PowerSweepHeader(4);
   
  OutputFileHeaders[0] = "Frequency (GHz)"; 
  OutputFileHeaders[1] = "Port 1 OP1dB(dBm)";
  OutputFileHeaders[2] = "Port 2 OP1dB(dBm)";
  OutputFileHeaders[3] = "Port 3 OP1dB(dBm)";
  OutputFileHeaders[4] = "Port 4 OP1dB(dBm)";
  OutputFileHeaders[5] = "Port 5 OP1dB(dBm)";
  OutputFileHeaders[6] = "Port 6 OP1dB(dBm)";
  OutputFileHeaders[7] = "Port 7 OP1dB(dBm)";
  OutputFileHeaders[8] = "Port 8 OP1dB(dBm)";
   
  PowerSweepHeader[0]="Source Level (dBm)";
  PowerSweepHeader[1]="Output Level (dBm)";
  PowerSweepHeader[2]="Gain (dB)";
  PowerSweepHeader[3]="Gen Set Level (dBm)";

  RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
  RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};

  WriteVNARelay(0);         //Switch relays to generator/spectrum analyzer path
  
  UnsignedS BRICK = 3;
  
  RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
  
  for(IntS m=0; m<=1; m+=1)     //Module loop
  {   

    for(IntS p=0; p<=3; p+=1)       //Port loop
    {    
          RFDIAG.ResetMux(BRICK, RF_MODULE_1);
          RFDIAG.ResetMux(BRICK, RF_MODULE_5);
          
          WritePortRelay(m+1,p+1);
          
          BoolS1D SplitPorts(4);
          SplitPorts[p] = 1;
          RFDIAG.SetMux(BRICK, Modules[m], RF_MUX_SPLIT_PATH, 0, SplitPorts, 0, 0);  

          RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON); //For generator control 
          
          status = Set_spectrum_analyzer_RBW (AnalyzerAddr, 100);
          if(status != STISTATUS_OK) printf("Error Setting Analyzer RBW. Status 0x%x\n", status);
          
          //status = Set_spectrum_analyzer_sweep_time (AnalyzerAddr, 0.100);
         // if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
          
          status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, ReferenceLevel);
          if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
          
          status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Freqs[0]);
          if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
          
          Set_spectrum_analyzer_freq_span(AnalyzerAddr, .1e3);
          if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq. Span 0x%x\n", status);
          
          TIME.Wait(1sec);

        for(int i=0; i<Freqs.GetSize(); i++)
        {
               //Frequency = FreqStart+(i*FreqStep);
               Frequency = Freqs[i];
               FloatS ReferenceInputLevel = -5;
               
               StringS CableCalFile = "/RF_DATA/PortExpansionFiles/Calfiles/FixtureOutputCableCal_Mod"+(m+1).GetText()+".txt";
               OutputCableCalFactor = FindCalFactor(Frequency, CableCalFile);
               StringS CalFile = "/RF_DATA/PortExpansionFiles/Calfiles/GeneratorCal_Mod"+(m+1).GetText()+"_"+(Frequency/1e9).GetText()+"GHz.txt";
               ActualInputPower = FindCalFactor(ReferenceInputLevel, CalFile);
               
               status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Frequency);
               if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
               TIME.Wait(500msec);
               
               FloatS1D P1dBSearch(NumSteps+1,0.0);
               DLOG.Text("Measuring Port "+((MATH.Pow(m+1,3)-MATH.Pow(m+1,2))+(p+1)).GetText()+" P1dB at "+(Frequency/1e9).GetText()+" GHz\n");
               
               //Take an initial reference measurement in the amplifier's linear region (-5dBm)
               
               RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON); //For generator control 
               rfFreqLevel[0] = Frequency;      //Genfrequency
               rfFreqLevel[1] = ReferenceInputLevel;             //Gen level
               RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);  //Command to set generator 2
               RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_ON);
               TIME.Wait(500msec);      //Gen settling time
               status = Read_max_level_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
               P1dBOutputFile[i][0] = Frequency/1e9;
               TIME.Wait(500msec);
               
               ReferenceMeasurement = ResultPower-OutputCableCalFactor;
               FloatS ReferenceGain = ReferenceMeasurement-ActualInputPower;
               ReferenceGain.SetPrecision(4);
               
               FloatS LowerLimit = -10;
               FloatS UpperLimit = 5;
               DLOG.Value(ReferenceGain, LowerLimit, UpperLimit, "dB", "Reference Gain @ Input Level = -5dBm", bin, Test_Failed, ++TNum);
               
               PowerSweep[0][0]= ActualInputPower;
               PowerSweep[0][1]= ReferenceMeasurement;
               PowerSweep[0][2]= ReferenceGain;
               PowerSweep[0][3]= ReferenceLevel;
               
               TIME.Wait(200msec);
               cout<<endl;
               cout<<left<<setw(20)<<"Set Level(dBm)"<<setw(20)<<"Input Power(dBm)"<<setw(20)<<"Output Power(dBm)"<<setw(20)<<"Gain(dB)"<<endl;              
               
               for(int j = 0; j<NumSteps; j++)
               {
                   Level=LevStart+(j*LevStep);     
                   //StringS CalFile = SavePath+"Generator/GeneratorCal_"+Level.GetText()+"dB.txt";
                   ActualInputPower = FindCalFactor(Level, CalFile);
                    
                   rfFreqLevel[0] = Frequency;      //Gen 2 frequency
                   rfFreqLevel[1] = Level;                      //Gen 2 level
                   RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);  //Command to set generator 2
                   //RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_ON);
                   //TIME.Wait(200msec);
                   
                  // status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Frequency);
                  // if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
                  
                // Trigger measurement and wait for completion
                 
                    TIME.Wait(300msec);
                    status = Read_max_level_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
                   
                //Print collected data  
                    TIME.Wait(200msec);
                    if(ResultPower >= 29.5)   //If the gain has dropped by 1dB, end the power loop
                    {
                        DLOG.Text("** WARNING: Input Power to Spectrum Analyzer is too high **\n");
                        break;
                    }
                    Result = ResultPower-OutputCableCalFactor;
                 
                   // DLOG.Value(Result-(Level+GenCalFactor), UTL_VOID, UTL_VOID, "dB", "Gain @ Input Level = "+ Level.GetText()  +"dB", bin, Test_Failed, ++TNum);
                    cout<<left<<setw(20)<<Level<<setw(20)<<ActualInputPower<<setw(20)<<Result<<setw(20)<<Result-ActualInputPower<<endl;
                    
                    PowerSweep[j+1][0]= ActualInputPower;
                    PowerSweep[j+1][1]= Result;
                    PowerSweep[j+1][2]= Result-ActualInputPower;
                    PowerSweep[j+1][3]= Level;
                    P1dBSearch[j] = fabs(PowerSweep[j+1][2]-(PowerSweep[0][2]-1.0)); //Minimum of this array is 1dB compressed 
                    
                    if(PowerSweep[j+1][2] < PowerSweep[0][2]-1)   //If the gain has dropped by 1dB, end the power loop
                    {
                        SearchSize = j+2;
                        break;
                    }
                    
                    SearchSize = NumSteps;
                    
                }   //End of level loop
                
                UnsignedS minDex = VP.IndexMin(P1dBSearch, 1, SearchSize);
                OutputP1dB = PowerSweep[minDex][1]; 
                InputP1dB = PowerSweep[minDex][0];
                IntS Size = PowerSweep.GetSize();
                FloatS InputGenComp = PowerSweep[minDex][3];
                
                if(Level==LevStop)       
                {
                    DLOG.Text("** WARNING: Signal may not have compressed, P1dB may be inaccurate. **\n");
                    OutputP1dB = Result;
                    InputP1dB = ActualInputPower;
                    InputGenComp = LevStop;
                }

                //DLOG.Text("Output P1dB = "+OutputP1dB.GetText()+"dBm @ input level "+InputP1dB+"dB\n");
                
                //LowerLimit = 0;
                LowerLimit = GetLimitFromFile(Frequency, LimitsFile, 0);
                DLOG.Text("\n");
                DLOG.Value(OutputP1dB, LowerLimit, UTL_VOID, "dBm", "Port "+((MATH.Pow(m+1,3)-MATH.Pow(m+1,2))+(p+1)).GetText()+" OP1dB @ "+(Frequency/1e9).GetText()+"GHz", bin, Test_Failed, ++TNum);
                
                //P1dBOutputFile[i][1] = InputP1dB;
                P1dBOutputFile[i][(MATH.Pow(m+1,3)-MATH.Pow(m+1,2))+(p+1)] = OutputP1dB;
                //P1dBOutputFile[i][3] = InputGenComp;
                
                RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
                
        }   //End of frequency loop
          
          
          StringS P1dBOutputFileName = SavePath+"P1dB_"+SerialNum+".txt";         //Save output file
          WriteSVArray(P1dBOutputFile, OutputFileHeaders, P1dBOutputFileName);
      
    }  //End port loop
    
}   //End module loop
  
  AllDIO_Off();
    
  if (Test_Failed == true)
      TestResult= TM_FAIL;    
  else
      TestResult= TM_PASS;  
      
	return TestResult;
}

TMResultS PortExpGain_18GHz()
{ 
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = ""; 
  double ResultPower;
  FloatS Gain;
  FloatS ActualInputPower;
  
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile;
  
  StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);
  
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
  
  FloatS Level = 0;                     //Generator Source Level
  FloatS Frequency;

  FloatS1D rfFreqLevel(2);
  
  FloatS OutputCableCalFactor;
  FloatS LowerLimit;
  FloatS UpperLimit;
  
  double AnalyzerMaxLevel=0;
  double AnalyzerCenterFreq;
  double ReferenceLevel = 20;
  int    AnalyzerAddr = 18;
  STISTATUS status;
  printf("Initializing Analyzer\n"); 
  if(!GpibInit() ) printf("ERROR: GPIB not initilized\n");
    
  FloatS1D Freqs(9);
  Freqs[0] = 10e9;
  Freqs[1] = 11e9;
  Freqs[2] = 12e9;
  Freqs[3] = 13e9;
  Freqs[4] = 14e9;
  Freqs[5] = 15e9;
  Freqs[6] = 16e9;
  Freqs[7] = 17e9;
  Freqs[8] = 18e9;
  
  FloatS2D OutputFile(9, Freqs.GetSize());
  StringS1D OutputFileHeaders(9);
  StringS1D BPHeaders(3);
  FloatS2D BPOutputFile(3, Freqs.GetSize());
  StringS BypassString;
  StringS AmpString;
   
  OutputFileHeaders[0] = "Frequency (GHz)"; 
  OutputFileHeaders[1] = "Port1 S21(dB)";
  OutputFileHeaders[2] = "Port2 S21(dB)";
  OutputFileHeaders[3] = "Port3 S21(dB)";
  OutputFileHeaders[4] = "Port4 S21(dB)";
  OutputFileHeaders[5] = "Port5 S21(dB)";
  OutputFileHeaders[6] = "Port6 S21(dB)";
  OutputFileHeaders[7] = "Port7 S21(dB)";
  OutputFileHeaders[8] = "Port8 S21(dB)";
  
  BPHeaders[0] = "Frequency (GHz)"; 
  BPHeaders[1] = "Bypass1 S21(dB)";
  BPHeaders[2] = "Bypass2 S21(dB)";
   
  RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
  RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};

  WriteVNARelay(0);         //Switch relays to generator/spectrum analyzer path
  
  UnsignedS BRICK = 3;
  
  RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);

    for(IntS mode=0; mode<=1; mode+=1)
    {
          
          for(IntS m=0; m<=1; m+=1)     //Module loop
          {   

            for(IntS p=0; p<=3; p+=1)       //Port loop
            {    
                  RFDIAG.ResetMux(BRICK, RF_MODULE_1);
                  RFDIAG.ResetMux(BRICK, RF_MODULE_5);
                  
                  WritePortRelay(m+1,p+1);
                  
                  if(mode==0)       //Mux path
                  {
                      AmpString = "MuxPath";
                      RFDIAG.SetMux(BRICK, Modules[m], RF_MUX_MUX_PATH, 0, Ports[p], 0, 0);   //Sets Port Exp Path
                      LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/MuxGain.csv";
                  }
                  else if(mode!=0)      //Split path
                  {
                      AmpString = "SplitPath";
                      BoolS1D SplitPorts(4);
                      SplitPorts[p] = 1;
                      RFDIAG.SetMux(BRICK, Modules[m], RF_MUX_SPLIT_PATH, 0, SplitPorts, 0, 0);  
                      LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/SplitGain.csv";
                  }  
                  
                  RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON); //For generator control 
                  
                  status = Set_spectrum_analyzer_RBW (AnalyzerAddr, 100);
                  if(status != STISTATUS_OK) printf("Error Setting Analyzer RBW. Status 0x%x\n", status);
                  
                  //status = Set_spectrum_analyzer_sweep_time (AnalyzerAddr, 0.100);
                 // if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
                  
                  status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, ReferenceLevel);
                  if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
                  
                  status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Freqs[0]);
                  if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
                  
                  Set_spectrum_analyzer_freq_span(AnalyzerAddr, .1e3);
                  if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq. Span 0x%x\n", status);
                  
                  rfFreqLevel[0] = Freqs[0];          //Gen Frequency
                  rfFreqLevel[1] = Level;             //Gen Level
                  RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_ON);
                  RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);  //Command to set generator 2
                  
                  TIME.Wait(500msec);

                for(int i=0; i<Freqs.GetSize(); i++)
                {
                       
                       Frequency = Freqs[i];
                       
                       StringS CableCalFile = "/RF_DATA/PortExpansionFiles/Calfiles/FixtureOutputCableCal_Mod"+(m+1).GetText()+".txt";
                       OutputCableCalFactor = FindCalFactor(Frequency, CableCalFile);
                       StringS CalFile = "/RF_DATA/PortExpansionFiles/Calfiles/GeneratorCal_Mod"+(m+1).GetText()+"_"+(Frequency/1e9).GetText()+"GHz.txt";
                       ActualInputPower = FindCalFactor(Level, CalFile);
                       
                       status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Frequency);
                       if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
                       TIME.Wait(100msec);           
                       
                       RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON); //For generator control 
                       rfFreqLevel[0] = Frequency;         //Gen Frequency
                       rfFreqLevel[1] = Level;             //Gen Level
                       RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);  //Command to set generator 2
                       
                       TIME.Wait(800msec);      //Gen settling time
                       status = Read_max_level_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
                       OutputFile[i][0] = Frequency/1e9;
                       TIME.Wait(100msec);
                       
                       Gain = (ResultPower-OutputCableCalFactor)-ActualInputPower;
                       
                      // TIME.Wait(200msec);
                       
                       LowerLimit = GetLimitFromFile(Frequency, LimitsFile, 0);
                       UpperLimit = GetLimitFromFile(Frequency, LimitsFile, 1); 
                       
                       DLOG.Value(Gain, LowerLimit, UpperLimit, "dB", "Port "+((MATH.Pow(m+1,3)-MATH.Pow(m+1,2))+(p+1)).GetText()+" "+AmpString+" Gain, "+(Frequency/1e9).GetText()+"GHz", bin, Test_Failed, ++TNum);                                  
                      
                       OutputFile[i][(MATH.Pow(m+1,3)-MATH.Pow(m+1,2))+(p+1)] = Gain;
                        
                       RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
                        
                }   //End of frequency loop                  
                DLOG.Text("\n");
            }  //End port loop
            
        }   //End module loop
          
          StringS OutputFileName = SavePath+"GeneratorGain_"+AmpString+"_"+SerialNum+".txt";         //Save output file
          WriteSVArray(OutputFile, OutputFileHeaders, OutputFileName);
          
    }   //End of mode loop
    
    for(IntS j=0; j<=1; j+=1)       //Loop for two bypass paths
    {
       switch(j)
       {
           case 0:
                BypassString = "Path1";
           break;
           case 1:
                BypassString = "Path2";
           break;
       } 

       WritePortRelay(j+1, 5); 
       RFDIAG.SetMuxInput(BRICK, Modules[j], RF_MUX_BYPASS, 0);
       LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/BypassGain.csv";
       
                        
          RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON); //For generator control 
          
          status = Set_spectrum_analyzer_RBW (AnalyzerAddr, 100);
          if(status != STISTATUS_OK) printf("Error Setting Analyzer RBW. Status 0x%x\n", status);
          
          //status = Set_spectrum_analyzer_sweep_time (AnalyzerAddr, 0.100);
         // if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
          
          status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, ReferenceLevel);
          if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
          
          status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Freqs[0]);
          if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
          
          Set_spectrum_analyzer_freq_span(AnalyzerAddr, .1e3);
          if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq. Span 0x%x\n", status);
          
          rfFreqLevel[0] = Freqs[0];          //Gen Frequency
          rfFreqLevel[1] = Level;             //Gen Level
          RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_ON);
          RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);  //Command to set generator 2
          
          TIME.Wait(500msec);
    
        for(int i=0; i<Freqs.GetSize(); i++)
        {
               
               Frequency = Freqs[i];
               BPOutputFile[0][i] = Frequency/1e9;
               
               StringS CableCalFile = "/RF_DATA/PortExpansionFiles/Calfiles/FixtureOutputCableCal_Mod"+(j+1).GetText()+".txt";
               OutputCableCalFactor = FindCalFactor(Frequency, CableCalFile);
               StringS CalFile = "/RF_DATA/PortExpansionFiles/Calfiles/GeneratorCal_Mod"+(j+1).GetText()+"_"+(Frequency/1e9).GetText()+"GHz.txt";
               ActualInputPower = FindCalFactor(Level, CalFile);
               
               status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Frequency);
               if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
               TIME.Wait(100msec);           
               
               RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON); //For generator control 
               rfFreqLevel[0] = Frequency;         //Gen Frequency
               rfFreqLevel[1] = Level;             //Gen Level
               RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);  //Command to set generator 2
               
               TIME.Wait(800msec);      //Gen settling time
               status = Read_max_level_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
               
               TIME.Wait(100msec);
               
               Gain = (ResultPower-OutputCableCalFactor)-ActualInputPower;
               
               //TIME.Wait(200msec);
               LowerLimit = GetLimitFromFile(Frequency, LimitsFile, 0);
               UpperLimit = GetLimitFromFile(Frequency, LimitsFile, 1); 
               
               DLOG.Value(Gain, LowerLimit, UpperLimit, "dB", "Bypass "+BypassString+" Gain, "+(Frequency/1e9).GetText()+"GHz", bin, Test_Failed, ++TNum);                                  
               BPOutputFile[j+1][i] = Gain;
            
               RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
            
    }   //End of frequency loop                             

}
  StringS BPOutputFileName = SavePath+"GeneratorGain_BypassPaths_"+SerialNum+".txt";         //Save output file
  WriteSVArray(BPOutputFile, BPHeaders, BPOutputFileName);
    
  RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_OFF);
  
  AllDIO_Off();
  
  if (Test_Failed == true)
      TestResult= TM_FAIL;    
  else
      TestResult= TM_PASS;  
      
	return TestResult;
}

TMResultS PortExpIP3FSW()
{ 
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = ""; 
  double ResultPower;
  FloatS Tone1, Tone2, IMD3low, IMD3high, IP3low, IP3high, Tone1watts, Tone2watts, IMD3lowatts, IMD3hiwatts, loDelta, hiDelta;
  
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/LimitsTest.csv";
  
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
  
  FloatS Frequency;
  FloatS FreqStart= 1GHz; 
  FloatS FreqStop = 7GHz;  
  FloatS FreqStep = 1GHz; 
  FloatS ToneSpace = 10MHz;
  FloatS Level = -5;
  float FSWWindowStart; 
  float FSWWindowStop;  
  FloatS1D rfFreqLevel(2);
 
  IntS FreqStepNum = (FreqStop-FreqStart)/FreqStep+1;
  
  FloatS2D IP3OutputFile(FreqStepNum,3);
  StringS1D OutputFileHeaders(3);
   
  OutputFileHeaders[0] = "Frequency (GHz)"; 
  OutputFileHeaders[1] = "OIP3 Low (dBm)";
  OutputFileHeaders[2] = "OIP3 High (dBm)";
  /*
  WritePortRelay(1,1);
  WriteVNARelay(0);         //Switch relays to generator/spectrum analyzer path
  
  UnsignedS BRICK = 3;
  UnsignedS MUX = 1; 
  
  RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
  RFDIAG.ResetMux(BRICK, RF_MODULE_1);
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);
  RFDIAG.SetMux(BRICK, RF_MODULE_1, RF_MUX_MUX_PATH, 0, RF_PORT_1, 0, 0);       //Sets port 1 of module 1
    */
    
  REInitializeFSW(); 
  RF.OpenAutoCalLoadBoard(); 
  DLOG.Text("Frequency(GHz)\t Tone1 Power(dBm)\t Tone2 Power(dBm)\t OIP3 Low (dBm)\t OIP3 High (dBm)\n");  
  
  
for(int i=0; i<FreqStepNum; ++i)
{
       Frequency = FreqStart + i*FreqStep;
       FSWWindowStart = Frequency-50e6;
       FSWWindowStop = Frequency+50e6;
       
       RF.SetAutoCalLoadBoardExternalSource(Level, Frequency);        //Command to set generator 1
       
       rfFreqLevel[0] = Frequency + ToneSpace;      //Gen 2 frequency
       rfFreqLevel[1] = Level;                      //Gen 2 level
       RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);  //Command to set generator 2
       RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_ON);
       
       TIME.Wait(200msec);
       
       IP3OutputFile[i][0] = Frequency/1e9;
       
       viPrintf(instr, (char*)"SENS:FREQ:STAR %f\n", FSWWindowStart);		//Set Start Freq to be .5GHz below freq
	     viPrintf(instr, (char*)"SENS:FREQ:STOP %f\n", FSWWindowStop);		//Set Stop Freq to be .5GHz above freq
       viPrintf(instr, (char*)"SENS:BAND:RES 500\n");                //RBW of 100kHz
       StringS viPrintInput1 = "DISP:TRAC:Y:RLEV "+Level.GetText()+"dBm\n";
       viPrintf(instr, (char*)((const char*)viPrintInput1));
       
    // Trigger measurement of Tone1 and wait for completion
        viPrintf(instr, (char*)"INIT:CONT OFF\n");
        
        StringS viPrintInput2 = "CALC:MARK:X "+Frequency.GetText()+"\n";
        viPrintf(instr, (char*)((const char*)viPrintInput2));
        viPrintf(instr, (char*)"INIT:IMM\n");
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
        viQueryf(instr, (char*)"CALC:MARK:Y?\n", (char*)"%lf", &ResultPower);
        Tone1 = ResultPower;
        
     // Trigger measurement of Tone2 and wait for completion
        viPrintf(instr, (char*)"INIT:CONT OFF\n");
        
        StringS viPrintInput3 = "CALC:MARK:X "+Frequency+ToneSpace.GetText()+"\n";
        viPrintf(instr, (char*)((const char*)viPrintInput3));
        viPrintf(instr, (char*)"INIT:IMM\n");
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
        viQueryf(instr, (char*)"CALC:MARK:Y?\n", (char*)"%lf", &ResultPower);
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
        Tone2 = ResultPower;
        
     // Trigger measurement of IMD3 low and wait for completion
        viPrintf(instr, (char*)"INIT:CONT OFF\n");
        StringS viPrintInput4 = "CALC:MARK:X "+((2*Frequency)-(Frequency+ToneSpace)).GetText()+"\n";
        viPrintf(instr, (char*)((const char*)viPrintInput4));     //IMD3 low = 2F1 - F2
        viPrintf(instr, (char*)"INIT:IMM\n");
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
        viQueryf(instr, (char*)"CALC:MARK:Y?\n", (char*)"%lf", &ResultPower);
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
        IMD3low = ResultPower;
        
     // Trigger measurement of IMD3 high and wait for completion
        viPrintf(instr, (char*)"INIT:CONT OFF\n");
        StringS viPrintInput5 = "CALC:MARK:X "+(2*(Frequency+ToneSpace)-Frequency).GetText()+"\n"; 
        viPrintf(instr, (char*)((const char*)viPrintInput5));     //IMD3 low = 2F2 - F1
        viPrintf(instr, (char*)"INIT:IMM\n");
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
        viQueryf(instr, (char*)"CALC:MARK:Y?\n", (char*)"%lf", &ResultPower);
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
        IMD3high = ResultPower;

    //Calculate IP3 based on two tone data
        IP3low = (2*Tone1+Tone2-IMD3low)/2;
        IP3high = (2*Tone2+Tone1-IMD3high)/2;
        
    //Print collected data  

      //  DLOG.Value(IP3low, UTL_VOID, UTL_VOID, "dBm", "Output IP3 @ "+ Frequency.GetText()  +"dB", bin, Test_Failed, ++TNum);
        DLOG.Text((Frequency/1e9).GetText()+"GHz\t\t"+Tone1.GetText()+"dBm\t\t"+Tone2.GetText()+"dBm\t\t"+IP3low.GetText()+"dBm\t\t"+IP3high.GetText()+"\n");  
        
        
        IP3OutputFile[i][1]= IP3low;
        IP3OutputFile[i][2]= IP3high;
        
}   //End of frequency loop
  
  StringS IP3OutputFileName = SavePath+"OutputIP3.txt";         //Save output file
  WriteSVArray(IP3OutputFile, OutputFileHeaders, IP3OutputFileName);
    
  if (Test_Failed == true)
      TestResult= TM_FAIL;    
  else
      TestResult= TM_PASS;  
      
  RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_OFF);
  RF.CloseAutoCalLoadBoard();   
      
	return TestResult;
}

TMResultS PortExpIP3()
{ 
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = ""; 
  double ResultPower;
  FloatS Tone1, Tone2, IMD3low, IMD3high, IP3low, IP3high, Tone1watts, Tone2watts, IMD3lowatts, IMD3hiwatts, loDelta, hiDelta;
  
  StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);
  
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/LimitsTest.csv";
  
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
  
  FloatS Frequency;
  FloatS FreqStart= 1GHz; 
  FloatS FreqStop = 12GHz;  
  FloatS FreqStep = .5GHz; 
  FloatS ToneSpace = 1MHz;
  FloatS Level = 5;
  FloatS1D rfFreqLevel(2);
  int    AnalyzerAddr = 18;
  STISTATUS status;
  printf("Initializing Analyzer\n"); 
  if(!GpibInit() ) printf("ERROR: GPIB not initilized\n");
 
  IntS FreqStepNum = (FreqStop-FreqStart)/FreqStep+1;
  
  FloatS2D IP3OutputFile(FreqStepNum,3);
  StringS1D OutputFileHeaders(3);
   
  OutputFileHeaders[0] = "Frequency (GHz)"; 
  OutputFileHeaders[1] = "OIP3 Low (dBm)";
  OutputFileHeaders[2] = "OIP3 High (dBm)";
  
  BoolS1D SplitPorts(4);
  SplitPorts[0] = 1;      //Port1/5
  SplitPorts[1] = 0;      //Port2/6
  SplitPorts[2] = 0;      //Port3/7  
  SplitPorts[3] = 0;      //Port4/8
  
  WritePortRelay(1,1);
  WriteVNARelay(0);         //Switch relays to generator/spectrum analyzer path
  
  UnsignedS BRICK = 3;
  
  RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
  RFDIAG.ResetMux(BRICK, RF_MODULE_1);
  RFDIAG.ResetMux(BRICK, RF_MODULE_5);
  RFDIAG.SetMux(BRICK, RF_MODULE_1, RF_MUX_SPLIT_PATH, 0, SplitPorts, 0, 0);       //Sets port 1 of module 1
  
    
  status = Set_spectrum_analyzer_RBW (AnalyzerAddr, 100);
  //status = Set_spectrum_analyzer_RBW (AnalyzerAddr, 500);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer RBW. Status 0x%x\n", status);

  status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, 0);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
  
  status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, FreqStart);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

 // status = Set_spectrum_analyzer_freq_span(AnalyzerAddr, 1e3);
  status = Set_spectrum_analyzer_freq_span(AnalyzerAddr, 1e3);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq. Span 0x%x\n", status);

  //REInitializeFSW(); 
  RF.OpenAutoCalLoadBoard(); 
  DLOG.Text("Frequency(GHz)\t Tone1 Power(dBm)\t Tone2 Power(dBm)\t OIP3 Low (dBm)\t OIP3 High (dBm)\n");  
  
  
for(int i=0; i<FreqStepNum; ++i)
{
       Frequency = FreqStart + i*FreqStep;
      
       status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Frequency);
       if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status); 
       status = Read_marker_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);   //This is to "wake up" the analyzer so that it doesn't measure the first tone incorrectly after idling
       
       RF.SetAutoCalLoadBoardExternalSource(Level, Frequency);        //Command to set generator 1
       RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);     //For generator control 
       rfFreqLevel[0] = Frequency + ToneSpace;      //Gen 2 frequency
       rfFreqLevel[1] = Level;                      //Gen 2 level
       RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);  //Command to set generator 2
       RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_ON);
       
       TIME.Wait(200msec);
       
       IP3OutputFile[i][0] = Frequency/1e9;
       
    // Trigger measurement of Tone1 and wait for completion
        //status = Read_max_level_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
        status = Read_marker_from_spectrum(AnalyzerAddr, &ResultPower, Frequency);
        TIME.Wait(200msec);
        Tone1 = ResultPower;
        
     // Trigger measurement of Tone2 and wait for completion
        status = Read_marker_from_spectrum(AnalyzerAddr, &ResultPower, Frequency+ToneSpace);
        TIME.Wait(200msec);
        Tone2 = ResultPower;
        
     // Trigger measurement of IMD3 low and wait for completion
        status = Read_marker_from_spectrum(AnalyzerAddr, &ResultPower, (2*Frequency)-(Frequency+ToneSpace));
        TIME.Wait(200msec);
        IMD3low = ResultPower;
        
     // Trigger measurement of IMD3 high and wait for completion
        status = Read_marker_from_spectrum(AnalyzerAddr, &ResultPower, 2*(Frequency+ToneSpace)-Frequency);
        TIME.Wait(200msec);
        IMD3high = ResultPower;
        
    //Calculate IP3 based on two tone data
        IP3low = (2*Tone1+Tone2-IMD3low)/2;
        IP3high = (2*Tone2+Tone1-IMD3high)/2;
        
    //Print collected data  

      //  DLOG.Value(IP3low, UTL_VOID, UTL_VOID, "dBm", "Output IP3 @ "+ Frequency.GetText()  +"dB", bin, Test_Failed, ++TNum);
        DLOG.Text((Frequency/1e9).GetText()+"GHz\t\t"+Tone1.GetText()+"dBm\t\t"+Tone2.GetText()+"dBm\t\t"+IP3low.GetText()+"dBm\t\t"+IP3high.GetText()+"\n");  
        
        
        IP3OutputFile[i][1]= IP3low;
        IP3OutputFile[i][2]= IP3high;
        
}   //End of frequency loop
  
  StringS IP3OutputFileName = SavePath+"OutputIP3"+SerialNum+".txt";         //Save output file
  WriteSVArray(IP3OutputFile, OutputFileHeaders, IP3OutputFileName);
    
  if (Test_Failed == true)
      TestResult= TM_FAIL;    
  else
      TestResult= TM_PASS;  
      
  RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_OUTPUT_OFF);
  RF.CloseAutoCalLoadBoard();   
      
	return TestResult;
}

//----------------------------------These are apps created for other people's experiments----------------------------------------------------//

TMResultS PortExpIsolation_SinglePort(IntS SrcModule, IntS SrcPort, IntS MeasModule, IntS MeasPort)
{ 
    TMResultS TestResult;
    BoolM Test_Failed = false;
    UnsignedS TNum = 0;
    StringS bin = "Fail";
    StringS DatalogString = "";
    FloatS DSA = 0;
    BoolS Split_Mux = 0;

    UnsignedS BRICK = 3;
    UnsignedS MUX = 1;
    
    StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);

    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);

    StringS1D Headers(2);
    StringS OutputFileName;
    FloatS2D OutputFile(2,NOP);
    FloatS1D S21(NOP); 
    
    BoolS1D SplitPorts(4);
    SplitPorts[0] = 0;      //Port1/5
    SplitPorts[1] = 0;      //Port2/6
    SplitPorts[2] = 0;      //Port3/7  
    SplitPorts[3] = 0;      //Port4/8

    Headers[0] = "Freq(Hz)";
    Headers[1] = "S21(dB)";

    FloatS LowLimit;
    FloatS HighLimit;
    StringS LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/LimitsTest.csv";

    double Data[NOP];
    double Freq[NOP];                    // Frequency array

    ViUInt32 retCount;                      // Return count from string I/O
    ViByte buffer[255];                     // Buffer for string I/O

    viPrintf(instr, (char*)"DISP:WIND1:TRAC1 ON\n"); 
    viPrintf(instr, (char*)"DISP:WIND1:TRAC2 OFF\n"); 
    viPrintf(instr, (char*)"DISP:WIND1:TRAC1:Y:RLEV -70\n");       //Lowers the reference level
    
    //LoadCalSet(MeasModule);
    AllDIO_Off();
    WriteVNARelay(1);         //Sets relays for VNA path vs. spectrum analyzer
    
    RF32AutoCal_DIO IOCard;
    IOCard.ConnectDevice("/dev/usb/hiddev%d");
    IOCard.Open();
      
    int DIOPort = 0;
    int value = 0; 
      
      if (SrcModule == 1)           
      {
           IOCard.Write(5, 0); //Choose DIO port and on/off value 
      }
      if (SrcModule == 2)             //If module = 1, relays switch to first half of port exp module
      { 
           IOCard.Write(5, 1); //Choose DIO port and on/off value
      }      
      if (MeasModule == 1)              
      {
           IOCard.Write(6, 0); //Choose DIO port and on/off value
      }
      
      if (MeasModule == 2) 
      {
           IOCard.Write(6, 1); //Choose DIO port and on/off value
      }
      if (MeasModule == 1 && MeasPort == 1)           //This section controls the relay for the first half of the port expansion module
      {
        DIOPort = 0;
        value = 1;
      }
      if (MeasModule == 1 && MeasPort == 2) 
      {
        DIOPort = 0;
        value = 2;
      }
      if (MeasModule == 1 && MeasPort == 3) 
      {
        DIOPort = 0;
        value = 4;
      }
      if (MeasModule == 1 && MeasPort == 4) 
      {
        DIOPort = 0;
        value = 8;
      }
      if (MeasModule == 1 && MeasPort == 5) 
      {
        DIOPort = 1;
        value = 1;
      }
      
      if (MeasModule == 2 && MeasPort == 1)           //This section controls the relay for the second half of the port expansion module
      {
        DIOPort = 1;
        value = 4;
      }
      if (MeasModule == 2 && MeasPort == 2) 
      {
        DIOPort = 1;
        value = 8;
      }
      if (MeasModule == 2 && MeasPort == 3) 
      {
        DIOPort = 2;
        value = 1;
      }
      if (MeasModule == 2 && MeasPort == 4) 
      {
        DIOPort = 2;
        value = 2;
      }
      if (MeasModule == 2 && MeasPort == 5) 
      {
        DIOPort = 2;
        value = 4;
      }

      LoadCalSet(MeasModule, 5);  
      IOCard.Write(DIOPort, value); 
      

    //viPrintf(instr, "DISP:WIND1:TRAC1:FEED 'MyMeas'\n"); 

    RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
    RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};
    RF_MUX_MODE GainModes[3] = {RF_MUX_SPLIT_PATH, RF_MUX_MUX_PATH, RF_MUX_BYPASS};

    RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
    RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2

    StringS AmpString;
       
    viPrintf(instr, (char*)"DISP:WIND1:TRAC1:SEL\n");       //Select S21 trace 
    viPrintf(instr, (char*)"CALC:PAR:SEL 'InsertionLoss1'\n");       //Select S21 trace  
for(IntS M=0; M<=1; M+=1)
{
    Split_Mux = !Split_Mux;
    for(IntS D=0; D<=1; D+=1)
    {
        switch(D)
        {
            case 0:
                DSA = 0;
            break;
            case 1:
                DSA = 31.5;
            break;
        }
       switch(SrcPort)
       {
       
         case 5:    //Bypass Port
            RFDIAG.SetMuxInput(BRICK, Modules[SrcModule-1], RF_MUX_BYPASS, 0);
            OutputFileName = "GainTest_BypassPort"+(SrcModule).GetText();         
         break; 
         
         default:
            if(!Split_Mux)      //If Split path
            {
                BoolS1D SplitPorts(4);
                SplitPorts[SrcPort-1] = 1;
                AmpString = "SplitPath";
                RFDIAG.SetMux(BRICK, Modules[SrcModule-1], GainModes[Split_Mux], 0, SplitPorts, DSA, 0);   //Sets Port Exp Path
                RFDIAG.SetMuxOutputTerminated(BRICK, Modules[MeasModule-1], Ports[MeasPort-1]); //Terminates a single port. Output dsa will be set to 31.75dBm
            }
            else if(Split_Mux)      //If MUX path
            {
                AmpString = "MuxPath";
                RFDIAG.SetMux(BRICK, Modules[SrcModule-1], GainModes[Split_Mux], 0, Ports[SrcPort-1], DSA, 0);   //Sets Port Exp Path
                RFDIAG.SetMuxOutputTerminated(BRICK, Modules[MeasModule-1], Ports[MeasPort-1]);  //Terminates a single port. Output dsa will be set to 31.75dBm
               // RFDIAG.SetMux(BRICK, RF_MODULE_5, RF_MUX_MUX_PATH, 0, RF_PORT_1, 0, 0);   //Sets Port Exp Path
            }

           // OutputFileName = "Isolation_"+AmpString+"_Port"+((MATH.Pow(SrcModule,3)-MATH.Pow(SrcModule,2))+SrcPort).GetText()+"toPort"+((MATH.Pow(MeasModule,3)-MATH.Pow(MeasModule,2))+MeasPort).GetText()+"_DSA"+DSA.GetText()+"_"+SerialNum+".txt"; 
           OutputFileName = "Isolation_"+AmpString+"_Port"+((MATH.Pow(SrcModule,3)-MATH.Pow(SrcModule,2))+SrcPort).GetText()+"toPort"+((MATH.Pow(MeasModule,3)-MATH.Pow(MeasModule,2))+MeasPort).GetText()+"_DSA"+DSA.GetText()+"_"+SerialNum+".txt"; 
        }
        // Trigger measurement and wait for completion
        viPrintf(instr, (char*)"SENS1:SWE:MODE SING\n");
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

        //
        // Read out measurement data
        //

        viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
        retCount = NOP; 
        viQueryf(instr, (char*)"CALC:X?\n", (char*)"%,#lf", &retCount, Freq);
        viQueryf(instr, (char*)"CALC:DATA? FDATA\n", (char*)"%,#lf", &retCount, Data);

        for (int i = 0; i < NOP; i++)
        {  
            OutputFile[0][i] = Freq[i];
            OutputFile[1][i] = Data[i];
            
            LowLimit = -200;
            HighLimit = -55;  
            
            FloatS FreqLog = (Freq[i])/1e9;
            FreqLog.SetPrecision(4);
            DLOG.Value(Data[i], LowLimit, HighLimit, "dB", AmpString+" Isolation Port "+((MATH.Pow(SrcModule,3)-MATH.Pow(SrcModule,2))+SrcPort).GetText()+" to Port "+((MATH.Pow(MeasModule,3)-MATH.Pow(MeasModule,2))+MeasPort).GetText()+", DSA="+DSA.GetText()+" , "+ FreqLog.GetText() + "GHz", bin, Test_Failed, ++TNum);
        }
        
        viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
        
      //  viPrintf(instr, (char*)"MMEM:STOR:TRAC:FORM:SNP DB\n");
      //  viPrintf(instr, (char*)"CALC:DATA:SNP:PORTs:Save '1,2', 'F:\\PortExpModuleData\\"+OutputFileName+".s2p'\n");
        //viPrintf(instr, "CALC:DATA:SNP:PORTs:Save '1,2', 'E:\\PortExpModuleData\\"+OutputFileName+".s2p'\n");
        //viPrintf(instr, "CALC:DATA:SNP:PORTs:Save '1,2', 'G:\\PortExpModuleData\\"+OutputFileName+".s2p'\n");
      //  viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

    //    OutputFile[1] = S21; 
        OutputFileName = SavePath+""+OutputFileName;
        WriteSVArray(OutputFile, Headers, OutputFileName);
    }
}

    AllDIO_Off();
    
    if (Test_Failed == true)
    TestResult= TM_FAIL;    
    else
    TestResult= TM_PASS;  

    return TestResult;
}

TMResultS PortExpIsolation()
{ 
    TMResultS TestResult;
    BoolM Test_Failed = false;
    UnsignedS TNum = 0;
    StringS bin = "Fail";
    StringS DatalogString = "";
    FloatS DSA = 0;
    BoolS Split_Mux = 0;

    UnsignedS BRICK = 3;
    UnsignedS MUX = 1;
    
    StringS SerialNum = SYSTEMDIAG.ReadSerialNumber(230, 0x11);

    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);

    StringS1D Headers(5);
    StringS OutputFileName;
    FloatS2D OutputFile(5,NOP);
    FloatS1D S21(NOP); 

    Headers[0] = "Freq(Hz)";
    Headers[1] = "Mux (dB)";
    Headers[2] = "Mux DSA max (dB)";
    Headers[3] = "Split (dB)";
    Headers[4] = "Split DSA max (dB)";

    FloatS LowLimit;
    FloatS HighLimit;
    StringS LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/LimitsTest.csv";

    double Data[NOP];
    double Freq[NOP];                    // Frequency array

    ViUInt32 retCount;                      // Return count from string I/O
    ViByte buffer[255];                     // Buffer for string I/O

    viPrintf(instr, (char*)"DISP:WIND1:TRAC1 ON\n"); 
    viPrintf(instr, (char*)"DISP:WIND1:TRAC2 OFF\n"); 
    viPrintf(instr, (char*)"DISP:WIND1:TRAC3 OFF\n");
    viPrintf(instr, (char*)"DISP:WIND1:TRAC1:Y:RLEV -70\n");       //Lowers the reference level
    
    AllDIO_Off();
    WriteVNARelay(1);         //Sets relays for VNA path vs. spectrum analyzer
    
    RF32AutoCal_DIO IOCard;
    IOCard.ConnectDevice("/dev/usb/hiddev%d");
    IOCard.Open();
    
    IntS MeasModule;
    IntS MeasPort;
    //IntS SrcPort = 1;
    //IntS MeasPort = 2;
    
    for(IntS SrcModule = 1; SrcModule<=2; SrcModule+=1)    
    {  
       for(IntS SrcPort = 1; SrcPort<=3; SrcPort+=1)
       {
            MeasModule = SrcModule;
            MeasPort = SrcPort+1;
            LoadCalSet(MeasModule, 5);
            int DIOPort = 0;
            int value = 0; 
            OutputFileName = "Isolation_Port"+((MATH.Pow(SrcModule,3)-MATH.Pow(SrcModule,2))+SrcPort).GetText()+"toPort"+((MATH.Pow(MeasModule,3)-MATH.Pow(MeasModule,2))+MeasPort).GetText()+"_"+SerialNum+".txt";
              
              if (SrcModule == 1)           
              {
                   IOCard.Write(5, 0); //Choose DIO port and on/off value 
              }
              if (SrcModule == 2)             //If module = 1, relays switch to first half of port exp module
              { 
                   IOCard.Write(5, 1); //Choose DIO port and on/off value
              }      
              if (MeasModule == 1)              
              {
                   IOCard.Write(6, 0); //Choose DIO port and on/off value
              }
              
              if (MeasModule == 2) 
              {
                   IOCard.Write(6, 1); //Choose DIO port and on/off value
              }
              if (MeasModule == 1 && MeasPort == 1)           //This section controls the relay for the first half of the port expansion module
              {
                DIOPort = 0;
                value = 1;
              }
              if (MeasModule == 1 && MeasPort == 2) 
              {
                DIOPort = 0;
                value = 2;
              }
              if (MeasModule == 1 && MeasPort == 3) 
              {
                DIOPort = 0;
                value = 4;
              }
              if (MeasModule == 1 && MeasPort == 4) 
              {
                DIOPort = 0;
                value = 8;
              }
              if (MeasModule == 1 && MeasPort == 5) 
              {
                DIOPort = 1;
                value = 1;
              }
              
              if (MeasModule == 2 && MeasPort == 1)           //This section controls the relay for the second half of the port expansion module
              {
                DIOPort = 1;
                value = 4;
              }
              if (MeasModule == 2 && MeasPort == 2) 
              {
                DIOPort = 1;
                value = 8;
              }
              if (MeasModule == 2 && MeasPort == 3) 
              {
                DIOPort = 2;
                value = 1;
              }
              if (MeasModule == 2 && MeasPort == 4) 
              {
                DIOPort = 2;
                value = 2;
              }
              if (MeasModule == 2 && MeasPort == 5) 
              {
                DIOPort = 2;
                value = 4;
              }

              IOCard.Write(DIOPort, value); 
              

            //viPrintf(instr, "DISP:WIND1:TRAC1:FEED 'MyMeas'\n"); 

            RF_PORT Ports[4] = {RF_PORT_1, RF_PORT_2, RF_PORT_3, RF_PORT_4};
            RF_MODULE Modules[2] = {RF_MODULE_1, RF_MODULE_5};
            RF_MUX_MODE GainModes[3] = {RF_MUX_SPLIT_PATH, RF_MUX_MUX_PATH, RF_MUX_BYPASS};

            RFDIAG.ResetMux(BRICK, RF_MODULE_1);      //Resets Module 1 Section 1
            RFDIAG.ResetMux(BRICK, RF_MODULE_5);      //Resets Module 1 Section 2

            StringS AmpString;
               
            viPrintf(instr, (char*)"DISP:WIND1:TRAC1:SEL\n");       //Select S21 trace 
            viPrintf(instr, (char*)"CALC:PAR:SEL 'InsertionLoss1'\n");       //Select S21 trace  
        for(IntS M=0; M<=1; M+=1)
        {
            Split_Mux = !Split_Mux;
            IntS Key = 1;
            for(IntS D=0; D<=1; D+=1)
            {
                switch(D)
                {
                    case 0:
                        DSA = 0;
                    break;
                    case 1:
                        DSA = 31.5;
                    break;
                }
               switch(SrcPort)
               {
               
                 case 5:    //Bypass Port
                    RFDIAG.SetMuxInput(BRICK, Modules[SrcModule-1], RF_MUX_BYPASS, 0);      
                 break; 
                 
                 default:
                    if(!Split_Mux)      //If Split path
                    {
                        BoolS1D SplitPorts(4);
        
                        SplitPorts[SrcPort-1] = 1;
                        AmpString = "SplitPath";
                        RFDIAG.SetMux(BRICK, Modules[SrcModule-1], GainModes[Split_Mux], 0, SplitPorts, DSA, 0);   //Sets Port Exp Path
                        RFDIAG.SetMuxOutputTerminated(BRICK, Modules[MeasModule-1], Ports[MeasPort-1]); //Terminates a single port. Output dsa will be set to 31.75dBm
                    }
                    else if(Split_Mux)      //If MUX path
                    {
                        AmpString = "MuxPath";
                        RFDIAG.SetMux(BRICK, Modules[SrcModule-1], GainModes[Split_Mux], 0, Ports[SrcPort-1], DSA, 0);   //Sets Port Exp Path
                        RFDIAG.SetMuxOutputTerminated(BRICK, Modules[MeasModule-1], Ports[MeasPort-1]);  //Terminates a single port. Output dsa will be set to 31.75dBm
                       // RFDIAG.SetMux(BRICK, RF_MODULE_5, RF_MUX_MUX_PATH, 0, RF_PORT_1, 0, 0);   //Sets Port Exp Path
                    }

                   // OutputFileName = "Isolation_"+AmpString+"_Port"+((MATH.Pow(SrcModule,3)-MATH.Pow(SrcModule,2))+SrcPort).GetText()+"toPort"+((MATH.Pow(MeasModule,3)-MATH.Pow(MeasModule,2))+MeasPort).GetText()+"_DSA"+DSA.GetText()+"_"+SerialNum+".txt";              

                }
                
                if(Split_Mux && !D)     //If Mux mode and DSA = 0, write first column of output file
                {
                    Key = 1;
                }
                if(Split_Mux && D)     //If Mux mode and DSA = Max, write second column of output file
                {
                    Key = 2;
                }
                if(!Split_Mux && !D)     //If Split mode and DSA = 0, write third column of output file
                {
                    Key = 3;
                }
                if(!Split_Mux && D)     //If Split mode and DSA = Max, write fourth column of output file
                {
                    Key = 4;
                }
                
                // Trigger measurement and wait for completion
                viPrintf(instr, (char*)"SENS1:SWE:MODE SING\n");
                viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");

                //
                // Read out measurement data
                //

                viPrintf(instr, (char*)"FORM:DATA ASCii,0\n");
                retCount = NOP; 
                viQueryf(instr, (char*)"CALC:X?\n", (char*)"%,#lf", &retCount, Freq);
                viQueryf(instr, (char*)"CALC:DATA? FDATA\n", (char*)"%,#lf", &retCount, Data);

                for (int i = 0; i < NOP; i++)
                {  
                    OutputFile[0][i] = Freq[i];
                    OutputFile[Key][i] = Data[i];
                    
                    LowLimit = -200;
                    HighLimit = -65;  
                    
                    FloatS FreqLog = (Freq[i])/1e9;
                    FreqLog.SetPrecision(4);
                    DLOG.Value(Data[i], LowLimit, HighLimit, "dB", AmpString+" Isolation Port "+((MATH.Pow(SrcModule,3)-MATH.Pow(SrcModule,2))+SrcPort).GetText()+" to Port "+((MATH.Pow(MeasModule,3)-MATH.Pow(MeasModule,2))+MeasPort).GetText()+", DSA="+DSA.GetText()+" , "+ FreqLog.GetText() + "GHz", bin, Test_Failed, ++TNum);
                }
                
                viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
                
               // viPrintf(instr, "MMEM:STOR:TRAC:FORM:SNP DB\n");
                //viPrintf(instr, "CALC:DATA:SNP:PORTs:Save '1,2', 'F:\\PortExpModuleData\\"+OutputFileName+".s2p'\n");
                //viPrintf(instr, "CALC:DATA:SNP:PORTs:Save '1,2', 'E:\\PortExpModuleData\\"+OutputFileName+".s2p'\n");
               // viPrintf(instr, "CALC:DATA:SNP:PORTs:Save '1,2', 'G:\\PortExpModuleData\\"+OutputFileName+".s2p'\n");
              //  viQueryf(instr, "*OPC?\n", "%*t");

               // OutputFile[1] = S21; 

            }
        }

            AllDIO_Off();
            OutputFileName = SavePath+""+OutputFileName;
             WriteSVArray(OutputFile, Headers, OutputFileName);
       }      
       

    }    
    if (Test_Failed == true)
    TestResult= TM_FAIL;    
    else
    TestResult= TM_PASS;  

    return TestResult;
}



//----------------------------------These are functions for controlling other instruments----------------------------------------------------//


TMResultS CMTInitializeVNA()        //Runs VNA Initialization with Calibration (execute on first run)
{
    
  TMResultS TestResult;
  TIME.Wait(150msec);
  DLOG.Text("\nEnsure VNA Software is running before continuing, and that 'Ready' is displayed in the bottom right corner of the software.");
  DLOG.Text("Software is located in /RF_DATA/PortExpansionFiles/CMT_S2VNA\n");
  IntS OpenVNASoftware = PromptUserForOk_NoBanner();               //Waits for user to make connection
  if(!OpenVNASoftware){ DLOG.Text("Program Quit by Operator\n"); 
  TestResult= TM_FAIL;
  return TestResult;}
  
  ViStatus status;                        // Error checking
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
	
  //status = viClose(instr);
	//status = viClose(defaultRM);
	status = viOpenDefaultRM(&defaultRM);

	if (status < VI_SUCCESS)
	{
    printf("Can't initialize VISA\n");
    TestResult = TM_FAIL;
		return TestResult;
	}

	status = viOpen(defaultRM, (char*)"TCPIP::127.0.0.1::5025::SOCKET", VI_NULL, 10000, &instr);

  TIME.Wait(200msec);
  
	if (status < VI_SUCCESS)
	{
    printf("Failed to establish a conenction with VNA\n");
    TestResult = TM_FAIL;
		return TestResult;
	}
	//
	// Set timeout
	//
	viSetAttribute(instr, VI_ATTR_TMO_VALUE, 5000);
	//
	// Enable terminal character
	//
	viSetAttribute(instr, VI_ATTR_TERMCHAR_EN, VI_TRUE);
	viSetAttribute(instr, VI_ATTR_TERMCHAR, '\n');
  //
	// Set buffer size for data transfer
	//
	viSetBuf(instr, VI_READ_BUF, 50000);    
	//
	// Read ID string from Analyzer
	//
	viPrintf(instr, (char*)"*IDN?\n");
	viRead(instr, buffer, sizeof(buffer), &retCount);
	printf("\n*IDN? Returned %d bytes: %.*s\n\n", retCount, retCount, buffer);
	//
	// Set up the Analyzer
	//
	
	viPrintf(instr, (char*)"SYST:PRES\n");                      //Pre-set VNA to default settings   
  //viPrintf(instr, (char*)"DISP:WIND1:STATe OFF\n");
  viPrintf(instr, (char*)"DISP:WIND1:ACT\n");
  
  viPrintf(instr, (char*)"SENS1:SWE:POIN %d\n", NOP);         //Set number of sweep points
	viPrintf(instr, (char*)"SENS1:FREQ:STAR %f\n", StartFreq);		//Set Start Freq
	viPrintf(instr, (char*)"SENS1:FREQ:STOP %f\n", StopFreq);		//Set Stop Freq
    
  viPrintf(instr, (char*)"CALC:PAR:COUN 2\n");    //Sets the number of traces
	viPrintf(instr, (char*)"CALC:PAR1:DEF S21\n");            //Define S21 trace
  viPrintf(instr, (char*)"CALC:PAR2:DEF S11\n");            //Define S11 trace
 // viPrintf(instr, (char*)"CALC:PAR3:DEF S22\n");            //Define S22 trace
  
 // viPrintf(instr, (char*)"DISP:WIND1:TRAC1:FEED 'InsertionLoss1'\n"); 
  // viPrintf(instr, (char*)"DISP:WIND2:TRAC1:FEED 'InsertionLoss2'\n"); 
 // viPrintf(instr, (char*)"DISP:WIND1:TRAC2:FEED 'InputReturnLoss'\n");
  // viPrintf(instr, (char*)"DISP:WIND4:TRAC1:FEED 'OutputReturnLoss'\n");
  
  viPrintf(instr, (char*)"CALC:PAR:MNUM 1\n");
	viPrintf(instr, (char*)"CALC1:FORM MLOG\n");
  viPrintf(instr, (char*)"SENS1:BAND 1e3\n");
  viPrintf(instr, (char*)"SOUR:POW:LEV 10 \n");   //Sets source power to 10dBm
  
  viPrintf(instr, (char*)"CALC:PAR1:SEL\n");      //Sets smoothing aperature to .95% for each trace
  viPrintf(instr, (char*)"CALC:SMO ON\n");     //Turns on smoothing
	viPrintf(instr, (char*)"CALC:SMO:APER 3\n");
    
  viPrintf(instr, (char*)"CALC:PAR2:SEL\n");
  viPrintf(instr, (char*)"CALC:SMO ON\n");     //Turns on smoothing
	viPrintf(instr, (char*)"CALC:SMO:APER 3\n");
   /* 
  viPrintf(instr, "CALC:PAR3:SEL\n");
  viPrintf(instr, "CALC:SMO ON\n");     //Turns on smoothing
	viPrintf(instr, "CALC:SMO:APER 3\n");
*/
  //viClose(defaultRM);  
  TestResult= TM_NOTEST;
  return TestResult;
}

TMResultS CMTCalibrateVNA(IntS Module)
{
    TMResultS TestResult;
    ViUInt32 retCount;                      // Return count from string I/O
	  ViByte buffer[255];                     // Buffer for string I/O
    
    std::string cal_option;
    std::string setup_cal;
    std::string complete_cal;
    IntS SetupCalResult;
    IntS CalResult;
    cal_option = "Run VNA Calibration?";
    BoolS CalOptionResult = PromptUserForYesNo(cal_option);
    
    switch(CalOptionResult)      //Give user the option to calibrate the VNA or skip
    {
        case 0:     //Skip Calibration
          DLOG.Text("Skipping Calibration\n");            
            
        break;
        
        case 1:     //Run Calibration
      
        switch(Module)   
        {                     
                case 1:         //Calibrate only module 1
                    //Module 1 Cal    
                    WriteVNARelay(1);
                    WritePortRelay(1,5);
                    
                    DLOG.Text("\n");
                    setup_cal = "Please make the following connections:\n Module 1 Input --> AutoCal Port A\n Bypass 1 Output --> AutoCal Port B";       
                    SetupCalResult = PromptUserForOk(setup_cal);
                    
                    if(!SetupCalResult)
                    { 
                        DLOG.Text("Program Quit by Operator\n"); 
                        TestResult= TM_FAIL;
                        return TestResult;
                    }   
                 
                    viPrintf(instr, (char*)"SENS1:CORR:COLL:ECAL:SOLT2 1,2\n");  //Executes full two-port calibration between the specified 2 ports
                    viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
                    
                    viPrintf(instr, (char*)"MMEM:STOR:CHAN:CAL '\\opt\\ltx_nic\\calfiles\\PortExp_Mod1Port5'\n");     //Saves the calibration
                    viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
          
                    DLOG.Text("\n");
                    complete_cal = "Complete Auto Calibration before continuing";       //This prompt is to ensure program does not continue while calibrating
                    CalResult = PromptUserForOk(complete_cal);
                    if(!CalResult){ DLOG.Text("Program Quit by Operator\n"); 
                    TestResult= TM_FAIL;
                    return TestResult;}
                
                    AllDIO_Off();                  
                    
                break;
                
                case 2:         //Calibrate only module 2
                    //Module 2 Cal
                    WriteVNARelay(1);
                    WritePortRelay(2,5);
                    
                    DLOG.Text("\n");
                    setup_cal = "Please make the following connections:\n Module 2 Input --> AutoCal Port A\n Bypass 2 Output --> AutoCal Port B";       
                    SetupCalResult = PromptUserForOk(setup_cal);
                    
                    if(!SetupCalResult)
                    { 
                        DLOG.Text("Program Quit by Operator\n"); 
                        TestResult= TM_FAIL;
                        return TestResult;
                    }   
                    
                    viPrintf(instr, (char*)"SENS1:CORR:COLL:ECAL:SOLT2 1,2\n");  //Executes full two-port calibration between the specified 2 ports
                    viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
                    
                    viPrintf(instr, (char*)"MMEM:STOR:CHAN:CAL '\\opt\\ltx_nic\\calfiles\\PortExp_Mod2Port5'\n");     //Saves the calibration
                    viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
     
                    DLOG.Text("\n");
                    complete_cal = "Complete Auto Calibration before continuing";       //This prompt is to ensure program does not continue while calibrating
                    CalResult = PromptUserForOk(complete_cal);
                    if(!CalResult){ DLOG.Text("Program Quit by Operator\n"); 
                    TestResult= TM_FAIL;
                    return TestResult;}
                    
                    AllDIO_Off();  
                break;
                
                case 0:                  //Calibrate modules 1 and 2
                    //Module 1 Cal    
                    WriteVNARelay(1);
                    WritePortRelay(1,5);
                    
                    DLOG.Text("\n");
                    setup_cal = "Please make the following connections:\n Module 1 Input --> AutoCal Port A\n Bypass 1 Output --> AutoCal Port B";       
                    SetupCalResult = PromptUserForOk(setup_cal);
                    
                    if(!SetupCalResult)
                    { 
                        DLOG.Text("Program Quit by Operator\n"); 
                        TestResult= TM_FAIL;
                        return TestResult;
                    }   
                 
                    viPrintf(instr, (char*)"SENS1:CORR:COLL:ECAL:SOLT2 1,2\n");  //Executes full two-port calibration between the specified 2 ports
                    viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
                    
                    viPrintf(instr, (char*)"MMEM:STOR:CHAN:CAL '\\opt\\ltx_nic\\calfiles\\PortExp_Mod1Port5'\n");     //Saves the calibration
                    viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
          
                    DLOG.Text("\n");
                    complete_cal = "Complete Auto Calibration before continuing";       //This prompt is to ensure program does not continue while calibrating
                    CalResult = PromptUserForOk(complete_cal);
                    if(!CalResult){ DLOG.Text("Program Quit by Operator\n"); 
                    TestResult= TM_FAIL;
                    return TestResult;}
                
                    AllDIO_Off();                  
            
                    //Module 2 Cal
                    WriteVNARelay(1);
                    WritePortRelay(2,5);
                    
                    DLOG.Text("\n");
                    setup_cal = "Please make the following connections:\n Module 2 Input --> AutoCal Port A\n Bypass 2 Output --> AutoCal Port B";       
                    SetupCalResult = PromptUserForOk(setup_cal);
                    
                    if(!SetupCalResult)
                    { 
                        DLOG.Text("Program Quit by Operator\n"); 
                        TestResult= TM_FAIL;
                        return TestResult;
                    }   
                    
                    viPrintf(instr, (char*)"SENS1:CORR:COLL:ECAL:SOLT2 1,2\n");  //Executes full two-port calibration between the specified 2 ports
                    viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
                    
                    viPrintf(instr, (char*)"MMEM:STOR:CHAN:CAL '\\opt\\ltx_nic\\calfiles\\PortExp_Mod2Port5'\n");     //Saves the calibration
                    viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
     
                    DLOG.Text("\n");
                    complete_cal = "Complete Auto Calibration before continuing";       //This prompt is to ensure program does not continue while calibrating
                    CalResult = PromptUserForOk(complete_cal);
                    if(!CalResult){ DLOG.Text("Program Quit by Operator\n"); 
                    TestResult= TM_FAIL;
                    return TestResult;}
                    
                    AllDIO_Off(); 
                
                break;
        }
        break;
    }
/*    
  std::string module_install = "Connect Module 1 and 2 Input Cables to their labeled fixture ports\nInstall Port Expansion Module into Test Fixture Now";
  TIME.Wait(100msec);
  IntS InstallModule = PromptUserForOk(module_install);               //Waits for user to make connection
  if(!InstallModule){ DLOG.Text("Program Quit by Operator\n"); 
  TestResult= TM_FAIL;
  return TestResult;}
*/  
  TestResult= TM_NOTEST;
  return TestResult;
}

TMResultS CMT_Reconnect()
{

    TMResultS TestResult;
  
    ViStatus status;                        // Error checking
    	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
    
    status = viOpenDefaultRM(&defaultRM);

    if (status < VI_SUCCESS)
    {
        printf("Can't initialize VISA\n");
        TestResult = TM_FAIL;
        return TestResult;
    }
   
    status = viOpen(defaultRM, (char*)"TCPIP::127.0.0.1::5025::SOCKET", VI_NULL, VI_NULL, &instr);

    if (status < VI_SUCCESS)
    {
        printf("Failed to establish a conenction with VNA\n");
        TestResult = TM_FAIL;
        return TestResult;
    }
    
   viPrintf(instr, (char*)"*IDN?\n");
	  viRead(instr, buffer, sizeof(buffer), &retCount);
	  printf("\n*IDN? Returned %d bytes: %.*s\n\n", retCount, retCount, buffer);
      
    return TestResult;
}

TMResultS InitializeFSW()
{
TMResultS TestResult;

  ViStatus status;                        // Error checking
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
	
	status = viOpenDefaultRM(&defaultRM);

	if (status < VI_SUCCESS)
	{
    printf("Can't initialize VISA\n");
    TestResult = TM_FAIL;
		return TestResult;
	}
   
    StringS viOpenAddr = "TCPIP::"+FSWIPAddress+"::INSTR";
	status = viOpen(defaultRM, (char*)((const char*)viOpenAddr), VI_NULL, VI_NULL, &instr);

	if (status < VI_SUCCESS)
	{
    printf("Failed to establish a conenction with FSW\n");
    TestResult = TM_FAIL;
		return TestResult;
	}
	//
	// Set timeout
	//
	viSetAttribute(instr, VI_ATTR_TMO_VALUE, 20000);
	//
	// Enable terminal character
	//
	viSetAttribute(instr, VI_ATTR_TERMCHAR_EN, VI_TRUE);
	viSetAttribute(instr, VI_ATTR_TERMCHAR, '\n');
  //
	// Set buffer size for data transfer
	//
	viSetBuf(instr, VI_READ_BUF, 50000);    
	//
	// Read ID string from Analyzer
	//
	viPrintf(instr, (char*)"*IDN?\n");
	viRead(instr, buffer, sizeof(buffer), &retCount);
	printf("*IDN? Returned %d bytes: %.*s\n\n", retCount, retCount, buffer);
	//
	// Set up the Analyzer
	//
  viPrintf(instr, (char*)"SYST:PRES\n");                      //Pre-set VNA to default settings   
 // viPrintf(instr, (char*)"INST:MODE:SAN\n");                 //Changes mode to spectrum analyzer
 // viPrintf(instr, (char*)"DISP:TRAC:Y:RLEV 0dBm %f\n", StartFreq);  //Sets Reference level
	viPrintf(instr, (char*)"SENS:FREQ:STAR %f\n", StartFreq);		//Set Start Freq
	viPrintf(instr, (char*)"SENS:FREQ:STOP %f\n", StopFreq);		//Set Stop Freq
  viPrintf(instr, (char*)"SENS:BAND:RES 1e6\n");
    
    
  TestResult = TM_PASS;  
  return TestResult;    
}

void REInitializeFSW()
{
  ViStatus status;                        // Error checking
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
	
	status = viOpenDefaultRM(&defaultRM);

	if (status < VI_SUCCESS)
	{
    printf("Can't initialize VISA\n");
	}
   
    StringS viOpenAddr = "TCPIP::"+FSWIPAddress+"::INSTR";

	status = viOpen(defaultRM, (char*)((const char*)viOpenAddr), VI_NULL, VI_NULL, &instr);

	if (status < VI_SUCCESS)
	{
    printf("Failed to establish a conenction with FSW\n");
	}
	//
	// Set timeout
	//
	viSetAttribute(instr, VI_ATTR_TMO_VALUE, 20000);
	//
	// Enable terminal character
	//
	viSetAttribute(instr, VI_ATTR_TERMCHAR_EN, VI_TRUE);
	viSetAttribute(instr, VI_ATTR_TERMCHAR, '\n');
  //
	// Set buffer size for data transfer
	//
	viSetBuf(instr, VI_READ_BUF, 50000);    
}

TMResultS KeysightInitializeVNA()        //Runs VNA Initialization with Calibration (execute on first run)
{
  TMResultS TestResult;
  
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
    
  ViStatus status;                        // Error checking
	
	status = viOpenDefaultRM(&defaultRM);

	if (status < VI_SUCCESS)
	{
    printf("Can't initialize VISA\n");
    return TM_FAIL;
	}
   
    StringS viOpenAddr = "TCPIP0::"+VNAIPAddress+"::INSTR";
	status = viOpen(defaultRM, (char*)((const char*)viOpenAddr), VI_NULL, VI_NULL, &instr);
  TIME.Wait(200msec);  
	if (status < VI_SUCCESS)
	{
    printf("Failed to establish a conenction with VNA\n");
    return TM_FAIL;
	}  
  //EstablishPNAConnection();
    
	//
	// Set timeout
	//
	viSetAttribute(instr, VI_ATTR_TMO_VALUE, 20000);
	//
	// Enable terminal character
	//
	viSetAttribute(instr, VI_ATTR_TERMCHAR_EN, VI_TRUE);
	viSetAttribute(instr, VI_ATTR_TERMCHAR, '\n');
  //
	// Set buffer size for data transfer
	//
	viSetBuf(instr, VI_READ_BUF, 50000);  
	//
	// Read ID string from Analyzer
	//
	viPrintf(instr, (char*)"*IDN?\n");
	viRead(instr, buffer, sizeof(buffer), &retCount);
	printf("\n*IDN? Returned %d bytes: %.*s\n\n", retCount, retCount, buffer);
    
	//
	// Set up the Analyzer
	//
	
	viPrintf(instr, (char*)"SYST:PRES\n");                      //Pre-set VNA to default settings   
  viPrintf(instr, (char*)"DISP:WIND1:STATe OFF\n");
  viPrintf(instr, (char*)"DISP:WIND1:STATe ON\n");
  //viPrintf(instr, "DISP:WIND2:STATe ON\n");
  //viPrintf(instr, "DISP:WIND3:STATe ON\n");
  //viPrintf(instr, "DISP:WIND4:STATe ON\n");

  viPrintf(instr, (char*)"SENS1:SWE:POIN %d\n", NOP);         //Set number of sweep points
	viPrintf(instr, (char*)"SENS1:FREQ:STAR %f\n", StartFreq);		//Set Start Freq
	viPrintf(instr, (char*)"SENS1:FREQ:STOP %f\n", StopFreq);		//Set Stop Freq
	viPrintf(instr, (char*)"CALC:PAR:DEF:EXT 'InsertionLoss1',S21\n");            //Define S21 trace
  //viPrintf(instr, (char*)"CALC:PAR:DEF:EXT 'InsertionLoss2',S12\n");            //Define S12 trace
  viPrintf(instr, (char*)"CALC:PAR:DEF:EXT 'InputReturnLoss',S11\n");            //Define S11 trace
  viPrintf(instr, (char*)"CALC:PAR:DEF:EXT 'OutputReturnLoss',S22\n");            //Define S22 trace
  
  viPrintf(instr, (char*)"DISP:WIND1:TRAC1:FEED 'InsertionLoss1'\n"); 
 // viPrintf(instr, (char*)"DISP:WIND2:TRAC1:FEED 'InsertionLoss2'\n"); 
  viPrintf(instr, (char*)"DISP:WIND1:TRAC2:FEED 'InputReturnLoss'\n");
  viPrintf(instr, (char*)"DISP:WIND1:TRAC3:FEED 'OutputReturnLoss'\n");
  
  viPrintf(instr, (char*)"CALC:PAR:MNUM 1\n");
	viPrintf(instr, (char*)"CALC:FORM MLOG\n");
  //viPrintf(instr, (char*)"SENS1:BAND 15e3\n"); 
  //viPrintf(instr, (char*)"SENS1:BAND 5e3\n"); 
  viPrintf(instr, (char*)"SENS1:BAND 1e3\n"); 
  viPrintf(instr, (char*)"SOUR:POW1:LEV 10 \n");   //Sets source power to 10dBm
  
  viPrintf(instr, (char*)"CALC:PAR:SEL 'InsertionLoss1'\n");      //Sets smoothing aperature to .95% for each trace
  viPrintf(instr, (char*)"CALC:SMO ON\n");     //Turns on smoothing
	viPrintf(instr, (char*)"CALC:SMO:APER .95\n");
    
  viPrintf(instr, (char*)"CALC:PAR:SEL 'InputReturnLoss'\n");
  viPrintf(instr, (char*)"CALC:SMO ON\n");     //Turns on smoothing
	viPrintf(instr, (char*)"CALC:SMO:APER .95\n");
    
  viPrintf(instr, (char*)"CALC:PAR:SEL 'OutputReturnLoss'\n");
  viPrintf(instr, (char*)"CALC:SMO ON\n");     //Turns on smoothing
	viPrintf(instr, (char*)"CALC:SMO:APER .95\n");
  

  TestResult= TM_NOTEST;
  return TestResult;
}

TMResultS KeysightCalibrateVNA()
{
    TMResultS TestResult;
    ViUInt32 retCount;                      // Return count from string I/O
	  ViByte buffer[255];                     // Buffer for string I/O
    
    std::string cal_option;
    cal_option = "Run VNA Calibration?";
    BoolS CalOptionResult = PromptUserForYesNo(cal_option);
    
    switch(CalOptionResult)      //Give user the option to calibrate the VNA or skip
    {
        case 0:     //Skip Calibration
          DLOG.Text("Skipping Calibration\n");  
          AllDIO_Off(); 
          TestResult = TM_PASS;  
          return TestResult;           
            
        break;
        
        case 1:     //Run Calibration
        
        /*
            for (IntS Port=1; Port<=1; Port+=1)     //Run Calibration for module 1 
            {
                WriteVNARelay(1);
                //WritePortRelay(1, Port);           //Sets the path necessary for calibration
                WritePortRelay(1, 1);           //Sets the path necessary for calibration
                //viPrintf(instr, "SENS1:CORR:CSET:DEL 'PortExpFixture_Mod1'\n");
                viPrintf(instr, (char*)"SENS1:CORR:CSET:DEL 'PortExp_Mod1Port"+Port.GetText()+"'\n");
                viQueryf(instr, (char*)"*OPC?\n", "%*t");
                
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CONN:PORT1 'APC 2.4 female'\n");    //Specify DUT connectors
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CONN:PORT2 'APC 2.4 female'\n"); 

                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CKIT:PORT1 'N4693-60001 ECal'\n");      //Specify the ECal module being used
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CKIT:PORT2 'N4693-60001 ECal'\n");
                
                ViUInt32 numSteps;
                //viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:INIT 'PortExpFixture_Mod1'\n");
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:INIT\n");
                
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:STEP?\n");
                viRead(instr, buffer, sizeof(buffer), &numSteps);
                
                DLOG.Text("Connect Module 1 Input and Port 1 Output to ECal Module");
                for(IntS i=1; i<=numSteps; i+=1)                          //Loop that prompts and performs each step of the ECal
                {
                       
                       viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:DESC? "+i.GetText()+"\n");     //Prompt the user to make connection
                     //  viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:DESC? 1\n");     //Prompt the user to make connection
                       viRead(instr, buffer, sizeof(buffer), &retCount);
                       DLOG.Text("\n"); 
                       printf("%.*s\n\n", retCount, buffer);
                     
                       //DLOG.Text("Connect Module 1 Input and Port "+Port.GetText()+" Output to ECal Module"); 
                      //DLOG.Text("Connect Module 1 Input and Port 1 Output to ECal Module");
                       IntS CalStep = PromptUserForOk_NoBanner();               //Waits for user to make connection
                       if(!CalStep){ DLOG.Text("Program Quit by Operator\n"); 
                       TestResult= TM_NOTEST;
                       return TestResult;}  
                       
                       viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:ACQ STAN"+i.GetText()+"\n");   
                       viQueryf(instr, (char*)"*OPC?\n", "%*t");
                 }
                
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:SAVE:IMMEDIATE 1\n");     //Saves the calibration
                viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
                //viPrintf(instr, (char*)"SENS1:CORR:CSET:NAME 'PortExpFixture_Mod1'\n");     //Saves the calibration
                viPrintf(instr, (char*)"SENS1:CORR:CSET:NAME 'PortExp_Mod1Port"+Port.GetText()+"'\n");     //Saves the calibration
                viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
       
                DLOG.Text("\n");
                //DLOG.Text("Calibration for Port Exp Module 1 Complete\n"); 
                DLOG.Text("Calibration for Module 1 Port "+Port.GetText()+" Complete\n"); 
                AllDIO_Off();
            }
            */
                //Bypass Port 1 Calibration        
          
                WriteVNARelay(1);
                //WritePortRelay(1, Port);           //Sets the path necessary for calibration
                WritePortRelay(1, 5);           //Sets the path necessary for calibration
                //viPrintf(instr, "SENS1:CORR:CSET:DEL 'PortExpFixture_Bypass1'\n");
                viPrintf(instr, (char*)"SENS1:CORR:CSET:DEL 'PortExp_Mod1Port5'\n");
                viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
                
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CONN:PORT1 'APC 2.4 female'\n");    //Specify DUT connectors
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CONN:PORT2 'APC 2.4 female'\n"); 

                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CKIT:PORT1 'N4693-60001 ECal'\n");      //Specify the ECal module being used
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CKIT:PORT2 'N4693-60001 ECal'\n");
                
                ViUInt32 numSteps;
                //viPrintf(instr, "SENS1:CORR:COLL:GUID:INIT 'PortExpFixture_Mod1'\n");
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:INIT\n");
                
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:STEP?\n");
                viRead(instr, buffer, sizeof(buffer), &numSteps);
                
                DLOG.Text("Port 1 = Module 1 Input"); 
                DLOG.Text("Port 2 = Bypass Port 1 Output");
                for(IntS i=1; i<=numSteps; i+=1)                          //Loop that prompts and performs each step of the ECal
                {
                       StringS viPrintInput1 = "SENS1:CORR:COLL:GUID:DESC? "+i.GetText()+"\n";
                       viPrintf(instr, (char*)((const char*)viPrintInput1));     //Prompt the user to make connection
                     //  viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:DESC? 1\n");     //Prompt the user to make connection
                       viRead(instr, buffer, sizeof(buffer), &retCount);
                       DLOG.Text("\n"); 
                       printf("%.*s\n\n", retCount, buffer);
                     
                       //DLOG.Text("Connect Calibration Module 1 and Port "+Port.GetText()+" to ECal Module"); 
                       //DLOG.Text("Connect Module 1 Input and Bypass Port 1 Output to ECal Module");
                       IntS CalStep = PromptUserForOk_NoBanner();               //Waits for user to make connection
                       if(!CalStep){ DLOG.Text("Program Quit by Operator\n"); 
                       TestResult= TM_NOTEST;
                       return TestResult;}  
                       
                       StringS viPrintInput2 = "SENS1:CORR:COLL:GUID:ACQ STAN"+i.GetText()+"\n";
                       viPrintf(instr, (char*)((const char*)viPrintInput2));   
                       viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
                 }
                
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:SAVE:IMMEDIATE 1\n");     //Saves the calibration
                viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
                //viPrintf(instr, "SENS1:CORR:CSET:NAME 'PortExpFixture_Bypass1'\n");     //Saves the calibration
                viPrintf(instr, (char*)"SENS1:CORR:CSET:NAME 'PortExp_Mod1Port5'\n");     //Saves the calibration
                viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
       
                DLOG.Text("\n");
                DLOG.Text("Calibration for Bypass Port 1 Complete\n"); 
                //DLOG.Text("Calibration for Module 1 Port "+Port.GetText()+" Complete\n"); 
                AllDIO_Off();
            /*
            for (IntS Port=1; Port<=1; Port+=1)     //Run Calibration for module 2
            {
                WriteVNARelay(1);
                WritePortRelay(2, Port);           //Sets the path necessary for calibration
               //WritePortRelay(2, 1);
                //viPrintf(instr, "SENS1:CORR:CSET:DEL 'PortExpFixture_Mod2'\n");
                viPrintf(instr, (char*)"SENS1:CORR:CSET:DEL 'PortExp_Mod2Port"+Port.GetText()+"'\n");
                viQueryf(instr, (char*)"*OPC?\n", "%*t");
                
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CONN:PORT1 'APC 2.4 female'\n");    //Specify DUT connectors
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CONN:PORT2 'APC 2.4 female'\n"); 

                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CKIT:PORT1 'N4693-60001 ECal'\n");      //Specify the ECal module being used
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CKIT:PORT2 'N4693-60001 ECal'\n");
                
                ViUInt32 numSteps;
                //viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:INIT 'PortExpFixture_Mod2'\n");
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:INIT\n");
                
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:STEP?\n");
                viRead(instr, buffer, sizeof(buffer), &numSteps);
                DLOG.Text("Connect Module 2 Input and Port 4 Output to ECal Module"); 
                for(IntS i=1; i<=numSteps; i+=1)                          //Loop that prompts and performs each step of the ECal
                {
                       
                       viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:DESC? "+i.GetText()+"\n");     //Prompt the user to make connection
                     //  viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:DESC? 1\n");     //Prompt the user to make connection
                       viRead(instr, buffer, sizeof(buffer), &retCount);
                       DLOG.Text("\n"); 
                       printf("%.*s\n\n", retCount, buffer);
                     
                      // DLOG.Text("Connect Module 2 Input and Port "+Port.GetText()+" Output to ECal Module"); 
                       //DLOG.Text("Connect Module 2 Input and Port 4 Output to ECal Module"); 
                       IntS CalStep = PromptUserForOk_NoBanner();               //Waits for user to make connection
                       if(!CalStep){ DLOG.Text("Program Quit by Operator\n"); 
                       TestResult= TM_NOTEST;
                       return TestResult;}  
                       
                       viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:ACQ STAN"+i.GetText()+"\n");   
                       viQueryf(instr, (char*)"*OPC?\n", "%*t");
                 }
                
                viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:SAVE:IMMEDIATE 1\n");     //Saves the calibration
                viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
                //viPrintf(instr, "SENS1:CORR:CSET:NAME 'PortExpFixture_Mod2'\n");     //Saves the calibration
                viPrintf(instr, (char*)"SENS1:CORR:CSET:NAME 'PortExp_Mod2Port"+Port.GetText()+"'\n");     //Saves the calibration
                viQueryf(instr, (char*)"*OPC?\n", "%*t");
                DLOG.Text("\n");
                DLOG.Text("Calibration for Port Exp Module 2 Complete\n"); 
                //DLOG.Text("Calibration for Module 2 Port "+Port.GetText()+" Complete\n"); 
                AllDIO_Off();
            }
          */
          //Bypass Path 2 Calibration
            WriteVNARelay(1);
           // WritePortRelay(2, Port);           //Sets the path necessary for calibration
            WritePortRelay(2, 5);
            //viPrintf(instr, "SENS1:CORR:CSET:DEL 'PortExpFixture_Bypass2'\n");
            viPrintf(instr, (char*)"SENS1:CORR:CSET:DEL 'PortExp_Mod2Port5'\n");
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            
            viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CONN:PORT1 'APC 2.4 female'\n");    //Specify DUT connectors
            viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CONN:PORT2 'APC 2.4 female'\n"); 

            viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CKIT:PORT1 'N4693-60001 ECal'\n");      //Specify the ECal module being used
            viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:CKIT:PORT2 'N4693-60001 ECal'\n");
            
            //ViUInt32 numSteps;
            //viPrintf(instr, "SENS1:CORR:COLL:GUID:INIT 'PortExpFixture_Mod2'\n");
            viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:INIT\n");
            
            viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:STEP?\n");
            viRead(instr, buffer, sizeof(buffer), &numSteps);
            
            DLOG.Text("Port 1 = Module 2 Input"); 
            DLOG.Text("Port 2 = Bypass Port 2 Output");            
            for(IntS i=1; i<=numSteps; i+=1)                          //Loop that prompts and performs each step of the ECal
            {
                   
                   StringS viPrintInput1 = "SENS1:CORR:COLL:GUID:DESC? "+i.GetText()+"\n";
                   viPrintf(instr, (char*)((const char*)viPrintInput1));     //Prompt the user to make connection
                 //  viPrintf(instr, "SENS1:CORR:COLL:GUID:DESC? 1\n");     //Prompt the user to make connection
                   viRead(instr, buffer, sizeof(buffer), &retCount);
                   DLOG.Text("\n"); 
                   printf("%.*s\n\n", retCount, buffer);
                 
                  // DLOG.Text("Connect Module 2 Input and Port "+Port.GetText()+" to ECal Module"); 
                   //DLOG.Text("Connect Module 2 Input and Bypass 2 Output to ECal Module"); 
                   IntS CalStep = PromptUserForOk_NoBanner();               //Waits for user to make connection
                   if(!CalStep){ DLOG.Text("Program Quit by Operator\n"); 
                   TestResult= TM_NOTEST;
                   return TestResult;}  
                   
                   StringS viPrintInput2 = "SENS1:CORR:COLL:GUID:ACQ STAN"+i.GetText()+"\n";
                   viPrintf(instr, (char*)((const char*)viPrintInput2));   
                   viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
             }
            
            viPrintf(instr, (char*)"SENS1:CORR:COLL:GUID:SAVE:IMMEDIATE 1\n");     //Saves the calibration
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            //viPrintf(instr, "SENS1:CORR:CSET:NAME 'PortExpFixture_Bypass2'\n");     //Saves the calibration
            viPrintf(instr, (char*)"SENS1:CORR:CSET:NAME 'PortExp_Mod2Port5'\n");     //Saves the calibration
            viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
            DLOG.Text("\n");
            DLOG.Text("Calibration for Bypass Port 2 Complete\n"); 
            //DLOG.Text("Calibration for Module 2 Port "+Port.GetText()+" Complete\n"); 
            AllDIO_Off();
        
      TestResult = TM_PASS;  
      return TestResult;
    
    break;
    
}
  TestResult= TM_NOTEST;
  return TestResult;
}


void VNAReconnect()        
{
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O
    
  ViStatus status;                        // Error checking
	
	status = viOpenDefaultRM(&defaultRM);

	if (status < VI_SUCCESS)
	{
    printf("Can't initialize VISA\n");
	}
   
    StringS viOpenInput = "TCPIP0::"+VNAIPAddress+"::INSTR";
	status = viOpen(defaultRM, (char*)((const char*)viOpenInput), VI_NULL, VI_NULL, &instr);

	if (status < VI_SUCCESS)
	{
    printf("Failed to establish a conenction with VNA\n");
	}  
    
	//
	// Set timeout
	//
	viSetAttribute(instr, VI_ATTR_TMO_VALUE, 20000);
	//
	// Enable terminal character
	//
	viSetAttribute(instr, VI_ATTR_TERMCHAR_EN, VI_TRUE);
	viSetAttribute(instr, VI_ATTR_TERMCHAR, '\n');
  //
	// Set buffer size for data transfer
	//
	viSetBuf(instr, VI_READ_BUF, 50000);  
	//
	// Read ID string from Analyzer
	//
	viPrintf(instr, (char*)"*IDN?\n");
	viRead(instr, buffer, sizeof(buffer), &retCount);
	printf("*IDN? Returned %d bytes: %.*s\n\n", retCount, retCount, buffer);
}


TMResultS FSWTest()
{ 
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = ""; 
  double ResultPower;
  FloatS Result;
  FloatS MarkerFreq = 5e9;
  
  FloatS LowLimit;
  FloatS HighLimit;
  StringS LimitsFile = SYS.GetProgramPath()+"../"+ "Limits/LimitsTest.csv";
  
	ViUInt32 retCount;                      // Return count from string I/O
	ViByte buffer[255];                     // Buffer for string I/O

// Trigger measurement and wait for completion

    viPrintf(instr, (char*)"INIT:CONT OFF\n");
    StringS viPrintInput = "CALC:MARK:X "+MarkerFreq.GetText()+"\n";
    viPrintf(instr, (char*)((const char*)viPrintInput));
    viPrintf(instr, (char*)"INIT:IMM\n");
    viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
 //   viQueryf(instr, "CALC:MARK:Y?\n", "%,#lf", &retCount, ResultPower);  
    viQueryf(instr, (char*)"CALC:MARK:Y?\n", (char*)"%lf", &ResultPower);
   
  /* 
    viPrintf(instr, (char*)"CALC:MARK:Y?\n");
    viRead(instr, buffer, sizeof(buffer), &retCount);
	  printf("*IDN? Returned %d bytes: %.*s\n\n", retCount, retCount, buffer);
*/
//Print collected data  

    Result = ResultPower;
    DLOG.Value(Result, UTL_VOID, UTL_VOID, "dB", "Measured Power @ "+ (MarkerFreq/1e9).GetText()  +"GHz", bin, Test_Failed, ++TNum);

   
  if (Test_Failed == true)
      TestResult= TM_FAIL;    
  else
      TestResult= TM_PASS;  
      
	return TestResult;
}



TMResultS SpectrumAnalyzerGPIBTest()
{ 
  TMResultS TestResult;
  BoolM Test_Failed = false;
  UnsignedS TNum = 0;
  StringS bin = "Fail";
  StringS DatalogString = ""; 
  double ResultPower;
  FloatS Result;
  
  FloatS Frequency = 5GHz;
  
  double AnalyzerMaxLevel=0;
  double AnalyzerCenterFreq;
  int    AnalyzerAddr = 18;
  STISTATUS status;
  printf("Initializing Analyzer\n"); 
  if(!GpibInit() ) printf("ERROR: GPIB not initilized\n");
  
  status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, 0);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);

  status = Set_spectrum_analyzer_RBW (AnalyzerAddr, 100e3);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer RBW. Status 0x%x\n", status);
       
  status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Frequency);
  if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
       
       //status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, Frequency-10e6, Frequency+10e6);
       //if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);
       
       Set_spectrum_analyzer_freq_span(AnalyzerAddr, 2e6);
       if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq. Span 0x%x\n", status);

    
  if (Test_Failed == true)
      TestResult= TM_FAIL;    
  else
      TestResult= TM_PASS;  
      
	return TestResult;
}

TMResultS InstrTest()
{
  TMResultS TestResult = TM_PASS;
  
  ViStatus status;                        // Error checking
  //status = viClose(instr);
  //status = viClose(defaultRM);
  for(int i = 0; i<=15; i++)
  {
	status = viOpenDefaultRM(&defaultRM);
	status = viOpen(defaultRM, (char*)"TCPIP::127.0.0.1::5025::SOCKET", VI_NULL, VI_NULL, &instr);
  cout<<instr<<endl;  
  //status = viClose(instr);
  status = viClose(defaultRM);
  }  
  
 
  return TestResult; 
}  

TMResultS CMT_OpenVNASoftware()
{
  TMResultS TestResult = TM_PASS;
  //system("pkill -15 CMT ; pkill -15 VNA");
  /*
  if(OpenSoftware)      //If first run of program, open VNA software
  {
    system(SavePath+"CMT_S2VNA& exec bash -x sh -c");   
    OpenSoftware = !OpenSoftware;
  }
  */
  viOpenDefaultRM(&defaultRM);
  ViStatus status;                        // Error checking
  //status = viClose(instr);
  //status = viClose(defaultRM);
	//status = viOpenDefaultRM(&defaultRM);
   
	status = viOpen(defaultRM, (char*)"TCPIP::127.0.0.1::5025::SOCKET", VI_NULL, VI_NULL, &instr);
  TIME.Wait(200msec);
	if (status < VI_SUCCESS)
	{ 
   // system("su root");
    system("/RF_DATA/PortExpansionFiles/CMT_S2VNA& exec bash -x sh -c"); 
	}
  viClose(defaultRM);
  viClose(instr);
  return TestResult; 
}  

FloatS GetLimitFromFile(FloatS Frequency, StringS LimitFile, bool LowHighLimit)
{
  FloatS LowerLimit;
  FloatS UpperLimit;
  FloatS FileFrequency;
  
  vector<float> FrequencyVector;
  vector<float> LowLimitVector;
  vector<float> HighLimitVector;
  
  float CurrentFrequency = Frequency;
 
  ifstream limits(LimitFile);     //This section stores data from CSV file into frequency and data vectors
  string LimitFreq, LowLimitData, HighLimitData;
  if(limits.is_open())
  {
        string line;
        getline(limits,line);           //Ignore first line of limits file (headers)
        while(!limits.eof())
        {
            getline(limits, LimitFreq, ',');
            FrequencyVector.push_back(atof(LimitFreq.c_str()));
            getline(limits, LowLimitData, ',');
            LowLimitVector.push_back(atof(LowLimitData.c_str()));    
            getline(limits, HighLimitData);
            HighLimitVector.push_back(atof(HighLimitData.c_str())); 
        }
        limits.close();

  }
  else printf("Unable to open Limits file");
   
   
   
   IntS m, i;
   m = FrequencyVector.size();      //Define the loop steps
   
   for(i=0; i<m; i=i+1)
    {
     FileFrequency = FrequencyVector[i];
     if(CurrentFrequency==FileFrequency)
      {
       LowerLimit=LowLimitVector[i];
       UpperLimit=HighLimitVector[i];
       i=m+1;
      }
      
      else if(CurrentFrequency>FrequencyVector[i]&&CurrentFrequency<FrequencyVector[i+1])
      
      {
       LowerLimit=0.5*(LowLimitVector[i]+LowLimitVector[i+1]);
       UpperLimit=0.5*(HighLimitVector[i]+HighLimitVector[i+1]);       
       i=m+1;
      }

    }

   switch(LowHighLimit)
   {
        case 0:
            return LowerLimit;
            break;
        case 1:
            return UpperLimit;
            break;
   }
}


IntS PromptUserForOk(std::string message)
{

    int returnval = 0;

    StringS stringval;
    IO.Print(IO.Stdout, "");
    IO.Print(IO.Stdout, "***********************************\n");
    IO.Print(IO.Stdout, StringS(message.c_str()));
    IO.Print(IO.Stdout, "\n");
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

IntS PromptUserForOk_NoBanner()
{
    int returnval = 0;
    StringS stringval;
    while(!(stringval=="ok" || stringval == "OK" || stringval == "q" || stringval == "Q"))
    {
        IO.Print(IO.Stdout, "Type \"OK\" and hit ENTER to continue or \"Q\" to Quit\n");
        IO.Print(IO.Stdout, "");
        returnval = IO.Scan(IO.Stdin, "%s", stringval);
        if(stringval == "q" || stringval == "Q"){
        returnval = 0;} 
    }
         
    return(returnval);
}

BoolS PromptUserForYesNo(std::string message)
{
    bool returnval;

    StringS stringval;
    IO.Print(IO.Stdout, "");
    IO.Print(IO.Stdout, "***********************************\n");
    IO.Print(IO.Stdout, StringS(message.c_str()));
    IO.Print(IO.Stdout, "\n");
    IO.Print(IO.Stdout, "***********************************\n");
    while(!(stringval=="y" || stringval == "Y" || stringval == "n" || stringval == "N"))
    {
        IO.Print(IO.Stdout, "Type \"Y\"  and hit ENTER to continue or \"N\" to Skip\n");
        IO.Print(IO.Stdout, "");
        returnval = IO.Scan(IO.Stdin, "%s", stringval);
        if(stringval == "y" || stringval == "Y"){
        returnval = 1;} 
        if(stringval == "n" || stringval == "N"){
        returnval = 0;} 
    }
         
    return(returnval);
}

void WriteArrayToFile(const char filename[], double FileArray[][2], string FileHeaders[])
{
    ofstream file(filename);
    file << FileHeaders[0] <<"\t"<<FileHeaders[1]<<"\n";
    for(int x=0; x<NOP; x++)
    {        
            file << setprecision(2)<<fixed<< FileArray[x][0]<<"\t"<<setprecision(4)<<fixed<<FileArray[x][1]<<"\n";
        
    }
    file.close();
}

void EstablishVNAConnection()
{

  ViStatus status;                        // Error checking
	
	status = viOpenDefaultRM(&defaultRM);

	if (status < VI_SUCCESS)
	{
    printf("Can't initialize VISA\n");
	}
   
    StringS viOpenAddr = "TCPIP0::"+VNAIPAddress+"::INSTR";
	status = viOpen(defaultRM, (char*)((const char*)viOpenAddr), VI_NULL, VI_NULL, &instr);

	if (status < VI_SUCCESS)
	{
    printf("Failed to establish a conenction with VNA\n");
	}
}

void EstablishPNAConnection()
{

  ViStatus status;                        // Error checking
	
	status = viOpenDefaultRM(&defaultRM);

	if (status < VI_SUCCESS)
	{
    printf("Can't initialize VISA\n");
	}
   
    StringS viOpenAddr = "TCPIP0::"+PNAIPAddress+"::INSTR";
	status = viOpen(defaultRM, (char*)((const char*)viOpenAddr) , VI_NULL, VI_NULL, &instr);

	if (status < VI_SUCCESS)
	{
    printf("Failed to establish a conenction with VNA\n");
	}
}


TMResultS DIOCardTest(IntS port, IntS value)
{
  TMResultS TestResult = TM_PASS;
  
  //int port = 1;
  //int value = 1;
  bool status;
  
  RF32AutoCal_DIO IOCard;
  IOCard.ConnectDevice("/dev/usb/hiddev%d");
  IOCard.Open();
  for(int i=0; i<=12; i++)
  {
      IOCard.Write(i, 0); //Choose DIO port and on/off value
  }
  IOCard.Write(port, value); //Choose DIO port and on/off value
  IOCard.Close();
  
  return TestResult; 
}

void WriteDIOSwitch(IntS port, IntS value)
{
  RF32AutoCal_DIO IOCard;
  IOCard.ConnectDevice("/dev/usb/hiddev%d");
  IOCard.Open();
  IOCard.Write(port, value); //Choose DIO port and on/off value
  IOCard.Close();
}

void WritePortRelay(int module, int port)
{
  int DIOPort = 0;
  int value = 0; 
  
  if (module == 1 && port == 1)           //This section controls the relay for the first half of the port expansion module
  {
    DIOPort = 0;
    value = 1;
  }
  if (module == 1 && port == 2) 
  {
    DIOPort = 0;
    value = 2;
  }
  if (module == 1 && port == 3) 
  {
    DIOPort = 0;
    value = 4;
  }
  if (module == 1 && port == 4) 
  {
    DIOPort = 0;
    value = 8;
  }
  if (module == 1 && port == 5) 
  {
    DIOPort = 1;
    value = 1;
  }
  
  if (module == 2 && port == 1)           //This section controls the relay for the second half of the port expansion module
  {
    DIOPort = 1;
    value = 4;
  }
  if (module == 2 && port == 2) 
  {
    DIOPort = 1;
    value = 8;
  }
  if (module == 2 && port == 3) 
  {
    DIOPort = 2;
    value = 1;
  }
  if (module == 2 && port == 4) 
  {
    DIOPort = 2;
    value = 2;
  }
  if (module == 2 && port == 5) 
  {
    DIOPort = 2;
    value = 4;
  }
  
  if (module == 1)              
  {
       WriteModuleRelay(0);
  }
  
  if (module == 2) 
  {
       WriteModuleRelay(1);
  }
  
  RF32AutoCal_DIO IOCard;
  IOCard.ConnectDevice("/dev/usb/hiddev%d");
  IOCard.Open();
  IOCard.Write(0, 0);
  IOCard.Write(1, 0);
  IOCard.Write(2, 0);
  IOCard.Write(DIOPort, value); //Choose DIO port and on/off value
  IOCard.Close();
}

void WriteVNARelay(bool VNA)
{
  RF32AutoCal_DIO IOCard;
  IOCard.ConnectDevice("/dev/usb/hiddev%d");
  IOCard.Open();
  
  if (VNA == 0)           //If VNA = 0, relays switch to signal generator/spectrum analyzer path
  {
       IOCard.Write(3, 1); //Choose DIO port and on/off value
       IOCard.Write(4, 1); //Choose DIO port and on/off value
  }
  if (VNA == 1)             //If VNA = 1, relays switch to VNA path
  {
       IOCard.Write(3, 0); //Choose DIO port and on/off value
       IOCard.Write(4, 0); //Choose DIO port and on/off value
  }
  
  IOCard.Close();
}

void WriteModuleRelay(bool module)
{
  RF32AutoCal_DIO IOCard;
  IOCard.ConnectDevice("/dev/usb/hiddev%d");
  IOCard.Open();
  
  if (module == 0)           //If module = 0, relays switch to first half of port exp module
  {
       IOCard.Write(5, 0); //Choose DIO port and on/off value
       IOCard.Write(6, 0); //Choose DIO port and on/off value
  }
  if (module == 1)             //If module = 1, relays switch to second half of port exp module
  { 
       IOCard.Write(5, 1); //Choose DIO port and on/off value
       IOCard.Write(6, 1); //Choose DIO port and on/off value
  }
  
  IOCard.Close();
}

void LoadCalSet(IntS module, IntS port)
{
    StringS viPrintInput = "SENS1:CORR:CSET:ACT 'PortExp_Mod"+module.GetText()+"Port"+port.GetText()+"',1\n";
    viPrintf(instr, (char*)((const char*)viPrintInput));
    viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
}

void LoadCalSet_CMT(IntS module, IntS port)
{
    StringS viPrintInput = "MMEM:LOAD:CHAN:CAL '\\opt\\ltx_nic\\calfiles\\PortExp_Mod"+module.GetText()+"Port"+port.GetText()+"'\n";
    viPrintf(instr, (char*)((const char*)viPrintInput));
    viQueryf(instr, (char*)"*OPC?\n", (char*)"%*t");
}

TMResultS FixturePathTest(IntS Module, IntS Port, BoolS VNA)
{
  TMResultS TestResult = TM_PASS;

  RF32AutoCal_DIO IOCard;
  IOCard.ConnectDevice("/dev/usb/hiddev%d");
  IOCard.Open();
  AllDIO_Off();
  
  WritePortRelay(Module, Port);
  WriteVNARelay(VNA);
  
  IOCard.Close();
  
  return TestResult;
}

void AllDIO_Off()
{  
  RF32AutoCal_DIO IOCard;
  IOCard.ConnectDevice("/dev/usb/hiddev%d");
  IOCard.Open();
  for(int i=0; i<=6; i++)
  {
      IOCard.Write(i, 0); //Choose DIO port and on/off value
  }
  IOCard.Close();

}

void AllPortsOff()
{  
  RF32AutoCal_DIO IOCard;
  IOCard.ConnectDevice("/dev/usb/hiddev%d");
  IOCard.Open();
  for(int i=0; i<=2; i++)
  {
      IOCard.Write(i, 0); //Choose DIO port and on/off value
  }
  IOCard.Close();

}

FloatS FindCalFactor(FloatS Frequency, StringS CalFile)

{
   FloatS CalFactor;
   FloatS2D cable_cal;
   
   cable_cal=ReadSVArray(CalFile);
   
   IntS m, n, i;
   m=cable_cal.GetSize(2);      //Define the loop steps
   n=cable_cal.GetSize(1);
   
   for(i=0; i<m; i=i+1)
    {
     if(Frequency==cable_cal[i][0])
      {
       CalFactor=cable_cal[i][1];
       //std::cout<<cable_cal[i][0]<<std::endl;
       i=m+1;
      }
      
      else if(Frequency>cable_cal[i][0]&&Frequency<cable_cal[i+1][0])
      
      {
       CalFactor=0.5*(cable_cal[i][1]+cable_cal[i+1][1]);
       //std::cout<<cable_cal[i][0]<<std::endl;
       //std::cout<<cable_cal[i+1][0]<<std::endl;
       i=m+1;
      }

    }
   
   return CalFactor;
}
