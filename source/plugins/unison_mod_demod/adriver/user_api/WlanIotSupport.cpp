#include "WlanIotSupport.h"
#include <algorithm>
#include <numeric>
#include <string>
#include <sstream>
#include <iomanip>
#include <iostream>     
#include <fstream> 
#include <math.h>
#include <string.h>
 
namespace UTL{
namespace APPS{


GenMath::GenMath(FftInterface *fftAlgorithm)
{
	m_FftAlgo = fftAlgorithm;
	m_FftSizeMap.clear();
	
}

GenMath::~GenMath()
{
	m_FftSizeMap.clear();
}
 
int GenMath::GetFloatArray(const std::string &file_path, std::vector<double> &data, FileDataFormat data_format)
{
    std::string     filestring  =   file_path; 
    if(data_format != Ascii  && data_format !=AsciiCsv  && data_format != AsciiTab)
    {
		unsigned bytesPerElement = 8;		 
		
        FILE            *thefile    = NULL;
        thefile         = fopen (filestring.c_str(), "r");
        if (!thefile) {
            fprintf ( stderr, "ERROR! Unable To Open File %s\n", filestring.c_str() );
            return  (-1);
        }
        //JAMES_DEBUG printf("Current position is = %li\n", m_current_position);

        /*Find the current size of the file*/
        fpos_t current_fpos;
        fgetpos (thefile, &current_fpos);
        fseek(thefile, 0, SEEK_END);
    
        fsetpos(thefile, &current_fpos);
                    
        bool single = false;
        bool swap = false;
        switch(data_format)
        {
            case(LittleEndianSingle):
                bytesPerElement = 4;
                single = true;
                break;
            case(BigEndianSingle):
                bytesPerElement = 4;
                single = true;
                swap = true;
                break;
            case(LittleEndianDouble):
                bytesPerElement = 8;
                break;
            case(BigEndianDouble):
                bytesPerElement = 8;
                swap = true;
                break;
			default:
                break;
        }
 
        data.clear();

        double dval;
        float fval;
        int i = 0;
        size_t ret;
        while(!feof(thefile))
        {
            //printf("I = %i\n", i);
            i++;
            if(single)
            {
                ret = fread(&fval, bytesPerElement, 1, thefile);
                if(swap)
                    fval = byteswapperFloat(fval);
                if(ret == 1)
                    data.push_back(fval);
            }
            else
            {
                ret = fread(&dval, bytesPerElement, 1, thefile);
                if(swap)
                    dval = byteswapperDouble(dval);
                if(ret == 1)	
                data.push_back(dval);
                
            }
        }
        fclose(thefile);

    } else   //Do the ascii case
    {
        unsigned       arraySize = data.size();
        unsigned      elements;
        float f;
        elements = 0;

        if(data_format == Ascii)
        {
            FILE            *thefile    = NULL;
            thefile         = fopen (filestring.c_str(), "r");
            if (!thefile) {
                fprintf ( stderr, "ERROR! Unable To Open File %s\n", filestring.c_str() );
                return  (-1);
            }
            
            while(!feof(thefile))
            {
                int c = fgetc(thefile);
                if(c=='\n')
                {
                    elements++;
                }

            }
            if(elements>arraySize)
            {
                data.resize(elements);
            }
            rewind(thefile);
            
            elements = 0; 
            while(!feof(thefile))
            {
                ++elements;   
                if(elements>arraySize)
                    data.resize(elements);
            
                fscanf(thefile, "%e\n", &f);
                data[elements-1] = f;
            
             // printf("F = %f\n", f);
        
            }
            fclose(thefile);
        
        }
        if(data_format == AsciiCsv  || data_format == AsciiTab)
        {
            std::ifstream textFile(filestring.c_str(), std::ifstream::in);
            std::stringstream data_stream(std::stringstream::out |std::stringstream::in);
            data_stream << textFile.rdbuf();
            std::string linestring;
            unsigned long line_count = 0;
            double d;
 
            while(getline(data_stream, linestring))      //Parse each line
            {
                line_count++;
                std::vector<std::string> tokenz;
                if(!data_stream.good()) //good stream is a happy stream
                    break;
                    
                //printf("%s \n", linestring.c_str());
                if(data_format == AsciiCsv)
					tokenz = SplitCsvString(linestring );
				else
					tokenz = SplitString(linestring);
                unsigned num_tokenz = tokenz.size();
                for(size_t i = 0;i<num_tokenz;i++)
                {
                    RemoveSpecialChars(tokenz[i]);
                    std::remove(tokenz[i].begin(), tokenz[i].end(), ' ');  
                    d = StringToDouble(tokenz[i].c_str());
                    ++elements;   
                    if(elements>arraySize)
                        data.resize(elements);
                        
                    data[elements-1] = d;
                
                }
            } 
            textFile.close();
        }
    }// end if/else for ascii or binary

    return(0);
}

void GenMath::ApplyTenLog10(std::vector<double> &data)
{
	for(size_t i = 0;i<data.size();i++)
		data[i] = 10.0*log10(data[i]+1e-19);
}

void GenMath::InterleavedToComplex(const std::vector<double> &interleaved, std::vector<std::complex<double> > &cplx)
{
	unsigned siz = interleaved.size();
	cplx.resize(siz/2);
	for(size_t i = 0, j = 0;i<cplx.size();i++, j+=2)
	{
		cplx[i] = std::complex<double>( interleaved[j], interleaved[j+1]);
	}
}

void GenMath::ComplexToInterleaved(const std::vector<std::complex<double> >&cplx, std::vector<double> &interleaved)
{
	unsigned siz = cplx.size();
	interleaved.resize(siz*2);
	for(size_t i = 0, j = 0;i<cplx.size();i++, j+=2)
	{
		interleaved[j] = std::real(cplx[i]);
		interleaved[j+1] = std::imag(cplx[i]);
	}
}

double GenMath::NormalizeToRss(std::vector< std::complex<double> > &cplxdata)
{
	double maxmag = 0;
	for(size_t i = 0;i<cplxdata.size();i++)
	{
        if(std::abs(cplxdata[i]) > maxmag)
            maxmag = std::abs(cplxdata[i]);
	}
	for(size_t i = 0;i<cplxdata.size();i++)
		cplxdata[i]/=maxmag;
	
	return(maxmag);
}

double GenMath::NormalizeToAveragePower(std::vector< std::complex<double> > &cplxdata)
{
	double sumpower = 0;
	for(size_t i = 0;i<cplxdata.size();i++)
	{
		sumpower+=std::norm(cplxdata[i]);
	}
	sumpower/=(double)cplxdata.size();
	
	for(size_t i = 0;i<cplxdata.size();i++)
		cplxdata[i]/=sqrt(sumpower);
	
	return(sumpower);
}

void GenMath::FrequencyCorrection(std::vector< std::complex<double> > &cplxBurst, const double &sampleRate, const double &freqCorrection)
{
    unsigned size = cplxBurst.size();
    double gain = (-2.0*M_PI*freqCorrection)/sampleRate;

    for(size_t i = 0;i<size;i++)
    {
       cplxBurst[i]*=  std::complex<double> (cos((double)i*gain ),sin((double)i*gain  ));
    }
}

void GenMath::FrequencyCorrectionOutOfPlace(const std::vector< std::complex<double> > &inputCplxOriginal, std::vector< std::complex<double> > &cplxBurst, const double &sampleRate, const double &freqCorrection)
{
    cplxBurst.resize(inputCplxOriginal.size());

    unsigned size = cplxBurst.size();
    double gain = (-2.0*M_PI*freqCorrection)/sampleRate;

    for(size_t i = 0;i<size;i++)
    {
       cplxBurst[i]= inputCplxOriginal[i] *  std::complex<double> (cos((double)i*gain ),sin((double)i*gain  ));
    }
}

void GenMath::BuildRosenfeldWindow(std::vector<double> &windowArray)
{
    //Build up window
    int i, k;
    unsigned rsize = windowArray.size();
    std::vector<double>::iterator it = windowArray.begin();
    double rsizeScale = 1.0/rsize;
    double twoPi = 2.0*M_PI;
    double fourPi = 4.0*M_PI;
    for (i=0, k=0;i<static_cast<int>(rsize);i++, k+=2)
    {
            *(it)= ((-1.0*cos((twoPi*(double)(i))*(double)(rsizeScale)))+(0.238)*(cos(fourPi*(double)(i)*(rsizeScale))))+0.762;
            ++it;
    }
}

void GenMath::BuildRosenfeldWindow(std::vector<double> &windowArray, const int &windowLength)
{
    //Build up window
    int i, k;
    unsigned rsize = windowLength;
    windowArray.resize(rsize);
    std::vector<double>::iterator it = windowArray.begin();
    double rsizeScale = 1.0/rsize;
    double twoPi = 2.0*M_PI;
    double fourPi = 4.0*M_PI;
    for (i=0, k=0;i<static_cast<int>(rsize);i++, k+=2)
    {
            *(it)= ((-1.0*cos((twoPi*(double)(i))*(double)(rsizeScale)))+(0.238)*(cos(fourPi*(double)(i)*(rsizeScale))))+0.762;
            ++it;
    }
}

void GenMath::BuildCosineWindow(std::vector<double> &windowArray, const int &windowLength, const COSINE_WINDOW_TYPE &type, const WINDOW_SYMMETRY_TYPE &symmetry)
{
	int workingSize = windowLength;
	if(symmetry == PERIODIC)	//Create N+1 window and will return only N samples
		workingSize++; 			
		
	int halfWindowSize = (workingSize + 1)/2;
	if(workingSize % 2 == 0)	//even
	{
		halfWindowSize = workingSize/2;
	}
	
	//create the half window
	double a0, a1, a2, a3, a4;
	switch (type)
	{
		case(WINDOW_FLATTOP):
			a0 = 0.2156;
			a1 = 0.416;
			a2 = 0.2781;
			a3 = 0.0836;
			a4 = 0.0069;
			break;
		case(WINDOW_BLACKMAN):
			a0 = 0.42;
			a1 = 0.5;
			a2 = 0.08;
			a3 = 0.0;
			a4 = 0.0;
			break;
		case(WINDOW_HAMMING):
			a0 = 0.54;
			a1 = 0.46;
			a2 = 0.0;
			a3 = 0.0;
			a4 = 0.0;
			break;
		case(WINDOW_HANN):
		default:
			a0 = 0.5;
			a1 = 0.5;
			a2 = 0.0;
			a3 = 0.0;
			a4 = 0.0;
			break;
	}
	double scale = 1.0/(workingSize-1);
	double x = 0;
	std::vector<double> HalfWindowArray(halfWindowSize);
	for(int i = 0;i<halfWindowSize;i++)
	{
		x = ((double)i)*scale;
		HalfWindowArray[i] = a0 - a1*cos(2.0 * M_PI * x) + a2*cos(4.0 * M_PI * x) + a3*cos(6.0 * M_PI * x) + a4*cos(8.0*M_PI*x);
	}
 
	if(workingSize % 2 == 0)	//even
	{
		HalfWindowArray.resize(halfWindowSize*2);
		for(int i = 0;i<halfWindowSize;i++)
		{
			HalfWindowArray[halfWindowSize+i] = HalfWindowArray[halfWindowSize-1-i];	
		}
		
	}
	else
	{
		int remainingSamples = workingSize - halfWindowSize;
		HalfWindowArray.resize(halfWindowSize+remainingSamples);
		//pack the second half of the window array
		for(int i = 0;i<remainingSamples;i++)
		{
			HalfWindowArray[halfWindowSize+i] = HalfWindowArray[halfWindowSize-2-i];
			
		}
	}
	
	if(symmetry == PERIODIC) HalfWindowArray.resize(HalfWindowArray.size()-1); //chop off the last sample that we added at the beginning
	
	windowArray = HalfWindowArray;
}

void GenMath::MultVectorByScalar(std::vector<double> &array, const double &scalar)
{
	std::transform(array.begin(), array.end(), array.begin(), std::bind1st(std::multiplies<double>(),scalar));	 //multiply each element by scalar;
}

void GenMath::BuildFlatWindow(std::vector<double> &windowArray, const int &totalWindowLength, const int &taperSamples)
{
	std::vector<double> window(taperSamples*2, 0.0);
	BuildCosineWindow(window, taperSamples*2,  WINDOW_HANN, PERIODIC);
	double maxwindow= Max(window);
	windowArray.resize(totalWindowLength, 1.0);
	MultVectorByScalar(windowArray, maxwindow);
	
	if(taperSamples %2 == 0)
	{
		for(int i = 0;i<taperSamples;i++)
		{
			windowArray[i] = window[i];
			windowArray[totalWindowLength-taperSamples + i] = window[taperSamples+i];
		}
	}
	else
	{
		int indexStart = taperSamples;
		int indexStop = taperSamples*2 - indexStart;
		for(int i = 0;i<=indexStart;i++)
		{
			windowArray[i] = window[i];
			windowArray[totalWindowLength-indexStop + i] = window[indexStart+i];
			
		}	
	}
}

double GenMath::Max(std::vector<double> &array)
{
	return(*std::max_element(array.begin(), array.end()));
}

void GenMath::BuildRRCFilterFrequencyResponse(std::vector< std::complex<double> > &cplxFilter, const double &sampleRate, const double &alpha, const unsigned &osr, const unsigned &numPoints)
{
    cplxFilter.resize(numPoints,  std::complex<double>  (0,0));
    double fresolution = sampleRate/numPoints; 
    int fcutbin = (int)round((sampleRate/(double)osr)/fresolution);
    double period = (1.0/((double)fcutbin*fresolution));
  
    double freq;
    double scale = 1.0/sqrt(period);
    for(size_t i = 0;i<numPoints;++i)
    {
        freq = (double)i *fresolution;
        if(freq<=(1.0-alpha)/(2.0*period))
        {
            cplxFilter[i] = 1.0;
        }else
        {
            if(freq <= ((1.0+alpha)/(2.0*period)))
            {
             
                cplxFilter[i] = scale*sqrt((period/2.0)*(1.0+cos(((M_PI*period)/alpha)*(fabs(freq)-((1.0-alpha)/(2.0*period))))));
            }
            else
                break;
        }      
    }

    int j = 1;
    for(size_t i = numPoints-1;i>numPoints/2;i--)
    {
        cplxFilter[i] = cplxFilter[j];
        j++;
    }
}

void GenMath::BuildRRCFilterFrequencyMagResponse(std::vector< double > &Filter, const double &sampleRate, const double &alpha, const unsigned &osr, const unsigned &numPoints)
{
    Filter.resize(numPoints,  0.0);
    double fresolution = sampleRate/numPoints; 
    int fcutbin = (int)round((sampleRate/(double)osr)/fresolution);
    double period = (1.0/((double)fcutbin*fresolution));
    
    double freq;
    double scale = 1.0/sqrt(period);
    for(size_t i = 0;i<numPoints;++i)
    {
        freq = (double)i *fresolution;
        if(freq<=(1.0-alpha)/(2.0*period))
        {
            Filter[i] = 1.0;
        }else
        {
            if(freq <= ((1.0+alpha)/(2.0*period)))
            {
             
                Filter[i] = scale*sqrt((period/2.0)*(1.0+cos(((M_PI*period)/alpha)*(fabs(freq)-((1.0-alpha)/(2.0*period))))));
            }
            else
                break;
        }        
    }
}

void GenMath::BuildRRCFilterImpulse(std::vector< double > &filterImpulse, const unsigned &osr)
{
    unsigned num_taps = filterImpulse.size();
    double time_index, time_symbol, time_length;
    double Alpha = 0.4;
    unsigned j;

    time_symbol = (double)osr;
    time_length = (double)num_taps;
    
    for (j=0; j<num_taps; ++j)
    {
        time_index = (((time_length/2.0)+0.5) * -1.0)+(double)((j+1));

        if (time_index == 0.0)
        {
            filterImpulse[j] = 1.0 - M_PI/(4.0*Alpha)*(Alpha-1.0) ;
        }
        else
        {
                if (fabs((time_index/time_symbol))*Alpha == (0.25))
                
                            
                filterImpulse[j]= sqrt(2.0)/8.0 *((M_PI * cos(M_PI/(4.0*Alpha)) + M_PI * sin(M_PI/(4.0*Alpha)))+ 2.0*(sin(M_PI/(4.0*Alpha)) - cos(M_PI/(4.0*Alpha)))) ;
            else
                filterImpulse[j] = (cos((1.0+Alpha)*M_PI*(time_index/time_symbol)) + sin((1.-Alpha)*M_PI*(time_index/time_symbol))/(4.0*Alpha*(time_index/time_symbol)))/(1.0-(4.0*Alpha*(time_index/time_symbol))*(4.0*Alpha*(time_index/time_symbol)));
        }

        filterImpulse[j] = 4.0 * ((Alpha/M_PI) * filterImpulse[j]);
    }
 
    std::transform(filterImpulse.begin(), filterImpulse.end(), filterImpulse.begin(), std::bind2nd(std::divides<double>(), std::accumulate(filterImpulse.begin(), filterImpulse.end(), 0.0)));
}

void GenMath::PhaseUnwrapRad(const std::vector<double> &in_ary, const double &limit, std::vector<double> &out_ary )
{
    //This version ported from rf_math updated April2008
    //Changed to do intermediate calculation as doubles on Mar182009  
    //    Helps errors on large array sizes with large accumulated phase
    //    If calculations done as single precision...results match vp_phase_unwrap bif

    double    present_v, last_v;
    size_t  i;
    double    scale;
    double y;
    double delta;
    size_t in_size = in_ary.size();
    
    size_t out_size = out_ary.size();
    if(out_size<in_size)
    {
        out_ary.resize(in_size);
        out_size = in_size;
    }

    scale = M_PI*2.0; //2*M_PI/180;
    y= 0.0;

    bool controlFlag = false;
    for (i=0;i< in_size; i++){
        if (i == 0){
            present_v = (double)in_ary [i];
            last_v    = 0.0;
        }
        else{
            if(std::abs(in_ary[i]) < std::numeric_limits<double>::epsilon()){ //skips 0's
                out_ary[i] = 0.0;
                if(!controlFlag){
                    last_v = in_ary [i-1];
                    controlFlag = true;
                }
                continue;
            }

            present_v = (double)in_ary [i];
        
            if(!controlFlag)
                last_v    = (double)in_ary [i-1];
            else
                controlFlag = false;
        }   
        delta = present_v - last_v;
        if (delta > (double)limit)
        y -= (double)scale;
        else if (delta < (double)-limit)
        y += (double)scale;
      
        out_ary [i] = ((double)in_ary [i] +  y);
    } 
}

void GenMath::PhaseProfile(std::vector< std::complex<double> > &cplxArray, std::vector<double> &phaseProfile)
{
    if(phaseProfile.size()!=cplxArray.size())
        phaseProfile.resize(cplxArray.size());

    unsigned sizez = phaseProfile.size();
    std::vector<double> phases(cplxArray.size());
    for(size_t i = 0;i<sizez;i++)
    {
        phases[i] = std::arg(cplxArray[i]);
    }
    
    PhaseUnwrapRad(phases, M_PI, phaseProfile );
    
    for(size_t i = 0;i<sizez;i++)
    {
        phaseProfile[i]*=(180.0/M_PI);
    }
}

void GenMath::PhaseProfileWrapped(std::vector< std::complex<double> > &cplxArray, std::vector<double> &phaseProfile)
{
    if(phaseProfile.size()!=cplxArray.size())
        phaseProfile.resize(cplxArray.size());

    unsigned sizez = phaseProfile.size();
    std::vector<double> phases(cplxArray.size());
    for(size_t i = 0;i<sizez;i++)
    {
        phases[i] = std::arg(cplxArray[i]);
    }

    for(size_t i = 0;i<sizez;i++)
    {
        phaseProfile[i]=phases[i]*(180.0/M_PI);
    }
} 

void GenMath::Correlate(const std::vector< std::complex<double> > &syncSequence, const std::vector< std::complex<double> > &searchArray, std::vector<double> &correlOut)
{
    unsigned searchSize = searchArray.size();
    std::vector< std::complex<double> > internalSync(syncSequence);
    std::vector< std::complex<double> > correl(searchSize);
    internalSync.resize(searchSize, 0.0);
    correlOut.resize(searchSize);
    
    std::vector< std::complex<double>  > internalSearch(searchArray);
    
    if(!m_FftAlgo)
		return;
		
	m_FftAlgo->ScaledFft(internalSync, internalSync);
	m_FftAlgo->ScaledFft(internalSearch, internalSearch);
    
    std::vector<std::complex<double> > cmulOut(searchSize);
    for(size_t i = 1;i<searchSize;i++)
    {		
		cmulOut[i] = std::conj(internalSync[i]) * internalSearch[i];
    }
    
    m_FftAlgo->InverseFft(cmulOut, correl);
    for(size_t i = 0;i<searchSize;i++)
    {    
        correlOut[i] = std::abs(correl[i]);
    }	
}

void GenMath::DeinterleaveComplex(  std::vector< std::complex<double> >&cplxBurst, std::vector<double> &iArray, std::vector<double> &qArray)
{
    unsigned sizearray = cplxBurst.size();
    iArray.resize(sizearray);
    qArray.resize(sizearray);
    int i = 0;
    for( std::vector<std::complex<double> >::iterator it = cplxBurst.begin(); it!=cplxBurst.end();it++)
     {
         iArray[i] = std::real(*(it));
         qArray[i] = std::imag(*(it));
         i++;
     }
} 

void GenMath::InterleaveComplex( std::vector<double> &i, std::vector<double> &q, std::vector<std::complex<double> > &cplx)
{
    if(i.size()<q.size())
        i.resize(q.size());
    if(q.size()<i.size())
        q.resize(i.size());
        
    cplx.resize(i.size());
    int j = 0;
    for( std::vector<std::complex<double> >::iterator it = cplx.begin(); it!=cplx.end();++it)
    {
        *(it) = std::complex<double>(i[j], q[j]); 
        j++;
    }
}

void GenMath::LeastSquaresFitWeighted(std::vector<double> &y_values, std::vector<double> &x_values, std::vector<double> &weights, double &gain, double &offset)
{
    int nelements = y_values.size();
    if(static_cast<size_t>(nelements)!=x_values.size())
    {
        fprintf(stderr, "LSFW->nelements not equal to xvalues size\n");
        return;
    }
    double D;
    double sum_x_squared = 0.0;
    double sum_x = 0.0;
    double sum_xy = 0.0;
    double sum_y = 0.0;
    double sum_w = 0.0;
    for(int i = 0; i<nelements; i++)
    {
        sum_x += ((double)x_values[i] * weights[i]);
        sum_y  += ((double)y_values[i] * weights[i]);
        sum_xy += ( (double)(x_values[i]*y_values[i]*weights[i]));
        sum_x_squared += ((double)(x_values[i]*x_values[i]*weights[i]));
        sum_w+=weights[i];
    }
    D   =  (double)(sum_w)*sum_x_squared - sum_x * sum_x;
    gain  = ((double)(sum_w)*sum_xy - sum_x * sum_y ) /D;
    offset = (sum_y * sum_x_squared - sum_x * sum_xy) /D;
}

void GenMath::LeastSquaresFit (const std::vector<double> &y_values, const std::vector<double> &x_values, double &slope, double &intercept )
{
    unsigned long i, nelm;
    double  sum_x=0;
    double  sum_x_squared=0;
    double  sum_xy=0;
    double  sum_y=0;
    double  D;
    nelm = y_values.size();
    for(i=0; i<nelm; i++)
    {
        sum_x += (double)x_values[i];
        sum_y  += (double)y_values[i];
        sum_xy += (double)(x_values[i]*y_values[i]);
        sum_x_squared += (double)(x_values[i]*x_values[i]);
    }
    D   =  (double)(nelm)*sum_x_squared - sum_x * sum_x;
    slope  = ((double)(nelm)*sum_xy - sum_x * sum_y ) /D;
    intercept = (sum_y * sum_x_squared - sum_x * sum_xy) /D;
}

void GenMath::CarrierRotation(std::vector< std::complex<double> > &cplx, const double &phasedeg)
{
    double phaserad = (M_PI/180.0)* phasedeg;   
    std::complex<double> temp;
    for(std::vector< std::complex<double> >::iterator it = cplx.begin();it!=cplx.end();it++)
    {
        temp = *it;
        *it = std::complex<double>(std::real(temp)*cos(phaserad) - std::imag(temp)*sin(phaserad), std::real(temp)*sin(phaserad)+std::imag(temp)*cos(phaserad));
    }
}

void GenMath::QuadraturePhaseCorrection(std::vector< std::complex<double> > &cplx, const double &phasedeg)
{ 
    double phaserad = (M_PI/180.0)* phasedeg;    
    std::complex<double> temp;
    double rval, ival;
    for(std::vector< std::complex<double> >::iterator it = cplx.begin();it!=cplx.end();it++)
    {
		rval = std::real((*it))-std::imag(*it)*sin(phaserad);
		ival = std::imag((*it))*cos(phaserad);
		*it = std::complex<double> (rval, ival);
	}
}

void GenMath::IntFrac(const double& value, double& frac_val, int& int_val)
{
    double locvalue = value;
    double intval;
    if(value>0)
        intval = floor(value);
    else
        intval = ceil(value);
    locvalue-=intval;
    frac_val = locvalue;
    int_val =  ((int)intval);
}

void GenMath::Integrate(const std::vector<double> in_wave, std::vector<double> &out_wave)
{
    unsigned size = in_wave.size();
    if(out_wave.size() != size)
        out_wave.resize(size);
    unsigned long i;
    out_wave[0] = in_wave[0];
    for(i=1; i<size; i++)
    {
        out_wave[i] =  out_wave[i-1]+in_wave[i];
    }
}

void GenMath::BuildGaussianWindow(const double &sigma, std::vector<double> &windowArray)
{
    unsigned numElements = windowArray.size();
    double xval = -((double)numElements/2);
    for(size_t idx = 0;idx<numElements;idx++)
    {
        windowArray[idx] = exp(-0.5*(((double)xval/sigma)*((double)xval/sigma)));
        xval++;
    }
}

void GenMath::BuildGaussianImpulse(const double &btProd, const double &samplingRate, const double &oversamplingRatio, std::vector<double> &filterCoefficients)
{
    double ln2 = log(2.0);
    unsigned  numTaps = filterCoefficients.size();
    double B3dB = (btProd*(samplingRate/oversamplingRatio))*2.0*M_PI;
    double alpha=  0.5*ln2/(B3dB*B3dB);
    double beta = sqrt(2.0/M_PI)*(0.5*sqrt(M_PI/(2.0*alpha)));
    int centre;
    double T0;
    if(numTaps%2 == 0)
    {
        centre = numTaps/2;
        T0 = ((double)centre)/samplingRate;
    }else
    {
        centre = (numTaps+1)/2;
        T0 = ((double)centre-1)/samplingRate;
    }
    int count = 0;
    double t;
    for(size_t i = 1;i<numTaps;i++)
    {
        count+=1;
        t = (double)(i)/samplingRate;
        filterCoefficients[i] =(1.0/sqrt(M_PI))*beta*exp(-1.0*(t-T0)*(t-T0)*beta*beta);
    }
    double sumval = std::accumulate(filterCoefficients.begin(), filterCoefficients.end(), 0.0);    
    for(size_t i = 0;i<filterCoefficients.size();i++)
		filterCoefficients[i]/=sumval;
}

void GenMath::GaussianNoise(const double& mean, const double &sigma, std::vector<double>& noise_array)
{
    unsigned nelm = noise_array.size();
    unsigned i;
    double uniform1, uniform2, gauss, powr;
     
    srand((unsigned)clock());
   
    double *start;    
    start = &noise_array[0];
    for(i=0; i<nelm; i++)
    {
        do {        
           uniform1 = 2.0 *((double)rand()/(double)RAND_MAX); 
           uniform2 = 2.0 *((double)rand()/(double)RAND_MAX); 
       
            uniform1 -=1.0;
            uniform2 -=1.0;
            powr = uniform1*uniform1 + uniform2*uniform2;
        } while(powr>=1.0);
        powr = sqrt((-2.0*log10((powr)))/(powr));
        gauss = uniform1*powr;
        start[i] = gauss*sigma + mean;
    }
}

unsigned long GenMath::FindTargetIndex(double *y, unsigned long nelm, const double &targetValue)
{
    if(nelm<1)
        return(0);
    double delta;
    double minDelta = fabs(y[0] - targetValue);
    unsigned long idxval = 0;
    for(unsigned long i = 1;i<nelm;i++)
    {
        delta = fabs(y[i] - targetValue);
        if(delta<minDelta)
        {
            minDelta = delta;
            idxval = i;
        }
    }
    return(idxval);
}

//Print CCDF result at 10%, 1%, 0.1% and 0.001%
void GenMath::PrintCcdfTable(double *x, double *y, unsigned long nelm)
{
	printf("*************************************\n");
	printf("*            Ccdf Table             *\n");
	printf("*************************************\n");
	printf("PCT			dB Above Avg\n");
	unsigned long idx;

	double target = 10.0;
	for(unsigned count = 0;count<5;count++)
	{
		idx = FindTargetIndex(y, nelm, target);
		printf("%f		%f\n", target,  x[idx]);
		target/=10.0;
	}	
}

void GenMath::CcdfCalc(double* i_wave, double* q_wave, unsigned long nelm, double *x, double *y)
{
	unsigned long i;
	double accum = 0;
	   
	for(i=0;i<nelm;i++)
	{
		x[i] = (i_wave[i]*i_wave[i])+(q_wave[i]*q_wave[i]);
		accum+=x[i];
		y[i] = ((double)(nelm-i-1))/(double)nelm;
		y[i]*=100.0;
  
	}
	accum/=(double)nelm;
	std::vector<double> data;
	data.resize(nelm);
	
	for(i=0;i<nelm;i++)
	{
		x[i]/=accum;
		data[i] = 10.0*log10(x[i]);
	}
	
	std::sort(data.begin(), data.end());
	 
	for(i=0;i<nelm;i++)
		x[i] = data[i];
}

int GenMath::GetBinNumberReal(const double& signal_freq, const double& sample_rate, const int& num_samples)
{
    double Nyquist = sample_rate/2.0;
    double Fourier = sample_rate/((double)num_samples);
    double aliasfreq;
    int NyquistBand =  ((int)(fabs(signal_freq)/Nyquist));
    if((NyquistBand % 2) == 0)
        aliasfreq = fabs(signal_freq)-(((double)NyquistBand)*Nyquist);
    else
        aliasfreq = ( ((double)NyquistBand +1)*Nyquist)-fabs(signal_freq);

    return(round((aliasfreq/Fourier)));
}

float  GenMath::byteswapperFloat(float data)
{
    union {
        float f_data;
        unsigned char MyByte[sizeof(float)];
    } indata, outdata;

    indata.f_data = data;
    outdata.MyByte[3] = indata.MyByte[0];
    outdata.MyByte[2] = indata.MyByte[1];
    outdata.MyByte[1] = indata.MyByte[2];
    outdata.MyByte[0] = indata.MyByte[3];
    return(outdata.f_data);

}

double GenMath::byteswapperDouble(double data)
{
    union {
        double f_data;
        unsigned char MyByte[sizeof(double)];
    } indata, outdata;

    indata.f_data = data;
    outdata.MyByte[7] = indata.MyByte[0];
    outdata.MyByte[6] = indata.MyByte[1];
    outdata.MyByte[5] = indata.MyByte[2];
    outdata.MyByte[4] = indata.MyByte[3];
    outdata.MyByte[3] = indata.MyByte[4];
    outdata.MyByte[2] = indata.MyByte[5];
    outdata.MyByte[1] = indata.MyByte[6];
    outdata.MyByte[0] = indata.MyByte[7];
    return(outdata.f_data);

}

unsigned long  GenMath::byteswapperUlong(unsigned long data)
{
    union {
        unsigned long f_data;
        unsigned char MyByte[sizeof(unsigned long)];
    } indata, outdata;

    indata.f_data = data;
    outdata.MyByte[3] = indata.MyByte[0];
    outdata.MyByte[2] = indata.MyByte[1];
    outdata.MyByte[1] = indata.MyByte[2];
    outdata.MyByte[0] = indata.MyByte[3];
    return(outdata.f_data);

}

unsigned short GenMath::byteswapperUshort(unsigned short data)
{
    union {
        unsigned short f_data;
        unsigned char MyByte[sizeof(unsigned short)];
    } indata, outdata;

    indata.f_data = data;
    outdata.MyByte[1] = indata.MyByte[0];
    outdata.MyByte[0] = indata.MyByte[1];

    return(outdata.f_data);

}

int GenMath::StringToInt(const char *string_val)
{
    return((int)StringToLongInt(string_val));
}

int GenMath::StringToInt(const std::string &string_val)
{
    return((int)StringToLongInt(string_val.c_str()));
}

unsigned GenMath::StringToUnsigned(const char *string_val)
{
    return((unsigned)StringToUnsignedLong(string_val));
}

unsigned long GenMath::StringToUnsignedLong(const char *string_val)
{
    unsigned text_length;
    char *entry_string_loc=NULL;	//going to create a copy so I can modify it
    char *end_of_number=NULL;
    unsigned long unsigned_value=0;

    text_length = strlen(string_val);
    //JAMES_PRINT_STUFF printf("The length is %u\n", text_length);
    entry_string_loc = (char*)malloc(text_length + 1);//1 more for term
    if(entry_string_loc == NULL)
    {
        printf("Error allocating freq_string_loc\n");
        return(0);
    }
    memcpy(entry_string_loc, string_val, text_length*sizeof(char));
    entry_string_loc[text_length] = '\0';

    unsigned_value=strtoul(entry_string_loc, &end_of_number, 10); //base 10 entries only
    //JAMES_PRINT_STUFF printf("Entry is %li\n", int_value);

    free(entry_string_loc);
    return(unsigned_value);
}

long int GenMath::StringToLongInt(const char *string_val)
{
    unsigned text_length;
    char *entry_string_loc=NULL;	//going to create a copy so I can modify it
    char *end_of_number=NULL;
    long int int_value=0;

    text_length = strlen(string_val);
    //JAMES_PRINT_STUFF printf("The length is %u\n", text_length);
    entry_string_loc = (char*)malloc(text_length + 1);//1 more for term
    if(entry_string_loc == NULL)
    {
        printf("Error allocating freq_string_loc\n");
        return(0);
    }
    memcpy(entry_string_loc, string_val, text_length*sizeof(char));
    entry_string_loc[text_length] = '\0';

    int_value=strtol(entry_string_loc, &end_of_number, 10); //base 10 entries only
    //JAMES_PRINT_STUFF printf("Entry is %li\n", int_value);

    free(entry_string_loc);
    return(int_value);
}

double GenMath::StringToDouble( const char *string_val)
{
    unsigned text_length;
    char *string_loc=NULL;	//going to create a copy so I can modify it
    char *split_token=NULL;
    char *end_of_number=NULL;
    double value=0.0;
    double unit_scale = 1.0;
    char unitz;

    text_length = strlen(string_val);
    //JAMES_PRINT_STUFF printf("The length is %u\n", text_length);
    string_loc = (char*)malloc(text_length + 1);//1 more for term
    if(string_loc == NULL)
    {
        printf("Error allocating freq_string_loc\n");
        return(0.0);
    }

    memcpy(string_loc, string_val, text_length*sizeof(char));
    string_loc[text_length] = '\0';

    split_token = strtok(string_loc, "TGMKHmunpfh"); //Take everything before the unit and convert to dbl
    if(split_token != NULL)
    {
        //	JAMES_PRINT_STUFF printf("%s\n",split_token);
        value=strtod(split_token, &end_of_number);
    }
    else
    {
        //printf("BLANK ENTRY\n");
        value = 0.0;
    }
    //JAMES_PRINT_STUFF printf("Value is %f\n",value);

    //Now figure out the unit modifier
    memcpy(string_loc, string_val, text_length*sizeof(char));
    string_loc[text_length] = '\0';
    split_token = strpbrk(string_loc, "TGMKHmunpfh");
    if(split_token !=NULL)	//then we have found one of these units
    {
        //	JAMES_PRINT_STUFF printf("Unit Found = %c \n", *split_token);
        unitz=*split_token;

        switch(unitz) {

        case 'T':
            unit_scale = 1000000000000.0;
            break;
        case 'G':
            unit_scale = 1000000000.0;
            break;
        case 'M':
            unit_scale = 1000000.0;
            break;
        case 'K':
            unit_scale = 1000.0;
            break;
        case 'H':
            unit_scale = 1.0;
            break;
        case 'm':
            unit_scale = 0.001;
            break;
        case 'u':
            unit_scale = 0.000001;
            break;
        case 'n':
            unit_scale = 0.000000001;;
            break;
        case 'p':
            unit_scale = 0.000000000001;
            break;
        case 'f':
            unit_scale = 0.0000000000000001;
            break;
        case 'h':
            unit_scale = 1.0;
            break;

        default:
            //JAMES_PRINT_STUFF printf("DEEFault\n");
            unit_scale = 1.0;
            break;
        }
    }
    else
    {
        //printf("No Unit found, using Hz\n");
        unit_scale = 1.0;
    }

    value *=unit_scale;
    //	JAMES_PRINT_STUFF printf("Value = %f\n", value);
    free(string_loc);

    return(value);
}

std::string GenMath::DoubleToString(const double &value)
{
    std::stringstream thestr(std::stringstream::in | std::stringstream::out);
    thestr << value;
    return(thestr.str());
}

std::string GenMath::UnsignedToString(const unsigned &value)
{
    std::stringstream thestr(std::stringstream::in | std::stringstream::out);
    thestr << value;
    return(thestr.str());
}

std::string GenMath::IntToString(const int &value)
{
    std::stringstream thestr(std::stringstream::in | std::stringstream::out);
    thestr << value;
    return(thestr.str());
}

std::string GenMath::FloatToString(const float &value)
{
    std::stringstream thestr(std::stringstream::in | std::stringstream::out);
    thestr << value;
    return(thestr.str());
}

void GenMath::CMul (double *v1, long i1, double *v2,long i2,double *v3,long i3, long nel)
{
    long     i,ri1=i1,ri2=i2,ri3=i3,rnel=nel;	
    double    *rv1=v1,*rv2=v2,*rv3=v3;
    double    *rv1IM=&rv1[1],*rv2IM=&rv2[1],*rv3IM=&rv3[1];
          
    for (i = 0; i < rnel; i++)
    {
	*rv3 = (*rv1 * *rv2)-(*rv1IM * *rv2IM); 
	*rv3IM = *rv1 * *rv2IM + *rv1IM * *rv2;

        rv1 = &rv1[ri1];rv2 = &rv2[ri2];rv3 = &rv3[ri3];
        rv1IM = &rv1IM[ri1];rv2IM = &rv2IM[ri2]; rv3IM = &rv3IM[ri3];
    }
}

void GenMath::PolyFit(const std::vector<double> &yValues, const std::vector<double> &xValues, const unsigned &numCoeffs, std::vector<double> &coefficients)
{
    unsigned numy, numx;
    unsigned size;
    numy = yValues.size();
    numx = xValues.size();
    
    if(numx!=numy)
    {
        fprintf(stderr, "Error:GenMath::PolyFit -> xValues and yValues must have the same dimensions\n");
        return;
    }
    size = numx;
    if(numCoeffs > size-1)
    {
        fprintf(stderr, "Error:GenMath::PolyFit ->numCoeffs must not exceed the number of elements in xValues -1 \n");
        return; 
    }
    
    std::vector<double> x(size, 0);
    std::vector<double> c(numCoeffs, 0);
    std::vector< std::vector<double> > o(numCoeffs, c);
    std::vector< std::vector<double> > a(size, c);
    std::vector< std::vector<double> > b (numCoeffs, x);
    std::fill(b[0].begin(), b[0].end(), 1.0);
    for(size_t i = 1;i<numCoeffs;i++)
    {
        for(size_t j = 0;j<xValues.size();j++)
            b[i][j] = b[i-1][j] * xValues[j];
    }
 
    for(size_t i=0;i<size;i++)
    {
        for(size_t j=0;j<numCoeffs;j++)
           a[i][j] = b[j][i];   
    }
 
    for(size_t i = 0;i<numCoeffs;i++)
    {
        for(size_t j=0;j<numCoeffs;j++)
        {
            for(size_t k = 0;k<size;k++)
            {
                o[i][j] = b[i][k] * a[k][j] + o[i][j];
            }
        }
    }
     
    for(size_t i = 0;i<numCoeffs;i++)
    {
        for(size_t k = 0;k<size;k++)
            c[i] = b[i][k] * yValues[k] + c[i];
    }
    double q;
    for(size_t j = 0;j<numCoeffs-1;j++)
    {
        for (size_t i=j+1;i<numCoeffs;i++)
        {
            q = o[i][j]/o[j][j];
            for(size_t k = 0;k<numCoeffs;k++)
            {
                o[i][k] = o[i][k] - q*o[j][k];
            }
            c[i] = c[i] - q*c[j];
        }
    }
    if(coefficients.size()!=numCoeffs)
        coefficients.resize(numCoeffs);
         
    coefficients[numCoeffs-1] = c[numCoeffs-1]/o[numCoeffs-1][numCoeffs-1];
    
    for(int i = numCoeffs-2;i>=0;i--)
    {
        q=0.0;
        for(int j = numCoeffs-1;j >= i;j--)
            q=q+o[i][j]*coefficients[j];
        coefficients[i] = (c[i]-q)/o[i][i];
    }
}

double GenMath::PolyValue(const std::vector<double> &coefficients, const double &xValue)
{
    double result = 0;
    
    if(coefficients.size()>0)
    {
        result+=coefficients[0];
        if(coefficients.size()>1)
        {
            for(size_t i = 0;i<coefficients.size()-1;i++)
            {
                result+=pow(xValue, (double)i+1)*coefficients[i+1];
            }
        }
    }else
    {
        fprintf(stderr, "Error:ModDemodMath::PolyValue -> coefficients array is empty!\n");
    }
    return(result);
}

bool GenMath::IsPowerOfTwo(const unsigned& value)
{
    unsigned valuLoc = value;
    unsigned bits = sizeof(valuLoc)*8;
   
    unsigned num = 0;
    for(size_t i = 0;i<bits;i++)
    {         
        num+=(valuLoc&1);       
        if(num>1)
            return(false);
        valuLoc>>=1;
    }
    return(true);

}

//find all primes up to value
void GenMath::Primes(const unsigned &value, std::vector<unsigned> &primes)
{
	bool is_prime;
	int maxnum = value;

	int count = 1;
	int prime = 2; 
	primes.clear();

	for(int i = 3; i <maxnum; i += 2) { 

		is_prime = true;

		for(int j = 3; j * j <= i && is_prime; j += 2)  
			if(i % j == 0) is_prime = false;

		if(is_prime) {
			 
			++count;
			prime = i;
			primes.push_back(prime);
			
		}
	}	
}

unsigned GenMath::LargestPrimeLessThanValue(const unsigned &value)
{
	bool is_prime;
	int maxnum = value;

	int count = 1;
	int prime = 2; 
	 
	for(int i = 3; i <maxnum; i += 2) { 

		is_prime = true;

		for(int j = 3; j * j <= i && is_prime; j += 2)  
			if(i % j == 0) is_prime = false;

		if(is_prime) {
			++count;
			prime = i;
		}
	}
	return(prime);
}

void GenMath::PrimeFactorization(const unsigned &value, std::vector<unsigned> &factors)
{
   unsigned i;
   unsigned thenumber=value;
   factors.clear();
   for(i=2;i<=thenumber;i++)
   {
        if((thenumber % i) == 0)
        {
            factors.push_back(i);
            thenumber/=i;
            if(thenumber == 1)
                break;
            i=1;
        }
   }
}

bool GenMath::IsGoodFftSize(const unsigned &value)
{
   unsigned i;
   unsigned thenumber=value;
   
   if(IsPowerOfTwo(value))
        return(true);
   
   std::vector<unsigned> factorz;
   for(i=2;i<=thenumber;i++)
   {
        if((thenumber % i) == 0)
        {
            //i
            if((i!=2)||(i!=3)||(i!=5))
                return(false);
            thenumber/=i;
            if(thenumber == 1)
                break;
            i=1;
        }
   }
    return(true);
}

void GenMath::FftShift(std::vector<double> &spectrumIn, std::vector<double> &spectrumOut)
{
	unsigned insize = spectrumIn.size();
	if(spectrumOut.size()!=insize)
		spectrumOut.resize(insize);
		
	for(size_t i =0, j=insize/2;i<insize/2;i++, j++)
		spectrumOut[j] = spectrumIn[i];

	for(size_t i = insize/2, j=0;i<insize;i++, j++)
		spectrumOut[j] = spectrumIn[i];	
}

unsigned GenMath::FindFftSize(const unsigned &value, const bool &allowLargerSize)
{
    long two, three, five;
    two = 2;three=1;five=1;
    long  currentValue;
    long closestValue=0;
    long compare = value;
    if(allowLargerSize)compare+=(value/2);
     long diff1, diff2;
    
    if(m_FftSizeMap.count(value))
        return(m_FftSizeMap[value]);
    
    if(IsGoodFftSize(value))
    {
        
        m_FftSizeMap[value] = value;
        return(value);
    }
    // printf("VALUE = %u\n", value);   
    currentValue = two;
    while(two<=compare )
    {
        three=1;
        while((three*two)<=compare )
        {
            five=1; 
            while((three*two*five)<=compare )
            {
                currentValue = three*two*five;
                diff1 = currentValue - value;
                diff2 = closestValue-value;
               // printf("Diff1 = %ld    Diff2 = %ld    %u    %u \n", diff1, diff2, closestValue, currentValue);
                  
                if(abs(diff1) < abs(diff2))
                {
                    closestValue = currentValue;  
                   //printf("  -----   >   closestValuye = %u   Current Value = %u\n", closestValue, currentValue);
                }
                five*=5;
            }
            three*=3;
        } 
        two*=2;
    }
    //  printf("Closest value = %u\n", closestValue);
    m_FftSizeMap[value] = closestValue;
    return(closestValue);
}

void GenMath::ResamplingRatio(const double &startSampleRate, const double &desiredSampleRate, unsigned &upsampleRatio, unsigned &downsampleRatio)
{
   double fsRatio = desiredSampleRate/startSampleRate;
   int numerator = 1;
   int denominator = 1;
   double deltRatio =  ((double)numerator)/ ((double)denominator);
   while ( deltRatio != fsRatio)
   {
        if(deltRatio<fsRatio)
            ++numerator;
        else
        {
            ++denominator;
            numerator = ((int)(fsRatio*(double)denominator));
        }
        deltRatio =  ((double)numerator)/ ((double)denominator);
   }
   upsampleRatio = numerator;
   downsampleRatio = denominator;
}

unsigned GenMath::FindFftSizeExclude3(const unsigned &value, const bool &allowLargerSize)
{
    unsigned two, three, five;
    two = 2;three=1;five=1;
    unsigned currentValue;
    unsigned closestValue=0;
    unsigned compare = value;
    if(allowLargerSize)compare+=(value/2);
    long diff1, diff2;
    
    currentValue = two;
    while(two<=compare )
    {
        three=1;
        while((three*two*five)<=compare )
        {
           
            currentValue = three*two*five;
            diff1 = currentValue - value;
            diff2 = closestValue-value;
            if(abs(diff1) < abs(diff2))
            {
                closestValue = currentValue;  
            }
            five*=5;
        } 
        two*=2;
    }
    return(closestValue);
}

unsigned GenMath::FindFftSizeExclude5(const unsigned &value, const bool &allowLargerSize)
{
    unsigned two, three;
    two = 2;three=1;
    unsigned currentValue;
    unsigned closestValue=0;
    unsigned compare = value;
    if(allowLargerSize)compare+=(value/2);
    long diff1, diff2;
    
    currentValue = two;
    while(two<=compare )
    {
        three=1;
        while((three*two)<=compare )
        {
           
            currentValue = three*two;
            diff1 = currentValue - value;
            diff2 = closestValue-value;
            if(abs(diff1) < abs(diff2))
            {
                closestValue = currentValue;  
            }
            three*=3;
        } 
        two*=2;
    }
    return(closestValue);
}

std::vector<std::string> GenMath::SplitString(const std::string &st )
{ 
    std::vector<std::string> tokens;
    size_t comment_found = 0;
    size_t delimiter_found = 0;
    unsigned long string_stop =st.size()-1; //This marks the last element of the string that we can use
    unsigned long string_start =0;
    
    comment_found = st.find("//");  //Find a comment on the line
    if(comment_found == std::string::npos)    //We didnt find a comment
    {
       // printf("            No Comment on line\n");
        string_stop = st.size(); 
    }
    else
    {
        string_stop = comment_found;
        //  printf("        Comment found at: %u\n", string_stop);
    }
    
    if(string_start == string_stop) //All comment line, just return nothing
    {
        //printf("        All Comment, returning\n");
        return(tokens);  
    }
    const char* delims = " \t\n";
    std::string no_comment_string = st.substr(string_start, string_stop-string_start);
    no_comment_string+="\n";
    // printf("%s\n", no_comment_string.c_str());
    delimiter_found = no_comment_string.find_first_of(delims );    
    while(delimiter_found != std::string::npos)
    {
       // printf("        start %i   stop %i   delim loc %i\n", string_start, string_stop, delimiter_found);
        tokens.push_back(no_comment_string.substr(string_start, delimiter_found-string_start));
        
       // printf("            token = %s\n", tokens[tokens.size()-1].c_str());
        string_start =  delimiter_found  +1;
        delimiter_found = no_comment_string.find_first_of(delims, string_start); // string_stop-string_start+1);
    }
    
    //Remove whitespace from the tokens vector
    //Any token that is entirely whitespace gets removed
    //Whitespace from individual tokens remain. 
    unsigned num_tokens = tokens.size();
    for(size_t i = 0;i<num_tokens;i++)
    {
        delimiter_found = tokens[i].find_first_not_of("\t\n\v\f\r " );    
        if(delimiter_found == std::string::npos)
        {
            tokens.erase (tokens.begin()+i);
            i--;
            num_tokens = tokens.size();
        }  
    }
    
    if(0)
    {
        //Debug print this stuff off
        num_tokens = tokens.size();
        for(size_t i = 0;i<num_tokens;i++)
        {
      
        printf("           new token = %s\n", tokens[i].c_str());
        
        }
    }
    return(tokens);
}

std::vector<std::string> GenMath::SplitCsvString(const std::string &st )
{ 
    std::vector<std::string> tokens;
    size_t delimiter_found = 0;
    unsigned long string_stop =st.size()-1; //This marks the last element of the string that we can use
    unsigned long string_start =0;
    
    string_stop = st.size(); 
    const char* delims = ",\n";
    std::string no_comment_string = st.substr(string_start, string_stop-string_start);
    no_comment_string+="\n";
    // printf("%s\n", no_comment_string.c_str());
    delimiter_found = no_comment_string.find_first_of(delims );    
    while(delimiter_found != std::string::npos)
    {
       // printf("        start %i   stop %i   delim loc %i\n", string_start, string_stop, delimiter_found);
        tokens.push_back(no_comment_string.substr(string_start, delimiter_found-string_start));
        
       // printf("            token = %s\n", tokens[tokens.size()-1].c_str());
        
        string_start =  delimiter_found  +1;
        delimiter_found = no_comment_string.find_first_of(delims, string_start); // string_stop-string_start+1);
    
    }
    
    //Remove whitespace from the tokens vector
    //Any token that is entirely whitespace gets removed
    //Whitespace from individual tokens remain. 
    unsigned num_tokens = tokens.size();
    for(size_t i = 0;i<num_tokens;i++)
    {
        delimiter_found = tokens[i].find_first_not_of("\t\n\v\f\r " );    
        if(delimiter_found == std::string::npos)
        {
            tokens.erase (tokens.begin()+i);
            i--;
            num_tokens = tokens.size();
        }  
    }
    return(tokens);
}

void GenMath::RemoveSpecialChars(std::string &datastring)
{
    size_t special_found = datastring.find_first_of("\t\n\v\f\r" );    
    while (special_found!= std::string::npos)
    {
        datastring.erase(special_found, 1);
        special_found = datastring.find_first_of("\t\n\v\f\r" );
    }
}
 
}} //namespaces