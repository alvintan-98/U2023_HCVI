#include <UnisonDiag.h>
#include <Unison.h>
#include <UnisonBIFs.h>
#include "Rf16IDriver.h"
#include "IDriver.h"
#include "GpibIDriver.h"
#include "RF32.h"
#include "TesterApi.h"
#include "StiUnits.h"

#include <iostream>
#include <iomanip>
//******THIS TEST IS INCORRECT I ACCIDENTALLY COPIED IN THE DSA RANGE TESTS

//This test will source on one port and then vary the output DSA to verify the attenuation

FloatS MuxDsaTest()
{

	float 	result, result1,result2,srcLevel;    
	char 	tStr[200];
	int 	i, k;
	const char* Comment = "";
	double startFreq = 10.0e6;
	static double tempFreq = 0.0;
	double stepFreq = 100.0e6;
	double firstStepFreq = 40.0e6;
	double stopFreq = 6.1e9;  //6.0e9;

	RF16_PORT       srcPort, measPort, termPort, srcPort1, srcPort2;
	RF16_PORT rf16MeasPort[4] = {RF16_PORT3, RF16_PORT5, RF16_PORT7, RF16_PORT9};

	

	int sizeArray = int (((stopFreq-startFreq)/stepFreq)+1);// just checking size

	FloatS1D  gainA(sizeArray,0),gainB(128,0), onedbA(sizeArray,0);
	FloatS1D dsadB(128,0);
	FloatS1D OutDSA(4,-31.75);	 //need a 4 element array to represent the 4 mux outdsa's 
	double  cgFreq[sizeArray];

	UnsignedS BRICK = 4; 
	UnsignedS MUX = 1; 
	//UnsignedS RF32MyMeasPort;
	short RF32MyMeasPort;
	BoolS gain = true;	//false;
	UnsignedS GainSelect;
	int inputPath; 
	float setDsa;


	float dsaIn, DSAOut, dsaOut1,dsaOut2,dsaOut3,dsaOut4, deltaMeas;

	readSRCFrequencies(sizeArray, startFreq, stepFreq, firstStepFreq, cgFreq); //read source frequencies

	RFDIAG.ResetMux (BRICK, MUX);

	srcPort1 = RF16_PORT4;                                              
	srcPort2 = RF16_PORT2;
	srcLevel = -20.0;

	for (inputPath = 1; inputPath <2; inputPath++)	 // RF_MUX_INPUT_A 
	{

		for ( RF32MyMeasPort = 1; RF32MyMeasPort <= 4; RF32MyMeasPort++ ) // loop J1 to J2
		{
			for (GainSelect = 1; GainSelect <2; GainSelect++)
			{

				//for ( i = 0; i < sizeArray; i++ ) // Correct num freqs later
				for ( i = 11; i < 12; i++ )	// ~1.0 GHz 
				{
					if (inputPath == 1)
					{
						Rf16ConnectSource(RF16_SOURCEA, srcPort1);	//connects RF16 Source port 4 to Split Mux Input A
						Rf16SourceA(srcPort1, srcLevel, cgFreq[i]); 
					} else
					{
						Rf16ConnectSource(RF16_SOURCEA, srcPort2);	//connects RF16 Source port 2 to Split Mux Input A
						Rf16SourceA(srcPort2, srcLevel, cgFreq[i]); 
					}

					if (GainSelect == 2)
					{
						RFDIAG.SetMux(BRICK, MUX, RF_MUX_MODE(inputPath), 0, RF32MyMeasPort, 0, TRUE);

					} else

						RFDIAG.SetMux(BRICK, MUX, RF_MUX_MODE(inputPath), 0, RF32MyMeasPort, 0, FALSE);

					//dsaOut2 = 32.0;

					// RFDIAG.SetMuxOutputDSA(BRICK, MUX,(RF32MyMeasPort+1), dsaOut2); 

					Rf16MeasureSetup( rf16MeasPort[RF32MyMeasPort-1],srcLevel+2.0,cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR );                        

					TIME.Wait(100msec);
					result1 = Rf16Measure(rf16MeasPort[RF32MyMeasPort-1]);	 //Connect RF16 meas port 3 to RF32 J1

					result = result1-srcLevel;	//Reference Measure

					for (setDsa =31.75, k = 0 ; setDsa<=0.25, k<128; setDsa-=0.25, k ++)
					{
						if (RF32MyMeasPort == 1)
							OutDSA[0] = setDsa;
						else if (RF32MyMeasPort == 2)
							OutDSA[1] = setDsa;
						else if (RF32MyMeasPort == 3)
							OutDSA[2] = setDsa;
						else if (RF32MyMeasPort == 4)
							OutDSA[3] = setDsa;
						else


							RFDIAG.SetMuxOutputDSA(BRICK, MUX, OutDSA);

						//Rf16MeasureSetup( rf16MeasPort[RF32MyMeasPort-1],(srcLevel+9.0-setDsa),cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR ); 
						TIME.Wait(100msec);
						result2 = Rf16Measure(rf16MeasPort[RF32MyMeasPort-1]); //Measure at J1 

						gainB[k] = result2-srcLevel;
						deltaMeas = (result2-srcLevel)-result;
						dsadB[k] = deltaMeas; 
						sprintf(tStr,"OutputDSA(%d) = %8.3f dB Measured = %8.3f dB  Delta from Ref = %8.3f dB\t ",RF32MyMeasPort,setDsa,gainB[k],deltaMeas);
						//cout<<tStr<< endl;

                       // StiTesterApi::DLog(tNum++,tStr,*Gain,LLIM,HLIM,U_dB, Comment,231,1,SITE1);


					}



				}	 // Frequency Loop

			}	  //Gain Loop

		}  // Port Loop

	}	 // Input loop 

	RFDIAG.ResetMux (BRICK, MUX);
	Rf16SourceA(srcPort1, -100.0, 10.0e6); 
	Rf16SourceA(srcPort2, -100.0, 10.0e6); 
	sprintf(tStr," End of Split/Mux DSA Tests ");
	cout<<tStr<<endl;

	return UTL_VOID;
}
