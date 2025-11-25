// ****************************** Unison ***************************************
// IOBifs.cpp
// Unit test code for IO Bifs
// ****************************** Unison ***************************************
#include <unistd.h>
#include <BaseObjSupport.h>
#include <Unison.h>		// global definitions
#include <unit_test/LtxSutMacros.h>
#include <errno.h>
#include <sys/time.h>

using namespace std;


#define DIM1 10
#define DIM2 3
#define DIM3 2
#define DIM4 40
#define LESS 10
#define TEMP_STR_SIZE     2048
#define API_TEMP_STR_SIZE 1024
#define ERROR_LIMIT1      1.0e-12
#define ERROR_LIMIT2      1.0e-3
//#define ENA_SCAN_FROM_STDIN

namespace
{

char str[TEMP_STR_SIZE + 30];
char buf[TEMP_STR_SIZE];

//##############################################################################
//########  Functions for initialization Structural Variables  #################
//##############################################################################

// Write bytes big endian
// -----------------------
static void bewrite(char *&p_data, char *p_val, int count)
{
    for (int i = count - 1; i >= 0; i--)
	    *p_data++ = p_val[i];
}

////////////////////////////////////////////////
// Writa data in array by bites with convertion
//----------------------------------------------
// val     - input data
// p_data  - data array pointer (array of bytes)
// Convert - data convertion type
// retval  - size of data array
////////////////////////////////////////////////

static void DataWrite(const int &val, char *&p_data, ConvertFromS &Convert, int &retval)
{
    if (Convert == BIG_ENDIAN_INT32)
    {
    	bewrite(p_data, (char *)&val, sizeof(val));
        retval += sizeof(val);
    }
    else if (Convert == BIG_ENDIAN_INT16)
    {
       	bewrite(p_data, (char *)&val, sizeof(short));
        retval += sizeof(short);
    }
    else
    {
        memcpy(p_data, &val, sizeof(val));
        p_data += sizeof(val);
        retval += sizeof(val);
    }
}

static void DataWrite(const unsigned &val, char *&p_data, ConvertFromS &Convert, int &retval)
{
    if (Convert == BIG_ENDIAN_UNS32)
    {
    	bewrite(p_data, (char *)&val, sizeof(val));
        retval += sizeof(val);
    }
    else if (Convert == BIG_ENDIAN_UNS16)
    {
       	bewrite(p_data, (char *)&val, sizeof(unsigned short));
        retval += sizeof(unsigned short);
    }
    else
    {
        memcpy(p_data, &val, sizeof(val));
        p_data += sizeof(val);
        retval += sizeof(val);
    }
}

static void DataWrite(const double &val, char *&p_data, ConvertFromS &Convert, int &retval)
{
    if (Convert == BIG_ENDIAN_DOUBLE)
    {
    	bewrite(p_data, (char *)&val, sizeof(val));
        retval += sizeof(val);
    }
    else if (Convert == BIG_ENDIAN_FLOAT)
    {
        float fval = val;
    	bewrite(p_data, (char *)&fval, sizeof(fval));
        retval += sizeof(fval);
    }
    else
    {
        memcpy(p_data, &val, sizeof(val));
        p_data += sizeof(val);
        retval += sizeof(val);
    }
}

static void DataWrite(const char *&val, char *&p_data, ConvertFromS &Convert, int &retval)
{
    int len = strlen(val);

    memcpy(p_data, &len, sizeof(len));
    p_data += sizeof(len);
    retval += sizeof(len);
    memcpy(p_data, val, len);
    p_data += len;
    retval += len;
}

static void DataWrite(const bool &val, char *&p_data, ConvertFromS &Convert, int &retval)
{
    memcpy(p_data, &val, sizeof(val));
    p_data += sizeof(val);
    retval += sizeof(val);
}

////////////////////////////////////////////////////////////////////////////////
// 		       Initialization S1D/S2D/S3D/M/M1D/M2D/M3D/SL/ML type Structural Variables and Get data array
//      where:
// SV  - type of Value, must be S1D/S2D/S3D/M/M1D/M2D/M3D/SL/ML (FloatS1D, IntS1D, UnsignedS1D, StringS1D/...)
// DT  - type of val_init array (int, unsigned, double, char*, bool, ...)
//
// value - input value, initialization by values from val_init array
// val_init[] - array what contain input values for initialization
// init_size - size of arrays val_init
// p_data - data array pointer, if NULL then data array don't get
// Convert - data convertion type
//
// return value - size of data array, if data array don't get then 0
////////////////////////////////////////////////////////////////////////////////

template <class SV, class DT>
static int InitData_SV_S1D(SV& value, const DT val_init[], int init_size, char *&p_data = NULL, ConvertFromS Convert = NO_CONVERT)
{
    DT  val;
    int asize = value.GetSize();
    int i_val = 0, iloop;
    int retval = 0;

    for (iloop = 0; iloop < asize; iloop++, i_val = (i_val+1) % init_size)
	{
    	val = val_init[i_val];
    	value[iloop] = val;
    	if (p_data != NULL)
            DataWrite(val, p_data, Convert, retval);
	}
    return retval;
}

template <class SV, class DT>
static int InitData_SV_S2D(SV& value, const DT val_init[], int init_size, char *&p_data = NULL, ConvertFromS Convert = NO_CONVERT)
{
    DT  val;
    int asize = value.GetSize(1);
    int asize2 = value.GetSize(2);
    int i_val = 0, iloop, iloop2;
    int retval = 0;

    for (iloop2 = 0; iloop2 < asize2; iloop2++)
        for (iloop = 0; iloop < asize; iloop++)
        {
        	val = val_init[i_val];
        	value[iloop2][iloop] = val;
        	i_val = (i_val+1) % init_size;
        	if (p_data != NULL)
                DataWrite(val, p_data, Convert, retval);
        }
    return retval;
}

#ifdef ENABLE_3D
template <class SV, class DT>
static int InitData_SV_S3D(SV& value, const DT val_init[], int init_size, char *&p_data = NULL, ConvertFromS Convert = NO_CONVERT)
{
    DT  val;
    int asize = value.GetSize(1);
    int asize2 = value.GetSize(2);
    int asize3 = value.GetSize(3);
    int i_val = 0, iloop, iloop2, iloop3;
    int retval = 0;

    for (iloop3 = 0; iloop3 < asize3; iloop3++)
    	for (iloop2 = 0; iloop2 < asize2; iloop2++)
    		for (iloop = 0; iloop < asize; iloop++)
			{
            	val = val_init[i_val];
    			value[iloop3][iloop2][iloop] = val;
    			i_val = (i_val+1) % init_size;
    	    	if (p_data != NULL)
    	            DataWrite(val, p_data, Convert, retval);
			}
    return retval;
}
#endif

template <class SV, class DT>
static int InitData_SV_M(SV& value, const DT val_init[], int init_size, char *&p_data = NULL, ConvertFromS Convert = NO_CONVERT)
{
    DT  val;
    int i_val = 0;
    int retval = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
    	val = val_init[i_val];
    	value[*si1] = val;
		i_val = (i_val+1) % init_size;
    	if (p_data != NULL)
            DataWrite(val, p_data, Convert, retval);
	}
    return retval;
}

template <class SV, class DT>
static int InitData_SV_M1D(SV& value, const DT val_init[], int init_size, char *&p_data = NULL, ConvertFromS Convert = NO_CONVERT)
{
    DT  val;
    int asize = value.GetSize();
    int i_val = 0, iloop;
    int retval = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (iloop = 0; iloop < asize; iloop++)
		{
        	val = val_init[i_val];
    		value[*si1][iloop] = val;
    		i_val = (i_val+1) % init_size;
        	if (p_data != NULL)
                DataWrite(val, p_data, Convert, retval);
		}
    return retval;
}

template <class SV, class DT>
static int InitData_SV_M2D(SV& value, const DT val_init[], int init_size, char *&p_data = NULL, ConvertFromS Convert = NO_CONVERT)
{
    DT  val;
    int asize = value.GetSize(1);
    int asize2 = value.GetSize(2);
    int i_val = 0, iloop, iloop2;
    int retval = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            for (iloop = 0; iloop < asize; iloop++)
		    {
           	    val = val_init[i_val];
    		    value[*si1][iloop2][iloop] = val;
    		    i_val = (i_val+1) % init_size;
        	    if (p_data != NULL)
                    DataWrite(val, p_data, Convert, retval);
		    }
    return retval;
}

#ifdef ENABLE_3D
template <class SV, class DT>
static int InitData_SV_M3D(SV& value, const DT val_init[], int init_size, char *&p_data = NULL, ConvertFromS Convert = NO_CONVERT)
{
    DT  val;
    int asize = value.GetSize(1);
    int asize2 = value.GetSize(2);
    int asize3 = value.GetSize(3);
    int i_val = 0, iloop, iloop2, iloop3;
    int retval = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop3 = 0; iloop3 < asize3; iloop3++)
        	for (iloop2 = 0; iloop2 < asize2; iloop2++)
        		for (iloop = 0; iloop < asize; iloop++)
         	    {
                    val = val_init[i_val];
                    value[*si1][iloop3][iloop2][iloop] = val;
                    i_val = (i_val+1) % init_size;
                	if (p_data != NULL)
                        DataWrite(val, p_data, Convert, retval);
       	        }
    return retval;
}
#endif

template <class SV, class DT>
static int InitData_SV_ML(SV& value, const DT val_init[], int init_size, char *&p_data = NULL, ConvertFromS Convert = NO_CONVERT)
{
    DT  val;
    IntM asize = value.GetSize();
    int i_val = 0, iloop;
    int retval = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (iloop = 0; iloop < asize[*si1]; iloop++)
		{
        	val = val_init[i_val];
    		value[*si1][iloop] = val;
    		i_val = (i_val+1) % init_size;
        	if (p_data != NULL)
                DataWrite(val, p_data, Convert, retval);
		}
    return retval;
}

////////////////////////////////////////////////////////////////////////////////////
// Print value to string for different types (int, unsigned, double, char *, bool)
////////////////////////////////////////////////////////////////////////////////////

static void PrintVal(const int &val, char *&pr_str, const char *&unit, double &scale, int &use_space)
{
    const char *format = "%i";

    if (use_space++ > 0)
    {
    	pr_str[0] = ' ';
    	pr_str[1] = 0;
        pr_str++;
    }
    int val_ = int((double)val / scale + ((val < 0) ? -0.5 : 0.5));
    sprintf (pr_str, format, val_);
    if (unit != NULL)
 	    strcat (pr_str, unit);
 	pr_str += strlen(pr_str);
    if (pr_str - str > TEMP_STR_SIZE)
    {
    	pr_str = str + TEMP_STR_SIZE;
    	*pr_str = 0;
    }
}

static void PrintVal(const unsigned &val, char *&pr_str, const char *&unit, double &scale, int &use_space)
{
    const char *format = "%u";

    if (use_space++ > 0)
    {
    	pr_str[0] = ' ';
    	pr_str[1] = 0;
        pr_str++;
    }
    unsigned val_ = unsigned((double)val / scale + 0.5);
    sprintf (pr_str, format, val_);
    if (unit != NULL)
 	    strcat (pr_str, unit);
 	pr_str += strlen(pr_str);
    if (pr_str - str > TEMP_STR_SIZE)
    {
    	pr_str = str + TEMP_STR_SIZE;
    	*pr_str = 0;
    }
}

static void PrintVal(const double &val, char *&pr_str, const char *&unit, double &scale, int &use_space)
{
    const char *format = "%f";

    if (use_space++ > 0)
    {
    	pr_str[0] = ' ';
    	pr_str[1] = 0;
        pr_str++;
    }
    double val_ = val / scale;
    sprintf (pr_str, format, val_);
    if (unit != NULL)
 	    strcat (pr_str, unit);
 	pr_str += strlen(pr_str);
    if (pr_str - str > TEMP_STR_SIZE)
    {
    	pr_str = str + TEMP_STR_SIZE;
    	*pr_str = 0;
    }
}

static void PrintVal(const char *&val, char *&pr_str, const char *&unit, double &scale, int &use_space)
{
    const char *format = "%s";

    if (use_space++ > 0)
    {
    	pr_str[0] = ' ';
    	pr_str[1] = 0;
        pr_str++;
    }
    sprintf (pr_str, format, val);
 	pr_str += strlen(pr_str);
    if (pr_str - str > TEMP_STR_SIZE)
    {
    	pr_str = str + TEMP_STR_SIZE;
    	*pr_str = 0;
    }
}

static void PrintVal(const bool &val, char *&pr_str, const char *&unit, double &scale, int &use_space)
{
    if (use_space++ > 0)
    {
    	pr_str[0] = ' ';
    	pr_str[1] = 0;
        pr_str++;
    }
	if (val)
		strcat (pr_str, "True");
	else
		strcat (pr_str, "False");
 	pr_str += strlen(pr_str);
    if (pr_str - str > TEMP_STR_SIZE)
    {
    	pr_str = str + TEMP_STR_SIZE;
    	*pr_str = 0;
    }
}

////////////////////////////////////////////////////////////////////////////////
//  Initialization S1D/S2D/S3D/M/M1D/M2D/M3D/SL/ML type Structural Variables and Get print string
//      where:
// SV  - type of Value, must be S1D/S2D/S3D/M/M1D/M2D/M3D/SL/ML (FloatS1D, IntS1D, UnsignedS1D, StringS1D/...)
// DT  - type of val_init array (int, unsigned, double, char*, bool, ...)
//
// value - input value, initialization by values from val_init array
// val_init[] - array what contain input values for initialization
// init_size - size of arrays val_init
// pr_str - print string pointer in str buffer
// unit - unit string pointer
// scale - scale factor for unit
//
// Note: String maximum size is TEMP_STR_SIZE
////////////////////////////////////////////////////////////////////////////////

template <class SV, class DT>
static void Init_SV_S1D(SV& value, const DT val_init[], int init_size, char *&pr_str, const char *unit = NULL, double scale = 1.0)
{
     int asize = value.GetSize();
     int i_val = 0, iloop;
     int use_space = 0;
     DT val;

    for (iloop = 0; iloop < asize; iloop++, i_val = (i_val+1) % init_size)
	{
    	val = val_init[i_val];
     	value[iloop] = val;
     	if (pr_str - str < TEMP_STR_SIZE)
 		    PrintVal(val, pr_str, unit, scale, use_space);
	}
}

template <class SV, class DT>
static void Init_SV_S2D(SV& value, const DT val_init[], int init_size, char *&pr_str, const char *unit = NULL, double scale = 1.0)
{
    int asize = value.GetSize(1);
    int asize2 = value.GetSize(2);
    int i_val = 0, iloop, iloop2;
    int use_space = 0;
    DT val;

    for (iloop2 = 0; iloop2 < asize2; iloop2++)
        for (iloop = 0; iloop < asize; iloop++)
        {
        	val = val_init[i_val];
        	value[iloop2][iloop] = val;
        	i_val = (i_val+1) % init_size;
         	if (pr_str - str < TEMP_STR_SIZE)
                PrintVal(val, pr_str, unit, scale, use_space);
        }
}

#ifdef ENABLE_3D
template <class SV, class DT>
static void Init_SV_S3D(SV& value, const DT val_init[], int init_size, char *&pr_str, const char *unit = NULL, double scale = 1.0)
{
    int asize = value.GetSize(1);
    int asize2 = value.GetSize(2);
    int asize3 = value.GetSize(3);
    int i_val = 0, iloop, iloop2, iloop3;
    int use_space = 0;
    DT val;

    for (iloop3 = 0; iloop3 < asize3; iloop3++)
    	for (iloop2 = 0; iloop2 < asize2; iloop2++)
    		for (iloop = 0; iloop < asize; iloop++)
			{
    			val = val_init[i_val];
    			value[iloop3][iloop2][iloop] = val;
    			i_val = (i_val+1) % init_size;
    	     	if (pr_str - str < TEMP_STR_SIZE)
                    PrintVal(val, pr_str, unit, scale, use_space);
			}
}
#endif

template <class SV, class DT>
static void Init_SV_M(SV& value, const DT val_init[], int init_size, char *&pr_str, const char *unit = NULL, double scale = 1.0)
{
    int i_val = 0;
    int use_space = 0;
    DT val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
    	val = val_init[i_val];
    	value[*si1] = val;
		i_val = (i_val+1) % init_size;
     	if (pr_str - str < TEMP_STR_SIZE)
            PrintVal(val, pr_str, unit, scale, use_space);
	}
}

template <class SV, class DT>
static void Init_SV_M1D(SV& value, const DT val_init[], int init_size, char *&pr_str, const char *unit = NULL, double scale = 1.0)
{
    int asize = value.GetSize();
    int i_val = 0, iloop;
    int use_space = 0;
    DT val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (iloop = 0; iloop < asize; iloop++)
		{
    		val = val_init[i_val];
    		value[*si1][iloop] = val;
    		i_val = (i_val+1) % init_size;
         	if (pr_str - str < TEMP_STR_SIZE)
                PrintVal(val, pr_str, unit, scale, use_space);
		}
}

template <class SV, class DT>
static void Init_SV_M2D(SV& value, const DT val_init[], int init_size, char *&pr_str, const char *unit = NULL, double scale = 1.0)
{
    int asize = value.GetSize(1);
    int asize2 = value.GetSize(2);
    int i_val = 0, iloop, iloop2;
    int use_space = 0;
    DT val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            for (iloop = 0; iloop < asize; iloop++)
			{
    		    val = val_init[i_val];
    		    value[*si1][iloop2][iloop] = val;
    		    i_val = (i_val+1) % init_size;
    	     	if (pr_str - str < TEMP_STR_SIZE)
    	            PrintVal(val, pr_str, unit, scale, use_space);
			}
}

#ifdef ENABLE_3D
template <class SV, class DT>
static void Init_SV_M3D(SV& value, const DT val_init[], int init_size, char *&pr_str, const char *unit = NULL, double scale = 1.0)
{
    int asize = value.GetSize(1);
    int asize2 = value.GetSize(2);
    int asize3 = value.GetSize(3);
    int i_val = 0, iloop, iloop2, iloop3;
    int use_space = 0;
    DT val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop3 = 0; iloop3 < asize3; iloop3++)
        	for (iloop2 = 0; iloop2 < asize2; iloop2++)
        		for (iloop = 0; iloop < asize; iloop++)
        		{
        			val = val_init[i_val];
        			value[*si1][iloop3][iloop2][iloop] = val;
        			i_val = (i_val+1) % init_size;
        	     	if (pr_str - str < TEMP_STR_SIZE)
        	            PrintVal(val, pr_str, unit, scale, use_space);
        		}
}
#endif

template <class SV, class DT>
static void Init_SV_ML(SV& value, const DT val_init[], int init_size, char *&pr_str, const char *unit = NULL, double scale = 1.0)
{
    IntM asize = value.GetSize();
    int i_val = 0, iloop;
    int use_space = 0;
    DT val;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (iloop = 0; iloop < asize[*si1]; iloop++)
		{
    		val = val_init[i_val];
    		value[*si1][iloop] = val;
    		i_val = (i_val+1) % init_size;
            if (pr_str - str < TEMP_STR_SIZE)
                PrintVal(val, pr_str, unit, scale, use_space);
		}
}

template <class SV1, class DT1>
static void Init_SV_M(SV1& value, const DT1 val_init[], int init_size)
	{
    int i_val = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
		{
    	value[*si1] = val_init[i_val];
		i_val = (i_val+1) % init_size;
		}
	}

template <class SV1, class DT1>
static void Init_SV_M1D(SV1& value, const DT1 val_init[], int init_size)
	{
    int asize = value.GetSize();
    int i_val = 0, iloop;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (iloop = 0; iloop < asize; iloop++)
			{
    		value[*si1][iloop] = val_init[i_val];
    		i_val = (i_val+1) % init_size;
			}
	}

////////////////////////////////////////////////////////////////////////////////
// 		       Initialization S1D type Structural Variables and Get AWAV file contents string
//      where:
// SV  - type of Value, must be S1D (FloatS1D, UnsignedS1D)
// DT  - type of val_init array (unsigned, double)
//
// value       - input value, initialization by values from val_init array
// val_init[]  - array what contain input values for initialization
// init_size   - size of arrays val_init
// init_offset - begin offset in val_init
// pr_str      - print string pointer in str buffer
// filename    - path and file name
// sampleInterval - wave sample interval
// waveType    - type of AWAV file
// date_offset - date stamp offset in str buffer
// time_offset - time stamp offset in str buffer
////////////////////////////////////////////////////////////////////////////////

template <class SV, class DT>
static void InitWave_S1D(SV& value, const DT val_init[], int init_size, int init_offset, char *&pr_str, const char *filename, double sampleInterval,
                         const WaveTypeS &waveType, int &date_offset, int &time_offset)
{
    unsigned asize = value.GetSize();
    int i_val = init_offset;
    int iloop, iline = 0;
    DT  val;
    int numElements, numPoints;
    bool end = false;

	strcpy (pr_str, "/* AWAV File created with WriteWave Unison procedure */\n\nversion awav 0 2 0;\ndate ");
 	pr_str += strlen(pr_str);
 	date_offset = pr_str - str;
    //In unit test don't need to set real date/time
    sprintf(pr_str, "01 01 2000;\ntime ");
 	pr_str += strlen(pr_str);
    time_offset = pr_str - str;
    //In unit test don't need to set real date/time
    sprintf(pr_str, "01 01 01;\nname = \"");
 	pr_str += strlen(pr_str);
	strcpy (pr_str, filename);
    strcat (pr_str, "\";\ntype = ");

    switch (waveType)
    {
        case WAVE_RRECT:
            strcat (pr_str, "rrect;\n");
            numPoints = asize;
            numElements = asize;
            break;
		case WAVE_CRECT:
            strcat (pr_str, "crect;\n");
            numPoints = asize / 2;
            numElements = asize;
            break;
		case WAVE_POLAR:
            strcat (pr_str, "polar;\n");
            numPoints = asize / 2;
            numElements = asize;
	};
 	pr_str += strlen(pr_str);
 	sprintf(pr_str, "size = %u;\nsample_interval = %.17e;\noffset = 0.0;\n", numPoints, sampleInterval);
 	pr_str += strlen(pr_str);
    switch (waveType)
    {
        case WAVE_RRECT:
            strcat (pr_str, "x_units = \"s \"; \ny_units = \"V \"; \npattern;\n!Value\n");
            break;
		case WAVE_CRECT:
            strcat (pr_str, "x_units = \"Hz \"; \ny_units = \"dBV \"; \npattern;\n!Real\t\t\t\tImaginary\n");
            break;
		case WAVE_POLAR:
            strcat (pr_str, "x_units = \"Hz \"; \ny_units = \"dBV \"; \nph_units = \"dBV \"; \npattern;\n!Magnitude\t\t\tPhase\n");
	};
 	pr_str += strlen(pr_str);

	for (iloop = 0; iloop < asize; iloop++, i_val = (i_val+1) % init_size)
	{
    	val = val_init[i_val];
     	value[iloop] = val;
     	if (end || numPoints == numElements)
     	{
            sprintf(pr_str, "%+.17e;\t!%i\n", (double)val, iline++);
            end = false;
        }
     	else
     	{
            sprintf(pr_str, "%+.17e,\t", (double)val);
            end = true;
        }
     	pr_str += strlen(pr_str);
    }
    strcat (pr_str, "pattern_end;\n\n");
}

//////////////////////////////////////////////////////////////////////////////////////////////////////
//       Correct Date and Time Stamp
//----------------------------------------------------------------------------------------------------
//  Check date and time stamps in char buffers str and buf, if need correct these stamps in buffer str
//
// fbuf - first buffer pointer
// sbuf - second buffer pointer
// date_offset - date stamp offset in fbuf and sbuf buffers
// time_offset - time stamp offset in fbuf and sbuf buffers
// time - difference maximum time by seconds for correct
///////////////////////////////////////////////////////////////////////////////////////////////////////
static void CorrectDateTimeStamp(char *fbuf, char *sbuf, int date_offset, int time_offset, int time = 5)
{
    int  year1, year2, month1, month2, day1, day2, hour1, hour2, min1, min2, sec1, sec2;
    int  len;
    bool correct = false;

    if(strncmp(fbuf + date_offset, sbuf + date_offset, 10))
    {
        len = sscanf(fbuf + date_offset, "%d%d%d", &month1, &day1, &year1);
        if (len != 3) return;
        len = sscanf(sbuf + date_offset, "%d%d%d", &month2, &day2, &year2);
        if (len != 3) return;

        if (year1 != year2)
        {
            if (year2 - year1 != 1) return;
            correct = true;
        }

        if (month1 != month2)
        {
            if (correct)
            {
                if (month2 != 1 || month1 != 12) return;
            }
            else
            {
                if (month2 - month1 != 1) return;
                correct = true;
            }
        }
        else
            if (correct) return;

        if (day1 != day2)
        {
            if (correct)
            {
                if (day2 != 1 || day1 < 28) return;
            }
            else
            {
                if (day2 - day1 != 1) return;
                correct = true;
            }
        }
        else
            if (correct) return;
    }

    if(strncmp(fbuf + time_offset, sbuf + time_offset, 8))
    {
        len = sscanf(fbuf + time_offset, "%d%d%d", &hour1, &min1, &sec1);
        if (len != 3) return;
        len = sscanf(sbuf + time_offset, "%d%d%d", &hour2, &min2, &sec2);
        if (len != 3) return;

        if (hour1 != hour2)
        {
            if (correct)
            {
                if (hour2 != 0 || hour1 != 23) return;
            }
            else
            {
                if (hour2 - hour1 != 1) return;
                correct = true;
            }
        }
        else
            if (correct) return;

        if (min1 != min2)
        {
            if (correct)
            {
                if (min2 != 0 || min1 != 59) return;
            }
            else
            {
                if (min2 - min1 != 1) return;
                correct = true;
            }
        }
        else
        {
            if (correct) return;
        }

        if (sec1 != sec2)
        {
            if (correct)
            {
                if (sec2 + 60 - sec1 > time) return;
            }
            else
            {
                if (sec2 - sec1 > time || sec2 - sec1 < 0) return;
                correct = true;
            }
        }
        else
            if (correct) return;
    }
    else
    {
        if (correct) return;
    }

    if (correct)
    {
       memcpy(fbuf + date_offset, sbuf + date_offset, 10);
       memcpy(fbuf + time_offset, sbuf + time_offset, 8);
    }
}
//#############################################################
//################   SPR Verification          ################
//#############################################################

// SPR 142362 - Can't print %
TEST(SPR_142362_Test)
    {
    StringS hasPercent;
    StringS isFormat = "Hopefully this is %d%% correct.\n";
    StringS initFormat = "Hopefully this is %d%% correct.\n";
    StringS isResult = "Hopefully this is 100% correct.\n";

    int retval = IO.Print(hasPercent, isFormat, IntS(100));
    CHECK_EQUAL(isFormat, initFormat);  // Make sure we don't corrupt format string
    CHECK_EQUAL(hasPercent, isResult);
    }


TEST(SPR_131323_Test)
    {
    StringS Dest;
    char dest[128];
    int retval;
    // cout << "About to cause a SigSegv #################################\n" << endl;

    retval = IO.Print(Dest, "This should be a string %s\n", IntS(10));

    // Now it should just handle it and return an error.
    CHECK_EQUAL(retval, -1);
    // cout << "Says we printed " << retval << " values \n #################################" << endl;
    }


TEST(SPR_146398_Test)
    {
    const char *filename = "SPR1";
    StringS Dest;
    StringS Src;
    char dest[128];
    int retval;
    FILE *fp;
    IntS file;

    for (int i = 0; i < 3200 ; i++)
      Src = Src + "a";
    // cout << "About to cause a SigSegv #################################\n" << endl;

    retval = IO.Print(Dest, "This should be a string %s\n", Src);
    CHECK_EQUAL(retval, 3225);

    // cout << "Says we printed " << retval << " values \n #################################" << endl;
    // cout << "[" << Dest << "]" << endl;


    file = IO.Open(filename, "w+");

    retval = 0;
    if (file != 0)
        {
	retval = IO.Print(file,   "This should be a string %s\n", Src);
	IO.Close(file);
	}
    // cout << "Says we printed " << retval << " values \n #################################" << endl;
    CHECK_EQUAL(retval, 3225);
    }




TEST(SPR_152230_Test)
    {
    const char *f1name = "SPR_152230_Test1.txt";
    const char *f2name = "SPR_152230_Test2.txt";

    FILE *fptr, *fptr2;
    //int fptr_no, fptr_no2;
    IntS file, file2;
    IntS retval;
    // ---------------------------------------- Test scan for IntS1D -----------------
    IntS1D resultIntS1D(10);

    //-------- Test scan from string
    retval = IO.Scan("1", "%d", resultIntS1D);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1 9f", "%d", resultIntS1D);
    CHECK_EQUAL(2, retval);

    //-------------- Test scan from file
    fptr = fopen(f1name, "w+");
    //fptr_no = fileno(fptr);

    fptr2 = fopen(f2name, "w+");
    //fptr_no2 = fileno(fptr2);

    if(fptr)
        {
        fputs("1", fptr);
        fclose(fptr);
        }

    if(fptr2)
        {
        fputs("2 q", fptr2);
        fclose(fptr2);
        }


    file = IO.Open(f1name, "r");
    if(file)
        {
        retval = IO.Scan(file, "%d", resultIntS1D);
        CHECK_EQUAL(1, retval);
        }

    file2 = IO.Open(f2name, "r");
    if(file2)
        {
        retval = IO.Scan(file2, "%d", resultIntS1D);
        CHECK_EQUAL(1, retval);
        }
    // ---------------------------------------- Test scan for IntS2D -----------------
    IntS2D resultIntS2D(5,5);

    //-------- Test scan from string
    retval = IO.Scan("1", "%d", resultIntS2D);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("3 4f", "%d", resultIntS2D);
    CHECK_EQUAL(2, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%d", resultIntS2D);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%d", resultIntS2D);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for IntM -----------------
    IntM resultIntM;

    //-------- Test scan from string
    retval = IO.Scan("1", "%d", resultIntM);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1f", "%d", resultIntM);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%d", resultIntM);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%d", resultIntM);
    CHECK_EQUAL(1, retval);
    // ---------------------------------------- Test scan for IntM1D -----------------
    IntM1D resultIntM1D(5);

    //-------- Test scan from string
    retval = IO.Scan("1", "%d", resultIntM1D);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1f", "%d", resultIntM1D);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%d", resultIntM1D);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%d", resultIntM1D);
    CHECK_EQUAL(1, retval);
    // ---------------------------------------- Test scan for IntM2D -----------------
    IntM2D resultIntM2D(2,2);

    //-------- Test scan from string
    retval = IO.Scan("1", "%d", resultIntM2D);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1f", "%d", resultIntM2D);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%d", resultIntM2D);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%d", resultIntM2D);
    CHECK_EQUAL(1, retval);
    // ---------------------------------------- Test scan for IntSL -----------------
    IntSL resultIntSL(5);

    //-------- Test scan from string
    retval = IO.Scan("1", "%d", resultIntSL);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1f", "%d", resultIntSL);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%d", resultIntSL);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%d", resultIntSL);
    CHECK_EQUAL(1, retval);
    // ---------------------------------------- Test scan for IntML -----------------
    IntML resultIntML(5);

    //-------- Test scan from string
    retval = IO.Scan("1", "%d", resultIntML);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1f", "%d", resultIntML);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%d", resultIntML);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%d", resultIntML);
    CHECK_EQUAL(1, retval);
    // ---------------------------------------- Test scan for UnsignedS1D -----------------
    UnsignedS1D resultUnsignedS1D(5);

    //-------- Test scan from string
    retval = IO.Scan("1", "%d", resultUnsignedS1D);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1f", "%d", resultUnsignedS1D);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%d", resultUnsignedS1D);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%d", resultUnsignedS1D);
    CHECK_EQUAL(1, retval);
    // ---------------------------------------- Test scan for UnsignedS2D -----------------
    UnsignedS2D resultUnsignedS2D(2,2);

    //-------- Test scan from string
    retval = IO.Scan("1", "%d", resultUnsignedS2D);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1f", "%d", resultUnsignedS2D);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%d", resultUnsignedS2D);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%d", resultUnsignedS2D);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for UnsignedM -----------------
    UnsignedM resultUnsignedM;

    //-------- Test scan from string
    retval = IO.Scan("1", "%d", resultUnsignedM);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1f", "%d", resultUnsignedM);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%d", resultUnsignedM);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%d", resultUnsignedM);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for UnsignedM1D -----------------
    UnsignedM1D resultUnsignedM1D(5);

    //-------- Test scan from string
    retval = IO.Scan("1", "%d", resultUnsignedM1D);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1f", "%d", resultUnsignedM1D);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%d", resultUnsignedM1D);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%d", resultUnsignedM1D);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for UnsignedM2D -----------------
    UnsignedM2D resultUnsignedM2D(2,2);

    //-------- Test scan from string
    retval = IO.Scan("1", "%d", resultUnsignedM2D);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1f", "%d", resultUnsignedM2D);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%d", resultUnsignedM2D);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%d", resultUnsignedM2D);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for UnsignedSL -----------------
    UnsignedSL resultUnsignedSL(5);

    //-------- Test scan from string
    retval = IO.Scan("1", "%d", resultUnsignedSL);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1f", "%d", resultUnsignedSL);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%d", resultUnsignedSL);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%d", resultUnsignedSL);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for UnsignedML -----------------
    UnsignedML resultUnsignedML(5);

    //-------- Test scan from string
    retval = IO.Scan("1", "%d", resultUnsignedML);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1f", "%d", resultUnsignedML);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%d", resultUnsignedML);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%d", resultUnsignedML);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for FloatS1D -----------------
    FloatS1D resultFloatS1D(5);

    //-------- Test scan from string
    retval = IO.Scan("1.0", "%f", resultFloatS1D);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1.0f", "%f", resultFloatS1D);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%f", resultFloatS1D);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%f", resultFloatS1D);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for FloatS2D -----------------
    FloatS2D resultFloatS2D(2,2);

    //-------- Test scan from string
    retval = IO.Scan("1.0", "%f", resultFloatS2D);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1.0f", "%f", resultFloatS2D);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%f", resultFloatS2D);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%f", resultFloatS2D);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for FloatM -----------------
    FloatM resultFloatM;

    //-------- Test scan from string
    retval = IO.Scan("1.0", "%f", resultFloatM);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1.0f", "%f", resultFloatM);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%f", resultFloatM);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%f", resultFloatM);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for FloatM1D -----------------
    FloatM1D resultFloatM1D(5);

    //-------- Test scan from string
    retval = IO.Scan("1.0", "%f", resultFloatM1D);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1.0f", "%f", resultFloatM1D);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%f", resultFloatM1D);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%f", resultFloatM1D);
    CHECK_EQUAL(1, retval);
    // ---------------------------------------- Test scan for FloatM2D -----------------
    FloatM2D resultFloatM2D(2,2);

    //-------- Test scan from string
    retval = IO.Scan("1.0", "%f", resultFloatM2D);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1.0f", "%f", resultFloatM2D);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%f", resultFloatM2D);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%f", resultFloatM2D);
    CHECK_EQUAL(1, retval);
    // ---------------------------------------- Test scan for FloatSL -----------------
    FloatSL resultFloatSL(5);

    //-------- Test scan from string
    retval = IO.Scan("1.0", "%f", resultFloatSL);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1.0f", "%f", resultFloatSL);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%f", resultFloatSL);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%f", resultFloatSL);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for FloatML -----------------
    FloatML resultFloatML(5);

    //-------- Test scan from string
    retval = IO.Scan("1.0", "%f", resultFloatML);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("1.0f", "%f", resultFloatML);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%f", resultFloatML);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%f", resultFloatML);
    CHECK_EQUAL(1, retval);
    // ---------------------------------------- Test scan for StringS1D -----------------
    StringS1D resultStringS1D(5);

    //-------- Test scan from string
    retval = IO.Scan("AAA", "%s", resultStringS1D);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%s", resultStringS1D);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for StringS2D -----------------
    StringS2D resultStringS2D(2,2);

    //-------- Test scan from string
    retval = IO.Scan("AAA", "%s", resultStringS2D);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%s", resultStringS2D);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for StringM -----------------
    StringM resultStringM;

    //-------- Test scan from string
    retval = IO.Scan("AAA", "%s", resultStringM);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%s", resultStringM);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for StringM1D -----------------
    StringM1D resultStringM1D(5);

    //-------- Test scan from string
    retval = IO.Scan("AAA", "%s", resultStringM1D);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%s", resultStringM1D);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for StringM2D -----------------
    StringM2D resultStringM2D(5,5);

    //-------- Test scan from string
    retval = IO.Scan("AAA", "%s", resultStringM2D);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%s", resultStringM2D);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for StringSL -----------------
    StringSL resultStringSL(5);

    //-------- Test scan from string
    retval = IO.Scan("AAA", "%s", resultStringSL);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%s", resultStringSL);
    CHECK_EQUAL(1, retval);
    // ---------------------------------------- Test scan for StringML -----------------
    StringML resultStringML(5);

    //-------- Test scan from string
    retval = IO.Scan("AAA", "%s", resultStringML);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%s", resultStringML);
    CHECK_EQUAL(1, retval);
    // ---------------------------------------- Test scan for BoolS1D -----------------
    BoolS1D resultBoolS1D(5);

    //-------- Test scan from string
    retval = IO.Scan("true", "%s", resultBoolS1D);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("true f true", "%s", resultBoolS1D);
    CHECK_EQUAL(1, retval);

    // -------- Test scan from file
    IO.Close(file);
    IO.Close(file2);

    fptr = fopen(f1name, "w+");
    //fptr_no = fileno(fptr);

    fptr2 = fopen(f2name, "w+");
    //fptr_no2 = fileno(fptr2);

    if(fptr)
        {
        fputs("true", fptr);
        fclose(fptr);
        }

    if(fptr2)
        {
        fputs("true q", fptr2);
        fclose(fptr2);
        }

    file = IO.Open(f1name, "r");
    if(file)
        {
        retval = IO.Scan(file, "%s", resultBoolS1D);
        CHECK_EQUAL(1, retval);
        //IO.Close(file);
        }

    file2 = IO.Open(f2name, "r");
    if(file2)
        {
        retval = IO.Scan(file2, "%s", resultBoolS1D);
        CHECK_EQUAL(1, retval);
        //IO.Close(file2);
        }
    // ---------------------------------------- Test scan for BoolS2D -----------------
    BoolS2D resultBoolS2D(2,2);

    //-------- Test scan from string
    retval = IO.Scan("true", "%s", resultBoolS2D);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("true f true", "%s", resultBoolS2D);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%s", resultBoolS2D);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%s", resultBoolS2D);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for BoolM -----------------
    BoolM resultBoolM;

    //-------- Test scan from string
    retval = IO.Scan("true", "%s", resultBoolM);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("true f true", "%s", resultBoolM);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%s", resultBoolM);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%s", resultBoolM);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for BoolM1D -----------------
    BoolM1D resultBoolM1D(5);

    //-------- Test scan from string
    retval = IO.Scan("true", "%s", resultBoolM1D);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("true f true", "%s", resultBoolM1D);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%s", resultBoolM1D);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%s", resultBoolM1D);
    CHECK_EQUAL(1, retval);

    // ---------------------------------------- Test scan for BoolM2D -----------------
    BoolM2D resultBoolM2D(2,2);

    //-------- Test scan from string
    retval = IO.Scan("true", "%s", resultBoolM2D);
    CHECK_EQUAL(1, retval);
    retval = IO.Scan("true f true", "%s", resultBoolM2D);
    CHECK_EQUAL(1, retval);

    //-------------- Test scan from file
    IO.SetPosition(file, 0);
    retval = IO.Scan(file, "%s", resultBoolM2D);
    CHECK_EQUAL(1, retval);

    IO.SetPosition(file2, 0);
    retval = IO.Scan(file2, "%s", resultBoolM2D);
    CHECK_EQUAL(1, retval);

    remove(f1name);
    remove(f2name);
    }


//#############################################################
//################   Miscellaneous Functions   ################
//#############################################################

const char *filename = "t1";
const int f_data[14] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, -1};
#define F_DATA_SIZE 14

IntS retval, ivalue, file;
UnsignedS uvalue;
FILE *fp;
int  fp_no;
int  len, tmp;

//----------------------------------------------------------------------------- Test miscellaneous functions -------------------
TEST(Misc_Functions_Test)
{
    BoolS   bvalue;
    StringS svalue;
    IntS    file2;
    FILE    *fp2;
    int     rdata[3];

    // Test Exist
    fp = fopen(filename, "w+");
    if (fp != NULL)
    {
        fwrite(f_data, sizeof(int), F_DATA_SIZE, fp);
    	fclose(fp);
    }
    svalue = filename;
    bvalue = IO.Exist(svalue);
    CHECK_EQUAL(true, bvalue);

    svalue = "t1_not_there";
    bvalue = IO.Exist(svalue);
    CHECK_EQUAL(false, bvalue);

    // Test GetErrorNumber, GetErrorText and ClearError
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(-1, ivalue);

    ivalue = EACCES;
    svalue = IO.GetErrorText(ivalue);
    CHECK_EQUAL("Permission denied", svalue);

    IO.ClearError();
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(0, ivalue);
    svalue = IO.GetErrorText(ivalue);
    CHECK_EQUAL("Success", svalue);

    // Test Open and Close
    svalue = "t1_not_there";
    ivalue = IO.Open(svalue, "r");
    CHECK_EQUAL(0, ivalue);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(ENOENT, ivalue);
    file = IO.Open(filename, "r");
    CHECK(file != 0);

    ivalue = IO.Close(file);
    CHECK_EQUAL(0, ivalue);

    // Test SetPosition and GetPosition
    file = IO.Open(filename, "r");
    CHECK(file != 0);
    ivalue = IO.GetPosition(file);
    CHECK_EQUAL(0, ivalue);
    ivalue = IO.SetPosition(file, (sizeof(int) * 7));
    CHECK_EQUAL(0, ivalue);
    ivalue = IO.GetPosition(file);
    CHECK_EQUAL(sizeof(int) * 7, ivalue);
    tmp = file;
    fp = IO.GetFilePointer(tmp);
    tmp = fread(rdata, sizeof(int), 1, fp);
    CHECK_EQUAL(7, rdata[0]);
    ivalue = IO.GetPosition(file);
    CHECK_EQUAL(sizeof(int) * 8, ivalue);
    ivalue = IO.SetPosition(file, 0);
    CHECK_EQUAL(0, ivalue);
    ivalue = IO.GetPosition(file);
    CHECK_EQUAL(0, ivalue);
    ivalue = IO.SetPosition(file, -1);
    CHECK_EQUAL(0, ivalue);
    ivalue = IO.GetPosition(file);
    CHECK_EQUAL(sizeof(int) * F_DATA_SIZE, ivalue);
    // 32_to_64_porting
    ivalue = IO.SetPosition(file, (-(int)((sizeof(int)) * F_DATA_SIZE)));
    CHECK_EQUAL(0, ivalue);
    ivalue = IO.GetPosition(file);
    CHECK_EQUAL(1, ivalue);
    ivalue = IO.SetPosition(file, (sizeof(int) * (F_DATA_SIZE + 10)));
    CHECK_EQUAL(0, ivalue);
    ivalue = IO.GetPosition(file);
    CHECK_EQUAL(sizeof(int) * (F_DATA_SIZE + 10), ivalue);
    // 32_to_64_porting
    ivalue = IO.SetPosition(file, (-(int)((sizeof(int)) * (F_DATA_SIZE + 1))));
    CHECK_EQUAL(0, ivalue);
    ivalue = IO.GetPosition(file);
    CHECK_EQUAL(0, ivalue);

    // Test Inquire and Truncate
    // 32_to_64_porting
    uvalue = (unsigned)( sizeof(int)) * 20;
    ivalue = IO.Truncate(file, uvalue);
    CHECK_EQUAL(-1, ivalue);
    IO.Close(file);
    file = IO.Open(filename, "r+");
    ivalue = IO.Inquire(file);
    CHECK_EQUAL(sizeof(int) * F_DATA_SIZE, ivalue);
    ivalue = IO.SetPosition(file, (sizeof(int) * 10));
    CHECK_EQUAL(0, ivalue);
    ivalue = IO.Inquire(file);
    CHECK_EQUAL(sizeof(int) * (F_DATA_SIZE - 10), ivalue);
    ivalue = IO.SetPosition(file, -1);
    CHECK_EQUAL(0, ivalue);
    ivalue = IO.Inquire(file);
    CHECK_EQUAL(0, ivalue);
    ivalue = IO.SetPosition(file, (sizeof(int) * 8));
    CHECK_EQUAL(0, ivalue);
    ivalue = IO.Inquire(file);
    CHECK_EQUAL(sizeof(int) * (F_DATA_SIZE - 8), ivalue);
    // 32_to_64_porting
    uvalue = (unsigned)(sizeof(int)) * 10;
    ivalue = IO.Truncate(file, uvalue);
    CHECK_EQUAL(0, ivalue);
    ivalue = IO.Inquire(file);
    CHECK_EQUAL(sizeof(int) * 2, ivalue);

    // Test Flush
    tmp = file;
    fp = IO.GetFilePointer(tmp);
    tmp = fwrite(rdata, sizeof(int), 1, fp);
    file2 = IO.Open(filename, "r");
    IO.SetPosition(file2, (sizeof(int) * 8));
    tmp = file2;
    fp2 = IO.GetFilePointer(tmp);
    tmp = fread(rdata + 1, sizeof(int), 1, fp2);
    CHECK_EQUAL(8, rdata[1]);
    fclose(fp2);
    ivalue = IO.Flush(file);
    CHECK_EQUAL(0, ivalue);
    file2 = IO.Open(filename, "r");
    IO.SetPosition(file2, (sizeof(int) * 8));
    tmp = file2;
    fp2 = IO.GetFilePointer(tmp);
    tmp = fread(rdata + 1, sizeof(int), 1, fp2);
    CHECK_EQUAL(7, rdata[1]);
    fclose(fp2);
    fclose(fp);

    // Test Delete
    svalue = "t1_not_there";
    ivalue = IO.Delete(svalue);
    CHECK_EQUAL(-1, ivalue);
    bvalue = IO.Exist(filename);
    CHECK_EQUAL(true, bvalue);
    ivalue = IO.Delete(filename);
    CHECK_EQUAL(0, ivalue);
    bvalue = IO.Exist(filename);
    CHECK_EQUAL(false, bvalue);
}

//#############################################################
//###############   Print and Scan Functions   ################
//#############################################################

const int idata[8] = {-4000, 101, -202, 5000, 0, 123456, -1, 2000000};
#define IDATA_SIZE 8

StringS PrintString;
IntS1D iValueS1D_(1);
char *pstr;
int  iloop, iloop2, iloop3;
int  sites;
int  str_max_size = 0;

//----------------------------------------------------------------------------- Test print and scan for int --------------------
TEST(Print_Scan_Test_for_Int)
{
	sites = ActiveSites.GetNumSites();
    file = IO.Open(filename, "w+");
    tmp = file;
    fp = IO.GetFilePointer(tmp);
    fp_no = fileno(fp);

	// ---------------------------------------- Test print and scan for IntS --------------------
	IntS   iValueS, iResultS;

	//-------- Test print to string
	pstr = str;
	Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
	iValueS = iValueS1D_[0];
    len = strlen(str);
	retval = IO.Print(PrintString, "%i", iValueS);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    iResultS = -3;
	retval = IO.Scan(PrintString, "%i", iResultS);
    CHECK_EQUAL(1, retval);
    CHECK_EQUAL(iValueS, iResultS);
    IO.ClearError();
	retval = IO.Scan("___", "%i", iResultS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%i", iResultS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i", iValueS);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        iResultS = -3;
    	retval = IO.Scan(file, "%i", iResultS);
        CHECK_EQUAL(1, retval);
        CHECK_EQUAL(iValueS, iResultS);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%i", iResultS);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
	//-------- Test scan from string for 2 arguments
	*pstr = ' ';
	pstr++;
	Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
	PrintString = str;
	ivalue = -3;
	retval = IO.Scan(PrintString, "%i%i", iResultS, ivalue);
	CHECK_EQUAL(2, retval);
	CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr, "mA", 1.0e-3);
	iValueS = iValueS1D_[0];
    len = strlen(str);
	retval = IO.Print(PrintString, "%i[mA]", iValueS);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    iResultS = -3;
	retval = IO.Scan(PrintString, "%i[mA]", iResultS);
    CHECK_EQUAL(1, retval);
    CHECK_EQUAL(iValueS, iResultS);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i[mA]", iValueS);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

    //-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        iResultS = -3;
    	retval = IO.Scan(file, "%i[mA]", iResultS);
        CHECK_EQUAL(1, retval);
        CHECK_EQUAL(iValueS, iResultS);
    }

    //-------- Test print to string and scan from string with format %x
    pstr = str;
    iValueS = idata[0];
    sprintf(pstr, "%x", idata[0]);
    len = strlen(str);
	retval = IO.Print(PrintString, "%x", iValueS);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);
    iResultS = -3;
	retval = IO.Scan(PrintString, "%x", iResultS);
    CHECK_EQUAL(1, retval);
    CHECK_EQUAL(iValueS, iResultS);

    //-------- Test scan from stdin (keyboard)
    #ifdef ENA_SCAN_FROM_STDIN
    cout << "***---------- Test scan from stdin (keyboard) ----------***\nPlease input value: 123456789\n";
    iResultS = -3;
    ivalue = int(stdin);
    retval = IO.Scan(ivalue, "%i", iResultS);
    CHECK_EQUAL(1, retval);
    CHECK_EQUAL(123456789, iResultS);
    #endif

	// ---------------------------------------- Test print and scan for IntS1D ------------------
	IntS1D iValueS1D(DIM1), iResultS1D(DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S1D(iValueS1D, idata, IDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%i", iValueS1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    iResultS1D = -3;
	retval = IO.Scan(PrintString, "%i", iResultS1D);
    CHECK_EQUAL(DIM1, retval);
    CHECK_ARRAY_EQUAL(iValueS1D, iResultS1D, DIM1);
    IO.ClearError();
	retval = IO.Scan("___", "%i", iResultS1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%i", iResultS1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i", iValueS1D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        iResultS1D = -3;
    	retval = IO.Scan(file, "%i", iResultS1D);
        CHECK_EQUAL(DIM1, retval);
        CHECK_ARRAY_EQUAL(iValueS1D, iResultS1D, DIM1);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%i", iResultS1D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
	//-------- Test scan from string for 2 arguments
	*pstr = ' ';
	pstr++;
	Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
	PrintString = str;
	ivalue = -3;
	retval = IO.Scan(PrintString, "%i%i", iResultS1D, ivalue);
	CHECK_EQUAL(DIM1 + 1, retval);
	CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_S1D(iValueS1D, idata, IDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%i[mA]", iValueS1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    iResultS1D = -3;
	retval = IO.Scan(PrintString, "%i[mA]", iResultS1D);
    CHECK_EQUAL(DIM1, retval);
    CHECK_ARRAY_EQUAL(iValueS1D, iResultS1D, DIM1);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i[mA]", iValueS1D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        iResultS1D = -3;
    	retval = IO.Scan(file, "%i[mA]", iResultS1D);
        CHECK_EQUAL(DIM1, retval);
        CHECK_ARRAY_EQUAL(iValueS1D, iResultS1D, DIM1);
    }

	// ---------------------------------------- Test print and scan for IntS2D ------------------
	IntS2D iValueS2D(DIM2, DIM1), iResultS2D(DIM2, DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S2D(iValueS2D, idata, IDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%i", iValueS2D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    iResultS2D = -3;
	retval = IO.Scan(PrintString, "%i", iResultS2D);
    CHECK_EQUAL(DIM2 * DIM1, retval);
    for (iloop = 0; iloop < DIM2; iloop++)
    	CHECK_ARRAY_EQUAL(iValueS2D[iloop], iResultS2D[iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("___", "%i", iResultS2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%i", iResultS2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i", iValueS2D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        iResultS2D = -3;
    	retval = IO.Scan(file, "%i", iResultS2D);
        CHECK_EQUAL(DIM2 * DIM1, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(iValueS2D[iloop], iResultS2D[iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%i", iResultS2D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
	//-------- Test scan from string for 2 arguments
	*pstr = ' ';
	pstr++;
	Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
	PrintString = str;
	ivalue = -3;
	retval = IO.Scan(PrintString, "%i%i", iResultS2D, ivalue);
	CHECK_EQUAL(DIM2 * DIM1 + 1, retval);
	CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_S2D(iValueS2D, idata, IDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%i[mA]", iValueS2D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    iResultS2D = -3;
	retval = IO.Scan(PrintString, "%i[mA]", iResultS2D);
    CHECK_EQUAL(DIM2 * DIM1, retval);
    for (iloop = 0; iloop < DIM2; iloop++)
    	CHECK_ARRAY_EQUAL(iValueS2D[iloop], iResultS2D[iloop], DIM1);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i[mA]", iValueS2D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        iResultS2D = -3;
    	retval = IO.Scan(file, "%i[mA]", iResultS2D);
        CHECK_EQUAL(DIM2 * DIM1, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(iValueS2D[iloop], iResultS2D[iloop], DIM1);
    }

	// ---------------------------------------- Test print and scan for IntS3D ------------------
#ifdef ENABLE_3D
	IntS3D iValueS3D(DIM3, DIM2, DIM1), iResultS3D(DIM3, DIM2, DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S3D(iValueS3D, idata, IDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%i", iValueS3D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    iResultS3D = -3;
	retval = IO.Scan(PrintString, "%i", iResultS3D);
    CHECK_EQUAL(DIM3 * DIM2 * DIM1, retval);
    for (iloop2 = 0; iloop2 < DIM3; iloop2++)
        for (iloop = 0; iloop < DIM2; iloop++)
    	    CHECK_ARRAY_EQUAL(iValueS3D[iloop2][iloop], iResultS3D[iloop2][iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("___", "%i", iResultS3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%i", iResultS3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i", iValueS3D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        iResultS3D = -3;
    	retval = IO.Scan(file, "%i", iResultS3D);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(iValueS3D[iloop2][iloop], iResultS3D[iloop2][iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%i", iResultS3D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
	//-------- Test scan from string for 2 arguments
	*pstr = ' ';
	pstr++;
	Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
	PrintString = str;
	ivalue = -3;
	retval = IO.Scan(PrintString, "%i%i", iResultS3D, ivalue);
	CHECK_EQUAL(DIM3 * DIM2 * DIM1 + 1, retval);
	CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_S3D(iValueS3D, idata, IDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%i[mA]", iValueS3D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    iResultS3D = -3;
	retval = IO.Scan(PrintString, "%i[mA]", iResultS3D);
    CHECK_EQUAL(DIM3 * DIM2 * DIM1, retval);
    for (iloop2 = 0; iloop2 < DIM3; iloop2++)
        for (iloop = 0; iloop < DIM2; iloop++)
    	    CHECK_ARRAY_EQUAL(iValueS3D[iloop2][iloop], iResultS3D[iloop2][iloop], DIM1);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i[mA]", iValueS3D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        iResultS3D = -3;
    	retval = IO.Scan(file, "%i[mA]", iResultS3D);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(iValueS3D[iloop2][iloop], iResultS3D[iloop2][iloop], DIM1);
    }
#endif

	// ---------------------------------------- Test print and scan for IntM --------------------
	IntM   iValueM, iResultM;

	//-------- Test print to string
	pstr = str;
	Init_SV_M(iValueM, idata, IDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%i", iValueM);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    iResultM = -3;
	retval = IO.Scan(PrintString, "%i", iResultM);
    CHECK_EQUAL(sites, retval);
    CHECK_EQUAL(iValueM, iResultM);
    IO.ClearError();
	retval = IO.Scan("___", "%i", iResultM);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%i", iResultM);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i", iValueM);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        iResultM = -3;
    	retval = IO.Scan(file, "%i", iResultM);
        CHECK_EQUAL(sites, retval);
        CHECK_EQUAL(iValueM, iResultM);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%i", iResultM);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%i%i", iResultM, ivalue);
    CHECK_EQUAL(sites + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_M(iValueM, idata, IDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%i[mA]", iValueM);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    iResultM = -3;
	retval = IO.Scan(PrintString, "%i[mA]", iResultM);
    CHECK_EQUAL(sites, retval);
    CHECK_EQUAL(iValueM, iResultM);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i[mA]", iValueM);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        iResultM = -3;
    	retval = IO.Scan(file, "%i[mA]", iResultM);
        CHECK_EQUAL(sites, retval);
        CHECK_EQUAL(iValueM, iResultM);
    }

    // ---------------------------------------- Test print and scan for IntM1D ------------------
	IntM1D iValueM1D(DIM1), iResultM1D(DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_M1D(iValueM1D, idata, IDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%i", iValueM1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    iResultM1D = -3;
	retval = IO.Scan(PrintString, "%i", iResultM1D);
    CHECK_EQUAL(sites * DIM1, retval);
    CHECK_ARRAY_EQUAL(iValueM1D, iResultM1D, DIM1);
    IO.ClearError();
	retval = IO.Scan("___", "%i", iResultM1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%i", iResultM1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i", iValueM1D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        iResultM1D = -3;
    	retval = IO.Scan(file, "%i", iResultM1D);
        CHECK_EQUAL(sites * DIM1, retval);
        CHECK_ARRAY_EQUAL(iValueM1D, iResultM1D, DIM1);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%i", iResultM1D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%i%i", iResultM1D, ivalue);
    CHECK_EQUAL(sites * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_M1D(iValueM1D, idata, IDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%i[mA]", iValueM1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    iResultM1D = -3;
	retval = IO.Scan(PrintString, "%i[mA]", iResultM1D);
    CHECK_EQUAL(sites * DIM1, retval);
    CHECK_ARRAY_EQUAL(iValueM1D, iResultM1D, DIM1);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i[mA]", iValueM1D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        iResultM1D = -3;
    	retval = IO.Scan(file, "%i[mA]", iResultM1D);
        CHECK_EQUAL(sites * DIM1, retval);
        CHECK_ARRAY_EQUAL(iValueM1D, iResultM1D, DIM1);
    }

	// ---------------------------------------- Test print and scan for IntM2D ------------------
	IntM2D iValueM2D(DIM2, DIM1), iResultM2D(DIM2, DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_M2D(iValueM2D, idata, IDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%i", iValueM2D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    iResultM2D = -3;
	retval = IO.Scan(PrintString, "%i", iResultM2D);
    CHECK_EQUAL(sites * DIM2 * DIM1, retval);
    for (iloop = 0; iloop < DIM2; iloop++)
    	CHECK_ARRAY_EQUAL(iValueM2D[iloop], iResultM2D[iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("___", "%i", iResultM2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%i", iResultM2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i", iValueM2D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        iResultM2D = -3;
    	retval = IO.Scan(file, "%i", iResultM2D);
        CHECK_EQUAL(sites * DIM2 * DIM1, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(iValueM2D[iloop], iResultM2D[iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%i", iResultM2D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%i%i", iResultM2D, ivalue);
    CHECK_EQUAL(sites * DIM2 * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_M2D(iValueM2D, idata, IDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%i[mA]", iValueM2D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    iResultM2D = -3;
	retval = IO.Scan(PrintString, "%i[mA]", iResultM2D);
    CHECK_EQUAL(sites * DIM2 * DIM1, retval);
    for (iloop = 0; iloop < DIM2; iloop++)
    	CHECK_ARRAY_EQUAL(iValueM2D[iloop], iResultM2D[iloop], DIM1);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i[mA]", iValueM2D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        iResultM2D = -3;
    	retval = IO.Scan(file, "%i[mA]", iResultM2D);
        CHECK_EQUAL(sites * DIM2 * DIM1, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(iValueM2D[iloop], iResultM2D[iloop], DIM1);
    }

	// ---------------------------------------- Test print and scan for IntM3D ------------------
#ifdef ENABLE_3D
	IntM3D iValueM3D(DIM3, DIM2, DIM1), iResultM3D(DIM3, DIM2, DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_M3D(iValueM3D, idata, IDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%i", iValueM3D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    iResultM3D = -3;
	retval = IO.Scan(PrintString, "%i", iResultM3D);
    CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1, retval);
    for (iloop2 = 0; iloop2 < DIM3; iloop2++)
        for (iloop = 0; iloop < DIM2; iloop++)
    	    CHECK_ARRAY_EQUAL(iValueM3D[iloop2][iloop], iResultM3D[iloop2][iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("___", "%i", iResultM3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%i", iResultM3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i", iValueM3D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        iResultM3D = -3;
    	retval = IO.Scan(file, "%i", iResultM3D);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(iValueM3D[iloop2][iloop], iResultM3D[iloop2][iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%i", iResultM3D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%i%i", iResultM3D, ivalue);
    CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_M3D(iValueM3D, idata, IDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%i[mA]", iValueM3D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    iResultM3D = -3;
	retval = IO.Scan(PrintString, "%i[mA]", iResultM3D);
    CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1, retval);
    for (iloop2 = 0; iloop2 < DIM3; iloop2++)
        for (iloop = 0; iloop < DIM2; iloop++)
    	    CHECK_ARRAY_EQUAL(iValueM3D[iloop2][iloop], iResultM3D[iloop2][iloop], DIM1);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i[mA]", iValueM3D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        iResultM3D = -3;
    	retval = IO.Scan(file, "%i[mA]", iResultM3D);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(iValueM3D[iloop2][iloop], iResultM3D[iloop2][iloop], DIM1);
    }
#endif

	// ---------------------------------------- Test print and scan for IntSL -------------------
	IntSL iValueSL(DIM1), iResultSL(DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S1D(iValueSL, idata, IDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%i", iValueSL);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    for (iloop = 0; iloop < DIM1; iloop++)
        iResultSL[iloop] = -3;
  	retval = IO.Scan(PrintString, "%i", iResultSL);
    CHECK_EQUAL(DIM1, retval);
    for (iloop = 0; iloop < DIM1; iloop++)
        CHECK_EQUAL(iValueSL[iloop], iResultSL[iloop]);
    IO.ClearError();
    retval = IO.Scan("___", "%i", iResultSL);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
    retval = IO.Scan("", "%i", iResultSL);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i", iValueSL);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        for (iloop = 0; iloop < DIM1; iloop++)
            iResultSL[iloop] = -3;
    	retval = IO.Scan(file, "%i", iResultSL);
        CHECK_EQUAL(DIM1, retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(iValueSL[iloop], iResultSL[iloop]);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%i", iResultSL);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%i%i", iResultSL, ivalue);
    CHECK_EQUAL(DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_S1D(iValueSL, idata, IDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%i[mA]", iValueSL);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    for (iloop = 0; iloop < DIM1; iloop++)
        iResultSL[iloop] = -3;
	retval = IO.Scan(PrintString, "%i[mA]", iResultSL);
    CHECK_EQUAL(DIM1, retval);
    for (iloop = 0; iloop < DIM1; iloop++)
        CHECK_EQUAL(iValueSL[iloop], iResultSL[iloop]);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i[mA]", iValueSL);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        for (iloop = 0; iloop < DIM1; iloop++)
            iResultSL[iloop] = -3;
    	retval = IO.Scan(file, "%i[mA]", iResultSL);
        CHECK_EQUAL(DIM1, retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(iValueSL[iloop], iResultSL[iloop]);
    }

	// ---------------------------------------- Test print and scan for IntML -------------------
	IntML iValueML(DIM1), iResultML(DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_ML(iValueML, idata, IDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%i", iValueML);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop = 0; iloop < DIM1; iloop++)
            iResultML[*si1][iloop] = -3;
  	retval = IO.Scan(PrintString, "%i", iResultML);
    CHECK_EQUAL(sites * DIM1, retval);
    for (iloop = 0; iloop < DIM1; iloop++)
        CHECK_EQUAL(iValueML[iloop], iResultML[iloop]);
    IO.ClearError();
    retval = IO.Scan("___", "%i", iResultML);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
    retval = IO.Scan("", "%i", iResultML);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i", iValueML);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            for (iloop = 0; iloop < DIM1; iloop++)
                iResultML[*si1][iloop] = -3;
    	retval = IO.Scan(file, "%i", iResultML);
        CHECK_EQUAL(sites * DIM1, retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(iValueML[iloop], iResultML[iloop]);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%i", iResultML);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%i%i", iResultML, ivalue);
    CHECK_EQUAL(sites * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_ML(iValueML, idata, IDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%i[mA]", iValueML);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop = 0; iloop < DIM1; iloop++)
            iResultML[*si1][iloop] = -3;
	retval = IO.Scan(PrintString, "%i[mA]", iResultML);
    CHECK_EQUAL(sites * DIM1, retval);
    for (iloop = 0; iloop < DIM1; iloop++)
        CHECK_EQUAL(iValueML[iloop], iResultML[iloop]);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%i[mA]", iValueML);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            for (iloop = 0; iloop < DIM1; iloop++)
                iResultML[*si1][iloop] = -3;
    	retval = IO.Scan(file, "%i[mA]", iResultML);
        CHECK_EQUAL(sites * DIM1, retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(iValueML[iloop], iResultML[iloop]);
    }
}


const unsigned udata[8] = {0, 101, 202, 5000, 4000, 123456, 111111, 2111111};
#define UDATA_SIZE 8

//----------------------------------------------------------------------------- Test print and scan for unsigned ---------------
TEST(Print_Scan_Test_for_Unsigned)
{
	// ---------------------------------------- Test print and scan for UnsignedS ---------------
	UnsignedS   uValueS, uResultS;
	UnsignedS1D uValueS1D_(1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S1D(uValueS1D_, udata, UDATA_SIZE, pstr);
	uValueS = uValueS1D_[0];
    len = strlen(str);
	retval = IO.Print(PrintString, "%u", uValueS);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    uResultS = 3;
	retval = IO.Scan(PrintString, "%u", uResultS);
    CHECK_EQUAL(1, retval);
    CHECK_EQUAL(uValueS, uResultS);
    IO.ClearError();
	retval = IO.Scan("___", "%u", uResultS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%u", uResultS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u", uValueS);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        uResultS = 3;
    	retval = IO.Scan(file, "%u", uResultS);
        CHECK_EQUAL(1, retval);
        CHECK_EQUAL(uValueS, uResultS);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%u", uResultS);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%u%i", uResultS, ivalue);
    CHECK_EQUAL(2, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_S1D(uValueS1D_, udata, UDATA_SIZE, pstr, "mA", 1.0e-3);
	uValueS = uValueS1D_[0];
    len = strlen(str);
	retval = IO.Print(PrintString, "%u[mA]", uValueS);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    uResultS = 3;
	retval = IO.Scan(PrintString, "%u[mA]", uResultS);
    CHECK_EQUAL(1, retval);
    CHECK_EQUAL(uValueS, uResultS);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u[mA]", uValueS);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        uResultS = 3;
    	retval = IO.Scan(file, "%u[mA]", uResultS);
        CHECK_EQUAL(1, retval);
        CHECK_EQUAL(uValueS, uResultS);
    }

	// ---------------------------------------- Test print and scan for UnsignedS1D -------------
    UnsignedS1D uValueS1D(DIM1), uResultS1D(DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S1D(uValueS1D, udata, UDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%u", uValueS1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    uResultS1D = 3;
	retval = IO.Scan(PrintString, "%u", uResultS1D);
    CHECK_EQUAL(DIM1, retval);
    CHECK_ARRAY_EQUAL(uValueS1D, uResultS1D, DIM1);
    IO.ClearError();
	retval = IO.Scan("___", "%u", uResultS1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%u", uResultS1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u", uValueS1D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        uResultS1D = 3;
    	retval = IO.Scan(file, "%u", uResultS1D);
        CHECK_EQUAL(DIM1, retval);
        CHECK_ARRAY_EQUAL(uValueS1D, uResultS1D, DIM1);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%u", uResultS1D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%u%i", uResultS1D, ivalue);
    CHECK_EQUAL(DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_S1D(uValueS1D, udata, UDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%u[mA]", uValueS1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    uResultS1D = 3;
	retval = IO.Scan(PrintString, "%u[mA]", uResultS1D);
    CHECK_EQUAL(DIM1, retval);
    CHECK_ARRAY_EQUAL(uValueS1D, uResultS1D, DIM1);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u[mA]", uValueS1D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        uResultS1D = 3;
    	retval = IO.Scan(file, "%u[mA]", uResultS1D);
        CHECK_EQUAL(DIM1, retval);
        CHECK_ARRAY_EQUAL(uValueS1D, uResultS1D, DIM1);
    }

	// ---------------------------------------- Test print and scan for UnsignedS2D -------------
    UnsignedS2D uValueS2D(DIM2, DIM1), uResultS2D(DIM2, DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S2D(uValueS2D, udata, UDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%u", uValueS2D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    uResultS2D = 3;
	retval = IO.Scan(PrintString, "%u", uResultS2D);
    CHECK_EQUAL(DIM2 * DIM1, retval);
    for (iloop = 0; iloop < DIM2; iloop++)
    	CHECK_ARRAY_EQUAL(uValueS2D[iloop], uResultS2D[iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("___", "%u", uResultS2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%u", uResultS2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u", uValueS2D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        uResultS2D = 3;
    	retval = IO.Scan(file, "%u", uResultS2D);
        CHECK_EQUAL(DIM2 * DIM1, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(uValueS2D[iloop], uResultS2D[iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%u", uResultS2D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%u%i", uResultS2D, ivalue);
    CHECK_EQUAL(DIM2 * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_S2D(uValueS2D, udata, UDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%u[mA]", uValueS2D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    uResultS2D = 3;
	retval = IO.Scan(PrintString, "%u[mA]", uResultS2D);
    CHECK_EQUAL(DIM2 * DIM1, retval);
    for (iloop = 0; iloop < DIM2; iloop++)
    	CHECK_ARRAY_EQUAL(uValueS2D[iloop], uResultS2D[iloop], DIM1);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u[mA]", uValueS2D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        uResultS2D = 3;
    	retval = IO.Scan(file, "%u[mA]", uResultS2D);
        CHECK_EQUAL(DIM2 * DIM1, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(uValueS2D[iloop], uResultS2D[iloop], DIM1);
    }

	// ---------------------------------------- Test print and scan for UnsignedS3D -------------
#ifdef ENABLE_3D
    UnsignedS3D uValueS3D(DIM3, DIM2, DIM1), uResultS3D(DIM3, DIM2, DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S3D(uValueS3D, udata, UDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%u", uValueS3D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    uResultS3D = 3;
	retval = IO.Scan(PrintString, "%u", uResultS3D);
    CHECK_EQUAL(DIM3 * DIM2 * DIM1, retval);
    for (iloop2 = 0; iloop2 < DIM3; iloop2++)
        for (iloop = 0; iloop < DIM2; iloop++)
    	    CHECK_ARRAY_EQUAL(uValueS3D[iloop2][iloop], uResultS3D[iloop2][iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("___", "%u", uResultS3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%u", uResultS3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u", uValueS3D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        uResultS3D = 3;
    	retval = IO.Scan(file, "%u", uResultS3D);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(uValueS3D[iloop2][iloop], uResultS3D[iloop2][iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%u", uResultS3D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%u%i", uResultS3D, ivalue);
    CHECK_EQUAL(DIM3 * DIM2 * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_S3D(uValueS3D, udata, UDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%u[mA]", uValueS3D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    uResultS3D = 3;
	retval = IO.Scan(PrintString, "%u[mA]", uResultS3D);
    CHECK_EQUAL(DIM3 * DIM2 * DIM1, retval);
    for (iloop2 = 0; iloop2 < DIM3; iloop2++)
        for (iloop = 0; iloop < DIM2; iloop++)
    	    CHECK_ARRAY_EQUAL(uValueS3D[iloop2][iloop], uResultS3D[iloop2][iloop], DIM1);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u[mA]", uValueS3D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        uResultS3D = 3;
    	retval = IO.Scan(file, "%u[mA]", uResultS3D);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(uValueS3D[iloop2][iloop], uResultS3D[iloop2][iloop], DIM1);
    }
#endif

	// ---------------------------------------- Test print and scan for UnsignedM ---------------
    UnsignedM uValueM, uResultM;

	//-------- Test print to string
	pstr = str;
	Init_SV_M(uValueM, udata, UDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%u", uValueM);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    uResultM = 3;
	retval = IO.Scan(PrintString, "%u", uResultM);
    CHECK_EQUAL(sites, retval);
    CHECK_EQUAL(uValueM, uResultM);
    IO.ClearError();
	retval = IO.Scan("___", "%u", uResultM);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%u", uResultM);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u", uValueM);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        uResultM = 3;
    	retval = IO.Scan(file, "%u", uResultM);
        CHECK_EQUAL(sites, retval);
        CHECK_EQUAL(uValueM, uResultM);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%u", uResultM);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%u%i", uResultM, ivalue);
    CHECK_EQUAL(sites + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_M(uValueM, udata, UDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%u[mA]", uValueM);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    uResultM = 3;
	retval = IO.Scan(PrintString, "%u[mA]", uResultM);
    CHECK_EQUAL(sites, retval);
    CHECK_EQUAL(uValueM, uResultM);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u[mA]", uValueM);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        uResultM = 3;
    	retval = IO.Scan(file, "%u[mA]", uResultM);
        CHECK_EQUAL(sites, retval);
        CHECK_EQUAL(uValueM, uResultM);
    }

    // ---------------------------------------- Test print and scan for UnsignedM1D ------------------
    UnsignedM1D uValueM1D(DIM1), uResultM1D(DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_M1D(uValueM1D, udata, UDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%u", uValueM1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    uResultM1D = 3;
	retval = IO.Scan(PrintString, "%u", uResultM1D);
    CHECK_EQUAL(sites * DIM1, retval);
    CHECK_ARRAY_EQUAL(uValueM1D, uResultM1D, DIM1);
    IO.ClearError();
	retval = IO.Scan("___", "%u", uResultM1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%u", uResultM1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u", uValueM1D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        uResultM1D = 3;
    	retval = IO.Scan(file, "%u", uResultM1D);
        CHECK_EQUAL(sites * DIM1, retval);
        CHECK_ARRAY_EQUAL(uValueM1D, uResultM1D, DIM1);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%u", uResultM1D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%u%i", uResultM1D, ivalue);
    CHECK_EQUAL(sites * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_M1D(uValueM1D, udata, UDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%u[mA]", uValueM1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    uResultM1D = 3;
	retval = IO.Scan(PrintString, "%u[mA]", uResultM1D);
    CHECK_EQUAL(sites * DIM1, retval);
    CHECK_ARRAY_EQUAL(uValueM1D, uResultM1D, DIM1);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u[mA]", uValueM1D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        uResultM1D = 3;
    	retval = IO.Scan(file, "%u[mA]", uResultM1D);
        CHECK_EQUAL(sites * DIM1, retval);
        CHECK_ARRAY_EQUAL(uValueM1D, uResultM1D, DIM1);
    }

	// ---------------------------------------- Test print and scan for UnsignedM2D ------------------
    UnsignedM2D uValueM2D(DIM2, DIM1), uResultM2D(DIM2, DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_M2D(uValueM2D, udata, UDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%u", uValueM2D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    uResultM2D = 3;
	retval = IO.Scan(PrintString, "%u", uResultM2D);
    CHECK_EQUAL(sites * DIM2 * DIM1, retval);
    for (iloop = 0; iloop < DIM2; iloop++)
    	CHECK_ARRAY_EQUAL(uValueM2D[iloop], uResultM2D[iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("___", "%u", uResultM2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%u", uResultM2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u", uValueM2D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        uResultM2D = 3;
    	retval = IO.Scan(file, "%u", uResultM2D);
        CHECK_EQUAL(sites * DIM2 * DIM1, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(uValueM2D[iloop], uResultM2D[iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%u", uResultM2D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%u%i", uResultM2D, ivalue);
    CHECK_EQUAL(sites * DIM2 * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_M2D(uValueM2D, udata, UDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%u[mA]", uValueM2D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    uResultM2D = 3;
	retval = IO.Scan(PrintString, "%u[mA]", uResultM2D);
    CHECK_EQUAL(sites * DIM2 * DIM1, retval);
    for (iloop = 0; iloop < DIM2; iloop++)
    	CHECK_ARRAY_EQUAL(uValueM2D[iloop], uResultM2D[iloop], DIM1);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u[mA]", uValueM2D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        uResultM2D = 3;
    	retval = IO.Scan(file, "%u[mA]", uResultM2D);
        CHECK_EQUAL(sites * DIM2 * DIM1, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(uValueM2D[iloop], uResultM2D[iloop], DIM1);
    }

	// ---------------------------------------- Test print and scan for UnsignedM3D -------------
#ifdef ENABLE_3D
    UnsignedM3D uValueM3D(DIM3, DIM2, DIM1), uResultM3D(DIM3, DIM2, DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_M3D(uValueM3D, udata, UDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%u", uValueM3D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    uResultM3D = 3;
	retval = IO.Scan(PrintString, "%u", uResultM3D);
    CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1, retval);
    for (iloop2 = 0; iloop2 < DIM3; iloop2++)
        for (iloop = 0; iloop < DIM2; iloop++)
    	    CHECK_ARRAY_EQUAL(uValueM3D[iloop2][iloop], uResultM3D[iloop2][iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("___", "%u", uResultM3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%u", uResultM3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u", uValueM3D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        uResultM3D = 3;
    	retval = IO.Scan(file, "%u", uResultM3D);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(uValueM3D[iloop2][iloop], uResultM3D[iloop2][iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%u", uResultM3D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%u%i", uResultM3D, ivalue);
    CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_M3D(uValueM3D, udata, UDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%u[mA]", uValueM3D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    uResultM3D = 3;
	retval = IO.Scan(PrintString, "%u[mA]", uResultM3D);
    CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1, retval);
    for (iloop2 = 0; iloop2 < DIM3; iloop2++)
        for (iloop = 0; iloop < DIM2; iloop++)
    	    CHECK_ARRAY_EQUAL(uValueM3D[iloop2][iloop], uResultM3D[iloop2][iloop], DIM1);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u[mA]", uValueM3D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        uResultM3D = 3;
    	retval = IO.Scan(file, "%u[mA]", uResultM3D);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(uValueM3D[iloop2][iloop], uResultM3D[iloop2][iloop], DIM1);
    }
#endif

	// ---------------------------------------- Test print and scan for UnsignedSL --------------
    UnsignedSL uValueSL(DIM1), uResultSL(DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S1D(uValueSL, udata, UDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%u", uValueSL);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    for (iloop = 0; iloop < DIM1; iloop++)
        uResultSL[iloop] = 3;
  	retval = IO.Scan(PrintString, "%u", uResultSL);
    CHECK_EQUAL(DIM1, retval);
    for (iloop = 0; iloop < DIM1; iloop++)
        CHECK_EQUAL(uValueSL[iloop], uResultSL[iloop]);
    IO.ClearError();
    retval = IO.Scan("___", "%u", uResultSL);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
    retval = IO.Scan("", "%u", uResultSL);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u", uValueSL);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        for (iloop = 0; iloop < DIM1; iloop++)
            uResultSL[iloop] = 3;
    	retval = IO.Scan(file, "%u", uResultSL);
        CHECK_EQUAL(DIM1, retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(uValueSL[iloop], uResultSL[iloop]);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%u", uResultSL);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%u%i", uResultSL, ivalue);
    CHECK_EQUAL(DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_S1D(uValueSL, udata, UDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%u[mA]", uValueSL);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    for (iloop = 0; iloop < DIM1; iloop++)
        uResultSL[iloop] = 3;
	retval = IO.Scan(PrintString, "%u[mA]", uResultSL);
    CHECK_EQUAL(DIM1, retval);
    for (iloop = 0; iloop < DIM1; iloop++)
        CHECK_EQUAL(uValueSL[iloop], uResultSL[iloop]);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u[mA]", uValueSL);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        for (iloop = 0; iloop < DIM1; iloop++)
            uResultSL[iloop] = 3;
    	retval = IO.Scan(file, "%u[mA]", uResultSL);
        CHECK_EQUAL(DIM1, retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(uValueSL[iloop], uResultSL[iloop]);
    }

	// ---------------------------------------- Test print and scan for UnsignedML --------------
    UnsignedML uValueML(DIM1), uResultML(DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_ML(uValueML, udata, UDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%u", uValueML);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop = 0; iloop < DIM1; iloop++)
            uResultML[*si1][iloop] = 3;
  	retval = IO.Scan(PrintString, "%u", uResultML);
    CHECK_EQUAL(sites * DIM1, retval);
    for (iloop = 0; iloop < DIM1; iloop++)
        CHECK_EQUAL(uValueML[iloop], uResultML[iloop]);
    IO.ClearError();
    retval = IO.Scan("___", "%u", uResultML);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
    retval = IO.Scan("", "%u", uResultML);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u", uValueML);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            for (iloop = 0; iloop < DIM1; iloop++)
                uResultML[*si1][iloop] = 3;
    	retval = IO.Scan(file, "%u", uResultML);
        CHECK_EQUAL(sites * DIM1, retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(uValueML[iloop], uResultML[iloop]);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%u", uResultML);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%u%i", uResultML, ivalue);
    CHECK_EQUAL(sites * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_ML(uValueML, udata, UDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%u[mA]", uValueML);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop = 0; iloop < DIM1; iloop++)
            uResultML[*si1][iloop] = 3;
	retval = IO.Scan(PrintString, "%u[mA]", uResultML);
    CHECK_EQUAL(sites * DIM1, retval);
    for (iloop = 0; iloop < DIM1; iloop++)
        CHECK_EQUAL(uValueML[iloop], uResultML[iloop]);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%u[mA]", uValueML);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            for (iloop = 0; iloop < DIM1; iloop++)
                uResultML[*si1][iloop] = 3;
    	retval = IO.Scan(file, "%u[mA]", uResultML);
        CHECK_EQUAL(sites * DIM1, retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(uValueML[iloop], uResultML[iloop]);
    }
}


const double fdata[8] = {0, 101.101, -202.202, 5000., -4000.444, 123456.789, -111.111, 22222.22};
#define FDATA_SIZE 8

//----------------------------------------------------------------------------- Test print and scan for float ------------------
TEST(Print_Scan_Test_for_Float)
{
	// ---------------------------------------- Test print and scan for FloatS ------------------
	FloatS   fValueS, fResultS;
	FloatS1D fValueS1D_(1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S1D(fValueS1D_, fdata, FDATA_SIZE, pstr);
	fValueS = fValueS1D_[0];
    len = strlen(str);
	retval = IO.Print(PrintString, "%f", fValueS);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    fResultS = -3.0;
	retval = IO.Scan(PrintString, "%lf", fResultS);
    CHECK_EQUAL(1, retval);
    CHECK_EQUAL(fValueS, fResultS);
    IO.ClearError();
	retval = IO.Scan("___", "%f", fResultS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%f", fResultS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f", fValueS);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        fResultS = -3.0;
    	retval = IO.Scan(file, "%f", fResultS);
        CHECK_EQUAL(1, retval);
        CHECK_EQUAL(fValueS, fResultS);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%f", fResultS);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%f%i", fResultS, ivalue);
    CHECK_EQUAL(2, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_S1D(fValueS1D_, fdata, FDATA_SIZE, pstr, "mA", 1.0e-3);
	fValueS = fValueS1D_[0];
    len = strlen(str);
	retval = IO.Print(PrintString, "%f[mA]", fValueS);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    fResultS = -3.0;
	retval = IO.Scan(PrintString, "%f[mA]", fResultS);
    CHECK_EQUAL(1, retval);
    CHECK_EQUAL(fValueS, fResultS);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f[mA]", fValueS);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        fResultS = -3.0;
    	retval = IO.Scan(file, "%f[mA]", fResultS);
        CHECK_EQUAL(1, retval);
        CHECK_EQUAL(fValueS, fResultS);
    }

	// ---------------------------------------- Test print and scan for FloatS1D ----------------
    FloatS1D fValueS1D(DIM1), fResultS1D(DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S1D(fValueS1D, fdata, FDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%f", fValueS1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    fResultS1D = -3.0;
	retval = IO.Scan(PrintString, "%f", fResultS1D);
    CHECK_EQUAL(DIM1, retval);
    CHECK_ARRAY_EQUAL(fValueS1D, fResultS1D, DIM1);
    IO.ClearError();
	retval = IO.Scan("___", "%f", fResultS1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%f", fResultS1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f", fValueS1D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        fResultS1D = -3.0;
    	retval = IO.Scan(file, "%f", fResultS1D);
        CHECK_EQUAL(DIM1, retval);
        CHECK_ARRAY_EQUAL(fValueS1D, fResultS1D, DIM1);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%f", fResultS1D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%f%i", fResultS1D, ivalue);
    CHECK_EQUAL(DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_S1D(fValueS1D, fdata, FDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%f[mA]", fValueS1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    fResultS1D = -3.0;
	retval = IO.Scan(PrintString, "%f[mA]", fResultS1D);
    CHECK_EQUAL(DIM1, retval);
    CHECK_ARRAY_EQUAL(fValueS1D, fResultS1D, DIM1);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f[mA]", fValueS1D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        fResultS1D = -3.0;
    	retval = IO.Scan(file, "%f[mA]", fResultS1D);
        CHECK_EQUAL(DIM1, retval);
        CHECK_ARRAY_EQUAL(fValueS1D, fResultS1D, DIM1);
    }

	// ---------------------------------------- Test print and scan for FloatS2D ----------------
    FloatS2D fValueS2D(DIM2, DIM1), fResultS2D(DIM2, DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S2D(fValueS2D, fdata, FDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%f", fValueS2D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    fResultS2D = -3.0;
	retval = IO.Scan(PrintString, "%f", fResultS2D);
    CHECK_EQUAL(DIM2 * DIM1, retval);
    for (iloop = 0; iloop < DIM2; iloop++)
    	CHECK_ARRAY_EQUAL(fValueS2D[iloop], fResultS2D[iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("___", "%f", fResultS2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%f", fResultS2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f", fValueS2D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        fResultS2D = -3.0;
    	retval = IO.Scan(file, "%f", fResultS2D);
        CHECK_EQUAL(DIM2 * DIM1, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(fValueS2D[iloop], fResultS2D[iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%f", fResultS2D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%f%i", fResultS2D, ivalue);
    CHECK_EQUAL(DIM2 * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_S2D(fValueS2D, fdata, FDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%f[mA]", fValueS2D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    fResultS2D = -3.0;
	retval = IO.Scan(PrintString, "%f[mA]", fResultS2D);
    CHECK_EQUAL(DIM2 * DIM1, retval);
    for (iloop = 0; iloop < DIM2; iloop++)
    	CHECK_ARRAY_EQUAL(fValueS2D[iloop], fResultS2D[iloop], DIM1);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f[mA]", fValueS2D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        fResultS2D = -3.0;
    	retval = IO.Scan(file, "%f[mA]", fResultS2D);
        CHECK_EQUAL(DIM2 * DIM1, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(fValueS2D[iloop], fResultS2D[iloop], DIM1);
    }

	// ---------------------------------------- Test print and scan for FloatS3D ----------------
#ifdef ENABLE_3D
    FloatS3D fValueS3D(DIM3, DIM2, DIM1), fResultS3D(DIM3, DIM2, DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S3D(fValueS3D, fdata, FDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%f", fValueS3D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    fResultS3D = -3.0;
	retval = IO.Scan(PrintString, "%f", fResultS3D);
    CHECK_EQUAL(DIM3 * DIM2 * DIM1, retval);
    for (iloop2 = 0; iloop2 < DIM3; iloop2++)
        for (iloop = 0; iloop < DIM2; iloop++)
    	    CHECK_ARRAY_EQUAL(fValueS3D[iloop2][iloop], fResultS3D[iloop2][iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("___", "%f", fResultS3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%f", fResultS3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f", fValueS3D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        fResultS3D = -3.0;
    	retval = IO.Scan(file, "%f", fResultS3D);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(fValueS3D[iloop2][iloop], fResultS3D[iloop2][iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%f", fResultS3D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%f%i", fResultS3D, ivalue);
    CHECK_EQUAL(DIM3 * DIM2 * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_S3D(fValueS3D, fdata, FDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%f[mA]", fValueS3D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    fResultS3D = -3.0;
	retval = IO.Scan(PrintString, "%f[mA]", fResultS3D);
    CHECK_EQUAL(DIM3 * DIM2 * DIM1, retval);
    for (iloop2 = 0; iloop2 < DIM3; iloop2++)
        for (iloop = 0; iloop < DIM2; iloop++)
    	    CHECK_ARRAY_EQUAL(fValueS3D[iloop2][iloop], fResultS3D[iloop2][iloop], DIM1);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f[mA]", fValueS3D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        fResultS3D = -3.0;
    	retval = IO.Scan(file, "%f[mA]", fResultS3D);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(fValueS3D[iloop2][iloop], fResultS3D[iloop2][iloop], DIM1);
    }
#endif

	// ---------------------------------------- Test print and scan for FloatM ------------------
    FloatM fValueM, fResultM;

	//-------- Test print to string
	pstr = str;
	Init_SV_M(fValueM, fdata, FDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%f", fValueM);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    fResultM = -3.0;
	retval = IO.Scan(PrintString, "%f", fResultM);
    CHECK_EQUAL(sites, retval);
    CHECK_EQUAL(fValueM, fResultM);
    IO.ClearError();
	retval = IO.Scan("___", "%f", fResultM);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%f", fResultM);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f", fValueM);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        fResultM = -3.0;
    	retval = IO.Scan(file, "%f", fResultM);
        CHECK_EQUAL(sites, retval);
        CHECK_EQUAL(fValueM, fResultM);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%f", fResultM);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%f%i", fResultM, ivalue);
    CHECK_EQUAL(sites + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_M(fValueM, fdata, FDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%f[mA]", fValueM);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    fResultM = -3.0;
	retval = IO.Scan(PrintString, "%f[mA]", fResultM);
    CHECK_EQUAL(sites, retval);
    CHECK_EQUAL(fValueM, fResultM);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f[mA]", fValueM);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        fResultM = -3.0;
    	retval = IO.Scan(file, "%f[mA]", fResultM);
        CHECK_EQUAL(sites, retval);
        CHECK_EQUAL(fValueM, fResultM);
    }

    // ---------------------------------------- Test print and scan for FloatM1D ----------------
    FloatM1D fValueM1D(DIM1), fResultM1D(DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_M1D(fValueM1D, fdata, FDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%f", fValueM1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    fResultM1D = -3.0;
	retval = IO.Scan(PrintString, "%f", fResultM1D);
    CHECK_EQUAL(sites * DIM1, retval);
    CHECK_ARRAY_EQUAL(fValueM1D, fResultM1D, DIM1);
    IO.ClearError();
	retval = IO.Scan("___", "%f", fResultM1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%f", fResultM1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f", fValueM1D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        fResultM1D = -3.0;
    	retval = IO.Scan(file, "%f", fResultM1D);
        CHECK_EQUAL(sites * DIM1, retval);
        CHECK_ARRAY_EQUAL(fValueM1D, fResultM1D, DIM1);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%f", fResultM1D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%f%i", fResultM1D, ivalue);
    CHECK_EQUAL(sites * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_M1D(fValueM1D, fdata, FDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%f[mA]", fValueM1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    fResultM1D = -3.0;
	retval = IO.Scan(PrintString, "%f[mA]", fResultM1D);
    CHECK_EQUAL(sites * DIM1, retval);
    CHECK_ARRAY_EQUAL(fValueM1D, fResultM1D, DIM1);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f[mA]", fValueM1D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        fResultM1D = -3.0;
    	retval = IO.Scan(file, "%f[mA]", fResultM1D);
        CHECK_EQUAL(sites * DIM1, retval);
        CHECK_ARRAY_EQUAL(fValueM1D, fResultM1D, DIM1);
    }

	// ---------------------------------------- Test print and scan for FloatM2D ----------------
    FloatM2D fValueM2D(DIM2, DIM1), fResultM2D(DIM2, DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_M2D(fValueM2D, fdata, FDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%f", fValueM2D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    fResultM2D = -3.0;
	retval = IO.Scan(PrintString, "%f", fResultM2D);
    CHECK_EQUAL(sites * DIM2 * DIM1, retval);
    for (iloop = 0; iloop < DIM2; iloop++)
    	CHECK_ARRAY_EQUAL(fValueM2D[iloop], fResultM2D[iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("___", "%f", fResultM2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%f", fResultM2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f", fValueM2D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        fResultM2D = -3.0;
    	retval = IO.Scan(file, "%f", fResultM2D);
        CHECK_EQUAL(sites * DIM2 * DIM1, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(fValueM2D[iloop], fResultM2D[iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%f", fResultM2D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%f%i", fResultM2D, ivalue);
    CHECK_EQUAL(sites * DIM2 * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_M2D(fValueM2D, fdata, FDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%f[mA]", fValueM2D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    fResultM2D = -3.0;
	retval = IO.Scan(PrintString, "%f[mA]", fResultM2D);
    CHECK_EQUAL(sites * DIM2 * DIM1, retval);
    for (iloop = 0; iloop < DIM2; iloop++)
    	CHECK_ARRAY_EQUAL(fValueM2D[iloop], fResultM2D[iloop], DIM1);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f[mA]", fValueM2D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        fResultM2D = -3.0;
    	retval = IO.Scan(file, "%f[mA]", fResultM2D);
        CHECK_EQUAL(sites * DIM2 * DIM1, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(fValueM2D[iloop], fResultM2D[iloop], DIM1);
    }

	// ---------------------------------------- Test print and scan for FloatM3D ----------------
#ifdef ENABLE_3D
    FloatM3D fValueM3D(DIM3, DIM2, DIM1), fResultM3D(DIM3, DIM2, DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_M3D(fValueM3D, fdata, FDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%f", fValueM3D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    fResultM3D = -3.0;
	retval = IO.Scan(PrintString, "%f", fResultM3D);
    CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1, retval);
    for (iloop2 = 0; iloop2 < DIM3; iloop2++)
        for (iloop = 0; iloop < DIM2; iloop++)
    	    CHECK_ARRAY_EQUAL(fValueM3D[iloop2][iloop], fResultM3D[iloop2][iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("___", "%f", fResultM3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("", "%f", fResultM3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f", fValueM3D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        fResultM3D = -3.0;
    	retval = IO.Scan(file, "%f", fResultM3D);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(fValueM3D[iloop2][iloop], fResultM3D[iloop2][iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%f", fResultM3D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%f%i", fResultM3D, ivalue);
    CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_M3D(fValueM3D, fdata, FDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%f[mA]", fValueM3D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    fResultM3D = -3.0;
	retval = IO.Scan(PrintString, "%f[mA]", fResultM3D);
    CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1, retval);
    for (iloop2 = 0; iloop2 < DIM3; iloop2++)
        for (iloop = 0; iloop < DIM2; iloop++)
    	    CHECK_ARRAY_EQUAL(fValueM3D[iloop2][iloop], fResultM3D[iloop2][iloop], DIM1);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f[mA]", fValueM3D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        fResultM3D = -3.0;
    	retval = IO.Scan(file, "%f[mA]", fResultM3D);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(fValueM3D[iloop2][iloop], fResultM3D[iloop2][iloop], DIM1);
    }
#endif

	// ---------------------------------------- Test print and scan for FloatSL -----------------
    FloatSL fValueSL(DIM1), fResultSL(DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S1D(fValueSL, fdata, FDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%f", fValueSL);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    for (iloop = 0; iloop < DIM1; iloop++)
        fResultSL[iloop] = -3.0;
  	retval = IO.Scan(PrintString, "%f", fResultSL);
    CHECK_EQUAL(DIM1, retval);
    for (iloop = 0; iloop < DIM1; iloop++)
        CHECK_EQUAL(fValueSL[iloop], fResultSL[iloop]);
    IO.ClearError();
    retval = IO.Scan("___", "%f", fResultSL);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
    retval = IO.Scan("", "%f", fResultSL);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f", fValueSL);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        for (iloop = 0; iloop < DIM1; iloop++)
            fResultSL[iloop] = -3.0;
    	retval = IO.Scan(file, "%f", fResultSL);
        CHECK_EQUAL(DIM1, retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(fValueSL[iloop], fResultSL[iloop]);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%f", fResultSL);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%f%i", fResultSL, ivalue);
    CHECK_EQUAL(DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_S1D(fValueSL, fdata, FDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%f[mA]", fValueSL);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    for (iloop = 0; iloop < DIM1; iloop++)
        fResultSL[iloop] = -3.0;
	retval = IO.Scan(PrintString, "%f[mA]", fResultSL);
    CHECK_EQUAL(DIM1, retval);
    for (iloop = 0; iloop < DIM1; iloop++)
        CHECK_EQUAL(fValueSL[iloop], fResultSL[iloop]);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f[mA]", fValueSL);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        for (iloop = 0; iloop < DIM1; iloop++)
            fResultSL[iloop] = -3.0;
    	retval = IO.Scan(file, "%f[mA]", fResultSL);
        CHECK_EQUAL(DIM1, retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(fValueSL[iloop], fResultSL[iloop]);
    }

	// ---------------------------------------- Test print and scan for FloatML -----------------
    FloatML fValueML(DIM1), fResultML(DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_ML(fValueML, fdata, FDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%f", fValueML);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop = 0; iloop < DIM1; iloop++)
            fResultML[*si1][iloop] = -3.0;
  	retval = IO.Scan(PrintString, "%f", fResultML);
    CHECK_EQUAL(sites * DIM1, retval);
    for (iloop = 0; iloop < DIM1; iloop++)
        CHECK_EQUAL(fValueML[iloop], fResultML[iloop]);
    IO.ClearError();
    retval = IO.Scan("___", "%f", fResultML);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
    retval = IO.Scan("", "%f", fResultML);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f", fValueML);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            for (iloop = 0; iloop < DIM1; iloop++)
                fResultML[*si1][iloop] = -3.0;
    	retval = IO.Scan(file, "%f", fResultML);
        CHECK_EQUAL(sites * DIM1, retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(fValueML[iloop], fResultML[iloop]);
        fseek(fp, 0, SEEK_SET);
        fputs("___", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%f", fResultML);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%f%i", fResultML, ivalue);
    CHECK_EQUAL(sites * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print to string with unit
	pstr = str;
	Init_SV_ML(fValueML, fdata, FDATA_SIZE, pstr, "mA", 1.0e-3);
    len = strlen(str);
	retval = IO.Print(PrintString, "%f[mA]", fValueML);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string with unit
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop = 0; iloop < DIM1; iloop++)
            fResultML[*si1][iloop] = -3.0;
	retval = IO.Scan(PrintString, "%f[mA]", fResultML);
    CHECK_EQUAL(sites * DIM1, retval);
    for (iloop = 0; iloop < DIM1; iloop++)
        CHECK_EQUAL(fValueML[iloop], fResultML[iloop]);

	//-------- Test print to file with unit
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%f[mA]", fValueML);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }

	//-------- Test scan from file with unit
        fseek(fp, 0, SEEK_SET);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            for (iloop = 0; iloop < DIM1; iloop++)
                fResultML[*si1][iloop] = -3.0;
    	retval = IO.Scan(file, "%f[mA]", fResultML);
        CHECK_EQUAL(sites * DIM1, retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(fValueML[iloop], fResultML[iloop]);
    }
}


const char* sdata[8] = {"String0", "String1", "String2", "String3", "String4", "String5", "String6", "String7"};
#define SDATA_SIZE 8

//----------------------------------------------------------------------------- Test print and scan for string -----------------
TEST(Print_Scan_Test_for_String)
{
	// ---------------------------------------- Test print and scan for StringS -----------------
	StringS   sValueS, sResultS;
	StringS1D sValueS1D_(1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S1D(sValueS1D_, sdata, SDATA_SIZE, pstr);
	sValueS = sValueS1D_[0];
    len = strlen(str);
	retval = IO.Print(PrintString, "%s", sValueS);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    sResultS = "/";
	retval = IO.Scan(PrintString, "%s", sResultS);
    CHECK_EQUAL(1, retval);
    CHECK_EQUAL(sValueS, sResultS);
    IO.ClearError();
	retval = IO.Scan("", "%s", sResultS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);
    IO.ClearError();
	retval = IO.Scan(PrintString, "%*s", sResultS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%s", sValueS);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        sResultS = "/";
    	retval = IO.Scan(file, "%s", sResultS);
        CHECK_EQUAL(1, retval);
        CHECK_EQUAL(sValueS, sResultS);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%*s", sResultS);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", sResultS);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%s%i", sResultS, ivalue);
    CHECK_EQUAL(2, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

	//-------- Test print long string to string
    sValueS = "";
    strcpy(str, "0123456789");
    len = strlen(str);
    tmp = 0;
    while (tmp < 2 * API_TEMP_STR_SIZE + 30)
    {
    	sValueS += str;
    	tmp += len;
    }
	retval = IO.Print(PrintString, "%s", sValueS);
    CHECK_EQUAL(tmp, retval);
    CHECK_EQUAL(sValueS, PrintString);

    //-------- Test scan long strin from string
    if (TEMP_STR_SIZE >= API_TEMP_STR_SIZE)
    {
        sResultS = "/";
    	pstr = str + len;
    	tmp = 0;
        while (tmp < API_TEMP_STR_SIZE)
        {
            strcpy(pstr, "0123456789");
        	pstr += len;
        	tmp += len;
        }
        str[API_TEMP_STR_SIZE - 1] = 0;
    	retval = IO.Scan(PrintString, "%s", sResultS);
        CHECK_EQUAL(1, retval);
        CHECK_EQUAL(str, sResultS);

    //-------- Test scan long strin from file
        if (fp != NULL)
        {
            sResultS = "/";
            fseek(fp, 0, SEEK_SET);
            ftruncate(fp_no, 0);
            const char *pstr2 = PrintString;
            fputs(pstr2, fp);
            fputs("  ", fp);
            fseek(fp, 0, SEEK_SET);
        	retval = IO.Scan(file, "%s", sResultS);
            CHECK_EQUAL(1, retval);
            CHECK_EQUAL(str, sResultS);
        }
    //-------- Test format string other variants
        sResultS = "/";
    	retval = IO.Scan(PrintString, "%2000s", sResultS);
        CHECK_EQUAL(1, retval);
        CHECK_EQUAL(str, sResultS);
        sResultS = "/";
    	retval = IO.Scan(PrintString, "%100s", sResultS);
        str[100] = 0;
        CHECK_EQUAL(1, retval);
        CHECK_EQUAL(str, sResultS);
        IO.ClearError();
    	retval = IO.Scan(PrintString, "%f", sResultS);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);
    }

	// ---------------------------------------- Test print and scan for StringS1D ---------------
    StringS1D sValueS1D(DIM1), sResultS1D(DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S1D(sValueS1D, sdata, SDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%s", sValueS1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    sResultS1D = "/";
	retval = IO.Scan(PrintString, "%s", sResultS1D);
    CHECK_EQUAL(DIM1, retval);
    CHECK_ARRAY_EQUAL(sValueS1D, sResultS1D, DIM1);
    IO.ClearError();
	retval = IO.Scan("", "%s", sResultS1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);
    IO.ClearError();
	retval = IO.Scan("AAA", "%s", sResultS1D);
    CHECK_EQUAL(1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(0, ivalue);
    IO.ClearError();
	retval = IO.Scan(PrintString, "%*s", sResultS1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%s", sValueS1D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        sResultS1D = "/";
    	retval = IO.Scan(file, "%s", sResultS1D);
        CHECK_EQUAL(DIM1, retval);
        CHECK_ARRAY_EQUAL(sValueS1D, sResultS1D, DIM1);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
        retval = IO.Scan(file, "%*s", sResultS1D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fflush(fp);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", sResultS1D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);

        //-------- Test scan from string for 2 arguments
        *pstr = ' ';
        pstr++;
        Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
        PrintString = str;
        ivalue = -3;
        retval = IO.Scan(PrintString, "%s%i", sResultS1D, ivalue);
        CHECK_EQUAL(DIM1 + 1, retval);
        CHECK_EQUAL(iValueS1D_[0], ivalue);
    }

	// ---------------------------------------- Test print and scan for StringS2D ---------------
    StringS2D sValueS2D(DIM2, DIM1), sResultS2D(DIM2, DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S2D(sValueS2D, sdata, SDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%s", sValueS2D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    sResultS2D = "/";
	retval = IO.Scan(PrintString, "%s", sResultS2D);
    CHECK_EQUAL(DIM2 * DIM1, retval);
    for (iloop = 0; iloop < DIM2; iloop++)
    	CHECK_ARRAY_EQUAL(sValueS2D[iloop], sResultS2D[iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("", "%s", sResultS2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);
    IO.ClearError();
	retval = IO.Scan("AAA", "%s", sResultS2D);
    CHECK_EQUAL(1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(0, ivalue);
    IO.ClearError();
	retval = IO.Scan(PrintString, "%*s", sResultS2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%s", sValueS2D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        sResultS2D = "/";
    	retval = IO.Scan(file, "%s", sResultS2D);
        CHECK_EQUAL(DIM2 * DIM1, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(sValueS2D[iloop], sResultS2D[iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%*s", sResultS2D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fflush(fp);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", sResultS2D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);

        //-------- Test scan from string for 2 arguments
        *pstr = ' ';
        pstr++;
        Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
        PrintString = str;
        ivalue = -3;
        retval = IO.Scan(PrintString, "%s%i", sResultS2D, ivalue);
        CHECK_EQUAL(DIM2 * DIM1 + 1, retval);
        CHECK_EQUAL(iValueS1D_[0], ivalue);
    }

	// ---------------------------------------- Test print and scan for StringS3D ---------------
#ifdef ENABLE_3D
    StringS3D sValueS3D(DIM3, DIM2, DIM1), sResultS3D(DIM3, DIM2, DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S3D(sValueS3D, sdata, SDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%s", sValueS3D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    sResultS3D = "/";
	retval = IO.Scan(PrintString, "%s", sResultS3D);
    CHECK_EQUAL(DIM3 * DIM2 * DIM1, retval);
    for (iloop2 = 0; iloop2 < DIM3; iloop2++)
        for (iloop = 0; iloop < DIM2; iloop++)
    	    CHECK_ARRAY_EQUAL(sValueS3D[iloop2][iloop], sResultS3D[iloop2][iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("", "%s", sResultS3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);
    IO.ClearError();
	retval = IO.Scan("AAA", "%s", sResultS3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan(PrintString, "%*s", sResultS3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%s", sValueS3D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        sResultS3D = "/";
    	retval = IO.Scan(file, "%s", sResultS3D);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(sValueS3D[iloop2][iloop], sResultS3D[iloop2][iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%*s", sResultS3D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fflush(fp);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", sResultS3D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);

        //-------- Test scan from string for 2 arguments
        *pstr = ' ';
        pstr++;
        Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
        PrintString = str;
        ivalue = -3;
        retval = IO.Scan(PrintString, "%s%i", sResultS3D, ivalue);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1 + 1, retval);
        CHECK_EQUAL(iValueS1D_[0], ivalue);
    }
#endif

	// ---------------------------------------- Test print and scan for StringM -----------------
    StringM sValueM, sResultM;

	//-------- Test print to string
	pstr = str;
	Init_SV_M(sValueM, sdata, SDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%s", sValueM);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    sResultM = "/";
	retval = IO.Scan(PrintString, "%s", sResultM);
    CHECK_EQUAL(sites, retval);
    CHECK_EQUAL(sValueM, sResultM);
    IO.ClearError();
	retval = IO.Scan("", "%s", sResultM);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);
    IO.ClearError();
	retval = IO.Scan("AAA", "%s", sResultM);
    CHECK_EQUAL(1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(0, ivalue);
    IO.ClearError();
	retval = IO.Scan(PrintString, "%*s", sResultM);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%s", sValueM);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        sResultM = "/";
    	retval = IO.Scan(file, "%s", sResultM);
        CHECK_EQUAL(sites, retval);
        CHECK_EQUAL(sValueM, sResultM);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%*s", sResultM);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fflush(fp);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", sResultM);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);

        //-------- Test scan from string for 2 arguments
        *pstr = ' ';
        pstr++;
        Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
        PrintString = str;
        ivalue = -3;
        retval = IO.Scan(PrintString, "%s%i", sResultM, ivalue);
        CHECK_EQUAL(sites + 1, retval);
        CHECK_EQUAL(iValueS1D_[0], ivalue);
    }

    // ---------------------------------------- Test print and scan for StringM1D ---------------
    StringM1D sValueM1D(DIM1), sResultM1D(DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_M1D(sValueM1D, sdata, SDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%s", sValueM1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    sResultM1D = "/";
	retval = IO.Scan(PrintString, "%s", sResultM1D);
    CHECK_EQUAL(sites * DIM1, retval);
    CHECK_ARRAY_EQUAL(sValueM1D, sResultM1D, DIM1);
    IO.ClearError();
	retval = IO.Scan("", "%s", sResultM1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);
    IO.ClearError();
	retval = IO.Scan("AAA", "%s", sResultM1D);
    CHECK_EQUAL(1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(0, ivalue);
    IO.ClearError();
	retval = IO.Scan(PrintString, "%*s", sResultM1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%s", sValueM1D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        sResultM1D = "/";
    	retval = IO.Scan(file, "%s", sResultM1D);
        CHECK_EQUAL(sites * DIM1, retval);
        CHECK_ARRAY_EQUAL(sValueM1D, sResultM1D, DIM1);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%*s", sResultM1D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fflush(fp);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", sResultM1D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);

        //-------- Test scan from string for 2 arguments
        *pstr = ' ';
        pstr++;
        Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
        PrintString = str;
        ivalue = -3;
        retval = IO.Scan(PrintString, "%s%i", sResultM1D, ivalue);
        CHECK_EQUAL(sites * DIM1 + 1, retval);
        CHECK_EQUAL(iValueS1D_[0], ivalue);
    }

	// ---------------------------------------- Test print and scan for StringM2D ---------------
    StringM2D sValueM2D(DIM2, DIM1), sResultM2D(DIM2, DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_M2D(sValueM2D, sdata, SDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%s", sValueM2D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    sResultM2D = "/";
	retval = IO.Scan(PrintString, "%s", sResultM2D);
    CHECK_EQUAL(sites * DIM2 * DIM1, retval);
    for (iloop = 0; iloop < DIM2; iloop++)
    	CHECK_ARRAY_EQUAL(sValueM2D[iloop], sResultM2D[iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("", "%s", sResultM2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);
    IO.ClearError();
	retval = IO.Scan("AAA", "%s", sResultM2D);
    CHECK_EQUAL(1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(0, ivalue);
    IO.ClearError();
	retval = IO.Scan(PrintString, "%*s", sResultM2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%s", sValueM2D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        sResultM2D = "/";
    	retval = IO.Scan(file, "%s", sResultM2D);
        CHECK_EQUAL(sites * DIM2 * DIM1, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(sValueM2D[iloop], sResultM2D[iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%*s", sResultM2D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fflush(fp);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", sResultM2D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);

        //-------- Test scan from string for 2 arguments
        *pstr = ' ';
        pstr++;
        Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
        PrintString = str;
        ivalue = -3;
        retval = IO.Scan(PrintString, "%s%i", sResultM2D, ivalue);
        CHECK_EQUAL(sites * DIM2 * DIM1 + 1, retval);
        CHECK_EQUAL(iValueS1D_[0], ivalue);
    }

	// ---------------------------------------- Test print and scan for StringM3D ---------------
#ifdef ENABLE_3D
    StringM3D sValueM3D(DIM3, DIM2, DIM1), sResultM3D(DIM3, DIM2, DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_M3D(sValueM3D, sdata, SDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%s", sValueM3D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    sResultM3D = "/";
	retval = IO.Scan(PrintString, "%s", sResultM3D);
    CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1, retval);
    for (iloop2 = 0; iloop2 < DIM3; iloop2++)
        for (iloop = 0; iloop < DIM2; iloop++)
    	    CHECK_ARRAY_EQUAL(sValueM3D[iloop2][iloop], sResultM3D[iloop2][iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("", "%s", sResultM3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);
    IO.ClearError();
	retval = IO.Scan("AAA", "%s", sResultM3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan(PrintString, "%*s", sResultM3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%s", sValueM3D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        sResultM3D = "/";
    	retval = IO.Scan(file, "%s", sResultM3D);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(sValueM3D[iloop2][iloop], sResultM3D[iloop2][iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%*s", sResultM3D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fflush(fp);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", sResultM3D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);

        //-------- Test scan from string for 2 arguments
        *pstr = ' ';
        pstr++;
        Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
        PrintString = str;
        ivalue = -3;
        retval = IO.Scan(PrintString, "%s%i", sResultM3D, ivalue);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 + 1, retval);
        CHECK_EQUAL(iValueS1D_[0], ivalue);
    }
#endif

	// ---------------------------------------- Test print and scan for StringSL ----------------
    StringSL sValueSL(DIM1), sResultSL(DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_S1D(sValueSL, sdata, SDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%s", sValueSL);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    for (iloop = 0; iloop < DIM1; iloop++)
        sResultSL[iloop] = "/";
  	retval = IO.Scan(PrintString, "%s", sResultSL);
    CHECK_EQUAL(DIM1, retval);
    for (iloop = 0; iloop < DIM1; iloop++)
        CHECK_EQUAL(sValueSL[iloop], sResultSL[iloop]);
    IO.ClearError();
    retval = IO.Scan("", "%s", sResultSL);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);
    IO.ClearError();
	retval = IO.Scan("AAA", "%s", sResultSL);
    CHECK_EQUAL(1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(0, ivalue);
    IO.ClearError();
	retval = IO.Scan(PrintString, "%*s", sResultSL);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%s", sValueSL);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        for (iloop = 0; iloop < DIM1; iloop++)
            sResultSL[iloop] = "/";
    	retval = IO.Scan(file, "%s", sResultSL);
        CHECK_EQUAL(DIM1, retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(sValueSL[iloop], sResultSL[iloop]);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%*s", sResultSL);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fflush(fp);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", sResultSL);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);

        //-------- Test scan from string for 2 arguments
        *pstr = ' ';
        pstr++;
        Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
        PrintString = str;
        ivalue = -3;
        retval = IO.Scan(PrintString, "%s%i", sResultSL, ivalue);
        CHECK_EQUAL(DIM1 + 1, retval);
        CHECK_EQUAL(iValueS1D_[0], ivalue);
    }

	// ---------------------------------------- Test print and scan for StringML ----------------
    StringML sValueML(DIM1), sResultML(DIM1);

	//-------- Test print to string
	pstr = str;
	Init_SV_ML(sValueML, sdata, SDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%s", sValueML);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop = 0; iloop < DIM1; iloop++)
            sResultML[*si1][iloop] = "/";
  	retval = IO.Scan(PrintString, "%s", sResultML);
    CHECK_EQUAL(sites * DIM1, retval);
    for (iloop = 0; iloop < DIM1; iloop++)
        CHECK_EQUAL(sValueML[iloop], sResultML[iloop]);
    IO.ClearError();
    retval = IO.Scan("", "%s", sResultML);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);
    IO.ClearError();
	retval = IO.Scan("AAA", "%s", sResultML);
    CHECK_EQUAL(1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(0, ivalue);
    IO.ClearError();
	retval = IO.Scan(PrintString, "%*s", sResultML);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%s", sValueML);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            for (iloop = 0; iloop < DIM1; iloop++)
                sResultML[*si1][iloop] = "/";
    	retval = IO.Scan(file, "%s", sResultML);
        CHECK_EQUAL(sites * DIM1, retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(sValueML[iloop], sResultML[iloop]);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%*s", sResultML);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fflush(fp);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", sResultML);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);

        //-------- Test scan from string for 2 arguments
        *pstr = ' ';
        pstr++;
        Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
        PrintString = str;
        ivalue = -3;
        retval = IO.Scan(PrintString, "%s%i", sResultML, ivalue);
        CHECK_EQUAL(sites * DIM1 + 1, retval);
        CHECK_EQUAL(iValueS1D_[0], ivalue);
    }
}


const bool    bdata[8] = { true,   false,   true,   false,   false,   true,   true,   false };
const char*  sbdata[8] = {"True", "False", "TRUE", "FALSE", "false", "true", "True", "False"};
const char* sbdata2[8] = {"True", "False", "true", "false", "FALSE", "TRUE", "True", "False"};
#define BDATA_SIZE  8

//----------------------------------------------------------------------------- Test print and scan for bool -------------------
TEST(Print_Scan_Test_for_Bool)
{
	// ---------------------------------------- Test print and scan for BoolS -------------------
	BoolS   bValueS, bResultS;
	BoolS1D bValueS1D_(1);

	//-------- Test print to string
    str[0] = 0;
	pstr = str;
	Init_SV_S1D(bValueS1D_, bdata, BDATA_SIZE, pstr);
	bValueS = bValueS1D_[0];
    len = strlen(str);
	retval = IO.Print(PrintString, "%s", bValueS);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    bResultS = false;
	retval = IO.Scan(PrintString, "%s", bResultS);
    CHECK_EQUAL(1, retval);
    CHECK_EQUAL(bValueS, bResultS);
    IO.ClearError();
	retval = IO.Scan("", "%s", bResultS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);
    IO.ClearError();
	retval = IO.Scan("TRue", "%s", bResultS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan(PrintString, "%*s", bResultS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%s", bValueS);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        bResultS = false;
    	retval = IO.Scan(file, "%s", bResultS);
        CHECK_EQUAL(1, retval);
        CHECK_EQUAL(bValueS, bResultS);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%*s", bResultS);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fflush(fp);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", bResultS);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);
        fseek(fp, 0, SEEK_SET);
        fputs("TRue  ", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", bResultS);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%s%i", bResultS, ivalue);
    CHECK_EQUAL(2, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

    //-------- Test all variants of value names
    bResultS = false;
	retval = IO.Scan("True", "%s", bResultS);
    CHECK_EQUAL(1, retval);
    CHECK_EQUAL(true, bResultS);
    bResultS = false;
	retval = IO.Scan("true", "%s", bResultS);
    CHECK_EQUAL(1, retval);
    CHECK_EQUAL(true, bResultS);
    bResultS = false;
	retval = IO.Scan("TRUE", "%s", bResultS);
    CHECK_EQUAL(1, retval);
    CHECK_EQUAL(true, bResultS);
    bResultS = true;
	retval = IO.Scan("False", "%s", bResultS);
    CHECK_EQUAL(1, retval);
    CHECK_EQUAL(false, bResultS);
    bResultS = true;
	retval = IO.Scan("false", "%s", bResultS);
    CHECK_EQUAL(1, retval);
    CHECK_EQUAL(false, bResultS);
    bResultS = true;
	retval = IO.Scan("FALSE", "%s", bResultS);
    CHECK_EQUAL(1, retval);
    CHECK_EQUAL(false, bResultS);
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fputs("True true TRUE False false FALSE ", fp);
        fseek(fp, 0, SEEK_SET);
        bResultS = false;
    	retval = IO.Scan(file, "%s", bResultS);
        CHECK_EQUAL(1, retval);
        CHECK_EQUAL(true, bResultS);
        bResultS = false;
    	retval = IO.Scan(file, "%s", bResultS);
        CHECK_EQUAL(1, retval);
        CHECK_EQUAL(true, bResultS);
        bResultS = false;
    	retval = IO.Scan(file, "%s", bResultS);
        CHECK_EQUAL(1, retval);
        CHECK_EQUAL(true, bResultS);
        bResultS = true;
    	retval = IO.Scan(file, "%s", bResultS);
        CHECK_EQUAL(1, retval);
        CHECK_EQUAL(false, bResultS);
        bResultS = true;
    	retval = IO.Scan(file, "%s", bResultS);
        CHECK_EQUAL(1, retval);
        CHECK_EQUAL(false, bResultS);
        bResultS = true;
    	retval = IO.Scan(file, "%s", bResultS);
        CHECK_EQUAL(1, retval);
        CHECK_EQUAL(false, bResultS);
    }

    // ---------------------------------------- Test print and scan for BoolS1D -----------------
    BoolS1D bValueS1D(DIM1), bResultS1D(DIM1);
	StringS1D VariantsS1D(DIM1);

	//-------- Test print to string
    str[0] = 0;
	pstr = str;
	Init_SV_S1D(bValueS1D, bdata, BDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%s", bValueS1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    bResultS1D = false;
	retval = IO.Scan(PrintString, "%s", bResultS1D);
    CHECK_EQUAL(DIM1, retval);
    CHECK_ARRAY_EQUAL(bValueS1D, bResultS1D, DIM1);
    IO.ClearError();
	retval = IO.Scan("", "%s", bResultS1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);
    IO.ClearError();
	retval = IO.Scan("TRue", "%s", bResultS1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("True", "%s", bResultS1D);
    CHECK_EQUAL(1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(0, ivalue);
    IO.ClearError();
	retval = IO.Scan(PrintString, "%*s", bResultS1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%s", bValueS1D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        bResultS1D = false;
    	retval = IO.Scan(file, "%s", bResultS1D);
        CHECK_EQUAL(DIM1, retval);
        CHECK_ARRAY_EQUAL(bValueS1D, bResultS1D, DIM1);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%*s", bResultS1D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fflush(fp);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", bResultS1D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);
        fseek(fp, 0, SEEK_SET);
        fputs("TRue  ", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", bResultS1D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%s%i", bResultS1D, ivalue);
    CHECK_EQUAL(DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

    //-------- Test all variants of value names
    str[0] = 0;
	pstr = str;
	Init_SV_S1D(VariantsS1D, sbdata, BDATA_SIZE, pstr);
    len = strlen(str);
	PrintString = str;
    bResultS1D = false;
	retval = IO.Scan(PrintString, "%s", bResultS1D);
    CHECK_EQUAL(DIM1, retval);
    CHECK_ARRAY_EQUAL(bValueS1D, bResultS1D, DIM1);
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fputs(str, fp);
        fputs("  ", fp);
        fseek(fp, 0, SEEK_SET);
        bResultS1D = false;
    	retval = IO.Scan(file, "%s", bResultS1D);
        CHECK_EQUAL(DIM1, retval);
        CHECK_ARRAY_EQUAL(bValueS1D, bResultS1D, DIM1);
    }

	// ---------------------------------------- Test print and scan for BoolS2D -----------------
    BoolS2D bValueS2D(DIM2, DIM1), bResultS2D(DIM2, DIM1);
	StringS2D VariantsS2D(DIM2, DIM1);

	//-------- Test print to string
    str[0] = 0;
	pstr = str;
	Init_SV_S2D(bValueS2D, bdata, BDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%s", bValueS2D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    bResultS2D = false;
	retval = IO.Scan(PrintString, "%s", bResultS2D);
    CHECK_EQUAL(DIM2 * DIM1, retval);
    for (iloop = 0; iloop < DIM2; iloop++)
    	CHECK_ARRAY_EQUAL(bValueS2D[iloop], bResultS2D[iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("", "%s", bResultS2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);
    IO.ClearError();
	retval = IO.Scan("TRue", "%s", bResultS2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("True", "%s", bResultS2D);
    CHECK_EQUAL(1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(0, ivalue);
    IO.ClearError();
	retval = IO.Scan(PrintString, "%*s", bResultS2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%s", bValueS2D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        bResultS2D = false;
    	retval = IO.Scan(file, "%s", bResultS2D);
        CHECK_EQUAL(DIM2 * DIM1, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(bValueS2D[iloop], bResultS2D[iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%*s", bResultS2D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fflush(fp);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", bResultS2D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);
        fseek(fp, 0, SEEK_SET);
        fputs("TRue  ", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", bResultS2D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%s%i", bResultS2D, ivalue);
    CHECK_EQUAL(DIM2 * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

    //-------- Test all variants of value names
    str[0] = 0;
	pstr = str;
	Init_SV_S2D(VariantsS2D, sbdata, BDATA_SIZE, pstr);
    len = strlen(str);
	PrintString = str;
    bResultS2D = false;
	retval = IO.Scan(PrintString, "%s", bResultS2D);
    CHECK_EQUAL(DIM2 * DIM1, retval);
    for (iloop = 0; iloop < DIM2; iloop++)
    	CHECK_ARRAY_EQUAL(bValueS2D[iloop], bResultS2D[iloop], DIM1);
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fputs(str, fp);
        fputs("  ", fp);
        fseek(fp, 0, SEEK_SET);
        bResultS2D = false;
    	retval = IO.Scan(file, "%s", bResultS2D);
        CHECK_EQUAL(DIM2 * DIM1, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(bValueS2D[iloop], bResultS2D[iloop], DIM1);
    }

	// ---------------------------------------- Test print and scan for BoolS3D -----------------
#ifdef ENABLE_3D
    BoolS3D bValueS3D(DIM3, DIM2, DIM1), bResultS3D(DIM3, DIM2, DIM1);
	StringS3D VariantsS3D(DIM3, DIM2, DIM1);

	//-------- Test print to string
    str[0] = 0;
	pstr = str;
	Init_SV_S3D(bValueS3D, bdata, BDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%s", bValueS3D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    bResultS3D = false;
	retval = IO.Scan(PrintString, "%s", bResultS3D);
    CHECK_EQUAL(DIM3 * DIM2 * DIM1, retval);
    for (iloop2 = 0; iloop2 < DIM3; iloop2++)
        for (iloop = 0; iloop < DIM2; iloop++)
    	    CHECK_ARRAY_EQUAL(bValueS3D[iloop2][iloop], bResultS3D[iloop2][iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("", "%s", bResultS3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);
    IO.ClearError();
	retval = IO.Scan("TRue", "%s", bResultS3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("True", "%s", bResultS3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan(PrintString, "%*s", bResultS3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%s", bValueS3D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        bResultS3D = false;
    	retval = IO.Scan(file, "%s", bResultS3D);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(bValueS3D[iloop2][iloop], bResultS3D[iloop2][iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%*s", bResultS3D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fflush(fp);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", bResultS3D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);
        fseek(fp, 0, SEEK_SET);
        fputs("TRue  ", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", bResultS3D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%s%i", bResultS3D, ivalue);
    CHECK_EQUAL(DIM3 * DIM2 * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

    //-------- Test all variants of value names
    str[0] = 0;
	pstr = str;
	Init_SV_S3D(VariantsS3D, sbdata, BDATA_SIZE, pstr);
    len = strlen(str);
	PrintString = str;
    bResultS3D = false;
	retval = IO.Scan(PrintString, "%s", bResultS3D);
    CHECK_EQUAL(DIM3 * DIM2 * DIM1, retval);
    for (iloop2 = 0; iloop2 < DIM3; iloop2++)
        for (iloop = 0; iloop < DIM2; iloop++)
    	    CHECK_ARRAY_EQUAL(bValueS3D[iloop2][iloop], bResultS3D[iloop2][iloop], DIM1);
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fputs(str, fp);
        fputs("  ", fp);
        fseek(fp, 0, SEEK_SET);
        bResultS3D = false;
    	retval = IO.Scan(file, "%s", bResultS3D);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(bValueS3D[iloop2][iloop], bResultS3D[iloop2][iloop], DIM1);
    }
#endif

	// ---------------------------------------- Test print and scan for BoolM -------------------
    BoolM bValueM, bResultM;
	StringM VariantsM;

	//-------- Test print to string
    str[0] = 0;
	pstr = str;
	Init_SV_M(bValueM, bdata, BDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%s", bValueM);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    bResultM = false;
	retval = IO.Scan(PrintString, "%s", bResultM);
    CHECK_EQUAL(sites, retval);
    CHECK_EQUAL(bValueM, bResultM);
    IO.ClearError();
	retval = IO.Scan("", "%s", bResultM);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);
    IO.ClearError();
	retval = IO.Scan("TRue", "%s", bResultM);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("True", "%s", bResultM);
    CHECK_EQUAL(1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(0, ivalue);
    IO.ClearError();
	retval = IO.Scan(PrintString, "%*s", bResultM);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%s", bValueM);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        bResultM = false;
    	retval = IO.Scan(file, "%s", bResultM);
        CHECK_EQUAL(sites, retval);
        CHECK_EQUAL(bValueM, bResultM);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%*s", bResultM);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fflush(fp);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", bResultM);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);
        fseek(fp, 0, SEEK_SET);
        fputs("TRue  ", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", bResultM);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%s%i", bResultM, ivalue);
    CHECK_EQUAL(sites + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

    //-------- Test all variants of value names
    str[0] = 0;
	pstr = str;
	Init_SV_M(VariantsM, sbdata, BDATA_SIZE, pstr);
    len = strlen(str);
	PrintString = str;
    bResultM = false;
	retval = IO.Scan(PrintString, "%s", bResultM);
    CHECK_EQUAL(sites, retval);
    CHECK_EQUAL(bValueM, bResultM);
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fputs(str, fp);
        fputs("  ", fp);
        fseek(fp, 0, SEEK_SET);
        bResultM = false;
    	retval = IO.Scan(file, "%s", bResultM);
        CHECK_EQUAL(sites, retval);
        CHECK_EQUAL(bValueM, bResultM);
    }
	pstr = str;
	Init_SV_M(VariantsM, sbdata2, BDATA_SIZE, pstr);
    len = strlen(str);
	PrintString = str;
    bResultM = false;
	retval = IO.Scan(PrintString, "%s", bResultM);
    CHECK_EQUAL(sites, retval);
    CHECK_EQUAL(bValueM, bResultM);
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fputs(str, fp);
        fputs("  ", fp);
        fseek(fp, 0, SEEK_SET);
        bResultM = false;
    	retval = IO.Scan(file, "%s", bResultM);
        CHECK_EQUAL(sites, retval);
        CHECK_EQUAL(bValueM, bResultM);
    }

    // ---------------------------------------- Test print and scan for BoolM1D -----------------
    BoolM1D bValueM1D(DIM1), bResultM1D(DIM1);
	StringM1D VariantsM1D(DIM1);

	//-------- Test print to string
    str[0] = 0;
	pstr = str;
	Init_SV_M1D(bValueM1D, bdata, BDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%s", bValueM1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    bResultM1D = false;
	retval = IO.Scan(PrintString, "%s", bResultM1D);
    CHECK_EQUAL(sites * DIM1, retval);
    CHECK_ARRAY_EQUAL(bValueM1D, bResultM1D, DIM1);
    IO.ClearError();
	retval = IO.Scan("", "%s", bResultM1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);
    IO.ClearError();
	retval = IO.Scan("TRue", "%s", bResultM1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("True", "%s", bResultM1D);
    CHECK_EQUAL(1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(0, ivalue);
    IO.ClearError();
	retval = IO.Scan(PrintString, "%*s", bResultM1D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%s", bValueM1D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        bResultM1D = false;
    	retval = IO.Scan(file, "%s", bResultM1D);
        CHECK_EQUAL(sites * DIM1, retval);
        CHECK_ARRAY_EQUAL(bValueM1D, bResultM1D, DIM1);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%*s", bResultM1D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fflush(fp);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", bResultM1D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);
        fseek(fp, 0, SEEK_SET);
        fputs("TRue  ", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", bResultM1D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%s%i", bResultM1D, ivalue);
    CHECK_EQUAL(sites * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

    //-------- Test all variants of value names
    str[0] = 0;
	pstr = str;
	Init_SV_M1D(VariantsM1D, sbdata, BDATA_SIZE, pstr);
    len = strlen(str);
	PrintString = str;
    bResultM1D = false;
	retval = IO.Scan(PrintString, "%s", bResultM1D);
    CHECK_EQUAL(sites * DIM1, retval);
    CHECK_ARRAY_EQUAL(bValueM1D, bResultM1D, DIM1);
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fputs(str, fp);
        fputs("  ", fp);
        fseek(fp, 0, SEEK_SET);
        bResultM1D = false;
    	retval = IO.Scan(file, "%s", bResultM1D);
        CHECK_EQUAL(sites * DIM1, retval);
        CHECK_ARRAY_EQUAL(bValueM1D, bResultM1D, DIM1);
    }

	// ---------------------------------------- Test print and scan for BoolM2D -----------------
    BoolM2D bValueM2D(DIM2, DIM1), bResultM2D(DIM2, DIM1);
	StringM2D VariantsM2D(DIM2, DIM1);

	//-------- Test print to string
    str[0] = 0;
	pstr = str;
	Init_SV_M2D(bValueM2D, bdata, BDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%s", bValueM2D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    bResultM2D = false;
	retval = IO.Scan(PrintString, "%s", bResultM2D);
    CHECK_EQUAL(sites * DIM2 * DIM1, retval);
    for (iloop = 0; iloop < DIM2; iloop++)
    	CHECK_ARRAY_EQUAL(bValueM2D[iloop], bResultM2D[iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("", "%s", bResultM2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);
    IO.ClearError();
	retval = IO.Scan("TRue", "%s", bResultM2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("True", "%s", bResultM2D);
    CHECK_EQUAL(1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(0, ivalue);
    IO.ClearError();
	retval = IO.Scan(PrintString, "%*s", bResultM2D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%s", bValueM2D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        bResultM2D = false;
    	retval = IO.Scan(file, "%s", bResultM2D);
        CHECK_EQUAL(sites * DIM2 * DIM1, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(bValueM2D[iloop], bResultM2D[iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%*s", bResultM2D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fflush(fp);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", bResultM2D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);
        fseek(fp, 0, SEEK_SET);
        fputs("TRue  ", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", bResultM2D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%s%i", bResultM2D, ivalue);
    CHECK_EQUAL(sites * DIM2 * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

    //-------- Test all variants of value names
    str[0] = 0;
	pstr = str;
	Init_SV_M2D(VariantsM2D, sbdata, BDATA_SIZE, pstr);
    len = strlen(str);
	PrintString = str;
    bResultM2D = false;
	retval = IO.Scan(PrintString, "%s", bResultM2D);
    CHECK_EQUAL(sites * DIM2 * DIM1, retval);
    for (iloop = 0; iloop < DIM2; iloop++)
    	CHECK_ARRAY_EQUAL(bValueM2D[iloop], bResultM2D[iloop], DIM1);
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fputs(str, fp);
        fputs("  ", fp);
        fseek(fp, 0, SEEK_SET);
        bResultM2D = false;
    	retval = IO.Scan(file, "%s", bResultM2D);
        CHECK_EQUAL(sites * DIM2 * DIM1, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(bValueM2D[iloop], bResultM2D[iloop], DIM1);
    }

	// ---------------------------------------- Test print and scan for BoolM3D -----------------
#ifdef ENABLE_3D
    BoolM3D bValueM3D(DIM3, DIM2, DIM1), bResultM3D(DIM3, DIM2, DIM1);
	StringM3D VariantsM3D(DIM3, DIM2, DIM1);

	//-------- Test print to string
    str[0] = 0;
	pstr = str;
	Init_SV_M3D(bValueM3D, bdata, BDATA_SIZE, pstr);
    len = strlen(str);
	retval = IO.Print(PrintString, "%s", bValueM3D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
    CHECK_EQUAL(len, retval);
    CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
    bResultM3D = false;
	retval = IO.Scan(PrintString, "%s", bResultM3D);
    CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1, retval);
    for (iloop2 = 0; iloop2 < DIM3; iloop2++)
        for (iloop = 0; iloop < DIM2; iloop++)
    	    CHECK_ARRAY_EQUAL(bValueM3D[iloop2][iloop], bResultM3D[iloop2][iloop], DIM1);
    IO.ClearError();
	retval = IO.Scan("", "%s", bResultM3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(E2BIG, ivalue);
    IO.ClearError();
	retval = IO.Scan("TRue", "%s", bResultM3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan("True", "%s", bResultM3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    IO.ClearError();
	retval = IO.Scan(PrintString, "%*s", bResultM3D);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

	//-------- Test print to file
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, "%s", bValueM3D);
	    CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
        {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
            fread(buf, sizeof(char), tmp, fp);
            CHECK_EQUAL(str, buf);
        }
	//-------- Test scan from file
        fseek(fp, 0, SEEK_SET);
        bResultM3D = false;
    	retval = IO.Scan(file, "%s", bResultM3D);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(bValueM3D[iloop2][iloop], bResultM3D[iloop2][iloop], DIM1);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%*s", bResultM3D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fflush(fp);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", bResultM3D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(E2BIG, ivalue);
        fseek(fp, 0, SEEK_SET);
        fputs("TRue  ", fp);
        fseek(fp, 0, SEEK_SET);
        IO.ClearError();
    	retval = IO.Scan(file, "%s", bResultM3D);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);
    }
    //-------- Test scan from string for 2 arguments
    *pstr = ' ';
    pstr++;
    Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
    PrintString = str;
    ivalue = -3;
    retval = IO.Scan(PrintString, "%s%i", bResultM3D, ivalue);
    CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 + 1, retval);
    CHECK_EQUAL(iValueS1D_[0], ivalue);

    //-------- Test all variants of value names
    str[0] = 0;
	pstr = str;
	Init_SV_M3D(VariantsM3D, sbdata, BDATA_SIZE, pstr);
    len = strlen(str);
	PrintString = str;
    bResultM3D = false;
	retval = IO.Scan(PrintString, "%s", bResultM3D);
    CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1, retval);
    for (iloop2 = 0; iloop2 < DIM3; iloop2++)
        for (iloop = 0; iloop < DIM2; iloop++)
    	    CHECK_ARRAY_EQUAL(bValueM3D[iloop2][iloop], bResultM3D[iloop2][iloop], DIM1);
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fputs(str, fp);
        fputs("  ", fp);
        fseek(fp, 0, SEEK_SET);
        bResultM3D = false;
    	retval = IO.Scan(file, "%s", bResultM3D);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(bValueM3D[iloop2][iloop], bResultM3D[iloop2][iloop], DIM1);
    }
#endif
}


//----------------------------------------------------------------------------- Test print and scan for many arguments ---------
TEST(Print_Scan_Test_for_Many_Arguments)
{
	IntS   iValueS;
	IntS1D iValueS1D(DIM1);
	IntS   iResult1S, iResult2S, iResult3S, iResult4S, iResult5S;
	IntS1D iResult1S1D(DIM1), iResult2S1D(DIM1), iResult3S1D(DIM1), iResult4S1D(DIM1), iResult5S1D(DIM1);
    StringS Format2("");
    StringS sResultS("");

	// ---------------------------------------- Test print and scan for 2 arguments -------------
	//-------- Test print to string
	pstr = str;
	Init_SV_S1D(iValueS1D, idata, IDATA_SIZE, pstr);
	*pstr = ' ';
	pstr++;
	Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
	iValueS = iValueS1D_[0];
	len = strlen(str);
	retval = IO.Print(PrintString, "%i %i", iValueS1D, iValueS);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
	CHECK_EQUAL(len, retval);
	CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
	iResult1S1D = -3;
	iResult1S = -3;
	retval = IO.Scan(PrintString, "%i%i", iResult1S1D, iResult1S);
	CHECK_EQUAL(DIM1 + 1, retval);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult1S);

	//-------- Test print to file
	if (fp != NULL)
	{
	    fseek(fp, 0, SEEK_SET);
	    ftruncate(fp_no, 0);
		retval = IO.Print(file, "%i %i", iValueS1D, iValueS);
	    CHECK_EQUAL(len, retval);
	    fseek(fp, 0, SEEK_SET);
	    ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
	    {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
	        fread(buf, sizeof(char), tmp, fp);
	        CHECK_EQUAL(str, buf);
	    }
	//-------- Test scan from file
	    fseek(fp, 0, SEEK_SET);
		iResult1S1D = -3;
		iResult1S = -3;
		retval = IO.Scan(file, "%i%i", iResult1S1D, iResult1S);
		CHECK_EQUAL(DIM1 + 1, retval);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult1S);
	}

	// ---------------------------------------- Test print and scan for 3 arguments -------------
	//-------- Test print to string
	*pstr = ' ';
	pstr++;
	Init_SV_S1D(iValueS1D, idata, IDATA_SIZE, pstr);
	len = strlen(str);
	retval = IO.Print(PrintString, "%i %i %i", iValueS1D, iValueS, iValueS1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
	CHECK_EQUAL(len, retval);
	CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
	iResult1S1D = -3;
	iResult1S = -3;
	iResult2S1D = -3;
	retval = IO.Scan(PrintString, "%i%i%i", iResult1S1D, iResult1S, iResult2S1D);
	CHECK_EQUAL(2 * DIM1 + 1, retval);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult1S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);

	//-------- Test print to file
	if (fp != NULL)
	{
	    fseek(fp, 0, SEEK_SET);
	    ftruncate(fp_no, 0);
		retval = IO.Print(file, "%i %i %i", iValueS1D, iValueS, iValueS1D);
	    CHECK_EQUAL(len, retval);
	    fseek(fp, 0, SEEK_SET);
	    ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
	    {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
	        fread(buf, sizeof(char), tmp, fp);
	        CHECK_EQUAL(str, buf);
	    }
	//-------- Test scan from file
	    fseek(fp, 0, SEEK_SET);
		iResult1S1D = -3;
		iResult1S = -3;
		iResult2S1D = -3;
		retval = IO.Scan(file, "%i%i%i", iResult1S1D, iResult1S, iResult2S1D);
		CHECK_EQUAL(2 * DIM1 + 1, retval);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult1S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
	}

	// ---------------------------------------- Test print and scan for 4 arguments -------------
	//-------- Test print to string
	*pstr = ' ';
	pstr++;
	Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
	len = strlen(str);
	retval = IO.Print(PrintString, "%i %i %i %i", iValueS1D, iValueS, iValueS1D, iValueS);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
	CHECK_EQUAL(len, retval);
	CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
	iResult1S1D = -3;
	iResult1S = -3;
	iResult2S1D = -3;
	iResult2S = -3;
	retval = IO.Scan(PrintString, "%i%i%i%i", iResult1S1D, iResult1S, iResult2S1D, iResult2S);
	CHECK_EQUAL(2 * DIM1 + 2, retval);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult1S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult2S);

	//-------- Test print to file
	if (fp != NULL)
	{
	    fseek(fp, 0, SEEK_SET);
	    ftruncate(fp_no, 0);
		retval = IO.Print(file, "%i %i %i %i", iValueS1D, iValueS, iValueS1D, iValueS);
	    CHECK_EQUAL(len, retval);
	    fseek(fp, 0, SEEK_SET);
	    ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
	    {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
	        fread(buf, sizeof(char), tmp, fp);
	        CHECK_EQUAL(str, buf);
	    }
	//-------- Test scan from file
	    fseek(fp, 0, SEEK_SET);
		iResult1S1D = -3;
		iResult1S = -3;
		iResult2S1D = -3;
		iResult2S = -3;
		retval = IO.Scan(file, "%i%i%i%i", iResult1S1D, iResult1S, iResult2S1D, iResult2S);
		CHECK_EQUAL(2 * DIM1 + 2, retval);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult1S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult2S);
	}

	// ---------------------------------------- Test print and scan for 5 arguments -------------
	//-------- Test print to string
	*pstr = ' ';
	pstr++;
	Init_SV_S1D(iValueS1D, idata, IDATA_SIZE, pstr);
	len = strlen(str);
	retval = IO.Print(PrintString, "%i %i %i %i %i", iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
	CHECK_EQUAL(len, retval);
	CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
	iResult1S1D = -3;
	iResult1S = -3;
	iResult2S1D = -3;
	iResult2S = -3;
	iResult3S1D = -3;
	retval = IO.Scan(PrintString, "%i%i%i%i%i", iResult1S1D, iResult1S, iResult2S1D, iResult2S, iResult3S1D);
	CHECK_EQUAL(3 * DIM1 + 2, retval);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult1S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult2S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult3S1D, DIM1);

	//-------- Test print to file
	if (fp != NULL)
	{
	    fseek(fp, 0, SEEK_SET);
	    ftruncate(fp_no, 0);
		retval = IO.Print(file, "%i %i %i %i %i", iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D);
	    CHECK_EQUAL(len, retval);
	    fseek(fp, 0, SEEK_SET);
	    ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
	    {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
	        fread(buf, sizeof(char), tmp, fp);
	        CHECK_EQUAL(str, buf);
	    }
	//-------- Test scan from file
	    fseek(fp, 0, SEEK_SET);
		iResult1S1D = -3;
		iResult1S = -3;
		iResult2S1D = -3;
		iResult2S = -3;
		iResult3S1D = -3;
		retval = IO.Scan(file, "%i%i%i%i%i", iResult1S1D, iResult1S, iResult2S1D, iResult2S, iResult3S1D);
		CHECK_EQUAL(3 * DIM1 + 2, retval);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult1S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult2S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult3S1D, DIM1);
	}

	// ---------------------------------------- Test print and scan for 6 arguments -------------
	//-------- Test print to string
	*pstr = ' ';
	pstr++;
	Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
	len = strlen(str);
	retval = IO.Print(PrintString, "%i %i %i %i %i %i", iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D, iValueS);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
	CHECK_EQUAL(len, retval);
	CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
	iResult1S1D = -3;
	iResult1S = -3;
	iResult2S1D = -3;
	iResult2S = -3;
	iResult3S1D = -3;
	iResult3S = -3;
	retval = IO.Scan(PrintString, "%i%i%i%i%i%i", iResult1S1D, iResult1S, iResult2S1D, iResult2S, iResult3S1D, iResult3S);
	CHECK_EQUAL(3 * DIM1 + 3, retval);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult1S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult2S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult3S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult3S);

	//-------- Test print to file
	if (fp != NULL)
	{
	    fseek(fp, 0, SEEK_SET);
	    ftruncate(fp_no, 0);
		retval = IO.Print(file, "%i %i %i %i %i %i", iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D, iValueS);
	    CHECK_EQUAL(len, retval);
	    fseek(fp, 0, SEEK_SET);
	    ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
	    {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
	        fread(buf, sizeof(char), tmp, fp);
	        CHECK_EQUAL(str, buf);
	    }
	//-------- Test scan from file
	    fseek(fp, 0, SEEK_SET);
		iResult1S1D = -3;
		iResult1S = -3;
		iResult2S1D = -3;
		iResult2S = -3;
		iResult3S1D = -3;
		iResult3S = -3;
		retval = IO.Scan(file, "%i%i%i%i%i%i", iResult1S1D, iResult1S, iResult2S1D, iResult2S, iResult3S1D, iResult3S);
		CHECK_EQUAL(3 * DIM1 + 3, retval);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult1S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult2S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult3S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult3S);
	}

	// ---------------------------------------- Test print and scan for 7 arguments -------------
	//-------- Test print to string
	*pstr = ' ';
	pstr++;
	Init_SV_S1D(iValueS1D, idata, IDATA_SIZE, pstr);
	len = strlen(str);
	retval = IO.Print(PrintString, "%i %i %i %i %i %i %i", iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
	CHECK_EQUAL(len, retval);
	CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
	iResult1S1D = -3;
	iResult1S = -3;
	iResult2S1D = -3;
	iResult2S = -3;
	iResult3S1D = -3;
	iResult3S = -3;
	iResult4S1D = -3;
	retval = IO.Scan(PrintString, "%i%i%i%i%i%i%i", iResult1S1D, iResult1S, iResult2S1D, iResult2S, iResult3S1D, iResult3S, iResult4S1D);
	CHECK_EQUAL(4 * DIM1 + 3, retval);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult1S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult2S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult3S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult3S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult4S1D, DIM1);

	//-------- Test print to file
	if (fp != NULL)
	{
	    fseek(fp, 0, SEEK_SET);
	    ftruncate(fp_no, 0);
		retval = IO.Print(file, "%i %i %i %i %i %i %i", iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D);
	    CHECK_EQUAL(len, retval);
	    fseek(fp, 0, SEEK_SET);
	    ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
	    {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
	        fread(buf, sizeof(char), tmp, fp);
	        CHECK_EQUAL(str, buf);
	    }
	//-------- Test scan from file
	    fseek(fp, 0, SEEK_SET);
		iResult1S1D = -3;
		iResult1S = -3;
		iResult2S1D = -3;
		iResult2S = -3;
		iResult3S1D = -3;
		iResult3S = -3;
		iResult4S1D = -3;
		retval = IO.Scan(file, "%i%i%i%i%i%i%i", iResult1S1D, iResult1S, iResult2S1D, iResult2S, iResult3S1D, iResult3S, iResult4S1D);
		CHECK_EQUAL(4 * DIM1 + 3, retval);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult1S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult2S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult3S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult3S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult4S1D, DIM1);
	}

	// ---------------------------------------- Test print and scan for 8 arguments -------------
	//-------- Test print to string
	*pstr = ' ';
	pstr++;
	Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
	len = strlen(str);
	retval = IO.Print(PrintString, "%i %i %i %i %i %i %i %i", iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D, iValueS);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
	CHECK_EQUAL(len, retval);
	CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
	iResult1S1D = -3;
	iResult1S = -3;
	iResult2S1D = -3;
	iResult2S = -3;
	iResult3S1D = -3;
	iResult3S = -3;
	iResult4S1D = -3;
	iResult4S = -3;
	retval = IO.Scan(PrintString, "%i%i%i%i%i%i%i%i", iResult1S1D, iResult1S, iResult2S1D, iResult2S, iResult3S1D, iResult3S, iResult4S1D, iResult4S);
	CHECK_EQUAL(4 * DIM1 + 4, retval);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult1S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult2S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult3S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult3S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult4S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult4S);

	//-------- Test print to file
	if (fp != NULL)
	{
	    fseek(fp, 0, SEEK_SET);
	    ftruncate(fp_no, 0);
		retval = IO.Print(file, "%i %i %i %i %i %i %i %i", iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D, iValueS);
	    CHECK_EQUAL(len, retval);
	    fseek(fp, 0, SEEK_SET);
	    ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
	    {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
	        fread(buf, sizeof(char), tmp, fp);
	        CHECK_EQUAL(str, buf);
	    }
	//-------- Test scan from file
	    fseek(fp, 0, SEEK_SET);
		iResult1S1D = -3;
		iResult1S = -3;
		iResult2S1D = -3;
		iResult2S = -3;
		iResult3S1D = -3;
		iResult3S = -3;
		iResult4S1D = -3;
		iResult4S = -3;
		retval = IO.Scan(file, "%i%i%i%i%i%i%i%i", iResult1S1D, iResult1S, iResult2S1D, iResult2S, iResult3S1D, iResult3S, iResult4S1D, iResult4S);
		CHECK_EQUAL(4 * DIM1 + 4, retval);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult1S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult2S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult3S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult3S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult4S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult4S);
	}

	// ---------------------------------------- Test print and scan for 9 arguments -------------
	//-------- Test print to string
	*pstr = ' ';
	pstr++;
	Init_SV_S1D(iValueS1D, idata, IDATA_SIZE, pstr);
	len = strlen(str);
	retval = IO.Print(PrintString, "%i %i %i %i %i %i %i %i %i", iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D, iValueS,
                                                                 iValueS1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
	CHECK_EQUAL(len, retval);
	CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
	iResult1S1D = -3;
	iResult1S = -3;
	iResult2S1D = -3;
	iResult2S = -3;
	iResult3S1D = -3;
	iResult3S = -3;
	iResult4S1D = -3;
	iResult4S = -3;
	iResult5S1D = -3;
	retval = IO.Scan(PrintString, "%i%i%i%i%i%i%i%i%i", iResult1S1D, iResult1S, iResult2S1D, iResult2S, iResult3S1D, iResult3S, iResult4S1D, iResult4S,
                                                        iResult5S1D);
	CHECK_EQUAL(5 * DIM1 + 4, retval);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult1S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult2S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult3S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult3S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult4S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult4S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult5S1D, DIM1);

	//-------- Test print to file
	if (fp != NULL)
	{
	    fseek(fp, 0, SEEK_SET);
	    ftruncate(fp_no, 0);
		retval = IO.Print(file, "%i %i %i %i %i %i %i %i %i", iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D);
	    CHECK_EQUAL(len, retval);
	    fseek(fp, 0, SEEK_SET);
	    ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
	    {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
	        fread(buf, sizeof(char), tmp, fp);
	        CHECK_EQUAL(str, buf);
	    }
	//-------- Test scan from file
	    fseek(fp, 0, SEEK_SET);
		iResult1S1D = -3;
		iResult1S = -3;
		iResult2S1D = -3;
		iResult2S = -3;
		iResult3S1D = -3;
		iResult3S = -3;
		iResult4S1D = -3;
		iResult4S = -3;
		iResult5S1D = -3;
		retval = IO.Scan(file, "%i%i%i%i%i%i%i%i%i", iResult1S1D, iResult1S, iResult2S1D, iResult2S, iResult3S1D, iResult3S, iResult4S1D, iResult4S,
	                                                 iResult5S1D);
		CHECK_EQUAL(5 * DIM1 + 4, retval);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult1S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult2S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult3S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult3S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult4S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult4S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult5S1D, DIM1);
	}

	// ---------------------------------------- Test print and scan for 10 arguments ------------
	//-------- Test print to string
	*pstr = ' ';
	pstr++;
	Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
	len = strlen(str);
	retval = IO.Print(PrintString, "%i %i %i %i %i %i %i %i %i %i", iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D, iValueS,
                                                                    iValueS1D, iValueS);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
	CHECK_EQUAL(len, retval);
	CHECK_EQUAL(str, PrintString);

    //-------- Test scan from string
	iResult1S1D = -3;
	iResult1S = -3;
	iResult2S1D = -3;
	iResult2S = -3;
	iResult3S1D = -3;
	iResult3S = -3;
	iResult4S1D = -3;
	iResult4S = -3;
	iResult5S1D = -3;
	iResult5S = -3;
	retval = IO.Scan(PrintString, "%i%i%i%i%i%i%i%i%i%i", iResult1S1D, iResult1S, iResult2S1D, iResult2S, iResult3S1D, iResult3S, iResult4S1D, iResult4S,
                                                          iResult5S1D, iResult5S);
	CHECK_EQUAL(5 * DIM1 + 5, retval);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult1S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult2S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult3S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult3S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult4S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult4S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult5S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult5S);

	//-------- Test print to file
	if (fp != NULL)
	{
	    fseek(fp, 0, SEEK_SET);
	    ftruncate(fp_no, 0);
		retval = IO.Print(file, "%i %i %i %i %i %i %i %i %i %i", iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D, iValueS, iValueS1D, iValueS,
                                                                 iValueS1D, iValueS);
	    CHECK_EQUAL(len, retval);
	    fseek(fp, 0, SEEK_SET);
	    ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
	    {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
	        fread(buf, sizeof(char), tmp, fp);
	        CHECK_EQUAL(str, buf);
	    }
	//-------- Test scan from file
	    fseek(fp, 0, SEEK_SET);
		iResult1S1D = -3;
		iResult1S = -3;
		iResult2S1D = -3;
		iResult2S = -3;
		iResult3S1D = -3;
		iResult3S = -3;
		iResult4S1D = -3;
		iResult4S = -3;
		iResult5S1D = -3;
		iResult5S = -3;
		retval = IO.Scan(file, "%i%i%i%i%i%i%i%i%i%i", iResult1S1D, iResult1S, iResult2S1D, iResult2S, iResult3S1D, iResult3S, iResult4S1D, iResult4S,
                                                       iResult5S1D, iResult5S);
		CHECK_EQUAL(5 * DIM1 + 5, retval);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult1S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult2S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult3S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult3S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult4S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult4S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult5S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult5S);

	//---------------------- Test print and scan without arguments or format specifiers ---------
	    const char *format0 = "Test print and scan without arguments. %i";
	    const char *format1 = "Test print and scan without format specifiers.";

    //-------- Test print to file without arguments
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, format0);
	    len = strlen(format0);
        CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
        CHECK_EQUAL(retval, ivalue);
        memset (buf, 0, TEMP_STR_SIZE);
        tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_EQUAL(format0, buf);

    //-------- Test print to file without format specifiers
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, format1, iValueS);
	    len = strlen(format1);
        CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        memset (buf, 0, TEMP_STR_SIZE);
        tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_EQUAL(format1, buf);

    //-------- Test scan from file without format specifiers
        fseek(fp, 0, SEEK_SET);
        iResult1S = -3;
        retval = IO.Scan(file, format1, iResult1S);
        CHECK_EQUAL(0, retval);
        CHECK_EQUAL(-3, iResult1S);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Scan(file, format0, iResult1S);
        CHECK_EQUAL(-1, retval);
        ivalue = IO.GetErrorNumber();
        CHECK_EQUAL(EINVAL, ivalue);

    //-------- Test print to file without format specifiers for long format string
        Format2 = "";
        strcpy(str, "0123456789");
        len = strlen(str);
        tmp = 0;
        while (tmp < 2 * API_TEMP_STR_SIZE + 30)
        {
        	Format2 += str;
        	tmp += len;
        }
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
	    retval = IO.Print(file, Format2);
	    CHECK_EQUAL(tmp, retval);

    //-------- Test scan from file without format specifiers for long format string
        fseek(fp, 0, SEEK_SET);
        retval = IO.Scan(file, Format2, sResultS);
        CHECK_EQUAL(0, retval);
        fseek(fp, API_TEMP_STR_SIZE + 30, SEEK_SET);
        fputc('_', fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Scan(file, Format2, sResultS);
        CHECK_EQUAL(-1, retval);
	}

	//---------------------- Test print and scan for various formats lines ----------------------
    //-------- Test print to file with additional text in format
	Format2 = "Start text %i interval 1 %i[mA] interval 2 %i end text";
	sResultS = Format2;
	pstr = str;
	strcpy(pstr, "Start text ");
	pstr += strlen(pstr);
	Init_SV_S1D(iValueS1D, idata, IDATA_SIZE, pstr);
	strcpy(pstr, " interval 1 ");
	pstr += strlen(pstr);
	Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr, "mA", 1.0e-3);
	iValueS = iValueS1D_[0];
	strcpy(pstr, " interval 2 ");
	pstr += strlen(pstr);
	Init_SV_S1D(iValueS1D, idata, IDATA_SIZE, pstr);
	strcpy(pstr, " end text");
	pstr += strlen(pstr);
	len = strlen(str);
	retval = IO.Print(PrintString, Format2, iValueS1D, iValueS, iValueS1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
	CHECK_EQUAL(len, retval);
	CHECK_EQUAL(str, PrintString);
	CHECK_EQUAL(sResultS, Format2);

    //-------- Test scan from string with additional text in format
	iResult1S1D = -3;
	iResult1S = -3;
	iResult2S1D = -3;
	retval = IO.Scan(PrintString, Format2, iResult1S1D, iResult1S, iResult2S1D);
	CHECK_EQUAL(2 * DIM1 + 1, retval);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult1S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
	CHECK_EQUAL(sResultS, Format2);

	//-------- Test print to file with additional text in format
	if (fp != NULL)
	{
	    fseek(fp, 0, SEEK_SET);
	    ftruncate(fp_no, 0);
		retval = IO.Print(file, Format2, iValueS1D, iValueS, iValueS1D);
	    CHECK_EQUAL(len, retval);
	    fseek(fp, 0, SEEK_SET);
	    ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
	    {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
	        fread(buf, sizeof(char), tmp, fp);
	        CHECK_EQUAL(str, buf);
	    }
		CHECK_EQUAL(sResultS, Format2);

	//-------- Test scan from file with additional text in format
	    fseek(fp, 0, SEEK_SET);
		iResult1S1D = -3;
		iResult1S = -3;
		iResult2S1D = -3;
		retval = IO.Scan(file, Format2, iResult1S1D, iResult1S, iResult2S1D);
		CHECK_EQUAL(2 * DIM1 + 1, retval);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult1S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
		CHECK_EQUAL(sResultS, Format2);
	}
    //-------- Test print to file with additional spaces in format
	Format2 = "   %i    %i[mA]     %i      ";
	sResultS = Format2;
	pstr = str;
	strcpy(pstr, "   ");
	pstr += strlen(pstr);
	Init_SV_S1D(iValueS1D, idata, IDATA_SIZE, pstr);
	strcpy(pstr, "    ");
	pstr += strlen(pstr);
	Init_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr, "mA", 1.0e-3);
	iValueS = iValueS1D_[0];
	strcpy(pstr, "     ");
	pstr += strlen(pstr);
	Init_SV_S1D(iValueS1D, idata, IDATA_SIZE, pstr);
	strcpy(pstr, "      ");
	pstr += strlen(pstr);
	len = strlen(str);
	retval = IO.Print(PrintString, Format2, iValueS1D, iValueS, iValueS1D);
	if (retval > str_max_size) str_max_size = retval;
	CHECK(retval < TEMP_STR_SIZE);
	CHECK_EQUAL(len, retval);
	CHECK_EQUAL(str, PrintString);
	CHECK_EQUAL(sResultS, Format2);

    //-------- Test scan from string with additional spaces in format
	iResult1S1D = -3;
	iResult1S = -3;
	iResult2S1D = -3;
	retval = IO.Scan(PrintString, Format2, iResult1S1D, iResult1S, iResult2S1D);
	CHECK_EQUAL(2 * DIM1 + 1, retval);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
	CHECK_EQUAL(iValueS, iResult1S);
	CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
	CHECK_EQUAL(sResultS, Format2);

	//-------- Test print to file with additional spaces in format
	if (fp != NULL)
	{
	    fseek(fp, 0, SEEK_SET);
	    ftruncate(fp_no, 0);
		retval = IO.Print(file, Format2, iValueS1D, iValueS, iValueS1D);
	    CHECK_EQUAL(len, retval);
	    fseek(fp, 0, SEEK_SET);
	    ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
	    CHECK(retval < TEMP_STR_SIZE);
	    if (retval < TEMP_STR_SIZE)
	    {
	        memset (buf, 0, TEMP_STR_SIZE);
	    	tmp = retval;
	        fread(buf, sizeof(char), tmp, fp);
	        CHECK_EQUAL(str, buf);
	    }
		CHECK_EQUAL(sResultS, Format2);

	//-------- Test scan from file with additional spaces in format
	    fseek(fp, 0, SEEK_SET);
		iResult1S1D = -3;
		iResult1S = -3;
		iResult2S1D = -3;
		retval = IO.Scan(file, Format2, iResult1S1D, iResult1S, iResult2S1D);
		CHECK_EQUAL(2 * DIM1 + 1, retval);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult1S1D, DIM1);
		CHECK_EQUAL(iValueS, iResult1S);
		CHECK_ARRAY_EQUAL(iValueS1D, iResult2S1D, DIM1);
		CHECK_EQUAL(sResultS, Format2);
	}
}


//----------------------------------------------------------------------------- Test print and scan for checking errors --------
TEST(Print_Scan_Test_for_Checking_Errors)
{
	IntS   iValueS(100);
	FloatS fValueS(1.1);
	IntS   iResult1S, iResult2S, iResult3S;
	BasicVar bvValue;
	BasicVar ibvValue(SV_INT);
	BasicVar ubvValue(SV_UINT);
	BasicVar fbvValue(SV_FLOAT);
	BasicVar sbvValue(SV_STRING);
	BasicVar bbvValue(SV_BOOL);

    //----------------------------------------- Test print to string for checking errors --------
	retval = IO.Print(PrintString, "%i%i", iValueS, iValueS, iValueS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Print(PrintString, "%1234", iValueS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Print(PrintString, "%i[mA", iValueS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Print(PrintString, "%x", fValueS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Print(PrintString, "%i", bvValue);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Print(PrintString, "%i", ibvValue);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Print(PrintString, "%i", ubvValue);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Print(PrintString, "%i", fbvValue);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Print(PrintString, "%i", sbvValue);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Print(PrintString, "%i", bbvValue);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

    //-------------------- Cheking Print and Scan for unsupported format error: %n,%* -------
    retval = IO.Print(PrintString, "Test %n %d", iValueS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
    retval = IO.Print(PrintString, "Test %d %*d",iValueS,iValueS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

    PrintString = "123 123 123";
    retval = IO.Scan(PrintString, "%n %d", iValueS, iValueS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

    retval = IO.Scan(PrintString, "%d %*d", iValueS, iValueS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

    //----------------------------------------- Test scan from string for checking errors -------
    PrintString = "123 123 123";
	retval = IO.Scan(PrintString, "Test:", iValueS, iValueS, iValueS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Scan(PrintString, "Test: %i%i%i", iValueS, iValueS, iValueS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Scan(PrintString, "%i%i", iValueS, iValueS, iValueS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Scan(PrintString, "%1234", iValueS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Scan(PrintString, "%i[mA", iValueS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Scan(PrintString, "%x", fValueS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Scan(PrintString, "%i", bvValue);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Scan(PrintString, "%i", ibvValue);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Scan(PrintString, "%i", ubvValue);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Scan(PrintString, "%i", fbvValue);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Scan(PrintString, "%i", sbvValue);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Scan(PrintString, "%i", bbvValue);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Scan(PrintString, "%i%i%i end", iValueS, iValueS, iValueS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);
	retval = IO.Scan(PrintString, "%i%i interval %i", iValueS, iValueS, iValueS);
    CHECK_EQUAL(-1, retval);
    ivalue = IO.GetErrorNumber();
    CHECK_EQUAL(EINVAL, ivalue);

    //----------------------------------------- Test scan from file for checking errors ---------
	if (fp != NULL)
	{
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Print(file, "%s", PrintString);
        fseek(fp, 0, SEEK_SET);
	    retval = IO.Scan(file, "Test:", iValueS, iValueS, iValueS);
	    CHECK_EQUAL(-1, retval);
	    ivalue = IO.GetErrorNumber();
	    CHECK_EQUAL(EINVAL, ivalue);
	    fseek(fp, 0, SEEK_SET);
	    retval = IO.Scan(file, "Test: %i%i%i", iValueS, iValueS, iValueS);
	    CHECK_EQUAL(-1, retval);
	    ivalue = IO.GetErrorNumber();
	    CHECK_EQUAL(EINVAL, ivalue);
	    fseek(fp, 0, SEEK_SET);
	    retval = IO.Scan(file, "%i%i", iValueS, iValueS, iValueS);
	    CHECK_EQUAL(-1, retval);
	    ivalue = IO.GetErrorNumber();
	    CHECK_EQUAL(EINVAL, ivalue);
	    fseek(fp, 0, SEEK_SET);
	    retval = IO.Scan(file, "%1234", iValueS);
	    CHECK_EQUAL(-1, retval);
	    ivalue = IO.GetErrorNumber();
	    CHECK_EQUAL(EINVAL, ivalue);
	    fseek(fp, 0, SEEK_SET);
	    retval = IO.Scan(file, "%i[mA", iValueS);
	    CHECK_EQUAL(-1, retval);
	    ivalue = IO.GetErrorNumber();
	    CHECK_EQUAL(EINVAL, ivalue);
	    fseek(fp, 0, SEEK_SET);
	    retval = IO.Scan(file, "%x", fValueS);
	    CHECK_EQUAL(-1, retval);
	    ivalue = IO.GetErrorNumber();
	    CHECK_EQUAL(EINVAL, ivalue);
	    fseek(fp, 0, SEEK_SET);
	    retval = IO.Scan(file, "%i", bvValue);
	    CHECK_EQUAL(-1, retval);
	    ivalue = IO.GetErrorNumber();
	    CHECK_EQUAL(EINVAL, ivalue);
	    fseek(fp, 0, SEEK_SET);
	    retval = IO.Scan(file, "%i", ibvValue);
	    CHECK_EQUAL(-1, retval);
	    ivalue = IO.GetErrorNumber();
	    CHECK_EQUAL(EINVAL, ivalue);
	    fseek(fp, 0, SEEK_SET);
	    retval = IO.Scan(file, "%i", ubvValue);
	    CHECK_EQUAL(-1, retval);
	    ivalue = IO.GetErrorNumber();
	    CHECK_EQUAL(EINVAL, ivalue);
	    fseek(fp, 0, SEEK_SET);
	    retval = IO.Scan(file, "%i", fbvValue);
	    CHECK_EQUAL(-1, retval);
	    ivalue = IO.GetErrorNumber();
	    CHECK_EQUAL(EINVAL, ivalue);
	    fseek(fp, 0, SEEK_SET);
	    retval = IO.Scan(file, "%i", sbvValue);
	    CHECK_EQUAL(-1, retval);
	    ivalue = IO.GetErrorNumber();
	    CHECK_EQUAL(EINVAL, ivalue);
	    fseek(fp, 0, SEEK_SET);
	    retval = IO.Scan(file, "%i", bbvValue);
	    CHECK_EQUAL(-1, retval);
	    ivalue = IO.GetErrorNumber();
	    CHECK_EQUAL(EINVAL, ivalue);
	    fseek(fp, 0, SEEK_SET);
	    retval = IO.Scan(file, "%i%i%i end", iValueS, iValueS, iValueS);
	    CHECK_EQUAL(-1, retval);
	    ivalue = IO.GetErrorNumber();
	    CHECK_EQUAL(EINVAL, ivalue);
	    fseek(fp, 0, SEEK_SET);
	    retval = IO.Scan(file, "%i%i interval %i", iValueS, iValueS, iValueS);
	    CHECK_EQUAL(-1, retval);
	    ivalue = IO.GetErrorNumber();
	    CHECK_EQUAL(EINVAL, ivalue);
    }
}


//#############################################################
//###############   Write and Read Functions   ################
//#############################################################

const int idata16[8] = {-4000, 101, 30000, -5000, 21760, 23456, -21931, -32760};

//----------------------------------------------------------------------------- Test write and read for int --------------------
TEST(Write_Read_Test_for_Int)
{
    if (fp != NULL)
    {
	//----------------------------------------- Test write and read for IntS --------------------
	    IntS   iValueS, iResultS;

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr);
	    iValueS = iValueS1D_[0];
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, iValueS);
        CHECK_EQUAL(sizeof(int), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_EQUAL(*(int *)str, *(int *)buf);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        iResultS = -3;
    	retval = IO.Read(file, iResultS);
        CHECK_EQUAL(sizeof(int), retval);
        CHECK_EQUAL(iValueS, iResultS);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, iResultS);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_INT32 conversion
    	pstr = str;
    	len = InitData_SV_S1D(iValueS1D_, idata, IDATA_SIZE, pstr, BIG_ENDIAN_INT32);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        iResultS = -3;
    	retval = IO.Read(file, iResultS, BIG_ENDIAN_INT32);
        CHECK_EQUAL(sizeof(int), retval);
        CHECK_EQUAL(iValueS, iResultS);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, iResultS, BIG_ENDIAN_INT32);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_INT16 conversion
      	pstr = str;
        len = InitData_SV_S1D(iValueS1D_, idata16, IDATA_SIZE, pstr, BIG_ENDIAN_INT16);
	    iValueS = iValueS1D_[0];
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        iResultS = -3;
        retval = IO.Read(file, iResultS, BIG_ENDIAN_INT16);
	    CHECK_EQUAL(sizeof(short), retval);
        CHECK_EQUAL(iValueS, iResultS);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, iResultS, BIG_ENDIAN_INT16);
        CHECK_EQUAL(-1, retval);

    //------------------------------------- Test write and read for IntS1D ------------------
  	    IntS1D iValueS1D(DIM1), iResultS1D(DIM1);

    //-------- Test write to file
    	pstr = str;
    	len = InitData_SV_S1D(iValueS1D, idata, IDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, iValueS1D);
        CHECK_EQUAL(DIM1 * sizeof(int), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
    	CHECK_EQUAL(retval, ivalue);
        tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL((int *)str, (int *)buf, DIM1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        iResultS1D = -3;
        retval = IO.Read(file, iResultS1D);
        CHECK_EQUAL(DIM1 * sizeof(int), retval);
        CHECK_ARRAY_EQUAL(iValueS1D, iResultS1D, DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, iResultS1D);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_INT32 conversion
        pstr = str;
        len = InitData_SV_S1D(iValueS1D, idata, IDATA_SIZE, pstr, BIG_ENDIAN_INT32);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        iResultS1D = -3;
        retval = IO.Read(file, iResultS1D, BIG_ENDIAN_INT32);
        CHECK_EQUAL(DIM1 * sizeof(int), retval);
        CHECK_ARRAY_EQUAL(iValueS1D, iResultS1D, DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, iResultS1D, BIG_ENDIAN_INT32);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_INT16 conversion
        pstr = str;
        len = InitData_SV_S1D(iValueS1D, idata16, IDATA_SIZE, pstr, BIG_ENDIAN_INT16);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        iResultS1D = -3;
        retval = IO.Read(file, iResultS1D, BIG_ENDIAN_INT16);
    	CHECK_EQUAL(DIM1 * sizeof(short), retval);
        CHECK_ARRAY_EQUAL(iValueS1D, iResultS1D, DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, iResultS1D, BIG_ENDIAN_INT16);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for IntS2D ------------------
 		IntS2D iValueS2D(DIM2, DIM1), iResultS2D(DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S2D(iValueS2D, idata, IDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, iValueS2D);
        CHECK_EQUAL(DIM2 * DIM1 * sizeof(int), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL((int *)str, (int *)buf, DIM2 * DIM1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        iResultS2D = -3;
    	retval = IO.Read(file, iResultS2D);
        CHECK_EQUAL(DIM2 * DIM1 * sizeof(int), retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(iValueS2D[iloop], iResultS2D[iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, iResultS2D);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_INT32 conversion
    	pstr = str;
    	len = InitData_SV_S2D(iValueS2D, idata, IDATA_SIZE, pstr, BIG_ENDIAN_INT32);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        iResultS2D = -3;
    	retval = IO.Read(file, iResultS2D, BIG_ENDIAN_INT32);
        CHECK_EQUAL(DIM2 * DIM1 * sizeof(int), retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(iValueS2D[iloop], iResultS2D[iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, iResultS2D, BIG_ENDIAN_INT32);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_INT16 conversion
      	pstr = str;
        len = InitData_SV_S2D(iValueS2D, idata16, IDATA_SIZE, pstr, BIG_ENDIAN_INT16);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        iResultS2D = -3;
        retval = IO.Read(file, iResultS2D, BIG_ENDIAN_INT16);
	    CHECK_EQUAL(DIM2 * DIM1 * sizeof(short), retval);
	    for (iloop = 0; iloop < DIM2; iloop++)
	    	CHECK_ARRAY_EQUAL(iValueS2D[iloop], iResultS2D[iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, iResultS2D, BIG_ENDIAN_INT16);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for IntS3D ------------------
#ifdef ENABLE_3D
        IntS3D iValueS3D(DIM3, DIM2, DIM1), iResultS3D(DIM3, DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S3D(iValueS3D, idata, IDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, iValueS3D);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1 * sizeof(int), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL((int *)str, (int *)buf, DIM3 * DIM2 * DIM1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        iResultS3D = -3;
    	retval = IO.Read(file, iResultS3D);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1 * sizeof(int), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(iValueS3D[iloop2][iloop], iResultS3D[iloop2][iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, iResultS3D);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_INT32 conversion
    	pstr = str;
    	len = InitData_SV_S3D(iValueS3D, idata, IDATA_SIZE, pstr, BIG_ENDIAN_INT32);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        iResultS3D = -3;
    	retval = IO.Read(file, iResultS3D, BIG_ENDIAN_INT32);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1 * sizeof(int), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(iValueS3D[iloop2][iloop], iResultS3D[iloop2][iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, iResultS3D, BIG_ENDIAN_INT32);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_INT16 conversion
      	pstr = str;
        len = InitData_SV_S3D(iValueS3D, idata16, IDATA_SIZE, pstr, BIG_ENDIAN_INT16);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        iResultS3D = -3;
        retval = IO.Read(file, iResultS3D, BIG_ENDIAN_INT16);
	    CHECK_EQUAL(DIM3 * DIM2 * DIM1 * sizeof(short), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(iValueS3D[iloop2][iloop], iResultS3D[iloop2][iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, iResultS3D, BIG_ENDIAN_INT16);
        CHECK_EQUAL(-1, retval);
#endif

    //----------------------------------------- Test write and read for IntM --------------------
	    IntM   iValueM, iResultM;

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_M(iValueM, idata, IDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, iValueM);
        CHECK_EQUAL(sites * sizeof(int), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL((int *)str, (int *)buf, sites);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        iResultM = -3;
    	retval = IO.Read(file, iResultM);
        CHECK_EQUAL(sites * sizeof(int), retval);
        CHECK_EQUAL(iValueM, iResultM);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, iResultM);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_INT32 conversion
    	pstr = str;
    	len = InitData_SV_M(iValueM, idata, IDATA_SIZE, pstr, BIG_ENDIAN_INT32);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        iResultM = -3;
    	retval = IO.Read(file, iResultM, BIG_ENDIAN_INT32);
        CHECK_EQUAL(sites * sizeof(int), retval);
        CHECK_EQUAL(iValueM, iResultM);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, iResultM, BIG_ENDIAN_INT32);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_INT16 conversion
      	pstr = str;
        len = InitData_SV_M(iValueM, idata16, IDATA_SIZE, pstr, BIG_ENDIAN_INT16);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        iResultM = -3;
        retval = IO.Read(file, iResultM, BIG_ENDIAN_INT16);
	    CHECK_EQUAL(sites * sizeof(short), retval);
        CHECK_EQUAL(iValueM, iResultM);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, iResultM, BIG_ENDIAN_INT16);
        CHECK_EQUAL(-1, retval);

    //------------------------------------- Test write and read for IntM1D ------------------
     	IntM1D iValueM1D(DIM1), iResultM1D(DIM1);

    //-------- Test write to file
    	pstr = str;
    	len = InitData_SV_M1D(iValueM1D, idata, IDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, iValueM1D);
        CHECK_EQUAL(sites * DIM1 * sizeof(int), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
    	CHECK_EQUAL(retval, ivalue);
        tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL((int *)str, (int *)buf, sites * DIM1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        iResultM1D = -3;
        retval = IO.Read(file, iResultM1D);
        CHECK_EQUAL(sites * DIM1 * sizeof(int), retval);
        CHECK_ARRAY_EQUAL(iValueM1D, iResultM1D, DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, iResultM1D);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_INT32 conversion
        pstr = str;
        len = InitData_SV_M1D(iValueM1D, idata, IDATA_SIZE, pstr, BIG_ENDIAN_INT32);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        iResultM1D = -3;
        retval = IO.Read(file, iResultM1D, BIG_ENDIAN_INT32);
        CHECK_EQUAL(sites * DIM1 * sizeof(int), retval);
        CHECK_ARRAY_EQUAL(iValueM1D, iResultM1D, DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, iResultM1D, BIG_ENDIAN_INT32);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_INT16 conversion
        pstr = str;
        len = InitData_SV_M1D(iValueM1D, idata16, IDATA_SIZE, pstr, BIG_ENDIAN_INT16);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        iResultM1D = -3;
        retval = IO.Read(file, iResultM1D, BIG_ENDIAN_INT16);
    	CHECK_EQUAL(sites * DIM1 * sizeof(short), retval);
        CHECK_ARRAY_EQUAL(iValueM1D, iResultM1D, DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, iResultM1D, BIG_ENDIAN_INT16);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for IntM2D ------------------
 		IntM2D iValueM2D(DIM2, DIM1), iResultM2D(DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_M2D(iValueM2D, idata, IDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, iValueM2D);
        CHECK_EQUAL(sites * DIM2 * DIM1 * sizeof(int), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL((int *)str, (int *)buf, sites * DIM2 * DIM1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        iResultM2D = -3;
    	retval = IO.Read(file, iResultM2D);
        CHECK_EQUAL(sites * DIM2 * DIM1 * sizeof(int), retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(iValueM2D[iloop], iResultM2D[iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, iResultM2D);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_INT32 conversion
    	pstr = str;
    	len = InitData_SV_M2D(iValueM2D, idata, IDATA_SIZE, pstr, BIG_ENDIAN_INT32);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        iResultM2D = -3;
    	retval = IO.Read(file, iResultM2D, BIG_ENDIAN_INT32);
        CHECK_EQUAL(sites * DIM2 * DIM1 * sizeof(int), retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(iValueM2D[iloop], iResultM2D[iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, iResultM2D, BIG_ENDIAN_INT32);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_INT16 conversion
      	pstr = str;
        len = InitData_SV_M2D(iValueM2D, idata16, IDATA_SIZE, pstr, BIG_ENDIAN_INT16);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        iResultM2D = -3;
        retval = IO.Read(file, iResultM2D, BIG_ENDIAN_INT16);
	    CHECK_EQUAL(sites * DIM2 * DIM1 * sizeof(short), retval);
	    for (iloop = 0; iloop < DIM2; iloop++)
	    	CHECK_ARRAY_EQUAL(iValueM2D[iloop], iResultM2D[iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, iResultM2D, BIG_ENDIAN_INT16);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for IntM3D ------------------
#ifdef ENABLE_3D
        IntM3D iValueM3D(DIM3, DIM2, DIM1), iResultM3D(DIM3, DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_M3D(iValueM3D, idata, IDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, iValueM3D);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 * sizeof(int), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL((int *)str, (int *)buf, sites * DIM3 * DIM2 * DIM1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        iResultM3D = -3;
    	retval = IO.Read(file, iResultM3D);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 * sizeof(int), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(iValueM3D[iloop2][iloop], iResultM3D[iloop2][iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, iResultM3D);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_INT32 conversion
    	pstr = str;
    	len = InitData_SV_M3D(iValueM3D, idata, IDATA_SIZE, pstr, BIG_ENDIAN_INT32);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        iResultM3D = -3;
    	retval = IO.Read(file, iResultM3D, BIG_ENDIAN_INT32);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 * sizeof(int), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(iValueM3D[iloop2][iloop], iResultM3D[iloop2][iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, iResultM3D, BIG_ENDIAN_INT32);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_INT16 conversion
      	pstr = str;
        len = InitData_SV_M3D(iValueM3D, idata16, IDATA_SIZE, pstr, BIG_ENDIAN_INT16);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        iResultM3D = -3;
        retval = IO.Read(file, iResultM3D, BIG_ENDIAN_INT16);
	    CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 * sizeof(short), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(iValueM3D[iloop2][iloop], iResultM3D[iloop2][iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, iResultM3D, BIG_ENDIAN_INT16);
        CHECK_EQUAL(-1, retval);
#endif

    //----------------------------------------- Test write and read for IntSL -------------------
 	    IntSL iValueSL(DIM1), iResultSL(DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S1D(iValueSL, idata, IDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, iValueSL);
        CHECK_EQUAL(DIM1 * sizeof(int), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL((int *)str, (int *)buf, DIM1);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        for (iloop = 0; iloop < DIM1; iloop++)
            iResultSL[iloop] = -3;
    	retval = IO.Read(file, iResultSL);
        CHECK_EQUAL(DIM1 * sizeof(int), retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(iValueSL[iloop], iResultSL[iloop]);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, iResultSL);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for IntML -------------------
 	    IntML iValueML(DIM1), iResultML(DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_ML(iValueML, idata, IDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, iValueML);
        CHECK_EQUAL(sites * DIM1 * sizeof(int), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL((int *)str, (int *)buf, sites * DIM1);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            for (iloop = 0; iloop < DIM1; iloop++)
                iResultML[*si1][iloop] = -3;
    	retval = IO.Read(file, iResultML);
        CHECK_EQUAL(sites * DIM1 * sizeof(int), retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(iValueML[iloop], iResultML[iloop]);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, iResultML);
        CHECK_EQUAL(-1, retval);
    }
}

TEST(ReadLine_Test_for_Int)
{
    StringS refString;
    IntS retVal = IO.ReadLine(0, refString);
    CHECK_EQUAL(-1, retVal);
}


const unsigned udata16[8] = {61536, 101, 30000, 60536, 21760, 23456, 43605, 32776};

//----------------------------------------------------------------------------- Test write and read for unsigned ---------------
TEST(Write_Read_Test_for_Unsigned)
{
    if (fp != NULL)
    {
	//----------------------------------------- Test write and read for UnsignedS ---------------
    	UnsignedS uValueS, uResultS;
    	UnsignedS1D uValueS1D_(1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S1D(uValueS1D_, udata, UDATA_SIZE, pstr);
	    uValueS = uValueS1D_[0];
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, uValueS);
        CHECK_EQUAL(sizeof(unsigned), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_EQUAL(*(unsigned *)str, *(unsigned *)buf);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        uResultS = 3;
    	retval = IO.Read(file, uResultS);
        CHECK_EQUAL(sizeof(unsigned), retval);
        CHECK_EQUAL(uValueS, uResultS);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, uResultS);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_UNS32 conversion
    	pstr = str;
    	len = InitData_SV_S1D(uValueS1D_, udata, UDATA_SIZE, pstr, BIG_ENDIAN_UNS32);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        uResultS = 3;
    	retval = IO.Read(file, uResultS, BIG_ENDIAN_UNS32);
        CHECK_EQUAL(sizeof(unsigned), retval);
        CHECK_EQUAL(uValueS, uResultS);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, uResultS, BIG_ENDIAN_UNS32);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_UNS16 conversion
      	pstr = str;
        len = InitData_SV_S1D(uValueS1D_, udata16, UDATA_SIZE, pstr, BIG_ENDIAN_UNS16);
	    uValueS = uValueS1D_[0];
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        uResultS = 3;
        retval = IO.Read(file, uResultS, BIG_ENDIAN_UNS16);
	    CHECK_EQUAL(sizeof(unsigned short), retval);
        CHECK_EQUAL(uValueS, uResultS);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, uResultS, BIG_ENDIAN_UNS16);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for UnsignedS1D -------------
        UnsignedS1D uValueS1D(DIM1), uResultS1D(DIM1);

    //-------- Test write to file
    	pstr = str;
    	len = InitData_SV_S1D(uValueS1D, udata, UDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, uValueS1D);
        CHECK_EQUAL(DIM1 * sizeof(unsigned), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
    	CHECK_EQUAL(retval, ivalue);
        tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL((unsigned *)str, (unsigned *)buf, DIM1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        uResultS1D = 3;
        retval = IO.Read(file, uResultS1D);
        CHECK_EQUAL(DIM1 * sizeof(unsigned), retval);
        CHECK_ARRAY_EQUAL(uValueS1D, uResultS1D, DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, uResultS1D);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_UNS32 conversion
        pstr = str;
        len = InitData_SV_S1D(uValueS1D, udata, UDATA_SIZE, pstr, BIG_ENDIAN_UNS32);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        uResultS1D = 3;
        retval = IO.Read(file, uResultS1D, BIG_ENDIAN_UNS32);
        CHECK_EQUAL(DIM1 * sizeof(unsigned), retval);
        CHECK_ARRAY_EQUAL(uValueS1D, uResultS1D, DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, uResultS1D, BIG_ENDIAN_UNS32);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_UNS16 conversion
        pstr = str;
        len = InitData_SV_S1D(uValueS1D, udata16, UDATA_SIZE, pstr, BIG_ENDIAN_UNS16);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        uResultS1D = 3;
        retval = IO.Read(file, uResultS1D, BIG_ENDIAN_UNS16);
    	CHECK_EQUAL(DIM1 * sizeof(unsigned short), retval);
        CHECK_ARRAY_EQUAL(uValueS1D, uResultS1D, DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, uResultS1D, BIG_ENDIAN_UNS16);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for UnsignedS2D -------------
        UnsignedS2D uValueS2D(DIM2, DIM1), uResultS2D(DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S2D(uValueS2D, udata, UDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, uValueS2D);
        CHECK_EQUAL(DIM2 * DIM1 * sizeof(unsigned), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL((unsigned *)str, (unsigned *)buf, DIM2 * DIM1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        uResultS2D = 3;
    	retval = IO.Read(file, uResultS2D);
        CHECK_EQUAL(DIM2 * DIM1 * sizeof(unsigned), retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(uValueS2D[iloop], uResultS2D[iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, uResultS2D);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_UNS32 conversion
    	pstr = str;
    	len = InitData_SV_S2D(uValueS2D, udata, UDATA_SIZE, pstr, BIG_ENDIAN_UNS32);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        uResultS2D = 3;
    	retval = IO.Read(file, uResultS2D, BIG_ENDIAN_UNS32);
        CHECK_EQUAL(DIM2 * DIM1 * sizeof(unsigned), retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(uValueS2D[iloop], uResultS2D[iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, uResultS2D, BIG_ENDIAN_UNS32);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_UNS16 conversion
      	pstr = str;
        len = InitData_SV_S2D(uValueS2D, udata16, UDATA_SIZE, pstr, BIG_ENDIAN_UNS16);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        uResultS2D = 3;
        retval = IO.Read(file, uResultS2D, BIG_ENDIAN_UNS16);
	    CHECK_EQUAL(DIM2 * DIM1 * sizeof(unsigned short), retval);
	    for (iloop = 0; iloop < DIM2; iloop++)
	    	CHECK_ARRAY_EQUAL(uValueS2D[iloop], uResultS2D[iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, uResultS2D, BIG_ENDIAN_UNS16);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for UnsignedS3D -------------
#ifdef ENABLE_3D
	    UnsignedS3D uValueS3D(DIM3, DIM2, DIM1), uResultS3D(DIM3, DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S3D(uValueS3D, udata, UDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, uValueS3D);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1 * sizeof(unsigned), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL((unsigned *)str, (unsigned *)buf, DIM3 * DIM2 * DIM1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        uResultS3D = 3;
    	retval = IO.Read(file, uResultS3D);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1 * sizeof(unsigned), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(uValueS3D[iloop2][iloop], uResultS3D[iloop2][iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, uResultS3D);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_UNS32 conversion
    	pstr = str;
    	len = InitData_SV_S3D(uValueS3D, udata, UDATA_SIZE, pstr, BIG_ENDIAN_UNS32);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        uResultS3D = 3;
    	retval = IO.Read(file, uResultS3D, BIG_ENDIAN_UNS32);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1 * sizeof(unsigned), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(uValueS3D[iloop2][iloop], uResultS3D[iloop2][iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, uResultS3D, BIG_ENDIAN_UNS32);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_UNS16 conversion
      	pstr = str;
        len = InitData_SV_S3D(uValueS3D, udata16, UDATA_SIZE, pstr, BIG_ENDIAN_UNS16);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        uResultS3D = 3;
        retval = IO.Read(file, uResultS3D, BIG_ENDIAN_UNS16);
	    CHECK_EQUAL(DIM3 * DIM2 * DIM1 * sizeof(unsigned short), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(uValueS3D[iloop2][iloop], uResultS3D[iloop2][iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, uResultS3D, BIG_ENDIAN_UNS16);
        CHECK_EQUAL(-1, retval);
#endif

    //----------------------------------------- Test write and read for UnsignedM ---------------
        UnsignedM uValueM, uResultM;

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_M(uValueM, udata, UDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, uValueM);
        CHECK_EQUAL(sites * sizeof(unsigned), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL((unsigned *)str, (unsigned *)buf, sites);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        uResultM = 3;
    	retval = IO.Read(file, uResultM);
        CHECK_EQUAL(sites * sizeof(unsigned), retval);
        CHECK_EQUAL(uValueM, uResultM);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, uResultM);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_UNS32 conversion
    	pstr = str;
    	len = InitData_SV_M(uValueM, udata, UDATA_SIZE, pstr, BIG_ENDIAN_UNS32);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        uResultM = 3;
    	retval = IO.Read(file, uResultM, BIG_ENDIAN_UNS32);
        CHECK_EQUAL(sites * sizeof(unsigned), retval);
        CHECK_EQUAL(uValueM, uResultM);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, uResultM, BIG_ENDIAN_UNS32);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_UNS16 conversion
      	pstr = str;
        len = InitData_SV_M(uValueM, udata16, UDATA_SIZE, pstr, BIG_ENDIAN_UNS16);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        uResultM = 3;
        retval = IO.Read(file, uResultM, BIG_ENDIAN_UNS16);
	    CHECK_EQUAL(sites * sizeof(unsigned short), retval);
        CHECK_EQUAL(uValueM, uResultM);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, uResultM, BIG_ENDIAN_UNS16);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for UnsignedM1D -------------
        UnsignedM1D uValueM1D(DIM1), uResultM1D(DIM1);

  	//-------- Test write to file
    	pstr = str;
    	len = InitData_SV_M1D(uValueM1D, udata, UDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, uValueM1D);
        CHECK_EQUAL(sites * DIM1 * sizeof(unsigned), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
    	CHECK_EQUAL(retval, ivalue);
        tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL((unsigned *)str, (unsigned *)buf, sites * DIM1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        uResultM1D = 3;
        retval = IO.Read(file, uResultM1D);
        CHECK_EQUAL(sites * DIM1 * sizeof(unsigned), retval);
        CHECK_ARRAY_EQUAL(uValueM1D, uResultM1D, DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, uResultM1D);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_UNS32 conversion
        pstr = str;
        len = InitData_SV_M1D(uValueM1D, udata, UDATA_SIZE, pstr, BIG_ENDIAN_UNS32);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        uResultM1D = 3;
        retval = IO.Read(file, uResultM1D, BIG_ENDIAN_UNS32);
        CHECK_EQUAL(sites * DIM1 * sizeof(unsigned), retval);
        CHECK_ARRAY_EQUAL(uValueM1D, uResultM1D, DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, uResultM1D, BIG_ENDIAN_UNS32);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_UNS16 conversion
        pstr = str;
        len = InitData_SV_M1D(uValueM1D, udata16, UDATA_SIZE, pstr, BIG_ENDIAN_UNS16);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        uResultM1D = 3;
        retval = IO.Read(file, uResultM1D, BIG_ENDIAN_UNS16);
    	CHECK_EQUAL(sites * DIM1 * sizeof(unsigned short), retval);
        CHECK_ARRAY_EQUAL(uValueM1D, uResultM1D, DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, uResultM1D, BIG_ENDIAN_UNS16);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for UnsignedM2D -------------
        UnsignedM2D uValueM2D(DIM2, DIM1), uResultM2D(DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_M2D(uValueM2D, udata, UDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, uValueM2D);
        CHECK_EQUAL(sites * DIM2 * DIM1 * sizeof(unsigned), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL((unsigned *)str, (unsigned *)buf, sites * DIM2 * DIM1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        uResultM2D = 3;
    	retval = IO.Read(file, uResultM2D);
        CHECK_EQUAL(sites * DIM2 * DIM1 * sizeof(unsigned), retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(uValueM2D[iloop], uResultM2D[iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, uResultM2D);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_UNS32 conversion
    	pstr = str;
    	len = InitData_SV_M2D(uValueM2D, udata, UDATA_SIZE, pstr, BIG_ENDIAN_UNS32);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        uResultM2D = 3;
    	retval = IO.Read(file, uResultM2D, BIG_ENDIAN_UNS32);
        CHECK_EQUAL(sites * DIM2 * DIM1 * sizeof(unsigned), retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(uValueM2D[iloop], uResultM2D[iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, uResultM2D, BIG_ENDIAN_UNS32);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_UNS16 conversion
      	pstr = str;
        len = InitData_SV_M2D(uValueM2D, udata16, UDATA_SIZE, pstr, BIG_ENDIAN_UNS16);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        uResultM2D = 3;
        retval = IO.Read(file, uResultM2D, BIG_ENDIAN_UNS16);
	    CHECK_EQUAL(sites * DIM2 * DIM1 * sizeof(unsigned short), retval);
	    for (iloop = 0; iloop < DIM2; iloop++)
	    	CHECK_ARRAY_EQUAL(uValueM2D[iloop], uResultM2D[iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, uResultM2D, BIG_ENDIAN_UNS16);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for UnsignedM3D -------------
#ifdef ENABLE_3D
	    UnsignedM3D uValueM3D(DIM3, DIM2, DIM1), uResultM3D(DIM3, DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_M3D(uValueM3D, udata, UDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, uValueM3D);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 * sizeof(unsigned), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL((unsigned *)str, (unsigned *)buf, sites * DIM3 * DIM2 * DIM1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        uResultM3D = 3;
    	retval = IO.Read(file, uResultM3D);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 * sizeof(unsigned), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(uValueM3D[iloop2][iloop], uResultM3D[iloop2][iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, uResultM3D);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_UNS32 conversion
    	pstr = str;
    	len = InitData_SV_M3D(uValueM3D, udata, UDATA_SIZE, pstr, BIG_ENDIAN_UNS32);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        uResultM3D = 3;
    	retval = IO.Read(file, uResultM3D, BIG_ENDIAN_UNS32);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 * sizeof(unsigned), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(uValueM3D[iloop2][iloop], uResultM3D[iloop2][iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, uResultM3D, BIG_ENDIAN_UNS32);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_UNS16 conversion
      	pstr = str;
        len = InitData_SV_M3D(uValueM3D, udata16, UDATA_SIZE, pstr, BIG_ENDIAN_UNS16);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        uResultM3D = 3;
        retval = IO.Read(file, uResultM3D, BIG_ENDIAN_UNS16);
	    CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 * sizeof(unsigned short), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(uValueM3D[iloop2][iloop], uResultM3D[iloop2][iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, uResultM3D, BIG_ENDIAN_UNS16);
        CHECK_EQUAL(-1, retval);
#endif

    //----------------------------------------- Test write and read for UnsignedSL --------------
        UnsignedSL uValueSL(DIM1), uResultSL(DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S1D(uValueSL, udata, UDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, uValueSL);
        CHECK_EQUAL(DIM1 * sizeof(unsigned), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL((unsigned *)str, (unsigned *)buf, DIM1);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        for (iloop = 0; iloop < DIM1; iloop++)
            uResultSL[iloop] = 3;
    	retval = IO.Read(file, uResultSL);
        CHECK_EQUAL(DIM1 * sizeof(unsigned), retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(uValueSL[iloop], uResultSL[iloop]);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, uResultSL);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for UnsignedML --------------
        UnsignedML uValueML(DIM1), uResultML(DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_ML(uValueML, udata, UDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, uValueML);
        CHECK_EQUAL(sites * DIM1 * sizeof(unsigned), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL((unsigned *)str, (unsigned *)buf, sites * DIM1);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            for (iloop = 0; iloop < DIM1; iloop++)
                uResultML[*si1][iloop] = 3;
    	retval = IO.Read(file, uResultML);
        CHECK_EQUAL(sites * DIM1 * sizeof(unsigned), retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(uValueML[iloop], uResultML[iloop]);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, uResultML);
        CHECK_EQUAL(-1, retval);
    }
}


const double fdata_f[8] = {0, 101.101, -202.202, 5000., -4000.444, 123456.789, -111.111, 22222.22};

//----------------------------------------------------------------------------- Test write and read for float ------------------
TEST(Write_Read_Test_for_Float)
{
    if (fp != NULL)
    {
	//----------------------------------------- Test write and read for FloatS ------------------
    	FloatS fValueS, fResultS;
    	FloatS1D fValueS1D_(1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S1D(fValueS1D_, fdata, FDATA_SIZE, pstr);
	    fValueS = fValueS1D_[0];
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, fValueS);
        CHECK_EQUAL(sizeof(double), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_EQUAL(*(double *)str, *(double *)buf);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        fResultS = -3.0;
    	retval = IO.Read(file, fResultS);
        CHECK_EQUAL(sizeof(double), retval);
        CHECK_CLOSE(fValueS, fResultS, ERROR_LIMIT1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, fResultS);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_DOUBLE conversion
    	pstr = str;
    	len = InitData_SV_S1D(fValueS1D_, fdata, FDATA_SIZE, pstr, BIG_ENDIAN_DOUBLE);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        fResultS = -3.0;
    	retval = IO.Read(file, fResultS, BIG_ENDIAN_DOUBLE);
        CHECK_EQUAL(sizeof(double), retval);
        CHECK_CLOSE(fValueS, fResultS, ERROR_LIMIT1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, fResultS, BIG_ENDIAN_DOUBLE);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_FLOAT conversion
      	pstr = str;
        len = InitData_SV_S1D(fValueS1D_, fdata_f, FDATA_SIZE, pstr, BIG_ENDIAN_FLOAT);
	    fValueS = fValueS1D_[0];
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        fResultS = -3.0;
        retval = IO.Read(file, fResultS, BIG_ENDIAN_FLOAT);
	    CHECK_EQUAL(sizeof(float), retval);
        CHECK_CLOSE(fValueS, fResultS, ERROR_LIMIT2);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, fResultS, BIG_ENDIAN_FLOAT);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for FloatS1D ----------------
        FloatS1D fValueS1D(DIM1), fResultS1D(DIM1);

   	//-------- Test write to file
    	pstr = str;
    	len = InitData_SV_S1D(fValueS1D, fdata, FDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, fValueS1D);
        CHECK_EQUAL(DIM1 * sizeof(double), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
    	CHECK_EQUAL(retval, ivalue);
        tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_CLOSE((double *)str, (double *)buf, DIM1, ERROR_LIMIT1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        fResultS1D = -3.0;
        retval = IO.Read(file, fResultS1D);
        CHECK_EQUAL(DIM1 * sizeof(double), retval);
        CHECK_ARRAY_CLOSE(fValueS1D, fResultS1D, DIM1, ERROR_LIMIT1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, fResultS1D);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_DOUBLE conversion
        pstr = str;
        len = InitData_SV_S1D(fValueS1D, fdata, FDATA_SIZE, pstr, BIG_ENDIAN_DOUBLE);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        fResultS1D = -3.0;
        retval = IO.Read(file, fResultS1D, BIG_ENDIAN_DOUBLE);
        CHECK_EQUAL(DIM1 * sizeof(double), retval);
        CHECK_ARRAY_CLOSE(fValueS1D, fResultS1D, DIM1, ERROR_LIMIT1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, fResultS1D, BIG_ENDIAN_DOUBLE);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_FLOAT conversion
        pstr = str;
        len = InitData_SV_S1D(fValueS1D, fdata_f, FDATA_SIZE, pstr, BIG_ENDIAN_FLOAT);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        fResultS1D = -3.0;
        retval = IO.Read(file, fResultS1D, BIG_ENDIAN_FLOAT);
    	CHECK_EQUAL(DIM1 * sizeof(float), retval);
        CHECK_ARRAY_CLOSE(fValueS1D, fResultS1D, DIM1, ERROR_LIMIT2);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, fResultS1D, BIG_ENDIAN_FLOAT);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for FloatS2D ----------------
        FloatS2D fValueS2D(DIM2, DIM1), fResultS2D(DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S2D(fValueS2D, fdata, FDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, fValueS2D);
        CHECK_EQUAL(DIM2 * DIM1 * sizeof(double), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_CLOSE((double *)str, (double *)buf, DIM2 * DIM1, ERROR_LIMIT1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        fResultS2D = -3.0;
    	retval = IO.Read(file, fResultS2D);
        CHECK_EQUAL(DIM2 * DIM1 * sizeof(double), retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_CLOSE(fValueS2D[iloop], fResultS2D[iloop], DIM1, ERROR_LIMIT1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, fResultS2D);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_DOUBLE conversion
    	pstr = str;
    	len = InitData_SV_S2D(fValueS2D, fdata, FDATA_SIZE, pstr, BIG_ENDIAN_DOUBLE);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        fResultS2D = -3.0;
    	retval = IO.Read(file, fResultS2D, BIG_ENDIAN_DOUBLE);
        CHECK_EQUAL(DIM2 * DIM1 * sizeof(double), retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_CLOSE(fValueS2D[iloop], fResultS2D[iloop], DIM1, ERROR_LIMIT1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, fResultS2D, BIG_ENDIAN_DOUBLE);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_FLOAT conversion
      	pstr = str;
        len = InitData_SV_S2D(fValueS2D, fdata_f, FDATA_SIZE, pstr, BIG_ENDIAN_FLOAT);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        fResultS2D = -3.0;
        retval = IO.Read(file, fResultS2D, BIG_ENDIAN_FLOAT);
	    CHECK_EQUAL(DIM2 * DIM1 * sizeof(float), retval);
	    for (iloop = 0; iloop < DIM2; iloop++)
	    	CHECK_ARRAY_CLOSE(fValueS2D[iloop], fResultS2D[iloop], DIM1, ERROR_LIMIT2);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, fResultS2D, BIG_ENDIAN_FLOAT);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for FloatS3D ----------------
#ifdef ENABLE_3D
	    FloatS3D fValueS3D(DIM3, DIM2, DIM1), fResultS3D(DIM3, DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S3D(fValueS3D, fdata, FDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, fValueS3D);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1 * sizeof(double), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_CLOSE((double *)str, (double *)buf, DIM3 * DIM2 * DIM1, ERROR_LIMIT1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        fResultS3D = -3.0;
    	retval = IO.Read(file, fResultS3D);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1 * sizeof(double), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_CLOSE(fValueS3D[iloop2][iloop], fResultS3D[iloop2][iloop], DIM1, ERROR_LIMIT1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, fResultS3D);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_DOUBLE conversion
    	pstr = str;
    	len = InitData_SV_S3D(fValueS3D, fdata, FDATA_SIZE, pstr, BIG_ENDIAN_DOUBLE);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        fResultS3D = -3.0;
    	retval = IO.Read(file, fResultS3D, BIG_ENDIAN_DOUBLE);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1 * sizeof(double), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_CLOSE(fValueS3D[iloop2][iloop], fResultS3D[iloop2][iloop], DIM1, ERROR_LIMIT1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, fResultS3D, BIG_ENDIAN_DOUBLE);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_FLOAT conversion
      	pstr = str;
        len = InitData_SV_S3D(fValueS3D, fdata_f, FDATA_SIZE, pstr, BIG_ENDIAN_FLOAT);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        fResultS3D = -3.0;
        retval = IO.Read(file, fResultS3D, BIG_ENDIAN_FLOAT);
	    CHECK_EQUAL(DIM3 * DIM2 * DIM1 * sizeof(float), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_CLOSE(fValueS3D[iloop2][iloop], fResultS3D[iloop2][iloop], DIM1, ERROR_LIMIT2);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, fResultS3D, BIG_ENDIAN_FLOAT);
        CHECK_EQUAL(-1, retval);
#endif

    //----------------------------------------- Test write and read for FloatM ------------------
        FloatM fValueM, fResultM;

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_M(fValueM, fdata, FDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, fValueM);
        CHECK_EQUAL(sites * sizeof(double), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_CLOSE((double *)str, (double *)buf, sites, ERROR_LIMIT1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        fResultM = -3.0;
    	retval = IO.Read(file, fResultM);
        CHECK_EQUAL(sites * sizeof(double), retval);
        CHECK_CLOSE(fValueM, fResultM, ERROR_LIMIT1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, fResultM);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_DOUBLE conversion
    	pstr = str;
    	len = InitData_SV_M(fValueM, fdata, FDATA_SIZE, pstr, BIG_ENDIAN_DOUBLE);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        fResultM = -3.0;
    	retval = IO.Read(file, fResultM, BIG_ENDIAN_DOUBLE);
        CHECK_EQUAL(sites * sizeof(double), retval);
        CHECK_CLOSE(fValueM, fResultM, ERROR_LIMIT1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, fResultM, BIG_ENDIAN_DOUBLE);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_FLOAT conversion
      	pstr = str;
        len = InitData_SV_M(fValueM, fdata_f, FDATA_SIZE, pstr, BIG_ENDIAN_FLOAT);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        fResultM = -3.0;
        retval = IO.Read(file, fResultM, BIG_ENDIAN_FLOAT);
	    CHECK_EQUAL(sites * sizeof(float), retval);
        CHECK_CLOSE(fValueM, fResultM, ERROR_LIMIT2);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, fResultM, BIG_ENDIAN_FLOAT);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for FloatM1D ----------------
        FloatM1D fValueM1D(DIM1), fResultM1D(DIM1);

   	//-------- Test write to file
    	pstr = str;
    	len = InitData_SV_M1D(fValueM1D, fdata, FDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, fValueM1D);
        CHECK_EQUAL(sites * DIM1 * sizeof(double), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
    	CHECK_EQUAL(retval, ivalue);
        tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_CLOSE((double *)str, (double *)buf, sites * DIM1, ERROR_LIMIT1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        fResultM1D = -3.0;
        retval = IO.Read(file, fResultM1D);
        CHECK_EQUAL(sites * DIM1 * sizeof(double), retval);
        CHECK_ARRAY_CLOSE(fValueM1D, fResultM1D, DIM1, ERROR_LIMIT1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, fResultM1D);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_DOUBLE conversion
        pstr = str;
        len = InitData_SV_M1D(fValueM1D, fdata, FDATA_SIZE, pstr, BIG_ENDIAN_DOUBLE);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        fResultM1D = -3.0;
        retval = IO.Read(file, fResultM1D, BIG_ENDIAN_DOUBLE);
        CHECK_EQUAL(sites * DIM1 * sizeof(double), retval);
        CHECK_ARRAY_CLOSE(fValueM1D, fResultM1D, DIM1, ERROR_LIMIT1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, fResultM1D, BIG_ENDIAN_DOUBLE);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_FLOAT conversion
        pstr = str;
        len = InitData_SV_M1D(fValueM1D, fdata_f, FDATA_SIZE, pstr, BIG_ENDIAN_FLOAT);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        fResultM1D = -3.0;
        retval = IO.Read(file, fResultM1D, BIG_ENDIAN_FLOAT);
    	CHECK_EQUAL(sites * DIM1 * sizeof(float), retval);
        CHECK_ARRAY_CLOSE(fValueM1D, fResultM1D, DIM1, ERROR_LIMIT2);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, fResultM1D, BIG_ENDIAN_FLOAT);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for FloatM2D ----------------
        FloatM2D fValueM2D(DIM2, DIM1), fResultM2D(DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_M2D(fValueM2D, fdata, FDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, fValueM2D);
        CHECK_EQUAL(sites * DIM2 * DIM1 * sizeof(double), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_CLOSE((double *)str, (double *)buf, sites * DIM2 * DIM1, ERROR_LIMIT1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        fResultM2D = -3.0;
    	retval = IO.Read(file, fResultM2D);
        CHECK_EQUAL(sites * DIM2 * DIM1 * sizeof(double), retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_CLOSE(fValueM2D[iloop], fResultM2D[iloop], DIM1, ERROR_LIMIT1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, fResultM2D);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_DOUBLE conversion
    	pstr = str;
    	len = InitData_SV_M2D(fValueM2D, fdata, FDATA_SIZE, pstr, BIG_ENDIAN_DOUBLE);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        fResultM2D = -3.0;
    	retval = IO.Read(file, fResultM2D, BIG_ENDIAN_DOUBLE);
        CHECK_EQUAL(sites * DIM2 * DIM1 * sizeof(double), retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_CLOSE(fValueM2D[iloop], fResultM2D[iloop], DIM1, ERROR_LIMIT1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, fResultM2D, BIG_ENDIAN_DOUBLE);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_FLOAT conversion
      	pstr = str;
        len = InitData_SV_M2D(fValueM2D, fdata_f, FDATA_SIZE, pstr, BIG_ENDIAN_FLOAT);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        fResultM2D = -3.0;
        retval = IO.Read(file, fResultM2D, BIG_ENDIAN_FLOAT);
	    CHECK_EQUAL(sites * DIM2 * DIM1 * sizeof(float), retval);
	    for (iloop = 0; iloop < DIM2; iloop++)
	    	CHECK_ARRAY_CLOSE(fValueM2D[iloop], fResultM2D[iloop], DIM1, ERROR_LIMIT2);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, fResultM2D, BIG_ENDIAN_FLOAT);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for FloatM3D ----------------
#ifdef ENABLE_3D
	    FloatM3D fValueM3D(DIM3, DIM2, DIM1), fResultM3D(DIM3, DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_M3D(fValueM3D, fdata, FDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, fValueM3D);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 * sizeof(double), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_CLOSE((double *)str, (double *)buf, sites * DIM3 * DIM2 * DIM1, ERROR_LIMIT1);

    //-------- Test read from file without conversion
        fseek(fp, 0, SEEK_SET);
        fResultM3D = -3.0;
    	retval = IO.Read(file, fResultM3D);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 * sizeof(double), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_CLOSE(fValueM3D[iloop2][iloop], fResultM3D[iloop2][iloop], DIM1, ERROR_LIMIT1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, fResultM3D);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_DOUBLE conversion
    	pstr = str;
    	len = InitData_SV_M3D(fValueM3D, fdata, FDATA_SIZE, pstr, BIG_ENDIAN_DOUBLE);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        fResultM3D = -3.0;
    	retval = IO.Read(file, fResultM3D, BIG_ENDIAN_DOUBLE);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 * sizeof(double), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_CLOSE(fValueM3D[iloop2][iloop], fResultM3D[iloop2][iloop], DIM1, ERROR_LIMIT1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, fResultM3D, BIG_ENDIAN_DOUBLE);
        CHECK_EQUAL(-1, retval);

    //-------- Test read from file with BIG_ENDIAN_FLOAT conversion
      	pstr = str;
        len = InitData_SV_M3D(fValueM3D, fdata_f, FDATA_SIZE, pstr, BIG_ENDIAN_FLOAT);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        fwrite(str, sizeof(char), len, fp);
        fseek(fp, 0, SEEK_SET);
        fResultM3D = -3.0;
        retval = IO.Read(file, fResultM3D, BIG_ENDIAN_FLOAT);
	    CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 * sizeof(float), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_CLOSE(fValueM3D[iloop2][iloop], fResultM3D[iloop2][iloop], DIM1, ERROR_LIMIT2);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, fResultM3D, BIG_ENDIAN_FLOAT);
        CHECK_EQUAL(-1, retval);
#endif

    //----------------------------------------- Test write and read for FloatSL -----------------
        FloatSL fValueSL(DIM1), fResultSL(DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S1D(fValueSL, fdata, FDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, fValueSL);
        CHECK_EQUAL(DIM1 * sizeof(double), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_CLOSE((double *)str, (double *)buf, DIM1, ERROR_LIMIT1);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        for (iloop = 0; iloop < DIM1; iloop++)
            fResultSL[iloop] = -3.0;
    	retval = IO.Read(file, fResultSL);
        CHECK_EQUAL(DIM1 * sizeof(double), retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_CLOSE(fValueSL[iloop], fResultSL[iloop], ERROR_LIMIT1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, fResultSL);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for FloatML -----------------
        FloatML fValueML(DIM1), fResultML(DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_ML(fValueML, fdata, FDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, fValueML);
        CHECK_EQUAL(sites * DIM1 * sizeof(double), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_CLOSE((double *)str, (double *)buf, sites * DIM1, ERROR_LIMIT1);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            for (iloop = 0; iloop < DIM1; iloop++)
                fResultML[*si1][iloop] = -3.0;
    	retval = IO.Read(file, fResultML);
        CHECK_EQUAL(sites * DIM1 * sizeof(double), retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_CLOSE(fValueML[iloop], fResultML[iloop], ERROR_LIMIT1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, fResultML);
        CHECK_EQUAL(-1, retval);
    }
}


const char* sdata_[8] = {"String0", "String1", "", "String3", "String4", "String5", "String6", "String7"};

//----------------------------------------------------------------------------- Test write and read for string -----------------
TEST(Write_Read_Test_for_String)
{
    if (fp != NULL)
    {
	//----------------------------------------- Test write and read for StringS -----------------
    	StringS sValueS, sResultS;
    	StringS1D sValueS1D_(1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S1D(sValueS1D_, sdata_, SDATA_SIZE, pstr);
	    sValueS = sValueS1D_[0];
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, sValueS);
        CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL(str, buf, retval);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        sResultS = "/";
    	retval = IO.Read(file, sResultS);
        CHECK_EQUAL(len, retval);
        CHECK_EQUAL(sValueS, sResultS);
        ftruncate(fp_no, 6);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, sResultS);
        CHECK_EQUAL(-1, retval);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, sResultS);
        CHECK_EQUAL(-1, retval);

    //-------- Test write and read for empty string
	    sValueS = "";
        fseek(fp, 0, SEEK_SET);
        retval = IO.Write(file, sValueS);
        CHECK_EQUAL(sizeof(int), retval);
        fseek(fp, 0, SEEK_SET);
    	tmp = -1;
        fread(&tmp, sizeof(tmp), 1, fp);
        CHECK_EQUAL(0, tmp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, sResultS);
        CHECK_EQUAL(sizeof(tmp), retval);
        CHECK_EQUAL("", sResultS);
        // Check error when string size is negative
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	tmp = -1;
        fwrite(&tmp, sizeof(tmp), 1, fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, sResultS);
        CHECK_EQUAL(-1, retval);

    //-------- Test write and read for long string
        sValueS = "";
        strcpy(str, "0123456789");
        len = strlen(str);
        tmp = 0;
        while (tmp < 2 * API_TEMP_STR_SIZE + 30)
        {
        	sValueS += str;
        	tmp += len;
        }
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Write(file, sValueS);
        CHECK_EQUAL(tmp + sizeof(int), retval);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, sResultS);
        CHECK_EQUAL(tmp + sizeof(int), retval);
        CHECK_EQUAL(sValueS, sResultS);
        // Check error when file size shorter than string size
        ftruncate(fp_no, API_TEMP_STR_SIZE + 30);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, sResultS);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for StringS1D ---------------
        StringS1D sValueS1D(DIM1), sResultS1D(DIM1);

    //-------- Test write to file
    	pstr = str;
    	len = InitData_SV_S1D(sValueS1D, sdata_, SDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, sValueS1D);
        CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
    	CHECK_EQUAL(retval, ivalue);
        tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL(str, buf, retval);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        sResultS1D = "/";
        retval = IO.Read(file, sResultS1D);
        CHECK_EQUAL(len, retval);
        CHECK_ARRAY_EQUAL(sValueS1D, sResultS1D, DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, sResultS1D);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for StringS2D ---------------
        StringS2D sValueS2D(DIM2, DIM1), sResultS2D(DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S2D(sValueS2D, sdata_, SDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, sValueS2D);
        CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL(str, buf, retval);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        sResultS2D = "/";
    	retval = IO.Read(file, sResultS2D);
        CHECK_EQUAL(len, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(sValueS2D[iloop], sResultS2D[iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, sResultS2D);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for StringS3D ---------------
#ifdef ENABLE_3D
	    StringS3D sValueS3D(DIM3, DIM2, DIM1), sResultS3D(DIM3, DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S3D(sValueS3D, sdata_, SDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, sValueS3D);
        CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL(str, buf, retval);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        sResultS3D = "/";
    	retval = IO.Read(file, sResultS3D);
        CHECK_EQUAL(len, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(sValueS3D[iloop2][iloop], sResultS3D[iloop2][iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, sResultS3D);
        CHECK_EQUAL(-1, retval);
#endif

    //----------------------------------------- Test write and read for StringM -----------------
        StringM sValueM, sResultM;

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_M(sValueM, sdata_, SDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, sValueM);
        CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL(str, buf, retval);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        sResultM = "/";
    	retval = IO.Read(file, sResultM);
        CHECK_EQUAL(len, retval);
        CHECK_EQUAL(sValueM, sResultM);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, sResultM);
        CHECK_EQUAL(-1, retval);

   //------------------------------------------ Test write and read for StringM1D ---------------
        StringM1D sValueM1D(DIM1), sResultM1D(DIM1);

   //-------- Test write to file
    	pstr = str;
    	len = InitData_SV_M1D(sValueM1D, sdata_, SDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, sValueM1D);
        CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
    	CHECK_EQUAL(retval, ivalue);
        tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL(str, buf, retval);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        sResultM1D = "/";
        retval = IO.Read(file, sResultM1D);
        CHECK_EQUAL(len, retval);
        CHECK_ARRAY_EQUAL(sValueM1D, sResultM1D, DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, sResultM1D);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for StringM2D ---------------
        StringM2D sValueM2D(DIM2, DIM1), sResultM2D(DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_M2D(sValueM2D, sdata_, SDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, sValueM2D);
        CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL(str, buf, retval);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        sResultM2D = "/";
    	retval = IO.Read(file, sResultM2D);
        CHECK_EQUAL(len, retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(sValueM2D[iloop], sResultM2D[iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, sResultM2D);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for StringM3D ---------------
#ifdef ENABLE_3D
	    StringM3D sValueM3D(DIM3, DIM2, DIM1), sResultM3D(DIM3, DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_M3D(sValueM3D, sdata_, SDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, sValueM3D);
        CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL(str, buf, retval);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        sResultM3D = "/";
    	retval = IO.Read(file, sResultM3D);
        CHECK_EQUAL(len, retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(sValueM3D[iloop2][iloop], sResultM3D[iloop2][iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, sResultM3D);
        CHECK_EQUAL(-1, retval);
#endif

    //----------------------------------------- Test write and read for StringSL ----------------
        StringSL sValueSL(DIM1), sResultSL(DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S1D(sValueSL, sdata_, SDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, sValueSL);
        CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL(str, buf, retval);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        for (iloop = 0; iloop < DIM1; iloop++)
            sResultSL[iloop] = "/";
    	retval = IO.Read(file, sResultSL);
        CHECK_EQUAL(len, retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(sValueSL[iloop], sResultSL[iloop]);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, sResultSL);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for StringML ----------------
        StringML sValueML(DIM1), sResultML(DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_ML(sValueML, sdata_, SDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, sValueML);
        CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL(str, buf, retval);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            for (iloop = 0; iloop < DIM1; iloop++)
                sResultML[*si1][iloop] = "/";
    	retval = IO.Read(file, sResultML);
        CHECK_EQUAL(len, retval);
        for (iloop = 0; iloop < DIM1; iloop++)
            CHECK_EQUAL(sValueML[iloop], sResultML[iloop]);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, sResultML);
        CHECK_EQUAL(-1, retval);
    }
}


//----------------------------------------------------------------------------- Test write and read for bool -------------------
TEST(Write_Read_Test_for_Bool)
{
    if (fp != NULL)
    {
	//----------------------------------------- Test write and read for BoolS -------------------
    	BoolS bValueS, bResultS;
    	BoolS1D bValueS1D_(1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S1D(bValueS1D_, bdata, BDATA_SIZE, pstr);
	    bValueS = bValueS1D_[0];
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, bValueS);
        CHECK_EQUAL(sizeof(bool), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL(str, buf, retval);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        bResultS = false;
    	retval = IO.Read(file, bResultS);
        CHECK_EQUAL(sizeof(bool), retval);
        CHECK_EQUAL(bValueS, bResultS);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, bResultS);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for BoolS1D -----------------
        BoolS1D bValueS1D(DIM1), bResultS1D(DIM1);

    //-------- Test write to file
    	pstr = str;
    	len = InitData_SV_S1D(bValueS1D, bdata, BDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, bValueS1D);
        CHECK_EQUAL(DIM1 * sizeof(bool), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
    	CHECK_EQUAL(retval, ivalue);
        tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL(str, buf, retval);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        bResultS1D = false;
        retval = IO.Read(file, bResultS1D);
        CHECK_EQUAL(DIM1 * sizeof(bool), retval);
        CHECK_ARRAY_EQUAL(bValueS1D, bResultS1D, DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, bResultS1D);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for BoolS2D -----------------
        BoolS2D bValueS2D(DIM2, DIM1), bResultS2D(DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S2D(bValueS2D, bdata, BDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, bValueS2D);
        CHECK_EQUAL(DIM2 * DIM1 * sizeof(bool), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL(str, buf, retval);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        bResultS2D = false;
    	retval = IO.Read(file, bResultS2D);
        CHECK_EQUAL(DIM2 * DIM1 * sizeof(bool), retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(bValueS2D[iloop], bResultS2D[iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, bResultS2D);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for BoolS3D -----------------
#ifdef ENABLE_3D
	    BoolS3D bValueS3D(DIM3, DIM2, DIM1), bResultS3D(DIM3, DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_S3D(bValueS3D, bdata, BDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, bValueS3D);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1 * sizeof(bool), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL(str, buf, retval);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        bResultS3D = false;
    	retval = IO.Read(file, bResultS3D);
        CHECK_EQUAL(DIM3 * DIM2 * DIM1 * sizeof(bool), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(bValueS3D[iloop2][iloop], bResultS3D[iloop2][iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, bResultS3D);
        CHECK_EQUAL(-1, retval);
#endif

    //----------------------------------------- Test write and read for BoolM -------------------
        BoolM bValueM, bResultM;

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_M(bValueM, bdata, BDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, bValueM);
        CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(sites * sizeof(bool), ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL(str, buf, retval);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        bResultM = false;
    	retval = IO.Read(file, bResultM);
        CHECK_EQUAL(sites * sizeof(bool), retval);
        CHECK_EQUAL(bValueM, bResultM);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, bResultM);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for BoolM1D -----------------
        BoolM1D bValueM1D(DIM1), bResultM1D(DIM1);

    //-------- Test write to file
    	pstr = str;
    	len = InitData_SV_M1D(bValueM1D, bdata, BDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, bValueM1D);
        CHECK_EQUAL(len, retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
    	CHECK_EQUAL(sites * DIM1 * sizeof(bool), ivalue);
        tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL(str, buf, retval);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        bResultM1D = false;
        retval = IO.Read(file, bResultM1D);
        CHECK_EQUAL(sites * DIM1 * sizeof(bool), retval);
        CHECK_ARRAY_EQUAL(bValueM1D, bResultM1D, DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
        retval = IO.Read(file, bResultM1D);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for BoolM2D -----------------
        BoolM2D bValueM2D(DIM2, DIM1), bResultM2D(DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_M2D(bValueM2D, bdata, BDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, bValueM2D);
        CHECK_EQUAL(sites * DIM2 * DIM1 * sizeof(bool), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL(str, buf, retval);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        bResultM2D = false;
    	retval = IO.Read(file, bResultM2D);
        CHECK_EQUAL(sites * DIM2 * DIM1 * sizeof(bool), retval);
        for (iloop = 0; iloop < DIM2; iloop++)
        	CHECK_ARRAY_EQUAL(bValueM2D[iloop], bResultM2D[iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, bResultM2D);
        CHECK_EQUAL(-1, retval);

    //----------------------------------------- Test write and read for BoolM3D -----------------
#ifdef ENABLE_3D
	    BoolM3D bValueM3D(DIM3, DIM2, DIM1), bResultM3D(DIM3, DIM2, DIM1);

	//-------- Test write to file
	    pstr = str;
	    len = InitData_SV_M3D(bValueM3D, bdata, BDATA_SIZE, pstr);
        fseek(fp, 0, SEEK_SET);
        ftruncate(fp_no, 0);
        retval = IO.Write(file, bValueM3D);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 * sizeof(bool), retval);
        fseek(fp, 0, SEEK_SET);
        ivalue = IO.Inquire(file);
	    CHECK_EQUAL(retval, ivalue);
    	tmp = retval;
        fread(buf, sizeof(char), tmp, fp);
        CHECK_ARRAY_EQUAL(str, buf, retval);

    //-------- Test read from file
        fseek(fp, 0, SEEK_SET);
        bResultM3D = false;
    	retval = IO.Read(file, bResultM3D);
        CHECK_EQUAL(sites * DIM3 * DIM2 * DIM1 * sizeof(bool), retval);
        for (iloop2 = 0; iloop2 < DIM3; iloop2++)
            for (iloop = 0; iloop < DIM2; iloop++)
        	    CHECK_ARRAY_EQUAL(bValueM3D[iloop2][iloop], bResultM3D[iloop2][iloop], DIM1);
        ftruncate(fp_no, 0);
        fflush(fp);
        fseek(fp, 0, SEEK_SET);
    	retval = IO.Read(file, bResultM3D);
        CHECK_EQUAL(-1, retval);
#endif
    }
    // delete temp file
    fclose(fp);
    remove(filename);
    if (str_max_size >= TEMP_STR_SIZE)
        cout << "***   Maximum string size is " << str_max_size << " , TEMP_STR_SIZE must be " << str_max_size + 1 << "   ***" << endl;
}


//#############################################################
//###################   Socket Test   #########################
//#############################################################

#define PORT_FILE_LOC "/tmp/portfile" // Pathname for port broadcast file.
#ifdef SOCKET_SERVER_RUNNING
TEST(Write_Socket_Test)
    {
    BoolS value;
    StringS svalue(PORT_FILE_LOC);
    StringS err_txt, test_txt, rslt_txt;
    IntS   file, err, size, stat, pos, a_val, b_val, c_val;
    BoolS   Data(true), Idata(0);
    BoolS1D Data1D(10, true), Idata1D(10, 0);
    BoolS2D Data2D(10, 10, true), Idata2D(10,10, 0);
    BoolM   DataM(true), IdataM(0);
    BoolM1D DataM1D(10, true), IdataM1D(10, 0);
    BoolM2D DataM2D(10, 10, true), IdataM2D(10,10, 0);
    UnsignedS upos;
    int    lfile, lerr, lsize, lstat, lpos, a,b,c;
    const char   *sptr;


    sptr = svalue;

    file = IO.Open(svalue, "s");

    lfile = file;
    if (isDumpDebug())
        fprintf (stdout, "(Write_Socket_Test) File ptr (/tmp/portfile) = %08x\n", lfile);

    if (file == 0)
        {
        lerr = err = IO.GetErrorNumber();
        err_txt = IO.GetErrorText(err);
        const char *lerr_txt = err_txt;
        if (isDumpDebug())
            fprintf (stdout, "(Write_Socket_Test) Data File error (/tmp/portfile) = %08x %s\n", lerr, lerr_txt);
        CHECK(file != 0);
        }
    else
        {
        test_txt = "This is a test\n";
        lstat = stat = IO.Write(file, test_txt);

        if (stat > 0)
            {
            if (isDumpDebug())
                fprintf (stdout, "(Write_Socket_Test) Success\n");
            lstat = stat = IO.Read(file, rslt_txt);
            if (stat > 0)
                {
                sptr = rslt_txt;
                if (isDumpDebug())
                    fprintf (stdout, "(Write_Socket_Test) Read %s", sptr);
                }
            else
                {
                lerr = err = IO.GetErrorNumber();
                err_txt = IO.GetErrorText(err);
                const char *lerr_txt = err_txt;
                if (isDumpDebug())
                    fprintf (stdout, "(Write_Socket_Test) Data read error = %08x %s\n", lerr, lerr_txt);
                CHECK(lstat > 0);
                }
            }
        else
            {
            lerr = err = IO.GetErrorNumber();
            err_txt = IO.GetErrorText(err);
            const char *lerr_txt = err_txt;
            if (isDumpDebug())
                fprintf (stdout, "(Write_Socket_Test) Data File Truncate error (/tmp/w1) = %08x %s\n", lerr, lerr_txt);
            CHECK(lstat > 0);
            }
        }
    if (file != 0)
        {
        a_val = 5;
        b_val = 13;
        a = b = c = 0;

        lstat = stat = IO.Write(file, a_val);
        a = a_val;

        lstat = stat = IO.Write(file, b_val);
        b = b_val;

        lstat = stat = IO.Read(file, c_val);
        c = c_val;

        if (isDumpDebug())
            fprintf (stdout, "(Write_Socket_Test) a = %d, b = %d, a + b = %d\n", a, b, c);
        }
    }
#endif


//#############################################################
//############   AWAV Write and Read Functions   ##############
//#############################################################

//----------------------------------------------------------------------------- Test wave Write and Read -----------------------
TEST(AWAV_Test)
{
	double s_interval[4] = {0.712345678901234567, 0.698765432109876543, 0.812345678901234567, 12.98765432109876543};
	#define SI_SIZE	4

	unsigned points[4]  = {DIM4 - LESS, DIM4 - 2*LESS, DIM4, DIM4 - 3*LESS};
	unsigned points_[4] = {(DIM4 - LESS) /2 , (DIM4 - 2*LESS) / 2, DIM4 / 2, (DIM4 - 3*LESS) / 2};
	#define P_SIZE	4

	char awt_path[1024] = {0};
	StringS path;
	StringS Wfname;
	const char *wfname;
	int filesize, date_offset, time_offset;

    BoolS bvalue;
    IntS retval;

	WaveTypeS  Type_RRECT(WAVE_RRECT);
	WaveTypeS  Type_CRECT(WAVE_CRECT);
	WaveTypeS  Type_POLAR(WAVE_POLAR);

	UnsignedS1D uValueS1D(DIM4), uResultS1D(1), uValueS1D_(DIM4 - LESS);
	UnsignedM1D uValueM1D(DIM4), uResultM1D(1);

	FloatS1D fValueS1D(DIM4), fResultS1D(1), fValueS1D_(DIM4 - LESS);
	FloatM1D fValueM1D(DIM4), fResultM1D(1);

    FloatS SampleIntervalS, SampleIntervalS_r;
    FloatM SampleIntervalM, SampleIntervalM_r;

    UnsignedS PointsS, PointsS_r;
    UnsignedM PointsM, PointsM_r;

    StringS	Name_RRECT("Sample_RRECT");
    StringS	Name_CRECT("Sample_CRECT");
    StringS	Name_POLAR("Sample_POLAR");

    StringS	Name_RRECT_F_W("Sample_RRECT_F_W");
    StringS	Name_CRECT_F_W("Sample_CRECT_F_W");
    StringS	Name_POLAR_F_W("Sample_POLAR_F_W");

    StringS	Name_RRECT_U_W("Sample_RRECT_U_W");
    StringS	Name_CRECT_U_W("Sample_CRECT_U_W");
    StringS	Name_POLAR_U_W("Sample_POLAR_U_W");

	//----------------------------------------- Test set wave path ------------------------------
	// determine path for wave files
    getcwd(awt_path, 1024);
    path = awt_path;
    pstr = strrchr(awt_path, '/');
    if (pstr != NULL)
        *pstr = 0;

	//-------- Test default path for wave files
    Wfname = "Test_file";
	SampleIntervalS = 1;
	fValueS1D = 1.1;
    IO.WriteWave(Wfname, Type_RRECT, fValueS1D, SampleIntervalS);
    Wfname += ".awav";
    bvalue = IO.Exist(Wfname);
    CHECK_EQUAL(true, bvalue);
    retval = IO.Delete(Wfname);
    CHECK_EQUAL(0, retval);

	//-------- Test set wave files path
    Wfname = awt_path;
    Wfname += "/wave";
    IO.SetWavePath(Wfname);       // generate error: "The specified path doesn't exist."
    Wfname = awt_path;
    Wfname += "/IOBifs.err";
    IO.SetWavePath(Wfname);       // generate error: "Not a directory"
    	path += "/wavefiles";
    	IO.SetWavePath(path);
    path += "/";
    Wfname = path;
    Wfname += Name_RRECT_F_W;
    Wfname += ".awav";
    wfname = Wfname;
	pstr = str;
	SampleIntervalS = 0.712345678901234567;
    InitWave_S1D(fValueS1D, fdata, FDATA_SIZE, 0, pstr, wfname, SampleIntervalS, Type_RRECT, date_offset, time_offset);
    len = strlen(str);
    IO.WriteWave(Name_RRECT_F_W, Type_RRECT, fValueS1D, SampleIntervalS);
    bvalue = IO.Exist(Wfname);
    CHECK_EQUAL(true, bvalue);

    //----------------------------------------- Test wave write and read for FloatS1D -----------
	//------------------------ Test write and read for WAVE_RRECT type ---------
	//-------- Test write wave file without points
    fp = fopen(wfname, "r");
    CHECK(fp != NULL);
    if (fp != NULL)
    {
        fp_no = fileno(fp);
        fseek(fp, 0, SEEK_END);
        filesize = ftell (fp);
        rewind(fp);
        CHECK_EQUAL(len, filesize);
    	CHECK(len < TEMP_STR_SIZE);
        memset (buf, 0, TEMP_STR_SIZE);
        fread(buf, sizeof(char), len, fp);
        CorrectDateTimeStamp(str, buf, date_offset, time_offset);
        CHECK_EQUAL(str, buf);
    	fclose(fp);
    }

    //-------- Test read wave file without points
    SampleIntervalS_r = -3.0;
    fResultS1D = -3.0;
    IO.ReadWave(Name_RRECT_F_W, Type_RRECT, fResultS1D, SampleIntervalS_r);
    CHECK_EQUAL(DIM4, fResultS1D.GetSize());
    CHECK_CLOSE(SampleIntervalS, SampleIntervalS_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(fValueS1D, fResultS1D, DIM4, ERROR_LIMIT1);

    //-------- Test write wave file with points
    PointsS = DIM4 - LESS;
	pstr = str;
    InitWave_S1D(fValueS1D_, fdata, FDATA_SIZE, 0, pstr, wfname, SampleIntervalS, Type_RRECT, date_offset, time_offset);
    len = strlen(str);
    IO.WriteWave(Name_RRECT_F_W, Type_RRECT, fValueS1D, SampleIntervalS, PointsS);
    fp = fopen(wfname, "r");
    CHECK(fp != NULL);
    if (fp != NULL)
    {
        fp_no = fileno(fp);
        fseek(fp, 0, SEEK_END);
        filesize = ftell (fp);
        rewind(fp);
        CHECK_EQUAL(len, filesize);
    	CHECK(len < TEMP_STR_SIZE);
        memset (buf, 0, TEMP_STR_SIZE);
        fread(buf, sizeof(char), len, fp);
        CorrectDateTimeStamp(str, buf, date_offset, time_offset);
        CHECK_EQUAL(str, buf);
    	fclose(fp);
    }

    //-------- Test read wave file with points
    PointsS_r = -3;
    SampleIntervalS_r = -3.0;
    fResultS1D = -3.0;
    IO.ReadWave(Name_RRECT_F_W, Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r);
    CHECK_EQUAL(DIM4 - LESS, fResultS1D.GetSize());
    CHECK_EQUAL(PointsS, PointsS_r);
    CHECK_CLOSE(SampleIntervalS, SampleIntervalS_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(fValueS1D_, fResultS1D, DIM4 - LESS, ERROR_LIMIT1);

	//------------------------ Test write and read for WAVE_CRECT type ---------
	//-------- Test write wave file without points
    Wfname = path;
    Wfname += Name_CRECT_F_W;
    Wfname += ".awav";
    wfname = Wfname;
	pstr = str;
	SampleIntervalS = 0.712345678901234567;
    InitWave_S1D(fValueS1D, fdata, FDATA_SIZE, 0, pstr, wfname, SampleIntervalS, Type_CRECT, date_offset, time_offset);
    len = strlen(str);
    IO.WriteWave(Name_CRECT_F_W, Type_CRECT, fValueS1D, SampleIntervalS);
    fp = fopen(wfname, "r");
    CHECK(fp != NULL);
    if (fp != NULL)
    {
        fp_no = fileno(fp);
        fseek(fp, 0, SEEK_END);
        filesize = ftell (fp);
        rewind(fp);
        CHECK_EQUAL(len, filesize);
    	CHECK(len < TEMP_STR_SIZE);
        memset (buf, 0, TEMP_STR_SIZE);
        fread(buf, sizeof(char), len, fp);
        CorrectDateTimeStamp(str, buf, date_offset, time_offset);
        CHECK_EQUAL(str, buf);
    	fclose(fp);
    }

    //-------- Test read wave file without points
    SampleIntervalS_r = -3.0;
    fResultS1D = -3.0;
    IO.ReadWave(Name_CRECT_F_W, Type_CRECT, fResultS1D, SampleIntervalS_r);
    CHECK_EQUAL(DIM4, fResultS1D.GetSize());
    CHECK_CLOSE(SampleIntervalS, SampleIntervalS_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(fValueS1D, fResultS1D, DIM4, ERROR_LIMIT1);

    //-------- Test write wave file with points
    PointsS = (DIM4 - LESS) / 2;
	pstr = str;
    InitWave_S1D(fValueS1D_, fdata, FDATA_SIZE, 0, pstr, wfname, SampleIntervalS, Type_CRECT, date_offset, time_offset);
    len = strlen(str);
    IO.WriteWave(Name_CRECT_F_W, Type_CRECT, fValueS1D, SampleIntervalS, PointsS);
    fp = fopen(wfname, "r");
    CHECK(fp != NULL);
    if (fp != NULL)
    {
        fp_no = fileno(fp);
        fseek(fp, 0, SEEK_END);
        filesize = ftell (fp);
        rewind(fp);
        CHECK_EQUAL(len, filesize);
    	CHECK(len < TEMP_STR_SIZE);
        memset (buf, 0, TEMP_STR_SIZE);
        fread(buf, sizeof(char), len, fp);
        CorrectDateTimeStamp(str, buf, date_offset, time_offset);
        CHECK_EQUAL(str, buf);
    	fclose(fp);
    }

    //-------- Test read wave file with points
    PointsS_r = -3;
    SampleIntervalS_r = -3.0;
    fResultS1D = -3.0;
    IO.ReadWave(Name_CRECT_F_W, Type_CRECT, fResultS1D, SampleIntervalS_r, PointsS_r);
    CHECK_EQUAL(DIM4 - LESS, fResultS1D.GetSize());
    CHECK_EQUAL(PointsS, PointsS_r);
    CHECK_CLOSE(SampleIntervalS, SampleIntervalS_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(fValueS1D_, fResultS1D, DIM4 - LESS, ERROR_LIMIT1);

	//------------------------ Test write and read for WAVE_POLAR type ---------
	//-------- Test write wave file without points
    Wfname = path;
    Wfname += Name_POLAR_F_W;
    Wfname += ".awav";
    wfname = Wfname;
	pstr = str;
	SampleIntervalS = 0.712345678901234567;
    InitWave_S1D(fValueS1D, fdata, FDATA_SIZE, 0, pstr, wfname, SampleIntervalS, Type_POLAR, date_offset, time_offset);
    len = strlen(str);
    IO.WriteWave(Name_POLAR_F_W, Type_POLAR, fValueS1D, SampleIntervalS);
    fp = fopen(wfname, "r");
    CHECK(fp != NULL);
    if (fp != NULL)
    {
        fp_no = fileno(fp);
        fseek(fp, 0, SEEK_END);
        filesize = ftell (fp);
        rewind(fp);
        CHECK_EQUAL(len, filesize);
    	CHECK(len < TEMP_STR_SIZE);
        memset (buf, 0, TEMP_STR_SIZE);
        fread(buf, sizeof(char), len, fp);
        CorrectDateTimeStamp(str, buf, date_offset, time_offset);
        CHECK_EQUAL(str, buf);
    	fclose(fp);
    }

    //-------- Test read wave file without points
    SampleIntervalS_r = -3.0;
    fResultS1D = -3.0;
    IO.ReadWave(Name_POLAR_F_W, Type_POLAR, fResultS1D, SampleIntervalS_r);
    CHECK_EQUAL(DIM4, fResultS1D.GetSize());
    CHECK_CLOSE(SampleIntervalS, SampleIntervalS_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(fValueS1D, fResultS1D, DIM4, ERROR_LIMIT1);

    //-------- Test write wave file with points
    PointsS = (DIM4 - LESS) / 2;
	pstr = str;
    InitWave_S1D(fValueS1D_, fdata, FDATA_SIZE, 0, pstr, wfname, SampleIntervalS, Type_POLAR, date_offset, time_offset);
    len = strlen(str);
    IO.WriteWave(Name_POLAR_F_W, Type_POLAR, fValueS1D, SampleIntervalS, PointsS);
    fp = fopen(wfname, "r");
    CHECK(fp != NULL);
    if (fp != NULL)
    {
        fp_no = fileno(fp);
        fseek(fp, 0, SEEK_END);
        filesize = ftell (fp);
        rewind(fp);
        CHECK_EQUAL(len, filesize);
    	CHECK(len < TEMP_STR_SIZE);
        memset (buf, 0, TEMP_STR_SIZE);
        fread(buf, sizeof(char), len, fp);
        CorrectDateTimeStamp(str, buf, date_offset, time_offset);
        CHECK_EQUAL(str, buf);
    	fclose(fp);
    }

    //-------- Test read wave file with points
    PointsS_r = -3;
    SampleIntervalS_r = -3.0;
    fResultS1D = -3.0;
    IO.ReadWave(Name_POLAR_F_W, Type_POLAR, fResultS1D, SampleIntervalS_r, PointsS_r);
    CHECK_EQUAL(DIM4 - LESS, fResultS1D.GetSize());
    CHECK_EQUAL(PointsS, PointsS_r);
    CHECK_CLOSE(SampleIntervalS, SampleIntervalS_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(fValueS1D_, fResultS1D, DIM4 - LESS, ERROR_LIMIT1);

    //----------------------------------------- Test wave write and read for UnsignedS1D --------
	//------------------------ Test write and read for WAVE_RRECT type ---------
	//-------- Test write wave file without points
    Wfname = path;
    Wfname += Name_RRECT_U_W;
    Wfname += ".awav";
    wfname = Wfname;
	pstr = str;
	SampleIntervalS = 0.712345678901234567;
    InitWave_S1D(uValueS1D, udata, UDATA_SIZE, 0, pstr, wfname, SampleIntervalS, Type_RRECT, date_offset, time_offset);
    len = strlen(str);
    IO.WriteWave(Name_RRECT_U_W, Type_RRECT, uValueS1D, SampleIntervalS);
    fp = fopen(wfname, "r");
    CHECK(fp != NULL);
    if (fp != NULL)
    {
        fp_no = fileno(fp);
        fseek(fp, 0, SEEK_END);
        filesize = ftell (fp);
        rewind(fp);
        CHECK_EQUAL(len, filesize);
    	CHECK(len < TEMP_STR_SIZE);
        memset (buf, 0, TEMP_STR_SIZE);
        fread(buf, sizeof(char), len, fp);
        CorrectDateTimeStamp(str, buf, date_offset, time_offset);
        CHECK_EQUAL(str, buf);
    	fclose(fp);
    }

    //-------- Test read wave file without points
    SampleIntervalS_r = -3.0;
    uResultS1D = 3;
    IO.ReadWave(Name_RRECT_U_W, Type_RRECT, uResultS1D, SampleIntervalS_r);
    CHECK_EQUAL(DIM4, uResultS1D.GetSize());
    CHECK_CLOSE(SampleIntervalS, SampleIntervalS_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(uValueS1D, uResultS1D, DIM4, ERROR_LIMIT1);

    //-------- Test write wave file with points
    PointsS = DIM4 - LESS;
	pstr = str;
    InitWave_S1D(uValueS1D_, udata, UDATA_SIZE, 0, pstr, wfname, SampleIntervalS, Type_RRECT, date_offset, time_offset);
    len = strlen(str);
    IO.WriteWave(Name_RRECT_U_W, Type_RRECT, uValueS1D, SampleIntervalS, PointsS);
    fp = fopen(wfname, "r");
    CHECK(fp != NULL);
    if (fp != NULL)
    {
        fp_no = fileno(fp);
        fseek(fp, 0, SEEK_END);
        filesize = ftell (fp);
        rewind(fp);
        CHECK_EQUAL(len, filesize);
    	CHECK(len < TEMP_STR_SIZE);
        memset (buf, 0, TEMP_STR_SIZE);
        fread(buf, sizeof(char), len, fp);
        CorrectDateTimeStamp(str, buf, date_offset, time_offset);
        CHECK_EQUAL(str, buf);
    	fclose(fp);
    }

    //-------- Test read wave file with points
    PointsS_r = -3;
    SampleIntervalS_r = -3.0;
    uResultS1D = 3;
    IO.ReadWave(Name_RRECT_U_W, Type_RRECT, uResultS1D, SampleIntervalS_r, PointsS_r);
    CHECK_EQUAL(DIM4 - LESS, uResultS1D.GetSize());
    CHECK_EQUAL(PointsS, PointsS_r);
    CHECK_CLOSE(SampleIntervalS, SampleIntervalS_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(uValueS1D_, uResultS1D, DIM4 - LESS, ERROR_LIMIT1);

	//------------------------ Test write and read for WAVE_CRECT type ---------
	//-------- Test write wave file without points
    Wfname = path;
    Wfname += Name_CRECT_U_W;
    Wfname += ".awav";
    wfname = Wfname;
	pstr = str;
	SampleIntervalS = 0.712345678901234567;
    InitWave_S1D(uValueS1D, udata, UDATA_SIZE, 0, pstr, wfname, SampleIntervalS, Type_CRECT, date_offset, time_offset);
    len = strlen(str);
    IO.WriteWave(Name_CRECT_U_W, Type_CRECT, uValueS1D, SampleIntervalS);
    fp = fopen(wfname, "r");
    CHECK(fp != NULL);
    if (fp != NULL)
    {
        fp_no = fileno(fp);
        fseek(fp, 0, SEEK_END);
        filesize = ftell (fp);
        rewind(fp);
        CHECK_EQUAL(len, filesize);
    	CHECK(len < TEMP_STR_SIZE);
        memset (buf, 0, TEMP_STR_SIZE);
        fread(buf, sizeof(char), len, fp);
        CorrectDateTimeStamp(str, buf, date_offset, time_offset);
        CHECK_EQUAL(str, buf);
    	fclose(fp);
    }

    //-------- Test read wave file without points
    SampleIntervalS_r = -3.0;
    uResultS1D = 3;
    IO.ReadWave(Name_CRECT_U_W, Type_CRECT, uResultS1D, SampleIntervalS_r);
    CHECK_EQUAL(DIM4, uResultS1D.GetSize());
    CHECK_CLOSE(SampleIntervalS, SampleIntervalS_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(uValueS1D, uResultS1D, DIM4, ERROR_LIMIT1);

    //-------- Test write wave file with points
    PointsS = (DIM4 - LESS) / 2;
	pstr = str;
    InitWave_S1D(uValueS1D_, udata, UDATA_SIZE, 0, pstr, wfname, SampleIntervalS, Type_CRECT, date_offset, time_offset);
    len = strlen(str);
    IO.WriteWave(Name_CRECT_U_W, Type_CRECT, uValueS1D, SampleIntervalS, PointsS);
    fp = fopen(wfname, "r");
    CHECK(fp != NULL);
    if (fp != NULL)
    {
        fp_no = fileno(fp);
        fseek(fp, 0, SEEK_END);
        filesize = ftell (fp);
        rewind(fp);
        CHECK_EQUAL(len, filesize);
    	CHECK(len < TEMP_STR_SIZE);
        memset (buf, 0, TEMP_STR_SIZE);
        fread(buf, sizeof(char), len, fp);
        CorrectDateTimeStamp(str, buf, date_offset, time_offset);
        CHECK_EQUAL(str, buf);
    	fclose(fp);
    }

    //-------- Test read wave file with points
    PointsS_r = -3;
    SampleIntervalS_r = -3.0;
    uResultS1D = 3;
    IO.ReadWave(Name_CRECT_U_W, Type_CRECT, uResultS1D, SampleIntervalS_r, PointsS_r);
    CHECK_EQUAL(DIM4 - LESS, uResultS1D.GetSize());
    CHECK_EQUAL(PointsS, PointsS_r);
    CHECK_CLOSE(SampleIntervalS, SampleIntervalS_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(uValueS1D_, uResultS1D, DIM4 - LESS, ERROR_LIMIT1);

	//------------------------ Test write and read for WAVE_POLAR type ---------
	//-------- Test write wave file without points
    Wfname = path;
    Wfname += Name_POLAR_U_W;
    Wfname += ".awav";
    wfname = Wfname;
	pstr = str;
	SampleIntervalS = 0.712345678901234567;
    InitWave_S1D(uValueS1D, udata, UDATA_SIZE, 0, pstr, wfname, SampleIntervalS, Type_POLAR, date_offset, time_offset);
    len = strlen(str);
    IO.WriteWave(Name_POLAR_U_W, Type_POLAR, uValueS1D, SampleIntervalS);
    fp = fopen(wfname, "r");
    CHECK(fp != NULL);
    if (fp != NULL)
    {
        fp_no = fileno(fp);
        fseek(fp, 0, SEEK_END);
        filesize = ftell (fp);
        rewind(fp);
        CHECK_EQUAL(len, filesize);
    	CHECK(len < TEMP_STR_SIZE);
        memset (buf, 0, TEMP_STR_SIZE);
        fread(buf, sizeof(char), len, fp);
        CorrectDateTimeStamp(str, buf, date_offset, time_offset);
        CHECK_EQUAL(str, buf);
    	fclose(fp);
    }

    //-------- Test read wave file without points
    SampleIntervalS_r = -3.0;
    uResultS1D = 3;
    IO.ReadWave(Name_POLAR_U_W, Type_POLAR, uResultS1D, SampleIntervalS_r);
    CHECK_EQUAL(DIM4, uResultS1D.GetSize());
    CHECK_CLOSE(SampleIntervalS, SampleIntervalS_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(uValueS1D, uResultS1D, DIM4, ERROR_LIMIT1);

    //-------- Test write wave file with points
    PointsS = (DIM4 - LESS) / 2;
	pstr = str;
    InitWave_S1D(uValueS1D_, udata, UDATA_SIZE, 0, pstr, wfname, SampleIntervalS, Type_POLAR, date_offset, time_offset);
    len = strlen(str);
    IO.WriteWave(Name_POLAR_U_W, Type_POLAR, uValueS1D, SampleIntervalS, PointsS);
    fp = fopen(wfname, "r");
    CHECK(fp != NULL);
    if (fp != NULL)
    {
        fp_no = fileno(fp);
        fseek(fp, 0, SEEK_END);
        filesize = ftell (fp);
        rewind(fp);
        CHECK_EQUAL(len, filesize);
    	CHECK(len < TEMP_STR_SIZE);
        memset (buf, 0, TEMP_STR_SIZE);
        fread(buf, sizeof(char), len, fp);
        CorrectDateTimeStamp(str, buf, date_offset, time_offset);
        CHECK_EQUAL(str, buf);
    	fclose(fp);
    }

    //-------- Test read wave file with points
    PointsS_r = -3;
    SampleIntervalS_r = -3.0;
    uResultS1D = 3;
    IO.ReadWave(Name_POLAR_U_W, Type_POLAR, uResultS1D, SampleIntervalS_r, PointsS_r);
    CHECK_EQUAL(DIM4 - LESS, uResultS1D.GetSize());
    CHECK_EQUAL(PointsS, PointsS_r);
    CHECK_CLOSE(SampleIntervalS, SampleIntervalS_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(uValueS1D_, uResultS1D, DIM4 - LESS, ERROR_LIMIT1);

    //----------------------------------------- Test wave write and read for FloatM1D -----------
	//------------------------ Test write and read for WAVE_RRECT type ---------
	//-------- Test write wave file without points
    Init_SV_M(SampleIntervalM, s_interval, SI_SIZE);
    Init_SV_M1D(fValueM1D, fdata, FDATA_SIZE);
    IO.WriteWave(Name_RRECT_F_W, Type_RRECT, fValueM1D, SampleIntervalM);
    // Check files for sites
    tmp = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, tmp += DIM4)
    {
        sprintf(str, "_site%i.awav", *si1);
        Wfname = path;
        Wfname += Name_RRECT_F_W;
        Wfname += str;
        wfname = Wfname;
    	pstr = str;
        InitWave_S1D(fValueS1D, fdata, FDATA_SIZE, tmp % FDATA_SIZE, pstr, wfname, SampleIntervalM[*si1], Type_RRECT, date_offset, time_offset);
        len = strlen(str);
        fp = fopen(wfname, "r");
        CHECK(fp != NULL);
        if (fp != NULL)
        {
            fp_no = fileno(fp);
            fseek(fp, 0, SEEK_END);
            filesize = ftell (fp);
            rewind(fp);
            CHECK_EQUAL(len, filesize);
        	CHECK(len < TEMP_STR_SIZE);
            memset (buf, 0, TEMP_STR_SIZE);
            fread(buf, sizeof(char), len, fp);
            CorrectDateTimeStamp(buf, str, date_offset, time_offset, 7);
            CHECK_EQUAL(str, buf);
        	fclose(fp);
        }
    }

    //-------- Test read wave file without points
    SampleIntervalM_r = -3.0;
    fResultM1D = -3.0;
    IO.ReadWave(Name_RRECT_F_W, Type_RRECT, fResultM1D, SampleIntervalM_r);
    CHECK_EQUAL(DIM4, fResultM1D.GetSize());
    CHECK_CLOSE(SampleIntervalM, SampleIntervalM_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(fValueM1D, fResultM1D, DIM4, ERROR_LIMIT1);

    //-------- Test write wave file with points
    Init_SV_M(PointsM, points, P_SIZE);
    IO.WriteWave(Name_RRECT_F_W, Type_RRECT, fValueM1D, SampleIntervalM, PointsM);
    // Check files for sites
    tmp = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, tmp += DIM4)
    {
        sprintf(str, "_site%i.awav", *si1);
        Wfname = path;
        Wfname += Name_RRECT_F_W;
        Wfname += str;
        wfname = Wfname;
        len = PointsM[*si1];
        fValueS1D_.Resize(len);
    	pstr = str;
        InitWave_S1D(fValueS1D_, fdata, FDATA_SIZE, tmp % FDATA_SIZE, pstr, wfname, SampleIntervalM[*si1], Type_RRECT, date_offset, time_offset);
        len = strlen(str);
        fValueS1D_.Resize(DIM4);
        fValueM1D[*si1] = fValueS1D_;
        fp = fopen(wfname, "r");
        CHECK(fp != NULL);
        if (fp != NULL)
        {
            fp_no = fileno(fp);
            fseek(fp, 0, SEEK_END);
            filesize = ftell (fp);
            rewind(fp);
            CHECK_EQUAL(len, filesize);
        	CHECK(len < TEMP_STR_SIZE);
            memset (buf, 0, TEMP_STR_SIZE);
            fread(buf, sizeof(char), len, fp);
            CorrectDateTimeStamp(buf, str, date_offset, time_offset, 7);
            CHECK_EQUAL(str, buf);
        	fclose(fp);
        }
    }

    //-------- Test read wave file with points
    PointsM_r = -3;
    SampleIntervalM_r = -3.0;
    fResultM1D = -3.0;
    IO.ReadWave(Name_RRECT_F_W, Type_RRECT, fResultM1D, SampleIntervalM_r, PointsM_r);
    CHECK_EQUAL(DIM4, fResultM1D.GetSize());
    CHECK_EQUAL(PointsM, PointsM_r);
    CHECK_CLOSE(SampleIntervalM, SampleIntervalM_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(fValueM1D, fResultM1D, DIM4, ERROR_LIMIT1);

	//------------------------ Test write and read for WAVE_CRECT type ---------
	//-------- Test write wave file without points
    Init_SV_M(SampleIntervalM, s_interval, SI_SIZE);
    Init_SV_M1D(fValueM1D, fdata, FDATA_SIZE);
    IO.WriteWave(Name_CRECT_F_W, Type_CRECT, fValueM1D, SampleIntervalM);
    // Check files for sites
    tmp = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, tmp += DIM4)
    {
        sprintf(str, "_site%i.awav", *si1);
        Wfname = path;
        Wfname += Name_CRECT_F_W;
        Wfname += str;
        wfname = Wfname;
    	pstr = str;
        InitWave_S1D(fValueS1D, fdata, FDATA_SIZE, tmp % FDATA_SIZE, pstr, wfname, SampleIntervalM[*si1], Type_CRECT, date_offset, time_offset);
        len = strlen(str);
        fp = fopen(wfname, "r");
        CHECK(fp != NULL);
        if (fp != NULL)
        {
            fp_no = fileno(fp);
            fseek(fp, 0, SEEK_END);
            filesize = ftell (fp);
            rewind(fp);
            CHECK_EQUAL(len, filesize);
        	CHECK(len < TEMP_STR_SIZE);
            memset (buf, 0, TEMP_STR_SIZE);
            fread(buf, sizeof(char), len, fp);
            CorrectDateTimeStamp(buf, str, date_offset, time_offset, 7);
            CHECK_EQUAL(str, buf);
        	fclose(fp);
        }
    }

    //-------- Test read wave file without points
    SampleIntervalM_r = -3.0;
    fResultM1D = -3.0;
    IO.ReadWave(Name_CRECT_F_W, Type_CRECT, fResultM1D, SampleIntervalM_r);
    CHECK_EQUAL(DIM4, fResultM1D.GetSize());
    CHECK_CLOSE(SampleIntervalM, SampleIntervalM_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(fValueM1D, fResultM1D, DIM4, ERROR_LIMIT1);

    //-------- Test write wave file with points
    Init_SV_M(PointsM, points_, P_SIZE);
    IO.WriteWave(Name_CRECT_F_W, Type_CRECT, fValueM1D, SampleIntervalM, PointsM);
    // Check files for sites
    tmp = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, tmp += DIM4)
    {
        sprintf(str, "_site%i.awav", *si1);
        Wfname = path;
        Wfname += Name_CRECT_F_W;
        Wfname += str;
        wfname = Wfname;
        len = PointsM[*si1];
        fValueS1D_.Resize(len * 2);
    	pstr = str;
        InitWave_S1D(fValueS1D_, fdata, FDATA_SIZE, tmp % FDATA_SIZE, pstr, wfname, SampleIntervalM[*si1], Type_CRECT, date_offset, time_offset);
        len = strlen(str);
        fValueS1D_.Resize(DIM4);
        fValueM1D[*si1] = fValueS1D_;
        fp = fopen(wfname, "r");
        CHECK(fp != NULL);
        if (fp != NULL)
        {
            fp_no = fileno(fp);
            fseek(fp, 0, SEEK_END);
            filesize = ftell (fp);
            rewind(fp);
            CHECK_EQUAL(len, filesize);
        	CHECK(len < TEMP_STR_SIZE);
            memset (buf, 0, TEMP_STR_SIZE);
            fread(buf, sizeof(char), len, fp);
            CorrectDateTimeStamp(buf, str, date_offset, time_offset, 7);
            CHECK_EQUAL(str, buf);
        	fclose(fp);
        }
    }

    //-------- Test read wave file with points
    PointsM_r = -3;
    SampleIntervalM_r = -3.0;
    fResultM1D = -3.0;
    IO.ReadWave(Name_CRECT_F_W, Type_CRECT, fResultM1D, SampleIntervalM_r, PointsM_r);
    CHECK_EQUAL(DIM4, fResultM1D.GetSize());
    CHECK_EQUAL(PointsM, PointsM_r);
    CHECK_CLOSE(SampleIntervalM, SampleIntervalM_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(fValueM1D, fResultM1D, DIM4, ERROR_LIMIT1);

	//------------------------ Test write and read for WAVE_POLAR type ---------
	//-------- Test write wave file without points
    Init_SV_M(SampleIntervalM, s_interval, SI_SIZE);
    Init_SV_M1D(fValueM1D, fdata, FDATA_SIZE);
    IO.WriteWave(Name_POLAR_F_W, Type_POLAR, fValueM1D, SampleIntervalM);
    // Check files for sites
    tmp = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, tmp += DIM4)
    {
        sprintf(str, "_site%i.awav", *si1);
        Wfname = path;
        Wfname += Name_POLAR_F_W;
        Wfname += str;
        wfname = Wfname;
    	pstr = str;
        InitWave_S1D(fValueS1D, fdata, FDATA_SIZE, tmp % FDATA_SIZE, pstr, wfname, SampleIntervalM[*si1], Type_POLAR, date_offset, time_offset);
        len = strlen(str);
        fp = fopen(wfname, "r");
        CHECK(fp != NULL);
        if (fp != NULL)
        {
            fp_no = fileno(fp);
            fseek(fp, 0, SEEK_END);
            filesize = ftell (fp);
            rewind(fp);
            CHECK_EQUAL(len, filesize);
        	CHECK(len < TEMP_STR_SIZE);
            memset (buf, 0, TEMP_STR_SIZE);
            fread(buf, sizeof(char), len, fp);
            CorrectDateTimeStamp(buf, str, date_offset, time_offset, 7);
            CHECK_EQUAL(str, buf);
        	fclose(fp);
        }
    }

    //-------- Test read wave file without points
    SampleIntervalM_r = -3.0;
    fResultM1D = -3.0;
    IO.ReadWave(Name_POLAR_F_W, Type_POLAR, fResultM1D, SampleIntervalM_r);
    CHECK_EQUAL(DIM4, fResultM1D.GetSize());
    CHECK_CLOSE(SampleIntervalM, SampleIntervalM_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(fValueM1D, fResultM1D, DIM4, ERROR_LIMIT1);

    //-------- Test write wave file with points
    Init_SV_M(PointsM, points_, P_SIZE);
    IO.WriteWave(Name_POLAR_F_W, Type_POLAR, fValueM1D, SampleIntervalM, PointsM);
    // Check files for sites
    tmp = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, tmp += DIM4)
    {
        sprintf(str, "_site%i.awav", *si1);
        Wfname = path;
        Wfname += Name_POLAR_F_W;
        Wfname += str;
        wfname = Wfname;
        len = PointsM[*si1];
        fValueS1D_.Resize(len * 2);
    	pstr = str;
        InitWave_S1D(fValueS1D_, fdata, FDATA_SIZE, tmp % FDATA_SIZE, pstr, wfname, SampleIntervalM[*si1], Type_POLAR, date_offset, time_offset);
        len = strlen(str);
        fValueS1D_.Resize(DIM4);
        fValueM1D[*si1] = fValueS1D_;
        fp = fopen(wfname, "r");
        CHECK(fp != NULL);
        if (fp != NULL)
        {
            fp_no = fileno(fp);
            fseek(fp, 0, SEEK_END);
            filesize = ftell (fp);
            rewind(fp);
            CHECK_EQUAL(len, filesize);
        	CHECK(len < TEMP_STR_SIZE);
            memset (buf, 0, TEMP_STR_SIZE);
            fread(buf, sizeof(char), len, fp);
            CorrectDateTimeStamp(buf, str, date_offset, time_offset, 7);
            CHECK_EQUAL(str, buf);
        	fclose(fp);
        }
    }

    //-------- Test read wave file with points
    PointsM_r = -3;
    SampleIntervalM_r = -3.0;
    fResultM1D = -3.0;
    IO.ReadWave(Name_POLAR_F_W, Type_POLAR, fResultM1D, SampleIntervalM_r, PointsM_r);
    CHECK_EQUAL(DIM4, fResultM1D.GetSize());
    CHECK_EQUAL(PointsM, PointsM_r);
    CHECK_CLOSE(SampleIntervalM, SampleIntervalM_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(fValueM1D, fResultM1D, DIM4, ERROR_LIMIT1);

    //----------------------------------------- Test wave write and read for UnsignedM1D --------
	//------------------------ Test write and read for WAVE_RRECT type ---------
	//-------- Test write wave file without points
    Init_SV_M(SampleIntervalM, s_interval, SI_SIZE);
    Init_SV_M1D(uValueM1D, udata, UDATA_SIZE);
    IO.WriteWave(Name_RRECT_U_W, Type_RRECT, uValueM1D, SampleIntervalM);
    // Check files for sites
    tmp = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, tmp += DIM4)
    {
        sprintf(str, "_site%i.awav", *si1);
        Wfname = path;
        Wfname += Name_RRECT_U_W;
        Wfname += str;
        wfname = Wfname;
    	pstr = str;
        InitWave_S1D(uValueS1D, udata, UDATA_SIZE, tmp % UDATA_SIZE, pstr, wfname, SampleIntervalM[*si1], Type_RRECT, date_offset, time_offset);
        len = strlen(str);
        fp = fopen(wfname, "r");
        CHECK(fp != NULL);
        if (fp != NULL)
        {
            fp_no = fileno(fp);
            fseek(fp, 0, SEEK_END);
            filesize = ftell (fp);
            rewind(fp);
            CHECK_EQUAL(len, filesize);
        	CHECK(len < TEMP_STR_SIZE);
            memset (buf, 0, TEMP_STR_SIZE);
            fread(buf, sizeof(char), len, fp);
            CorrectDateTimeStamp(buf, str, date_offset, time_offset, 7);
            CHECK_EQUAL(str, buf);
        	fclose(fp);
        }
    }

    //-------- Test read wave file without points
    SampleIntervalM_r = -3.0;
    uResultM1D = 3;
    IO.ReadWave(Name_RRECT_U_W, Type_RRECT, uResultM1D, SampleIntervalM_r);
    CHECK_EQUAL(DIM4, uResultM1D.GetSize());
    CHECK_CLOSE(SampleIntervalM, SampleIntervalM_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(uValueM1D, uResultM1D, DIM4, ERROR_LIMIT1);

    //-------- Test write wave file with points
    Init_SV_M(PointsM, points, P_SIZE);
    IO.WriteWave(Name_RRECT_U_W, Type_RRECT, uValueM1D, SampleIntervalM, PointsM);
    // Check files for sites
    tmp = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, tmp += DIM4)
    {
        sprintf(str, "_site%i.awav", *si1);
        Wfname = path;
        Wfname += Name_RRECT_U_W;
        Wfname += str;
        wfname = Wfname;
        len = PointsM[*si1];
        uValueS1D_.Resize(len);
    	pstr = str;
        InitWave_S1D(uValueS1D_, udata, UDATA_SIZE, tmp % UDATA_SIZE, pstr, wfname, SampleIntervalM[*si1], Type_RRECT, date_offset, time_offset);
        len = strlen(str);
        uValueS1D_.Resize(DIM4);
        uValueM1D[*si1] = uValueS1D_;
        fp = fopen(wfname, "r");
        CHECK(fp != NULL);
        if (fp != NULL)
        {
            fp_no = fileno(fp);
            fseek(fp, 0, SEEK_END);
            filesize = ftell (fp);
            rewind(fp);
            CHECK_EQUAL(len, filesize);
        	CHECK(len < TEMP_STR_SIZE);
            memset (buf, 0, TEMP_STR_SIZE);
            fread(buf, sizeof(char), len, fp);
            CorrectDateTimeStamp(buf, str, date_offset, time_offset, 7);
            CHECK_EQUAL(str, buf);
        	fclose(fp);
        }
    }

    //-------- Test read wave file with points
    PointsM_r = -3;
    SampleIntervalM_r = -3.0;
    uResultM1D = 3;
    IO.ReadWave(Name_RRECT_U_W, Type_RRECT, uResultM1D, SampleIntervalM_r, PointsM_r);
    CHECK_EQUAL(DIM4, uResultM1D.GetSize());
    CHECK_EQUAL(PointsM, PointsM_r);
    CHECK_CLOSE(SampleIntervalM, SampleIntervalM_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(uValueM1D, uResultM1D, DIM4, ERROR_LIMIT1);

	//------------------------ Test write and read for WAVE_CRECT type ---------
	//-------- Test write wave file without points
    Init_SV_M(SampleIntervalM, s_interval, SI_SIZE);
    Init_SV_M1D(uValueM1D, udata, UDATA_SIZE);
    IO.WriteWave(Name_CRECT_U_W, Type_CRECT, uValueM1D, SampleIntervalM);
    // Check files for sites
    tmp = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, tmp += DIM4)
    {
        sprintf(str, "_site%i.awav", *si1);
        Wfname = path;
        Wfname += Name_CRECT_U_W;
        Wfname += str;
        wfname = Wfname;
    	pstr = str;
        InitWave_S1D(uValueS1D, udata, UDATA_SIZE, tmp % UDATA_SIZE, pstr, wfname, SampleIntervalM[*si1], Type_CRECT, date_offset, time_offset);
        len = strlen(str);
        fp = fopen(wfname, "r");
        CHECK(fp != NULL);
        if (fp != NULL)
        {
            fp_no = fileno(fp);
            fseek(fp, 0, SEEK_END);
            filesize = ftell (fp);
            rewind(fp);
            CHECK_EQUAL(len, filesize);
        	CHECK(len < TEMP_STR_SIZE);
            memset (buf, 0, TEMP_STR_SIZE);
            fread(buf, sizeof(char), len, fp);
            CorrectDateTimeStamp(buf, str, date_offset, time_offset, 7);
            CHECK_EQUAL(str, buf);
        	fclose(fp);
        }
    }

    //-------- Test read wave file without points
    SampleIntervalM_r = -3.0;
    uResultM1D = 3;
    IO.ReadWave(Name_CRECT_U_W, Type_CRECT, uResultM1D, SampleIntervalM_r);
    CHECK_EQUAL(DIM4, uResultM1D.GetSize());
    CHECK_CLOSE(SampleIntervalM, SampleIntervalM_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(uValueM1D, uResultM1D, DIM4, ERROR_LIMIT1);

    //-------- Test write wave file with points
    Init_SV_M(PointsM, points_, P_SIZE);
    IO.WriteWave(Name_CRECT_U_W, Type_CRECT, uValueM1D, SampleIntervalM, PointsM);
    // Check files for sites
    tmp = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, tmp += DIM4)
    {
        sprintf(str, "_site%i.awav", *si1);
        Wfname = path;
        Wfname += Name_CRECT_U_W;
        Wfname += str;
        wfname = Wfname;
        len = PointsM[*si1];
        uValueS1D_.Resize(len * 2);
    	pstr = str;
        InitWave_S1D(uValueS1D_, udata, UDATA_SIZE, tmp % UDATA_SIZE, pstr, wfname, SampleIntervalM[*si1], Type_CRECT, date_offset, time_offset);
        len = strlen(str);
        uValueS1D_.Resize(DIM4);
        uValueM1D[*si1] = uValueS1D_;
        fp = fopen(wfname, "r");
        CHECK(fp != NULL);
        if (fp != NULL)
        {
            fp_no = fileno(fp);
            fseek(fp, 0, SEEK_END);
            filesize = ftell (fp);
            rewind(fp);
            CHECK_EQUAL(len, filesize);
        	CHECK(len < TEMP_STR_SIZE);
            memset (buf, 0, TEMP_STR_SIZE);
            fread(buf, sizeof(char), len, fp);
            CorrectDateTimeStamp(buf, str, date_offset, time_offset, 7);
            CHECK_EQUAL(str, buf);
        	fclose(fp);
        }
    }

    //-------- Test read wave file with points
    PointsM_r = -3;
    SampleIntervalM_r = -3.0;
    uResultM1D = 3;
    IO.ReadWave(Name_CRECT_U_W, Type_CRECT, uResultM1D, SampleIntervalM_r, PointsM_r);
    CHECK_EQUAL(DIM4, uResultM1D.GetSize());
    CHECK_EQUAL(PointsM, PointsM_r);
    CHECK_CLOSE(SampleIntervalM, SampleIntervalM_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(uValueM1D, uResultM1D, DIM4, ERROR_LIMIT1);

	//------------------------ Test write and read for WAVE_POLAR type ---------
	//-------- Test write wave file without points
    Init_SV_M(SampleIntervalM, s_interval, SI_SIZE);
    Init_SV_M1D(uValueM1D, udata, UDATA_SIZE);
    IO.WriteWave(Name_POLAR_U_W, Type_POLAR, uValueM1D, SampleIntervalM);
    // Check files for sites
    tmp = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, tmp += DIM4)
    {
        sprintf(str, "_site%i.awav", *si1);
        Wfname = path;
        Wfname += Name_POLAR_U_W;
        Wfname += str;
        wfname = Wfname;
    	pstr = str;
        InitWave_S1D(uValueS1D, udata, UDATA_SIZE, tmp % UDATA_SIZE, pstr, wfname, SampleIntervalM[*si1], Type_POLAR, date_offset, time_offset);
        len = strlen(str);
        fp = fopen(wfname, "r");
        CHECK(fp != NULL);
        if (fp != NULL)
        {
            fp_no = fileno(fp);
            fseek(fp, 0, SEEK_END);
            filesize = ftell (fp);
            rewind(fp);
            CHECK_EQUAL(len, filesize);
        	CHECK(len < TEMP_STR_SIZE);
            memset (buf, 0, TEMP_STR_SIZE);
            fread(buf, sizeof(char), len, fp);
            CorrectDateTimeStamp(buf, str, date_offset, time_offset, 7);
            CHECK_EQUAL(str, buf);
        	fclose(fp);
        }
    }

    //-------- Test read wave file without points
    SampleIntervalM_r = -3.0;
    uResultM1D = 3;
    IO.ReadWave(Name_POLAR_U_W, Type_POLAR, uResultM1D, SampleIntervalM_r);
    CHECK_EQUAL(DIM4, uResultM1D.GetSize());
    CHECK_CLOSE(SampleIntervalM, SampleIntervalM_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(uValueM1D, uResultM1D, DIM4, ERROR_LIMIT1);

    //-------- Test write wave file with points
    Init_SV_M(PointsM, points_, P_SIZE);
    IO.WriteWave(Name_POLAR_U_W, Type_POLAR, uValueM1D, SampleIntervalM, PointsM);
    // Check files for sites
    tmp = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, tmp += DIM4)
    {
        sprintf(str, "_site%i.awav", *si1);
        Wfname = path;
        Wfname += Name_POLAR_U_W;
        Wfname += str;
        wfname = Wfname;
        len = PointsM[*si1];
        uValueS1D_.Resize(len * 2);
    	pstr = str;
        InitWave_S1D(uValueS1D_, udata, UDATA_SIZE, tmp % UDATA_SIZE, pstr, wfname, SampleIntervalM[*si1], Type_POLAR, date_offset, time_offset);
        len = strlen(str);
        uValueS1D_.Resize(DIM4);
        uValueM1D[*si1] = uValueS1D_;
        fp = fopen(wfname, "r");
        CHECK(fp != NULL);
        if (fp != NULL)
        {
            fp_no = fileno(fp);
            fseek(fp, 0, SEEK_END);
            filesize = ftell (fp);
            rewind(fp);
            CHECK_EQUAL(len, filesize);
        	CHECK(len < TEMP_STR_SIZE);
            memset (buf, 0, TEMP_STR_SIZE);
            fread(buf, sizeof(char), len, fp);
            CorrectDateTimeStamp(buf, str, date_offset, time_offset, 7);
            CHECK_EQUAL(str, buf);
        	fclose(fp);
        }
    }

    //-------- Test read wave file with points
    PointsM_r = -3;
    SampleIntervalM_r = -3.0;
    uResultM1D = 3;
    IO.ReadWave(Name_POLAR_U_W, Type_POLAR, uResultM1D, SampleIntervalM_r, PointsM_r);
    CHECK_EQUAL(DIM4, uResultM1D.GetSize());
    CHECK_EQUAL(PointsM, PointsM_r);
    CHECK_CLOSE(SampleIntervalM, SampleIntervalM_r, ERROR_LIMIT1);
    CHECK_ARRAY_CLOSE(uValueM1D, uResultM1D, DIM4, ERROR_LIMIT1);

    //------------------------------------------------------------------------- Test wave read for exist files -----------------
    //----------------------------------------- Test wave read for FloatS1D ---------------------
	//------------------------ Test read for WAVE_RRECT type -------------------
    IO.ReadWave(Name_RRECT, Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r);
    CHECK_EQUAL(255, fResultS1D.GetSize());
    CHECK_EQUAL(255, PointsS_r);
    CHECK_CLOSE(9.876543e-1, SampleIntervalS_r, ERROR_LIMIT1);
	//------------------------ Test read for WAVE_CRECT type -------------------
    IO.ReadWave(Name_CRECT, Type_CRECT, fResultS1D, SampleIntervalS_r, PointsS_r);
    CHECK_EQUAL(513 * 2, fResultS1D.GetSize());
    CHECK_EQUAL(513, PointsS_r);
    CHECK_CLOSE(9.765625e+3, SampleIntervalS_r, ERROR_LIMIT1);
	//------------------------ Test read for WAVE_POLAR type -------------------
    IO.ReadWave(Name_POLAR, Type_POLAR, fResultS1D, SampleIntervalS_r, PointsS_r);
    CHECK_EQUAL(513 * 2, fResultS1D.GetSize());
    CHECK_EQUAL(513, PointsS_r);
    CHECK_CLOSE(9.765625e+3, SampleIntervalS_r, ERROR_LIMIT1);
    //----------------------------------------- Test wave read for FloatM1D ---------------------
	//------------------------ Test read for WAVE_RRECT type -------------------
    IO.ReadWave(Name_RRECT, Type_RRECT, fResultM1D, SampleIntervalM_r, PointsM_r);
    CHECK_EQUAL(255, fResultM1D.GetSize());
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_CLOSE(9.876543e-1, SampleIntervalM_r[*si1], ERROR_LIMIT1);
    	if (*si1 == 2)
            CHECK_EQUAL(200, PointsM_r[*si1]);
    	else
            CHECK_EQUAL(255, PointsM_r[*si1]);
    }
	//------------------------ Test read for WAVE_CRECT type -------------------
    IO.ReadWave(Name_CRECT, Type_CRECT, fResultM1D, SampleIntervalM_r, PointsM_r);
    CHECK_EQUAL(513 * 2, fResultM1D.GetSize());
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_CLOSE(9.765625e+3, SampleIntervalM_r[*si1], ERROR_LIMIT1);
    	if (*si1 == 2)
            CHECK_EQUAL(100, PointsM_r[*si1]);
    	else
            CHECK_EQUAL(513, PointsM_r[*si1]);
    }
	//------------------------ Test read for WAVE_POLAR type -------------------
    IO.ReadWave(Name_POLAR, Type_POLAR, fResultM1D, SampleIntervalM_r, PointsM_r);
    CHECK_EQUAL(513 * 2, fResultM1D.GetSize());
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_CLOSE(9.765625e+3, SampleIntervalM_r[*si1], ERROR_LIMIT1);
        CHECK_EQUAL(513, PointsM_r[*si1]);
    }

    //------------------------------------------------------------------------- Test wave write and read errors ----------------
    char symbol;

	//------------------------ Test errors for WAVE_RRECT type -----------------
    Wfname = path;
    Wfname += "Test_file";
    Wfname += ".awav";
    wfname = Wfname;
	SampleIntervalS = 0.712345678901234567;
	pstr = str;
    InitWave_S1D(fValueS1D, fdata, FDATA_SIZE, 0, pstr, wfname, SampleIntervalS, Type_RRECT, date_offset, time_offset);
    len = strlen(str);
    PointsS = DIM4 + 1;
    remove(wfname);
    IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: File not found!
    IO.WriteWave("Test_file", Type_RRECT, fValueS1D, SampleIntervalS, PointsS); // generate error: AWAV_DATASIZE_MISMATCH
    IO.WriteWave("Test_file", Type_RRECT, fValueS1D, SampleIntervalS);
    fp = fopen(wfname, "r+");
    CHECK(fp != NULL);
    if (fp != NULL)
    {
        fp_no = fileno(fp);
        fseek(fp, 0, SEEK_END);
        filesize = ftell (fp);
        rewind(fp);
        CHECK_EQUAL(len, filesize);
        CHECK(len < TEMP_STR_SIZE);
        fputs("  ", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_VERSION
        fseek(fp, 0, SEEK_SET);
        fputs("/*", fp);
    	pstr = str;
    	pstr = strstr(pstr, "awav");
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_AWAV
        fseek(fp, tmp, SEEK_SET);
        fputc('a', fp);
        pstr += 9;
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputs("/ ", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_VERSION_NUMBER
        fseek(fp, tmp, SEEK_SET);
        fputc('0', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SEMICOLUMN
        fseek(fp, tmp + 1, SEEK_SET);
        fputc(';', fp);

        pstr = strstr(pstr, "date");
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_DATE
        fseek(fp, tmp, SEEK_SET);
        fputc('d', fp);
        pstr += 11;
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputs("*****", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_DATE_FORMAT
        fseek(fp, tmp, SEEK_SET);
        fputs("2013", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SEMICOLUMN
        fseek(fp, tmp + 4, SEEK_SET);
        fputc(';', fp);

        pstr = strstr(pstr, "time");
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_TIME
        fseek(fp, tmp, SEEK_SET);
        fputc('t', fp);
        pstr += 10;
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('1', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_TIME_FORMAT
        fseek(fp, tmp, SEEK_SET);
        fputc(' ', fp);
        fseek(fp, tmp + 3, SEEK_SET);
        fputc('/', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SEMICOLUMN
        fseek(fp, tmp + 3, SEEK_SET);
        fputc(';', fp);

        pstr = strstr(pstr, "name");
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_NAME
        fseek(fp, tmp, SEEK_SET);
        fputc('n', fp);
        fseek(fp, tmp + 5, SEEK_SET);
        fputc(' ', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_EQUAL_SIGN
        fseek(fp, tmp + 5, SEEK_SET);
        fputs("=  ", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_QUATE
        fseek(fp, tmp + 7, SEEK_SET);
        fputc('"', fp);
        pstr += 8;
        pstr = strchr(pstr, '"');
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_QUATE
        fseek(fp, tmp, SEEK_SET);
        fputs("\" ", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SEMICOLUMN
        fseek(fp, tmp + 1, SEEK_SET);
        fputc(';', fp);

        pstr = strstr(pstr, "type");
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_TYPE
        fseek(fp, tmp, SEEK_SET);
        fputc('t', fp);
        fseek(fp, tmp + 5, SEEK_SET);
        fputc('/', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_EQUAL_SIGN
        fseek(fp, tmp + 5, SEEK_SET);
        fputs("= c", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_WAVETYPE_MISMATCH
        fseek(fp, tmp + 7, SEEK_SET);
        fputc('r', fp);
        fseek(fp, tmp + 12, SEEK_SET);
        fputc('/', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SEMICOLUMN
        fseek(fp, tmp + 12, SEEK_SET);
        fputc(';', fp);

        pstr = strstr(pstr, "size");
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SIZE
        fseek(fp, tmp, SEEK_SET);
        fputc('s', fp);
        fseek(fp, tmp + 5, SEEK_SET);
        fputc('/', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_EQUAL_SIGN
        fseek(fp, tmp + 5, SEEK_SET);
        fputs("= /", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SIZE_VALUE
        fseek(fp, tmp + 7, SEEK_SET);
        symbol = *(pstr + 7);
        fputc(symbol, fp);
        pstr = strchr(pstr, ';');
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('/', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SEMICOLUMN
        fseek(fp, tmp, SEEK_SET);
        fputc(';', fp);

        pstr = strstr(pstr, "sample_interval");
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SAMPLE_INTERVAL
        fseek(fp, tmp, SEEK_SET);
        fputc('s', fp);
        fseek(fp, tmp + 16, SEEK_SET);
        fputc('/', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_EQUAL_SIGN
        fseek(fp, tmp + 16, SEEK_SET);
        fputs("= /", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SAMPLE_RATE_VALUE
        fseek(fp, tmp + 18, SEEK_SET);
        symbol = *(pstr + 18);
        fputc(symbol, fp);
        pstr = strchr(pstr, ';');
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('/', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SEMICOLUMN
        fseek(fp, tmp, SEEK_SET);
        fputc(';', fp);

        pstr = strstr(pstr, "offset");
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_OFFSET
        fseek(fp, tmp, SEEK_SET);
        fputc('o', fp);
        fseek(fp, tmp + 7, SEEK_SET);
        fputc('/', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_EQUAL_SIGN
        fseek(fp, tmp + 7, SEEK_SET);
        fputs("= /", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_OFFSET_VALUE
        fseek(fp, tmp + 9, SEEK_SET);
        symbol = *(pstr + 9);
        fputc(symbol, fp);
        pstr = strchr(pstr, ';');
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('/', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SEMICOLUMN
        fseek(fp, tmp, SEEK_SET);
        fputc(';', fp);

        pstr = strstr(pstr, "x_units");
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_PATTERN
        fseek(fp, tmp, SEEK_SET);
        fputc('x', fp);
        fseek(fp, tmp + 8, SEEK_SET);
        fputc(' ', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_EQUAL_SIGN
        fseek(fp, tmp + 8, SEEK_SET);
        fputs("=  ", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_QUATE
        fseek(fp, tmp + 10, SEEK_SET);
        fputc('"', fp);
        pstr += 11;
        pstr = strchr(pstr, '"');
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_QUATE
        fseek(fp, tmp, SEEK_SET);
        fputs("\" ", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SEMICOLUMN
        fseek(fp, tmp + 1, SEEK_SET);
        fputc(';', fp);

        pstr = strstr(pstr, "y_units");
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_PATTERN
        fseek(fp, tmp, SEEK_SET);
        fputc('y', fp);
        fseek(fp, tmp + 8, SEEK_SET);
        fputc(' ', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_EQUAL_SIGN
        fseek(fp, tmp + 8, SEEK_SET);
        fputs("=  ", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_QUATE
        fseek(fp, tmp + 10, SEEK_SET);
        fputc('"', fp);
        pstr += 11;
        pstr = strchr(pstr, '"');
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_QUATE
        fseek(fp, tmp, SEEK_SET);
        fputs("\" ", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SEMICOLUMN
        fseek(fp, tmp + 1, SEEK_SET);
        fputc(';', fp);

        pstr = strstr(pstr, "pattern");
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_PATTERN
        fseek(fp, tmp, SEEK_SET);
        fputc('p', fp);

        pstr = strchr(pstr, '!');
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_EXCL
        fseek(fp, tmp, SEEK_SET);
        fputs("!b", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_VALUE
        fseek(fp, tmp + 1, SEEK_SET);
        fputc('V', fp);
        pstr = strchr(pstr, '\n');
        pstr += 1;

        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_INVALID_DATA
        fseek(fp, tmp, SEEK_SET);
        symbol = *(pstr);
        fputc(symbol, fp);
        pstr = strchr(pstr, ';');
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('/', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SEMICOLUMN
        fseek(fp, tmp, SEEK_SET);
        fputs("; /", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_EXCL
        fseek(fp, tmp + 1, SEEK_SET);
        fputs("\t!/", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_ROW_NUMBER
        fseek(fp, tmp + 3, SEEK_SET);
        symbol = *(pstr + 3);
        fputc(symbol, fp);

        pstr = strstr(pstr, "pattern_end");
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_PATTERN_END
        fseek(fp, tmp, SEEK_SET);
        fputc('p', fp);
        fseek(fp, tmp + 11, SEEK_SET);
        fputc('/', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_RRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SEMICOLUMN
        fclose(fp);
    }

    //------------------------ Test errors for WAVE_CRECT type -----------------
	pstr = str;
    InitWave_S1D(fValueS1D, fdata, FDATA_SIZE, 0, pstr, wfname, SampleIntervalS, Type_CRECT, date_offset, time_offset);
    len = strlen(str);
    IO.WriteWave("Test_file", Type_CRECT, fValueS1D, SampleIntervalS);
    fp = fopen(wfname, "r+");
    CHECK(fp != NULL);
    if (fp != NULL)
    {
        fp_no = fileno(fp);
        fseek(fp, 0, SEEK_END);
        filesize = ftell (fp);
        rewind(fp);
        CHECK_EQUAL(len, filesize);
        CHECK(len < TEMP_STR_SIZE);

    	pstr = str;
        pstr = strstr(pstr, "crect");
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_CRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_WAVETYPE_MISMATCH
        fseek(fp, tmp, SEEK_SET);
        fputc('c', fp);

        pstr = strchr(pstr, '!');
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_CRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_EXCL
        fseek(fp, tmp, SEEK_SET);
        fputs("!b", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_CRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_REAL
        fseek(fp, tmp + 1, SEEK_SET);
        fputc('R', fp);
        pstr = strstr(pstr, "Imaginary");
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_CRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_IMAGINARY
        fseek(fp, tmp, SEEK_SET);
        fputc('I', fp);
        pstr = strchr(pstr, '\n');
        pstr += 1;

        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_CRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_INVALID_DATA
        fseek(fp, tmp, SEEK_SET);
        symbol = *(pstr);
        fputc(symbol, fp);
        pstr = strchr(pstr, ',');
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('/', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_CRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_COMMA
        fseek(fp, tmp, SEEK_SET);
        fputs(", /", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_CRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_INVALID_DATA
        fseek(fp, tmp + 2, SEEK_SET);
        symbol = *(pstr + 2);
        fputc(symbol, fp);
        pstr = strchr(pstr, ';');
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('/', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_CRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SEMICOLUMN
        fseek(fp, tmp, SEEK_SET);
        fputs("; /", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_CRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_EXCL
        fseek(fp, tmp + 1, SEEK_SET);
        fputs("\t!/", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_CRECT, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_ROW_NUMBER
        fclose(fp);
    }

    //------------------------ Test errors for WAVE_POLAR type -----------------
	pstr = str;
    InitWave_S1D(fValueS1D, fdata, FDATA_SIZE, 0, pstr, wfname, SampleIntervalS, Type_POLAR, date_offset, time_offset);
    len = strlen(str);
    IO.WriteWave("Test_file", Type_POLAR, fValueS1D, SampleIntervalS);
    fp = fopen(wfname, "r+");
    CHECK(fp != NULL);
    if (fp != NULL)
    {
        fp_no = fileno(fp);
        fseek(fp, 0, SEEK_END);
        filesize = ftell (fp);
        rewind(fp);
        CHECK_EQUAL(len, filesize);
        CHECK(len < TEMP_STR_SIZE);

    	pstr = str;
        pstr = strstr(pstr, "polar");
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_POLAR, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_WAVETYPE_MISMATCH
        fseek(fp, tmp, SEEK_SET);
        fputc('p', fp);

        pstr = strstr(pstr, "ph_units");
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_POLAR, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_PATTERN
        fseek(fp, tmp, SEEK_SET);
        fputc('p', fp);
        fseek(fp, tmp + 9, SEEK_SET);
        fputc(' ', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_POLAR, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_EQUAL_SIGN
        fseek(fp, tmp + 9, SEEK_SET);
        fputs("=  ", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_POLAR, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_QUATE
        fseek(fp, tmp + 11, SEEK_SET);
        fputc('"', fp);
        pstr += 12;
        pstr = strchr(pstr, '"');
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_POLAR, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_QUATE
        fseek(fp, tmp, SEEK_SET);
        fputs("\" ", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_POLAR, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SEMICOLUMN
        fseek(fp, tmp + 1, SEEK_SET);
        fputc(';', fp);

        pstr = strchr(pstr, '!');
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_POLAR, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_EXCL
        fseek(fp, tmp, SEEK_SET);
        fputs("!b", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_POLAR, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_MAGNITUDE
        fseek(fp, tmp + 1, SEEK_SET);
        fputc('M', fp);
        pstr = strstr(pstr, "Phase");
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_POLAR, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_PHASE
        fseek(fp, tmp, SEEK_SET);
        fputc('P', fp);
        pstr = strchr(pstr, '\n');
        pstr += 1;

        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('b', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_POLAR, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_INVALID_DATA
        fseek(fp, tmp, SEEK_SET);
        symbol = *(pstr);
        fputc(symbol, fp);
        pstr = strchr(pstr, ',');
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('/', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_POLAR, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_COMMA
        fseek(fp, tmp, SEEK_SET);
        fputs(", /", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_POLAR, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_INVALID_DATA
        fseek(fp, tmp + 2, SEEK_SET);
        symbol = *(pstr + 2);
        fputc(symbol, fp);
        pstr = strchr(pstr, ';');
        tmp = pstr - str;
        fseek(fp, tmp, SEEK_SET);
        fputc('/', fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_POLAR, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_SEMICOLUMN
        fseek(fp, tmp, SEEK_SET);
        fputs("; /", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_POLAR, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_EXCL
        fseek(fp, tmp + 1, SEEK_SET);
        fputs("\t!/", fp);
        fflush(fp);
        IO.ReadWave("Test_file", Type_POLAR, fResultS1D, SampleIntervalS_r, PointsS_r); // generate error: AWAV_ROW_NUMBER
        fclose(fp);
    }
    remove(wfname);
}


//#############################################################
//########  Test read with conversion for exist files  ########
//#############################################################

const char * doublefile =    "/vobs/bifs/io/unit_test/conversreadtestbins/double-ex.bin";
const char * int16_32file =  "/vobs/bifs/io/unit_test/conversreadtestbins/int16_32-ex.bin";
const char * intfile =       "/vobs/bifs/io/unit_test/conversreadtestbins/int32-ex.bin";
const char * uint16_32file = "/vobs/bifs/io/unit_test/conversreadtestbins/unint16_32-ex.bin";

const char * befloatfile =   "/vobs/bifs/io/unit_test/conversreadtestbins/befloat-ex.bin";
const char * bedoublefile =  "/vobs/bifs/io/unit_test/conversreadtestbins/bedouble-ex.bin";
const char * beint16file =   "/vobs/bifs/io/unit_test/conversreadtestbins/beint16-ex.bin";
const char * beintfile =     "/vobs/bifs/io/unit_test/conversreadtestbins/beint32-ex.bin";

//----------------------------------------------------------------------------- Test Read with conversion for Float ------------
TEST(Read_Float_Big_Endian)
{
    IntS   stat,stat1, stat2;

    IntS filedb,befilefl,befiledb;
    // opening files
    filedb = IO.Open(doublefile, "r");
    befilefl = IO.Open(befloatfile, "r");
    befiledb = IO.Open(bedoublefile, "r");

    // Checking reading single float variable
    // set to variable with index 1
    FloatS Idata_S,Idata1_S,Idata2_S;
    FloatS1D Idata_1D(4096),Idata1_1D(4096),Idata2_1D(4096);
    FloatS2D Idata_2D(2,2048),Idata1_2D(2,2048),Idata2_2D(2,2048);


    IO.SetPosition(filedb,8);
    IO.SetPosition(befilefl,4);
    IO.SetPosition(befiledb,8);

    stat =  IO.Read(filedb, Idata_S,NO_CONVERT);
    stat1 =  IO.Read(befilefl, Idata1_S,BIG_ENDIAN_FLOAT);
    stat2 =  IO.Read(befiledb, Idata2_S,BIG_ENDIAN_DOUBLE);
    CHECK_CLOSE(Idata_S, Idata1_S, 1e-6);
    CHECK_CLOSE(Idata_S, Idata2_S, 1e-12);

    // Checking reading 1D array
    IO.SetPosition(filedb,0);
    IO.SetPosition(befilefl,0);
    IO.SetPosition(befiledb,0);

    stat =  IO.Read(filedb, Idata_1D,NO_CONVERT);
    stat1 =  IO.Read(befilefl, Idata1_1D,BIG_ENDIAN_FLOAT);
    stat2 =  IO.Read(befiledb, Idata2_1D,BIG_ENDIAN_DOUBLE);

    CHECK_ARRAY_CLOSE(Idata_1D, Idata1_1D, 4096, 1e-6);
    CHECK_ARRAY_CLOSE(Idata_1D, Idata2_1D, 4096, 1e-12);

    // Checking reading 2D array
    IO.SetPosition(filedb,0);
    IO.SetPosition(befilefl,0);
    IO.SetPosition(befiledb,0);

    stat =  IO.Read(filedb, Idata_2D,NO_CONVERT);
    stat1 =  IO.Read(befilefl, Idata1_2D,BIG_ENDIAN_FLOAT);
    stat2 =  IO.Read(befiledb, Idata2_2D,BIG_ENDIAN_DOUBLE);
    CHECK_ARRAY2D_CLOSE(Idata_2D, Idata1_2D, 2,2048, 1e-6);
    CHECK_ARRAY2D_CLOSE(Idata_2D, Idata2_2D, 2,2048, 1e-12);

    // Checking multi site versions
    int sites = ActiveSites.GetNumSites();
    FloatM Idata_M,Idata1_M,Idata2_M;
    FloatM1D Idata_1DM(4096/sites),Idata1_1DM(4096/sites),Idata2_1DM(4096/sites);
    FloatM2D Idata_2DM(2,2048/sites),Idata1_2DM(2,2048/sites),Idata2_2DM(2,2048/sites);

    // Checking reading multi float variable
    // set to variable with index 1
    IO.SetPosition(filedb,8*sites);
    IO.SetPosition(befilefl,4*sites);
    IO.SetPosition(befiledb,8*sites);

    stat =  IO.Read(filedb, Idata_M,NO_CONVERT);
    stat1 =  IO.Read(befilefl, Idata1_M,BIG_ENDIAN_FLOAT);
    stat2 =  IO.Read(befiledb, Idata2_M,BIG_ENDIAN_DOUBLE);
    CHECK_CLOSE(Idata_M, Idata1_M, 1e-6);
    CHECK_CLOSE(Idata_M, Idata2_M, 1e-12);


    // Checking reading 1D array
    IO.SetPosition(filedb,0);
    IO.SetPosition(befilefl,0);
    IO.SetPosition(befiledb,0);

    stat =  IO.Read(filedb, Idata_1DM,NO_CONVERT);
    stat1 =  IO.Read(befilefl, Idata1_1DM,BIG_ENDIAN_FLOAT);
    stat2 =  IO.Read(befiledb, Idata2_1DM,BIG_ENDIAN_DOUBLE);

    CHECK_ARRAY_CLOSE(Idata_1DM, Idata1_1DM, 4096/sites, 1e-6);
    CHECK_ARRAY_CLOSE(Idata_1DM, Idata2_1DM, 4096/sites, 1e-12);

    // Checking reading 2D array
    IO.SetPosition(filedb,0);
    IO.SetPosition(befilefl,0);
    IO.SetPosition(befiledb,0);

    stat =  IO.Read(filedb, Idata_2DM,NO_CONVERT);
    stat1 =  IO.Read(befilefl, Idata1_2DM,BIG_ENDIAN_FLOAT);
    stat2 =  IO.Read(befiledb, Idata2_2DM,BIG_ENDIAN_DOUBLE);
    CHECK_ARRAY2D_CLOSE(Idata_2DM, Idata1_2DM, 2,2048/sites, 1e-6);
    CHECK_ARRAY2D_CLOSE(Idata_2DM, Idata2_2DM, 2,2048/sites, 1e-12);

    // Checking error conditions for single site versions

    // Reading more bytes than file size
    IO.SetPosition(filedb,4095*8);
    FloatS1D Idata_Test(1);
    // reading last double;
    stat =  IO.Read(filedb, Idata_Test,NO_CONVERT);
    CHECK_EQUAL(stat,8);
    // reading byte after file size;
    stat =  IO.Read(filedb, Idata_Test,NO_CONVERT);
    CHECK_EQUAL(stat,-1);

    IO.SetPosition(befilefl,4095*4);
    // reading last float;
    stat =  IO.Read(befilefl, Idata_Test,BIG_ENDIAN_FLOAT);
    CHECK_EQUAL(stat,4);
    // reading after file size;
    stat =  IO.Read(befilefl, Idata_Test,BIG_ENDIAN_FLOAT);
    CHECK_EQUAL(stat,-1);

    // Cheking error conditions for multi site versions 1D array
    FloatM1D Idata_TestM(1);
    IO.SetPosition(filedb,(4096*8 - 8*sites));
    // reading last double;
    stat =  IO.Read(filedb, Idata_TestM,NO_CONVERT);
    CHECK_EQUAL(stat,8*sites);
    // reading after file size;
    stat =  IO.Read(filedb, Idata_TestM,NO_CONVERT);
    CHECK_EQUAL(stat,-1);

    // Cheking error conditions for multi site versions 2D array
    FloatM2D Idata_TestM2D(2,1);
    IO.SetPosition(filedb,(4096*8 - 2*8*sites));
    // reading last double;
    stat =  IO.Read(filedb, Idata_TestM2D,NO_CONVERT);
    CHECK_EQUAL(stat,2*8*sites);
    // reading after file size;
    stat =  IO.Read(filedb, Idata_TestM2D,NO_CONVERT);
    CHECK_EQUAL(stat,-1);

    // closing files
    IO.Close(filedb);
    IO.Close(befilefl);
    IO.Close(befiledb);
}

//----------------------------------------------------------------------------- Test Read with conversion for Int --------------
TEST(Read_Int_Big_Endian)
{
    IntS   stat,stat1,stat2,stat3;

    IntS fileint,fileint16_32,befileint16,befileint;
    // opening files
    fileint =   IO.Open(intfile, "r");
    befileint = IO.Open(beintfile, "r");
    fileint16_32 = IO.Open(int16_32file, "r");
    befileint16 = IO.Open(beint16file, "r");

    // Checking reading single float variable
    // set to variable with index 1
    IntS Idata_S,Idata1_S,Idata2_S,Idata3_S;
    IntS1D Idata_1D(4096),Idata1_1D(4096),Idata2_1D(4096),Idata3_1D(4096);
    IntS2D Idata_2D(2,2048),Idata1_2D(2,2048),Idata2_2D(2,2048),Idata3_2D(2,2048);

    IO.SetPosition(fileint,4);
    IO.SetPosition(befileint,4);
    IO.SetPosition(fileint16_32,4);
    IO.SetPosition(befileint16,2);

    stat =  IO.Read(fileint, Idata_S,NO_CONVERT);
    stat1 =  IO.Read(befileint, Idata1_S,BIG_ENDIAN_INT32);
    CHECK_EQUAL(Idata_S, Idata1_S);
    stat2 =  IO.Read(fileint16_32, Idata2_S,NO_CONVERT);
    stat3 =  IO.Read(befileint16, Idata3_S,BIG_ENDIAN_INT16);
    CHECK_EQUAL(Idata2_S, Idata3_S);

    // Checking reading 1D array
    IO.SetPosition(fileint,0);
    IO.SetPosition(befileint,0);
    IO.SetPosition(fileint16_32,0);
    IO.SetPosition(befileint16,0);

    stat =  IO.Read(fileint, Idata_1D,NO_CONVERT);
    stat1 =  IO.Read(befileint, Idata1_1D,BIG_ENDIAN_INT32);
    CHECK_ARRAY_EQUAL(Idata_1D, Idata1_1D,4096);
    stat2 =  IO.Read(fileint16_32, Idata2_1D,NO_CONVERT);
    stat3 =  IO.Read(befileint16, Idata3_1D,BIG_ENDIAN_INT16);
    CHECK_ARRAY_EQUAL(Idata2_1D, Idata3_1D,4096);

    // Checking reading 2D array
    IO.SetPosition(fileint,0);
    IO.SetPosition(befileint,0);
    IO.SetPosition(fileint16_32,0);
    IO.SetPosition(befileint16,0);

    stat =  IO.Read(fileint, Idata_2D,NO_CONVERT);
    stat1 =  IO.Read(befileint, Idata1_2D,BIG_ENDIAN_INT32);
    CHECK_ARRAY_EQUAL(Idata_2D, Idata1_2D, 4096);
    stat2 =  IO.Read(fileint16_32, Idata2_2D,NO_CONVERT);
    stat3 =  IO.Read(befileint16, Idata3_2D,BIG_ENDIAN_INT16);
    CHECK_ARRAY_EQUAL(Idata2_2D, Idata3_2D, 4096);

    // Checking multi site versions
    int sites = ActiveSites.GetNumSites();
    IntM Idata_M,Idata1_M,Idata2_M,Idata3_M;
    IntM1D Idata_1DM(4096/sites),Idata1_1DM(4096/sites),Idata2_1DM(4096/sites),Idata3_1DM(4096/sites);
    IntM2D Idata_2DM(2,2048/sites),Idata1_2DM(2,2048/sites),Idata2_2DM(2,2048/sites),Idata3_2DM(2,2048/sites);

    // Checking reading multi float variable
    // set to variable with index 1
    IO.SetPosition(fileint,4*sites);
    IO.SetPosition(befileint,4*sites);
    IO.SetPosition(fileint16_32,4*sites);
    IO.SetPosition(befileint16,2*sites);

    stat =  IO.Read(fileint, Idata_M,NO_CONVERT);
    stat1 =  IO.Read(befileint, Idata1_M,BIG_ENDIAN_INT32);
    CHECK_EQUAL(Idata_M, Idata1_M);
    stat2 =  IO.Read(fileint16_32, Idata2_M,NO_CONVERT);
    stat3 =  IO.Read(befileint16, Idata3_M,BIG_ENDIAN_INT16);
    CHECK_EQUAL(Idata2_M, Idata3_M);

    // Checking reading 1D array
    IO.SetPosition(fileint,0);
    IO.SetPosition(befileint,0);
    IO.SetPosition(fileint16_32,0);
    IO.SetPosition(befileint16,0);

    stat =  IO.Read(fileint, Idata_1DM,NO_CONVERT);
    stat1 =  IO.Read(befileint, Idata1_1DM,BIG_ENDIAN_INT32);
    CHECK_ARRAY_EQUAL(Idata_1DM, Idata1_1DM,4096/sites);
    stat2 =  IO.Read(fileint16_32, Idata2_1DM,NO_CONVERT);
    stat3 =  IO.Read(befileint16, Idata3_1DM,BIG_ENDIAN_INT16);
    CHECK_ARRAY_EQUAL(Idata2_1DM, Idata3_1DM,4096/sites);

    // Checking reading 2D array
    IO.SetPosition(fileint,0);
    IO.SetPosition(befileint,0);
    IO.SetPosition(fileint16_32,0);
    IO.SetPosition(befileint16,0);

    int asize = Idata_2DM.GetSize(1);
    int asize2 = Idata_2DM.GetSize(2);
    stat =  IO.Read(fileint, Idata_2DM,NO_CONVERT);
    stat1 =  IO.Read(befileint, Idata1_2DM,BIG_ENDIAN_INT32);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int i = 0; i < asize2; i++)
            for (int j = 0; j < asize; j++)
            	CHECK_EQUAL(Idata_2DM[*si1][i][j], Idata1_2DM[*si1][i][j]);
    stat2 =  IO.Read(fileint16_32, Idata2_2DM,NO_CONVERT);
    stat3 =  IO.Read(befileint16, Idata3_2DM,BIG_ENDIAN_INT16);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int i = 0; i < asize2; i++)
            for (int j = 0; j < asize; j++)
            	CHECK_EQUAL(Idata2_2DM[*si1][i][j], Idata3_2DM[*si1][i][j]);

    // Checking error conditions for single site versions

    // Reading more bytes than file size
    IO.SetPosition(fileint,4095*4);
    IntS1D Idata_Test(1);
    // reading last int;
    stat =  IO.Read(fileint, Idata_Test,NO_CONVERT);
    CHECK_EQUAL(stat,4);
    // reading byte after file size;
    stat =  IO.Read(fileint, Idata_Test,NO_CONVERT);
    CHECK_EQUAL(stat,-1);

    IO.SetPosition(befileint,4095*4);
    // reading last int;
    stat =  IO.Read(befileint, Idata_Test,BIG_ENDIAN_INT32);
    CHECK_EQUAL(stat,4);
    // reading byte after file size;
    stat =  IO.Read(befileint, Idata_Test,BIG_ENDIAN_INT32);
    CHECK_EQUAL(stat,-1);

    IO.SetPosition(befileint16,4095*2);
    // reading last short;
    stat =  IO.Read(befileint16, Idata_Test,BIG_ENDIAN_INT16);
    CHECK_EQUAL(stat,2);
    // reading after file size;
    stat =  IO.Read(befileint16, Idata_Test,BIG_ENDIAN_INT16);
    CHECK_EQUAL(stat,-1);

    // Cheking error conditions for multi site versions 1D array
    IntM1D Idata_TestM(1);
    IO.SetPosition(fileint,(4096*4 - 4*sites));
    // reading last double;
    stat =  IO.Read(fileint, Idata_TestM,NO_CONVERT);
    CHECK_EQUAL(stat,4*sites);
    // reading after file size;
    stat =  IO.Read(fileint, Idata_TestM,NO_CONVERT);
    CHECK_EQUAL(stat,-1);

    // Cheking error conditions for multi site versions 2D array
    IntM2D Idata_TestM2D(2,1);
    IO.SetPosition(fileint,(4096*4 - 2*4*sites));
    // reading last double;
    stat =  IO.Read(fileint, Idata_TestM2D,NO_CONVERT);
    CHECK_EQUAL(stat,2*4*sites);
    // reading after file size;
    stat =  IO.Read(fileint, Idata_TestM2D,NO_CONVERT);
    CHECK_EQUAL(stat,-1);

    // closing files
    IO.Close(fileint);
    IO.Close(befileint);
    IO.Close(fileint16_32);
    IO.Close(befileint16);
}

//----------------------------------------------------------------------------- Test Read with conversion for Unsigned ---------
TEST(Read_UnsignedInt_Big_Endian)
{
    IntS   stat,stat1,stat2,stat3;

    IntS fileint,fileuint16_32,befileint16,befileint;
    // opening files
    fileint =   IO.Open(intfile, "r");  // this file used for int and unsigned int type variables
    befileint = IO.Open(beintfile, "r");// this file used for int and unsigned int type variables
    fileuint16_32 = IO.Open(uint16_32file, "r");
    befileint16 = IO.Open(beint16file, "r"); // this file used for both short and unsigned short type variables

    // Checking reading single float variable
    // set to variable with index 1
    UnsignedS Idata_S,Idata1_S,Idata2_S,Idata3_S;
    UnsignedS1D Idata_1D(4096),Idata1_1D(4096),Idata2_1D(4096),Idata3_1D(4096);
    UnsignedS2D Idata_2D(2,2048),Idata1_2D(2,2048),Idata2_2D(2,2048),Idata3_2D(2,2048);


    IO.SetPosition(fileint,4);
    IO.SetPosition(befileint,4);
    IO.SetPosition(fileuint16_32,4);
    IO.SetPosition(befileint16,2);

    stat =  IO.Read(fileint, Idata_S,NO_CONVERT);
    stat1 =  IO.Read(befileint, Idata1_S,BIG_ENDIAN_UNS32);
    CHECK_EQUAL(Idata_S, Idata1_S);
    stat2 =  IO.Read(fileuint16_32, Idata2_S,NO_CONVERT);
    stat3 =  IO.Read(befileint16, Idata3_S,BIG_ENDIAN_UNS16);
    CHECK_EQUAL(Idata2_S, Idata3_S);

    // Checking reading 1D array
    IO.SetPosition(fileint,0);
    IO.SetPosition(befileint,0);
    IO.SetPosition(fileuint16_32,0);
    IO.SetPosition(befileint16,0);

    stat =  IO.Read(fileint, Idata_1D,NO_CONVERT);
    stat1 =  IO.Read(befileint, Idata1_1D,BIG_ENDIAN_UNS32);
    CHECK_ARRAY_EQUAL(Idata_1D, Idata1_1D,4096);
    stat2 =  IO.Read(fileuint16_32, Idata2_1D,NO_CONVERT);
    stat3 =  IO.Read(befileint16, Idata3_1D,BIG_ENDIAN_UNS16);
    CHECK_ARRAY_EQUAL(Idata2_1D, Idata3_1D,4096);

    // Checking reading 2D array
    IO.SetPosition(fileint,0);
    IO.SetPosition(befileint,0);
    IO.SetPosition(fileuint16_32,0);
    IO.SetPosition(befileint16,0);

    stat =  IO.Read(fileint, Idata_2D,NO_CONVERT);
    stat1 =  IO.Read(befileint, Idata1_2D,BIG_ENDIAN_UNS32);
    CHECK_ARRAY_EQUAL(Idata_2D, Idata1_2D, 4096);
    stat2 =  IO.Read(fileuint16_32, Idata2_2D,NO_CONVERT);
    stat3 =  IO.Read(befileint16, Idata3_2D,BIG_ENDIAN_UNS16);
    CHECK_ARRAY_EQUAL(Idata2_2D, Idata3_2D, 4096);

    // Checking multi site versions

    int sites = ActiveSites.GetNumSites();
    UnsignedM Idata_M,Idata1_M,Idata2_M,Idata3_M;
    UnsignedM1D Idata_1DM(4096/sites),Idata1_1DM(4096/sites),Idata2_1DM(4096/sites),Idata3_1DM(4096/sites);
    UnsignedM2D Idata_2DM(2,2048/sites),Idata1_2DM(2,2048/sites),Idata2_2DM(2,2048/sites),Idata3_2DM(2,2048/sites);

    // Checking reading multi float variable
    // set to variable with index 1

    IO.SetPosition(fileint,4*sites);
    IO.SetPosition(befileint,4*sites);
    IO.SetPosition(fileuint16_32,4*sites);
    IO.SetPosition(befileint16,2*sites);

    stat =  IO.Read(fileint, Idata_M,NO_CONVERT);
    stat1 =  IO.Read(befileint, Idata1_M,BIG_ENDIAN_UNS32);
    CHECK_EQUAL(Idata_M, Idata1_M);
    stat2 =  IO.Read(fileuint16_32, Idata2_M,NO_CONVERT);
    stat3 =  IO.Read(befileint16, Idata3_M,BIG_ENDIAN_UNS16);
    CHECK_EQUAL(Idata2_M, Idata3_M);

    // Checking reading 1D array
    IO.SetPosition(fileint,0);
    IO.SetPosition(befileint,0);
    IO.SetPosition(fileuint16_32,0);
    IO.SetPosition(befileint16,0);

    stat =  IO.Read(fileint, Idata_1DM,NO_CONVERT);
    stat1 =  IO.Read(befileint, Idata1_1DM,BIG_ENDIAN_UNS32);
    CHECK_ARRAY_EQUAL(Idata_1DM, Idata1_1DM,4096/sites);
    stat2 =  IO.Read(fileuint16_32, Idata2_1DM,NO_CONVERT);
    stat3 =  IO.Read(befileint16, Idata3_1DM,BIG_ENDIAN_UNS16);
    CHECK_ARRAY_EQUAL(Idata2_1DM, Idata3_1DM,4096/sites);

    // Checking reading 2D array
    IO.SetPosition(fileint,0);
    IO.SetPosition(befileint,0);
    IO.SetPosition(fileuint16_32,0);
    IO.SetPosition(befileint16,0);

    int asize = Idata_2DM.GetSize(1);
    int asize2 = Idata_2DM.GetSize(2);
    stat =  IO.Read(fileint, Idata_2DM,NO_CONVERT);
    stat1 =  IO.Read(befileint, Idata1_2DM,BIG_ENDIAN_UNS32);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int i = 0; i < asize2; i++)
            for (int j = 0; j < asize; j++)
            	CHECK_EQUAL(Idata_2DM[*si1][i][j], Idata1_2DM[*si1][i][j]);
    stat2 =  IO.Read(fileuint16_32, Idata2_2DM,NO_CONVERT);
    stat3 =  IO.Read(befileint16, Idata3_2DM,BIG_ENDIAN_UNS16);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int i = 0; i < asize2; i++)
            for (int j = 0; j < asize; j++)
            	CHECK_EQUAL(Idata2_2DM[*si1][i][j], Idata3_2DM[*si1][i][j]);

    // Checking error conditions for single site versions

    // Reading more bytes than file size
    IO.SetPosition(fileint,4095*4);
    UnsignedS1D Idata_Test(1);
    // reading last int;
    stat =  IO.Read(fileint, Idata_Test,NO_CONVERT);
    CHECK_EQUAL(stat,4);
    // reading byte after file size;
    stat =  IO.Read(fileint, Idata_Test,NO_CONVERT);
    CHECK_EQUAL(stat,-1);

    IO.SetPosition(befileint,4095*4);
    // reading last int;
    stat =  IO.Read(befileint, Idata_Test,BIG_ENDIAN_UNS32);
    CHECK_EQUAL(stat,4);
    // reading byte after file size;
    stat =  IO.Read(befileint, Idata_Test,BIG_ENDIAN_UNS32);
    CHECK_EQUAL(stat,-1);

    IO.SetPosition(befileint16,4095*2);
    // reading last short;
    stat =  IO.Read(befileint16, Idata_Test,BIG_ENDIAN_UNS16);
    CHECK_EQUAL(stat,2);
    // reading after file size;
    stat =  IO.Read(befileint16, Idata_Test,BIG_ENDIAN_UNS16);
    CHECK_EQUAL(stat,-1);

    // Cheking error conditions for multi site versions 1D array
    UnsignedM1D Idata_TestM(1);
    IO.SetPosition(fileint,(4096*4 - 4*sites));
    // reading last double;
    stat =  IO.Read(fileint, Idata_TestM,NO_CONVERT);
    CHECK_EQUAL(stat,4*sites);
    // reading after file size;
    stat =  IO.Read(fileint, Idata_TestM,NO_CONVERT);
    CHECK_EQUAL(stat,-1);

    // Cheking error conditions for multi site versions 2D array
    UnsignedM2D Idata_TestM2D(2,1);
    IO.SetPosition(fileint,(4096*4 - 2*4*sites));
    // reading last double;
    stat =  IO.Read(fileint, Idata_TestM2D,NO_CONVERT);
    CHECK_EQUAL(stat,2*4*sites);
    // reading after file size;
    stat =  IO.Read(fileint, Idata_TestM2D,NO_CONVERT);
    CHECK_EQUAL(stat,-1);

    // closing files
    IO.Close(fileint);
    IO.Close(befileint);
    IO.Close(fileuint16_32);
    IO.Close(befileint16);
}

} // The end of namespace

//==============================================================================
//   Support
//==============================================================================
bool SetupSites()
    {
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[3] = SITE_4;
    arr1[2] = SITE_3;
    arr1[1] = SITE_2;
    utl_Sites::SetLoadedSites(arr1, 4);
    return true;
    }

SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);

