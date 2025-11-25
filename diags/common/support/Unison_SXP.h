#ifndef UNISON_SXP_H
#define UNISON_SXP_H
#include "sxp.h"
#include <string>
#include <UnisonDiag.h>

class USXP: public SXP{
public:
	USXP(IntS numPorts);

    /* Parse In */
    void parse_in(StringS path, StringS ffile, StringS s_params = "all", StringS format = "", StringS funits = "");

	/* Float Array Functions */
	void parse_data(FloatS2D s_data, StringS s_params = "all", StringS format = "ri", StringS freq_units = "<undefined>", StringS newFormat = "", \
			StringS newUnits = "");
	void parse_data(FloatS1D &s_data, FloatS1D data, StringS s_params = "all", StringS format = "ri", StringS freq_units = "<undefined>", \
			StringS newFormat = "", StringS newUnits = "");
	void getData(FloatS2D &data);
    void S(FloatS2D &s_data, StringS s_params = "all", StringS format = "ri", StringS freq_units = "");
    void S(FloatS1D &s_data, StringS s_params = "S11");
	void S(FloatS1D &data, FloatS frequency, StringS s_params = "all");
	void freqs(FloatS1D &freqs, StringS units = "");

	void write(FloatS2D s_data, IntS output_format = 1, int limit = 0);
	void write(FloatS1D s_data, IntS output_format = 1);
	    
	void mapToFloatS1D(FloatS1D &data, std::map<std::string, std::complex<double > > map_data, FloatS frequency = 0);
    void mapToFloatS2D(FloatS2D &data, std::map<std::string, std::map<double, std::complex<double> > > s_data);

	/* Map Functions */
	void getData(std::map<std::string, std::map<double, std::complex<double> > > &data);
    void S(std::map<std::string, std::map<double, std::complex<double> > > &s_data, StringS s_params = "all", StringS format = "ri", \
			StringS freq_units = "");
    void S(std::map<std::string, std::complex<double> > &data, FloatS frequency, StringS s_params = "all");
    void saveToFile(StringS path, StringS ffile, std::map<std::string, std::map<double, std::complex<double> > > data, IntS output_format = 1,\
			BoolS print = false);

	void write(std::map<std::string, std::map<double, std::complex<double > > > map_data, IntS output_format = 1);
    void write(std::map<std::string, std::complex<double > > map_data, IntS output_format = 1);

    void FloatS2DToMap(std::map<std::string, std::map<double, std::complex<double > > > &map_data, FloatS2D s_data);
    void FloatS1DToMap(std::map<std::string, std::map<double, std::complex<double > > > &map_data, FloatS1D s_data);
    void FloatS1DToMap(std::map<std::string, std::complex<double> > &map_data, FloatS1D s_data);
 
    /* Misc */
    void approxError(FloatS1D &error, FloatS1D real, FloatS1D approx, FloatS frequency = 0);
    void S_Test(std::map<double, std::map<std::string, std::complex<double> > > &data, StringS s_params = "all", IntS mode = 0, \
        IntS spread = 10, IntS quantity = 1);
	void S_Algorithm_Test(StringS s_params = "all", IntS spread = 1, IntS quantity = 1, IntS mode = 1);
};

#endif
