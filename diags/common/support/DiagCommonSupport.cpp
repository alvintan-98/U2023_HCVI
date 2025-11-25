#include "DiagCommonSupport.h"

using namespace std;

// Conversion functions from structured variables to regular variables and back

void svFloatS1D2dArray (FloatS1D &array, double *dArray)
{
	int index = 0;
	double *start, *end;
	array.GetPointers(start,end);
	for (double *ptr = start; ptr < end; ++ptr)
	{
		dArray[index] = *ptr;
		index = index + 1;
	}

}

void dArray2svFloatS1D (double *dArray, FloatS1D &array)
{
	int index = 0;
	double *start, *end;
	array.GetPointers(start,end);
	for (double *ptr = start; ptr < end; ++ptr)
	{
		*ptr = dArray[index];
		index = index + 1;
	}

}

void svIntS1D2iArray (IntS1D &array, int *iArray)
{
	int index = 0;
	int *start, *end;
	array.GetPointers(start,end);
	for (int *ptr = start; ptr < end; ++ptr)
	{
		iArray[index] = (int)*ptr;
		index = index + 1;
	}

}

void iArray2svIntS1D (int *iArray, IntS1D &array)
{
	int index = 0;
	int *start, *end;
	array.GetPointers(start,end);
	for (int *ptr = start; ptr < end; ++ptr)
	{
		*ptr = iArray[index];
		index = index + 1;
	}

}

void svRow2Column (FloatS1D &inArray, FloatS2D &outArray, IntS column_num)
{
	IntS Dim1 = inArray.GetSize();
	IntS Dim2 = outArray.GetSize(1);
	if (Dim1<=Dim2)
	{
		for ( IntS rowDex = 0; rowDex < Dim1; ++rowDex)
			outArray[column_num][rowDex] = inArray[rowDex];
	}
}

void svColumn2Row (FloatS2D &inArray, FloatS1D &outArray, IntS column_num)
{
	IntS Dim1 = inArray.GetSize(1);
	IntS Dim2 = outArray.GetSize();
	if (Dim1<=Dim2)
	{
		for ( IntS rowDex = 0; rowDex < Dim1; ++rowDex)
			outArray[rowDex] = inArray[column_num][rowDex];
	}
}

// Common_Utils.cpp stuff
FloatS2D S2D_Transpose (FloatS2D myArray)
{
	IntS Dim1 = myArray.GetSize(1);
	IntS Dim2 = myArray.GetSize(2);

	FloatS2D 		outArray(Dim1,Dim2,0.0);

	for (IntS Index_1 = 0; Index_1 < Dim1; ++Index_1)
	{
		for (IntS Index_2 = 0; Index_2 < Dim2; ++Index_2)
		{
			outArray[Index_1][Index_2] = myArray[Index_2][Index_1];
		}
	}

	return outArray;
}

double * float2double (float * in, double *out, int size)
{
    for (int i = 0; i < size; i++) out[i] = in[i];
    return out;
}

float * double2float (double * in, float *out, int size)
{
    for (int i = 0; i < size; i++) out[i] = in[i];
    return out;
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

vector <string> Tokenize_str(const string& str,
                      const string& delimiters)
{
	vector <string> tokens;
    // Skip delimiters at beginning.
    string::size_type lastPos = str.find_first_not_of(delimiters, 0);

	// Find first "non-delimiter".
    string::size_type pos     = str.find_first_of(delimiters, lastPos);

    while (string::npos != pos || string::npos != lastPos)
    {
        // Found a token, add it to the vector.
        tokens.push_back(str.substr(lastPos, pos - lastPos).c_str());
        // Skip delimiters.  Note the "not_of"
        lastPos = str.find_first_not_of(delimiters, pos);
        // Find next "non-delimiter"
        pos = str.find_first_of(delimiters, lastPos);
    }
	return tokens;
}

IntS WriteSVArray(FloatS1D MyArray, StringS OutFileName, BoolS BinaryOut, IntS Debug, IntS Precision)
{
	//IntS 				Precision = 4;
	ofstream 			o_file;
	ostream* 			fp = &cout;

	BoolS		WriteToDataviewer = !BoolS(OutFileName.Length());

	if (WriteToDataviewer)
	{
		BinaryOut = false;
		// binary output not supported for dataviewer
	}

	if (Debug)
	{
		cout << endl << "Writing File: " << OutFileName << endl ;
	}

	if(BinaryOut)
	{
		o_file.open(OutFileName, ios::out | ios::binary);

		float		k;
		for (RWFloatS1DIter it1 = MyArray.Begin(); !it1.End(); ++it1)
		{
			k = *it1;
			o_file.write(reinterpret_cast<char*>(&k), sizeof(float));
			//o_file.write(reinterpret_cast<char*>(&(*it1)), sizeof(FloatS));
		}
		if(!WriteToDataviewer)
		{
			o_file.close();
		}
	}
	else
	{
		// for floating point, width must be precision+8
		if(!WriteToDataviewer)
		{
			o_file.open(OutFileName);
			fp = &o_file;
		}

		*fp << scientific << setprecision(Precision) << setfill(' ') << right;
		for (RWFloatS1DIter it1 = MyArray.Begin(); !it1.End(); ++it1)
			*fp << setw(Precision+8) << *it1  << endl;

		if(!WriteToDataviewer)
		{
			o_file.close();
		}
	}
	if (Debug)
	{
		cout << "File Written: " << OutFileName << endl << endl;
	}
	return 0;
}

IntS WriteSVArray(FloatS2D InArray, StringS1D Headers, StringS OutFileName, StringS Delimiter, BoolS BinaryOut, IntS Debug, IntS Precision)
{
	//IntS		Precision = 4;
	IntS1D 		ColSizes(Headers.GetSize());
	BoolS		TransposeArray = false;

	ofstream 	o_file;
	ostream* 	fp = &cout;

	BoolS		WriteToDataviewer = !BoolS(OutFileName.Length());

	if (WriteToDataviewer)
	{
		BinaryOut = false;
	}


	// Arrays are normally set up for minor axis = points, major axis = tests, etc.
	// However, for file writing we iterate over rows first then cols.

	if (Headers.GetSize() == InArray.GetSize(1))    //check if array is already setup for easy row writing.
	{
		TransposeArray = false;
		//OutArray = InArray;
	}
	else
	{
		if (Headers.GetSize() == InArray.GetSize(2))
		{
			TransposeArray = true;

			//OutArray = S2D_Transpose(InArray);   //if not, array must be transposed,  need to profile this for speed.
												// might be faster to change loop below
												// S2D_Transpose 2x to 100x nominal processing time
												// Must do it faster
			if (Debug)
			{
				cout << "transposed Array" << endl;
			}

		}
		else
		{
			cout << "Error Writing File" << endl;
			cout << "# headers       = " << Headers.GetSize() << endl;
			cout << "Major Dimension = " << InArray.GetSize(2) << endl;
			cout << "Minor Dimension = " << InArray.GetSize(1) << endl;
			return -1;
		}
	}

	if (Debug)
	{
		cout << "Writing File: " << OutFileName << endl ;
	}

	if(BinaryOut)
	{
		if(1)
		{
			o_file.open(OutFileName, ios::out | ios::binary);
			//fp = &o_file;
		}

		float		k;

		if (TransposeArray)
		{
			IntS			Cols   = InArray.GetSize(2);
			IntS			Points = InArray.GetSize(1);

			for (IntS Point_Index = 0; Point_Index < Points; ++Point_Index)
				for (IntS Col = 0; Col < Cols; ++Col)
				{
					k = InArray[Col][Point_Index];
					o_file.write(reinterpret_cast<char*>(&k), sizeof(float));
					//o_file.write(reinterpret_cast<char*>(&(*it1)), sizeof(FloatS));
				}
		}
		else
		{
			for (RWFloatS2DIter it2 = InArray.Begin(); !it2.End(); ++it2)
				for (RWFloatS1DIter it1 = (*it2).Begin(); !it1.End(); ++it1)
				{
					k = *it1;
					o_file.write(reinterpret_cast<char*>(&k), sizeof(float));
					//o_file.write(reinterpret_cast<char*>(&(*it1)), sizeof(FloatS));
				}
		}
	}
	else
	{
		if(!WriteToDataviewer)
		{
			o_file.open(OutFileName);
			fp = &o_file;
		}
		if (TransposeArray)
		{
			for (IntS Index_2 = 0; Index_2 < InArray.GetSize(2); ++Index_2)
			{
				StringS Header = Headers[Index_2];
				ColSizes[Index_2] = MATH.Max(Precision+8,1 + Header.Length());
				*fp << setw(ColSizes[Index_2]) << Header;
				if (Index_2<InArray.GetSize(2)-1)
					*fp << Delimiter;
			}
			*fp << endl;

			*fp << scientific << setprecision(Precision) << setfill(' ') << right;
			for (IntS Index_1 = 0; Index_1 < InArray.GetSize(1); ++Index_1)
			{
				for (IntS Index_2 = 0; Index_2 < InArray.GetSize(2); ++Index_2)
				{
					*fp << setw(ColSizes[Index_2]) << InArray[Index_2][Index_1];
					if (Index_2<InArray.GetSize(2)-1)
						*fp << Delimiter;
				}
				*fp << endl;
			}
		}
		else
		{
			for (IntS Index_2 = 0; Index_2 < InArray.GetSize(1); ++Index_2)
			{
				StringS Header = Headers[Index_2];
				ColSizes[Index_2] = MATH.Max(Precision+8,1 + Header.Length());
				*fp << setw(ColSizes[Index_2]) << Header;
				if (Index_2<InArray.GetSize(1)-1)
					*fp << Delimiter;
			}
			*fp << endl;

			*fp << scientific << setprecision(Precision) << setfill(' ') << right;
			for (IntS Index_1 = 0; Index_1 < InArray.GetSize(2); ++Index_1)
			{
				for (IntS Index_2 = 0; Index_2 < InArray.GetSize(1); ++Index_2)
				{
					*fp << setw(ColSizes[Index_2]) << InArray[Index_1][Index_2];
					if (Index_2<InArray.GetSize(2)-1)
						*fp << Delimiter;
				}
				*fp << endl;
			}
		}
	}

	if(!WriteToDataviewer)
	{
		o_file.close();
	}

	if (Debug)
	{
		cout << "File Written: " << OutFileName << endl << endl;
	}

	return 0;
}


FloatS2D ReadSVArray(StringS FName, const string& delimiters)
{
	const string f = (string)FName;
	string line;
	int pos;
	vector<LINE> array;
	BoolS 	SingleColMode = false;

	FloatS2D Array;

	ifstream in(f.c_str());
	if(!in.is_open())
	{
		cout << "Failed to open file" << endl;
	}
	else
	{
		getline(in, line);
		vector <string> headers_v = Tokenize_str(line, delimiters);

		if(headers_v.size() == 1)   // single col file found, no header information, so process first line as data
		{
			array.push_back(Tokenize(line, delimiters));
			SingleColMode = true;
		}

		while( getline(in,line) )
		{
			array.push_back(Tokenize(line, delimiters));
		}
		Array.Resize(array.size(), headers_v.size());

		for (int index_1 = 0; index_1 < array.size(); index_1++)
		{
			for (int index_2 = 0; index_2 < headers_v.size(); index_2++)
			{
				Array[index_1][index_2] = array[index_1][index_2];
			}
		}
	}

	if (SingleColMode)
	{
		Array = S2D_Transpose (Array);
	}
	return Array;
}

StringS GetDateString()
// Returns Current Date as string using the format YYYYMMDD
{
	StringS	DateString = "";
	StringS YearString = "";
	StringS MonthString = "";
	StringS DayString = "";\

	UnsignedS Year = 0;
	UnsignedS Month = 0;
	UnsignedS Day = 0;

	TIME.GetDate(Month,Day,Year);

	IO.Print(YearString,"%04d",Year);
	IO.Print(MonthString,"%02d",Month);
	IO.Print(DayString,"%02d",Day);

	DateString = YearString + MonthString + DayString;
	return DateString;
}

StringS GetTimeString(BoolS ReturnSeconds)
// Returns Current Time as string using the format HHMM  using 24-hour clock
{
	StringS TimeString = "";
	StringS HoursString = "";
	StringS MinutesString = "";
	StringS SecondsString = "";

	UnsignedS Hours = 0;
	UnsignedS Minutes = 0;
	UnsignedS Seconds = 0;

	TIME.GetTime(Hours,Minutes,Seconds);

	IO.Print(HoursString,"%02d",Hours);
	IO.Print(MinutesString,"%02d",Minutes);

	TimeString = HoursString + MinutesString;

	if(ReturnSeconds)
	{
		IO.Print(SecondsString,"%02d",Seconds);
		TimeString += SecondsString;
	}

	return TimeString;
}

StringS GetDateTimeString(BoolS ReturnSeconds)
// Returns Current Date & Time as string using the format YYYYMMDD_HHMM  using 24-hour clock
{
	StringS DateTimeString = GetDateString() + "_" + GetTimeString(ReturnSeconds);
	return DateTimeString;
}


// End Common_Utils.cpp stuff
using namespace LTXC;

unsigned Diag::Dummy(const FloatS1D &Array)
{
	std::cout << "Hello world!" << std::endl;
	return Array.GetSize();
}
