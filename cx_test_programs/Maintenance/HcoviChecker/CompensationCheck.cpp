/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */


//mcollins SPR150881 01/28/2014
//The HCOVI has a known tendency to oscillate with certain compensation settings
//The compensation gain checks use extensive averaging to remove these oscillations






// =========================================================================
// Force Voltage Measure Voltage Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::


bool Test_Compensation( UINT slot)
{
	// =========================================================================
	// 
	// ========================================================================= 
    char comment[512];
    double measured1, fi,offset;
	double nomlmt  =0.0;
        double lolmt  =0.0;
        double hilmt =0.0;

        int vrange =HCOVI_RANGE_1V;
	int m_time = 20;
	int channel;
	BOOL passFlag = TRUE;


UINT sbaSlot = SbaSlotForCageSlot(slot);
int numSamples = 1000;
double result[numSamples];
int numAverages = 4000;
double samplePeriod = 10e-6;





    tester->DLogTestTitle("hcovi_ck: Compensation");

	hcovi->BoardInit( slot);
	WaitmSec (10);

		/* Compensation Gain setting checks  X1/16, X1/4, X1, X4, Comp9 GAIN = X1 */

		fi = 1.0; //set force current value to full value, will cause "LOOP_ERR_OUT" to go to clamp, ~0.5V

		for ( channel = 1 ; channel <= 8 ; channel++)
                {
			for (int i=1, comp_gain_range = HCOVI_COMP_GAIN1_X0 ; comp_gain_range <= HCOVI_COMP_GAIN1_X4 ; i++, comp_gain_range++)
                        {

				switch (comp_gain_range) 
				{
				case 0:
                                        // Gain X0 */
					nomlmt = 0.00;
					lolmt = nomlmt - 0.01;
					hilmt = nomlmt + 0.01;
					vrange = HCOVI_RANGE_1V;
                                        numAverages = 1000;
                                        samplePeriod = 10e-6;
					break;
				case 1:
                                        /* Gain X1/16 */
					nomlmt = 0.098;
					lolmt = nomlmt * 0.8;
					hilmt = nomlmt * 1.2;
					vrange = HCOVI_RANGE_1V;
                                        numAverages = 1000;
                                        samplePeriod = 10e-6;
					break;
				case 2:
                                        /* Gain X1/4 */
					nomlmt = 0.390;
					lolmt = nomlmt * 0.9;
					hilmt = nomlmt * 1.1;
					vrange = HCOVI_RANGE_1V;
                                        numAverages = 2000;
                                        samplePeriod = 10e-6;
					break;
				case 3:
					/* Gain X1 */
					nomlmt = 1.55;
					lolmt = nomlmt * 0.9;
					hilmt = nomlmt * 1.1;
					vrange = HCOVI_RANGE_8V;
                                        numAverages = 4000;
                                        samplePeriod = 100e-6;
					break;
				case 4:
                                        /* Gain X4 */
					nomlmt = 5.8;
					lolmt = nomlmt * 0.8;
					hilmt = nomlmt * 1.2;
					vrange = HCOVI_RANGE_8V;
                                        numAverages = 4000;
                                        samplePeriod = 100e-6;
					break;
				}

				sprintf(comment,"%s, %s, Gain X1", GetCompGainString((HCOVI_COMP_GAIN1)comp_gain_range), GetCompTimeString(HCOVI_COMP_TIME_INFINITE));
				hcovi->SetCompensation( slot, channel, ((HCOVI_COMP_GAIN1)comp_gain_range), HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_INFINITE, HCOVI_COMP_DCTEST_ON);
				hcovi->SetCurrent( slot, channel, 0.0, 8.0, -8.0, HCOVI_RANGE_1A); // Makes voltage at FVAL = 0.3V
				hcovi->GateOn( slot, channel);  
   				WaitmSec (m_time);	
                                offset = hcovi->MeasureAverageVoltage (slot, channel, (HCOVI_RANGES)vrange, numAverages, samplePeriod);
				hcovi->SetCurrent( slot, channel, fi, 8.0, -8.0, HCOVI_RANGE_1A); // Makes voltage at FVAL = 0.3V
                                WaitmSec (m_time);
                                measured1 = hcovi->MeasureAverageVoltage (slot, channel, (HCOVI_RANGES)vrange, numAverages, samplePeriod);



                                //std::cout<<"Offset: " << offset << "\tMeasured: " << measured1<<endl;
                                measured1 = measured1-offset;



                                passFlag &= tester->DLog((i==1) ? abs(HCOVICHK_AUTONUM) : HCOVICHK_AUTONUM, "Compensation Gain", measured1, lolmt, hilmt, U_V, comment, slot, channel);


/*
//dump the data
int numSamples = 200;
double period = 100e-6;

hcovi->SetMeasure( slot, channel, HCOVI_MODE_VOLTAGE, (HCOVI_RANGES)vrange);
hcovi->MeasureSetup(slot, channel,HCOVI_ASYNC_TRIGGER,numSamples,  period,SYNCBUS_LINE_1,TRUE);
hcovi->SetCurrent( slot, channel, 0.0, 8.0, -8.0, HCOVI_RANGE_1A); // Makes voltage at FVAL = 0.3V
tester->TriggerSyncBus(sbaSlot,SYNCBUS_LINE_1);
hcovi->SetCurrent( slot, channel, fi, 8.0, -8.0, HCOVI_RANGE_1A); // Makes voltage at FVAL = 0.3V
hcovi->GateOn( slot, channel);
WaitmSec (100); 
hcovi->ReadMeasured(slot, &result[0], numSamples);

for (int n = 0; n<numSamples;n++)
{
  std::cout<<result[n]   << std::endl;
}


*/















                                hcovi->GateOff( slot, channel);
   				WaitmSec (m_time);
				hcovi->SetCurrent( slot, channel, 0.0, 8.0, -8.0, HCOVI_RANGE_1A); // Makes voltage at FVAL = 0.3V
				hcovi->SetCompensation( slot, channel, ((HCOVI_COMP_GAIN1)comp_gain_range), HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_INFINITE, HCOVI_COMP_DCTEST_OFF);
			}
                }

		// Compensation Gain setting checks  X1, X2, Comp9 GAIN = X16 

                tester->DLogTestTitle("hcovi_ck: Compensation Gain");
		fi = 1.0; //set force current value to full value, will cause "LOOP_ERR_OUT" to go to clamp, ~0.5V

                numAverages = 4000;
                samplePeriod = 100e-6;
		for ( channel = 1 ; channel <= 8 ; channel++)
                {

                   
                          //1.5
                          nomlmt = 1.55;
                          lolmt = nomlmt * 0.8;
                          hilmt = nomlmt * 1.2;
                          vrange = HCOVI_RANGE_8V;
                          sprintf(comment,"%s, %s, Gain X1.5", GetCompGainString((HCOVI_COMP_GAIN1)HCOVI_COMP_GAIN1_X1), GetCompTimeString(HCOVI_COMP_TIME_INFINITE));
                          hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X1, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_INFINITE, HCOVI_COMP_DCTEST_ON);
                          hcovi->SetCurrent( slot, channel, 0.0, 8.0, -8.0, HCOVI_RANGE_1A); // Makes voltage at FVAL = 0.3V
                          hcovi->GateOn( slot, channel);  
                          WaitmSec (m_time);	
                          offset = hcovi->MeasureAverageVoltage (slot, channel, (HCOVI_RANGES)vrange, numAverages, samplePeriod);
                          hcovi->SetCurrent( slot, channel, fi, 8.0, -8.0, HCOVI_RANGE_1A); // Makes voltage at FVAL = 0.3V
                          WaitmSec (m_time);
                          measured1 = hcovi->MeasureAverageVoltage (slot, channel, (HCOVI_RANGES)vrange, numAverages, samplePeriod);
                          measured1 = measured1-offset;
                          passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM), "Compensation Gain", measured1, lolmt, hilmt, U_V, comment, slot, channel);
                          hcovi->GateOff( slot, channel);
                          WaitmSec (m_time);	

                          //5
                          nomlmt = 5.0;
                          lolmt = nomlmt * 0.8;
                          hilmt = nomlmt * 1.2;
                          vrange = HCOVI_RANGE_8V;
                          sprintf(comment,"%s, %s, Gain X5", GetCompGainString((HCOVI_COMP_GAIN1)HCOVI_COMP_GAIN1_X1), GetCompTimeString(HCOVI_COMP_TIME_INFINITE));
                          hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X1, HCOVI_COMP_GAIN2_X5, HCOVI_COMP_TIME_INFINITE, HCOVI_COMP_DCTEST_ON);

                          hcovi->SetCurrent( slot, channel, 0.0, 8.0, -8.0, HCOVI_RANGE_1A); // Makes voltage at FVAL = 0.3V
                          hcovi->GateOn( slot, channel);  
                          WaitmSec (m_time);	
                          offset = hcovi->MeasureAverageVoltage (slot, channel, (HCOVI_RANGES)vrange, numAverages, samplePeriod);
                          hcovi->SetCurrent( slot, channel, fi, 8.0, -8.0, HCOVI_RANGE_1A); // Makes voltage at FVAL = 0.3V
                          WaitmSec (m_time);
                          measured1 = hcovi->MeasureAverageVoltage (slot, channel, (HCOVI_RANGES)vrange, numAverages, samplePeriod);
                          measured1 = measured1-offset;
                          passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Compensation Gain", measured1, lolmt, hilmt, U_V, comment, slot, channel);

                          hcovi->GateOff( slot, channel);
                          WaitmSec (m_time);	
                          hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X1, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_INFINITE, HCOVI_COMP_DCTEST_OFF);
                          hcovi->SetCurrent( slot, channel, 0.0, 8.0, -8.0, HCOVI_RANGE_1A); // Makes voltage at FVAL = 0.3V
                          WaitmSec (m_time);	

                }


		/* Compensation Time setting checks */

                tester->DLogTestTitle("hcovi_ck: Compensation Time");

                //fi = 0.1; //set force current value
                double period = 10e-6;
                HCOVI_COMP_DCTEST dcTest = HCOVI_COMP_DCTEST_OFF;


               double resultArray[8][5][numSamples];
               int timeDelay = 1;

		fi = 0.050; //set force current value

		for ( channel = 1 ; channel <= 8 ; channel++)
                {
			for (int i=1, comp_time_range = HCOVI_COMP_TIME_5000US ; comp_time_range < HCOVI_COMP_TIME_INFINITE; i++, comp_time_range++)
                        {


				switch (comp_time_range) 
				{
				case 0:
                                        /* Compensation Time 9.4mS */
                                        period = 100e-6;
					nomlmt = 410.0 * period;
					lolmt = 300.0 * period;
					hilmt = 550.0 * period;
				//	vrange = HCOVI_RANGE_1V;

					vrange = HCOVI_RANGE_8V;
                                        dcTest = HCOVI_COMP_DCTEST_OFF;
                                        timeDelay = 10;
					break;
				case 1:
                                        /* Compensation Time 940uS */
                                       period = 10e-6;
                                       nomlmt = 410.0 * period;
                                       lolmt = 300.0 * period;
                                       hilmt = 560.0 * period;
                                       vrange = HCOVI_RANGE_8V;
                                       dcTest = HCOVI_COMP_DCTEST_OFF;
                                       timeDelay = 1;
					break;
				case 2:
					/* Compensation Time 98uS */
                                        period = 5.04e-6;
					nomlmt = 85.0* period;
					lolmt = 60.0* period;
					hilmt = 120.0* period;
					vrange = HCOVI_RANGE_8V;
                                        dcTest = HCOVI_COMP_DCTEST_OFF;
                                        timeDelay = 1;
					break;
				case 3:
                                        /* Compensation Time 14uS */
                                        period = 5.04e-6;
                                        nomlmt = 18.0 * period;
					lolmt = 13.0* period;
					hilmt = 24.0* period;
					vrange = HCOVI_RANGE_8V;
                                        dcTest = HCOVI_COMP_DCTEST_OFF;
                                        timeDelay = 1;
					break;
				case 4: //not used
                                        /* Compensation Time Infinity */
                                        period = 5.04e-6;
                                        nomlmt = 1* period;
					lolmt = 1* period;
					hilmt = 1 * period;
					vrange = HCOVI_RANGE_8V;
                                        dcTest = HCOVI_COMP_DCTEST_OFF;
                                        timeDelay = 1;
					break;
				}

				sprintf(comment,"%s, %s, Gain X1", GetCompGainString(HCOVI_COMP_GAIN1_X0), GetCompTimeString((HCOVI_COMP_TIME)comp_time_range));
				hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, (HCOVI_COMP_TIME)comp_time_range, dcTest);

                                hcovi->SetMeasure( slot, channel, HCOVI_MODE_VOLTAGE, HCOVI_RANGE_8V);
                                hcovi->MeasureSetup(slot, channel,HCOVI_ASYNC_TRIGGER,numSamples,  period,SYNCBUS_LINE_1,TRUE);
                                hcovi->SetCurrent( slot, channel, 0.0, 8.0, -8.0, HCOVI_RANGE_1A); // Makes voltage at FVAL = 0.3V
                                 
                                tester->TriggerSyncBus(sbaSlot,SYNCBUS_LINE_1);
                                hcovi->SetCurrent( slot, channel, fi, 8.0, -8.0, HCOVI_RANGE_1A); // Makes voltage at FVAL = 0.3V

                                WaitmSec (timeDelay);

                                hcovi->GateOn( slot, channel);

                                WaitmSec (100); 

                                hcovi->ReadMeasured(slot, &result[0], numSamples);

                                for (int n = 0; n<numSamples;n++)
                                {
                                   //calculate 10 Point Moving average 
                                   if (n > 8) 
                                   {
                                      resultArray[channel-1][comp_time_range][n] = (result[n-9] + result[n-8] + result[n-7] + result[n-6] +result[n-5] + result[n-4] + result[n-3] +result[n-2] + result[n-1] + result[n])/10;
                                   }
                                   else 
                                      resultArray[channel-1][comp_time_range][n] = result[n];
                                }

                                double  startValue = 0.0;
                                double  endValue = 0.0;
                                int startIndex=0;
                                int endIndex=0;

                                for (int n = 0; n<50; n++)
                                {
                                   startValue += resultArray[channel-1][comp_time_range][n];
                                }
                                startValue = startValue/50;


                                for (int n = numSamples -50; n<numSamples; n++)
                                {
                                   endValue += resultArray[channel-1][comp_time_range][n];
                                }
                                endValue = endValue/50;

                              //  std::cout << "Start Value = " << startValue << "\tEnd Value = " << endValue <<std::endl;

                                //find 10% point
                                for (int n = 0; n<numSamples;n++)
                                {
                                   if ((0.1 * endValue) < resultArray[channel-1][comp_time_range][n])
                                   {
                                     // std::cout <<"10% Value " << 0.1 * endValue    << "\tArray Value " << resultArray[channel-1][comp_time_range][n] <<std::endl;
                                      startIndex = n;
                                      break;
                                   }
                                }

                                //find the 90% point
                                for (int n = 0; n<numSamples;n++)
                                {
                                   if ((0.9* endValue) < resultArray[channel-1][comp_time_range][n])
                                   {
                                     // std::cout << "found end Value at " << n <<std::endl;
                                      endIndex = n;
                                      break;
                                   }
                                }


                                double risetime = (endIndex - startIndex) * period;
                                //std::cout << "Start Index = " << startIndex << "\tEnd Index = " << endIndex << "\t riseTime = " << endIndex - startIndex <<std::endl;

                                passFlag &= tester->DLog((i==1) ? abs(HCOVICHK_AUTONUM) : HCOVICHK_AUTONUM, "Compensation Time", risetime, lolmt, hilmt, U_s, comment, slot, channel);
				hcovi->GateOff( slot, channel);
   				WaitmSec (m_time);
				hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, (HCOVI_COMP_TIME)comp_time_range, HCOVI_COMP_DCTEST_OFF);
			}
                }












/*

          std::cout<< std::endl;
          for ( int compensation = 0 ; compensation <= 5 ; compensation++)
          {
             std::cout<<std::endl << "Compensation: "  << GetCompTimeString((HCOVI_COMP_TIME)compensation) <<std::endl;
             for (int n =0;n<numSamples;n++)
             {
                for ( int chan = 1 ; chan <= 8 ; chan++)
                {
                   std::cout<< resultArray[chan-1][compensation][n] <<",";
                }
                std::cout<< std::endl;
             }
             std::cout<< std::endl;
          }


*/



	hcovi->BoardInit( slot);

	g_passFlag &= passFlag;
	return passFlag;
}
