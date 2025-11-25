/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/




//#include "DiagCommonSupport.h"
#include "kestrel_ck.h"

        

 
 

TMResultM KestrelChecker(void)
{
        TMResultM   TestResult     = TM_PASS;
        bool retVal = true;
        StringS returnString;

        DLOG.Text(" ");

        DLOG.Text("*************************************************************************************************************************************************");  
        DLOG.Text("****************************************************                                 ************************************************************");  
        DLOG.Text("****************************************************        Kestrel Diagnostics      ************************************************************");
        DLOG.Text("****************************************************                                 ************************************************************");  
        DLOG.Text("*************************************************************************************************************************************************");  



TestResult |= KestrelGetDutBoardInfo();
TestResult |= CheckAllPowerSupply();
TestResult |= CheckPLOLock();
TestResult |= CheckQBandModule();
//TestResult |= CheckQBandNoise();
TestResult |= CheckEBandModule();
//TestResult |= CheckEBandNoise();



//KestrelCheckCalfilesExist();
   

//TestModuleCBits();





        return TestResult;
}
  


void CheckFileOpen(void)
{
PinML EBandPins ="EBandSrc + EBandMeasure";
PinML QBandPins = "QBandSrc + QBandMeasure";
        KestrelOpenCalfiles(EBandPins, QBandPins);
     FloatS1D frequencyList = KestrelReadFrequencyFile(frequencyFilename);
     cout<<"testing file open"<<endl;
     
}




TMResultM CheckAllPowerSupply(void)
{

   TMResultM   TestResult     = TM_PASS;
   StringS dlogString;
   FloatS settelingTime;
   FloatS target;
   FloatS d_hilimit;
   FloatS d_lolimit;
   PinM srcPin ;
   PinM msrPin ;
   PinML cBits ;
   int testID;       
   bool retVal = false;

   bool RX_Module = true;//TODO make this dependent on Borard part number
   testID=10000;

   
   if (RX_Module)
   {
        //****************************************************
        //****                 OVI_1 as Source            ****
        //****************************************************
        srcPin = "OVI_1";
        d_hilimit = 3.5;
        d_lolimit = 3.1;
        target=3.3;

        FloatS zero_target = 0.0;
        FloatS zero_hiLimit =0.15;
        FloatS zero_loLimit =-0.15;

					msrPin = "OVI_1"; 
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_1";
							dlogString= "Cap_VBat1_LDO1_3V3 On";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "Cap_VBat1_LDO1_3V3 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
        else 
							cout<< "OVI_1 is Not a valid Pin in this tester Configuration."<<endl;
		
		
		
		
		
					msrPin = "FX2_1"; 
                                        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_1 + ECBIT_2";
							dlogString= "VBat1_LDO1_3V3_K2";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "VBat1_LDO1_3V3_K2 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else 
							cout<< "FX2_1 is Not a valid Pin in this tester Configuration."<<endl;



        msrPin = "VI16_1";  
        
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_1 + ECBIT_3";
							dlogString= "VBat1_LDO2_3V3_J1";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "VBat1_LDO2_3V3_J1 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else 
							cout<< "VI16_1 is Not a valid Pin in this tester Configuration."<<endl;




        msrPin = "FX2_2"; 
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_1 + ECBIT_3 + ECBIT_4";
							dlogString= "VBat1_LDO2_3V3_I2";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "VBat1_LDO2_3V3_I2 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else 
							cout<< "FX2_2 is Not a valid Pin in this tester Configuration."<<endl;
							
							
							
        //****************************************************
        //****                 OVI_2 as Source            ****
        //****************************************************
        srcPin = "OVI_2";
        d_hilimit = 3.5;
        d_lolimit = 3.1;
        target=3.3;
        
        msrPin = "OVI_2";  
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_5";
							dlogString= "Cap_VBat2_LDO3_3V3_J14";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "Cap_VBat2_LDO3_3V3_J14 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
				 else 
							cout<< "OVI_2 is Not a valid Pin in this tester Configuration."<<endl;







        msrPin = "FX2_3";  
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_5 + ECBIT_6";
							dlogString= "VBat2_LDO3_3V3_I14";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "VBat2_LDO3_3V3_I14 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
				 }
				 else 
							cout<< "FX2_3 is Not a valid Pin in this tester Configuration."<<endl;
				 
				 
				 

        msrPin = "VI16_2";  
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_5 + ECBIT_7";
							dlogString= "LDO_VOut_H1";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "LDO_VOut_H1 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else 
							cout<< "FX2_3 is Not a valid Pin in this tester Configuration."<<endl;
					

        msrPin = "FX2_4"; 
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
								cBits = "ECBIT_5 + ECBIT_7 + ECBIT_8";
								dlogString= "LDO_VOut_H1";
								psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
								TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
								dlogString= "LDO_VOut_H1 OFF";
								TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else 
							cout<< "FX2_4 is Not a valid Pin in this tester Configuration."<<endl;




        //****************************************************
        //****                 OVI_3 as Source            ****
        //****************************************************
        srcPin = "OVI_3";
        d_hilimit = 2.75;
        d_lolimit = 2.25;
        target=2.5;
        
        msrPin = "OVI_3";  
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
								cBits = "ECBIT_9";
								dlogString= "Cap_VReg_2V5_A2";
								psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
								TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
								dlogString= "Cap_VReg_2V5_A2 OFF";
								TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}			
					else 
							cout<< "OVI_3 is Not a valid Pin in this tester Configuration."<<endl;



        msrPin = "FX2_5";  
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_9 + ECBIT_10";
							dlogString= "VReg_2V5_E1";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "VReg_2V5_E1 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else 
							cout<< "FX2_5 is Not a valid Pin in this tester Configuration."<<endl;
							
							
							
							

        msrPin = "VI16_3";
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_9 + ECBIT_11";
							dlogString= "VDD2_2V5_F1";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "VDD2_2V5_F1 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else 
							cout<< "VI16_3 is Not a valid Pin in this tester Configuration."<<endl;




        msrPin = "FX2_6";
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_9 + ECBIT_11 + ECBIT_12";
							dlogString= "VDD2_2V5_E2";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "VDD2_2V5_E2 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else 
						cout<< "FX2_6 is Not a valid Pin in this tester Configuration."<<endl;

        //****************************************************
        //****                 OVI_4 as Source            ****
        //****************************************************
        srcPin = "OVI_4";
        d_hilimit = 2.75;
        d_lolimit = 2.25;
        target=2.5;
        
        msrPin = "OVI_4"; 
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
						cBits = "ECBIT_13";
						dlogString= "Cap_VDD3_2V5_G14";
						psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
						TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
						dlogString= "Cap_VDD3_2V5_G14 OFF";
						TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else
							cout<< "OVI_4 is Not a valid Pin in this tester Configuration."<<endl;


        msrPin = "FX2_7";  
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_13 + ECBIT_14";
							dlogString= "VDD3_2V5_G15";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "VDD3_2V5_G15 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else
							cout<< "FX2_7 is Not a valid Pin in this tester Configuration."<<endl;

        msrPin = "VI16_4";
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_13 + ECBIT_15";
							dlogString= "VDD4_2V5_I1H";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "VDD3_2V5_G15 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else
							cout<< "VI16_4 is Not a valid Pin in this tester Configuration."<<endl;


        msrPin = "FX2_8";  //Not sure this is the correct pin
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
						cBits = "ECBIT_13 + ECBIT_15 + ECBIT_16";
						dlogString= "VDD4_2V5_I1H";
						psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
						TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
						dlogString= "VDD4_2V5_I1H OFF";
						TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else
							cout<< "FX2_8 is Not a valid Pin in this tester Configuration."<<endl;

        //****************************************************
        //****                 OVI_5 as Source            ****
        //****************************************************
        srcPin = "OVI_5";
        d_hilimit = 3.5;
        d_lolimit = 3.1;
        target=3.3;
        
        msrPin = "OVI_5";  
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_17";
							dlogString= "Cap_VBAT_LDO5_D11";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "Cap_VBAT_LDO5_D11 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
						else
								cout<< "OVI_5 is Not a valid Pin in this tester Configuration."<<endl;



        //****************************************************
        //****                 OVI_6 as Source            ****
        //****************************************************
        srcPin = "OVI_6";
        d_hilimit = 2.75;
        d_lolimit = 2.25;
        target=2.5;
        
        msrPin = "OVI_6"; 
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_18";
							dlogString= "VDD5_2V5_D10";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "VDD5_2V5_D10 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else
							cout<< "OVI_6 is Not a valid Pin in this tester Configuration."<<endl;



        //****************************************************
        //****                 OVI_7 as Source            ****
        //****************************************************
        srcPin = "OVI_7";
        d_hilimit = 1.4;
        d_lolimit = 1.1;
        target=1.25;
        
        msrPin = "OVI_7";  
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
								cBits = "ECBIT_19";
								dlogString= "LDO_VOUT_H1";
								psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
								TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
								dlogString= "LDO_VOUT_H1 OFF";
								TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else
							cout<< "OVI_7 is Not a valid Pin in this tester Configuration."<<endl;

        msrPin = "FX2_9";
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
        cBits = "ECBIT_19 + ECBIT_20";
        dlogString= "LDO_VOUT_H2";
        psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
        TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
        dlogString= "LDO_VOUT_H2 OFF";
        TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
				  else
							cout<< "FX2_9 is Not a valid Pin in this tester Configuration."<<endl;


        //****************************************************
        //****                 OVI_8 as Source            ****
        //****************************************************
        srcPin = "OVI_8";
        d_hilimit = 1.4;
        d_lolimit = 1.0;
        target=1.25;
        
					if (srcPin.ValidPin())
					{
        msrPin = "OVI_8";
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_21";
							dlogString= "LDO2_VOUT_G1";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "LDO2_VOUT_G1 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
				  else
							cout<< "OVI_8 is Not a valid Pin in this tester Configuration."<<endl;



        msrPin = "FX2_11"; 
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_21 + ECBIT_22 + ECBIT_23";
							dlogString= "LDO2_VOUT_G2";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "LDO2_VOUT_G2 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
				  else
							cout<< "FX2_11 is Not a valid Pin in this tester Configuration."<<endl;
				}
				else
							cout<< "OVI_8 is Not a valid Pin in this tester Configuration."<<endl;

        //****************************************************
        //****                 OVI_9 as Source            ****
        //****************************************************
        srcPin = "HCOVI_9";
        d_hilimit = 1.35;
        d_lolimit = 1.15;
        target=1.25;
        
        msrPin = "HCOVI_9";  
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_132";
							dlogString= "CAP_SUPPLY_SPARE1";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "CAP_SUPPLY_SPARE1 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
				  else
							cout<< "HCOVI_9 is Not a valid Pin in this tester Configuration."<<endl;

//need conditional here for VI16
        msrPin = "VI16_19";  
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
								cBits = "ECBIT_132 + ECBIT_133";
								dlogString= "SUPPLY_SPARE1";
								psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
								TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
								dlogString= "SUPPLY_SPARE1 OFF";
								TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
				  else
							cout<< "VI16_19 is Not a valid Pin in this tester Configuration."<<endl;


        //****************************************************
        //****                 OVI_10 as Source            ****
        //****************************************************
        srcPin = "HCOVI_10";
        d_hilimit = 1.35;
        d_lolimit = 1.15;
        target=1.25;

        msrPin = "HCOVI_10";  
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{		
        cBits = "ECBIT_129";
        dlogString= "CAP_SUPPLY_SPARE2";
        psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
        TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
        dlogString= "CAP_SUPPLY_SPARE2 OFF";
        TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
				  else
							cout<< "HCOVI_10 is Not a valid Pin in this tester Configuration."<<endl;
							
							
        msrPin = "FX2_10";  
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{		
        cBits = "ECBIT_129 + ECBIT_130";
        dlogString= "SUPPLY_SPARE2";
        psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
        TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
        dlogString= "SUPPLY_SPARE2 OFF";
        TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
				  else
							cout<< "FX2_10 is Not a valid Pin in this tester Configuration."<<endl;



        //****************************************************
        //****                 OVI_11 as Source           ****
        //****************************************************
        srcPin = "HCOVI_11";
        d_hilimit = 1.35;
        d_lolimit = 1.15;
        target=1.25;


					if (srcPin.Valid())
					{		

							msrPin = "FX2_12";  
                                                        if (msrPin.ValidPin() && srcPin.ValidPin())
							{				
										cBits = "ECBIT_131 + ECBIT_140";
										dlogString= "CAP_SUPPLY_SPARE3";
										psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
										TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
										dlogString= "CAP_SUPPLY_SPARE3 OFF";
										TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
							}
						  else
									cout<< "FX2_12 is Not a valid Pin in this tester Configuration."<<endl;
					}
				  else
							cout<< "HCOVI_11 is Not a valid Pin in this tester Configuration."<<endl;

        //****************************************************
        //****                 OVI_14 as Source            ****
        //****************************************************
        srcPin = "HCOVI_14";
        d_hilimit = 1.35;
        d_lolimit = 1.15;
        target=1.25;

        msrPin = "HCOVI_14";  
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{				
							cBits = "ECBIT_134";
							dlogString= "CAP_SUPPLY_SPARE4";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "CAP_SUPPLY_SPARE4 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else
							cout<< "HCOVI_14 is Not a valid Pin in this tester Configuration."<<endl;
					
					
        msrPin = "VI16_20";  
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_134 + ECBIT_135";
							dlogString= "SUPPLY_SPARE4";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "SUPPLY_SPARE4 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else
							cout<< "VI16_20 is Not a valid Pin in this tester Configuration."<<endl;





        //****************************************************
        //****                 OVI_15 as Source            ****
        //****************************************************
        srcPin = "HCOVI_15";
        d_hilimit = 1.35;
        d_lolimit = 1.15;
        target=1.25;

        msrPin = "HCOVI_15";  
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{				
							cBits = "ECBIT_136";
							dlogString= "CAP_SUPPLY_SPARE5";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "CAP_SUPPLY_SPARE5 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else
							cout<< "HCOVI_15 is Not a valid Pin in this tester Configuration."<<endl;

        msrPin = "VI16_21"; 
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_136 + ECBIT_137";
							dlogString= "SUPPLY_SPARE5";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "SUPPLY_SPARE5 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else
							cout<< "VI16_21 is Not a valid Pin in this tester Configuration."<<endl;





        //****************************************************
        //****                 OVI_16 as Source            ****
        //****************************************************
        srcPin = "HCOVI_16";
        d_hilimit = 1.35;
        d_lolimit = 1.15;
        target=1.25;

        msrPin = "HCOVI_16";  
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_138";
							dlogString= "CAP_SUPPLY_SPARE6";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "CAP_SUPPLY_SPARE6 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else
							cout<< "HCOVI_16 is Not a valid Pin in this tester Configuration."<<endl;


        msrPin = "VI16_22";  
        if (msrPin.ValidPin() && srcPin.ValidPin())
					{
							cBits = "ECBIT_138 + ECBIT_139";
							dlogString= "SUPPLY_SPARE6";
							psValue = PowerSupply(srcPin,msrPin, cBits, target, settelingTime);
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[0],target, d_lolimit, d_hilimit,"V",dlogString);
							dlogString= "SUPPLY_SPARE6 OFF";
							TestResult |= Kestrel_Dlog(++testID, srcPin ,psValue[1],zero_target, zero_loLimit, zero_hiLimit,"V",dlogString);
					}
					else
							cout<< "VI16_22 is Not a valid Pin in this tester Configuration."<<endl;




}








return TestResult;
}






FloatS1D PowerSupply(PinM srcPin,PinM msrPin,PinML cBits,FloatS &target ,FloatS &settelingTime)
{

   FloatS waitBetweenSamples = 1/sampleRate;
   FloatS currentLimit = 0.01;
   FloatS voltageRange = 5.0;
   FloatM simArray; 

   FloatS scaleValue;
   simArray =0.0;
   simArray = target;

   VI.InitializeMeasure (msrPin);
   VI.SetConfig (msrPin, voltageRange, currentLimit);
   VI.SetMeasureVRange (msrPin, target);
   VI.SetMeasureDelay (msrPin, 10usec);
   VI.ClearMeasurements (msrPin);
   VI.Connect (srcPin, VI_TO_DUT, VI_MODE_LOCAL);
   
   //Change the connect mode depending on wheather it is a VI pin or DigPin
   StringS pinName = msrPin.GetName();
   IntS pos = pinName.Find ("FX2"); 
   if (pos < 0)     
        VI.Connect (msrPin, VI_TO_DUT, VI_MODE_LOCAL);
   else
        VI.Connect (msrPin, VI_TO_DUT, VI_MODE_VM);
   
   
   VI.Force (srcPin, VI_FORCE_V, target, voltageRange, currentLimit);
   VI.Gate (srcPin, VI_GATE_ON);

   KestrelCloseCBits(cBits);
   TIME.Wait (1) ;
    FloatM result = 0.0;
   VI.MeasureVAverage (msrPin, result, simArray);
   psValue[0] = result[SITE_1];
  
  //Calc_Risetime_Result(arrayResult,psValue,settelingTime);
   
   //Set Voltage to 0V
   VI.Force (srcPin, VI_FORCE_V, 0.0, voltageRange, currentLimit);
   TIME.Wait (100.0ms) ;
   VI.MeasureVAverage (msrPin, result, simArray);
   psValue[1] = result[SITE_1];




   KestrelOpenCBits(cBits);;
   VI.Disconnect (msrPin);
   VI.Disconnect (srcPin);
      
   return psValue;

}
 

void Calc_Risetime_Result(FloatM1D arrayResult,FloatS &psValue, FloatS &settelingTime)
 {
        
  UnsignedS averageCount    = 28;  
   UnsignedS startAveragePoint = numSamples - averageCount;

   UnsignedS length = numSamples - startAveragePoint;
   UnsignedS stepStart,stepStop = 0;
   FloatS1D tempArray(100);

   VP.PickSegments(arrayResult[SITE_1],startAveragePoint,length,0,tempArray,0,0,1);
   psValue = MATH.Average(tempArray);

   for (UnsignedS n = (numSamples -1);  n > 0; --n)
      if ((arrayResult[SITE_1][n] < (psValue * 0.1)) && (stepStart == 0))
         stepStart = n;

   for (int n = stepStart;  n < numSamples; ++n)
      if (arrayResult[SITE_1][n] > (psValue * 0.9) && (stepStop == 0) )
         stepStop = n;

   settelingTime = (stepStop - stepStart)/sampleRate;

   return;
 }




//************************************************
//****   Check the 5 PLO lock status pins     ****
//************************************************
TMResultM CheckPLOLock()
{



PinML pinsPLOState = "E_UP_LO1_LOCK + E_UP_LO2_LOCK  + E_DOWN_LO1_LOCK + E_DOWN_LO2_LOCK  + Q_LOCK";

BoolM SimulatedValue;
BoolM status;
UnsignedS hilimit = 0;
UnsignedS lolimit = 0;
UnsignedS target= 0;
StringS dlogString;
TMResultM   TestResult     = TM_PASS;
UnsignedS testID = 20000;
UnsignedS dlogValue;
BoolS1D cBitVal;


   DLOG.Text("Check PLO LOCK");  


   for (int n=0; n< 5; ++n) 
   {

      cBitVal =  KestrelReadCBits(pinsPLOState[n]);
      


    
    
  
    
       if (n<2) 
         dlogString = "EBand Up Converter PLO LOCK";
      else if (n<4) 
           dlogString = "EBand Down Converter PLO LOCK";
      else
         dlogString = "QBand Up Converter PLO LOCK";
         
      if (cBitVal[0] == true) 
         dlogValue = 1;
      else 
         dlogValue = 0;
         
     
     TestResult |= Kestrel_Dlog(++testID,pinsPLOState[n] , dlogValue ,target, lolimit, hilimit,"",dlogString);

  
  
  
  
  }
   return TestResult;

}


//************************************************
//****        Test The Q-Band Module          ****
//************************************************
TMResultM CheckQBandModule()
{



   DLOG.Text("Check Qband Module");  


   TMResultM   TestResult     = TM_PASS;
   UnsignedS testID = 30000;
   FloatS1D freqArray;
   UnsignedS numFreqs;



   PinM QBandSrcPins = "QBandSrc";
   PinM QBandMsrPins = "QBandMeasure";
  
   FloatS srcLevel = -20.0;

   freqArray = GetQBandFrequencyArray();
   numFreqs = freqArray.GetSize();
   FloatM MeasPower, MySimMeasData;
   FloatS2D plotArray(3,numFreqs); //first index 0 = value.  index 1  = lowlimit; index 2  = highlimit
   BoolS plotData = false;

   //TODO
   //Check QBand Source to QBand Measure connection and prompt to connect if no measurement
   //IO.Print(IO.Stdout, "Connect Q-Band Source Module to Q-Band Measure Module and hit <Enter> \n");
   //IO.Scan(IO.Stdin, "%s", userString);


   for (int freqIndex=0;freqIndex < numFreqs; freqIndex++)
   {
   
   
     
      RF.DeleteSetup ("QBandSetup");
      RF.DefineSetup ("QBandSetup", QBandSrcPins, RF_SOURCE_CW);
      RF.DefineSetup ("QBandSetup", QBandMsrPins, RF_MEASURE);
      RF.ResolveSetup("QBandSetup");
      RF.SelectSetup ("QBandSetup");
      
      
      
      FloatS freq = QBandBaseFreq - freqArray[freqIndex];
      RF.SetSource   (QBandSrcPins, srcLevel, freq  );
      RF.SetMeasure  (QBandMsrPins, RF_SCALAR,srcLevel+10.0 ,freq, 1kHz, 1, RF_AVERAGE_POWER);
      RF.Prepare();
      TIME.Wait(0.100);
      RF.StartMeasure (QBandMsrPins);
      RF.ReadPower (QBandMsrPins, MeasPower, MySimMeasData);

      //Dlog and setup plot
       KestrelTaskLimits limits;
       limits = GetTaskLimits(QBandSourceMeasureLimit,srcLevel,freqArray[freqIndex],QBandSrcPins  ,QBandMsrPins);
  
  
  
 //    TestResult |= Kestrel_Dlog(testID, QBandSrcPins ,MeasPower[SITE_1],limits.target, limits.lowLimit, limits.hiLimit,"dBm",limits.dlogString);
  
  TMResultM result  = Kestrel_Dlog(++testID, QBandSrcPins ,MeasPower[SITE_1],limits.target, limits.lowLimit, limits.hiLimit,"dBm",limits.dlogString);;
  
  
  //    plotArray[0][freqIndex] = MeasPower[SITE_1];
  //    plotArray[1][freqIndex] = limits.lowLimit;
  //    plotArray[2][freqIndex] = limits.hiLimit; 
   }

//TODO Put tester in good state




//TODO  Plot Data Here

   //Plot Data
   if (plotData == true)
   {
          DataPlot QBandPlot("QBand  Noise");
          PlotWS workspace;

          QBandPlot.AddToFinder("WS1");
          workspace.AddPlot(QBandPlot); // add plot to workspace
          QBandPlot.SetData("QBand  1 Level", plotArray[0]);
          QBandPlot.SetData("QBand  1 Low Limit", plotArray[1]);
          QBandPlot.SetData("QBand  1 High Limit", plotArray[2]);


   }




 return TestResult;

}


KestrelTaskLimits GetTaskLimits(limitType limitType,FloatS srcLevel,FloatS freq,PinM srcPin,PinM msrPin)
{
FloatS1D freqLimitArray; 
FloatS1D limitArray;
UnsignedS numFreqs;
KestrelTaskLimits testLimits;
FloatS lowFreq; 
FloatS highFreq; 
FloatS lowValue; 
FloatS highValue;
FloatS highLevelBand = 10.0;
FloatS lowLevelBand = 10.0;

   switch (limitType)
   {
      case QBandSourceMeasureLimit: 
      {
          freqLimitArray = QBandSourceMeasureFreqLimitArray;
          limitArray = QBandSourceMeasureLimitArray;
          numFreqs = freqLimitArray.GetSize();
          testLimits.dlogString = "QBand Source and Measure. Src Pin: " + srcPin + ". Msr Pin: " + msrPin + ". Freq: " + freq + ". Level: " +srcLevel + ".";
         break;
      }

      case QBandSourceLimit:    
      {
          freqLimitArray = QBandSourceFreqLimitArray;
          limitArray = QBandSourceLimitArray;
          numFreqs = freqLimitArray.GetSize();
          testLimits.dlogString = "QBand Source. Src Pin: " + srcPin +  ". Freq: " + freq + ". Level: " +srcLevel + ".";
          break;
      }
      case EBandSourceMeasureLimit: 
      {
          freqLimitArray = EBandSourceMeasureFreqLimitArray;
          limitArray = EBandSourceMeasureLimitArray;
          numFreqs = freqLimitArray.GetSize();
          testLimits.dlogString = "EBand Source and Measure. Src Pin: " + srcPin + ". Msr Pin: " + msrPin + ". Freq: " + freq + ". Level: " +srcLevel + ".";
          break;
      }

      case EBandSourceLimit:    
      {
          freqLimitArray = EBandSourceFreqLimitArray;
          limitArray = EBandSourceLimitArray;
          numFreqs = freqLimitArray.GetSize();
          testLimits.dlogString = "EBand Source. Src Pin: " + srcPin +  ". Freq: " + freq + ". Level: " +srcLevel + ".";
          break;
      }


      case EBandNoiseLimit:    
      {
          freqLimitArray = EBandNoiseFreqLimitArray;
          limitArray = EBandNoiseLimitArray;
          numFreqs = freqLimitArray.GetSize();
          testLimits.dlogString = "EBand Noise. Src Pin: " + srcPin +  ". Freq: " + freq + ". Level: " +srcLevel + ".";
          break;
      }
      default: 
      {
         break;
      }
   }

   BoolS1D FindGreaterOrEqualResult(numFreqs);
   FindGreaterOrEqualResult = freqLimitArray.GreaterOrEqual(freq);
   for (int n =0; n < numFreqs; ++n)
   {
      if (FindGreaterOrEqualResult[n] == true)
      {
         highFreq = freqLimitArray[n];
         highValue = limitArray[n];
         break;
      }
   }

    BoolS1D FindlessOrEqualResult(numFreqs);
    FindlessOrEqualResult = freqLimitArray.LessOrEqual(freq);
    
   for (int n =numFreqs-1; n >-1; --n)
   {
      if (FindlessOrEqualResult[n] == true)
      {
         lowFreq = freqLimitArray[n];
         lowValue = limitArray[n];
         break;
      }
   }

   FloatS limitCorrector  = InterpolateLimit(freq, lowFreq, highFreq,lowValue, highValue);
   testLimits.target = srcLevel + limitCorrector;
   testLimits.hiLimit = srcLevel + limitCorrector + highLevelBand;
   testLimits.lowLimit = srcLevel + limitCorrector - lowLevelBand;

  return testLimits;

}




//Interpolate between 2 values
FloatS InterpolateLimit(FloatS val, FloatS x1, FloatS x2,FloatS y1, FloatS y2)
{

   if (y1==y2)          //avoid divide by zero
      return y1;
   FloatS   interpolatedValue = ((y1-y2)/(x1-x2))*(val - x1) + y1;
   return interpolatedValue;
}




















//************************************************
//****        Test The E-Band Module          ****
//************************************************
TMResultM CheckEBandModule()
{

PinM pinEBandSource  = "EBandSrc"; 
PinM pinEBandMeasure  = "EBandMeasure"; 
PinML EBandSrcCtrlPins = "E_UP_RF_1 + E_UP_RF_2 + E_UP_RF_3 + E_UP_RF_4";                             ;
PinML EBandMsrCtrlPins = "E_DOWN_RF_1 + E_DOWN_RF_2 + E_DOWN_RF_3 + E_DOWN_RF_4";
PinML EBandSrcLOCtrlPins = "E_UP_LO1 + E_UP_LO2 + E_UP_LO3 + E_UP_LO4";                             ;
PinML EBandMsrLOCTRLPins = "E_DOWN_LO1 + E_DOWN_LO2 + E_DOWN_LO3 + E_DOWN_LO4";
int maxEBandChannels = 4;
int maxQBandChannels =1;





   DLOG.Text("Check EBand Module");  

   TMResultM   TestResult     = TM_PASS;
   FloatS1D freqArray;
   UnsignedS numFreqs;

   
   
   FloatS levelStart = -30.0;
   FloatS levelStop = -30.0;
   FloatS levelStep = 5.0;
   FloatS msrLevel = 0.0;
   
   
   
   
   
   
   
   
   FloatS hiLimit;
   FloatS loLimit;
   FloatS targetLimit = (hiLimit - loLimit)/2;
   UnsignedS  testID=40000;
                               

   BoolS plotData = false;


   FloatS srcLevel = -100.0;

   freqArray = GetEBandFrequencyArray();
   numFreqs = freqArray.GetSize();
   FloatM MeasPower, MySimMeasData;
   FloatS2D plotArray(4,numFreqs);   //4 connections
   FloatS1D plotFreqArray;

	FloatS2D EBandPlotArray(maxEBandChannels+3,numFreqs); //3 extra plots con tain target, low limit and hifg Limit
   //TODO
   //Check QBand Source to QBand Measure connection and prompt to connect if no or low power measurement
   //StringS userString;
   //IO.Print(IO.Stdout, "Connect Q-Band Source Module to Q-Band Measure Module and hit <Enter> \n");
   //IO.Scan(IO.Stdin, "%s", userString);

   PinML allCbits;



   allCbits = EBandSrcCtrlPins + EBandMsrCtrlPins + EBandSrcLOCtrlPins + EBandMsrLOCTRLPins;
   KestrelOpenCBits(allCbits);


   RF.DeleteSetup ("EBandSetup");
   RF.DefineSetup ("EBandSetup", pinEBandSource, RF_SOURCE_CW);
   RF.DefineSetup ("EBandSetup", pinEBandMeasure, RF_MEASURE);
   RF.ResolveSetup("EBandSetup");
   RF.SelectSetup ("EBandSetup");

	if (plotData == true)
        {
           PlotWS workspaceFreqDomain;
           DataPlot EbandFreqPlot("Frequency Plot")  ;
           EbandFreqPlot.AddToFinder("WS1");
           workspaceFreqDomain.AddPlot(EbandFreqPlot); 
        }

   for (int connection = 0; connection < maxEBandChannels; ++connection)
   {
   
      allCbits = EBandSrcCtrlPins[connection] + EBandSrcLOCtrlPins[connection] + EBandMsrCtrlPins[connection] + EBandMsrLOCTRLPins[connection];
      KestrelCloseCBits(allCbits);
    
      for (int freqIndex=0;freqIndex < numFreqs; ++freqIndex)
      {
      
        for (FloatS srcLevel =levelStart; srcLevel >= levelStop; srcLevel=srcLevel-levelStep)
        {
                 RF.SetSource   (pinEBandSource, srcLevel, EBandBaseFreq -freqArray[freqIndex]) ;
                 RF.SetMeasure  (pinEBandMeasure, RF_SCALAR,msrLevel ,  EBandBaseFreq -freqArray[freqIndex]  , 1kHz,10, RF_AVERAGE_POWER);
                 RF.Prepare();
                 TIME.Wait(0.100);
                 RF.StartMeasure (pinEBandMeasure);
                 RF.ReadPower (pinEBandMeasure, MeasPower, MySimMeasData);

                 FloatM1D freqData,SimData;
     
/*
                 if (connection == 4) //=4 disables it
                 {
                    RF.ReadFrequencyDomain (pinEBandMeasure, RF_LOG_DBM, RF_DATA_CALIBRATED, freqData, SimData);
                    StringS plotTitle = "Eband Frequency " + CONV.FloatToString (freqArray[freqIndex] - EBandMinFreq) + "  " + CONV.FloatToString(srcLevel) + "dB";
                    StringS plotTitlefile = "EbandFreq " + CONV.FloatToString (freqArray[freqIndex] - EBandMinFreq)+ "Hz  " + CONV.FloatToString(srcLevel) + "dB";
                   
                    //EbandFreqPlot.SetData(plotTitle,freqData);
                    GNUPlotSV FreqDomainPlotSV(plotTitle,plotTitlefile);
                    FreqDomainPlotSV.SetTerminal();
                    FreqDomainPlotSV.SetPersist();
                    FreqDomainPlotSV.SetBinaryDataFileMode(false);
                    //FreqDomainPlotSV.SetTitle(PlotTitle + "Hot");
                    //FloatS1D TimeDomainHotSlice = TimeDomainHot.Slice(0, 4095);
                    //FreqDomainPlotSV.PlotdBm(0, freqData[SITE_1], 1.0kHz, plotTitle, "/tmp/" + plotTitlefile, true);
                    FreqDomainPlotSV.PlotYSeries(0, freqData[SITE_1], 1.0kHz);
                    FreqDomainPlotSV.Close();

                }
*/

                 KestrelTaskLimits limits;
                limits= GetTaskLimits(EBandSourceMeasureLimit,srcLevel,freqArray[freqIndex],pinEBandSource  ,pinEBandMeasure);
                 limits.dlogString = "EBand Source and Measure. Src Pin: EBand Source " + CONV.IntToString (connection+1)  + ". Msr Pin: EBand Measure " + CONV.IntToString (connection+1)  + ". Freq: " + CONV.FloatToString(freqArray[freqIndex]  ) + ". Level: " + CONV.FloatToString(srcLevel) + ".";

                 TestResult |= Kestrel_Dlog(++testID, pinEBandSource ,MeasPower[SITE_1],limits.target, limits.lowLimit, limits.hiLimit,"dBm", limits.dlogString );

                 if (srcLevel == levelStart)
                 {
                   EBandPlotArray[connection][freqIndex] = MeasPower[SITE_1];
                   EBandPlotArray[4][freqIndex] =limits.target;
                   EBandPlotArray[5][freqIndex] = limits.lowLimit;
                   EBandPlotArray[6][freqIndex] = limits.hiLimit;
                 
                 
                 
                 }
         
        
        } //Level Loop

      }//Freq Loop

         KestrelOpenCBits(allCbits);
         TIME.Wait(0.0);

   }//connection Loop

//TODO Put tester in good state

	//Plot Data
	if (plotData == true)
	{
            DataPlot EBandPlot("EBand LoopBack Check");
            PlotWS workspace;
            //workspace.Clear();
            workspace.ClearWorkspace();
            EBandPlot.AddToFinder("WS2");
            workspace.AddPlot(EBandPlot); // add plot to workspace

            EBandPlot.SetData("EBand Source 1", EBandPlotArray[0]);
            EBandPlot.SetData("EBand Source 2", EBandPlotArray[1]);
            EBandPlot.SetData("EBand Source 3", EBandPlotArray[2]);
            EBandPlot.SetData("EBand Source 4", EBandPlotArray[3]);
            EBandPlot.SetData("Target", EBandPlotArray[4]);
            EBandPlot.SetData("Low Limit", EBandPlotArray[5]);
            EBandPlot.SetData("High Limit", EBandPlotArray[6]);
  }
 return TestResult;

}



TMResultM CheckEBandNoise(FloatS freqStart, FloatS freqStop, FloatS freqStep, BoolS enablePlot)

{
   TMResultM   TestResult     = TM_PASS;
   int testID= 50000;
   UnsignedS noiseFirstBin = 500;
   UnsignedS noiseLastBin = 1166;
   FloatM1D freqData,SimData;
   FloatS totalNoisePower,noisePower;
   PinM pinEBandSource  = "EBandSrc";  
   PinM pinEBandMeasure  = "EBandMeasure";
   PinML EBandSrcCtrlPins = "E_UP_RF_1 + E_UP_RF_2 + E_UP_RF_3 + E_UP_RF_4";                             ;
   PinML EBandMsrCtrlPins = "E_DOWN_RF_1 + E_DOWN_RF_2 + E_DOWN_RF_3 + E_DOWN_RF_4";
   PinML EBandSrcLOCtrlPins = "E_UP_LO1 + E_UP_LO2 + E_UP_LO3 + E_UP_LO4";                             ;
   PinML EBandMsrLOCTRLPins = "E_DOWN_LO1 + E_DOWN_LO2 + E_DOWN_LO3 + E_DOWN_LO4";
   int maxEBandChannels = 4;
   int maxQBandChannels =1;

   FloatS dutGain = 1;
   UnsignedS numAverages = 16;
   FloatS1D timeDomainData,simTimeDomainData;
  
   UnsignedS numFreqs = floor((freqStop - freqStart)/freqStep) +1;
   FloatS2D EBandNoisePlotArray(maxEBandChannels,numFreqs);
   FloatM2D    noise;


   DLOG.Text("Check EBand Noise");  


   RF.Initialize();
   RF.DefineSetup ("noise_msr", pinEBandSource, RF_SOURCE_NOISE);
   RF.DefineSetup ("noise_msr", pinEBandMeasure, RF_MEASURE);
   RF.ResolveSetup("noise_msr");
   RF.SelectSetup ("noise_msr");


   //Pin Loop 
   for (UnsignedS  sourceIndex = 0; sourceIndex < maxEBandChannels; ++sourceIndex)
   {
      //TODO Prompt user to move Power meter to next EBand Source Output
       PinML  allCbits = EBandSrcCtrlPins[sourceIndex] + EBandMsrCtrlPins[sourceIndex] + EBandSrcLOCtrlPins[sourceIndex] + EBandMsrLOCTRLPins[sourceIndex];     
       KestrelCloseCBits(allCbits);
  
      //Frequency Loop
      int freqIndex =0;
      for (FloatS freq = freqStart; freq <= freqStop; freq = freq+freqStep,freqIndex++)
      {
 
  
  
         RF.SetSource   (pinEBandSource, -120.0, freq -EBandMinFreq);
         RF.SetMeasure  (pinEBandMeasure, RF_SCALAR,-120.0 ,freq - EBandMinFreq, 1kHz, 1, RF_AVERAGE_POWER);
         RF.Prepare();
         TIME.Wait(0.100);
         
         totalNoisePower =0.0;
         for (int x = 0; x < numAverages; ++x)
         {
                RF.StartMeasure (pinEBandMeasure);
                RF.ReadFrequencyDomain (pinEBandMeasure, RF_LOG_DBM, RF_DATA_CALIBRATED, freqData, SimData);

                noisePower =0;
                for (int n = noiseFirstBin; n <= noiseLastBin; ++n)
                {
                        noisePower  = noisePower + freqData[SITE_1][n];
                }        
                totalNoisePower = totalNoisePower + noisePower/(noiseLastBin-noiseFirstBin);
        }
        totalNoisePower = totalNoisePower/numAverages;
        
        KestrelTaskLimits limits = GetTaskLimits(EBandNoiseLimit,0,freq,pinEBandSource  ,pinEBandMeasure);
        limits.dlogString = "EBand Noise. Src Pin: EBand Source " + sourceIndex  + ". Msr Pin: EBand Measure " + sourceIndex  + ". Freq: " + CONV.FloatToString(freq) + ".";
        TestResult |= Kestrel_Dlog(++testID, pinEBandSource , totalNoisePower,limits.target, limits.lowLimit, limits.hiLimit,"", limits.dlogString );

        EBandNoisePlotArray[sourceIndex][freqIndex]= totalNoisePower;

      } //Frequency Loop
      KestrelOpenCBits(allCbits);

   }//Pin Loop


   //Plot Data
   if (enablePlot == true)
   {
          DataPlot EBandNoisePlot("EBand  Noise");
          PlotWS workspace;

          EBandNoisePlot.AddToFinder("WS1");
          workspace.AddPlot(EBandNoisePlot); // add plot to workspace
          EBandNoisePlot.SetData("EBand  1 Noise", EBandNoisePlotArray[0]);
          EBandNoisePlot.SetData("EBand  2 Noise", EBandNoisePlotArray[1]);
          EBandNoisePlot.SetData("EBand  3 Noise", EBandNoisePlotArray[2]);
          EBandNoisePlot.SetData("EBand  4 Noise", EBandNoisePlotArray[3]);

   }
   return TestResult;
}




TMResultM CheckQBandNoise(FloatS freqStart, FloatS freqStop, FloatS freqStep, BoolS enablePlot)

{
   TMResultM   TestResult     = TM_PASS;
   int testID= 60000;


PinM pinQBandSource  = "QBandSrc";   
PinM pinQBandMeasure  = "QBandMeasure"; 
int maxQBandChannels = 4;


   FloatS dutGain = 1;
   UnsignedS numAverages = 1;
   FloatS1D timeDomainData,simTimeDomainData;
  
   UnsignedS noiseFirstBin = 500;
   UnsignedS noiseLastBin = 1166;
  
   UnsignedS numFreqs = floor((freqStop - freqStart)/freqStep) +1;
   FloatS2D QBandNoisePlotArray(maxQBandChannels,numFreqs);
   FloatM2D    noise;
   FloatM1D freqData,SimData;
   FloatS totalNoisePower,noisePower;
   
      DLOG.Text("Check QBand Noise"); 

   RF.Initialize();
   RF.DefineSetup ("noise_msr", pinQBandSource, RF_SOURCE_NOISE);
   RF.DefineSetup ("noise_msr", pinQBandMeasure, RF_MEASURE);
   RF.ResolveSetup("noise_msr");
   RF.SelectSetup ("noise_msr");


   //Pin Loop 
   for (UnsignedS  sourceIndex = 0; sourceIndex < maxQBandChannels; ++sourceIndex)
   {
      //TODO Prompt user to move Power meter to next EBand Source Output

      //TODO IF we add more QBand Channels then we need to control them here
      //KestrelCloseCBits(EBandSrcCtrlPins[sourceIndex]);
      //KestrelCloseCBits(EBandMsrCTRLPins[sourceIndex]);

      //Frequency Loop
      int freqIndex =0;
      for (FloatS freq = freqStart; freq <= freqStop; freq = freq+freqStep,freqIndex++)
      {
          
            
                RF.SetSource   (pinQBandSource, -120.0, freq -QBandMinFreq);
                RF.SetMeasure  (pinQBandMeasure, RF_SCALAR,-120.0 ,freq - QBandMinFreq, 1kHz, 1, RF_AVERAGE_POWER);
                RF.Prepare();
                TIME.Wait(0.100);


                FloatS totalNoisePower =0.0;
                for (int x = 0; x < numAverages; ++x)
                {
                RF.StartMeasure (pinQBandMeasure);
                RF.ReadFrequencyDomain (pinQBandMeasure, RF_LOG_DBM, RF_DATA_CALIBRATED, freqData, SimData);

                noisePower =0;
                for (int n = noiseFirstBin; n <= noiseLastBin; ++n)
                {
                        noisePower  = noisePower + freqData[SITE_1][n];
                }        
                totalNoisePower = totalNoisePower + noisePower/(noiseLastBin-noiseFirstBin);
                }
                totalNoisePower = totalNoisePower/numAverages;
          
                KestrelTaskLimits limits = GetTaskLimits(QBandNoiseLimit,0,freq,pinQBandSource  ,pinQBandMeasure);
                limits.dlogString = "QBand Noise. Src Pin: QBand Source " + sourceIndex  + ". Msr Pin: QBand Measure " + sourceIndex  + ". Freq: " + CONV.FloatToString(freq) + ".";
                TestResult |= Kestrel_Dlog(++testID, pinQBandSource ,totalNoisePower,limits.target, limits.lowLimit, limits.hiLimit,"", limits.dlogString );

                QBandNoisePlotArray[sourceIndex][freqIndex]=totalNoisePower;

      } //Frequency Loop


      //TODO IF we add more QBand Channels then we need to control them here
      // KestrelCloseCBits(EBandSrcCtrlPins[sourceIndex]);
     // KestrelCloseCBits(EBandMsrCTRLPins[sourceIndex]);

   }//Pin Loop


   //Plot Data
   if (enablePlot == true)
   {
          DataPlot QBandNoisePlot("QBand  Noise");
          PlotWS workspace;

          QBandNoisePlot.AddToFinder("WS1");
          workspace.AddPlot(QBandNoisePlot); // add plot to workspace
          QBandNoisePlot.SetData("QBand  1 Noise", QBandNoisePlotArray[0]);
   }
   return TestResult;
}



//Get the frequency list
FloatS1D GetEBandFrequencyArray()
{
   FloatS freqStart = 1e9;
   FloatS freqStop = 6e9;
   FloatS freqStep = 100e6;
   FloatS1D freqArray;
   freqArray.Resize(6000);

   UnsignedS n = 0;
   for (FloatS freqVal = freqStart;freqVal <= freqStop; freqVal += freqStep)
   {
      freqArray[n] =  EBandBaseFreq-freqVal;
      //cout<< "frequency generation " << freqVal << endl;
      ++n;
   }   
   freqArray.Resize(n);

return freqArray;

}

//Get the frequency list
FloatS1D GetQBandFrequencyArray()
{
   FloatS freqStart = 3e9;
   FloatS freqStop = 6e9;
   FloatS freqStep = 100e6;
   FloatS1D freqArray;
   freqArray.Resize(6000);

   UnsignedS n = 0;
   for (FloatS freqVal = freqStart;freqVal <= freqStop; freqVal += freqStep)
   {
      freqArray[n] =  QBandBaseFreq - freqVal;
      //cout<< "frequency generation " << freqVal << endl;
      ++n;
   }   
   freqArray.Resize(n);

return freqArray;

}











/*

void  TestModuleCBits()
{
PinML ECBits_EBand1 = "E_UP_RF_1"; 
PinML ECBits_EBand2 = "E_UP_RF_2"; 
PinML ECBits_EBand3 = "E_UP_RF_3"; 
PinML ECBits_EBand4 = "E_UP_RF_4"; 

cout<< "Setting Cbits mwave1"<<endl;
KestrelCloseCBits(ECBits_EBand1);
BoolS1D bitSet = KestrelReadCBits(ECBits_EBand1);
cout<< "Cbits ECBits_EBand1 Set is "<<bitSet[0] <<endl; 
}

*/

















void  ReadCBits()
{
   BoolM Status = true;
   DLOG.Text("Read CBits");  
   cout<<"CBit220\tCBit221\tCBit222\tCBit223\tCBit224"<<endl;
   PinM statusPin = "OVICBIT5";
   CBIT.ReadBooleanStatus(statusPin, Status, false); cout<<Status<<"\t"<<endl;
}
































void ScratchPadArea ()
{


//test FXPin. Force a voltage and measaure it
PinM srcPin = "FX2_1";
PinM msrPin = "FX2_1";
FloatS target = 2.5;
FloatM arrayResult,simArray;
arrayResult=0.0;
   VI.InitializeMeasure (msrPin);
   VI.SetMeasureVRange (msrPin, target);
   VI.SetMeasureDelay (msrPin, 10usec);
   VI.ClearMeasurements (msrPin);
   VI.Connect (msrPin, VI_TO_DUT, VI_MODE_LOCAL);
   VI.Force (srcPin, VI_FORCE_V, target, target, 0.010);
   VI.MeasureVAverage (msrPin, arrayResult, simArray);

   cout << "FX Pin Read "  <<arrayResult << endl;

//end of test FX Pin











/*

        //initilaise and read power meter
        retVal |= Initalise_N1914();
        FloatS frequency = 10e9;
        FloatS level;
        UnsignedS averages = 10;
        UnsignedS displayDigits = 4;
        ConfigureN1914(frequency,averages,displayDigits);
        //for (int n = 1; n <100; n++)
        {
                returnString = ReadPower_N1914(1);
                cout<<returnString;
        }
        returnString = ReadError_N1914();
        if ( returnString.RFind ( "No error") < 0)
                cout <<"Error String " <<   returnString << endl;   



Initalise_83751A();
read83751AError();

        returnString = read83751AError();
        if ( returnString.RFind ( "No error") < 0)
                cout <<"Error String " <<   returnString << endl;   


frequency = 15e9;
level = 10.5;
setFrequencyAndLevel83571A(frequency,level);




getFrequencyAndLevel83571A(frequency,level);
cout<< "83751A: Frequency= " << frequency<< "\tLevel= "<< level << endl;


        ConfigureN1914(frequency,averages,displayDigits);
        //for (int n = 1; n <100; n++)
        {
                returnString = ReadPower_N1914(1);
                cout<<returnString;
        }


*/


//FloatS1D Real_Imag;





//Open_Calfiles(kestrelcalObj,KestrelCalFileDir);
//kestrelcalObj.SetRIPair   (SITE_1, 0, 1e9, RF_S21, 0.123, -0.456);


//Real_Imag = kestrelcalObj.GetRIPair (SITE_1, 0, 1000000000, RF_S21);
//cout<<"kestrelcalObj " << Real_Imag <<endl;





//LoadCalfile(&kestrelDutcalObj,KestrelDUTCalFileDir);


//kestrelDutcalObj.Load(KestrelDUTCalFileDir);
//Real_Imag = kestrelDutcalObj.GetRIPair (SITE_1, 0, 1000000000.0, RF_S21);
//cout<<"kestrelDutcalObj " << Real_Imag <<endl;





//using new vector API to return a vector of frequencies.
//   vector<FloatS>  frequencyList;
//   vector<FloatS>::iterator freqIterator;
//   frequencyList = kestrelDutcalObj.GetFrequencyList(SITE_1, 0);



     
//   cout<<"cal file number of freqs : " << frequencyList.size()   <<endl ;

//   FloatS frequency = 8.0e9;

 //  freqIterator = find (frequencyList.begin(),frequencyList.end(),frequency);


  // if (freqIterator == frequencyList.end())
   //    cout << "Frequency not Found "<< endl;
 //  else
   //    cout << "Found Frequency at "<< &freqIterator << endl;













/*
cout << endl <<"Map Size " << kestrelDutcalObj.s2pDataMap[1].size() << endl<<endl;

double frequency = 4000000001.0;

s2pMapIter mapIterator = kestrelDutcalObj.s2pDataMap[1].find(frequency);

if (mapIterator == kestrelDutcalObj.s2pDataMap[1].end()) 
{
   cout<<"Frequency Not Found " <<endl;

FloatS realVal1,imagVal1;
FloatS realVal2,imagVal2;
mapIterator=kestrelDutcalObj.s2pDataMap[1].lower_bound(frequency);  
sParameterData dataRow = mapIterator->second;
FloatS retfrequency = mapIterator->first;
if (frequency!= retfrequency) 
{
   mapIterator--;
   retfrequency = mapIterator->first;
   dataRow = mapIterator->second;
}

realVal1 = dataRow[2];
imagVal1 = dataRow[3];
cout<<"frequency below " <<  retfrequency     <<"\tReal "<< realVal1   << "\t Imaginary "<< imagVal1 <<endl;

mapIterator = kestrelDutcalObj.s2pDataMap[1].upper_bound(frequency); 
dataRow = mapIterator->second;
retfrequency = mapIterator->first;
realVal1 = dataRow[2];
imagVal1 = dataRow[3];
cout<<"frequency above " <<  retfrequency     <<"\tReal "<< realVal1   << "\t Imaginary "<< imagVal1 <<endl;




}
else
{
   FloatS realVal,imagVal;
   sParameterData dataRow = mapIterator->second;


realVal = dataRow[2];
imagVal = dataRow[3];

   cout << "Map Data " << realVal << " , " << imagVal  <<  endl;
}
*/









//Read in CSV file
//StringS Filename = "/opt/ltx_nic/calfiles/kestrel/test.csv";


/*
   FloatS1D returnArray = KestrelReadFrequencyFile( CalFreqFileName);

   UnsignedS arraysize = returnArray.GetSize();

   for (UnsignedS n = 0; n < arraysize; ++n) 
   {
      if (returnArray[n]==-1)  continue;

      cout << "Returned Data " << returnArray[n]   <<endl;
   }
*/


}




void CheckCalFileFormat()
{


FloatS1D Real_Imag;
PinML       MyRFPin;
MyRFPin =  "EBandSrc";

RFUserCal   kestrelDutcalObj(MyRFPin,0);
RFUserCal   kestrelModulecalObj(MyRFPin,0);
RFUserCal   kestrelCablecalObj(MyRFPin,0);

                                
StringS KestrelDUTCalFileDir = "/opt/ltx_nic/calfiles/RF77GHZ/DutCalfiles";
StringS KestrelModuleCalFileDir = "/opt/ltx_nic/calfiles/RF77GHZ/ModuleLBCalfiles";
StringS KestrelCableCalFileDir = "/opt/ltx_nic/calfiles/RF77GHZ/CableCalfiles";


        kestrelDutcalObj.Load(KestrelDUTCalFileDir);
        kestrelModulecalObj.Load(KestrelModuleCalFileDir);
        kestrelCablecalObj.Load(KestrelCableCalFileDir);



        Real_Imag = kestrelDutcalObj.GetRIPair (SITE_1, 0, 1000000000.0, RF_S21);
        cout<<"kestrelDutcalObj " << Real_Imag <<endl;

        Real_Imag = kestrelModulecalObj.GetRIPair (SITE_1, 0, 1000000000.0, RF_S21);
        cout<<"kestrelModulecalObj " << Real_Imag <<endl;

        Real_Imag = kestrelCablecalObj.GetRIPair (SITE_1, 0, 1000000000.0, RF_S21);
        cout<<"kestrelCablecalObj " << Real_Imag <<endl;



/*
        //using new vector API to return a vector of frequencies.
        vector<FloatS>  frequencyList;
        vector<FloatS>::iterator freqIterator;
        frequencyList = kestrelDutcalObj.GetFrequencyList(SITE_1, 0);


        cout<<"cal file number of freqs : " << frequencyList.size()   <<endl ;
        FloatS frequency = 8.0e9;

        //freqIterator = find (frequencyList.begin(),frequencyList.end(),frequency);


        if (freqIterator == frequencyList.end())
        cout << "Frequency not Found "<< endl;
        else
        cout << "Found Frequency at "<< &freqIterator << endl;

*/



}
TMResultM User_load ()
{
    UnsignedS   RequestedSitesNum ; 
    TMResultM   fflag;

    






//--------------------------------------------------------

    StringS AdapterBoard = "Kestrel_LX" ;
  //  AdapterBoard =  "DIAG_AUTOGEN_ADAPTERBOARD";
//--------------------------------------------------------
// SPR 138789 about the "RX" TH.



    if (AdapterBoard == "UNKNOWN")
    {
        AdapterBoard = "Kestrel_LX" ; 
      //   AdapterBoard =  "DIAG_AUTOGEN_ADAPTERBOARD";
         
        if(SYS.InventoryUnitPresent("rf16"))
	{
		AdapterBoard = "Kestrel_LX" ;
	}

        if(SYS.InventoryUnitPresent("rf32"))
	{
		AdapterBoard = "Kestrel_MX" ;
	}

        cout                                               << endl ;
        cout << "-----------------------------------"      << endl ;
        cout                                               << endl ;    
        cout << "Can't Set Requested Active Adapter Board" << endl ;
        cout << "Default Adapter Board: " << AdapterBoard  << endl ;
    }

//--------------------------------------------------------
    cout << endl ;
    cout << "Setting up ActiveAdapter: " << AdapterBoard << endl ;
    cout << endl ;    
    TestProg.SetActiveAdapterboard(AdapterBoard) ;

//--------------------------------------------------------
    BoardInfoStruct Info = SYS.ReadDUTBoardInfo (DUT_BOARD_MAIN) ;  //In UXD3 and up
    IO.Print (IO.Stdout, "LBD ID = %d\n", Info.PartNumber) ;  
    if (Info.PartNumber != 1595)
    {
        ERR.ReportError (ERR_GENERIC_OK_DIALOG, "Expecting 1595 but Found: ", Info.PartNumber, NO_SITES, UTL_VOID) ;
        fflag = TM_FAIL ;
        return (fflag) ; 
    }
    else  //Valid Loadboard
    {
        fflag = TM_PASS ; 
        
        
        

        
        
        
           
    }

//---------------------------------------------------------
    // If OnLoad Sublow has problems, the OnReset SubFlow is executed by default
    return (fflag) ; 
}









//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MATH::PowerAverage()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatM NoisePowerAverage(const FloatM1D data,unsigned averages,bool removeSpurs)
{
	// storage for power average
	FloatM power_average = 0.0;





	// spur power limit
	FloatM spur_power_limit;
	UnsignedS numNoiseSamples = 4096;
        FloatS LOOffset = 4.998e6;
        UnsignedS noiseFirstBin = 500;
        UnsignedS noiseLastBin = 1166;
        FloatS noiseSampleRate = 24.576e6;
        FloatS NoiseBandWidth = noiseSampleRate/numNoiseSamples;
        UnsignedS noiseSpurLimit = 256;
        UnsignedS LOOffsetBin = (LOOffset / NoiseBandWidth) - noiseFirstBin;
	FloatM1D fft(numNoiseSamples / 2 + 1);
        // calculate pointer to time domain slice
	unsigned long start = 0;




	// for each average
	for (unsigned long average = 0 ; average < averages ; average++)
	{
		// perform power fft (and slice it)
	//	fft = (RF32_MATH::FFT(true, false, data.Slice(start, start + numNoiseSamples - 1)) / 2.0).Slice(noiseFirstBin, noiseLastBin);


fft = (MATH.MagFFT(data[SITE_1].Slice(start, start + numNoiseSamples - 1)) / 2).Slice(noiseFirstBin, noiseLastBin); 


		// calculate power average (only first time)
		if (average == 0)
			spur_power_limit = UTL_MATH::Average(fft) + 6.0 * UTL_MATH::RMS(fft);

		// remove spurs
		FloatM spur_count = 1;
		fft.SetValue(LOOffsetBin, 0.0);



               bool spurs_exist = true;
               while ((spur_count[SITE_1] < noiseSpurLimit) && spurs_exist)
               {
                       unsigned long max_bin = noiseFirstBin;
                       for (unsigned long bin = 0 ; bin <= (noiseLastBin-noiseFirstBin) ; ++bin)
                               if (fft[SITE_1][bin] > fft[SITE_1][max_bin])
                                       max_bin = bin;
                       if ((fft[SITE_1][max_bin] > spur_power_limit[SITE_1]) && (removeSpurs == true))
                       {
                               ++spur_count[SITE_1];
                               fft[SITE_1][max_bin] = 0.0;
                       }
                       else
                               spurs_exist = false;
               }





                power_average += (UTL_MATH::Sum(fft) / (NoiseBandWidth * ( noiseLastBin-noiseFirstBin - spur_count)));
		// increment pointer to time domain slice
		start += numNoiseSamples;
	}

	// return power average
	return power_average/averages;
}










TMResultM Kestrel_E_Source_Aaren(UnsignedS PortNum, FloatS Freq, FloatS Level)

{
      PinM pinEBandMeasure  = "EBandMeasure";
      PinM pinEBandSource  = "EBandSrc";  
      PinML EBandSrcCtrlPins = "E_UP_RF_1 + E_UP_RF_2 + E_UP_RF_3 + E_UP_RF_4";                             ;
      PinML EBandMsrCtrlPins = "E_DOWN_RF_1 + E_DOWN_RF_2 + E_DOWN_RF_3 + E_DOWN_RF_4";
      PinML EBandSrcLOCtrlPins = "E_UP_LO1 + E_UP_LO2 + E_UP_LO3 + E_UP_LO4";                             ;
      PinML EBandMsrLOCTRLPins = "E_DOWN_LO1 + E_DOWN_LO2 + E_DOWN_LO3 + E_DOWN_LO4";
      int maxEBandChannels = 4;
      int maxQBandChannels =1;



        DLOG.Text("   Port# =" + PortNum.GetText());
        DLOG.Text("   Level =" + Level.GetText());
        DLOG.Text("RF Freq  =" + Freq.GetText());
        FloatS IF_Freq = 82.0e9 - Freq;
        DLOG.Text("IF Freq  =" + IF_Freq.GetText());

        PinML KestrelCBITS_ToClose = EBandSrcCtrlPins[PortNum-1] + EBandSrcLOCtrlPins[PortNum-1];

        DLOG.Text("Closing CBITS: " + KestrelCBITS_ToClose.GetText());
        KestrelCloseCBits(KestrelCBITS_ToClose);
        
        RF.DeleteSetup ("EBandSetup");
        RF.DefineSetup ("EBandSetup", pinEBandSource, RF_SOURCE_CW);
        RF.DefineSetup ("EBandSetup", pinEBandMeasure, RF_MEASURE);
        RF.ResolveSetup("EBandSetup");
        RF.SelectSetup ("EBandSetup");
        
        

        RF.SetSource   (pinEBandSource, Level, IF_Freq);


        TIME.Wait(0.1);
        

        return TM_PASS;
}













