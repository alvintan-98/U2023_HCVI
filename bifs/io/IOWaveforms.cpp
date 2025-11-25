// ****************************** Unison ***************************************
// IOWaveforms.cpp
// Source for Analog waveform functions
// ****************************** Unison ***************************************

#include <MtStack.h>
#include "UnisonInclude.h"
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include "UnisonErrors.h"
#include <Profiler/ProfilerTimer.hxx>
#include <UTL_TracerExtensions.h>
#include <sys/stat.h>
#include <sstream>
#include <TestProg.hxx>
#include "include/strlib_subs.h"
#include "fileapi/FileStream.h"

static const int MAX_PATH_LEN = 1024;

using namespace UTL;
using namespace std;

//extern UTL_IO IO;

char awt_path[MAX_PATH_LEN] = {0};

// Use the same error codes used in Cadence side for AWAV syntax errors.
//#define LTX_SUBSYS	0x7f000000
//#define AWAV_STS      (LTX_SUBSYS + 0x003f0000)
enum AWAV_ErrorType
{
	AWAV_VERSION = (0x7f000000 + 0x003f0000 + 0x0001),
	AWAV_AWAV,                   
	AWAV_VERSION_NUMBER,         
	AWAV_SEMICOLUMN,
	AWAV_DATE,                    
	AWAV_DATE_FORMAT,            
	AWAV_TIME,                    
	AWAV_TIME_FORMAT,            
	AWAV_NAME,                   
	AWAV_EQUAL_SIGN,              
	AWAV_QUATE,                   
	AWAV_TYPE,                    
	AWAV_WAVETYPE_MISMATCH,               
	AWAV_SIZE,                 
	AWAV_SIZE_VALUE,             
	AWAV_SAMPLE_INTERVAL,       
	AWAV_SAMPLE_RATE_VALUE,      
	AWAV_OFFSET,                 
	AWAV_OFFSET_VALUE,          
	AWAV_X_UNITS,                 
	AWAV_Y_UNITS,             
	AWAV_PATTERN,                 
	AWAV_EXCL,                    
	AWAV_VALUE,                  
	AWAV_INVALID_DATA,           
	AWAV_ROW_NUMBER,             
	AWAV_PATTERN_END,
	AWAV_DATASIZE_MISMATCH,
	AWAV_COMMA,
	AWAV_REAL,
	AWAV_IMAGINARY,
	AWAV_MAGNITUDE,
	AWAV_PHASE
};            

const char* AWAV_ErrorMessage(AWAV_ErrorType err)
   {
	switch (err)
	{
	case	AWAV_VERSION:
		return 	"'version' statement expected";
		break;
	case	AWAV_AWAV:
		return 	"'awav' statement expected";
		break;
	case	AWAV_VERSION_NUMBER:
		return 	"Version Number in NN NN NN format expected";
		break;
	case	AWAV_SEMICOLUMN:
		return 	"';' expected at end of statement line";
		break;
	case	AWAV_DATE:
		return 	"'date' statement expected";
		break;
	case	AWAV_DATE_FORMAT:
		return 	"Date in NN NN NNNN format expected";
		break;
	case	AWAV_TIME:
		return 	"'time' statement expected";
		break;
	case	AWAV_TIME_FORMAT:
		return 	"Date in NN NN NNNN format expected";
		break;
	case	AWAV_NAME:
		return 	"'name' statement expected";
		break;
	case	AWAV_EQUAL_SIGN:
		return 	"'=' expected";
		break;
	case	AWAV_QUATE:
		return 	"\" expected";
		break;
	case	AWAV_TYPE:
		return 	"'type' statement expected";
		break;
	case	AWAV_WAVETYPE_MISMATCH:
		return 	"Wave Type mismatch";
		break;
	case	AWAV_SIZE:
		return 	"'size' statement expected";
		break;
	case	AWAV_SIZE_VALUE:
		return 	"Waveform size expected";
		break;
	case	AWAV_SAMPLE_INTERVAL:
		return 	"'sample_interval' statement expected";
		break;
	case	AWAV_SAMPLE_RATE_VALUE:
		return 	"Sample rate data type mismatch";
		break;
	case	AWAV_OFFSET:
		return 	"'offset' statement expected";
		break;
	case	AWAV_OFFSET_VALUE:
		return 	"offset value expected ";
		break;
	case	AWAV_X_UNITS:
		return 	"'x_units' statement expected";
		break;
	case	AWAV_Y_UNITS:
		return 	"'y_units' statement expected";
		break;
	case	AWAV_PATTERN:
		return 	"'pattern' statement expected";
		break;
	case	AWAV_EXCL:
		return 	"'!' expected";
		break;
	case	AWAV_VALUE:
		return 	"'Value' statement expected";
		break;
	case	AWAV_INVALID_DATA:
		return 	"Invalid waveform data";
		break;
	case	AWAV_ROW_NUMBER:
		return 	"Row number expected";
		break;
	case	AWAV_PATTERN_END:
		return 	"'pattern_end' statement expected";
		break;
	case	AWAV_DATASIZE_MISMATCH:
		return 	"Points vs Data size mismatch";
		break;
	case	AWAV_COMMA:
		return 	"',' expected";
		break;
	case	AWAV_REAL:
		return 	"'Real' statement expected";
		break;
	case	AWAV_IMAGINARY:
		return 	"'Imaginary' statement expected";
		break;
	case	AWAV_MAGNITUDE:
		return 	"'Magnitude' statement expected";
		break;
	case	AWAV_PHASE:
		return 	"'Phase' statement expected";
		break;
	default:
		return 	"Unknown AWAV Error!";
		break;
	}
   }

// functions to support ReadWave and WriteWave

static void awt_write_wave_per_call(const StringS& Name, const WaveTypeS& Type, const BasicVar& Data, const FloatM& SampleInterval, const UnsignedM& Points);

template< typename DT, typename BT >
static void awt_write_site_wave(const char* fileName, const WaveTypeS& waveType, const DT& data, const BT& baseDataType, const FloatS& sampleInterval, const UnsignedS& points, const int site);

extern bool LtxSoftwareUnitTest;

//##############################################################################
//
//      This routine gets Program path
//
//##############################################################################

static StringS GetProgramPath()
{
    StringS result("");
    const char *tmp_result = EV_CURTP->GetDir();
    TEXT dir_result[1024];
    
    ltxDirname(dir_result, (TEXT*)tmp_result);
    if (dir_result[0] == 0)
    {
        if (getcwd((char *)dir_result, 1024))
       	    result += (char *)dir_result;
    }
    else
    {
        result += (char *)dir_result;
    }
    return (result);
}


template <typename DType, typename BType>
static void awt_read_site_wave(const char* fileName, const WaveTypeS& waveType, DType &data, FloatSRef sampleInterval, UnsignedSRef points, const int site)
{
	std::string statement, str;
	unsigned i, u;
	double d;
	char c;
	char buf[16];

	try{
                unique_ptr<istream> strm = stgcore::FileAPI::IFileStream(fileName, stgcore::Encryption::StreamKey::UserData);
                if (!strm || !*strm)
                    throw (UTL_ERR_INVALID_PARAMETER);

                auto& in = *strm;

                //holding ios::failbit unset allows more presice errors to be thrown
                //e.g. in case of data type mismatch
                in.exceptions ( ios::eofbit | ios::badbit );	

		//parse intial comment*/
		in.width(3);
		in >> buf;
		if(string(buf) == "/*")
			while(std::getline(in, str, '*'))
				if(in.peek() == '/')
				{
					in.ignore(1);
					break;
				}
		//parse version
		in >> statement;
		if(statement != "version")
			throw(AWAV_VERSION);

		in >> statement;
		if(statement != "awav")
			throw(AWAV_AWAV);

		int count = 3;
		while(count--)
			if(! ( in >> i) )
				throw(AWAV_VERSION_NUMBER);
		in >> c; 
		if(c != ';')
			throw(AWAV_SEMICOLUMN);

		//parse date
		in >> statement;
		if(statement != "date")
			throw(AWAV_DATE);

		count = 3;
		while(count--)
			if(! ( in >> i) )
				throw(AWAV_DATE_FORMAT);
		in >> c; 
		if(c != ';')
			throw(AWAV_SEMICOLUMN);

		//parse time
		in >> statement;
		if(statement != "time")
			throw(AWAV_TIME);

		count = 3;
		while(count--)
			if(! ( in >> i) )
				throw(AWAV_TIME_FORMAT);
		in >> c; 
		if(c != ';')
			throw(AWAV_SEMICOLUMN);

		//parse name
		in >> statement;
		if(statement != "name")
			throw(AWAV_NAME);

		in >> c;
		if(c != '=')
			throw(AWAV_EQUAL_SIGN);

		in >> c;
		if(c != '"')
			throw(AWAV_QUATE);

		str.clear();
		while ( (c = in.get()) != '"' )
		{
			if(c == '\n')
				throw(AWAV_QUATE);
			str.push_back(c);
		}

		in >> c;
		if(c != ';')
			throw(AWAV_SEMICOLUMN);

		//parse type
		in >> statement;
		if(statement != "type")
			throw(AWAV_TYPE);

		in >> c;
		if(c != '=')
			throw(AWAV_EQUAL_SIGN);

		strcpy(buf, "rrect");
		i = 0;
		while( i < strlen(buf))
			in >> buf[i++] >> noskipws;


		if ((waveType==WAVE_RRECT && string(buf) != "rrect") || (waveType==WAVE_CRECT && string(buf) != "crect") ||
								       (waveType==WAVE_POLAR && string(buf) != "polar"))	
			throw(AWAV_WAVETYPE_MISMATCH);

		in >> skipws >> c;
		if(c != ';')
			throw(AWAV_SEMICOLUMN);

		//parse size
		in >> statement;
		if(statement != "size")
			throw(AWAV_SIZE);

		in >> c;
		if(c != '=')
			throw(AWAV_EQUAL_SIGN);

		if(!( in >> u))
			throw(AWAV_SIZE_VALUE);

		points = u;

		//std::cout << "Size = " <<  points << endl;

		in >> c;
		if(c != ';')
			throw(AWAV_SEMICOLUMN);

		//parse sample interval
		in >> statement;
		if(statement != "sample_interval")
			throw(AWAV_SAMPLE_INTERVAL);

		in >> c;
		if(c != '=')
			throw(AWAV_EQUAL_SIGN);
		
		if(!( in >> d  ) )
			throw(AWAV_SAMPLE_RATE_VALUE);
		sampleInterval = d;

		in >> c;
		if(c != ';')
			throw(AWAV_SEMICOLUMN);

		//parse offset
		in >> statement ;
		if(statement != "offset")
			throw(AWAV_OFFSET);

		in >> c;
		if(c != '=')
			throw(AWAV_EQUAL_SIGN);

		float f;
		if(!( in >> f))
			throw(AWAV_OFFSET_VALUE);

		//std::cout << "offset = " <<  f << endl; 
		in >> c;
		if(c != ';')
			throw(AWAV_SEMICOLUMN);

		//////////parse x_units
		strcpy(buf, "x_units ");
		i = 0;
		while( i < strlen(buf))
			in >> buf[i++] >> noskipws;

		statement = buf;
		if(statement != "x_units ")
			goto y_units;
		//throw(AWAV_X_UNITS);
		in >> skipws >> c;
		if(c != '=')
			throw(AWAV_EQUAL_SIGN);

		in >> c;
		if(c != '"')
			throw(AWAV_QUATE);

		str.clear();
		while ( (c = in.get()) != '"' )
		{
			if(c == '\n')
				throw(AWAV_QUATE);
			str.push_back(c);
		}
		//std::cout << "x_units - " << str << endl;
		in >> c;
		if(c != ';')
			throw(AWAV_SEMICOLUMN);

		//////////parse y_units
		strcpy(buf, "y_units ");
		i = 0;
		while( i < strlen(buf))
			in >> buf[i++] >> noskipws;

		statement = buf;
		y_units:if(statement != "y_units ")
			{
				if (waveType==WAVE_POLAR)
					goto ph_units;
				else
					goto pattern;
			}
		//throw(AWAV_Y_UNITS);

		in >> skipws >> c;
		if(c != '=')
			throw(AWAV_EQUAL_SIGN);

		in >> c;
		if(c != '"')
			throw(AWAV_QUATE);

		str.clear();
		while ( (c = in.get()) != '"' )
		{
			if(c == '\n')
				throw(AWAV_QUATE);
			str.push_back(c);
		}
		//std::cout << "y_units - " << str << endl;
		in >> c;
		if(c != ';')
			throw(AWAV_SEMICOLUMN);

		if (waveType==WAVE_POLAR)
		{
			//////////parse ph_units
			strcpy(buf, "ph_units");
			i = 0;
			while( i < strlen(buf))
				in >> buf[i++] >> noskipws;

			statement = buf;
			ph_units:if(statement != "ph_units")
					goto pattern;
			//throw(AWAV_PH_UNITS);

			in >> skipws >> c;
			if(c != '=')
				throw(AWAV_EQUAL_SIGN);

			in >> c;
			if(c != '"')
				throw(AWAV_QUATE);

			str.clear();
			while ( (c = in.get()) != '"' )
			{
				if(c == '\n')
					throw(AWAV_QUATE);
				str.push_back(c);
			}
			//std::cout << "ph_units - " << str << endl;
			in >> c;
			if(c != ';')
				throw(AWAV_SEMICOLUMN);
			//////////
		}

		strcpy(buf, "pattern;");
		i = 0;
		while( i < strlen(buf))
			in >> buf[i++] >> noskipws;

		statement = buf; 
		pattern:if(statement != "pattern;")
			throw(AWAV_PATTERN);

		//in >> skipws >> c;
		//if(c != ';')
			//throw(AWAV_SEMICOLUMN);


		switch (waveType)
		{
			case WAVE_RRECT:
			   {
				//parse !Value
				in >> skipws >> c;
				if(c != '!')
					throw(AWAV_EXCL);

				strcpy(buf, "Value");
				i = 0;
				while( i < strlen(buf))
					in >> buf[i++] >> noskipws;

				if(string(buf) != "Value")
					throw(AWAV_VALUE);
			   }
			   break;
			case WAVE_CRECT:
			   {
				//parse !Value
				in >> skipws >> c;
				if(c != '!')
					throw(AWAV_EXCL);

				strcpy(buf, "Real");
				i = 0;
				while( i < strlen(buf))
					in >> buf[i++] >> noskipws;

				if(string(buf) != "Real")
					throw(AWAV_REAL);
				in >> skipws;

				strcpy(buf, "Imaginary");
				i = 0;
				while( i < strlen(buf))
					in >> buf[i++] >> noskipws;

				if(string(buf) != "Imaginary")
					throw(AWAV_IMAGINARY);

			   }
			   break;
			case WAVE_POLAR:
			   {
				//parse !Value
				in >> skipws >> c;
				if(c != '!')
					throw(AWAV_EXCL);

				strcpy(buf, "Magnitude");
				i = 0;
				while( i < strlen(buf))
					in >> buf[i++] >> noskipws;

				if(string(buf) != "Magnitude")
					throw(AWAV_MAGNITUDE);
				in >> skipws;

				strcpy(buf, "Phase");
				i = 0;
				while( i < strlen(buf))
					in >> buf[i++] >> noskipws;

				if(string(buf) != "Phase")
					throw(AWAV_PHASE);
			   }
			   break;
		};
	
		in >> skipws;
		int numElements = 0; 
		if (waveType==WAVE_RRECT)
			numElements = points;
		else
			numElements = points*2;

		data.Resize(numElements);

		BType* pDataFrom=NULL;
		BType* pDataTo=NULL;
		UTL_SV_Helpers::GetPointers(data, pDataFrom, pDataTo);
		int iter = 0;
		BType* ptr = pDataFrom;

		for (iter = 0; iter < points; ++iter, ++ptr)
		{
			if(!(in >> d ))
				throw(AWAV_INVALID_DATA);
			//data[site*points + i] = (BType) d; 

			*ptr = static_cast<BType>(d);
			// CRECT(REAL, IMAG) and POLAR (MAG, PHASE) data have 2 components
			if (points!=numElements)
			{
				in >> c;
				if(c != ',')
					throw(AWAV_COMMA);

				if(!(in >> d ))
					throw(AWAV_INVALID_DATA);
				//data[site*points + i] = (BType) d; 

				*++ptr = static_cast<BType>(d);
			}

			in >> c;
			if(c != ';')
				throw(AWAV_SEMICOLUMN);

			in >> c;
			if(c != '!')
				throw(AWAV_EXCL);

			if(!( in >> i))
				throw(AWAV_ROW_NUMBER);
		}
		strcpy(buf, "pattern_end");
		i = 0;
		while( i < strlen(buf))
			in >> buf[i++] >> noskipws;

		if(string(buf) != "pattern_end")
			throw(AWAV_PATTERN_END);

		in >> skipws >> c;
		if(c != ';')
			throw(AWAV_SEMICOLUMN);

	}
	catch(UTL_ERR_CODE &err)
	{
    		const char *leaf_result = leafname(fileName); 
		const StringS value = leaf_result;
		UTL_ErrorValueList  value_list;
		value_list.push_back (UTL_ErrorValueInfo("File Name", value));
      		UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "File not found!", 
                             UTL_VOID, (SITE)site, value_list, __FILE__, __LINE__);
	}
	catch(AWAV_ErrorType &err)
	{
    		const char *leaf_result = leafname(fileName); 
		const StringS name = leaf_result;
		UTL_ErrorValueList  value_list;
		value_list.push_back (UTL_ErrorValueInfo("File Name", name));
		const StringS awavError = AWAV_ErrorMessage(err);
		value_list.push_back (UTL_ErrorValueInfo("Format", awavError));
      		UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "File doesn't adhere to AWAV format!", 
                             UTL_VOID, (SITE)site, value_list, __FILE__, __LINE__);
	} 

	catch(ios_base::failure &f)
	{
		UTL_ReportError (UTL_ERR_INVALID_PARAMETER, f.what(), (SITE)site, UTL_VOID, __FILE__, __LINE__);
	} 
  	catch (...) 
	{
        	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unknown Error!", (SITE)site, UTL_VOID, __FILE__, __LINE__);
    	}
}


template <typename MType, typename DType, typename BType>
static void awt_read_wave_per_call(const StringS& Name, const WaveTypeS& Type, MType Data, FloatMRef SampleInterval, UnsignedMRef Points)
{
	if (! awt_path[0]) // if awt_pathnam() not set, use Program dir
		IO.SetWavePath(GetProgramPath());

	int max_dataSize = 0;
	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		stringstream fileName;
		fileName << awt_path << Name << "_site" << *si1 << ".awav";

		int site = *si1;

		FloatS sampleInterval_s = SampleInterval[*si1];
		UnsignedS points_s = Points[*si1];

		DType data_s;
		awt_read_site_wave<DType, BType>(fileName.str().c_str(), Type, data_s, sampleInterval_s, points_s, site);

		if (data_s.GetSize() > max_dataSize)
			max_dataSize = data_s.GetSize();
		else
			data_s.Resize(max_dataSize);

		Data.Resize(max_dataSize);
		Data[*si1] = data_s;

		SampleInterval[*si1] = sampleInterval_s;
		Points[*si1] = points_s;
	}
}


//##############################################################################
//
//      This routine sets the default path for awt waveforms
//
//##############################################################################
 
void UTL_IO::SetWavePath (const StringS& Path)
    {
    UTL_TRACE_BIFS_SSITE();
 	const char *str = Path;
	struct stat stat_info;
	// check if dir exists and assign it to awt_path that will be 
	// used to construct the full pathname in ReadWave/WriteWave
	if (!stat(str, &stat_info))
	{
		// check if last component in path is a direcory
		if(! S_ISDIR(stat_info.st_mode))
		{
			UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Not a directory", 
                         			     NO_SITES, Path, __FILE__, __LINE__);
		}
		else
		{
			if (strlen(str) < MAX_PATH_LEN - 1)
			{
		strcpy(awt_path, str);
		if(awt_path[strlen(awt_path)-1] != '/')
			strcat(awt_path, "/");
	}
		}
	}
	else
	{
		UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "The specified path doesn't exist.", 
                         			     NO_SITES, Path, __FILE__, __LINE__);
	}
    }

//#########################################################################################
//
//      This routine reads an analog time-domain waveform from AWAV(files) into a variable.
//
//#########################################################################################
 
void UTL_IO::ReadWave(const StringS& Name, const WaveTypeS& Type, FloatS1DRef Data, FloatSRef SampleInterval)
    {
	UnsignedS Points;
	ReadWave(Name, Type, Data, SampleInterval, Points);
    }	

void UTL_IO::ReadWave(const StringS& Name, const WaveTypeS& Type, FloatS1DRef Data, FloatSRef SampleInterval, UnsignedSRef Points)
    {
    UTL_TRACE_BIFS_SSITE();
	if(! awt_path[0]) // if awt_pathnam() not set, use Program dir
	{
    		//SetWavePath(getcwd(awt_path, MAX_PATH_LEN));
		SetWavePath(GetProgramPath());
	}
	stringstream fileName;
	fileName << awt_path << Name << ".awav";

	awt_read_site_wave<FloatS1DRef, double>(fileName.str().c_str(), Type, Data, SampleInterval, Points, 0);
    }	

void UTL_IO::ReadWave(const StringS& Name, const WaveTypeS& Type, UnsignedS1DRef Data, FloatSRef SampleInterval)
    {
	UnsignedS Points;
	ReadWave(Name, Type, Data, SampleInterval, Points);
    }	

void UTL_IO::ReadWave(const StringS& Name, const WaveTypeS& Type, UnsignedS1DRef Data, FloatSRef SampleInterval, UnsignedSRef Points)
    {
    UTL_TRACE_BIFS_SSITE();
	if(! awt_path[0]) // if awt_pathnam() not set, use Program dir
		SetWavePath(GetProgramPath());

	stringstream fileName;
	fileName << awt_path << Name << ".awav";

	awt_read_site_wave<UnsignedS1DRef, unsigned>(fileName.str().c_str(), Type, Data, SampleInterval, Points, 0);
    }	

    // multi-site
void UTL_IO::ReadWave(const StringS& Name, const WaveTypeS& Type, FloatM1DRef Data, FloatMRef SampleInterval)
    {
	UnsignedM Points;
	ReadWave(Name, Type, Data, SampleInterval, Points);
    }	


void UTL_IO::ReadWave(const StringS& Name, const WaveTypeS& Type, FloatM1DRef Data, FloatMRef SampleInterval, UnsignedMRef Points)
{
    UTL_TRACE_BIFS_MSITE();
	awt_read_wave_per_call<FloatM1DRef, FloatS1D, double>(Name, Type, Data, SampleInterval, Points);
}	


void UTL_IO::ReadWave(const StringS& Name, const WaveTypeS& Type, UnsignedM1DRef Data, FloatMRef SampleInterval)
    {
	UnsignedM Points;
	ReadWave(Name, Type, Data, SampleInterval, Points);
    }	


void UTL_IO::ReadWave(const StringS& Name, const WaveTypeS& Type, UnsignedM1DRef Data, FloatMRef SampleInterval, UnsignedMRef Points)
{
    UTL_TRACE_BIFS_MSITE();
	awt_read_wave_per_call<UnsignedM1DRef, UnsignedS1D, unsigned>(Name, Type, Data, SampleInterval, Points);
}	


//###############################################################################
//
//     This routine writes an array (analog time-domain waveform) to .awav format
//
//###############################################################################

void UTL_IO::WriteWave(const StringS& Name, const WaveTypeS& Type, const FloatS1D& Data, const FloatS& SampleInterval)
    {
	const UnsignedS Points(UTL_VOID);	
	WriteWave(Name, Type, Data, SampleInterval, Points);
    }	

void UTL_IO::WriteWave(const StringS& Name, const WaveTypeS& Type, const FloatS1D& Data, const FloatS& SampleInterval, const UnsignedS& Points)
    {
    UTL_TRACE_BIFS_SSITE();
	if(! awt_path[0]) // if awt_pathnam() not set, use Program dir
		SetWavePath(GetProgramPath());

	stringstream fileName;
	fileName << awt_path << Name << ".awav";

	double baseType;
	awt_write_site_wave(fileName.str().c_str(), Type, Data, baseType, SampleInterval, Points, 0);
    }	

void UTL_IO::WriteWave(const StringS& Name, const WaveTypeS& Type, const UnsignedS1D& Data, const FloatS& SampleInterval)
    {
	const UnsignedS Points(UTL_VOID);	
	WriteWave(Name, Type, Data, SampleInterval, Points);
    }	

void UTL_IO::WriteWave(const StringS& Name, const WaveTypeS& Type, const UnsignedS1D& Data, const FloatS& SampleInterval, const UnsignedS& Points)
    {
    UTL_TRACE_BIFS_SSITE();
	if(! awt_path[0]) // if awt_pathnam() not set, use Program dir
		SetWavePath(GetProgramPath());

	stringstream fileName;
	fileName << awt_path << Name << ".awav";

	unsigned baseType;
	awt_write_site_wave(fileName.str().c_str(), Type, Data, baseType, SampleInterval, Points, 0);
    }	

   // multi-site
void UTL_IO::WriteWave(const StringS& Name, const WaveTypeS& Type, const FloatM1D& Data, const FloatM& SampleInterval)
    {
	const UnsignedM Points(UTL_VOID);
	WriteWave(Name, Type, Data, SampleInterval, Points);
    }	
void UTL_IO::WriteWave(const StringS& Name, const WaveTypeS& Type, const FloatM1D& Data, const FloatM& SampleInterval, const UnsignedM& Points)
    {
    UTL_TRACE_BIFS_MSITE();
	awt_write_wave_per_call(Name, Type, Data, SampleInterval, Points);
    }	


void UTL_IO::WriteWave(const StringS& Name, const WaveTypeS& Type, const UnsignedM1D& Data, const FloatM& SampleInterval)
    {
	const UnsignedM Points(UTL_VOID);
	WriteWave(Name, Type, Data, SampleInterval, Points);
    }	
void UTL_IO::WriteWave(const StringS& Name, const WaveTypeS& Type, const UnsignedM1D& Data, const FloatM& SampleInterval, const UnsignedM& Points)
    {
    UTL_TRACE_BIFS_MSITE();
	awt_write_wave_per_call(Name, Type, Data, SampleInterval, Points);
    }	

void  awt_write_wave_per_call(const StringS& Name, const WaveTypeS& Type, const BasicVar& Data, const FloatM& SampleInterval, const UnsignedM& Points)
   { 

	if(! awt_path[0]) // if awt_pathnam() not set, use Program dir
		IO.SetWavePath(GetProgramPath());

	if (Data.GetConfig()==SV_ARRAY_M1D)
	{
		for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        	{
			stringstream fileName;
			fileName << awt_path << Name << "_site" << *si1 << ".awav";

			int site = *si1;

			FloatS sampleInterval_s = SampleInterval[*si1];
			UnsignedS points_s(UTL_VOID);
			if (Points!=UTL_VOID){
				points_s = Points[*si1];
			}

			switch (Data.GetType())
			{
			
		   		case SV_FLOAT:
				{
					FloatM1D fData_m = Data.GetFloatM1D();
		        		FloatS1D fData_s = fData_m[*si1];
					double fType;
		        		awt_write_site_wave(fileName.str().c_str(), Type, fData_s, fType, sampleInterval_s, points_s, site);
					//cout << "from awt_write_wave_per_call" << "fData Size=" << fData_s.GetSize() << " Sample=" << sampleInterval_s << " points=" << points_s << endl;

				
				}
				break;
				case SV_UINT:
				{

					UnsignedM1D uData_m = Data.GetUnsignedM1D();
		        		UnsignedS1D uData_s = uData_m[*si1];
					unsigned uType;
		        		awt_write_site_wave(fileName.str().c_str(), Type, uData_s, uType, sampleInterval_s, points_s, site);
					//cout << "from awt_write_wave_per_call" << "uData Size=" << uData_s.GetSize() << " Sample=" << sampleInterval_s << " points=" << points_s << endl;

				}
				break;
				default:
		   		// Error - Illegal type
	           		UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported variable type for Data", 
                   		NO_SITES, UTL_VOID, __FILE__, __LINE__);
		   		return;
			}
                 }
    
	}
	else
	{
		// Error - Illegal type
	        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported config for Data", 
                NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}
	
   }

template< typename DT, typename BT >
void  awt_write_site_wave(const char* fileName, const WaveTypeS& waveType, const DT& data, const BT& baseDataType, const FloatS& sampleInterval, const UnsignedS& points, const int site)
   {
	ofstream fout;
	fout.exceptions ( ios::eofbit | ios::badbit | ios::failbit);	
	try{
		fout.open(fileName, ios::out);
		fout <<  "/* AWAV File created with WriteWave Unison procedure */" << endl;
		fout << endl;
		fout <<  "version awav 0 2 0;" << endl;

		time_t t;
		time(&t);
		char buf[12];
        tm t1;
		struct tm * ti = localtime_r(&t, &t1);

		if(LtxSoftwareUnitTest)
			sprintf(buf, "01 01 2000;");
		else
			strftime(buf, 12, "%m %d %Y;", ti);

		fout <<  "date " <<  buf << endl;

		if(LtxSoftwareUnitTest)
			sprintf(buf, "01 01 01;");
		else
			strftime(buf, 12, "%H %M %S;", ti);

		fout <<  "time " << buf << endl;
		fout << "name = \"" << fileName << "\";" << endl;

		int numElements = 0;
		int numPoints   = 0;

		switch (waveType)
		{
			case WAVE_RRECT:
			   {
			   	fout << "type = rrect;" << endl;
				if (points != UTL_VOID)
				{
					numPoints = points;
					numElements = points;
				}
				else
				{
					numPoints = data.GetSize();
					numElements = data.GetSize();
				}
			   }
			   break;
			case WAVE_CRECT:
			   {
			   	fout << "type = crect;" << endl;
				if (points != UTL_VOID)
				{
					numPoints = points;
					numElements = points*2;
				}
				else
				{
					numPoints = (data.GetSize())/2;
					numElements = data.GetSize();
				}
			   }
			   break;
			case WAVE_POLAR:
			   {
			   	fout << "type = polar;" << endl;
				if (points != UTL_VOID)
				{
					numPoints = points;
					numElements =points*2;
				}
				else
				{
					numPoints = (data.GetSize())/2;
					numElements = data.GetSize();
				}
			   }
			   break;
		};
		
		fout << "size = " << unsigned(numPoints) << ";" << endl;

		fout.setf(ios::scientific, ios::floatfield);
		//fout.precision(sample_type == ST_DOUBLE ? 17 : 9);
		fout.precision(17);
		fout << "sample_interval = " << double(sampleInterval) << ";" << endl;
		fout << "offset = 0.0;" << endl;

		switch (waveType)
		{
			case WAVE_RRECT:
			   {
				fout << "x_units = \"s \"; "<< endl;
				fout << "y_units = \"V \"; "<< endl;
				fout << "pattern;" << endl;
				fout << "!Value" << endl;
			   }
			   break;
			case WAVE_CRECT:
			   {
				fout << "x_units = \"Hz \"; "<< endl;
				fout << "y_units = \"dBV \"; "<< endl;
				fout << "pattern;" << endl;
				fout << "!Real				Imaginary" << endl;
			   }
			   break;
			case WAVE_POLAR:
			   {
				fout << "x_units = \"Hz \"; "<< endl;
				fout << "y_units = \"dBV \"; "<< endl;
				fout << "ph_units = \"dBV \"; "<< endl;
				fout << "pattern;" << endl;
				fout << "!Magnitude			Phase" << endl;
			   }
			   break;
		};

		const BT* pDataFrom;
		const BT* pDataTo;
		UTL_SV_Helpers::GetPointers(data, pDataFrom, pDataTo);
		int i=0;
		BT* ptr = const_cast<BT*>(pDataFrom);

		if ((pDataTo - pDataFrom) < numElements)
		{
			throw(AWAV_DATASIZE_MISMATCH);
		}

		for (; i < numPoints; ++i, ++ptr)
		{
			double dbl = (double) *ptr;
			fout << showpos << dbl;
			// For CRECT(REAL, IMAG) and POLAR(MAG, PHASE), there are 2 components
			if (numPoints!=numElements)
			{
				double dbl = (double) *++ptr;
				fout << ",	" << dbl;
			}
			fout << ";	!" << noshowpos << i << endl;
		}

		fout << "pattern_end;" << endl << endl;
	}
	catch(AWAV_ErrorType &err)
	{
		UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, AWAV_ErrorMessage(err), (SITE)site, UTL_VOID, __FILE__, __LINE__);

	} 
	catch(ios::failure &f)
	{
		UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, f.what(), (SITE)site, UTL_VOID, __FILE__, __LINE__);
	}
  	catch (...) 
	{
        	UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "An attemp to write a file has failed!", (SITE)site, UTL_VOID, __FILE__, __LINE__);
    	}
	
	fout.close();
   }
  
