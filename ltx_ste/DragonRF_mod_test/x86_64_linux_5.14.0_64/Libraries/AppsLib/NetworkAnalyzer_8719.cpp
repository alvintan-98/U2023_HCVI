#include <Unison.h>
#include <UnisonBIFs.h>
#include <UnisonDiag.h>


#include "StdAfx.h"
//#include "TestExecApi.h"

// swapped the following two GPIB control techniques
//#include "..\InstrumentToGpib\InstrumentToGpib.h"
//#include "IDrivers/IDrivers/Gpib/GpibIDriver.h"  
//#include "IDrivers/IDrivers/IDriver.h"
#include "NetworkAnalyzer_8719.h"
#include <math.h>
#include <stdlib.h>

#include <vector>
#include <string>
#include <sstream>
#include <iostream>
#include <fstream>
#include <iomanip>


using namespace std;

const bool AEL_DEBUG = true;

const char* s_param_list[] = {"S11;", "S21;", "S12;", "S22;"};

vector <double> Tokenize(const string& str);

s_param_data::s_param_data(int num_ports){
	ports = num_ports;
	coords = "RI";
	units = "";
	freq_units = "Hz";
	freq_points = 0;
	freq_start = 0.0;
	freq_stop =0.0;
	freq_step = 0.0;
}

void s_param_data::write_file(string o_filename)
{
     int freq_counter = 0;
	 int element = 0;

     cout << "Writing File: [" << o_filename << "]" << endl;

     ofstream o_file(o_filename.c_str());

	 o_file << "# HZ S RI R 50.00" << endl ;

     for (freq_counter = 0; freq_counter < s_data.size(); freq_counter ++) {
         for (element = 0; element < s_data[freq_counter].size(); element ++) {
             o_file << setw(20) << scientific << left << setprecision(8) << s_data[freq_counter][element];
         }
         o_file << endl;
     }
     o_file.close();

	 cout << "File Written: [" << o_filename << "]" << endl;
}


STISTATUS s_param_data::get_from_vna(int gpibAddr)
{
		double 	freq_current;

		int freq_counter = 0;
		int param_counter = 0;
		// 201 ASCII points needs ~ 11000
		// 401 ASCII points needs > 20500
		// 801 ASCII points needs > 41000
		// 1601 ASCII points needs > 82000
		// max length for GPIBlisten is 70000
		int max_size_s_data = 69000;
        char buf[256];
        char s_data_string[max_size_s_data];
        STISTATUS status;

/*
         status = GpibTalk(gpibAddr, "OPC?;PRES;");
         if (status != STISTATUS_OK) return status;
         status = GpibListen(gpibAddr, buf, 255);   //uses read to wait
         if (status != STISTATUS_OK) return status;

         // set trace length to xx points
         status = GpibTalk(gpibAddr, "POIN 801");
         if (status != STISTATUS_OK) return status;
*/

		// set smith chart display to get both R & I
        status = GpibTalk(gpibAddr, "SMIC;");
        if (status != STISTATUS_OK) return status;

		// setup to measure first s_parameter
		status = GpibTalk(gpibAddr, "S11");
		if (status != STISTATUS_OK) return status;

		// single sweep mode and wait
        status = GpibTalk(gpibAddr, "OPC?;SING;");
        if (status != STISTATUS_OK) return status;
        status = GpibListen(gpibAddr, buf, 255);   //uses read to wait
        if (status != STISTATUS_OK) return status;

        //  readback number of points
        status = GpibTalk(gpibAddr, "POIN?;");
        if (status != STISTATUS_OK) return status;
        status = GpibListen(gpibAddr, buf, 255);
        if (status != STISTATUS_OK) return status;

		printf("Number of points = %s", buf);
        freq_points = (int)(0.5 + atof(buf));

        //  readback number of start freq
        status = GpibTalk(gpibAddr, "STAR?;");
        if (status != STISTATUS_OK) return status;
        status = GpibListen(gpibAddr, buf, 255);
        if (status != STISTATUS_OK) return status;
        freq_start = atof(buf);

        //  readback number of stop freq
        status = GpibTalk(gpibAddr, "STop?;");
        if (status != STISTATUS_OK) return status;
        status = GpibListen(gpibAddr, buf, 255);
        if (status != STISTATUS_OK) return status;
        freq_stop = atof(buf);

        freq_step = (freq_stop-freq_start)/(freq_points-1);

		if (AEL_DEBUG) {
			printf("Number of points = %9d\n", freq_points);
			printf("Start Freq       = %9.1f MHz\n", freq_start/1.0e6);
			printf("Stop Freq        = %9.1f MHz\n", freq_stop/1.0e6);
			printf("Freq Step        = %9.4f MHz\n", freq_step/1.0e6);
			printf("\n");
		}

		// select form 4 ASCII
		status = GpibTalk(gpibAddr, "FORM4;");
		if (status != STISTATUS_OK) return status;

		int element_count;
		int element;

//		vector <double> tokens;
		vector < vector<double> > tokens;


		for (int current_param = 0; current_param < ports * ports ; current_param ++) {

			//  set current parameter to get
			status = GpibTalk(gpibAddr, s_param_list[current_param]);
			if (status != STISTATUS_OK) return status;

			// set smith chart display to get both R & I
			status = GpibTalk(gpibAddr, "SMIC;");
			if (status != STISTATUS_OK) return status;

			// single sweep mode and wait
			status = GpibTalk(gpibAddr, "OPC?;SING;");
			if (status != STISTATUS_OK) return status;
			status = GpibListen(gpibAddr, buf, 255);   //uses read to wait
			if (status != STISTATUS_OK) return status;

			//  send formatted trace to PC
			status = GpibTalk(gpibAddr, "OUTPFORM;");
			if (status != STISTATUS_OK) return status;
	
			//  Read in data to buf
			status = GpibListen(gpibAddr, s_data_string, max_size_s_data-1);
			if (status != STISTATUS_OK) return status;
	
			if (AEL_DEBUG) {
				printf("\nprinting s1p data\n");
				printf("%s\n", s_data_string);
				printf("DONE Printing s1P data\n");
				printf("for current_param = %d\n\n",current_param);

			}
	
			element_count = 3;

			tokens.push_back(Tokenize(s_data_string));
		}
	
		vector<double> data_line;

		for (freq_counter = 0; freq_counter < freq_points; freq_counter ++) {
			data_line.clear();
			data_line.push_back(freq_start + (freq_counter * freq_step));
			for (int current_param = 0; current_param < ports * ports ; current_param ++) {
				for (element = 0; element < (element_count-1); element ++) {
					data_line.push_back(tokens[current_param][(freq_counter*2)+element]);
				}
			}
			if (AEL_DEBUG){
				for (int i = 0; i < data_line.size(); i++) {
				cout << "  " << data_line[i];
				}
			}
			cout << "\n";
			s_data.push_back(data_line);
		}



	return STISTATUS_OK;

}




//-----------------------------------------------------------------------------
// Spectrum Analyzer Inventory, 
//-----------------------------------------------------------------------------  
STISTATUS Network_analyzer_inventory(int gpibAddr, char* name)
{
    //E4401B Spectrum analyzer must be on the User Gpib Bus (not the System GPIB Bus)
    // The gpib driver must be loaded.
    STISTATUS status = GpibTalk(gpibAddr, "*IDN?");
    if (status != STISTATUS_OK) return status;

    char buf[256];
    status = GpibListen(gpibAddr, buf, 255);
    if (status != STISTATUS_OK) return status;

    printf("Device at address %u is: %s\n", gpibAddr, buf);
 
    status = Reset_network_analyzer(gpibAddr);
    return status;
}

STISTATUS VNA_get_s2p(int gpibAddr)
{
	s_param_data 		port_data(1);
	s_param_data 		s2p_data(2);

	port_data.get_from_vna(gpibAddr);
	port_data.write_file("/u/alonks/temp.s1p");

	s2p_data.get_from_vna(gpibAddr);
	s2p_data.write_file("/u/alonks/temp.s2p");

	return STISTATUS_OK;
}


STISTATUS VNA_write_s1p(int gpibAddr)
{
        int     freq_points;
        double  freq_start;
        double  freq_stop;
        double  freq_step;
		double 	freq_current;

		int freq_counter = 0;
		int param_counter = 0;

		int max_size_s_data = 15000;
        char buf[256];
        char s_data_string[max_size_s_data];
        STISTATUS status;

		s_param_data data(1);


        status = GpibTalk(gpibAddr, "OPC?;PRES;");
        if (status != STISTATUS_OK) return status;
        status = GpibListen(gpibAddr, buf, 255);   //uses read to wait
        if (status != STISTATUS_OK) return status;

        // set trace lenght to 11 points
        status = GpibTalk(gpibAddr, "POIN 201");
        if (status != STISTATUS_OK) return status;
        
        // single sweep mode and wait
        status = GpibTalk(gpibAddr, "OPC?;SING;");
        if (status != STISTATUS_OK) return status;
        status = GpibListen(gpibAddr, buf, 255);   //uses read to wait
        if (status != STISTATUS_OK) return status;

        // select form 4 ASCII
        status = GpibTalk(gpibAddr, "FORM4;");
        if (status != STISTATUS_OK) return status;

        //  send formatted trace to PC
        status = GpibTalk(gpibAddr, "OUTPFORM;");
        if (status != STISTATUS_OK) return status;

        //  Read in data to buf
        status = GpibListen(gpibAddr, s_data_string, max_size_s_data-1);
        if (status != STISTATUS_OK) return status;

        printf("\nprinting s2p data\n");
        printf("%s\n", s_data_string);
        printf("DONE Printing s2P data\n\n");

        //  readback number of points
        status = GpibTalk(gpibAddr, "POIN?;");
        if (status != STISTATUS_OK) return status;
        status = GpibListen(gpibAddr, buf, 255);
        if (status != STISTATUS_OK) return status;
        freq_points = (int)(0.5 + atof(buf));

        //  readback number of start freq
        status = GpibTalk(gpibAddr, "STAR?;");
        if (status != STISTATUS_OK) return status;
        status = GpibListen(gpibAddr, buf, 255);
        if (status != STISTATUS_OK) return status;
        freq_start = atof(buf);

        //  readback number of stop freq
        status = GpibTalk(gpibAddr, "STop?;");
        if (status != STISTATUS_OK) return status;
        status = GpibListen(gpibAddr, buf, 255);
        if (status != STISTATUS_OK) return status;
        freq_stop = atof(buf);

        freq_step = (freq_stop-freq_start)/(freq_points-1);

        printf("Number of points = %9d\n", freq_points);
        printf("Start Freq       = %9.1f MHz\n", freq_start/1.0e6);
        printf("Stop Freq        = %9.1f MHz\n", freq_stop/1.0e6);
        printf("Freq Step        = %9.4f MHz\n", freq_step/1.0e6);
        printf("\n");

		FloatS2D s_data(freq_points,3);
		FloatS1D param_array(freq_points);
		vector<vector<double> > s_data_v;
		vector<double> data_line;

		int element_count;
		int element;

		element_count = 3;

		s_data = 0.0;
		param_array = 0.0;

		vector<double> tokens;

//		Tokenize(s_data_string);
	
		//copy(tokens.begin(), tokens.end(), ostream_iterator<string>(cout, ", "));

        
		for (freq_counter = 0; freq_counter < freq_points; freq_counter ++) {
			data_line.clear();
			data_line.push_back(freq_start + (freq_counter * freq_step));
			for (element = 0; element < (element_count-1); element ++) {
                data_line.push_back(tokens[(freq_counter*2)+element]);
			}
			for (int i = 0; i < data_line.size(); i++) {
				cout << "  " << data_line[i];
			}
			cout << "\n";
			s_data_v.push_back(data_line);
		}

		freq_counter = 0;
/*
         for (RWFloatS2DIter freq_iterator = s_data.Begin(); !freq_iterator.End(); freq_iterator ++) {
             //;
             //element = freq_start + *index * freq_step;
             //printf("index = %9d\n", (int) element );
             (*freq_iterator)[0] = freq_start + freq_counter * freq_step;
             (*freq_iterator)[1] = 1.0;
             (*freq_iterator)[2] = 2.0;

             (*freq_iterator).Print ();

 //          RWFloatS1DIter element = (*freq_iterator).Begin();
 // //
 //          freq_current = freq_start + freq_counter * freq_step;
 //          *element = freq_start + freq_counter * freq_step;
 //          element ++;
 //
 //          param_counter = 0;
 //          for (element; !element.End(); element ++) {
 //              *element = 1.0 ;//param_array(param_counter);
 //              }
             freq_counter ++ ;
         }
         s_data.Print();
*/

		ofstream File("/u/alonks/temp.txt");

		for (freq_counter = 0; freq_counter < s_data_v.size(); freq_counter ++) {
			data_line = s_data_v[freq_counter];
			for (element = 0; element < data_line.size(); element ++) {
                File << setw(20) << scientific << left << setprecision(6) << data_line[element] ;
			}
			File << endl;
		}


		File.close();

        return status;
}

vector <double> Tokenize(const string& str)
	{
		vector <double> tokens;
		string buf; // Have a buffer string
		stringstream ss(str); // Insert the string into a stream
	
//		vector<string> tokens; // Create vector to hold our words
	
		while (ss >> buf)
			tokens.push_back(atof(buf.c_str()));
		return tokens;
	}

//-----------------------------------------------------------------------------
// Gpib set center Frequency with address , 
//-----------------------------------------------------------------------------
STISTATUS Set_network_analyzer_center_freq (int gpibAddr, double CenterFreq)
{
    char buf[256];
    sprintf(buf, ":SENS:FREQ:CENT %16.4f", CenterFreq); //frequency in Hz
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    StiIDriver::WaitmSec(5000);
    return status;
}

//-----------------------------------------------------------------------------
// Gpib set center Frequency with address , 
//-----------------------------------------------------------------------------
STISTATUS Reset_network_analyzer(int gpibAddr)
{
//    STISTATUS status = GpibTalk(gpibAddr, "*RST");
//    return status;

    STISTATUS status;
	char buf[256];

	status = GpibTalk(gpibAddr, "OPC?;PRES;");
	if (status != STISTATUS_OK) return status;
	status = GpibListen(gpibAddr, buf, 255);   //uses read to wait
	if (status != STISTATUS_OK) return status;
	return status;
}

//-----------------------------------------------------------------------------
// Gpib set set Start and Stop Frequency, with address , 
//-----------------------------------------------------------------------------
STISTATUS Set_network_analyzer_freq_range(int gpibAddr, double StartFreq, double StopFreq)
{
    char buf[256];
    sprintf(buf, ":SENS:FREQ:STAR %16.4f", StartFreq);
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":SENS:FREQ:STOP %16.4f", StopFreq);
    status = GpibTalk(gpibAddr, buf);

    return status;
}

//-----------------------------------------------------------------------------
// Gpib set set Frequency Spac, with address , 
//-----------------------------------------------------------------------------
STISTATUS Set_network_analyzer_freq_span(int gpibAddr, double FreqSpan)
{
    char buf[256];
    sprintf(buf, ":SENS:FREQ:SPAN %16.4f", FreqSpan); 
    STISTATUS status = GpibTalk(gpibAddr, buf);

    return status;
}
//-----------------------------------------------------------------------------
// Gpib set set Ref level, with address , 
//-----------------------------------------------------------------------------
STISTATUS Set_network_analyzer_ref_level (int gpibAddr, double RefLevel)
{
    char buf[256];
    sprintf(buf, ":DISP:WIND:TRAC:Y:RLEV %6.3f", RefLevel);
    STISTATUS status = GpibTalk(gpibAddr, buf);

    return status;
}

//-----------------------------------------------------------------------------
// Gpib get Thd and harmonics, with address , 
//-----------------------------------------------------------------------------
STISTATUS Put_network_thd_to(int gpibAddr, double* thd, double* harmonics)
{
    char buf[256];
    sprintf(buf, ";SENS:CONF:HARM ");
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ";SENS:HARM:AVER:STAT OFF "); //set average off
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
      
    sprintf(buf, ":SENE:HARM:SWE:STAT ON "); //10ms sweep for each harmonic
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
        
    sprintf(buf, ":SENS:HARM:NUMB 7 "); //THD up to 5 harmonics
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
           
    sprintf(buf, ":READ:HARM:DIST? "); //issue comand to read THD
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
              
    //get THD in percent
    status = GpibListen(gpibAddr, buf, 255);
    if (status != STISTATUS_OK) return status;

    double thd_percent = atof(buf);
    if (thd_percent != 0.0)
    {
        thd_percent *= 0.01;
        thd[0] = 20.0 * log10(thd_percent);
    }

    sprintf(buf, ":FETC:HARM:AMPL:ALL? "); //issue comand to read all harmonics
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    status = GpibListen(gpibAddr, buf, 255);
    if (status != STISTATUS_OK) return status;

    status = Reset_network_analyzer(gpibAddr);
    if (status != STISTATUS_OK) return status;
	
    //extract fundmental and harmonics from string
    int length = strlen(buf);
    char* array[50];
    char* l;
    array[0] = strtok_r(buf, ",", &l);
    harmonics[0] = atof(array[0]); 

    for (int loop = 1; loop < length; loop++)
    {
        array[loop] = strtok_r(NULL,",", &l);
        if (array[loop] == NULL) break;
        harmonics[loop] = atof(array[loop]); 
    }
    return status;
}

//-----------------------------------------------------------------------------
// Gpib get noise level and max peak, with address , 
//-----------------------------------------------------------------------------
STISTATUS Put_network_noise_to(int gpibAddr, double* noiseLevel, double* maxPeak)
{
    char buf[256];
    sprintf(buf, ":INIT:CONT 0 ");           //set analyzer in single sweep
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":INIT:IMM:*WAI ");         //take a sweep a wait for sweep completion
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":CALC:MARK:MAX ");         //perform a peak search
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":CALC:MARK:Y? ");          //query delta amplitude from analyzer
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    status = GpibListen(gpibAddr, buf, 255);
    if (status != STISTATUS_OK) return status;

    maxPeak[0] = atof(buf); 

//find MIN of amplitude    
    sprintf(buf, ":CALC:MARK:MIN ");         //perform a peak search
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
       
    sprintf(buf, ":CALC:MARK:Y? ");          //query delta amplitude from analyzer
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    status = GpibListen(gpibAddr, buf, 255);
    if (status != STISTATUS_OK) return status;
    double minPeak = atof(buf); 

    sprintf(buf, ":CALC:MARK:MODE DELT ");   //set analyzer to active delta marker
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":CALC:MARK:X 1.25E+6 ");   //set delta marker to 1MHz
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":CALC:MARK:FUNC NOIS ");   //active noise marker function
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":INIT:IMM:*WAI ");         //trigger sweept & wait for completion
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":CALC:MARK:Y? ");          //query delta amplitude from analyzer
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    status = GpibListen(gpibAddr, buf, 255);
    if (status != STISTATUS_OK) return status;
    noiseLevel[0] = atof(buf); 

    status = Reset_network_analyzer(gpibAddr);

    return status; 
}    

//-----------------------------------------------------------------------------
// Gpib get Max level and Frequency, with address , 
//-----------------------------------------------------------------------------
STISTATUS Read_max_level_from_network(int gpibAddr, double* maxLevel, double Freq)
{
    double StartFreq = Freq - Freq/4;
    double StopFreq  = Freq + Freq/4;
    double SpanFreq  = 50e3;
    //Set_spectrum_analyzer_freq_range(gpibAddr, StartFreq, StopFreq);
    //Set_spectrum_analyzer_ref_level(gpibAddr, 20.0);      //20.0dBm
    Set_network_analyzer_center_freq(gpibAddr, Freq);    //set CenterFreq
    Set_network_analyzer_freq_span(gpibAddr, SpanFreq) ;    //set Span 300k
    
    char buf[256];
    sprintf(buf, ":INIT:CONT 0 ");           //set analyzer in single sweep
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    StiIDriver::WaitmSec(800);

    sprintf(buf, ":UNIT:POW DBM ");     //set units to dBm
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":INIT:IMM:*WAI ");     //wait for sweep completion
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
   
    sprintf(buf, ":CALC:MARK:MAX ");     //perform a max search
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
   
    StiIDriver::WaitmSec(30);

    sprintf(buf, ":CALC:MARK:Y? ");          //query delta amplitude from analyzer
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    StiIDriver::WaitmSec(30);

    status = GpibListen(gpibAddr, buf, 255);
    if (status != STISTATUS_OK) return status;

    StiIDriver::WaitmSec(30);

    maxLevel[0] = atof(buf); 

    sprintf(buf, ":INIT:CONT ON ");       //turn back sweep
    status = GpibTalk(gpibAddr, buf);

    return status;
}

