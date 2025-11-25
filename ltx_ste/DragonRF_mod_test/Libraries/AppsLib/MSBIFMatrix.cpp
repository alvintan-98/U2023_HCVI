#include <UnisonDiag.h>
//#include "Rf16IDriver.h"
//#include "IDriver.h"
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

using namespace std;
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
				GNUplot_dBm(fArray, digN, sampleFreq); // Jims stuff This will plot with 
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













