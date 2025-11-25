
#include <dirent.h>
#include "Unison.h"
#include "ViperGNUplotSV.h"
#include <iomanip>
#include <fstream>

using namespace std;


ViperGNUPlotSV::ViperGNUPlotSV(StringS FileName, StringS Title)
{
	NumLines = 			0;
	
	RootFileName = 		FileName + "_";    // this must be unique for each instance of ViperGNUPlotSV  also can check to make sure it is a valid name

	DataFormatStrings.Resize(0);
	Headers.Resize(1,"X");

	SetDebugLevel();

	WhichGnuplot();

	// Open the pipe to Gnuplot:
	if (RFTools)
	GNUPlotPipe = popen("/opt/RFTOOLS/bin/gnuplot", "w" );		
	else
	GNUPlotPipe = popen("/usr/bin/gnuplot", "w" );

	SetXLabel("");
	SetYLabel("");
	SetGrid(false);
	SetTitle(Title);
	SetLinesPointsStyle(0);

	SetRamDiskMode();
	SetBinaryDataFileMode();

	SetPersist(false);
	//	SetTerminal();

}

IntS ViperGNUPlotSV::SetDebugLevel(IntS Level)
{
	DebugLevel = Level;
	return 0;
}

IntS ViperGNUPlotSV::WriteToPipe(StringS PipeString)
{
	if (DebugLevel)
	{
		cout << endl << "Gnuplot Command = " << PipeString << endl << endl;
	}
//	printf(" pipe string printf: ");
//	printf("%s", (const char *) PipeString);
	fprintf( GNUPlotPipe, "%s", (const char *) PipeString );

	fflush(GNUPlotPipe);

	return 0;
}

IntS ViperGNUPlotSV::SetBinaryDataFileMode(BoolS Binary_On)
{
//	BinaryModeString = "";

	if(RFTools && Binary_On)
	{
		BinaryMode = Binary_On;
//		BinaryModeString = " binary format=\"\%float\" ";
		FileNameExt = ".dat";
	}
	else
	{
		BinaryMode = false;
//        BinaryModeString = "";
		FileNameExt = ".txt";
	}
	return 0;
}

IntS ViperGNUPlotSV::SetRamDiskMode(BoolS RamDisk_On)
{
	RamDiskMode = false;
	DataFilePath = TMPPATH;

	if (opendir (RAMPATH) != NULL)
	{
		RamDiskMode = true;
		DataFilePath = RAMPATH;
	}
	return 0;
}


IntS ViperGNUPlotSV::SetXLabel(StringS Title)
{
	XLabel = "";

	if (Title.Length() > 0 )
	{
		XLabel = "set xlabel \"" + Title + "\" \n";
		Headers[0] = Title;
	}
	WriteToPipe(XLabel);

	return 0;
}


IntS ViperGNUPlotSV::SetYLabel(StringS Title)
{
	YLabel = "";

	if (Title.Length() > 0 )
	{
		YLabel = "set ylabel \"" + Title + "\" \n";
	}
	WriteToPipe(YLabel);

	return 0;
}

IntS ViperGNUPlotSV::SetTitle(StringS Title)
{
	TitleString = "";

	if (Title.Length() > 0 )
	{
		TitleString = "set title \"" + Title + "\" \n";
	}
	WriteToPipe(TitleString);

	return 0;
}

IntS ViperGNUPlotSV::SetGrid(BoolS Grid_On)
{
	GridString = "unset grid \n";

	if (Grid_On)
	{
		GridString = "set grid \n";
	}
	WriteToPipe(GridString);

	return 0;
}

IntS ViperGNUPlotSV::SetDataFormat(IntS SeriesIndex, FloatS X_Step)
{
	DataFormatStrings.Resize(NumLines, SV_CONTENT_KEEP);

	if(BinaryMode)
	{
		if (!X_Step)
		{
			DataFormatStrings[SeriesIndex-1] = " binary format=\"\%float\%float\" using 1:2 ";
		}
		else
		{
			DataFormatStrings[SeriesIndex-1] = " binary format=\"\%float\" using (" + X_Step.GetText() + "*column(0)):1 ";
		}
	}
	else
	{
		if (!X_Step)
		{
			DataFormatStrings[SeriesIndex-1] = " using 1:2 ";
		}
		else
		{
			DataFormatStrings[SeriesIndex-1] = " using (" + X_Step.GetText() + "*column(0)):1 ";
		}
	}
	if(DebugLevel)
	{
		for (IntS Series = 1; Series < DataFormatStrings.GetSize() + 1; ++Series)
		{
			cout << "Format String for Series # " << Series << "   " << DataFormatStrings[Series-1] << endl;
		}
	}

	return 0;
}


IntS ViperGNUPlotSV::SetLinesPointsStyle(IntS LinesPointsStyle)
{
	switch (LinesPointsStyle)
	{
	case 0:
		LinesPointsString = " with lines ";
		break;
	case 1:
		LinesPointsString = " with points ";
		break;
	case 2:
		LinesPointsString = " with linespoints ";
		break;
	default:
		LinesPointsString = " with lines ";
	}
	return 0;
}

IntS ViperGNUPlotSV::SetTerminal(BoolS ForceX11)
{
	// wxt is a better terminal with more control functions
	// wxt requires RFTOOLS folder with custom compiled gnuplot 4.4
	// 
	// x11 is always available
	// x11 is 25% faster - useful for very large arrays > 500K
	if (RFTools && !ForceX11)           		  
		TerminalString = "set terminal wxt " + PersistModeString + " \n";
	else
		TerminalString = "set terminal X11 " + PersistModeString + " \n";

	WriteToPipe(TerminalString);

	return 0;
}

IntS ViperGNUPlotSV::SetPersist(BoolS Persist)
{
	PersistMode = Persist;
	if(PersistMode)
		PersistModeString = " persist ";

	SetTerminal();

	return 0;
}

IntS ViperGNUPlotSV::WhichGnuplot()
{
	RFTools = false;

	if (opendir ("/opt/RFTOOLS") != NULL)
	{
		RFTools = true;
	}
	return 0;
}

StringS ViperGNUPlotSV::GetSeriesName(StringS SeriesName, IntS SeriesIndex)
{
	if (SeriesName.Length() == 0)
		{
			SeriesName = "Y" + SeriesIndex.GetText();
		}
	return SeriesName;
}

StringS ViperGNUPlotSV::GetFileName(StringS FileName, IntS SeriesIndex)
// For now make sure to use only default file names, otherwise need to check to make sure no overwrites
{
	if (FileName.Length() == 0)
		{
			FileName = DataFilePath + "/" + RootFileName + SeriesIndex.GetText() + FileNameExt;
		}
	return FileName;
}

IntS ViperGNUPlotSV::Close()
{
	if (GNUPlotPipe)
	{
		fflush(GNUPlotPipe);

		fclose( GNUPlotPipe );
	}
	return 0;
}

IntS ViperGNUPlotSV::PlotXYSeries(IntS SeriesIndex, FloatS2D XY_Data, StringS SeriesName, StringS FileName, BoolS PlotNow)
{
	if (SeriesIndex == 0)
	{
        // SVs never had a real postfix operator - they both acted the prefix operator
        // If this is not intended, the following should instead be: SeriesIndex = NumLines; ++NumLines;
		SeriesIndex = ++NumLines;
		Headers.Resize(NumLines+1,GetSeriesName(SeriesName, SeriesIndex), SV_CONTENT_KEEP);
		DataFileNames.Resize(NumLines, GetFileName(FileName, SeriesIndex), SV_CONTENT_KEEP);   // append file name to list
	}

	SetDataFormat(SeriesIndex);

	StringS1D FileHeaders(2);
	FileHeaders[0] = Headers[0];
	FileHeaders[1] = Headers[SeriesIndex];

	WriteSVArray(XY_Data, FileHeaders, DataFileNames[SeriesIndex-1], "\t", BinaryMode, DebugLevel );

	if(PlotNow)
		DoPlot();

	return SeriesIndex;
}


IntS ViperGNUPlotSV::PlotYSeries(IntS SeriesIndex, FloatS1D Y_Data, FloatS X_Increment, StringS SeriesName, StringS FileName, BoolS PlotNow)
{
	if (SeriesIndex == 0)
	{
        // SVs never had a real postfix operator - they both acted the prefix operator
        // If this is not intended, the following should instead be: SeriesIndex = NumLines; ++NumLines;
		SeriesIndex = ++NumLines;
		Headers.Resize(NumLines+1,GetSeriesName(SeriesName, SeriesIndex), SV_CONTENT_KEEP);
		DataFileNames.Resize(NumLines, GetFileName(FileName, SeriesIndex), SV_CONTENT_KEEP);   // append file name to list
	}

	SetDataFormat(SeriesIndex, X_Increment);

	WriteSVArray(Y_Data, DataFileNames[NumLines-1], BinaryMode, DebugLevel );

	if(PlotNow)
        DoPlot();

	return SeriesIndex;
}

IntS ViperGNUPlotSV::PlotTimeDomain(IntS SeriesIndex, FloatS1D TimeDomainData, FloatS Sampling_Freq, StringS SeriesName, StringS FileName, BoolS PlotNow)
{
	FloatS  X_Increment = 1.0 / Sampling_Freq;

	SetTitle("Time Domain Waveform");
	SetXLabel("Time [S]");
	SetYLabel("Voltage [V]");

	if (!Sampling_Freq)
	{
		Sampling_Freq = 1.0;
		SetXLabel("Sample #");
	}

	SeriesIndex = PlotYSeries(SeriesIndex, TimeDomainData, X_Increment, SeriesName, FileName, PlotNow);

	return SeriesIndex;

}
/*
IntS ViperGNUPlotSV::PlotdBm(IntS SeriesIndex, FloatS1D TimeDomainData, FloatS Sampling_Freq, StringS SeriesName, StringS FileName, BoolS PlotNow)
{
	FloatS  X_Increment = Sampling_Freq / TimeDomainData.GetSize();
	FloatS1D FreqDomainData(TimeDomainData.GetSize() / 2); 

	//fftw:
	LogdBm(TimeDomainData.GetSize(), 50.0, TimeDomainData,  FreqDomainData);

	//LTXC UNISON BIF:
	//

	SetTitle("Frequency Domain");
	SetXLabel("Freq [Hz]");
	SetYLabel("Power Level [dBm]");

	if (!Sampling_Freq)
	{
		Sampling_Freq = 1.0;
		SetXLabel("Bin #");
	}

	SeriesIndex = PlotYSeries(SeriesIndex, FreqDomainData, X_Increment, SeriesName, FileName, PlotNow);

	return SeriesIndex;

}
*/

IntS ViperGNUPlotSV::PlotXY(FloatS2D XY_Data, StringS1D Headers, StringS DataFileName, StringS ImageFileName, BoolS PlotNow, BoolS EnableTranspose)
{
	IntS SeriesIndex = 0;
	if(DebugLevel)
	{
		cout << "# headers       = " << Headers.GetSize() << endl;
		cout << "Major Dimension = " << XY_Data.GetSize(2) << endl;
		cout << "Minor Dimension = " << XY_Data.GetSize(1) << endl;
	}

	if (Headers.GetSize() == 0)
	{
		Headers.Resize(XY_Data.GetSize(2));
		Headers[1] = "X";
		for (IntS Col = 1; Col < (XY_Data.GetSize(2)); ++Col )
		{
			Headers[Col] = "Y" + Col.GetText();
		}
	}
	else
	{
		if (Headers.GetSize() == XY_Data.GetSize(1) && EnableTranspose)
		{
			XY_Data = S2D_Transpose(XY_Data);
			if (DebugLevel)
			{
				cout << "transposed Array" << endl;
			}
		}
		else 
			if (Headers.GetSize() != XY_Data.GetSize(2))
			{
				cout << "Error Determining Y-Columns" << endl;
				cout << "# headers               = " << Headers.GetSize() << endl;
				cout << "Major Dimension (cols)  = " << XY_Data.GetSize(2) << endl;
				cout << "Minor Dimension (points)= " << XY_Data.GetSize(1) << endl;
				return -1;
			}
	}

	if(DebugLevel)
	{
		cout << "# headers       = " << Headers.GetSize() << endl;
		cout << "Major Dimension = " << XY_Data.GetSize(2) << endl;
		cout << "Minor Dimension = " << XY_Data.GetSize(1) << endl;
	}

	// Write full 2D array to file as convenience
	if(DataFileName.Length())
	{
		WriteSVArray(XY_Data, Headers, StringS(TMPPATH) + "/" + DataFileName + ".txt", "\t", /*BinaryMode*/ false, DebugLevel );
	}

	FloatS2D		Data2ColXY(2,XY_Data.GetSize(1), 0.0);
	Data2ColXY[0] = XY_Data[0];            // Copy first col (x) to first col in new array

	for (IntS Col = 1; Col < XY_Data.GetSize(2); ++Col)
	{
		Data2ColXY[1] = XY_Data[Col];
		PlotXYSeries(SeriesIndex,Data2ColXY, Headers[Col], DataFileName, false);  //Series Index always is zero so new series are added
	}

	if(PlotNow)
		DoPlot(ImageFileName);

	return (SeriesIndex); //0;
}

IntS ViperGNUPlotSV::DoPlot(StringS ImageFileName)

{
    UTL_TIME 			myTimer;

    StringS 			PlotCommand = "";

	if (ImageFileName.Length() != 0)
	{
		PlotCommand = "set terminal png ; ";
		PlotCommand += "set output '" + ImageFileName + "' ;";
		cout << "Wrinting ImageFile:  " << ImageFileName << endl;
	}

	PlotCommand += "plot \"" + DataFileNames[0] + "\"" + DataFormatStrings[0] + " title \"" + Headers[1] + "\"" + LinesPointsString;

	for (IntS Col = 1; Col < NumLines; ++Col )  // first y col is #2 (gnuplot cols are one based) 
	{
		PlotCommand += ", \"" + DataFileNames[Col] + "\"" + DataFormatStrings[Col] + " title \"" + Headers[Col+1] + "\"" + LinesPointsString;
	}

	PlotCommand += "\n";

	WriteToPipe(PlotCommand);

	return 0;
}

FloatS2D ViperGNUPlotSV::S2D_Transpose (FloatS2D myArray)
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

IntS ViperGNUPlotSV::WriteSVArray(FloatS1D MyArray, StringS OutFileName, BoolS BinaryOut, IntS Debug, IntS Precision)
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

		*fp << scientific << std::setprecision(Precision) << std::setfill(' ') << right;
		for (RWFloatS1DIter it1 = MyArray.Begin(); !it1.End(); ++it1)
			*fp << std::setw(Precision+8) << *it1  << endl;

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

IntS ViperGNUPlotSV::WriteSVArray(FloatS2D InArray, StringS1D Headers, StringS OutFileName, StringS Delimiter, BoolS BinaryOut, IntS Debug, IntS Precision)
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



