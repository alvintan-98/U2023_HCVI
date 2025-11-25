#include <vector>

//using namespace std;
#include "GpibIDriver.h"  
#include "IDriver.h"
#include <math.h>
#include <stdlib.h>

#include <vector>
#include <string>
#include <sstream>
#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

STISTATUS network_analyzer_inventory(int gpibAddr, char *name);
STISTATUS Set_network_analyzer_center_freq (int gpibAddr, double c_f);
STISTATUS Set_network_analyzer_freq_range(int gpibAddr, double StartFreq, double StopFreq);
STISTATUS Set_network_analyzer_freq_span (int gpibAddr, double FreqSpan);
STISTATUS Set_network_analyzer_ref_level (int gpibAddr, double RefLevel);
STISTATUS Put_network_thd_to (int gpibAddr, double *thd, double *harmonics);
STISTATUS Put_network_noise_to (int gpibAddr, double *noiseLevel, double *maxPeak);
STISTATUS Read_max_level_from_network(int gpibAddr, double *maxLevel, double Freq);
STISTATUS Reset_network_analyzer (int gpibAddr);
STISTATUS VNA_get_s2p(int gpibAddr);
STISTATUS VNA_write_s1p(int gpibAddr);

//vector <vector <double> > whatiswrongwithcompiler; 

class s_param_data
{
	string units;
	string coords;
	string freq_units;


	int ports;
	int freq_points;

	double freq_start;
	double freq_stop;
	double freq_step;
	vector < vector < double > > s_data;

public:
    s_param_data(int num_ports);
	void print(void);
	STISTATUS  get_from_vna(int gpib_addr);
	void write_file(string o_filename);
};

//s_param_data::s_param_data(int num_ports){};
//void s_param_data::write_file(string o_filename){};





