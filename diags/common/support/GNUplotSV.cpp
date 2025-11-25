#include "DiagCommonSupport.h"
#include "common/support/dspFunctionsSV.h"
#include <dirent.h>
#include <boost/filesystem.hpp>  // to check if file exists

using namespace std;


GNUPlotSV::GNUPlotSV(StringS FileName, StringS Title)
{
	NumLines = 			0;
	
	RootFileName = 		FileName + "_";    // this must be unique for each instance of GNUPlotSV  also can check to make sure it is a valid name

	DataFormatStrings.Resize(0);
	Headers.Resize(1,"X");

	SetDebugLevel();

	WhichGnuplot();

	// Open the pipe to Gnuplot:
	if (UseUserTools)
    {
        //GNUPlotPipe = popen("/opt/UseUserTools/bin/gnuplot", "w" );		
        GNUPlotPipe = popen("/user/tools/LINUX/bin/gnuplot", "w" );
    }
	else
    {
	GNUPlotPipe = popen("/usr/bin/gnuplot", "w" );
    }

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

IntS GNUPlotSV::SetDebugLevel(IntS Level)
{
	DebugLevel = Level;
	return 0;
}

IntS GNUPlotSV::WriteToPipe(StringS PipeString)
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

IntS GNUPlotSV::SetBinaryDataFileMode(BoolS Binary_On)
{
//	BinaryModeString = "";

	if(UseUserTools && Binary_On)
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

IntS GNUPlotSV::SetRamDiskMode(BoolS RamDisk_On)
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


IntS GNUPlotSV::SetXLabel(StringS Title)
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


IntS GNUPlotSV::SetYLabel(StringS Title)
{
	YLabel = "";

	if (Title.Length() > 0 )
	{
		YLabel = "set ylabel \"" + Title + "\" \n";
	}
	WriteToPipe(YLabel);

	return 0;
}

IntS GNUPlotSV::SetTitle(StringS Title)
{
	TitleString = "";

	if (Title.Length() > 0 )
	{
        Title = StringReplaceChar( Title, '_', ' ');
		TitleString = "set title \"" + Title + "\" \n";
	}
	WriteToPipe(TitleString);

	return 0;
}

IntS GNUPlotSV::SetGrid(BoolS Grid_On)
{
	GridString = "unset grid \n";

	if (Grid_On)
	{
		GridString = "set grid \n";
	}
	WriteToPipe(GridString);

	return 0;
}

IntS GNUPlotSV::SetDataFormat(IntS SeriesIndex, FloatS X_Step)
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


IntS GNUPlotSV::SetLinesPointsStyle(IntS LinesPointsStyle)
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

IntS GNUPlotSV::SetTerminal(BoolS ForceX11)
{
	// wxt is a better terminal with more control functions
	// wxt requires user/tools/LINUX/bin/gnuplot with custom compiled gnuplot
    // qt is cross platform with zoomability
	// x11 is always available
	// x11 is 25% faster - useful for very large arrays > 500K
	if (UseUserTools && !ForceX11)           		  
        TerminalString = "set terminal qt " + PersistModeString + " \n";
	else
		TerminalString = "set terminal X11 " + PersistModeString + " \n";

	WriteToPipe(TerminalString);

	return 0;
}

IntS GNUPlotSV::SetPersist(BoolS Persist)
{
	PersistMode = Persist;
	if(PersistMode)
		PersistModeString = " persist ";

	SetTerminal();

	return 0;
}

IntS GNUPlotSV::WhichGnuplot()
{
	UseUserTools = false;

    if( boost::filesystem::exists( "/user/tools/LINUX/bin/gnuplot") ) // latest gnuplot soft link
	{
		UseUserTools = true;
	}
	return 0;
}

StringS GNUPlotSV::GetSeriesName(StringS SeriesName, IntS SeriesIndex)
{
	if (SeriesName.Length() == 0)
		{
			SeriesName = "Y" + SeriesIndex.GetText();
		}
	return SeriesName;
}

StringS GNUPlotSV::GetFileName(StringS FileName, IntS SeriesIndex)
// For now make sure to use only default file names, otherwise need to check to make sure no overwrites
{
	if (FileName.Length() == 0)
		{
			FileName = DataFilePath + "/" + RootFileName + SeriesIndex.GetText() + FileNameExt;
		}
	return FileName;
}

IntS GNUPlotSV::Close()
{
	if (GNUPlotPipe)
	{
		fflush(GNUPlotPipe);

		fclose( GNUPlotPipe );
	}
	return 0;
}

IntS GNUPlotSV::PlotXYSeries(IntS SeriesIndex, FloatS2D XY_Data, StringS SeriesName, StringS FileName, BoolS PlotNow)
{
	if (SeriesIndex == 0)
	{
        SeriesName = StringReplaceChar( SeriesName, '_', ' ');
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


IntS GNUPlotSV::PlotYSeries(IntS SeriesIndex, FloatS1D Y_Data, FloatS X_Increment, StringS SeriesName, StringS FileName, BoolS PlotNow)
{
	if (SeriesIndex == 0)
	{
        SeriesName = StringReplaceChar( SeriesName, '_', ' ');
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

IntS GNUPlotSV::PlotTimeDomain(IntS SeriesIndex, FloatS1D TimeDomainData, FloatS Sampling_Freq, StringS SeriesName, StringS FileName, BoolS PlotNow)
{
	FloatS  X_Increment = 1.0 / Sampling_Freq;

    if(TitleString.Length()<=0) // only change the title if there isn't one
    {
	SetTitle("Time Domain Waveform");
    }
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

IntS GNUPlotSV::PlotdBm(IntS SeriesIndex, FloatS1D TimeDomainData, FloatS Sampling_Freq, StringS SeriesName, StringS FileName, BoolS PlotNow)
{
	FloatS  X_Increment = Sampling_Freq / TimeDomainData.GetSize();
	FloatS1D FreqDomainData(TimeDomainData.GetSize() / 2); 

	//fftw:
	LogdBm(TimeDomainData.GetSize(), 50.0, TimeDomainData,  FreqDomainData);

    if(TitleString.Length()<=0) // only change the title if there isn't one
    {
        SetTitle("Frequency Domain Waveform");
    }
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


IntS GNUPlotSV::PlotXY(FloatS2D XY_Data, StringS1D Headers, StringS DataFileName, StringS ImageFileName, BoolS PlotNow, BoolS EnableTranspose)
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

IntS GNUPlotSV::DoPlot(StringS ImageFileName)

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

StringS GNUPlotSV::StringReplaceChar(StringS strS, char replaceChar, char withChar)
{
    StringS replacedStr = strS;   
    int len = strS.Length();
    for( int i=0; i<len; i++) 
    {
        if( replacedStr[i]==replaceChar)
        {
            replacedStr[i] = withChar;
        }
    }
    
    return replacedStr;
}

