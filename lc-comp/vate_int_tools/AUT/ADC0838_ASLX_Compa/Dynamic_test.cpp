//==============================================================================
// Dynamic_test.cpp (User function)
// 
//    void Dynamic_test_user_init(test_function& func)
//    void Dynamic_test(test_function& func)
//
//==============================================================================

// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "asl.h"
#include "Dynamic_test.h"
//#include "\asl_nt\system\include\fft.h"
#include "C:\visualATE\Asl_71\System\Include\fft.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Dynamic_test_user_init(test_function& func)
{
	Dynamic_test_params *ours;
    ours = (Dynamic_test_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Dynamic_test(test_function& func)
{
    // The two lines below must be the first two in the function.
    Dynamic_test_params *ours;
    ours = (Dynamic_test_params *)func.params;

	float tt_result=0;
	CMicroTimer stopWatch;
	DWORD msElapsed = 0;
	stopWatch.Start();
	
	short test_codes[1] = {0};

// Definitions & Variables
	#define NUMPNTS 1024
	#define S_RATE 17857.0  // 56uS conversion time
	#define TONE_FREQ 470.8388672
	#define CLOCK 250000

	float dut_lsb = 5.0/256;

	long i,j,n;
	double val,integer,dataout;
	float SNR = 0.0, THD=0.0, PEAK=0.0,
		  bin,P;

//set aside memory for dut conversions (one location per conversion)
	float data[1024],temp_real;
	unsigned int temp;
//this was added for fft results
	float result[513],time;


	FILE *fp1,*fp2;	// file pointers for x-y plot

// open the file and set up headers
//	if((fp1=fopen("c:\\asl_nt\\users\\lists\\Adc0838\\Datalog\\digitize.txt","w"))==NULL)
//	if((fp1=fopen("C:\\visualATE_63\\Users\\Lists\\ADC0838\\DataLog\\digitize.txt","w"))==NULL)
	if((fp1=fopen("C:\\visualATE\\Asl_71\\Users\\Lists\\ADC0838\\DataLog\\digitize.txt","w"))==NULL)
	{
	 printf("Can't open plots.txt\n");
	 }
	fputs("FIFO OUTPUT\n",fp1);
	fputs("TIME (mS)\t",fp1);      // tab delimiter (\t) required
	fputs("VOUT \n",fp1); // for plots

//	if((fp2=fopen("c:\\Asl_nt\\users\\lists\\ADC0838\\Datalog\\fft.txt","w"))==NULL)
	if((fp2=fopen("C:\\visualATE\\Asl_71\\Users\\Lists\\ADC0838\\DataLog\\fft.txt","w"))==NULL)

	{
	 printf("Can't open file\n");
	 }
	fputs("FFT of DUT OUTPUT\n",fp2);
	fputs("Freq (Hz)\t",fp2);      // tab delimiter (\t) required
	fputs("Vout (dB)\n",fp2); // for plots

// system init
	system_init();

	n = 32000;       // a default value that is plenty for all cases
	for (j=0;j<n;j++)
	{
		val=2047.5*(1.0+sin(2.0*3.141592654*j*(TONE_FREQ/CLOCK))); 
		if(modf(val,&integer)>0.499999999)
			integer +=1;
		modf(val,&integer);
		dataout=integer*16;  //shift data to upper 12 bits of 16 RAM bits
		if (j==14336) //27 complete cycles of 470.839hz @ 250khz clock, 18k conversion rate
		{
			dataout+=1;      //set the loop back bit in RAM
		}
		acs_5->load_data(j,dataout); //send data to ram
	}

	acs_5->set_path (ACS_NO_FILTER, ACS_10_VOLT_RANGE);
	acs_5->close_relay(D_SIG_OUT);
	acs_5->close_relay(D_CLK);


	acs_5->set_path(ACS_NO_FILTER, ACS_10_VOLT_RANGE);

	acs_5->set_level(2.50, 2.50, ACS_PEAK_LEVEL);
//	acs_5->set_level(2.45, 2.45, ACS_PEAK_LEVEL);

	acs_5->start(ACS_EXT_CLK);



// set up ddd
	ddd_7->ddd_set_clock_freq(500e3);
	ddd_7->ddd_set_hi_level(ours->logic_high);
	ddd_7->ddd_set_lo_level(ours->logic_low);
	ddd_7->ddd_set_voltage_ref(2.0);
	ddd_7->ddd_set_no_delay();
	

// power up
	dvi_9->set_voltage(DVI_CHANNEL_0, ours->vcc);
	dvi_11->set_voltage(DVI_CHANNEL_0, ours->v_plus);
	dvi_11->set_voltage(DVI_CHANNEL_1, ours->vcc);  // supply parallel conv
	dvi_13->set_voltage(DVI_CHANNEL_0, ours->vref);
	delay(2);
// setup dcc logic in & outs
	dcc_12->close_switch(MODE_DUAL);
	dcc_12->close_switch(SW_REF_CON_A);
	dcc_12->close_switch(SW_REF_CON_B);
	dcc_12->open_switch(DRIVES_0_7_OFF); // turn off drives 0_7
	dcc_12->close_switch(CON_IN_DATA);  // connects D0-7 to mag comps
	dcc_12->set_ref_a(ours->logic_high);	  	// input voltage level
	dcc_12->set_ref_b(ours->logic_low);  		// input lo voltage level
	dcc_12->drive(0x0800);

	convert_sgl(0);	// set up ddd and start pattern 

//setup dcc

				   // ch0      ch1      ch2      ch3      ch4
	short high_mux[] = {MUX_7_2, MUX_7_1, MUX_6_4, MUX_6_3, MUX_6_2,
							// ch5      ch6      ch7
							   MUX_6_1, MUX_5_4, MUX_5_3};


	for(i = 0; i < 8; i++)	mux_14->open_relay(high_mux[i]); //open all relays

	
	mux_14->close_relay(MUX_4_4);	// connect acs to chan 0
	mux_14->close_relay(MUX_4_3);
	

//collect waveform data into fifo
	dcc_12->reset_fifo();
	dcc_12->reset_fifo();	// always reset twice
	delay(100);
	ddd_7->ddd_stop_pattern();//stop waveform

	time = (float)-(1/S_RATE)*1000;
	

//put fifo data into array
	for (i=0;i<1034;i++) //1024 + 10, throw away first 20 as precaution
	{
		temp = 0x0FF & (dcc_12->read_fifo());//FF = 8 bit adc
		temp_real = temp*dut_lsb; // scale to dut lsb's
		time+= (float)(1/S_RATE)*1000;

		if(i > 9) //0-9 are discarded
		{
			data[i-10] = temp_real; //real data placed in 0-1023
			fprintf(fp1,"%-3.5lf\t",time);
			fprintf(fp1,"%-3.5lf\n",temp_real);

		}
	}


//This is the new fft routine - NT way
	Fft FFT(S_RATE,NUMPNTS,data);
	FFT.PerformFFT();
	FFT.ExtractFFT(result);
	THD = FFT.Thd();  // THD calculation broken in visual ate 4.31.04 or earlier    
	SNR = -FFT.Snr();

   float maxpt;
   short peakbin;

// find max value in fft result
	maxpt=0.0;
	peakbin=0;
	for(i=0;i<NUMPNTS/2;i++){
		if(i>0 && result[i]>maxpt)
			maxpt=result[i];
		}


 for(i=1;i<=NUMPNTS/2;i++)
   {
	if(result[i]==maxpt)	 
	   break;	 
   }
	peakbin=i;

	P=result[peakbin];// fundamental

//calculate total harmonic dist of first 5 harmonics
/*
	Ti=0;
	sum=0;
	for (i=2;i<=7;i++)
	{	  

	   Ti=result[peakbin*i];
	   sum+=Ti;		  
	}
	sum=sum;
    THD=20*log10(sum/P);// thd = 20*log(sum of harmonics/fundamental)
*/


	bin = S_RATE/NUMPNTS;
	float ts=0.0-bin;
	float dat;

	for(i=0;i<NUMPNTS/2;i++)
		{
		ts+=bin;
		dat = 20*log10(result[i]/maxpt); // normalize to max
		fprintf(fp2,"%3.5lf\t",ts);
		fprintf(fp2,"%-3.5lf\n",dat);
		}


	fclose(fp1);

	fclose(fp2);


// power down
	dcc_12->set_servo_ref(0);
	ddd_7->ddd_disconnect_drivers();
	mux_14->open_relay(MUX_7_3); 	//dvi9 sense
	delay(2);
	power_down();
// datalog
	func.dlog->power = POWER_UNIT;
	func.dlog->set_test_no(1);
	func.dlog->test_val(SNR);
	if(func.dlog->tests[0].passed_fail == FAILED_TEST)
		func.dlog->set_bin(ours->fail_bin);
	if(func.dlog->tests[0].display_results)     // check for datalog on
		func.dlog->display_results();

	func.dlog->set_test_no(2);
	func.dlog->test_val(THD);
	if(func.dlog->tests[1].passed_fail == FAILED_TEST)
		func.dlog->set_bin(ours->fail_bin);
	if(func.dlog->tests[1].display_results)     // check for datalog on
		func.dlog->display_results();

	msElapsed = stopWatch.GetElapsedTime();
	tt_result= msElapsed*1e-3;

	func.dlog->power = POWER_UNIT;
	func.dlog->set_test_no(3);
	func.dlog->test_val(tt_result);
	if(func.dlog->tests[2].passed_fail == FAILED_TEST)
		func.dlog->set_bin(ours->fail_bin);
	if(func.dlog->tests[2].display_results)     // check for datalog on
		func.dlog->display_results();

}
