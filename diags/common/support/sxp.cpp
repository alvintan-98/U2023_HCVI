#include <iostream>
#include <fstream>
#include <algorithm>
using namespace std;
#include "sxp.h"
#include <string>

const bool OLD_DEBUG = false;

SXP::SXP(int ports){
	this->numPorts = ports;
    this->defaultPorts = ports;
	this->freqUnits = "<undefined>";
	this->dataFormat = "<undefined>";
	this->formatParam = "dbrima";
	this->freqUnitsOutput = "<undefined>";
	this->dataFormatOutput = "<undefined>";
    this->inputPath = "<undefined>";
    this->inputFile = "<undefined>";
	this->outputFile = "<undefined>";
	this->sParamOutput = "<undefined>";
	this->lowestErrorReal = "<undefined>";
    this->lowestErrorImag = "<undefined>";
    this->param_list();
}
void SXP::figureOptions(string line){
	/* Reads Options Line On Input File */
	string word;

	while(line.length() > 0){
		int position = line.find(' ');
		if(position == 0){
			++position;
			goto next;
		}
		else if(position == -1)
			position = line.length() - 1;
		word = line.substr(0, position);
		transform(word.begin(), word.end(), word.begin(), ::tolower);
		if(word.find("hz") != -1){
			this->freqUnits = word;
			goto next;
		}
		else if(this->formatParam.find(word) != -1 && word.length() > 1)
			this->dataFormat = word;
	// Shorten string, check for next word
	next:
		if(position != line.length() - 1)
			line = line.substr(position, line.length() - position);
		else
			line = "";
	}
}
void SXP::param_list(){
	/* Creates Array of all possible S-Parameters */
    this->paramList.clear();
	for(int count = 1; count <= this->numPorts; ++count){
		for(int d = 1; d <= this->numPorts; ++d){
			stringstream c, dd;
			c << count;
			dd << d;
			this->paramList.push_back("S" + c.str() + dd.str());
		}
	}
}
void SXP::parse_in(string ffile){
	/* Parses in File */
	double temp1, temp2, d;
	int error_tolerance, error_limit, position;
	string::size_type found;
	string line, data, fname, path;
	ifstream myfile;
	vector<double> words;

	error_tolerance = 0;
	error_limit = 9;
	this->raw_Data.clear();

	if(ffile.at(ffile.rfind(".") + 1) == 's' && ffile.at(ffile.rfind(".") + 3) == 'p')
		this->numPorts = ffile.at(ffile.rfind(".") + 2) - '0';
	else
		this->numPorts = this->defaultPorts;
	this->param_list();
	myfile.open(ffile.c_str());

	if(!myfile.is_open()){
		cout << "File Error" << endl;
		return;
	}
    if(ffile.rfind("/") != string::npos){
        path = ffile.substr(0, ffile.rfind("/"));
        fname = ffile.substr(ffile.rfind("/"));
    }
    else{
        path = ffile.substr(0, ffile.rfind("\\"));
        fname = ffile.substr(ffile.rfind("\\"));
    }
    this->inputFile = fname;
    this->inputPath = path;

	getline(myfile, line);
	while(!myfile.eof()){
		if(line.size() > 1){
			if(line.at(0) != '!' && line.at(0) != '#'){
				position = 0;
                words.clear();
				for(int count = 0; count < (2 * pow(this->numPorts, 2.0)) + 1; ++count){
                    found = line.find(' ');
					if(found == string::npos)
                        found = line.find('\t');
					data = line.substr(0, found);
                    if(data == ""){
                        --count;
                        ++error_tolerance;
                        if(error_tolerance > error_limit){
                            cout << "Ports Error" << endl;
                            this->raw_Data.clear();
                            return;
                        }
						position = found + 1;
						line = line.substr(position, line.length() - position);
                        continue;
                    }
                    error_tolerance = 0;
                    istringstream stm;
					stm.str(data);
					stm >> d;
					if(this->numPorts == 2){
						if(count < 3 || count > 6)
							words.push_back(d);
						else if(count == 3)
							temp1 = d;
						else if(count == 4)
							temp2 = d;
						else if(count == 5)
							words.push_back(d);
						else{
							words.push_back(d);
							words.push_back(temp1);
							words.push_back(temp2);
						}
					}
					else
						words.push_back(d);
					if(found == string::npos){
						position = 0;
						getline(myfile, line);

					}
					else{
						position = found + 1;
						line = line.substr(position, line.length() - position);
					}
				}
				this->raw_Data.push_back(words);
			}
			else if(line.at(0) == '#')
				figureOptions(line.substr(1, line.length() - 1));
			if(line.empty() == false && (line.at(0) == '#' || line.at(0) == '!'))
				getline(myfile, line);
        }
        else
			getline(myfile, line);
	}
	myfile.close();
}
void SXP::parse_in(string path, string ffile, string s_params, string format, string funits){
	/* Parse in and structure data */
    this->raw_Data.clear();
    this->s_Parameter_Data = new map<string, map<double, complex<double > > >;
	this->parse_in(path + ffile);
	this->S(*this->s_Parameter_Data, s_params, format, funits);
}
void SXP::parse_data(map<string, map<double, complex<double > > > s_data, string s_params, string format, string funits,\
		string newFormat, string newUnits){
	/* Parse in Map of data */
    this->raw_Data.clear();

    if(funits == "")
        funits = "<undefined>";
    if(format == "")
        format = "<undefined>";
    if(this->freqUnits == "<undefined>" || s_data != *this->s_Parameter_Data)
        this->freqUnits = funits;
    if(this->dataFormat == "<undefined>" || s_data != *this->s_Parameter_Data)
        this->dataFormat = format;
    this->s_Parameter_Data = new map<string, map<double, complex<double> > >;
	if(this->dataFormat == "<undefined>" || this->freqUnits == "<undefined>"){
		cout << "Error: Unknown Format Or Units" << endl;
		return;
	}
    if(string("db ri ma").find(newFormat) == string::npos || string("ghz mhz khz").find(newUnits) == string::npos){
        cout << "Parse Data Error: Invalid New Format / Units" << endl;
        return;
    }
	*this->s_Parameter_Data = s_data;
	if((format != newFormat && newFormat != "") || (funits != newUnits && newUnits != ""))
		this->S(s_data, s_params, newFormat, newUnits);
  else
  {
    this->dataFormatOutput = format;
    this->freqUnitsOutput = funits;
    if(s_params != "all")
		    for(map<string, map<double, complex<double> > >::iterator it = s_data.begin(); it != s_data.end(); ++it)
            this->sParamOutput = this->sParamOutput + it->first;
	  else
		    this->sParamOutput = "all";
  }
}
void SXP::changeUnits(complex<double> &tempcomplex, string oldFormat, string newFormat){
	/* Convert Units In Complex Format */
	if(real(tempcomplex) == imag(tempcomplex) && real(tempcomplex) == 0){
		cout << "Error: Empty Complex Data" << endl;
		return;
	}
	if(oldFormat == newFormat)
		return;
	if(newFormat == "db"){
		if(oldFormat == "ri")
			tempcomplex = complex<double>(20* log(abs(tempcomplex))/log(10.0), arg(tempcomplex) * 180 / 3.14159265);
		else if(oldFormat == "ma")
			tempcomplex = complex<double>(20* log(real(tempcomplex)/log(10.0)), imag(tempcomplex));
	}
	else if(newFormat == "ma"){
		if(oldFormat == "ri")
			tempcomplex = complex<double>(abs(tempcomplex), arg(tempcomplex) * 180 / 3.14159265);
		else if(oldFormat == "db")
			tempcomplex = complex<double>(pow(real(tempcomplex)/20, 10), imag(tempcomplex));
	}
	else if(newFormat == "ri"){
		if(oldFormat == "db")
			tempcomplex = complex<double>(pow(real(tempcomplex)/20,10), imag(tempcomplex));
		tempcomplex = polar(real(tempcomplex), imag(tempcomplex) * 3.14159265 / 180);
	}
	else{
		cout << "Format Error" << endl;
		tempcomplex = complex<double>(0, 0);
		return;
	}
}
void SXP::getData(map<string, map<double, complex<double > > > &data){
	/* Return Stored S-Parameter Data */
	data = *this->s_Parameter_Data;
}
void SXP::S(vector<complex<double > > &s_data, string s_params){
	/* Return Single S parameter */
	transform(s_params.begin(), s_params.end(), s_params.begin(), ::toupper);
    if(this->s_Parameter_Data->size() == 0){
        cout << "No data present, parse_in" << endl;
		return;
    }
    else if(s_params.size() != 3 || s_params == "all" || this->s_Parameter_Data->find(s_params) == this->s_Parameter_Data->end()){
        cout << "S_param Error, input has multiple parameters or does not exist" << endl;
		return;
    }
    map<double, complex<double > >::iterator it = this->s_Parameter_Data->find(s_params)->second.begin();
    for ( ; it != this->s_Parameter_Data->find(s_params)->second.end(); ++it)
		s_data.push_back(it->second);
}
void SXP::S(map<string, map<double, complex<double> > > &s_data, string s_params, string format, string funits){
	/* Structure Data */
	int c_error, count;
	int c = 0;
	vector<double> freqs;
	string s_param;
	complex<double> tempcomplex;
	map<double, complex<double> > out_data;

	this->freqs(freqs, funits);
	if(freqs.empty() == true){
        cout << "Error: Empty Freqs" << endl;
		return;
    }
	if(format == "")
		format = this->dataFormat;
	if(s_params == "")
		s_params = "all";
	transform(s_params.begin(), s_params.end(), s_params.begin(), ::tolower);
	transform(format.begin(), format.end(), format.begin(), ::tolower);

	if(s_params != "all")
		this->sParamOutput = "";
	else
		this->sParamOutput = "all";
	while(true){
		if(s_params == "all"){
            if(this->paramList.size() == 0){
				cout << "S Error: Empty Ports" << endl;
				return;
			}
            s_param = this->paramList.at(c);
            transform(s_param.begin(), s_param.end(), s_param.begin(), ::tolower);
        }
		else{
			if(s_params.size() < 3 && s_params.size() > 0 || s_params == "") {
				cout << "S Error: Invalid S-Parameters" << endl;
				return;
			}
			s_param = s_params.substr(0, 3);
			s_params = s_params.substr(3);
		}
		istringstream error_check(s_param.substr(1));
		if(s_param.at(0) != 's' || !(error_check >> c_error)){
			cout << "S-parameter Error" << endl;
			return;
		}
		s_param = s_param.substr(1, 2);
		if(int(s_param.at(0) - '0') > this->numPorts || int(s_param.at(1) - '0') > this->numPorts){
			cout << "S-parameter Error" << endl;
			this->sParamOutput = "<undefined>";
            this->s_Parameter_Data->clear();
			return;
		}
        if(string("db ri ma").find(format) == string::npos){
			cout << "Format Error" << endl;
			return;
		}
		if(this->raw_Data.size() != 0){
			int col_index = this->numPorts*2*(int(s_param.at(0) - '0') - 1) + 2*int(s_param.at(1) - '0') - 1;
    		for(count = 0; count < this->raw_Data.size(); ++count){
    			tempcomplex = complex<double>(this->raw_Data[count][col_index], this->raw_Data[count][col_index + 1]);
    			this->changeUnits(tempcomplex, this->dataFormat, format);
    			out_data[freqs[count]] = tempcomplex;
    		}
            s_data["S" + s_param] = out_data;
            out_data.erase(out_data.begin(), out_data.end());
        }
        else if(this->s_Parameter_Data->size() != 0){
			map<string, map<double, complex<double> > >::iterator it = this->s_Parameter_Data->find("S" + s_param);
            count = 0;
            for(map<double, complex<double> >::iterator it2 = it->second.begin(); it2 != it->second.end(); ++it2){
				tempcomplex  = it2 ->second;
                this->changeUnits(tempcomplex, this->dataFormat, format);
                s_data[it->first][freqs[count]] = tempcomplex;
                ++count;
            }
        }
        else{
            cout << "S Error: No Data Present" << endl;
            return;
        }
		if(s_params == "all")
			++c;
		if(c == this->paramList.size() || s_params.size() == 0)
			break;
	}
	this->dataFormatOutput = format;
	this->s_Parameter_Data = new map<string, map<double, complex<double > > >;
	*this->s_Parameter_Data = s_data;
    if(this->sParamOutput == "")
        for(map<string, map<double, complex<double> > >::iterator it = s_data.begin(); it != s_data.end(); ++it)
            this->sParamOutput = this->sParamOutput + it->first;
}
void SXP::S(map<string, complex<double> > &data, double freq, string s_params){
	/* Finds or Estimates S-Param data at a certain frequency */
    map<string, map<double, complex<double > > >::iterator s_it;
    map<double, complex<double> >::iterator low_bound, lower_bound, high_bound, higher_bound, highest_bound;
	map<double, complex<double> > unWFreqs, temp_map;
    complex<double> low, lower, high, higher, highest, temp_data, temp_two_point, temp_linear, two_point_next, linear_next, mag_eq, \
					angle_eq, temp_three_parabola, temp_four_parabola, three_parabola_next, four_parabola_next;
    double mult, realError, imagError;
    vector<double> pmag(3), pangle(3);

    if(s_params == "")
		s_params = this->sParamOutput;
	if(this->s_Parameter_Data->size() == 0){
		cout << "*Empty Data" << endl;
		return;
	}
	else if(s_params == "<undefined>"){
		cout << "*No S-parameters" << endl;
		return;
	}
	else if(this->dataFormatOutput == "<undefined>"){
		cout << "*No format" << endl;
		return;
	}
    if(freq == 0){
        cout << "*Invalid Frequency" << endl;
		return;
    }
    if(s_params == "all")
		s_it = this->s_Parameter_Data->begin();
    else{
        transform(s_params.begin(), s_params.end(), s_params.begin(), ::toupper);
        s_it = this->s_Parameter_Data->find(s_params.substr(0,3));
    }
    if(s_it == this->s_Parameter_Data->end()){
		cout << "*S Error: Unexistant S Parameter" << endl;
		return;
	}
    while(s_params.size() >= 3 && s_it != this->s_Parameter_Data->end()){
        high_bound = s_it->second.lower_bound(freq);
        temp_data = high_bound->second;
        if(high_bound->first != freq){
            if(s_it->second.size() < 3){
                cout << "*S Error: Not Enough Data" << endl;
                return;
            }
            low_bound = high_bound;
            --low_bound;

			/* Third Point In Least Squares */
			higher_bound = high_bound;
            ++higher_bound;

            /* Fourth Point For Algorithm Verification */
            highest_bound = higher_bound;
            ++highest_bound;

            /* Fifth Point For Four Point Parabola */
            lower_bound = low_bound;
            --lower_bound;

            if(low_bound == s_it->second.begin() || high_bound == s_it->second.end() || higher_bound == s_it->second.end() || \
               highest_bound == s_it->second.end()){
                if(OLD_DEBUG == true){
                    cout << "************************************************************" << endl;
                    cout << "Freq: " << freq << "\tLow: " << low_bound->first << "\tHigh: " << high_bound->first << "\tHigher: " << higher_bound->first \
                         << "\tHighest: " << highest_bound->first << endl;
                }
                cout << "S Error: Frequency not between enough data points" << endl;
                    return;
            }
            /* Change To MA */
            this->changeUnits(low_bound->second, this->dataFormatOutput, "ma");
            this->changeUnits(lower_bound->second, this->dataFormatOutput, "ma");
			this->changeUnits(high_bound->second, this->dataFormatOutput, "ma");
            this->changeUnits(higher_bound->second, this->dataFormatOutput, "ma");
            this->changeUnits(highest_bound->second, this->dataFormatOutput, "ma");

            this->phaseUnwrap(unWFreqs, s_it->second, lower_bound->first, highest_bound->first);

            /* Convert To Unwrapped Freqs */
			low = complex<double>(real(low_bound->second), imag(unWFreqs.find(low_bound->first)->second));
			lower = complex<double>(real(lower_bound->second), imag(unWFreqs.find(lower_bound->first)->second));
			high = complex<double>(real(high_bound->second), imag(unWFreqs.find(high_bound->first)->second));
            higher = complex<double>(real(higher_bound->second), imag(unWFreqs.find(higher_bound->first)->second));
            highest = complex<double>(real(highest_bound->second), imag(unWFreqs.find(highest_bound->first)->second));

            /* Closest Point Interpolation */
            temp_map.clear();
            temp_map[low_bound->first] = low;
			temp_map[higher_bound->first] = higher;
            temp_map[highest_bound->first] = highest;

            this->linearFit(mag_eq, angle_eq, temp_map);

            linear_next = complex<double>(real(mag_eq)*high_bound->first + imag(mag_eq), real(angle_eq)*high_bound->first + imag(angle_eq));
            two_point_next = complex<double>(real(low) + ((high_bound->first - low_bound->first)*(real(higher)-real(low))/(higher_bound->first - low_bound->first)), \
                                        imag(low) + ((high_bound->first - low_bound->first)*(imag(higher)-imag(low))/(higher_bound->first - low_bound->first)));

            /* Parabola Calculation */
            this->parabolaFit(pmag, pangle, temp_map);
            three_parabola_next = complex<double>(pmag[0] + pmag[1]*high_bound->first + pmag[2]*high_bound->first*high_bound->first, pangle[0] + pangle[1]*high_bound->first + \
                                                 pangle[2]*high_bound->first*high_bound->first);

            /* Four Point Parabola */
            temp_map[lower_bound->first] = lower;
            this->parabolaFit(pmag, pangle, temp_map);
            four_parabola_next = complex<double>(pmag[0] + pmag[1]*high_bound->first + pmag[2]*high_bound->first*high_bound->first, pangle[0] + pangle[1]*high_bound->first + \
                                                 pangle[2]*high_bound->first*high_bound->first);

            /* Actual Point Interpolation */
            temp_map.erase(highest_bound->first);
            temp_map[high_bound->first] = high;

            this->parabolaFit(pmag, pangle, temp_map);
            temp_four_parabola = complex<double>(pmag[0] + pmag[1]*freq + pmag[2]*freq*freq, pangle[0] + pangle[1]*freq + pangle[2]*freq*freq);

            temp_map.erase(lower_bound->first);
            this->linearFit(mag_eq, angle_eq, temp_map);

            temp_linear = complex<double>(real(mag_eq)*freq + imag(mag_eq), real(angle_eq)*freq + imag(angle_eq));
            temp_two_point = complex<double>(real(low) + ((freq - low_bound->first)*(real(high)-real(low))/(high_bound->first - low_bound->first)), \
                                        imag(low) + ((freq - low_bound->first)*(imag(high)-imag(low))/(high_bound->first - low_bound->first)));

            /* Parabola Calculation */
            this->parabolaFit(pmag, pangle, temp_map);
            temp_three_parabola = complex<double>(pmag[0] + pmag[1]*freq + pmag[2]*freq*freq, pangle[0] + pangle[1]*freq + pangle[2]*freq*freq);


            /* Convert To Cartesian And Back */
            this->changeUnits(temp_two_point, "ma", "ri");
            this->changeUnits(temp_two_point, "ri", this->dataFormatOutput);
            this->changeUnits(temp_linear, "ma", "ri");
            this->changeUnits(temp_linear, "ri", this->dataFormatOutput);
            this->changeUnits(temp_three_parabola, "ma", "ri");
            this->changeUnits(temp_three_parabola, "ri", this->dataFormatOutput);
            this->changeUnits(temp_four_parabola, "ma", "ri");
            this->changeUnits(temp_four_parabola, "ri", this->dataFormatOutput);

            this->changeUnits(two_point_next, "ma", "ri");
            this->changeUnits(two_point_next, "ri", this->dataFormatOutput);
            this->changeUnits(linear_next, "ma", "ri");
            this->changeUnits(linear_next, "ri", this->dataFormatOutput);
            this->changeUnits(three_parabola_next, "ma", "ri");
            this->changeUnits(three_parabola_next, "ri", this->dataFormatOutput);
            this->changeUnits(four_parabola_next, "ma", "ri");
            this->changeUnits(four_parabola_next, "ri", this->dataFormatOutput);

            this->changeUnits(low, "ma", "ri");
            this->changeUnits(low, "ri", this->dataFormatOutput);
            this->changeUnits(lower, "ma", "ri");
            this->changeUnits(lower, "ri", this->dataFormatOutput);
            this->changeUnits(high, "ma", "ri");
            this->changeUnits(high, "ri", this->dataFormatOutput);
            this->changeUnits(higher, "ma", "ri");
            this->changeUnits(higher, "ri", this->dataFormatOutput);
            this->changeUnits(highest, "ma", "ri");
            this->changeUnits(highest, "ri", this->dataFormatOutput);

			this->twoPointApprox[freq][s_it->first] = temp_two_point;
            this->linearApprox[freq][s_it->first] = temp_linear;
            this->threePointParabola[freq][s_it->first] = temp_three_parabola;
            this->fourPointParabola[freq][s_it->first] = temp_four_parabola;

			/* Next Point Errors */
			realError = (real(high) - real(two_point_next)) / real(high) * 100;
            imagError = (imag(high) - imag(two_point_next)) / imag(high) * 100;
            this->twoPointNextError[freq][s_it->first] = complex<double>(realError, imagError);

			realError = (real(high) - real(linear_next)) / real(high) * 100;
            imagError = (imag(high) - imag(linear_next)) / imag(high) * 100;
            this->linearNextError[freq][s_it->first] = complex<double>(realError, imagError);

			realError = (real(high) - real(three_parabola_next)) / real(high) * 100;
            imagError = (imag(high) - imag(three_parabola_next)) / imag(high) * 100;
			this->threePointNextParabolaError[freq][s_it->first] = complex<double>(realError, imagError);

			realError = (real(high) - real(four_parabola_next)) / real(high) * 100;
            imagError = (imag(high) - imag(four_parabola_next)) / imag(high) * 100;
			this->fourPointNextParabolaError[freq][s_it->first] = complex<double>(realError, imagError);

			/* Select Point */
			this->bestFit(temp_data, temp_two_point, temp_linear, temp_three_parabola, temp_four_parabola, twoPointNextError[freq][s_it->first], \
				linearNextError[freq][s_it->first], threePointNextParabolaError[freq][s_it->first], fourPointNextParabolaError[freq][s_it->first]);

            if(OLD_DEBUG == true){
                cout.unsetf(ios_base::floatfield);
                cout << "------------------------------------------------------------------------" << endl;
                cout << "Freq:\t" << freq << "\tFormat:\t"<< this->dataFormatOutput << endl;
                cout << "------------------------------------------------" << endl;
                cout << s_it->first << "\tLower Freq: " << lower_bound->first << "\tLow Freq: " << low_bound->first << "\tHigh Freq: "  << high_bound->first << "\tHigher Freq: " \
                     << higher_bound->first  << "\tHighest Freq: " << highest_bound->first << endl << fixed << "\tLower data: " << lower << "\tLow data: " << low \
                     << "\tHigh data: " << high << "\tHigher data: " << higher << "\tHighest data: " <<  highest << endl;

                cout.unsetf(ios_base::floatfield);
    			cout << "- Two Point Linear Interpolation -" << endl;
                cout << s_it->first << "\tInterpolation: " << temp_two_point << endl;

    			cout << "- Three Point Linear Interpolation -" << endl;
                cout << s_it->first << "\tInterpolation: " << temp_linear << endl;

                cout << "- Three Point Parabola Interpolation -" << endl;
                cout << s_it->first << "\tInterpolation: " << temp_three_parabola << endl;

                cout << "- Four Point Parabola Interpolation -" << endl;
                cout << s_it->first << "\tInterpolation: " << temp_four_parabola << endl;

                cout << "- Two Point Linear Interpolation: High -" << endl;
				cout << s_it->first << "\tInterpolation: " << two_point_next << endl;
                cout << "Error:\t" << this->twoPointNextError[freq][s_it->first] << endl;

                cout << "- Three Point Linear Interpolation: High -" << endl;
				cout << s_it->first << "\tInterpolation: " << linear_next << endl;
                cout << "Error:\t" << this->linearNextError[freq][s_it->first] << endl;

				cout << "- Three Point Parabola Interpolation: High -" << endl;
				cout << s_it->first << "\tInterpolation: " << three_parabola_next << endl;
                cout << "Error:\t" << this->threePointNextParabolaError[freq][s_it->first] << endl;

                cout << "- Four Point Parabola Interpolation: High -" << endl;
				cout << s_it->first << "\tInterpolation: " << four_parabola_next << endl;
                cout << "Error:\t" << this->fourPointNextParabolaError[freq][s_it->first] << endl;

				cout << "Chosen Curve:\nReal:\t" << this->lowestErrorReal << "\nImag:\t" << this->lowestErrorImag << endl;
            }
        }
		else
            if(OLD_DEBUG == true){
                cout << "------------------------------------------------------------------------" << endl;
                cout << "Freq:\t" << freq << "\tFormat:\t"<< this->dataFormatOutput << endl;
                cout << "------------------------------------------------" << endl;
                cout << s_it->first << "\tInterpolation: " << temp_data << endl;
        }
        data[s_it->first] = temp_data;
        if(s_params == "all")
			++s_it;
        else{
            s_params = s_params.substr(3);
            s_it = this->s_Parameter_Data->find(s_params.substr(0,3));
        }
    }
}
void SXP::bestFit(complex<double> &best, complex<double> data1, complex<double> data2, complex<double> data3, complex<double> data4, \
				  complex<double> twoPoint, complex<double> linear, complex<double> threePoint, complex<double> fourPoint){
    double tempreal, tempimag, temp1, temp2;
    complex<double> temp_twoPoint, temp_linear, temp_threePoint, temp_fourPoint;

    temp1 = abs(complex<double>(real(twoPoint), 0));
    temp2 = abs(complex<double>(imag(twoPoint), 0));
    temp_twoPoint = complex<double>(temp1, temp2);
    temp1 = abs(complex<double>(real(linear), 0));
    temp2 = abs(complex<double>(imag(linear), 0));
    temp_linear = complex<double>(temp1, temp2);
    temp1 = abs(complex<double>(real(threePoint), 0));
    temp2 = abs(complex<double>(imag(threePoint), 0));
    temp_threePoint = complex<double>(temp1, temp2);
    temp1 = abs(complex<double>(real(fourPoint), 0));
    temp2 = abs(complex<double>(imag(fourPoint), 0));
    temp_fourPoint = complex<double>(temp1, temp2);

    if(real(temp_twoPoint) <= real(temp_linear) && real(temp_twoPoint) <= real(temp_threePoint) && real(temp_twoPoint) <= real(temp_fourPoint)){
        tempreal = real(data1);
		this->lowestErrorReal = "Two Point Linear";
	}
	else if(real(temp_linear) <= real(temp_threePoint) && real(temp_linear) <= real(temp_fourPoint)){
		tempreal = real(data2);
		this->lowestErrorReal = "Three Point Linear";
	}
	else if(real(temp_threePoint) <= real(temp_fourPoint)){
		tempreal = real(data3);
		this->lowestErrorReal = "Three Point Parabola";
	}
	else{
		tempreal = real(data4);
		this->lowestErrorReal = "Four Point Parabola";
	}
    if(imag(temp_twoPoint) <= imag(temp_linear) && imag(temp_twoPoint) <= imag(temp_threePoint) && imag(temp_twoPoint) <= imag(temp_fourPoint)){
        tempimag = imag(data1);
		this->lowestErrorImag = "Two Point Linear";
	}
	else if(imag(temp_linear) <= imag(temp_threePoint) && imag(temp_linear) <= imag(temp_fourPoint)){
		tempimag = imag(data2);
		this->lowestErrorImag = "Three Point Linear";
	}
	else if(imag(temp_threePoint) <= imag(temp_fourPoint)){
		tempimag = imag(data3);
		this->lowestErrorImag = "Three Point Parabola";
	}
	else{
		tempimag = imag(data4);
		this->lowestErrorImag = "Four Point Parabola";
	}
    best = complex<double>(tempreal, tempimag);
}
void SXP::S_Test(map<double, map<string, complex<double> > > &data, string s_params, int mode, int spread, int quantity){
    /* Removes Certain Frequencies To Show Interpolation Accuracy */
    map<string, map<double, complex<double> > >::iterator s_it;
    map<double, complex<double> >::iterator f_it;
    map<string, map<double, complex<double> > > temp;
    map<string, complex<double> > temp_data;
    vector<double> freqs, tempvector;
    int j, k;

    s_it = this->s_Parameter_Data->begin();
    f_it = s_it->second.begin();
    temp = *this->s_Parameter_Data;
    j = 0;

    if(mode != 1 && mode != 0 && mode != 2 && mode != 3){
        cout << "Mode Error: Invalid Mode" << endl;
        return;
    }
    else if(spread < 1){
        cout << "Spread Error: Spread Too Small" << endl;
        return;
    }
    else if(quantity < 1){
        cout << "Quantity Error: Quantity Too Small" << endl;
    }
    data.clear();
    /* Gather Frequencies */
    while(f_it != s_it->second.end()){
        if(f_it != s_it->second.end())
            freqs.push_back(f_it->first);
        for(int k = 0; k < spread; ++k){
            if(f_it != s_it->second.end() && (mode == 1 || k == 0))
               ++f_it;
            else
                break;
        }
    }
    if(mode == 1)
        j = (2 + spread - 1)/spread;
    else if(mode == 2){
        for(int count = 1; count < freqs.size() - 1; count+=spread)
            tempvector.push_back((freqs[count + 1] - freqs[count])/2 + freqs[count]);
        freqs = tempvector;
    }
    else if(mode == 3){
        for(int count = 1; count < freqs.size() - 1; count+=spread){
            if(count > 1)
                tempvector.push_back(freqs[count]);
            tempvector.push_back((freqs[count + 1] - freqs[count])/2 + freqs[count]);
        }
        freqs = tempvector;
    }
    for ( ; j < freqs.size(); ++j)
    {
        cout << j << endl;
        if(mode == 1 && double(s_it->second.size()) - (j * spread) - quantity < 3.0)
            break;
        else if(mode == 2 && double(s_it->second.size()) - (j * spread) < 4.0)
            break;
        else if(mode == 3 && double(s_it->second.size()) - j * spread / 2 - j % 2 * (1 + (2 * spread - 2)/spread) - quantity < 4.0)
            break;
        if(mode == 1 || mode == 3){
            for ( ; s_it != this->s_Parameter_Data->end(); ++s_it){
                if(mode == 3 && j % 2 == 0)
                    k = 1;
                else
                    k = 0;
                for ( ; k < quantity; ++k){
                    f_it = s_it->second.lower_bound(freqs[j]);
                    s_it->second.erase(f_it);
                }
            }
        }

        temp_data.clear();
        this->S(temp_data, freqs[j], s_params);
        data[freqs[j]] = temp_data;
        if(mode == 1 || mode == 3){
            *this->s_Parameter_Data = temp;
            s_it = this->s_Parameter_Data->begin();
        }
    }
}
void SXP::S_Algorithm_Test(string s_params, int spread, int quantity, int mode){
    /* Automatic Approx */
    map<double, map<string, complex<double> > > autoReal, autoApprox;
    map<string, map<double, complex<double> > > actualData, approxData, twoPointData, threePointData, parabolaData, fourParabolaData;
    map<double, map<string, complex<double> > >::iterator it_real, it_approx, it_two_point, it_linear, it_two_point_next, it_linear_next, \
		it_three_parabola, it_four_parabola, it_three_parabola_next, it_four_parabola_next;
    map<string, complex<double> > approx_error, two_point_error, linear_error, three_parabola_error, four_parabola_error;

    this->twoPointApprox.clear();
	this->linearApprox.clear();
	this->threePointParabola.clear();
	this->fourPointParabola.clear();
	this->twoPointNextError.clear();
	this->linearNextError.clear();
	this->threePointNextParabolaError.clear();
	this->fourPointNextParabolaError.clear();

    if(mode == 0){
        cout << "S Algorithm Test Error: Invalid Mode" << endl;
        return;
    }

    this->S_Test(autoReal, s_params, 0, 1, 1);
    this->S_Test(autoApprox, s_params, mode, spread, quantity);

    cout << endl << endl;

    if(autoReal.size() == 0 || autoApprox.size() == 0){
        cout << "Empty S_Test Data" << endl;
        return;
    }
    if(autoApprox.size() != this->linearApprox.size() || autoApprox.size() != twoPointApprox.size() || autoApprox.size() != twoPointNextError.size() || \
       autoApprox.size() != linearNextError.size() || autoApprox.size() != threePointParabola.size() || autoApprox.size() != this->fourPointParabola.size() || \
       autoApprox.size() != this->fourPointNextParabolaError.size() || (mode == 0 && autoApprox.size() != autoReal.size())){
        cout << "Size Inconsistency" << endl;
        if(OLD_DEBUG == true){
            cout << "autoReal: " << autoReal.size() << endl;
            cout << "autoApprox: " << autoApprox.size() << endl;
			cout << "twoPointApprox: " << twoPointApprox.size() << endl;
            cout << "linearApprox: " << this->linearApprox.size() << endl;
            cout << "twoPointNextError: " << this->twoPointNextError.size() << endl;
            cout << "linearNextError: " << this->linearNextError.size() << endl;
            cout << "threePointParabola: " << this->threePointParabola.size() << endl;
            cout << "threePointParabolaError: " << this->threePointNextParabolaError.size() << endl;
            cout << "fourPointParabola: " << this->fourPointParabola.size() << endl;
            cout << "fourPointNextParabolaError: " << this->fourPointNextParabolaError.size() << endl;
        }
        return;
    }

	it_real = autoReal.begin();												/* All Data Points */
    it_approx = autoApprox.begin();											/* Actual Interpolation */
	it_two_point = this->twoPointApprox.begin();							/* Two Point Interpolation */
    it_linear = this->linearApprox.begin(); 								/* Three Point Linear Interpolation */
	it_three_parabola = this->threePointParabola.begin();					/* Three Point Parabolic Interpolation */
    it_four_parabola = this->fourPointParabola.begin();						/* Four Point Parabolic Interpolation */
    it_two_point_next = this->twoPointNextError.begin(); 					/* Two Point On Closest Point */
    it_linear_next = this->linearNextError.begin();							/* Three Point On Closest Point */
    it_three_parabola_next = this->threePointNextParabolaError.begin(); 	/* Three Point Parabola On Closest Point */
    it_four_parabola_next = this->fourPointNextParabolaError.begin();		/* Four Point Parabola on Closest Point */

    cout << "Freq[" << this->freqUnitsOutput << "]\t";
    for(map<string, complex<double> >::iterator it = it_real->second.begin(); it != it_real->second.end(); ++it){
        if(this->numPorts == 2 && (it->first == "S21" || it->first == "S12")){
            if(it->first == "S12")
                cout << "S21\t";
            else
                cout << "S12\t";
        }
        else
            cout << it->first << "\t";
    }
    cout << endl;

	/* Prepare Data To Be Saved */
    this->flipMap(actualData, autoReal);
	this->flipMap(approxData, autoApprox);
    this->flipMap(twoPointData, this->twoPointApprox);
    this->flipMap(threePointData, this->linearApprox);
    this->flipMap(parabolaData, this->threePointParabola);
    this->flipMap(fourParabolaData, this->fourPointParabola);

    this->saveToFile(this->inputPath, this->inputFile + "_Original", actualData, 2, false);
	this->saveToFile(this->inputPath, this->inputFile + "_Approx", approxData, 2, false);
    this->saveToFile(this->inputPath, this->inputFile  + "_twoPoint", twoPointData, 2, false);
    this->saveToFile(this->inputPath, this->inputFile + "_threePoint", threePointData, 2, false);
    this->saveToFile(this->inputPath, this->inputFile + "_parabola", parabolaData, 2, false);
    this->saveToFile(this->inputPath, this->inputFile + "_fourParabola", fourParabolaData, 2, false);

    while(it_approx != autoApprox.end()){
        while(it_real->first < it_approx->first)
            ++it_real;
        if(it_approx->first == it_real->first) {
			this->approxError(approx_error, it_real->second, it_approx->second);					/* Approx Error */
            this->approxError(two_point_error, it_real->second, it_two_point->second);				/* Two Point Error */
            this->approxError(linear_error, it_real->second, it_linear->second);					/* Three Point Error */
            this->approxError(three_parabola_error, it_real->second, it_three_parabola->second);	/* Parabola Error */
            this->approxError(four_parabola_error, it_real->second, it_four_parabola->second);		/* Four Parabola Error */

			cout << "- Approx Error -" << endl;
			this->write(approx_error, it_real->first);

            cout << "- Two Point Interpolation Error -" << endl;
            this->write(two_point_error, it_real->first);

            cout << "- Three Point Least Squares Algorithm Error -" << endl;
            this->write(linear_error, it_real->first);

            cout << "- Three Point Parabola Least Squares Error-" << endl;
            this->write(three_parabola_error, it_real->first);

            cout << "- Four Point Parabola Least Squares Error -" << endl;
            this->write(four_parabola_error, it_real->first);
        }
        cout << "- Two Point Algorithm Check -" << endl;
        this->write(it_two_point_next->second, it_two_point_next->first);

        cout << "- Three Point Algorithm Check -" << endl;
        this->write(it_linear_next->second, it_two_point_next->first);

        cout << "- Three Point Parabola Algorithm Check -" << endl;
        this->write(it_three_parabola_next->second, it_two_point_next->first);

        cout << "- Four Point Parabola Algorithm Check -" << endl;
        this->write(it_four_parabola_next->second, it_two_point_next->first);

        if(it_approx->first == it_real->first){
            this->write_best(two_point_error, linear_error, three_parabola_error, four_parabola_error, it_two_point_next->second, \
				it_linear_next->second, it_three_parabola_next->second, it_four_parabola_next->second, it_two_point_next->first);
            ++it_real;
        }
        else{
            this->write_best(it_two_point_next->second, it_linear_next->second, it_three_parabola_next->second, \
                             it_four_parabola_next->second, it_two_point_next->first);
        }
        cout << "-----------------------------------------------------------------------------------------------" << endl;

        ++it_approx;
		++it_two_point;
        ++it_linear;
		++it_three_parabola;
		++it_four_parabola;
        ++it_two_point_next;
        ++it_linear_next;
        ++it_three_parabola_next;
        ++it_four_parabola_next;
    }
}
void SXP::write(map<string, complex<double> > data, double frequency){

    cout << fixed;
    cout << frequency << "\t";
    for(auto it = data.begin(); it!= data.end(); ++it)
        cout << real(it->second) << "\t" << imag(it->second) << "\t";

    cout << endl;
    cout.unsetf(ios_base::floatfield);
}
void SXP::write_best(map<string, complex<double> > data1, map<string, complex<double> > data2, map<string, complex<double> > data3, \
                     map<string, complex<double> > data4, map<string, complex<double> > data5, map<string, complex<double> > data6, \
                     map<string, complex<double> > data7, map<string, complex<double> > data8, double frequency){
    map<string, complex<double> >::iterator it1, it2, it3, it4;
    complex<double> tempcomplex1, tempcomplex2, tempcomplex3, tempcomplex4;
    vector<int> verify;
    double temp1, temp2;
    int count = 0;

    it1 = data1.begin();
    it2 = data2.begin();
    it3 = data3.begin();
    it4 = data4.begin();

    if(data1.size() != data2.size() || data1.size() != data3.size() || data1.size() != data4.size() || data1.size() != data5.size() || \
       data1.size() != data6.size() || data1.size() != data7.size() || data1.size() != data8.size()){
        cout << "Data Shape Mismatch" << endl;
        return;
    }

    cout << "- 2: Two Point Interpolation\t 3L: Three Point Linear Squares\t 3P: Three Point Parabolic squares\t 4P: Four Point Parabolic squares -" << endl;
    cout << "- Best -" << endl;
    cout << fixed << frequency << "\t";
    while(it1 != data1.end()){
        temp1 = abs(complex<double>(real(it1->second), 0));
        temp2 = abs(complex<double>(imag(it1->second), 0));
        tempcomplex1 = complex<double>(temp1, temp2);
        temp1 = abs(complex<double>(real(it2->second), 0));
        temp2 = abs(complex<double>(imag(it2->second), 0));
        tempcomplex2 = complex<double>(temp1, temp2);
        temp1 = abs(complex<double>(real(it3->second), 0));
        temp2 = abs(complex<double>(imag(it3->second), 0));
        tempcomplex3 = complex<double>(temp1, temp2);
        temp1 = abs(complex<double>(real(it4->second), 0));
        temp2 = abs(complex<double>(imag(it4->second), 0));
        tempcomplex4 = complex<double>(temp1, temp2);

        if(real(tempcomplex1) <= real(tempcomplex2) && real(tempcomplex1) <= real(tempcomplex3) && real(tempcomplex1) <= real(tempcomplex4)){
            cout << "2\t";
            verify.push_back(0);
        }
        else if(real(tempcomplex2) <= real(tempcomplex3) && real(tempcomplex2) <= real(tempcomplex4)){
            cout << "3L\t";
            verify.push_back(1);
        }
        else if(real(tempcomplex3) <= real(tempcomplex4)){
            cout << "3P\t";
            verify.push_back(2);
        }
        else{
            cout << "4P\t";
            verify.push_back(3);
        }
        if(imag(tempcomplex1) <= imag(tempcomplex2) && imag(tempcomplex1) <= imag(tempcomplex3) && imag(tempcomplex1) <= imag(tempcomplex4)){
            cout << "2\t";
            verify.push_back(0);
        }
        else if(imag(tempcomplex2) <= imag(tempcomplex3) && imag(tempcomplex2) <= imag(tempcomplex4)){
            cout << "3L\t";
            verify.push_back(1);
        }
        else if(imag(tempcomplex3) <= imag(tempcomplex4)){
            cout << "3P\t";
            verify.push_back(2);
        }
        else{
            cout << "4P\t";
            verify.push_back(3);
        }

        ++it1;
        ++it2;
        ++it3;
        ++it4;
    }
    cout << endl;

    it1 = data5.begin();
    it2 = data6.begin();
    it3 = data7.begin();
    it4 = data8.begin();

    cout << "- Chosen -" << endl;
    cout  << frequency << "\t";
    while(it1 != data5.end()){
        temp1 = abs(complex<double>(real(it1->second), 0));
        temp2 = abs(complex<double>(imag(it1->second), 0));
        tempcomplex1 = complex<double>(temp1, temp2);
        temp1 = abs(complex<double>(real(it2->second), 0));
        temp2 = abs(complex<double>(imag(it2->second), 0));
        tempcomplex2 = complex<double>(temp1, temp2);
        temp1 = abs(complex<double>(real(it3->second), 0));
        temp2 = abs(complex<double>(imag(it3->second), 0));
        tempcomplex3 = complex<double>(temp1, temp2);
        temp1 = abs(complex<double>(real(it4->second), 0));
        temp2 = abs(complex<double>(imag(it4->second), 0));
        tempcomplex4 = complex<double>(temp1, temp2);

        if(real(tempcomplex1) <= real(tempcomplex2) && real(tempcomplex1) <= real(tempcomplex3) && real(tempcomplex1) <= real(tempcomplex4)){
            if(verify[count] == 0)
                cout << "2\t";
            else
                cout << "-2-\t";
        }
        else if(real(tempcomplex2) <= real(tempcomplex3) && real(tempcomplex2) <= real(tempcomplex4)){
            if(verify[count] == 1)
                cout << "3L\t";
            else
                cout << "-3L-\t";
        }
        else if(real(tempcomplex3) <= real(tempcomplex4)){
            if(verify[count] == 2)
                cout << "3P\t";
            else
                cout << "-3P-\t";
        }
        else{
            if(verify[count] == 3)
                cout << "4P\t";
            else
                cout << "-4P-\t";
        }
        ++count;
        if(imag(tempcomplex1) <= imag(tempcomplex2) && imag(tempcomplex1) <= imag(tempcomplex3) && imag(tempcomplex1) <= imag(tempcomplex4)){
            if(verify[count] == 0)
                cout << "2\t";
            else
                cout << "-2-\t";
        }
        else if(imag(tempcomplex2) <= imag(tempcomplex3) && imag(tempcomplex2) <= imag(tempcomplex4)){
            if(verify[count] == 1)
                cout << "3L\t";
            else
                cout << "-3L-\t";
        }
        else if(imag(tempcomplex3) <= imag(tempcomplex4)){
            if(verify[count] == 2)
                cout << "3P\t";
            else
                cout << "-3P-\t";
        }
        else{
            if(verify[count] == 3)
                cout << "4P\t";
            else
                cout << "-4P-\t";
        }

        ++it1;
        ++it2;
        ++it3;
        ++it4;
        ++count;
    }
    cout << endl;
    cout.unsetf(ios_base::floatfield);
}
void SXP::write_best(map<string, complex<double> > data1, map<string, complex<double> > data2, map<string, complex<double> > data3, \
                     map<string, complex<double> > data4, double frequency){
    map<string, complex<double> >::iterator it1, it2, it3, it4;
    complex<double> tempcomplex1, tempcomplex2, tempcomplex3, tempcomplex4;
    double temp1, temp2;

    it1 = data1.begin();
    it2 = data2.begin();
    it3 = data3.begin();
    it4 = data4.begin();

    if(data1.size() != data2.size() || data1.size() != data3.size() || data1.size() != data4.size()){
        cout << "Data Shape Mismatch" << endl;
        return;
    }

    cout << "- 2: Two Point Interpolation\t 3L: Three Point Linear Squares\t 3P: Three Point Parabolic squares\t 4P: Four Point Parabolic squares -" << endl;
    cout << "- Chosen -" << endl;
    cout << fixed << frequency << "\t";
    while(it1 != data1.end()){
        temp1 = abs(complex<double>(real(it1->second), 0));
        temp2 = abs(complex<double>(imag(it1->second), 0));
        tempcomplex1 = complex<double>(temp1, temp2);
        temp1 = abs(complex<double>(real(it2->second), 0));
        temp2 = abs(complex<double>(imag(it2->second), 0));
        tempcomplex2 = complex<double>(temp1, temp2);
        temp1 = abs(complex<double>(real(it3->second), 0));
        temp2 = abs(complex<double>(imag(it3->second), 0));
        tempcomplex3 = complex<double>(temp1, temp2);
        temp1 = abs(complex<double>(real(it4->second), 0));
        temp2 = abs(complex<double>(imag(it4->second), 0));
        tempcomplex4 = complex<double>(temp1, temp2);

        if(real(tempcomplex1) <= real(tempcomplex2) && real(tempcomplex1) <= real(tempcomplex3) && real(tempcomplex1) <= real(tempcomplex4))
            cout << "2\t";
        else if(real(tempcomplex2) <= real(tempcomplex3) && real(tempcomplex2) <= real(tempcomplex4))
            cout << "3L\t";
        else if(real(tempcomplex3) <= real(tempcomplex4))
            cout << "3P\t";
        else
            cout << "4P\t";

        if(imag(tempcomplex1) <= imag(tempcomplex2) && imag(tempcomplex1) <= imag(tempcomplex3) && imag(tempcomplex1) <= imag(tempcomplex4))
            cout << "2\t";
        else if(imag(tempcomplex2) <= imag(tempcomplex3) && imag(tempcomplex2) <= imag(tempcomplex4))
            cout << "3L\t";
        else if(imag(tempcomplex3) <= imag(tempcomplex4))
            cout << "3P\t";
        else
            cout << "4P\t";

        ++it1;
        ++it2;
        ++it3;
        ++it4;
    }
    cout << endl;
    cout.unsetf(ios_base::floatfield);
}
void SXP::freq_dict(string freq, double &value){
	/* Adjusts Frequency Based On Units */
	transform(freq.begin(), freq.end(), freq.begin(), ::tolower);

	if(freq.at(0) == 'k')
		value = 1e3;
	else if(freq.at(0) == 'm')
		value = 1e6;
	else if(freq.at(0) == 'g')
		value = 1e9;
	else if(freq.at(0) == 'h')
		value = 1.0;
	else{
        if(OLD_DEBUG == true)
            cout << "Freq_Dict Error: Invalid Frequency Units" << endl;
        else
            cout << "Invalid Frequency Units" << endl;
		return;
	}
}
void SXP::freqs(vector<double> &freq, string units){
	/* Returns Vector Array Of Frequencies */
	double freqmult, unitmult, mult;

	if(string("ghz mhz khz").find(units) == string::npos){
        if(OLD_DEBUG == true)
            cout << "Freqs: Units Error" << endl;
        else
            cout << "Invalid Frequency Units" << endl;
		return;
	}
	if(units.empty() == true)
		units = this->freqUnits;

	this->freqUnitsOutput = units;
	this->freq_dict(this->freqUnits, freqmult);
	this->freq_dict(units, unitmult);
	mult = freqmult / unitmult;

    if(this->raw_Data.size() != 0)
    	for(unsigned int count = 0; count < this->raw_Data.size(); ++count)
            freq.push_back(this->raw_Data[count][0] * mult);

    else if(this->s_Parameter_Data->size() != 0)
        for(map<double, complex<double> >::iterator it = this->s_Parameter_Data->begin()->second.begin(); it != this->s_Parameter_Data->begin()->second.end(); ++it)
            freq.push_back(it->first);
    else{
        if(OLD_DEBUG == true)
            cout << "Freqs Error: No Data Present" << endl;
        return;
    }
}
void SXP::saveToFile(string path, string ffile, map<string, map<double, complex<double> > > data, int format, bool print){
	/* Saves Input Map Data To .txt File */
	ofstream output;
    stringstream ports;

    if(data.size() == 0){
        if(OLD_DEBUG == true)
            cout << "saveToFile Error: Empty Data" << endl;
        return;
    }
    else if(format != 1 && format != 2){
        if(OLD_DEBUG == true)
            cout << "saveToFile Error: Invalid Output Format" << endl;
        return;
    }

	map<string, map<double, complex<double> > >::iterator it = data.begin();
	map<double, complex<double> >::iterator it2 = it->second.begin();

    ports << this->numPorts;
	if(format == 1){
        this->outputFile = (path + ffile.substr(0, ffile.rfind(".")) + "_" + ffile.substr(ffile.rfind(".") + 1, ffile.size() - 1) + "_S_Data.s" + ports.str() + "p");
	}
	else if(format == 2){
        this->outputFile = (path + ffile.substr(0, ffile.rfind(".")) + "_" + ffile.substr(ffile.rfind(".") + 1, ffile.size() - 1) + "_S_Data_Complex.s" + ports.str() + "p");
	}
	else{
        if(OLD_DEBUG == true)
            cout << "Output format Error: Expected 1 or 2" << endl;
		return;
	}
	output.open(this->outputFile.c_str());
	if(!output.is_open()){
		cout << "Cannot create output file, please try again" << endl;
		return;
	}
	transform(this->freqUnitsOutput.begin(), this->freqUnitsOutput.end(), this->freqUnitsOutput.begin(), ::toupper);
	transform(this->dataFormatOutput.begin(), this->dataFormatOutput.end(), this->dataFormatOutput.begin(), ::toupper);

	transform(this->freqUnitsOutput.begin() + 1, this->freqUnitsOutput.end(), this->freqUnitsOutput.begin() + 1, ::tolower);
	output << "!Freq[" << this->freqUnitsOutput << "]";

	for ( ; it != data.end(); ++it){
        if(this->numPorts == 2 && (it->first == "S21" || it->first == "S12")){
            if(it->first == "S12")
				output << "\tS21";
            else
				output << "\tS12";
        }
        else
			output << "\t" << it->first;
    }
		//output << "\t" << it->first;

	output << endl;
	if(format == 2)
		output << "!Complex" << endl;
	it = data.begin();

	output  << "# S " << this->freqUnitsOutput << " " << this->dataFormatOutput << " R 50" << endl;
    for ( ; it2 != it->second.end(); ++it2){
        output.unsetf(ios_base::floatfield);
		output << it2->first << "\t";
		for ( ; it != data.end(); ++it){
            if(this->numPorts == 2 && (it->first == "S21" || it->first == "S12")){
                if(it->first == "S12"){
                    output << fixed << real(data["S21"][it2->first])<< "\t";
                    if(format == 2)
                        output<< imag(data["S21"][it2->first]) << "\t";
                }
                else{
                    output << fixed << real(data["S12"][it2->first])<< "\t";
                    if(format == 2)
                        output << imag(data["S12"][it2->first]) << "\t";
                }
            }
            else{
				output << fixed << real(it->second[it2->first]) << "\t";
                if(format == 2)
                    output << imag(it->second[it2->first]) << "\t";
            }
			/*if(format == 1){
				output << fixed << real(it->second[it2->first]) << "\t";
				output.unsetf(ios_base::floatfield);
			}
			else if(format == 2)
				output << fixed << real(it->second[it2->first]) << "\t" << imag(it->second[it2->first]) << "\t"; output.unsetf(ios_base::floatfield);*/
		}
		it = data.begin();
		output << endl;
	}
	output.close();
	if(print == true)
		this->write();
}
void SXP::write(){
	/* Prints File */
    string print;
    ifstream file;

    file.open(this->outputFile.c_str());
    while(!file.eof()){
        getline(file, print);
        cout << print << endl;
    }
}

void SXP::s_Data(string path, string ffile, string s_params, string format, string freq_units, int fformat, bool print){
	//fformat == 1 -- Magnitude
	//fformat == 2 -- Magnitude / Angle
	map<string, map<double, complex<double > > > temp;

	this->parse_in(path + ffile);
	this->S(temp, s_params, format, freq_units);
	this->saveToFile(path, ffile, temp, fformat, print);
	this->raw_Data.clear();
}

void SXP::approxError(map<string, complex<double> > &error, map<string, complex<double> > real_map, map<string, complex<double> > approx_map){
    double temp1, temp2, temp3, temp4;

    if(real_map.size() != approx_map.size()){
        cout << "approxError: Input Shape Mismatch" << endl;
        return;
    }
    if(real_map.size() == 0){
        if(OLD_DEBUG == true)
            cout << "approxError: Empty Data Arrays" << endl;
        return;
    }
    map<string, complex<double> >::iterator approx_it = approx_map.begin();
    for (auto real_it = real_map.begin() ; real_it != real_map.end(); ++real_it){
        /* Find Absolute value */
        temp1 = abs(complex<double>(real(real_it->second), 0));
        temp2 = abs(complex<double>(real(approx_it->second), 0));
        temp3 = abs(complex<double>(imag(real_it->second), 0));
        temp4 = abs(complex<double>(imag(approx_it->second), 0));

		/* Find Difference */
        temp2 = temp1 - temp2;
        temp4 = temp3 - temp4;

		/* Find Absolute of Difference */
        temp2 = abs(complex<double>(temp2, 0));
        temp4 = abs(complex<double>(temp4, 0));

		/* Find % */
        error[real_it->first] = complex<double>(temp2/temp1 * 100, temp4/temp3 * 100);
        ++approx_it;
    }
}
void SXP::phaseUnwrap(map<double, complex<double> > &out_map, map<double, complex<double> > in_map, double start_freq, double stop_freq){
    /* Corrects Degree phase angles in vector in multiple of 360 degrees */
    const int TURN = 360;
    int k, phaseSign;
    double phaseDelta;
	map<double, complex<double> >::iterator it, it2;
	map<double, complex<double> >::key_compare stop_comp;

	if(start_freq == 0)
		start_freq = in_map.begin()->first;
	if(stop_freq == 0)
		stop_freq = in_map.rbegin()->first;
	stop_comp = in_map.key_comp();
	it = in_map.find(start_freq);
	it2 = it;
    k = 0;

    out_map[it->first] = in_map[it->first];
	while(stop_comp(it2->first, stop_freq)){
        ++it2;
        phaseDelta = imag(it2->second) - imag(it->second);
        if(imag(it->second) < imag(it2->second))
            phaseSign = 1;
        else
            phaseSign = -1;
        if(phaseSign*phaseDelta > 180)
            k = k - phaseSign;
		out_map[it2->first] = complex<double>(real(it2->second), imag(it2->second) + TURN * k);
        //out_angle.push_back(in_angle[count] + TURN * k);
		++it;
    }
}
void SXP::sum(double &sum, vector<double> data){
    /* Returns Sum of Vector */
    sum = 0;
    for(int count = 0; count < data.size(); ++count)
        sum = sum + data[count];
}
void SXP::dotProduct(double &dotP, vector<double> dataX, vector<double> dataY){
    /* Returns Dot Product of Vector */
    dotP = 0;
    if(dataX.size() != dataY.size()){
        cout << "dotProduct Error: Data Size Mismatch" << endl;
        return;
    }
    for(int count = 0; count < dataX.size(); ++count)
        dotP = dotP + dataX[count] * dataY[count];
}
void SXP::linearFit(complex<double> &mag_eq, complex<double> &angle_eq, map<double, complex<double> > in_map){
    /* Calculates Best Linear Fit Based On A Least Squares Algorithm */
    const int points = in_map.size();
    vector<double> freqs, real_data, imag_data;
    double dotFreqReal, dotFreqFreq, dotFreqImag, sumFreq, sumReal, sumImag, resultX, resultY;

    for(map<double, complex<double> >::iterator it = in_map.begin(); it != in_map.end(); ++it){
        freqs.push_back(it->first);
        real_data.push_back(real(it->second));
        imag_data.push_back(imag(it->second));
    }

    this->dotProduct(dotFreqReal, freqs, real_data);
    this->dotProduct(dotFreqFreq, freqs, freqs);
    this->dotProduct(dotFreqImag, freqs, imag_data);

    this->sum(sumFreq, freqs);
    this->sum(sumReal, real_data);
    this->sum(sumImag, imag_data);

    /* Magnitude Calculation */
    resultX = ((points * dotFreqReal) - (sumFreq * sumReal)) / ((points * dotFreqFreq) - (sumFreq * sumFreq));
    resultY = ((sumReal * dotFreqFreq) - (sumFreq * dotFreqReal)) / ((points * dotFreqFreq) - (sumFreq * sumFreq));
    mag_eq = complex<double>(resultX, resultY);

    /* Angle Calculation */
    resultX = ((points * dotFreqImag) - (sumFreq * sumImag)) / ((points * dotFreqFreq) - (sumFreq * sumFreq));
    resultY = ((sumImag * dotFreqFreq) - (sumFreq * dotFreqImag)) / ((points * dotFreqFreq) - (sumFreq * sumFreq));
    angle_eq = complex<double>(resultX, resultY);
}
void SXP::flipMap(map<string, map<double, complex<double> > > &data, map<double, map<string, complex<double> > > in_data){
    map<double, map<string, complex<double> > >::iterator it;
    map<string, complex<double> >::iterator it2;

    it = in_data.begin();

    for ( ; it != in_data.end(); ++it){
        it2 = it->second.begin();
        for ( ; it2 != it->second.end(); ++it2)
            data[it2->first][it->first] = it2->second;
    }
}
void SXP::triProduct(double &triP, vector<double> data1, vector<double> data2, vector<double> data3){
    triP = 0;

    if(data1.size() != data2.size() || data1.size() != data3.size()){
        cout << "dotProduct Error: Data Size Mismatch" << endl;
        return;
    }
    for(int count = 0; count < data1.size(); ++count)
        triP = triP + data1[count] * data2[count] * data3[count];
}
void SXP::quadProduct(double &quadP, vector<double> data1, vector<double> data2, vector<double> data3, vector<double> data4){
    quadP = 0;

    if(data1.size() != data2.size() || data1.size() != data3.size() || data1.size() != data4.size()){
        cout << "dotProduct Error: Data Size Mismatch" << endl;
        return;
    }
    for(int count = 0; count < data1.size(); ++count)
        quadP = quadP + data1[count] * data2[count] * data3[count] * data4[count];
}
void SXP::gauss(vector<vector<double> > &in_data){
    /* Gaussian Elimination With Back Substitution */
    const int SIZE = in_data.size();
    int i, j, k, max;
    double temp;

    for(int count = 1; count < SIZE; ++count)
        if(in_data[0].size() != in_data[count].size()){
            cout << "Row Mismatch" << endl;
            return;
        }

    for(i = 0; i < SIZE; ++i){
        max = i;
        for(j = i + 1; j < SIZE; ++j)
            if(in_data[j][i] > in_data[max][i])
                max = j;

        for(j = 0; j < SIZE + 1; ++j){
            temp = in_data[max][j];
            in_data[max][j] = in_data[i][j];
            in_data[i][j] = temp;
        }

        for(j = SIZE; j >= i; --j)
            for(k = i + 1; k < SIZE; ++k)
                in_data[k][j] -= in_data[k][i]/in_data[i][i] * in_data[i][j];
    }

    for(i = SIZE - 1; i >= 0; --i){
        in_data[i][SIZE] = in_data[i][SIZE]/in_data[i][i];
        in_data[i][i] = 1;
        for(j = i- 1; j >= 0; --j){
            in_data[j][SIZE] -= in_data[j][i] * in_data[i][SIZE];
            in_data[j][i] = 0;
        }
    }
}
void SXP::parabolaFit(vector<double> &mag_eq, vector<double> &angle_eq, map<double, complex<double> > in_map){
    const int points = in_map.size();
    double sumX, sumYReal, sumYImag, sumXX, sumXYReal, sumXYImag, sumXXX, sumXXYReal, sumXXYImag, sumXXXX, tempError;
    vector<double> freqs, real_data, imag_data, tempGauss(4);
    vector<vector<double> > gaussData(3);

    for(map<double, complex<double> >::iterator it = in_map.begin(); it != in_map.end(); ++it){
        freqs.push_back(it->first);
        real_data.push_back(real(it->second));
        imag_data.push_back(imag(it->second));
    }
    mag_eq.resize(3);
    angle_eq.resize(3);

    this->sum(sumX, freqs);
    this->sum(sumYReal, real_data);
    this->sum(sumYImag, imag_data);

    this->dotProduct(sumXX, freqs, freqs);
    this->dotProduct(sumXYReal, freqs, real_data);
    this->dotProduct(sumXYImag, freqs, imag_data);

    this->triProduct(sumXXX, freqs, freqs, freqs);
    this->triProduct(sumXXYReal, freqs, freqs, real_data);
    this->triProduct(sumXXYImag, freqs, freqs, imag_data);

    this->quadProduct(sumXXXX, freqs, freqs, freqs, freqs);

    /* Magnitude Calculation */
    tempGauss[0] = points;
    tempGauss[1] = sumX;
    tempGauss[2] = sumXX;
    tempGauss[3] = sumYReal;
    gaussData[0] = tempGauss;

    tempGauss[0] = sumX;
    tempGauss[1] = sumXX;
    tempGauss[2] = sumXXX;
    tempGauss[3] = sumXYReal;
    gaussData[1] = tempGauss;

    tempGauss[0] = sumXX;
    tempGauss[1] = sumXXX;
    tempGauss[2] = sumXXXX;
    tempGauss[3] = sumXXYReal;
    gaussData[2] = tempGauss;

    this->gauss(gaussData);
    mag_eq[0] = gaussData[0][3];
    mag_eq[1] = gaussData[1][3];
    mag_eq[2] = gaussData[2][3];

    /* Angle Calculation */
    tempGauss[0] = points;
    tempGauss[1] = sumX;
    tempGauss[2] = sumXX;
    tempGauss[3] = sumYImag;
    gaussData[0] = tempGauss;

    tempGauss[0] = sumX;
    tempGauss[1] = sumXX;
    tempGauss[2] = sumXXX;
    tempGauss[3] = sumXYImag;
    gaussData[1] = tempGauss;

    tempGauss[0] = sumXX;
    tempGauss[1] = sumXXX;
    tempGauss[2] = sumXXXX;
    tempGauss[3] = sumXXYImag;
    gaussData[2] = tempGauss;

    this->gauss(gaussData);
    angle_eq[0] = gaussData[0][3];
    angle_eq[1] = gaussData[1][3];
    angle_eq[2] = gaussData[2][3];
}

