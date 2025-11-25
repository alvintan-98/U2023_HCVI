#ifndef DIAGCOMMONSUPPORT_H
#define DIAGCOMMONSUPPORT_H

#include "UnisonDiag.h"
// These includes are not otherwise in mathConstants.h
#include <vector>
#include <iomanip>
#include <fstream>

#include "mathConstants.h"
#include "GNUplotSV.h"

//Utility functions that allow local conversion from and to Structured Variable
void svFloatS1D2dArray (FloatS1D &array, double *dArray);
void dArray2svFloatS1D (double *dArray, FloatS1D &array);
void svIntS1D2iArray (IntS1D &array, int *iArray);
void iArray2svIntS1D (int *iArray, IntS1D &array);
void svRow2Column (FloatS1D &inArray, FloatS2D &outArray, IntS column_num);
void svColumn2Row (FloatS2D &inArray, FloatS1D &outArray, IntS column_num);

// May want to change this name and perhaps move GNUplot specific api to GNUplotSV.cpp
#ifndef RF32_COMMON_UTLIS_H
#define RF32_COMMON_UTLIS_H


typedef std::vector<double> LINE;

extern double * float2double (float * in, double *out, int size);
extern float * double2float (double * in, float *out, int size);

// Utility functions for parsing data
extern LINE Tokenize(const std::string& str, const std::string& delimiters = ",");
extern std::vector <std::string> Tokenize_str(const std::string& str, const std::string& delimiters = ",");


extern FloatS2D S2D_Transpose (FloatS2D myArray);
// Transposes FloatS2D arrays

extern IntS WriteSVArray(FloatS1D MyArray, StringS OutFileName = "", BoolS BinaryOut = false, IntS Debug = 0, IntS Precision = 4);
// Writes a 1D Structured Variable to either a file or stdout
// if OutFileName is omitted or "", the output will be directed to cout (dataviewer in Unison) & Binary Mode is ignored

extern IntS WriteSVArray(FloatS2D InArray, StringS1D Headers, StringS OutFileName = "", StringS Delimiter= "\t", BoolS BinaryOut = false, IntS Debug = 0, IntS Precision = 4);
// Writes a 2D Structured Variable to either a file or stdout   Cols are formatted for display as well as delimited import
// if OutFileName is omitted or "", the output will be directed to cout (dataviewer in Unison) & Binary Mode is ignored
// Output Format is ALWAYS Scientific, and "Precision" sets the number of decimal digits after the decimal point

extern FloatS2D ReadSVArray(StringS FName, const std::string& delimiters = "\t");
// Parses in tabular data to FloatS2D array.  For Multi-Col data, a single header line is assumed.
// For single column data, first line is assumed to be the first data point.

extern StringS GetDateString();
// Returns Current Date as string using the format YYYYMMDD

extern StringS GetTimeString(BoolS ReturnSeconds = false);
// Returns Current Time as string using the format HHMM  using 24-hour clock
// if ReturnSeconds is true, format is HHMMSS

extern StringS GetDateTimeString(BoolS ReturnSeconds = false);
// Returns Current Date & Time as string using the format YYYYMMDD_HHMM  using 24-hour clock
// if ReturnSeconds is true, format is YYYYMMDD_HHMMSS

#endif



namespace LTXC
{

	namespace Diag
	{

		void Plot(const FloatS1D &Array);
		unsigned Dummy(const FloatS1D &Array);
	}

}

#endif // DIAGCOMMONSUPPORT_H

