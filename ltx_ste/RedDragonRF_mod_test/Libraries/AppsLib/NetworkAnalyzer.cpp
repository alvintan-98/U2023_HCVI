//#include <Unison.h>
//#include <UnisonBIFs.h>
#include <UnisonDiag.h>


#include "StdAfx.h"
//#include "TestExecApi.h"

// swapped the following two GPIB control techniques
//#include "..\InstrumentToGpib\InstrumentToGpib.h"
// 

#include "GpibIDriver.h"  
#include "IDriver.h"
#include "NetworkAnalyzer.h"

#include "DiagCommonSupport.h"

#include <math.h>
#include <stdlib.h>

#include <vector>
#include <string>
#include <sstream>
#include <iostream>
#include <fstream>
#include <iomanip>
//#include "Common_Utils.h"

using namespace std;

const bool AEL_DEBUGB = true;
const bool AEL_DEBUGA = true;


//const char* s_param_list[] = {"S11;", "S21;", "S12;", "S22;"};

vector <double> Tokenize_old(const string& str);
vector <double> Tokenize(const string& str,
                      const string& delimiters);

string convertInt(int number);

s_param_data::s_param_data(int num_ports){
	ports = num_ports;
	coords = "RI";
	units = "";
	freq_units = "Hz";
	freq_points = 0;
	freq_start = 0.0;
	freq_stop =0.0;
	freq_step = 0.0;

	comment = "";

	int in_port = 1;
	int out_port = 1;
	string param_string = "";

	s_param_list.clear();

	// In s_param_data class, s-parameters are always stored in order described in
	// touchstone format specificiation.  The order is different for s2p vs. sXp
	// when X > 2.

	if (ports > 2) {
	  for (out_port = 1; out_port < ports+1; out_port++){
		for (in_port = 1; in_port < ports+1; in_port++){
		  s_param_list.push_back(string("S")+convertInt(out_port)+convertInt(in_port));
		}
	  }
	}
	else {   
	  for (in_port = 1; in_port < ports+1; in_port++){
		for (out_port = 1; out_port < ports+1; out_port++){
		  s_param_list.push_back(string("S")+convertInt(out_port)+convertInt(in_port));
		}
	  }
	}
}



void s_param_data::write_file(string o_filename)
{
     int freq_counter = 0;
	 int element = 0;

     cout << "Writing File: " << o_filename << endl ;

     ofstream o_file(o_filename.c_str());

	 o_file << comment << "!" << endl;

	 o_file << "# HZ S RI R 50.00" << endl ;

	 if (ports < 3) {
		 for (freq_counter = 0; freq_counter < s_data.size(); freq_counter ++) {
			 for (element = 0; element < s_data[freq_counter].size(); element ++) {
				 o_file << setw(20) << scientific << left << setprecision(8) << s_data[freq_counter][element];
			 }
			 o_file << endl;
		 }
	 }
	 else {
		 for (freq_counter = 0; freq_counter < s_data.size(); freq_counter ++) {
			for (element = 0; element < s_data[freq_counter].size(); element ++) {
				 o_file << setw(20) << scientific << left << setprecision(8) << s_data[freq_counter][element];
				 if ((element % (ports*2) == 0 ) & (element > ports)) {
					 // when data is written out a new line + indent is needed 
					 // when the output port increments
					 o_file << endl << "        ";
				 }
			}
			o_file << endl;
		 }
	 }
     o_file.close();

	 cout << "File Written: " << o_filename << endl << endl;
}


STISTATUS s_param_data::get_from_vna(int gpibAddr, bool direct_to_file, StringS o_pathname, string o_filename )
{
		double 	freq_current;

		int freq_counter = 0;
		int param_counter = 0;
		// 201 ASCII points needs ~ 11000
		// 401 ASCII points needs > 20500
		// 801 ASCII points needs > 41000
		// 1601 ASCII points needs > 82000
		// max length for GPIBlisten is 69999
		int max_size_s_data = 69000;
        char buf[256];
        char s_data_string[max_size_s_data];

		string data_string;

        STISTATUS status;

		int element_count;
		int element;

		vector < vector<double> > tokens;
		vector<string>::iterator param_iterator;

		stringstream gpib_command;

		if(AEL_DEBUGA){
			cout << "S-Parameters to be measured:" << endl;
			param_iterator = s_param_list.begin();
			while( param_iterator != s_param_list.end() ) {
			  cout << *param_iterator << ", " ;
			  ++param_iterator;
			}
			cout << endl;
		}

		// Preset Analyzer - this turns off correction
//		status = GpibTalk(gpibAddr, "SYST:FPR;");
//		if (status != STISTATUS_OK) return status;

		init_vna(gpibAddr, direct_to_file, o_pathname);

		s_data.clear();
		tokens.clear();

//		o_filename = "temp.s4p";
//		o_pathname  = "c:\ael_temp";
	
		if (direct_to_file) {
				// Select Measurement
				gpib_command.str("");
				gpib_command << "MMEM:STOR '" << o_filename << "';*OPC?;";
				if (AEL_DEBUGB) {
					cout << "Sending to Analyzer: " << gpib_command.str() << endl;
				}
				status = GpibTalk(gpibAddr, gpib_command.str().c_str());
				if (status != STISTATUS_OK) return status;

				status = GpibListen(gpibAddr, buf, 255);   //uses read to wait
				if (status != STISTATUS_OK) return status;
				}

		else {
			for (int current_param = 0; current_param < ports * ports ; current_param ++) {
	
				// Select Measurement
				gpib_command.str("");
				gpib_command << "CALC1:PAR:SEL 'MyMeas" << s_param_list[current_param] << "';";
				if (AEL_DEBUGB) {
					cout << "Sending to Analyzer: " << gpib_command.str() << endl;
				}
				status = GpibTalk(gpibAddr, gpib_command.str().c_str());
				if (status != STISTATUS_OK) return status;
	
				// Send New Measurement to display
				gpib_command.str("");
				gpib_command << "DISP:WIND1:TRAC1:FEED 'MyMeas" << s_param_list[current_param] << "';";
				if (AEL_DEBUGB) {
					cout << "Sending to Analyzer: " << gpib_command.str() << endl;
				}
				status = GpibTalk(gpibAddr, gpib_command.str().c_str());
				if (status != STISTATUS_OK) return status;
	
				//  change to smith chart to get R&I data
				status = GpibTalk(gpibAddr, ":CALC1:FORM SMIT;");
				if (status != STISTATUS_OK) return status;
	
				//  send formatted trace to PC
				status = GpibTalk(gpibAddr, "CALC1:DATA? FDATA;");
				if (status != STISTATUS_OK) return status;
	
				//  Read in data to buf
				status = GpibListen(gpibAddr, s_data_string, max_size_s_data-1);
				if (status != STISTATUS_OK) return status;
	
				if (AEL_DEBUGB) {
					printf("\nprinting s1p data\n");
					printf("%s\n", s_data_string);
					printf("DONE Printing s1P data\n\n");
				}
	
				//  Delete current trace
				status = GpibTalk(gpibAddr, "DISP:WIND1:TRAC1:DEL;");
				if (status != STISTATUS_OK) return status;
	
				tokens.push_back(Tokenize(s_data_string,","));
			}
		
			element_count = 2;
	
			vector<double> data_line;
			data_line.clear();
	
			for (freq_counter = 0; freq_counter < freq_points; freq_counter ++) {
				data_line.clear();
				data_line.push_back(freq_start + (freq_counter * freq_step));
				for (int current_param = 0; current_param < ports * ports ; current_param ++) {
					for (element = 0; element < (element_count); element ++) {
						if (AEL_DEBUGB) {
							if (0) {
							cout << "current_param=" <<current_param << "  freq_counter= " << freq_counter;
							cout << "  element=" << element << "  token=" << tokens[current_param][(freq_counter*2)+element] << endl;
							}
						}
						data_line.push_back(tokens[current_param][(freq_counter*2)+element]);
					}
				}
	
				if (AEL_DEBUGA){
					vector<double>::iterator data_line_iterator = data_line.begin();
					while(data_line_iterator != data_line.end()) {
						cout << setw(15) << *data_line_iterator;
						++data_line_iterator;
					}
					cout << endl;
				}
	
				s_data.push_back(data_line);
			}
		}


	return STISTATUS_OK;

}

STISTATUS s_param_data::init_vna(int gpibAddr, bool direct_to_file, StringS o_pathname)
{
	// 201 ASCII points needs ~ 11000
	// 401 ASCII points needs > 20500
	// 801 ASCII points needs > 41000
	// 1601 ASCII points needs > 82000
	// max length for GPIBlisten is 69999
	int max_size_s_data = 69000;
	char buf[256];
	char s_data_string[max_size_s_data];

	string data_string;

	STISTATUS status;

	stringstream gpib_command;

	// single sweep mode and wait
	status = GpibTalk(gpibAddr, "INIT1:CONT OFF;");
	if (status != STISTATUS_OK) return status;
	status = GpibTalk(gpibAddr, "INIT:IMM;*OPC?;");
	if (status != STISTATUS_OK) return status;
	//StiIDriver::WaitmSec(500);
	status = GpibListen(gpibAddr, buf, 255);   //uses read to wait
	if (status != STISTATUS_OK) return status;


	if (freq_points < 1.0) {
		//Initialize VNA, only do this on first run (freq_points =0)

		cout << "Initializing VNA"<< endl;

		// turn on window
		status = GpibTalk(gpibAddr, "DISP:WIND1:STATE ON;");
		if (status != STISTATUS_OK) return status;

		for (int current_param = 0; current_param < ports * ports ; current_param ++) {

			// Create New Measurement
			gpib_command.str("");
			gpib_command << "CALC1:PAR:DEF 'MyMeas" << s_param_list[current_param] << "', " << s_param_list[current_param] << ";";
			if (AEL_DEBUGB) {
				cout << "Sending to Analyzer: " << gpib_command.str() << endl;
			}
			status = GpibTalk(gpibAddr, gpib_command.str().c_str());
			if (status != STISTATUS_OK) return status;

			// Select Measurement
			gpib_command.str("");
			gpib_command << "CALC1:PAR:SEL 'MyMeas" << s_param_list[current_param] << "';";
			if (AEL_DEBUGB) {
				cout << "Sending to Analyzer: " << gpib_command.str() << endl;
			}
			status = GpibTalk(gpibAddr, gpib_command.str().c_str());
			if (status != STISTATUS_OK) return status;

			// Send New Measurement to display
			gpib_command.str("");
			gpib_command << "DISP:WIND1:TRAC1:FEED 'MyMeas" << s_param_list[current_param] << "';";
			if (AEL_DEBUGB) {
				cout << "Sending to Analyzer: " << gpib_command.str() << endl;
			}
			status = GpibTalk(gpibAddr, gpib_command.str().c_str());
			if (status != STISTATUS_OK) return status;


			//  change to smith chart to get R&I data
			status = GpibTalk(gpibAddr, ":CALC1:FORM SMIT;");
			if (status != STISTATUS_OK) return status;
		}

		//  readback number of points
		status = GpibTalk(gpibAddr, "SENS1:SWE:POIN?;");
		if (status != STISTATUS_OK) return status;
		status = GpibListen(gpibAddr, buf, 255);
		if (status != STISTATUS_OK) return status;

		if (AEL_DEBUGB) {
			printf("Number of points = %s", buf);
		}

		freq_points = (int)(0.5 + atof(buf));

		//  readback number of start freq
		status = GpibTalk(gpibAddr, "SENS1:FREQ:STAR?;");
		if (status != STISTATUS_OK) return status;
		status = GpibListen(gpibAddr, buf, 255);
		if (status != STISTATUS_OK) return status;
		freq_start = atof(buf);

		//  readback number of stop freq
		status = GpibTalk(gpibAddr, "SENS1:FREQ:STOP?;");
		if (status != STISTATUS_OK) return status;
		status = GpibListen(gpibAddr, buf, 255);
		if (status != STISTATUS_OK) return status;
		freq_stop = atof(buf);

		freq_step = (freq_stop-freq_start)/(freq_points-1);

		if (AEL_DEBUGA) {
			printf("Number of points = %9d\n", freq_points);
			printf("Start Freq       = %9.1f MHz\n", freq_start/1.0e6);
			printf("Stop Freq        = %9.1f MHz\n", freq_stop/1.0e6);
			printf("Freq Step        = %9.4f MHz\n", freq_step/1.0e6);
			printf("\n");
		}

		// Delete current trace
		status = GpibTalk(gpibAddr, "DISP:WIND1:TRAC1:DEL;");
		if (status != STISTATUS_OK) return status;

		if (direct_to_file) {

			for (int current_param = 1; current_param < 4 ; current_param ++) {

				// Create New Measurement
				gpib_command.str("");
				gpib_command << "CALC1:PAR:DEF 'MyMeas" << s_param_list[current_param] << "', " << s_param_list[current_param] << ";";
				if (AEL_DEBUGB) {
					cout << "Sending to Analyzer: " << gpib_command.str() << endl;
				}
				status = GpibTalk(gpibAddr, gpib_command.str().c_str());
				if (status != STISTATUS_OK) return status;

				// Select Measurement
				gpib_command.str("");
				gpib_command << "CALC1:PAR:SEL 'MyMeas" << s_param_list[current_param] << "';";
				if (AEL_DEBUGB) {
					cout << "Sending to Analyzer: " << gpib_command.str() << endl;
				}
				status = GpibTalk(gpibAddr, gpib_command.str().c_str());
				if (status != STISTATUS_OK) return status;

				// Send New Measurement to display
				gpib_command.str("");
				gpib_command << "DISP:WIND1:TRAC" << current_param << ":FEED 'MyMeas" << s_param_list[current_param] << "';";
				if (AEL_DEBUGB) {
					cout << "Sending to Analyzer: " << gpib_command.str() << endl;
				}
				status = GpibTalk(gpibAddr, gpib_command.str().c_str());
				if (status != STISTATUS_OK) return status;

				//  change to smith chart to get R&I data
				//status = GpibTalk(gpibAddr, ":CALC1:FORM SMIT;");
				//if (status != STISTATUS_OK) return status;
			}
			// Change output file directory
			gpib_command.str("");
			gpib_command << "MMEM:CDIR '" << o_pathname << "';";
			if (AEL_DEBUGB) {
				cout << "Sending to Analyzer: " << gpib_command.str() << endl;
			}
			status = GpibTalk(gpibAddr, gpib_command.str().c_str());
			if (status != STISTATUS_OK) return status;

			// Change output format for SNP files to RI
			gpib_command.str("");
			gpib_command << "MMEM:STOR:TRAC:FORM:SNP RI;";
			if (AEL_DEBUGB) {
				cout << "Sending to Analyzer: " << gpib_command.str() << endl;
			}
			status = GpibTalk(gpibAddr, gpib_command.str().c_str());
			if (status != STISTATUS_OK) return status;
		}
	}


	return STISTATUS_OK;
}


vector <double> Tokenize_old(const string& str)
	{
		// This version of tokenize only works when the delimiter is whitespace
		vector <double> tokens;
		string buf; // Have a buffer string
		stringstream ss(str); // Insert the string into a stream
	
//		vector<string> tokens; // Create vector to hold our words
	
		while (ss >> buf)
			tokens.push_back(atof(buf.c_str()));
		return tokens;
	}

LINE Tokenize(const string& str,
                      const string& delimiters)
{
	vector <double> tokens;
    // Skip delimiters at beginning.
    string::size_type lastPos = str.find_first_not_of(delimiters, 0);

	// Find first "non-delimiter".
    string::size_type pos     = str.find_first_of(delimiters, lastPos);

    while (string::npos != pos || string::npos != lastPos)
    {
        // Found a token, add it to the vector.
        tokens.push_back(atof(str.substr(lastPos, pos - lastPos).c_str()));
        // Skip delimiters.  Note the "not_of"
        lastPos = str.find_first_not_of(delimiters, pos);
        // Find next "non-delimiter"
        pos = str.find_first_of(delimiters, lastPos);
    }
	return tokens;
}

//-----------------------------------------------------------------------------
// Gpib set center Frequency with address , 
//-----------------------------------------------------------------------------
STISTATUS Restore_Log_Mag(int gpibAddr)
{
    char buf[256];
	STISTATUS status;

	for (int current_param = 0; current_param < 4 ; current_param ++) {

//		status = GpibTalk(gpibAddr, s_param_list[current_param]);
		if (status != STISTATUS_OK) return status;

		status = GpibTalk(gpibAddr, "LOGM;");
		if (status != STISTATUS_OK) return status;

		}

//	status = GpibTalk(gpibAddr, s_param_list[1]);
	if (status != STISTATUS_OK) return status;

	status = GpibTalk(gpibAddr, "CONT;");
	if (status != STISTATUS_OK) return status;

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

	status = GpibTalk(gpibAddr, "*RST");

// 	status = GpibTalk(gpibAddr, "OPC?;PRES;");
// 	if (status != STISTATUS_OK) return status;
// 	status = GpibListen(gpibAddr, buf, 255);   //uses read to wait
// 	if (status != STISTATUS_OK) return status;

	return status;
}


string convertInt(int number)
{
   stringstream ss;//create a stringstream
   ss << number;//add number to the stream
   return ss.str();//return a string with the contents of the stream
}
 
