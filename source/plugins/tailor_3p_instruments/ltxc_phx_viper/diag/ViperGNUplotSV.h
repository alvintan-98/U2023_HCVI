#pragma once

#define RAMPATH  "/mnt/rd/GP_TMP"
#define TMPPATH  "/tmp"

class ViperGNUPlotSV
{
	FILE 		*GNUPlotPipe;

	IntS 		DebugLevel;

    BoolS 		RFTools;
	StringS     DataFilePath;
	StringS		FileNameExt;

	BoolS 		RamDiskMode;

	StringS     LinesPointsString;
	StringS		TerminalString;
	BoolS		BinaryMode;
	BoolS		PersistMode;
	StringS		PersistModeString;

	StringS		XLabel;
	StringS		YLabel;
	StringS 	GridString;
	StringS		TitleString;

	StringS1D 	DataFileNames;
	StringS1D   DataFormatStrings;

	StringS1D 	Headers;     // These are the Y-data series labels

	IntS		NumLines;    // This is the qty of y curves

	IntS WhichGnuplot();
	IntS SetRamDiskMode(BoolS RamDisk_On = true);
	StringS GetSeriesName(StringS SeriesName, IntS SeriesIndex);
	StringS GetFileName(StringS FileName, IntS SeriesIndex);
	IntS SetDataFormat(IntS SeriesIndex, FloatS X_Step = 0);


public:
	StringS 		RootFileName;

	ViperGNUPlotSV(StringS FileName, StringS Title = "");
	/* 
	Constuctor for ViperGNUPlotSV Object
	This object is the handle for a unique gnuplot window
	Filename must be a unique string containing only alpha-numeric characters and _-
	If multiple ViperGNUPlotSV objects exist in a program with the same filename, the data will be corrupted
	Future improvements to ViperGNUPlotSV will autogenerate unique filenames

	If a title string is passed into the constructor, this title will appear as the tile 
	in the gnuplot window
	*/

    	IntS SetBinaryDataFileMode(BoolS Binary_On = true);
	/*
		the data file referenced below is the same name as FileName in the ViperGNUPlotSV constructor
		
		Binary_On = true : data file is binary with a .dat extension
		Binary_On = false : data file is ascii with a .txt extension
	*/
	IntS SetDebugLevel(IntS Level = 0);
	/*
		Level = 0 :  No debug information written to stdout
		Level = 1 :  Some Debug information written to stdout/dataviewer*
	*/

	IntS SetPersist(BoolS Persist = true);
	/*
	Setting Persist to True will keep gnuplot window active after program exit or .close()
    */

	IntS SetTerminal(BoolS ForceX11 = false);
	/*
	Default Terminal Mode = wxt (if available)

	if ForceX11 = True    or wxt is not available
			gnuplot will use an x11 termincal to render graphics

		X11 is profiled to be ~15% faster that wxt for large arrays ( > 1M )

    */

	IntS SetXLabel(StringS Title);
	/*
	Sets/resets the Label for the x-axis
    */

	IntS SetYLabel(StringS Title);
	/*
	Sets/resets the Label for the y-axis
	*/

	IntS SetTitle(StringS Title);
	/*
	Sets the title for the gnuplot window 
	*/

	IntS SetGrid(BoolS Grid_On = true);
	/*
	Turns on gnuplot grid
    */

	IntS SetLinesPointsStyle(IntS LinesPointsStyle);
	/*
	Sets linespoints style in gnuplot uses to render,
		options are:
		0: with lines  (default)
		1: with points
		2: with linespoints
    */

	IntS WriteToPipe(StringS PipeString);
	/*
	Convenience function to allow any arbitrary string to written to gnuplot pipe,
	This allows the testprogram to use features in gnuplot that are not directly 
	supported by the ViperGNUPlotSV API
    */

	IntS PlotXYSeries(IntS SeriesIndex, FloatS2D XY_Data, StringS SeriesName = "", StringS FileName = "", BoolS PlotNow = true);
	/*
	Plots the xy data contained in XY_data

	If SeriesIndex = 0:  This is a new series for this plot, and it will be added to the plot
		otherwise the object will attempt to modify the series referenced by SeriesIndex

	Series Name(optional) represents the label of the current series and will be displayed in the legend

	DataFileName(optional) allows for a custom filename

	PlotNow(optional, default = True) : this tells the object whether to render immediately, or simply prepare the plot data, but not render

	Returns current series index (IntS)
	*/

	IntS PlotYSeries(IntS SeriesIndex, FloatS1D Y_Data, FloatS X_Increment = 1, StringS SeriesName = "", StringS FileName = "", BoolS PlotNow = true);
	/*
	Plots y data contained in Y_data

	If SeriesIndex = 0:  This is a new series for this plot, and it will be added to the plot
		otherwise the object will attempt to modify the series referenced by SeriesIndex

	X_Increment(optional, default = 1) :  scaling factor of the x-axis  (eg, sampling period(time domain plot) or freq step (freq domain plot))

	Series Name(optional) represents the label of the current series and will be displayed in the legend

	DataFileName(optional) allows for a custom filename

	PlotNow(optional, default = True) : this tells the object whether to render immediately, or simply prepare the plot data, but not render

	Returns current series index (IntS)
	*/

	IntS PlotTimeDomain(IntS SeriesIndex, FloatS1D TimeDomainData, FloatS Sampling_Freq = 0.0, StringS SeriesName = "", StringS FileName = "", BoolS PlotNow = true);
	/*
	Convenience Method to plot a waveform of time-domain data 

	If SeriesIndex = 0:  This is a new series for this plot, and it will be added to the plot
		otherwise the object will attempt to modify the series referenced by SeriesIndex

	Sampling_Freq(optional, default = 1):  This is the sampling freq in Hz for the sampled data

	Series Name(optional) represents the label of the current series and will be displayed in the legend

	DataFileName(optional) allows for a custom filename

	PlotNow(optional, default = True) : this tells the object whether to render immediately, or simply prepare the plot data, but not render

	Returns current series index (IntS)
	*/

//	IntS PlotdBm(IntS SeriesIndex, FloatS1D TimeDomainData, FloatS Sampling_Freq = 0.0, StringS SeriesName = "", StringS FileName = "", BoolS PlotNow = true);
	/*
	Convenience Method to plot frequency domain data from a time-domain waveform

	If SeriesIndex = 0:  This is a new series for this plot, and it will be added to the plot
		otherwise the object will attempt to modify the series referenced by SeriesIndex

	Sampling_Freq(optional, default = 1):  This is the sampling freq in Hz for the sampled data

	Series Name(optional) represents the label of the current series and will be displayed in the legend

	DataFileName(optional) allows for a custom filename

	PlotNow(optional, default = True) : this tells the object whether to render immediately, or simply prepare the plot data, but not render

	Returns current series index (IntS)
	*/

	IntS PlotXY(FloatS2D XY_Data, StringS1D Headers = StringS1D(), StringS DataFileName = "", StringS ImageFileName = "", BoolS PlotNow = true, BoolS EnableTranspose = true);
	/*
	Method to allow convenient plotting of data organized in a 2D array(XY_Data) where the first column is x-data,
	and the remaining columns are each a y-series

	All previous existing plot data in this ohject will be destroyed when PlotXY is called

	Headers(optional) represents the series labels of the y-data  these will appear in the plot legend
	Passing the headers parameter with EnableTranspose = true allows the conveneince of automatically transposing the 2D array so that the number of columns(less first col)
	match the number of elements headers

	DataFileName(optional) allows for a custom filename
		If DataFileName is given, 2D array will be written to file in ASCII for convenience to recall data later
		GNUplot will not use this data directly, but the DataFileName_<series_index>.dat or .txt also created.

	ImageFileName(optiona):  If imagefilename is given, output will be saved to this file instead of being displayed on screen

	PlotNow(optional, default = True) : this tells the object whether to render immediately, or simply prepare the plot data, but not render

	returns series index (IntS)
	*/

	IntS DoPlot(StringS ImageFileName= "");
	/*
	Forces the plot to be rendered.
    */

	IntS Close();


    FloatS2D S2D_Transpose (FloatS2D myArray);
    IntS WriteSVArray(FloatS1D MyArray, StringS OutFileName, BoolS BinaryOut, IntS Debug, IntS Precision=4);
    IntS WriteSVArray(FloatS2D InArray, StringS1D Headers, StringS OutFileName, StringS Delimiter, BoolS BinaryOut, IntS Debug, IntS Precision=4);
};




