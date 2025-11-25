//


#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
#include "addFunction.h"

using namespace std;

//-----------------------------------------------------------
int CalculateBin (int N, double Fs, double *Ftone)	/*	Number of Samples, Sampling Frequency (kHz), Desired Tone Frequency (kHz) */
{
	int    M;										/*	Output Bin Number */
	double Mtemp, M_local;
	int    NyqRegion = 1;				/*	0< Region1 <F2/2 ,  Fs/2<Region2<1Fs; 
														Fs< Region3 <3F2/2, 3Fs/2<Region4<2Fs; 
														2Fs< Region5 <5F2/2, 5Fs/2<Region6<3Fs; 
														3Fs< Region7 <7F2/2, 7Fs/2<Region8<4Fs; */

	
	M_local =  (*Ftone *(double)(N))/Fs;			/*	calculate fractional M: */
	M  =  (int)(M_local + 0.5);						/*	round to get an integer value for M: */
	Mtemp = M;

	*Ftone = ((double) (M)) * Fs / ((double) N);	/*	calculate actual bin tone */
	while (Mtemp > (N/2))
	{
		Mtemp = N - Mtemp;
		NyqRegion = NyqRegion + 1;
		if (Mtemp<0)
		{
			Mtemp = (Mtemp * (-1));
		}
	}           
	M = (int)Mtemp;
	return M;
}
//-------------------------------------------------------
void DiagControlMSB()
{
    UnsignedS mOutput = 1;
    BoolS     mGain   = 0;
    UnsignedS mBrick = 2; 
    //UnsignedS mModule = 1;
    UnsignedS mPort =1;
    //FloatS mDSA = 10;
    //RFPortRcvMode Mode = "RF_PORT_GAIN_ON"; 
    RFDIAG.SetIFMatrixOutputGain (mBrick, mOutput, mGain); //force use op amp path on MSB
   //SetIFMatrixOutputGain (const UnsignedS& Brick, const UnsignedS& Output, const BoolS& Gain);   
}
//------------------------------------------------------------
void DiagControlIFDSA(FloatS IFDSA)
{
    UnsignedS Brick  = 2;
    UnsignedS Module = 1;  //1 = RFPort Module 1, 2= RFPort Module 2
    //RFDIAG.SetPortSrcOutputDSA (Brick, Module, Port, IFdsa);
    //FloatS DSA= 13.689630;
    RFDIAG.SetPortRcvIF(Brick, Module, RF_PORT_DIPLEXER_200MHZ,IFDSA, RF_PORT_FILTER_LP_200MHZ);
    //RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U5);  
    //RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U89);    
}
//------------------------------------------------------------------------------
void SetLOGenerator(FloatS1D freqlevel)
{     
     RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_FREQUENCY_AND_LEVEL, freqlevel);
      // read response
      //static StringS ReadGeneratorResponse(const RF_GENERATOR Generator);
}
//------------------------------------------------------------------------------
void SetGenerator1(FloatS1D freqlevel)
{     
     RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, freqlevel);
      // read response
      //static StringS ReadGeneratorResponse(const RF_GENERATOR Generator);
}

//----------------------------------------------------------------------------------
void DiagControlRFRcvInput (FloatS rfMsrRng, FloatS mInDSA)
{
	UnsignedS mOutput = 1;
    BoolS     mGain   = 0;
    UnsignedS mBrick = 2; 
    UnsignedS mModule = 2;
    UnsignedS mPort =1;
    FloatS mDSA = 28; //16;//31.75;  // set to 22 orig.
    FloatS InDSA;
    FloatS targetEVMDSA ; 
  
   
  	BoolS LNA1,LNA2,LNA3;
	//if (rfMsrRng >= 3.0 ){
   if ((rfMsrRng <= 10.0 ) && (rfMsrRng >=3)){  // PATH 4
        LNA1 = false;
        LNA2 = false;
        LNA3 = true;
        mDSA = 28;
        InDSA = 12;}
   else if((rfMsrRng <= 2.0)&& (rfMsrRng >= -10.0)){//PATH3
        LNA1 = true;
        LNA2 = false;
        LNA3 = false;
        mDSA = 28;
        InDSA = 0; } 
    else if (rfMsrRng >= -20.0){//PATH2
        LNA1 = true;
        LNA2 = true;
        LNA3 = false;
        mDSA = 28; 
        InDSA = 0;}//setIFDSA[minPosition];}//set IFDSA correspond to lowest EVM found0;}
   
       // LNA1 = false;
       // LNA2 = false;
       // LNA3 = true;
     TIME.Wait(25msec);    
	  RFDIAG.SetPortRcv (
                    mBrick,
                    mModule,
                    mPort ,                        // RF DUT Port
                    RF_PORT_RCV_MODE_SCALAR ,       // Scalar or Vector
                    InDSA,                                // Input DSA
                    LNA1,                                  // LNA1                    
                    LNA2,                                  // LNA2
                    RF_PORT_DISCRIMINATOR_BYPASS,           // Discriminator    
                    LNA3,                                  // LNA3
                    false,                                  // LOTerminated
                    false,                              // LOLowFrequency
                    RF_PORT_DIPLEXER_200MHZ,         //////////        // IFDiplexer    
                    mInDSA,                                // IFDSA
                    RF_PORT_FILTER_LP_200MHZ);         /////vobs/ltx_ste/EVM/Deskew_centos_6p2_20131120.tar.gz////       // IFFilter
  
}
//----------------------------------------------------------------------------------

void DiagControlIFByPass (FloatS rfMsrRng)
{
	 UnsignedS mOutput = 1;
    BoolS     mGain   = 0;
    UnsignedS mBrick = 2; 
    UnsignedS mModule = 1;
    UnsignedS mPort =1;
    FloatS mDSA = 28; //16;//31.75;  // set to 22 orig.
    FloatS InDSA;
    FloatS targetEVMDSA ; 
  
   
  	BoolS LNA1,LNA2,LNA3;
	//if (rfMsrRng >= 3.0 ){
   if ((rfMsrRng <= 10.0 ) && (rfMsrRng >=6)){  // PATH 4  >=3
        LNA1 = false;
        LNA2 = false;
        LNA3 = true;
        mDSA = 0;//28; for more IF signal since bypass have no amplifier
        InDSA = 12;}
   else if((rfMsrRng <= 5.0)&& (rfMsrRng >= -10.0)){//PATH3  <=2
        LNA1 = false;//true;
        LNA2 = true;//false;
        LNA3 = false;
        mDSA = 0;//28;
        InDSA = 0; } 
    else if (rfMsrRng >= -20.0){//PATH2
        LNA1 = false ;//true;
        LNA2 = true;
        LNA3 = true;//false;
        InDSA = 0;
        mDSA = 0;}//28//setIFDSA[minPosition];}//set IFDSA correspond to lowest EVM found0;}
   
       // LNA1 = false;
       // LNA2 = false;
       // LNA3 = true;
     TIME.Wait(25msec);    
	  RFDIAG.SetPortRcv (
                    mBrick,
                    mModule,
                    mPort ,                        // RF DUT Port
                    RF_PORT_RCV_MODE_SCALAR ,       // Scalar or Vector
                    InDSA,                                // Input DSA
                    LNA1,                                  // LNA1                    
                    LNA2,                                  // LNA2
                    RF_PORT_DISCRIMINATOR_BYPASS,           // Discriminator    
                    LNA3,                                  // LNA3
                    false,                                  // LOTerminated
                    false,                              // LOLowFrequency
                    RF_PORT_DIPLEXER_200MHZ,         //////////        // IFDiplexer    
                    mDSA,                                // IFDSA
                    RF_PORT_FILTER_LP_200MHZ);         /////vobs/ltx_ste/EVM/Deskew_centos_6p2_20131120.tar.gz////       // IFFilter
  RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U88); 
 // RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U89); 
  RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U5);  
}

void DiagFlipToIFByPassPath()
{
  UnsignedS mBrick = 2; 
  UnsignedS mModule = 1;
  
  RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U88); 
  //RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U89); 
  RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U5);  
}


      
void DiagSetHiPathFilter(PinM MSR, IntS filter)
{
    if(filter ==1)
    {   RFDIAG.SetPortRcvRFDiscriminator(MSR, RF_PORT_DISCRIMINATOR_1_6GHZ);}
    else if (filter == 2)
    {RFDIAG.SetPortRcvRFDiscriminator(MSR, RF_PORT_DISCRIMINATOR_3_2GHZ);}
    else
    {RFDIAG.SetPortRcvRFDiscriminator(MSR, RF_PORT_DISCRIMINATOR_BYPASS);}
}      
      
void CalLOAmp(UnsignedS Brick, UnsignedS Module)
{
    RFDIAG.CalibratePA (Brick, Module, RF_PORT_DIG_POT_2_CH_1);
}

void LNA2_OFF_LNA3_ON()
{
    UnsignedS mBrick = 2; 
    UnsignedS mModule = 1;
    //LNA2_OFF
    RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U59); 
    RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U57); 
    RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U56); 
    //LNA3_ON
    RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U73); 
    RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U71); 
    RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U70); 
}

void LNA1_OFF_LNA3_ON()
{
    UnsignedS mBrick = 2; 
    UnsignedS mModule = 1;
    //LNA1_OFF
    RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U43); 
    RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U42); 
    RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U40); 
    //LNA3_ON
    RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U73); 
    RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U71); 
    RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U70); 
}

void LNA1_OFF_LNA2_ON()
{
    UnsignedS mBrick = 2; 
    UnsignedS mModule = 1;
    //LNA1_OFF
    RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U43); 
    RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U42); 
    RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U40); 
    //LNA3_ON
    RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U59); 
    RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U57); 
    RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U56); 
}

void DiagControlMsrInutDSA(FloatS mDSA)
{
    UnsignedS mBrick = 2; 
    UnsignedS mModule = 1;
    UnsignedS mPort =1;
    RFDIAG.SetPortRcvInput(mBrick, mModule, mPort, RF_PORT_RCV_MODE_SCALAR, mDSA, false);//true
    //RFDIAG.SetPortRcvInput(mBrick, mModule, mPort, RF_PORT_RCV_MODE_SCALAR, mDSA, true); //default
    //RFDIAG.SetPortSrcOutput (mBrick, mModule, mPort, mDSA);
}

void DiagControlMSBpath()
{
      UnsignedS mBrick  = 2;   //even brick
      UnsignedS  msbInput = 4;  
      UnsignedS  msbOutput = 4; 
      BoolS      msbGain2  = true;
      UnsignedS  msbPort   = 2;
      RFDIAG.SetIFMatrix (mBrick, msbInput, msbOutput, msbGain2, msbPort);
}

/*//------------------------------------------
void DiagControlMsrPath(UnsignedS mPath)
{
    UnsignedS mBrick = 2; 
    UnsignedS mModule = 1;
    RFDIAG.SetPortRcv (mBrick, mModule, mPath);
}*/

//---------------------------------------------------------------------------------
 /*       //RF.SetAWGGain (SRC, 
    RF.ReadCalFactorsRF (MSR, rbRfCalF );   // get rf cal factor
    RF.StartAWG             (SRC, RF_MODULATION_I_Q, RF_TONE_1);
    
    UnsignedS Brick  = 2;
    UnsignedS Port   = 1;    
    UnsignedS Module = 2;
    FloatS dsa = 4.0;
    FloatS dsaStart = 0.0, dsaStep = 4, dsaStop = 20;
    FloatS rfLevelTemp = rfLevel;
    BoolS loopSrc = false;
    dsa = OutputDSA;
    RFDIAG.SetPortSrcOutputDSA (Brick, Module, Port, dsa);
//SetPortSrcOutputDSA (const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const FloatS& DSA);
  
    UnsignedS mOutput = 1;
    BoolS     mGain   = 0;
    UnsignedS mBrick = 1; 
    UnsignedS mModule = 2;
    UnsignedS mPort =1;
    FloatS mDSA = 10;
    //RFPortRcvMode Mode = "RF_PORT_GAIN_ON"; 
    RFDIAG.SetIFMatrixOutputGain (mBrick, mOutput, mGain); //force use op amp path on MSB
   //SetIFMatrixOutputGain (const UnsignedS& Brick, const UnsignedS& Output, const BoolS& Gain);   
    //RFDIAG.SetPortRcvInput(RcvBrick, RcvModule, RcvPort, RF_PORT_GAIN, RcvDSA, true);
    //RFDIAG.SetPortRcvInput(mBrick, mModule, mPort, RF_PORT_RCV_MODE_SCALAR, mDSA, true);
   //static void SetPortRcvInput(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const RFPortRcvModeS& Mode, const FloatS& DSA, const BoolS& Gain);
     //RF_PORT_U5, RF_PORT_U89
     //FlipPortSwitches (const UnsignedS& Brick, const UnsignedS& Module, const RF_PORT_SWITCH Switch);
     //SetPortRcvIF(const UnsignedS& Brick, const UnsignedS& Module, const RFPortDiplexerS& Diplexer, const FloatS& DSA, const RFPortFilterS& Filter);
     
     FloatS DSA= 13.689630;
     RFDIAG.SetPortRcvIF(mBrick, mModule, RF_PORT_DIPLEXER_50MHZ, DSA, RF_PORT_FILTER_LP_200MHZ);
     RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U5);  
     RFDIAG.FlipPortSwitches (mBrick, mModule, RF_PORT_U89);  
    
      // SetIFMatrix - Setups the IF matrix based on input mux # (1-4), output mux # (1-4), gain mode (true or false) and port # (1-2)
      //static void SetIFMatrix (const UnsignedS& Brick, const UnsignedS& Input, const UnsignedS& Output, const BoolS& Gain, const UnsignedS& Port);
      UnsignedS  msbInput = 4;
      UnsignedS  msbOutput = 4; 
      BoolS      msbGain2  = true;
      UnsignedS  msbPort   = 2;
      RFDIAG.SetIFMatrix (mBrick, msbInput, msbOutput, msbGain2, msbPort);
*/
/*
UnsignedS mOutput = 1;
    BoolS     mGain   = 0;
    UnsignedS mBrick = 4; 
    UnsignedS mModule = 1;
    //UnsignedS mPort =1;
    FloatS mDSA = 28; //16;//31.75;  // set to 22 orig.
    FloatS InDSA;
    FloatS targetEVMDSA ; 
  
  BoolS LNA1,LNA2,LNA3;
   
   //if (rfMsrRng >= 3.0 ){
   if ((rfMsrRng <= 10.0 ) && (rfMsrRng >=3)){  // PATH 4
        LNA1 = false;
        LNA2 = false;
        LNA3 = true;
        mDSA = 28;
        InDSA = 12;}
   else if((rfMsrRng <= 2.0)&& (rfMsrRng >= -10.0)){
        LNA1 = true;
        LNA2 = false;
        LNA3 = false;
        mDSA = 28;
        InDSA = 0;} 
    else if (rfMsrRng >= -20.0){
        LNA1 = true;
        LNA2 = true;
        LNA3 = false;
        InDSA = 0;
        mDSA = 28; }//setIFDSA[minPosition];}//set IFDSA correspond to lowest EVM found0;}
   
       // LNA1 = false;
       // LNA2 = false;
       // LNA3 = true;
   TIME.Wait(25msec);    
     
    for (int DSALoop = 0; DSALoop <= 60; DSALoop++)
    {
  
    RFDIAG.SetPortRcv (
                    mBrick,
                    mModule,
                    testPort ,                        // RF DUT Port
                    RF_PORT_RCV_MODE_SCALAR ,       // Scalar or Vector
                    InDSA,                                // Input DSA
                    LNA1,                                  // LNA1                    
                    LNA2,                                  // LNA2
                    RF_PORT_DISCRIMINATOR_BYPASS,           // Discriminator    
                    LNA3,                                  // LNA3
                    false,                                  // LOTerminated
                    false,                              // LOLowFrequency
                    RF_PORT_DIPLEXER_200MHZ,         //////////        // IFDiplexer    
                    mDSA,                                // IFDSA
                    RF_PORT_FILTER_LP_200MHZ);         /////vobs/ltx_ste/EVM/Deskew_centos_6p2_20131120.tar.gz////       // IFFilter

*/
