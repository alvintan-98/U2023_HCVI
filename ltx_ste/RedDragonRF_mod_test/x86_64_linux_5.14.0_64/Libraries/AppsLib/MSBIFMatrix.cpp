#include <UnisonDiag.h>
#include "GpibIDriver.h"
#include "RF32.h"
#include "AwgHsbIDriver.h"
#include "DigHsbIDriver.h"
#include "mathConstants.h"
#include "DiagCommonSupport.h"
#include "TesterApi.h"
#include "StiUnits.h"
#include "InitTester.h"
#include <iostream>
#include <iomanip>

using namespace std ;
/*
extern int 					*UTL_GetInternalMemory(IntS1D &var, int &num_elements);
extern const int 			*UTL_GetInternalMemory(const IntS1D &var, int &num_elements);
extern int 					*UTL_GetInternalMemory(IntS2D &var, int &num_elements);
extern const int 			*UTL_GetInternalMemory(const IntS2D &var, int &num_elements);
extern unsigned 			*UTL_GetInternalMemory(UnsRF32_ModTest.20111118ignedS1D &var, int &num_elements);
extern const unsigned 		*UTL_GetInternalMemory(const UnsignedS1D &var, int &num_elements);
extern unsigned 			*UTL_GetInternalMemory(UnsignedS2D &var, int &num_elements);
extern const unsigned 		*UTL_GetInternalMemory(const UnsignedS2D &var, int &num_elements);
extern double 				*UTL_GetInternalMemory(FloatS1D &var, int &num_elements);
extern const double 		*UTL_GetInternalMemory(const FloatS1D &var, int &num_elements);
extern double 				*UTL_GetInternalMemory(FloatS2D &var, int &num_elements);
extern const double 		*UTL_GetInternalMemory(const FloatS2D &var, int &num_elements);
*/
double          * msbLimitGali[2];
double          * msbLimit[2];
double  					* msbFreq; 
int      					numIFPaths;

int     					* brickNum,* inPath,* outPath ,* portNum ;  
bool     					* boolType;



//TMResultS MSBIFMatrix(BoolS plotEnable, BoolS Debug, StringS SerialNum)
TMResultS MSBIFMatrix(BoolS plotEnable, BoolS Debug)
{
	float			srcLevel;
	int				i, k, index, srcIndex;
//	BoolS           UserQuit = false;
	
	StringS 		MyInputString, MyReturnString = "";
	GNUPlotSV 		TimePlot("time","Time Domain"), FreqPlot("freq","Freq Domain"), IFPlot("if","");
	FloatS2D		IFResponse(2,0,0.0);
	FloatS1D		IFResponseFreq(1);
	FloatS1D		IFResponseMag(1);
	//RF16_PORT       srcPort;
//
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed       = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
  
    BoolS           UserQuit = false;
    BoolS           Data;
    UnsignedS       TNum = 0;
    
    
  
    
    
    DLOG.Text("");
        DLOG.Text("Testing IF Matrix Paths");
       // DLOG.Text("");
        DLOG.Text(""); 


//

//    vector<RF16_PORT>  	rf16SrcPort;
//	rf16SrcPort 	= Globals::GetPorts("J1,J2,J3,J4");
	
	
	int 			digSlot = 12; 
	int 			digChan = 1; 
	double 			sampleFreq = 0.0 ;
	unsigned int 	startAddr = 0;  
	bool 			startTrigger = false;
	bool 			checkTimeout = true;
	int 			num_elements;
	float 			toneMag =0.0 ;
  
  const char* testNames[2] = {"Op-Amp","Gali"};
                                
                            
    const char* Comment = "";
    
   // Headers[0]  = "Freq [MHz]";
                                
    //StringS1D freqFiles, testNamesS1D(testNames);
    //freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
                                                                
    //FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim  
  
    
    
	
        ReadMSBFreqFile();
        ReadMSBFreqFileGali();  
  
  
	ReadIFMatrixPaths();
    
	FloatS2D 		measValue(numFreqs,numIFPaths+1,0.0);
	FloatS 			curFreq = 0.0;
	FloatS 			gain = 0.0;
	UnsignedS 		BRICK =  Globals::GetBrick(); //4;
	srcLevel 		= -20.0;
	const char* 	MSBStr[16] =	{
									"J3 -> J7 OP-AMP",
									"J4 -> J7  GALI",
  								"J6 -> J7  GALI",
									"J5 -> J9  GALI ",
									"J5 -> J8  OP-AMP",
									"J4 -> J12 OP-AMP",
									"J4 -> J12 GALI",
									"J3 -> J12 OP-AMP",
									"J5 -> J2 OP-AMP",
									"J4 -> J2  OP-AMP",
									"J6 -> J2  GALI",
									"J6 -> J13 OP-AMP",
									"J5 -> J1 OP-AMP",
									"J6 -> J14 OP-AMP",
									"J6 -> J14 GALI",
									"J5 -> J14 OP-AMP"
									};
            
	
    
  StringS			Filename = Globals::GetSavePath() + "MSBIFMatrix_" + SYSTEMDIAG.ReadSerialNumber(Globals::GetSlot(),0) + ".txt";
	// Temporary Solution to Save Serial Numbe, fix with a SYSTEMDIAG FunctionCall
  
  //StringS			Filename = Globals::GetSavePath() + "MSBIFMatrix_" + SerialNum.GetText() + ".txt";
  
  cout << Filename << endl;
    
  StringS1D 		Headers(numIFPaths+1);
	Headers[0]  	= "Freq [MHz]";

	for (k = 0; k < numIFPaths; k++)
	{
		Headers[k+1] = MSBStr[k];
	}
	
  
	for (index = 0; index <=(numIFPaths-1); index ++)  //Output connections 
	{
	
		IFResponseMag.Resize(0);
		IFResponseFreq.Resize(0);
		IFResponse.Resize(2,0);   
		
		cout<<endl<<endl;
		if(index == 0 || index == 1 || index == 2)
		{
			MyInputString 	= "Connect Dighsb User Coax to J7 -- Press Enter to Continue or Q to quit";
//			printf			(MyInputString);
//			abortTest		= ContinueProg();
            UserQuit = ! ContinueMessagePrompt(MyInputString, false, UserQuit);
			if(UserQuit)
			{
				//abortTest = false;
				break;   
			}
		}
		else if (index == 3)
		{
			MyInputString 	= "Connect Dighsb User Coax to J9 -- Press Enter to Continue or Q to quit ";
			//printf			(MyInputString);
			//abortTest		= ContinueProg();RF32_ModTest
            UserQuit = ! ContinueMessagePrompt(MyInputString, false, UserQuit);

			if(UserQuit)
			{
				// abortTest = false;

				break;   
			}
		}
		else if (index == 4)
		{
			MyInputString 	= "Connect Dighsb User Coax to J8 -- Press Enter to Continue or Q to quit ";
			//printf			(MyInputString);
			//abortTest 		= ContinueProg();
            UserQuit = ! ContinueMessagePrompt(MyInputString, false, UserQuit);

			if(UserQuit)
			{
				//abortTest = false;
				break;   
			}
		}
		else if (index == 5 || index == 6 || index == 7)
		{
			MyInputString 	= "Connect Dighsb User Coax to J12 -- Press Enter to Continue or Q to quit ";
			//printf			(MyInputString);
			//abortTest 		= ContinueProg();
            UserQuit = ! ContinueMessagePrompt(MyInputString, false, UserQuit);

			if(UserQuit)
			{
				//abortTest = false;
				break;   
			}
		}
		else if (index == 8 || index == 9 || index == 10)
		{
			MyInputString 	= "Connect Dighsb User Coax to J2 -- Press Enter to Continue or Q to quit ";
			//printf			(MyInputString);
			//abortTest 		= ContinueProg();
            UserQuit = ! ContinueMessagePrompt(MyInputString, false, UserQuit);

			if(UserQuit)
			{
				//abortTest = false;
				break;   
			}
		}
		else if (index == 11)
		{
			MyInputString 	= "Connect Dighsb User Coax to J13 -- Press Enter to Continue or Q to quit ";
			//printf			(MyInputString);
			//abortTest 		= ContinueProg();
            UserQuit = ! ContinueMessagePrompt(MyInputString, false, UserQuit);

			if(UserQuit){
				//abortTest = false;
				break;   
			}
		}
      
		else if (index == 12)
		{
			MyInputString 	= "Connect Dighsb User Coax to J1 -- Press Enter to Continue or Q to quit ";
			//printf			(MyInputString);
			//IO.Scan(IO.Stdin, "%s", MyReturnString);
			//abortTest 		= ContinueProg();
            UserQuit = ! ContinueMessagePrompt(MyInputString, false, UserQuit);

			if(UserQuit)
			{
				//abortTest = false;
				break;   
			}
		}
		else if (index == 13 || index == 14 || index == 15)
		{ 
			MyInputString 	= "Connect Dighsb User Coax to J14 -- Press Enter to Continue or Q to quit ";
			//printf			(MyInputString);
            UserQuit = ! ContinueMessagePrompt(MyInputString, false, UserQuit);
			if(UserQuit)
			{
				// abortTest = false;
				break;   
			}
		}
		
		cout<<endl<<"Testing Path "<<MSBStr[index]<<endl;
		//cout<<brickNum[index]<<" "<<inPath[index]<<" "<<outPath[index]<<" "<<boolalpha <<boolType[index]<<" "<<portNum[index]<<"<----Matrix Setup"<<endl;
		//RFDIAG.ProbeTestModule (); //initialize all
		RFDIAG.SetIFMatrix	(brickNum[index],inPath[index],outPath[index],boolType[index], portNum[index]);
		TIME.Wait(100msec);  
	
		//    PinML spins =  "RF32_6 + RF32_8 +RF32_9 +RF32_11"; //<----Alternate
		for( i = 0; i<numFreqs; i ++)
		{
		  if(index == 0 || index == 7)
		    srcIndex = 6; // was 0
		  else if(index == 1 || index == 5 || index == 6 || index == 9)
		    srcIndex = 8; // was 1
		  else if(index == 3 || index == 4 || index == 8 || index == 12 || index == 15)
		    srcIndex = 9; // was 2
		  else if(index == 2 || index == 10 || index == 11 || index == 13 || index == 14 )
		    srcIndex = 11; // was 3
                
		  //    PinM pinSrc = spins[srcIndex];                        //<----Alternate
		  PinM pinSrc = Globals::GetGabPin(srcIndex);                        //<----Alternate
    //    const StringS portNames[4] =     {"RF32_6","RF32_8","RF32_9","RF32_11"};
    //PinM pinSrc = portNames[0];
    //PinML spins = pinSrc;
    
    RF.DefineSetup("MSBMatrix",pinSrc,RF_SOURCE_CW);
    RF.ResolveSetup("MSBMatrix");
    //Need to add if resolve is OK
    if (!RFDIAG.GetSetupResolved())
    {
        cout << "bad setup" << endl;
        throw std::exception();
    }
       
           // TIME.Wait(50msec);
            //RFDIAG.SetSource(portNames[srcIndex],RF_SRC_PATH_1 , srcLevel,msbFreq[i] ); 
           // RF.SetSource(portNames[srcIndex],srcLevel,msbFreq[i] );
            TIME.Wait(50msec);               
    //RFDIAG.SetDebug(RF_DEBUG_INFO);
			RF.SetSource(pinSrc, srcLevel, msbFreq[i]);
   // RFDIAG.SetDebug(RF_DEBUG_OFF);           
			//RF.SetSource(pinSrc, srcLevel, msbFreq[i]);
			
			//Rf16ConnectSource	(RF16_SOURCEA, rf16SrcPort[srcIndex] );  		//connects RF16 Source port 2 to QuadPort Input J7
			//Rf16SourceA			(rf16SrcPort[srcIndex], srcLevel, msbFreq[i]);
			curFreq 			= msbFreq[i];
			TIME.Wait(100msec);
			
									//Use DigHsb for measurements
            //RFDIAG.SetSource(portNames[srcIndex],RF_SRC_PATH_1 , srcLevel,msbFreq[i] ); 
           // RF.SetSource(portNames[srcIndex],srcLevel,msbFreq[i] );
			
			sampleFreq 				= 65.536e6; // msb_freqs.txt
			DigHsbSetClock			(digSlot,DIGHSB_CLKSEL_DDS, sampleFreq);
			int 					digM; //0000; //= awgM;
			unsigned int 			digNtemp    = (unsigned int)(64*1024); //(unsigned int) (105.0e3); //(unsigned int)(64*1024);
			unsigned int 			offSetPoint = (unsigned int)(((unsigned int)(65.536e6/digNtemp)) * 3.0);
			unsigned int 			digN		    = digNtemp ;//+ offSetPoint; 
			
			DIGHSB_RANGE	 		range   = DIGHSB_RANGE_1_25V; 
			DIGHSB_CONN_TYPE 		connect = DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_DUT_
            //RFDIAG.SetSource(portNames[srcIndex],RF_SRC_PATH_1 , srcLevel,msbFreq[i] ); 
           // RF.SetSource(portNames[srcIndex],srcLevel,msbFreq[i] );DIFF_A;//DIGHSB_CONN_DUT_SE_P_A; //DIGHSB_CONN_COAX_USER;////DIGHSB_CONN_COAX_SYS; //
			DIGHSB_FILTER    		filter  = DIGHSB_FILTER_BYPASS;  ////DIGRF32.WW20100707DHSB_FILTER_40MHZ;//DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,

			DigHsbSetOffsetReference(digSlot, digChan,DIGHSB_OFFSET_DAC, 0.0);//DIGHSB_OFFSET_GND,0.0);
			DigHsbConnect			(digSlot,digChan,connect,range,filter,false);
			StiIDriver::WaitmSec(50);
			DigHsbDefineWaveform	(digSlot, digChan, "Wave",startAddr, digN, 1, false);
			
			
			FloatS1D 				fArraySV(digN);
			FloatS1D 				MagTempSV(digN/2);
			FloatS1D 				fWaveformSV(digN);
			
			float 					*fArray = new float[digN]; 
			float					*fArray2 = new float[digN]; 
			float 					*waveform = new float[digN];
			
            
			TIME.Wait(100msec);
			
            //RFDIAG.SetSource(portNames[srcIndex],RF_SRC_PATH_1 , srcLevel,msbFreq[i] ); 
           // RF.SetSource(portNames[srcIndex],srcLevel,msbFreq[i] );
			DigHsbStart				(digSlot, digChan, "Wave",startTrigger, false, 1);
			
			float 					tOut = 100.0e-3; //50ms
			tOut 					= ((float)digN/sampleFreq) * 1000;
			checkTimeout 			= DigHsbWait(digSlot, digChan, tOut);

			TIME.Wait(10msec);
			DigHsbReadWaveform		(digSlot, digChan, "Wave",fArray, fArray2, 0, 0, false);
			
			float   				*MagTemp  = new float[digN/2];  
			
			LogdBm					(digN, 50, fArray,  MagTemp);
			//float2double 			(fArray, UTL_GetInternalMemory(fArraySV, num_elements), digN);   
		//	float2double 			(MagTemp, UTL_GetInternalMemory(MagTempSV, num_elements), digN/2);
			
			if (Debug)
			{
				//TODO::Rachid fix this GNUplot_dBm(fArray, digN, sampleFreq); // Jims stuff This will plot with 
				//GNUplot_time(fArray, digN, sampleFreq);   // actual dBm level and freq axis
			}
			
			digM 					= CalculateBin(digN, sampleFreq,	&msbFreq[i]);
									//cout<< " M =  "<<digM<< "\t"<<endl;
			toneMag 				= MagTemp[digM];  // get value of tone in dBm
			gain 					= toneMag - srcLevel;
			if(index == 0 )
				measValue[i][0] = msbFreq[i];
				measValue[i][index+1] = toneMag;
			
			
			
			
			if(plotEnable)
			{
			
				//IFResponseMag.Resize(i+1,toneMag);
				IFResponseMag.Resize(i+1,gain);
            //RFDIAG.SetSource(portNames[srcIndex],RF_SRC_PATH_1 , srcLevel,msbFreq[i] ); 
           // RF.SetSource(portNames[srcIndex],srcLevel,msbFreq[i] );
				IFResponseFreq.Resize(i+1,msbFreq[i]/1e6);
				IFResponse.Resize(2,i+1);
				IFResponse[0] = IFResponseFreq;
				IFResponse[1] = IFResponseMag;
				IFPlot.SetXLabel("Freq [MHz]");
				IFPlot.SetYLabel("dB");
				IFPlot.SetTitle(MSBStr[index]);
				IFPlot.PlotXY(IFResponse, StringS1D(2,""));

			}
        string text = MSBStr[index];
        if (text.find ("OP-AMP") != string::npos)  
            DLOG.Value(FloatS(measValue[i][index+1]),msbLimit[LOWLIM][i],msbLimit[HIGHLIM][i], "dB",  (MSBStr[index]+ curFreq/1e6+" "+"MHz"), bin, Test_Failed, ++TNum);
        else         
            DLOG.Value(FloatS(measValue[i][index+1]),msbLimitGali[LOWLIM][i],msbLimitGali[HIGHLIM][i], "dB",  (MSBStr[index]+curFreq/1e6+" "+"MHz"), bin, Test_Failed, ++TNum);
            
            
			delete [] fArray;
			delete [] fArray2;
			delete [] waveform;
			delete [] MagTemp;    
		
		}                              
			TIME.Wait(50msec);
	}
			TIME.Wait(50msec);
	
	if(!UserQuit)
	{
		cout << msbFreq[i];
		//write_to_file_2d(measValue, Headers, Filename, false);
		WriteSVArray(measValue, Headers, Filename, "\t",false, 0);
	}
		cout << msbFreq[i];
		TIME.Wait(50msec);
		TimePlot.Close();
		FreqPlot.Close();
		IFPlot.Close();
	
  if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        
    
    DLOG.Text("");
    DLOG.Text(" End of IF MAtrix Path Tests ");
    DLOG.Text(" Result: " + Test_Failed.GetText());
    DLOG.Text("");

    return TestResult;     	
	
		//return UTL_VOID;
} 

//StringS MyReturnString ;//= "";

void MSBConnection(UnsignedS  Brick, UnsignedS MSBInput, FloatS msbDSA, RFMSBFilterS MSBFilter,   BoolS AnalogMonitor )//, RF_IF_OUTPUT msbOutPort)//, UTL::RF_MSB_FILTER filters,  UTL::RF_IF_OUTPUT msbOutPort)
{
      //GetMSBSerialNum_PrintBoardInfor(Brick);
      FloatS P3V3     = RFDIAG.ReadBrickMonitor(Brick, RF_BRICK_P3_3V);
      FloatS P2V5     = RFDIAG.ReadBrickMonitor(Brick, RF_BRICK_P2_5V_FPGA);
      FloatS P1V2     = RFDIAG.ReadBrickMonitor(Brick, RF_BRICK_P1_2V_FPGA);
      FloatS P10VGALI = RFDIAG.ReadBrickMonitor(Brick, RF_BRICK_P10V_GALI);
      cout << "MSB P3V3      = " << P3V3 << "v" <<endl;
      cout << "MSB P2V5      = " << P2V5 << "V" <<endl;
      cout << "MSB P1V2      = " << P1V2 << "V" <<endl;
      cout << "MSB current of 4_GVA82 = " << P10VGALI << "A"<<endl;
      
      //set module support path:
      RFDIAG.SetIFDSA(Brick, MSBInput, msbDSA /*dB*/);
     // RFDIAG.ConnectIFOutput(Brick, MSBInput, msbOutPort);
      RFDIAG.ConnectIFOutput(Brick, MSBInput, RF_IF_TO_DIGITIZER);
      if(AnalogMonitor == true)
      {
         RFDIAG.ConnectIFOutput(Brick, MSBInput,  RF_IF_TO_ANALOG_MONITOR);
      }
     //RFDIAG.SetIFFilter(Brick, MSBInput, RF_MSB_FILTER_LP_900MHZ); 
     //RFDIAG.SetIFFilter(Brick, MSBInput, RF_MSB_FILTER_BYPASS);
     //RFDIAG.SetIFFilter(Brick, MSBInput, RF_MSB_FILTER_LP_2400MHZ);
     //RFDIAG.SetIFFilter(Brick, MSBInput, RF_MSB_FILTER_LP_1900MHZ);
     RFDIAG.SetIFFilter(Brick, MSBInput, MSBFilter);     
     TIME.Wait(0.000001); 
      //RFDIAG.SetIFFilter(Brick, MSBInput, filters);

}

//===========================================================

TMResultS MSBIFMatrix_D1(BoolS DigPlot, UnsignedS StartPort, UnsignedS EndPort)
{
    TMResultS           TestResult        = TM_PASS;
    BoolM               Test_Failed       = false;
    StringS             bin = "Fail";
    StringS             TestName = "";
    BoolS               UserQuit = false;
    UnsignedS           TNum = 0;

    StringS1D           Headers(2);

    FloatS2D            IFResponse(2,0,0.0);
    FloatS1D            IFResponseFreq(1);
    FloatS1D            IFResponseMag(1);
    FloatS2D            IF_ConvGain; 
    
    const char*     output_modes[] = {"J5"};
    StringS1D       Output_Modes(output_modes);

    // The arrays IF_Path_Names, IF_Diplexers & IF_Filters define the IF paths that are being tested.
    // an common index will be used to get the mode settings from these arrays inside the main loop

    const char* if_paths[] = {      "_900MHz_LPF",
                                    "1900MHz_LPF",
                                    "2400MHz_LPF",
                                    "Bypass_Path_1",
                                    "Bypass_Path_2",
                                    "Bypass_Path_3"
                                     };

    StringS1D  IF_Path_Names(if_paths);

    RFMSBFilterS RFMSB_Filters[] = {    RF_MSB_FILTER_LP_900MHZ,
                                        RF_MSB_FILTER_LP_1900MHZ,
                                        RF_MSB_FILTER_LP_2400MHZ,
                                        RF_MSB_FILTER_BYPASS,
                                        RF_MSB_FILTER_BYPASS,
                                        RF_MSB_FILTER_BYPASS                                       
                                        };
                                      
    // IF output
    RFIFOutputS RF_IF_OUTPUT[] ={   RF_IF_TO_DIGITIZER,
                                    RF_IF_TO_DIGITIZER,
                                    RF_IF_TO_DIGITIZER,
                                    RF_IF_TO_DIGITIZER,
                                    RF_IF_TO_ANALOG_MONITOR,
                                    RF_IF_EXTERNAL                                   
                                };


    UnsignedS Brick = Globals::GetBrick(); 
    UnsignedS Module = Globals::GetModule(); 

    //RFDIAG.ResetPort(Brick, Module);
    RF_ModTest_Reset_RF32Tester();

    PinM   spin = "Slot228_RF_29";
    PinM   mpin = "Slot228_RF_7";
    
    FloatS      LO_Level    = -200.0;
    FloatS      LO_Freq     = 0.0;
    BoolS       LOLowFreq   = true;
    BoolS       LOTerm      = false;
           
     RF.DefineSetup("MySetup", spin, RF_SOURCE_CW);
     RF.DefineSetup("MySetup", mpin, RF_MEASURE);
     RF.ResolveSetup("MySetup");
     RF.SelectSetup("MySetup");
     TIME.Wait(0.1);
            
    if (!RFDIAG.GetSetupResolved())
    {
        cout << "bad setup" << endl;
        throw std::exception();
    }                           
           
    UnsignedS MSBInput = 1;
    FloatS msbDSA = 0;
    //set module support path:
    RFDIAG.SetIFDSA(Brick, MSBInput, msbDSA /*dB*/);
    RFDIAG.ConnectIFOutput(Brick, MSBInput, RF_IF_TO_DIGITIZER);
    RFDIAG.SetIFFilter(Brick, MSBInput, RF_MSB_FILTER_BYPASS);     
    TIME.Wait(0.000001);
      
    
    StringS1D FreqFiles, TestNames(IF_Path_Names);
    FreqFiles = Globals::SearchSrcFiles(TestNames);
    FloatS2D FreqAndLimits; // Index 0 -> X Freq, LowLim, HighLim ...
    
    TIME.Wait(25msec);

    FloatS      IF_Freq     = 1e9;
    FloatS      IF_Level    = -20.0;
    
    FloatM power, simdata;
    
    FloatM RF_Measure_Level = 0.0; ; 
    FloatS Measured_Power_Level = -200.0;
    
    //RFDIAG.SetRFSystem(RF_SYSTEM_DRAGON);
    RF.SetSource (spin, IF_Level, IF_Freq);
    RF.SetMeasure(mpin, RF_SCALAR, IF_Level, IF_Freq, 1000, 1, RF_AVERAGE_UTP);
    RF.Prepare();
    RF.StartMeasure(mpin);
    RF.ReadPower(mpin, power, 0);
    Measured_Power_Level=power[SITE_1];
    TIME.Wait(0.0);
    
    StringS 		MyInputString, MyReturnString = "";
    
    //RFDIAG.SetRFSystem(RF_SYSTEM_DRAGON);
    FloatS Reference_Power_Level = Measured_Power_Level;  //Reference Measure
    
    TestName = "IF Reference Measurement, Bypass, IF Freq = " + (IF_Freq/1e6).GetText() + "MHz, RF Level = " + IF_Level.GetText() + "dBm";

    DLOG.Value(Reference_Power_Level, -20.0, 0.0, "dB", TestName, bin, Test_Failed, ++TNum);

    GNUPlotSV           IFPlot("MSB_IF","");
    IFPlot.SetXLabel("Freq [MHz]");
    IFPlot.SetYLabel("IF Response [dBm]");
    IFPlot.SetTitle("IF Paths");
    IFPlot.SetPersist();
    StringS inpin, outpin, anamonitor, wbif, input, output;

    IntS                PlotSeriesNum;
    BoolS FirstPass;
   
       /* ShobanaGunasekaran Update on August 15,2019 */
      /* for (UnsignedS PortIndex = 3; PortIndex < 4; ++PortIndex) */
      
      //UnsignedS FirstPort, LastPort; 
      //UnsignedS EndPort  = LastPort;
      
      for ( UnsignedS FirstPort = StartPort; FirstPort <=  EndPort; ++FirstPort)
            {
            FirstPass = true;
            switch(FirstPort){

                case 1 : 
                inpin = "J3";
                outpin = "J7";
                anamonitor = "J8";
                wbif = "J9";
                break;  
                case 2 : 
                inpin = "J4";
                outpin = "J12";
                anamonitor = "J8";
                wbif = "J9";
                break;
                case 3 : 
                inpin = "J5";
                outpin = "J2";
                anamonitor = "J8";
                wbif = "J9";
                break;
                case 4 : 
                inpin = "J6";
                outpin = "J14";
                anamonitor = "J8";
                wbif = "J9";
                break;      

            }
                
                MSBInput = FirstPort;
        /* ShobanaGunasekaran Update on August 15,2019 */         
        /*for (UnsignedS IF_Path_Index = 0; IF_Path_Index < IF_Path_Names.GetSize(); ++IF_Path_Index)*/
         
            for (UnsignedS IF_Path_Index = 0; IF_Path_Index < IF_Path_Names.GetSize(); ++IF_Path_Index)
                {
                TNum = TESTNUM_QP_IF_PATHS + ((1 + IF_Path_Index) * TESTNUM_BASE_INCREMENT);

                StringS IF_Path_Name = IF_Path_Names[IF_Path_Index];
                RFMSBFilterS  MSB_Filter = RFMSB_Filters[IF_Path_Index];
                RFIFOutputS   IF_Output = RF_IF_OUTPUT[IF_Path_Index];

                FreqAndLimits = Globals::ReadSrcFile(FreqFiles[IF_Path_Index]);

                IF_ConvGain.Resize(FreqAndLimits.GetSize(2), 2);
                PlotSeriesNum = 0;
                IFResponseMag.Resize(0);
                IFResponseFreq.Resize(0);
                IFResponse.Resize(2,0);

                Headers[1] = IF_Path_Names[IF_Path_Index];
                
            if(IF_Path_Index == 0 || IF_Path_Index == 1 || IF_Path_Index == 2 || IF_Path_Index == 3)
                {
                        if(FirstPass){
                        MyInputString 	= "Connect Slot228_RF_29 to MSB "+ inpin.GetText() + " "+ "Connect Slot228_RF_7 to MSB " + outpin.GetText() + " -- Press Enter to Continue or Q to quit";
                        input = inpin;
                        output = outpin;
                        //			printf			(MyInputString);
                        //			abortTest		= ContinueProg();
                        UserQuit = ! ContinueMessagePrompt(MyInputString, false, UserQuit);
                        if(UserQuit)
                        {
                            //abortTest = false;
                            break;   
                        }
                        }           
                }
                else if (IF_Path_Index == 4)
                {
                    MyInputString 	= "Connect Slot228_RF_29 to MSB "+ inpin.GetText() + " "+ "Connect Slot228_RF_7 to MSB " + anamonitor.GetText() + " -- Press Enter to Continue or Q to quit";
                    input = inpin;
                    output = anamonitor;
                    //printf			(MyInputString);
                    //abortTest		= ContinueProg();RF32_ModTest
                    UserQuit = ! ContinueMessagePrompt(MyInputString, false, UserQuit);

                    if(UserQuit)
                    {
                        // abortTest = false;

                        break;   
                    }
                }
                else if (IF_Path_Index == 5)
                {
                    MyInputString 	= "Connect Slot228_RF_29 to MSB "+ inpin.GetText() + " "+ "Connect Slot228_RF_7 to MSB " + wbif.GetText() + " -- Press Enter to Continue or Q to quit";
                    input = inpin;
                    output = wbif;
                    //printf			(MyInputString);
                    //abortTest 		= ContinueProg();
                    UserQuit = ! ContinueMessagePrompt(MyInputString, false, UserQuit);

                    if(UserQuit)
                    {
                        //abortTest = false;
                        break;   
                    }
                }
                
                //UnsignedS MSBInput = 1;
                FloatS msbDSA = 0;
                FirstPass = false;
                //set module support path:
                RFDIAG.SetIFDSA(Brick, MSBInput, msbDSA /*dB*/);
                RFDIAG.ConnectIFOutput(Brick, MSBInput, IF_Output);
                RFDIAG.SetIFFilter(Brick, MSBInput, MSB_Filter);     
                TIME.Wait(0.00000);
                
                //RFDIAG.SetPortRcvIF(Brick, Module, IF_Diplexer, 0.0, IF_Filter);

                DLOG.Text("");
                //DLOG.Text("Measuring IF Response of " + IF_Path_Name + " From RF Port ["
                //           + QP_Receive_Input + "] to IF Port [J5]");
                //DLOG.Text("Diplexer Setting: [" + IF_Diplexer.GetText() + "]");
                //DLOG.Text("  Filter Setting: [" + IF_Filter.GetText() + "]");
                DLOG.Text("");

                for (int i = 0; i < FreqAndLimits.GetSize(2); ++i)
                {
                    IF_Freq = FreqAndLimits[i][0];

                    if(!LOLowFreq)
                    {
                            cout << "WARNING: LO SET ABOVE THRESHOLD FOR HIGH BAND AMPLIFIER, WHILE LOW BAND LO AMP IS ACTIVE" << endl;
                    }
                    
                    double    iffreq[1];   
                    iffreq[0] = IF_Freq;
                    //FloatS Measured_IF = hsbDigMeasure(iffreq); // get value of tone in dBm
                    //FloatS Measured_IF = dsptest_dual_raven_2(dspPin, 400e6, 1, false, IF_Freq);
                    
                    //set module support path:
                    RFDIAG.SetIFDSA(Brick, MSBInput, msbDSA /*dB*/);
                    RFDIAG.ConnectIFOutput(Brick, MSBInput, IF_Output);
                    RFDIAG.SetIFFilter(Brick, MSBInput, MSB_Filter);     
                    TIME.Wait(0.00000);
                    
                    RF.SetSource (spin, IF_Level, IF_Freq);
                    RF.SetMeasure (mpin, RF_SCALAR, 0, IF_Freq, 1000, 32, RF_AVERAGE_UTP);
                    RF.Prepare();
                    
                    RF.StartMeasure(mpin);
                    TIME.Wait(0.1);
                    RF.ReadPower(mpin, power, simdata);
                    FloatS Measured_IF=power[SITE_1];
                    TIME.Wait(0.0);
                    //FloatS Measured_IF = RF_Measure_Level[SITE_1]; 
                             
                    TIME.Wait(0.025);
                    Measured_IF -= Reference_Power_Level;

                    IF_ConvGain[i][0] = IF_Freq;
                    IF_ConvGain[i][1] = Measured_IF;  
                        
                    IFResponseMag.Resize(i+1, Measured_IF);
                    IFResponseFreq.Resize(i+1, IF_Freq / 1e6);

                    IFResponse.Resize(2,i+1);
                    IFResponse[0] = IFResponseFreq;
                    IFResponse[1] = IFResponseMag;
                    PlotSeriesNum = IFPlot.PlotXYSeries(PlotSeriesNum, IFResponse, IF_Path_Name);

                    TestName = "Measured IF of " + IF_Path_Name + " @ IF Freq: " + (IF_Freq/1.0e6).GetText() + "MHz";

                    DLOG.Value(Measured_IF, FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2]), "dB", TestName, bin, Test_Failed, ++TNum);

                    TIME.Wait(0.0);  
                }

                DLOG.Text("");
                StringS OutputFileName = Globals::GetSavePath() + "MSB_IFPaths_" + input.GetText() + "_" + output.GetText() + "_"+IF_Path_Name + "_" + Globals::GetSerialNum() + ".txt";
                WriteSVArray(IF_ConvGain, Headers, OutputFileName);
                DLOG.Text("Test: " + IF_Path_Name + " Saved");
                DLOG.Text("To Plot:\n /ltx/python/plot_tabular_data.py " + OutputFileName);
                DLOG.Text("");

                IF_ConvGain.Clear();

                TIME.Wait(0.0);
                FirstPass = false;
            }  
        
       }

    IFPlot.Close();

    //TODO::RFDIAG.ResetPort (Brick, Module);

    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of Quad-Port IF Paths Tests");
    DLOG.Text(" Result: " + TestResult.GetText());
    DLOG.Text("");
    
    RF_ModTest_Reset_RF32Tester();
    //RF.SetSource(RF_Tester_Source_Port_LO, -120.0, LO_Freq);
    
    return TestResult;
}

//===========================================================

TMResultS MSBIFMatrix_DSA(BoolS DigPlot)
{
    TMResultS           TestResult        = TM_PASS;
    BoolM               Test_Failed       = false;
    StringS             bin = "Fail";
    StringS             TestName = "";
    BoolS               UserQuit = false;
    UnsignedS           TNum = 0;

    StringS1D           Headers(2);

    FloatS2D            IFResponse(2,0,0.0);
    FloatS1D            IFResponseFreq(1);
    FloatS1D            IFResponseMag(1);
    FloatS2D            IF_ConvGain; 
    
    const char*     output_modes[] = {"J5"};
    StringS1D       Output_Modes(output_modes);

    // The arrays IF_Path_Names, IF_Diplexers & IF_Filters define the IF paths that are being tested.
    // an common index will be used to get the mode settings from these arrays inside the main loop

    const char* if_paths[] = {      "_900MHz_LPF",
                                    "1900MHz_LPF",
                                    "2400MHz_LPF",
                                    "Bypass_Path_1",
                                    "Bypass_Path_2",
                                    "Bypass_Path_3"
                                     };

    StringS1D  IF_Path_Names(if_paths);

    RFMSBFilterS RFMSB_Filters[] = {    RF_MSB_FILTER_BYPASS                                                                             
                                        };
                                      
    // IF output
    RFIFOutputS RF_IF_OUTPUT[] ={   RF_IF_TO_DIGITIZER
                                  
                                    };


    UnsignedS Brick = Globals::GetBrick(); 
    UnsignedS Module = Globals::GetModule(); 

    //RFDIAG.ResetPort(Brick, Module);
    RF_ModTest_Reset_RF32Tester();

    PinM   spin = "Slot228_RF_29";
    PinM   mpin = "Slot228_RF_7";
    
    FloatS      LO_Level    = -200.0;
    FloatS      LO_Freq     = 0.0;
    BoolS       LOLowFreq   = true;
    BoolS       LOTerm      = false;
           
     RF.DefineSetup("MySetup", spin, RF_SOURCE_CW);
     RF.DefineSetup("MySetup", mpin, RF_MEASURE);
     RF.ResolveSetup("MySetup");
     RF.SelectSetup("MySetup");
     TIME.Wait(0.1);
            
    if (!RFDIAG.GetSetupResolved())
    {
        cout << "bad setup" << endl;
        throw std::exception();
    }                           
           
    UnsignedS MSBInput = 1;
    FloatS msbDSA = 0;
    //set module support path:
    RFDIAG.SetIFDSA(Brick, MSBInput, msbDSA /*dB*/);
    RFDIAG.ConnectIFOutput(Brick, MSBInput, RF_IF_TO_DIGITIZER);
    RFDIAG.SetIFFilter(Brick, MSBInput, RF_MSB_FILTER_BYPASS);     
    TIME.Wait(0.000001);
      
    
    StringS1D FreqFiles, TestNames(IF_Path_Names);
    FreqFiles = Globals::SearchSrcFiles(TestNames);
    FloatS2D FreqAndLimits; // Index 0 -> X Freq, LowLim, HighLim ...
    
    TIME.Wait(25msec);

    FloatS      IF_Freq     = 1e9;
    FloatS      IF_Level    = -20.0;
    
    FloatM power, simdata;
    
    FloatM RF_Measure_Level = 0.0; ; 
    FloatS Measured_Power_Level = -200.0;
    
    //RFDIAG.SetRFSystem(RF_SYSTEM_DRAGON);
    RF.SetSource (spin, IF_Level, IF_Freq);
    RF.SetMeasure(mpin, RF_SCALAR, IF_Level, IF_Freq, 1000, 1, RF_AVERAGE_UTP);
    RF.Prepare();
    RF.StartMeasure(mpin);
    RF.ReadPower(mpin, power, 0);
    Measured_Power_Level=power[SITE_1];
    TIME.Wait(0.0);
    
    StringS 		MyInputString, MyReturnString = "";
    
    //RFDIAG.SetRFSystem(RF_SYSTEM_DRAGON);
    FloatS Reference_Power_Level = Measured_Power_Level;  //Reference Measure
    
    TestName = "IF Reference Measurement, Bypass, IF Freq = " + (IF_Freq/1e6).GetText() + "MHz, RF Level = " + IF_Level.GetText() + "dBm";

    DLOG.Value(Reference_Power_Level, -2.0, 10.0, "dB", TestName, bin, Test_Failed, ++TNum);

    GNUPlotSV           IFPlot("MSB_IF","");
    IFPlot.SetXLabel("Freq [MHz]");
    IFPlot.SetYLabel("IF Response [dBm]");
    IFPlot.SetTitle("IF Paths");
    IFPlot.SetPersist();
    StringS inpin, outpin, anamonitor, wbif;

    IntS                PlotSeriesNum;
    BoolS FirstPass;
   
        for (UnsignedS PortIndex = 1; PortIndex < 5; ++PortIndex)
            {
            FirstPass = true;
            switch(PortIndex){

                case 1 : 
                inpin = "J3";
                outpin = "J7";
                anamonitor = "J8";
                wbif = "J9";
                break;  
                case 2 : 
                inpin = "J4";
                outpin = "J12";
                anamonitor = "J8";
                wbif = "J9";
                break;
                case 3 : 
                inpin = "J5";
                outpin = "J2";
                anamonitor = "J8";
                wbif = "J9";
                break;
                case 4 : 
                inpin = "J6";
                outpin = "J14";
                anamonitor = "J8";
                wbif = "J9";
                break;      

            }
                
                MSBInput = PortIndex;
                
            for (UnsignedS IF_Path_Index = 0; IF_Path_Index < IF_Path_Names.GetSize(); ++IF_Path_Index)
                {
                TNum = TESTNUM_QP_IF_PATHS + ((1 + IF_Path_Index) * TESTNUM_BASE_INCREMENT);

                StringS IF_Path_Name = IF_Path_Names[IF_Path_Index];
                RFMSBFilterS  MSB_Filter = RFMSB_Filters[IF_Path_Index];
                RFIFOutputS   IF_Output = RF_IF_OUTPUT[IF_Path_Index];

                FreqAndLimits = Globals::ReadSrcFile(FreqFiles[IF_Path_Index]);

                IF_ConvGain.Resize(FreqAndLimits.GetSize(2), 2);
                PlotSeriesNum = 0;
                IFResponseMag.Resize(0);
                IFResponseFreq.Resize(0);
                IFResponse.Resize(2,0);

                Headers[1] = IF_Path_Names[IF_Path_Index];
                
            if(IF_Path_Index == 0 || IF_Path_Index == 1 || IF_Path_Index == 2 || IF_Path_Index == 3)
                {
                        if(FirstPass){
                        MyInputString 	= "Connect Slot228_RF_29 to MSB "+ inpin.GetText() + " "+ "Connect Slot228_RF_7 to MSB " + outpin.GetText() + " -- Press Enter to Continue or Q to quit";
                        //			printf			(MyInputString);
                        //			abortTest		= ContinueProg();
                        UserQuit = ! ContinueMessagePrompt(MyInputString, false, UserQuit);
                        if(UserQuit)
                        {
                            //abortTest = false;
                            break;   
                        }
                        }           
                }
                else if (IF_Path_Index == 4)
                {
                    MyInputString 	= "Connect Slot228_RF_29 to MSB "+ inpin.GetText() + " "+ "Connect Slot228_RF_7 to MSB " + anamonitor.GetText() + " -- Press Enter to Continue or Q to quit";
                    //printf			(MyInputString);
                    //abortTest		= ContinueProg();RF32_ModTest
                    UserQuit = ! ContinueMessagePrompt(MyInputString, false, UserQuit);

                    if(UserQuit)
                    {
                        // abortTest = false;

                        break;   
                    }
                }
                else if (IF_Path_Index == 5)
                {
                    MyInputString 	= "Connect Slot228_RF_29 to MSB "+ inpin.GetText() + " "+ "Connect Slot228_RF_7 to MSB " + wbif.GetText() + " -- Press Enter to Continue or Q to quit";
                    //printf			(MyInputString);
                    //abortTest 		= ContinueProg();
                    UserQuit = ! ContinueMessagePrompt(MyInputString, false, UserQuit);

                    if(UserQuit)
                    {
                        //abortTest = false;
                        break;   
                    }
                }
                
                //UnsignedS MSBInput = 1;
                FloatS msbDSA = 0;
                FirstPass = false;
                //set module support path:
                RFDIAG.SetIFDSA(Brick, MSBInput, msbDSA /*dB*/);
                RFDIAG.ConnectIFOutput(Brick, MSBInput, IF_Output);
                RFDIAG.SetIFFilter(Brick, MSBInput, MSB_Filter);     
                TIME.Wait(0.00000);
                
                //RFDIAG.SetPortRcvIF(Brick, Module, IF_Diplexer, 0.0, IF_Filter);

                DLOG.Text("");
                //DLOG.Text("Measuring IF Response of " + IF_Path_Name + " From RF Port ["
                //           + QP_Receive_Input + "] to IF Port [J5]");
                //DLOG.Text("Diplexer Setting: [" + IF_Diplexer.GetText() + "]");
                //DLOG.Text("  Filter Setting: [" + IF_Filter.GetText() + "]");
                DLOG.Text("");

                for (int i = 0; i < FreqAndLimits.GetSize(2); ++i)
                {
                    IF_Freq = FreqAndLimits[i][0];

                    if(!LOLowFreq)
                    {
                            cout << "WARNING: LO SET ABOVE THRESHOLD FOR HIGH BAND AMPLIFIER, WHILE LOW BAND LO AMP IS ACTIVE" << endl;
                    }
                    
                    double    iffreq[1];   
                    iffreq[0] = IF_Freq;
                    //FloatS Measured_IF = hsbDigMeasure(iffreq); // get value of tone in dBm
                    //FloatS Measured_IF = dsptest_dual_raven_2(dspPin, 400e6, 1, false, IF_Freq);
                    
                    //set module support path:
                    RFDIAG.SetIFDSA(Brick, MSBInput, msbDSA /*dB*/);
                    RFDIAG.ConnectIFOutput(Brick, MSBInput, IF_Output);
                    RFDIAG.SetIFFilter(Brick, MSBInput, MSB_Filter);     
                    TIME.Wait(0.00000);
                    
                    RF.SetSource (spin, IF_Level, IF_Freq);
                    RF.SetMeasure (mpin, RF_SCALAR, 0, IF_Freq, 1000, 32, RF_AVERAGE_UTP);
                    RF.Prepare();
                    
                    RF.StartMeasure(mpin);
                    TIME.Wait(0.1);
                    RF.ReadPower(mpin, power, simdata);
                    FloatS Measured_IF=power[SITE_1];
                    TIME.Wait(0.0);
                    //FloatS Measured_IF = RF_Measure_Level[SITE_1]; 
                             
                    TIME.Wait(0.025);
                    Measured_IF -= Reference_Power_Level;

                    IF_ConvGain[i][0] = IF_Freq;
                    IF_ConvGain[i][1] = Measured_IF;  
                        
                    IFResponseMag.Resize(i+1, Measured_IF);
                    IFResponseFreq.Resize(i+1, IF_Freq / 1e6);

                    IFResponse.Resize(2,i+1);
                    IFResponse[0] = IFResponseFreq;
                    IFResponse[1] = IFResponseMag;
                    PlotSeriesNum = IFPlot.PlotXYSeries(PlotSeriesNum, IFResponse, IF_Path_Name);

                    TestName = "Measured IF of " + IF_Path_Name + " @ IF Freq: " + (IF_Freq/1.0e6).GetText() + "MHz";

                    DLOG.Value(Measured_IF, FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2]), "dB", TestName, bin, Test_Failed, ++TNum);

                    TIME.Wait(0.0);  
                }

                DLOG.Text("");
                StringS OutputFileName = Globals::GetSavePath() + "QPIFPaths_" + IF_Path_Name + "_" + Globals::GetSerialNum() + ".txt";
                WriteSVArray(IF_ConvGain, Headers, OutputFileName);
                DLOG.Text("Test: " + IF_Path_Name + " Saved");
                DLOG.Text("To Plot:\n /ltx/python/plot_tabular_data.py " + OutputFileName);
                DLOG.Text("");

                IF_ConvGain.Clear();

                TIME.Wait(0.0);
                FirstPass = false;
            }  
        
       }

    IFPlot.Close();

    //TODO::RFDIAG.ResetPort (Brick, Module);

    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of Quad-Port IF Paths Tests");
    DLOG.Text(" Result: " + TestResult.GetText());
    DLOG.Text("");
    
    RF_ModTest_Reset_RF32Tester();
    //RF.SetSource(RF_Tester_Source_Port_LO, -120.0, LO_Freq);
    
    return TestResult;
}


TMResultS MSB_DSA(FloatS1D Freqs,UnsignedS StartPort, UnsignedS EndPort)
{
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;

    FloatS          Source_Level = -20.0;    

    const char*     input_modes[] = {"J3", "J4", "J5", "J6"};
    StringS1D       Input_Modes(input_modes);

    const char*     output_modes[] = {"J7", "J12", "J2", "J14"};
    StringS1D       Output_Modes(output_modes);

    const unsigned  dsa_nums[] = {1,1,1,1};
    UnsignedS1D     DSA_Nums(dsa_nums);
    const           FloatM SimData;
    
    const char* if_paths[] = {  "Bypass_Path_1"
                             };

    StringS1D  IF_Path_Names(if_paths);

    RFMSBFilterS RFMSB_Filters[] = {    RF_MSB_FILTER_BYPASS                                       
                                   };
                                      
    // IF output
    RFIFOutputS RF_IF_OUTPUT[] ={   RF_IF_TO_DIGITIZER
                                                                      
                                };
    

    UnsignedS       BRICK = Globals::GetBrick();//4; 
    UnsignedS       QPModule = Globals::GetModule();//1; 

    StringS1D TestNames(Freqs.GetSize());
    TestNames = "DSA_";

    TestNames += CONV.IntToString(Freqs/1e6);   // freqs in mhz
    TestNames += "MHz_";

    StringS1D DSASettingsFiles;
    DSASettingsFiles = Globals::SearchSrcFiles(TestNames);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D DSASettingsAndLimits; 

    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[0]);

    FloatS1D        DSA_Deltas_dB(DSASettingsAndLimits.GetSize(2),0);

    StringS1D       Headers(Freqs.GetSize()+1);
    FloatS2D        Data(Headers.GetSize(), DSASettingsAndLimits.GetSize(2), 0.0);

    Headers[0]      = "DSA_Setting";
    StringS inpin, outpin;
     BoolS               UserQuit = false;
     StringS 		MyInputString, MyReturnString = "";

    FloatS ExpectedMeas = 0.0;

    UnsignedS       GainSelect;
    //RF.Initialize(RF_INITIALIZE_PARTIAL);
    //RFDIAG.ResetPort(BRICK, QPModule);
    for (UnsignedS InputMode_Index = StartPort; InputMode_Index <= EndPort; ++InputMode_Index)
    {
        //StringS QP_Source_Input = Input_Modes[InputMode_Index];
        PinM RF_Tester_Source_Port = "Slot228_RF_29";
        PinM RF_Tester_Measure_Port = "Slot228_RF_7";
        UnsignedS DSA_Num = DSA_Nums[1];

        RFPortSrcModeS QP_Source_Input_Mode = RF_PORT_SRC_MODE((int)(InputMode_Index + 1));

        if(!SYS.TesterSimulated())
                 
        //RF.Initialize(RF_INITIALIZE_PARTIAL);
       // RF.Initialize();

            //StringS QP_Source_Output = Output_Modes[OutputMode_Index];
                      
             switch(InputMode_Index){

                case 1 : 
                inpin = "J3";
                outpin = "J7";;
                break;  
                case 2 : 
                inpin = "J4";
                outpin = "J12";
                break;
                case 3 : 
                inpin = "J5";
                outpin = "J2";
                break;
                case 4 : 
                inpin = "J6";
                outpin = "J14";;
                break;      

            }
            
                       if(InputMode_Index == 1)
                {
                       
                        MyInputString 	= "Connect Slot228_RF_29 to MSB "+ inpin.GetText() + " "+ "Connect Slot228_RF_7 to MSB " + outpin.GetText() + " -- Press Enter to Continue or Q to quit";
                        //			printf			(MyInputString);
                        //			abortTest		= ContinueProg();
                        UserQuit = ! ContinueMessagePrompt(MyInputString, false, UserQuit);
                        if(UserQuit)
                        {
                            //abortTest = false;
                            break;   
                        }
                                  
                }
                else if (InputMode_Index == 2)
                {
                    MyInputString 	= "Connect Slot228_RF_29 to MSB "+ inpin.GetText() + " "+ "Connect Slot228_RF_7 to MSB "  + outpin.GetText() + " -- Press Enter to Continue or Q to quit";
                    //printf			(MyInputString);
                    //abortTest		= ContinueProg();RF32_ModTest
                    UserQuit = ! ContinueMessagePrompt(MyInputString, false, UserQuit);

                    if(UserQuit)
                    {
                        // abortTest = false;

                        break;   
                    }
                }
                else if (InputMode_Index == 3)
                {
                    MyInputString 	= "Connect Slot228_RF_29 to MSB "+ inpin.GetText() + " "+ "Connect Slot228_RF_7 to MSB "  + outpin.GetText() + " -- Press Enter to Continue or Q to quit";
                    //printf			(MyInputString);
                    //abortTest 		= ContinueProg();
                    UserQuit = ! ContinueMessagePrompt(MyInputString, false, UserQuit);

                    if(UserQuit)
                    {
                        //abortTest = false;
                        break;   
                    }
                }
            
                            else if (InputMode_Index == 4)
                {
                    MyInputString 	= "Connect Slot228_RF_29 to MSB "+ inpin.GetText() + " "+ "Connect Slot228_RF_7 to MSB " +  outpin.GetText() + " -- Press Enter to Continue or Q to quit";
                    //printf			(MyInputString);
                    //abortTest 		= ContinueProg();
                    UserQuit = ! ContinueMessagePrompt(MyInputString, false, UserQuit);

                    if(UserQuit)
                    {
                        //abortTest = false;
                        break;   
                    }
                }
            
            

                for ( UnsignedS Freq_Index = 0; Freq_Index < Freqs.GetSize(); ++Freq_Index ) // 
                {
                    TNum = TESTNUM_QP_INPUT_DSA + (InputMode_Index * 50 * TESTNUM_BASE_INCREMENT)
                        + ((GainSelect-1) * 10 * TESTNUM_BASE_INCREMENT)
                        + (Freq_Index * TESTNUM_BASE_INCREMENT) ;

                    FloatS Freq = Freqs[Freq_Index];
                                   

                    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[Freq_Index]);

                    //RFDIAG.ResetPort (BRICK, QPModule);

                    Headers[Freq_Index + 1] = (Freq/1e6).GetText() + "MHz";
                    
                    RF.DeleteSetup("QP_DSA");
                    RF.DefineSetup("QP_DSA",RF_Tester_Source_Port,RF_SOURCE_CW,RF_DEFAULT_MODE);           
                    RF.DefineSetup("QP_DSA",RF_Tester_Measure_Port, RF_MEASURE);
                            
                    RF.ResolveSetup("QP_DSA");
                           
                        if (!RFDIAG.GetSetupResolved())
                        {
                        cout << "bad setup" << endl;
                        throw std::exception();
                        }                           
                           
                    RF.SelectSetup( "QP_DSA");  
                    
                    

                    if(!SYS.TesterSimulated())
                    {
                        RF.SetSource(RF_Tester_Source_Port, Source_Level, Freq);
                        
                    }
                    UnsignedS MSBInput = InputMode_Index;
                    FloatS msbDSA = 0;
                    //set module support path:
                    RFDIAG.SetIFDSA(BRICK, MSBInput, msbDSA /*dB*/);
                    RFDIAG.ConnectIFOutput(BRICK, MSBInput, RF_IF_TO_DIGITIZER);
                    RFDIAG.SetIFFilter(BRICK, MSBInput, RF_MSB_FILTER_BYPASS);     
                    TIME.Wait(0.000001);

                    if(!SYS.TesterSimulated())
                    {
                        
                        RF.SetMeasure(RF_Tester_Measure_Port,RF_SCALAR, 0.0, Freq,1e3);
                              
                        RF.Prepare();
                                    
                        RF.StartMeasure(RF_Tester_Measure_Port);
                        TIME.Wait(0.025);
                        
                        
                       
                    }
                    
                    TIME.Wait(25msec);
                    FloatM RF_Measure_Level = 0.0;
                    FloatS Measured_Power_Level = -200.0;
                    if(!SYS.TesterSimulated())
                    {
                                                                
                        RF.ReadPower(RF_Tester_Measure_Port, RF_Measure_Level,SimData);
                        Measured_Power_Level = RF_Measure_Level[SITE_1];
                        
                        TIME.Wait(0.0);
                    }
                    
                    FloatS RF_Reference_Level = Measured_Power_Level;  //Reference Measure
                    
                    DLOG.Text("");
                    DLOG.Text("Testing MSB DSA [" + DSA_Num.GetText() + "]"  + " @ " + (Freq/1e6).GetText() + " MHz");
                    DLOG.Text("Reference Measurement[dBm] = " + RF_Reference_Level.GetText());
                    DLOG.Value(RF_Reference_Level, -13,  13, "dB", TestName, bin, Test_Failed, ++TNum);
                    DLOG.Text("");
                    //DLOG.Text("     Source Input Mode: [" + QP_Source_Input_Mode.GetText() + "]");
                    DLOG.Text("");

                    UnsignedS DSA_Setting_Index = 0;
                    for (DSA_Setting_Index = 0; DSA_Setting_Index <DSASettingsAndLimits.GetSize(2); ++DSA_Setting_Index)
                    {   
                        FloatS DSA_Setting = DSASettingsAndLimits[DSA_Setting_Index][0];

                        if (InputMode_Index == 0 && GainSelect == 0) 
                            Data[0][DSA_Setting_Index] = DSA_Setting;
                        
                        //RFDIAG.SetPortSrc(BRICK, QPModule, QP_Source_Input_Mode, DSA_Setting, GainMode, OutputMode_Index + 1, 0.0);
                        RFDIAG.SetIFDSA(BRICK, MSBInput, DSA_Setting /*dB*/);
                        TIME.Wait(2msec);

                        if(!SYS.TesterSimulated())
                        {
                        FloatS expectedLevel = RF_Reference_Level-DSA_Setting;
                        
                        RF.SetMeasure(RF_Tester_Measure_Port,RF_SCALAR, (expectedLevel +10.0), Freq,1e3);
                        RF.Prepare();
                        TIME.Wait(0.025);
                        RF.StartMeasure(RF_Tester_Measure_Port);
                        TIME.Wait(0.025);
                        RF.ReadPower(RF_Tester_Measure_Port, RF_Measure_Level,SimData);
                                             
                           TIME.Wait(0.025);
                        }

                        FloatS DSA_Delta_dB = RF_Measure_Level[SITE_1] - RF_Reference_Level;
                        DSA_Deltas_dB[DSA_Setting_Index] = DSA_Delta_dB;

                        //TestName = "[" + J3 + "] -> [" + J7 + "]  ";
                        TestName += " MSB DSA [" + DSA_Num.GetText() + "] Set to " + DSA_Setting.GetText() + " , "  + " @ " + (Freq/1e6).GetText() + "MHz";
                        
                        FloatS LLIM = DSASettingsAndLimits[DSA_Setting_Index][1];
                        FloatS HLIM = DSASettingsAndLimits[DSA_Setting_Index][2];

                        DLOG.Value(DSA_Delta_dB, -DSA_Setting + LLIM, -DSA_Setting + HLIM, "dB", TestName, bin, Test_Failed, ++TNum);
                        TestName = "";
                        Data[Freq_Index + 1][DSA_Setting_Index ] = DSA_Deltas_dB[DSA_Setting_Index] + DSA_Setting;   // Get the error from Set Value
                        TIME.Wait(0.0);
                    }
                    TIME.Wait(0.0);
                
                
                }   // Frequency Loop
                StringS OutputFileName = Globals::GetSavePath()+ "MSB_DSA_"  + "_" + Globals::GetSerialNum()+
                //    + "_" + QP_Source_Input + "_to_" + QP_Source_Output 
                + "_DSA" + DSA_Num.GetText() + ".txt";

                WriteSVArray(Data, Headers, OutputFileName);

                DLOG.Text("");
                DLOG.Text("DSA Test Data Saved");
                DLOG.Text("To Plot:\n /ltx/python/plot_tabular_data.py " + OutputFileName);
                DLOG.Text("");

        TIME.Wait(0.0);  
    }    // Input loop 

    //RFDIAG.ResetPort (BRICK, QPModule);
    if(!SYS.TesterSimulated())

    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of Quad-Port Input DSA Tests ");
    DLOG.Text("Result: " + TestResult.GetText() );
    DLOG.Text("");
    RF.DeleteSetup("QP_DSA");
    
    RF_ModTest_Reset_RF32Tester();
    
    return TestResult;
}









