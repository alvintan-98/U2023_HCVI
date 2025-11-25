#ifndef SXP_H
#define SXP_H
#include <vector>
#include <complex>
#include <map>

class SXP{
private:
	int defaultPorts;
	std::map<std::string, std::map<double, std::complex<double> > > *s_Parameter_Data;
	std::vector<std::vector<double> > raw_Data;
	std::string freqUnits, dataFormat, formatParam, outputFile, inputFile, inputPath, lowestErrorReal, lowestErrorImag;

    /* Temporal Variable */
	std::map<double, std::map<std::string, std::complex<double> > > twoPointApprox, linearApprox, threePointParabola,  fourPointParabola, \
		 twoPointNextError, linearNextError, threePointNextParabolaError, fourPointNextParabolaError;

	void figureOptions(std::string line);
	void parse_in(std::string ffile);
	void changeUnits(std::complex<double> &tempcomplex, std::string oldFormat, std::string newFormat = "ri");
	void freq_dict(std::string freq, double &value);
	void param_list();
	void write();
    //void errorCheck(bool &checked, std::string paramsCheck = "default", std::string formatCheck = "default", std::string unitsCheck = "default",
	//		std::string newFormatCheck = "default", std::string newUnitsCheck = "default");
    void sum(double &sum, std::vector<double> data);
    void dotProduct(double &dotP, std::vector<double> dataX, std::vector<double> dataY);
    void triProduct(double &triP, std::vector<double> data1, std::vector<double> data2, std::vector<double> data3);
    void quadProduct(double &quadP, std::vector<double> data1, std::vector<double> data2, std::vector<double> data3, std::vector<double> data4);
	void phaseUnwrap(std::map<double, std::complex<double> > &out_map, std::map<double, std::complex<double> > in_map, double start_freq = 0, \
			double stop_freq = 0);
    void write(std::map<std::string, std::complex<double> > data, double frequency);
    void write_best(std::map<std::string, std::complex<double> > data1, std::map<std::string, std::complex<double> > data2, \
			std::map<std::string, std::complex<double> > data3, std::map<std::string, std::complex<double> > data4, \
            std::map<std::string, std::complex<double> > data5, std::map<std::string, std::complex<double> > data6, \
            std::map<std::string, std::complex<double> > data7, std::map<std::string, std::complex<double> > data8, double frequency);
    void write_best(std::map<std::string, std::complex<double> > data1, std::map<std::string, std::complex<double> > data2, \
            std::map<std::string, std::complex<double> > data3, std::map<std::string, std::complex<double> > data4, double frequency);
    void flipMap(std::map<std::string, std::map<double, std::complex<double> > > &data, std::map<double, std::map<std::string, \
			std::complex<double> > > in_data);
	void bestFit(std::complex<double> &best, std::complex<double> data1, std::complex<double> data2, std::complex<double> data3, \
			std::complex<double>  data4, std::complex<double> twoPoint, std::complex<double> linear, std::complex<double> threePoint, \
			std::complex<double> fourPoint);

protected:
    int numPorts;
    std::vector<std::string> paramList;
    std::string freqUnitsOutput, sParamOutput, dataFormatOutput;

	/* Misc */
	void linearFit(std::complex<double> &mag_eq, std::complex<double> &angle_eq, std::map<double, std::complex<double> > in_map);
    void parabolaFit(std::vector<double> &mag_eq, std::vector<double> &angle_eq, std::map<double, std::complex<double> > in_map);
    void gauss(std::vector<std::vector<double> > &in_data);

public:
	SXP(int ports = 0);
	void parse_in(std::string path, std::string ffile, std::string s_params = "all", std::string format = "", std::string funits = "");
	void parse_data(std::map<std::string, std::map<double, std::complex<double > > > s_data, std::string s_params = "all", \
			std::string format = "ri", std::string funits = "<undefined>", std::string newFormat = "", std::string newUnits = "");
	void getData(std::map<std::string, std::map<double, std::complex<double > > > &data);
	void S(std::vector<std::complex<double> > &s_data, std::string s_params = "S11");
	void S(std::map<std::string, std::map<double, std::complex<double> > > &s_data, std::string s_params = "all", std::string format = "ri",\
			std::string funits = "");
	void S(std::map<std::string, std::complex<double> > &data, double freq = 0, std::string s_params = "");
	void freqs(std::vector<double> &freq, std::string units = "");
	void saveToFile(std::string path, std::string ffile, std::map<std::string, std::map<double, std::complex<double> > > data, int format = 1,\
			bool print = false);
	void s_Data(std::string path, std::string ffile, std::string s_params, std::string format, std::string freq_units, int fformat, bool print);
    void approxError(std::map<std::string, std::complex<double> > &error, std::map<std::string, std::complex<double> > real, std::map<std::string,\
			std::complex<double> > approx);
    void S_Test(std::map<double, std::map<std::string, std::complex<double> > > & data, std::string s_params = "all", int mode = 0, \
			int spread = 10, int quantity = 1);
    void S_Algorithm_Test(std::string s_params = "all", int spread = 1, int quantity = 1, int mode = 1);
};


#endif
