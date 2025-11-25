#include "Unison_SXP.h"

using namespace std;


USXP::USXP(IntS numPorts): SXP(int(numPorts)){}

void USXP::parse_in(StringS path, StringS ffile, StringS s_params, StringS format, StringS funits){
    SXP::parse_in(string(path), string(ffile), string(s_params), string(format), string(funits));
}
void USXP::parse_data(FloatS2D s_data, StringS s_params, StringS format, StringS funits, StringS newFormat, StringS newUnits){
    /* Parse In FloatS2D Data */
	map<string, map<double, complex<double > > > map_data;

	this->FloatS2DToMap(map_data, s_data);
	SXP::parse_data(map_data, string(s_params), string(format), string(funits), string(newFormat), string(newUnits));
}
void USXP::parse_data(FloatS1D &s_data, FloatS1D data, StringS s_params, StringS format, StringS freq_units, StringS newFormat, StringS newUnits){
	/* Parse In FloatS1D Data */
    map<string, map<double, complex<double> > > map_data;
    map<string, map<double, complex<double> > >::iterator it;
    map<double, complex<double> >::iterator it2;
    map<string, complex<double> > temp;



    this->FloatS1DToMap(map_data, data);
    SXP::parse_data(map_data, string(s_params), string(format), string(freq_units), string(newFormat), string(newUnits));
    SXP::getData(map_data);

	for(it = map_data.begin(); it != map_data.end(); ++it)
		for(it2 = it->second.begin(); it2 != it->second.end(); ++it2)
			temp[it->first] = it2->second;

	this->mapToFloatS1D(s_data, temp);
}
void USXP::getData(FloatS2D &data){
	/* Return S-Parameter Data */
	map<string, map<double, complex<double> > > map_data;

	SXP::getData(map_data);
	this->mapToFloatS2D(data, map_data);
}
void USXP::getData(map<string, map<double, complex<double> > > &data){
	/* Return S-Parameter Data */
    SXP::getData(data);
}

void USXP::S(map<string, map<double, complex<double> > > &s_data, StringS s_params, StringS format, StringS freq_units){
	/* Structures And Converts Data Formats In Map */
    SXP::S(s_data, string(s_params), string(format), string(freq_units));
}

void USXP::S(FloatS2D &s_data, StringS s_params, StringS format, StringS freq_units){
	/* Structures And Converts Data Formats In FloatS2D */
	map<string, map<double, complex<double > > > map_data;

	this->S(map_data, s_params, format, freq_units);
	this->mapToFloatS2D(s_data, map_data);
}
void USXP::S(FloatS1D &s_data, StringS s_params){
    /* Single S-Param data */
    vector<complex<double> > v_data;

    SXP::S(v_data, string(s_params));
    s_data.Resize(v_data.size()*2);

    for(int count = 0; count < v_data.size(); ++count){
        s_data[count] = real(v_data[count]);
        ++count;
        s_data[count] = imag(v_data[count]);
    }
}

void USXP::S(map<string, complex<double> > &data, FloatS frequency, StringS s_params){
	/* Finds Or Estimates Single Frequency Data */
    SXP::S(data, double(frequency), string(s_params));
}

void USXP::S(FloatS1D &data, FloatS frequency, StringS s_params){
	/* Finds Or Estimates Single Frequency Data */
	map<string, complex<double > > temp_map;

	this->S(temp_map, frequency, s_params);
	this->mapToFloatS1D(data, temp_map, frequency);
}
void USXP::freqs(FloatS1D &freqs, StringS units){
    /* Returns FloatS1D Array Of Stored Freqs */
    vector<double> vfreq;

    SXP::freqs(vfreq, string(units));
    freqs.Resize(vfreq.size());
    for(int count = 0; count < vfreq.size(); ++count)
        freqs[count] = vfreq[count];
}
void USXP::saveToFile(StringS path, StringS ffile, map<string, map<double, complex<double > > > data, IntS output_format, BoolS print){
	/* Saves Data Map Into .txt File In Specified Directory */
	SXP::saveToFile(string(path), string(ffile), data, int(output_format), bool(print));
}
void USXP::write(FloatS2D s_data, IntS output_format, int limit){
	/* Output FloatS2D Array */
    int loop_control;

    if(this->sParamOutput == "all")
        loop_control = this->paramList.size();
    else
        loop_control = this->sParamOutput.size();

    if(s_data.GetSize(1) == 0 || s_data.GetSize(2) == 0){
        cout << "Empty FloatS2D Array" << endl;
        return;
	}
    else if(int(output_format) != 1 && int(output_format) != 2){
		cout << "Invalid Output Format" << endl;
		return;
	}
    cout << "FloatS2D Data Verification\tFormat: " << this->dataFormatOutput << endl;
    cout << "Freq[" << this->freqUnitsOutput << "]\t";

    for(int count = 0; count < loop_control; ++count){
        if(this->sParamOutput != "all"){
            cout << this->sParamOutput.substr(count,3) << "\t";
            count += 2;
        }
        else{
            if(this->numPorts == 2 && (this->paramList[count] == "S12" || this->paramList[count] == "S21")){
                if(this->paramList[count] == "S12")
                    cout << "S21\t";
                else
                    cout << "S12\t";
            }
            else
                cout << this->paramList[count] << "\t";
        }
	}
    cout << endl;
	cout.unsetf(ios_base::floatfield);

	if(limit == 0)
		limit = s_data.GetSize(2);

	for(int j = 0; j < limit; ++j)    {
		cout << s_data[j][0] << "\t";
		for(int k = 1; k < s_data.GetSize(1); ++k){
			cout << fixed << s_data[j][k] << "\t";
			cout.unsetf(ios_base::floatfield);
			if(int(output_format) == 1)
				++k;
		}
		cout << endl;
	}
}
void USXP::write(FloatS1D s_data, IntS output_format){
	/* Output FloatS1D Array */
	int loop_control;

    if(this->sParamOutput == "all")
        loop_control = this->paramList.size();
    else
        loop_control = this->sParamOutput.size();

	if(s_data.GetSize(1) == 0){
        cout << "Empty FloatS1D Array" << endl;
		return;
    }
    else if(int(output_format) != 1 && int(output_format) != 2){
		cout << "Invalid Output Format" << endl;
		return;
	}
    cout << "FloatS1D Data Verification\tFormat: " << this->dataFormatOutput << endl;
	cout << "Freq[" << this->freqUnitsOutput << "]\t";

    for(int count = 0; count < loop_control; ++count){
        if(this->sParamOutput != "all"){
            cout << this->sParamOutput.substr(count,3) << "\t";
            count += 2;
        }
        else{
            if(this->numPorts == 2 && (this->paramList[count] == "S12" || this->paramList[count] == "S21")){
                if(this->paramList[count] == "S12")
                    cout << "S21\t";
                else
                    cout << "S12\t";
            }
            else
                cout << this->paramList[count] << "\t";
        }
	}
	cout << endl;
	cout.unsetf(ios_base::floatfield);

    cout << s_data[0] << "\t";
	for(int count = 1; count < s_data.GetSize(1); ++count){
		cout << fixed << s_data[count] << "\t";
		if(int(output_format) == 1)
			++count;
	}
	cout << endl;
}
void USXP::write(map<string, map<double, complex<double > > > map_data, IntS output_format){
	/* Write 2D Map */
    map<string, map<double, complex<double > > >::iterator it = map_data.begin();
    map<double, complex<double > >::iterator it2 = it->second.begin();

    if(map_data.size() == 0){
		cout << "Empty Map" << endl;
		return;
	}
    else if(int(output_format) != 1 && int(output_format) != 2){
		cout << "Invalid Output Format" << endl;
		return;
	}
    cout << "Map Data Verification\tFormat: " << this->dataFormatOutput << endl;
    cout << "Freq[" << this->freqUnitsOutput << "]\t";

    for ( ; it != map_data.end(); ++it){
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

    it = map_data.begin();
	for ( ; it2 != it->second.end(); ++it2){
        cout.unsetf(ios_base::floatfield);
		cout << it2->first << "\t";

        for ( ; it != map_data.end(); ++it){
            if(this->numPorts == 2 && (it->first == "S21" || it->first == "S12")){
                if(it->first == "S12"){
                    cout << fixed << real(map_data["S21"][it2->first])<< "\t";
                    if(int(output_format) == 2)
                        cout<< imag(map_data["S21"][it2->first]) << "\t";
                }
                else{
                    cout << fixed << real(map_data["S12"][it2->first])<< "\t";
                    if(int(output_format) == 2)
                        cout << imag(map_data["S12"][it2->first]) << "\t";
                }
            }
            else{
				cout << fixed << real(it->second[it2->first]) << "\t";
                if(int(output_format) == 2)
                    cout /*<< fixed*/ << imag(it->second[it2->first]) << "\t";
            }
		}
		it = map_data.begin();
		cout << endl;
		//cout.unsetf(ios_base::floatfield);
	}
}
void USXP::write(map<string, complex<double > > map_data, IntS output_format){
	/* Write 1D Map */

    if(map_data.size() == 0){
		cout << "Empty Map" << endl;
		return;
	}
    if(int(output_format) != 1 && int(output_format) != 2){
		cout << "Invalid Output Format" << endl;
		return;
	}
    cout << "Map Data Verification\tFormat: " << this->dataFormatOutput << endl;

	for (auto it = map_data.begin(); it != map_data.end(); ++it){
        cout.unsetf(ios_base::floatfield);
        if(this->numPorts == 2 && (it->first == "S21" || it->first == "S12")){
            if(it->first == "S12"){
                cout << "S21\t" << fixed << real(map_data["S21"])<< "\t";
                if(int(output_format) == 2)
                    cout << imag(map_data["S21"]) << "\t";
            }
            else{
                cout << "S12\t" << fixed << real(map_data["S12"])<< "\t";
                if(int(output_format) == 2)
                    cout << imag(map_data["S12"]) << "\t";
            }
        }
        else{
             cout << it->first << "\t" << fixed << real(it->second) << "\t";
             if(int(output_format) == 2)
                cout << imag(it->second) << "\t";
        }
        cout << endl;
        cout.unsetf(ios_base::floatfield);
	}
}

void USXP::mapToFloatS1D(FloatS1D &data, map<string, complex<double> > map_data, FloatS frequency){
	/* Convert 1D Map To FloatS1D Array */

    if(map_data.size() == 0){
        cout << "mapToFloatS1D Error: Empty map" << endl;
        return;
    }

	int count = 1;
    data.Resize(map_data.size() * 2 + 1);
    data[0] = frequency;

	for(auto it = map_data.begin(); it != map_data.end(); ++it){
		if(this->sParamOutput == "all" && this->numPorts == 2 && (it->first == "S12" || it->first == "S21")){
			if(it->first == "S12"){
				data[count] = real(map_data["S21"]);
				++count;
				data[count] = imag(map_data["S21"]);
			}
			else{
				data[count] = real(map_data["S12"]);
				++count;
				data[count] = imag(map_data["S12"]);
			}
		}
		else{
			data[count] = real(it->second);
			++count;
			data[count] = imag(it->second);
		}
		++count;
	}
}

void USXP::FloatS2DToMap(map<string, map<double, complex<double > > > &map_data, FloatS2D s_data){
	/* Convert FloatS2D Array To 2D Map */
    if(s_data.GetSize(1) == 0 || s_data.GetSize(2) == 0){
        cout << "FloatS2DToMap Error: Empty FloatS2D Array" << endl;
        return;
    }

	for(int freq_count = 0; freq_count < s_data.GetSize(2); ++freq_count){
		for(int position = 1; position < s_data.GetSize(1); position +=2){
			if(this->numPorts == 2 && (position == 3 || position == 5)){
				if(position == 3)
					map_data["S21"][double(s_data[freq_count][0])] = complex<double>(s_data[freq_count][position], s_data[freq_count][position + 1]);
				else
					map_data["S12"][double(s_data[freq_count][0])] = complex<double>(s_data[freq_count][position], s_data[freq_count][position + 1]);
			}
			else
				map_data[string(this->paramList[(position - 1)/2])][double(s_data[freq_count][0])] = complex<double>(s_data[freq_count][position],s_data[freq_count][position + 1]);
		}
	}
}

void USXP::mapToFloatS2D(FloatS2D &data, map<string, map<double, complex<double> > > s_data){
	/* Convert 2D Map To FloatS2D Array */
    map<string, map<double, complex<double > > >::iterator it = s_data.begin();
    map<double, complex<double> >::iterator it2 = it->second.begin();

    if(s_data.size() == 0){
        cout << "mapToFloatS2D Error: Empty Map" << endl;
        data.Resize(0,0);
        return;
    }
	data.Resize(s_data.begin()->second.size(), s_data.size() * 2 + 1);

	for(int f_count = 0; f_count < s_data.begin()->second.size(); ++f_count){
		data[f_count][0] = it2->first;

        for(int s_count = 1; s_count < s_data.size() * 2 + 1; ++s_count){
			if(this->sParamOutput == "all" && this->numPorts == 2 && (it->first == "S12" || it->first == "S21")){
				if(it->first == "S12"){
					data[f_count][s_count + 2] = real(it->second[it2->first]);
					data[f_count][s_count + 3] = imag(it->second[it2->first]);
				}
				else{
					data[f_count][s_count - 2] = real(it->second[it2->first]);
					data[f_count][s_count - 1] = imag(it->second[it2->first]);
				}
				++s_count;
			}
			else{
				data[f_count][s_count] = real(it->second[it2->first]);
				++s_count;
				data[f_count][s_count] = imag(it->second[it2->first]);
			}
			++it;
		}
		it = s_data.begin();
		++it2;
	}
}

void USXP::FloatS1DToMap(map<string, map<double, complex<double> > > &map_data, FloatS1D s_data){
	/* Convert FloatS1D Array To 2D Map */
    if(s_data.GetSize(1) == 0){
        cout << "FloatS1DToMap Error: Empty FloatS1D" << endl;
        return;
    }
    for(int count = 1; count < s_data.GetSize(1); count +=2){
        if(this->numPorts == 2 && (count == 3 || count == 5)){
            if(count == 3)
                map_data["S21"][double(s_data[0])] = complex<double> (s_data[count], s_data[count + 1]);
            else
                map_data["S12"][double(s_data[0])] = complex<double> (s_data[count], s_data[count + 1]);
        }
        else
            map_data[string(this->paramList[(count - 1)/ 2])][double(s_data[0])] = complex<double> (s_data[count], s_data[count + 1]);
    }
}
void USXP::FloatS1DToMap(map<string, complex<double> > &map_data, FloatS1D s_data){
    /* Convert FloatS1D To 1D Map */
    if(s_data.GetSize(1) == 0){
        cout << "FloatS1DToMap Error: Empty FloatS1D" << endl;
        return;
    }
    for(int count = 1; count < s_data.GetSize(1); count+=2){
        if(this->numPorts == 2 && (count == 3 || count == 5)){
            if(count == 3)
                map_data["S21"] = complex<double>(s_data[count], s_data[count + 1]);
            else
                map_data["S12"] = complex<double>(s_data[count], s_data[count + 1]);
        }
        else
            map_data[string(this->paramList[(count - 1)/2])] = complex<double>(s_data[count], s_data[count + 1]);
    }
}

void USXP::approxError(FloatS1D &error, FloatS1D real, FloatS1D approx, FloatS frequency){
    /* Returns Array With Percentage Error */
    map<string, complex<double> > real_map;
    map<string, complex<double> > approx_map;
    map<string, complex<double> > error_map;

    this->FloatS1DToMap(real_map, real);
    this->FloatS1DToMap(approx_map, approx);
    SXP::approxError(error_map, real_map, approx_map);
    this->mapToFloatS1D(error, error_map, frequency);
}
void USXP::S_Test(map<double, map<string, complex<double> > > &data, StringS s_params, IntS mode, IntS spread, IntS quantity){
	/* Returns Percent Error Difference, Tests For Multiple Frequencies */
    SXP::S_Test(data, string(s_params), int(mode), int(spread), int(quantity));
}
void USXP::S_Algorithm_Test(StringS s_params, IntS spread, IntS quantity, IntS mode){
	/* Compares And Saves Estimated Data, Shows More Information On Different Curve Fitting Algorithms */
	SXP::S_Algorithm_Test(string(s_params), int(spread), int(quantity), int(mode));
}
