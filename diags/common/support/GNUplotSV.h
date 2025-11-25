#ifndef GNU_PLOT_SV_H
#define GNU_PLOT_SV_H

#define RAMPATH  "/mnt/rd/GP_TMP"
#define TMPPATH  "/tmp"

#include "BoolVars.h"
#include "IntVars.h"
#include "FloatVars.h"
#include "StringVars.h"

class GNUPlotSV
{
	FILE 		*GNUPlotPipe;

	UTL::IntS 		DebugLevel;

    UTL::BoolS 		UseUserTools;
	UTL::StringS     DataFilePath;
	UTL::StringS		FileNameExt;

	UTL::BoolS 		RamDiskMode;

	UTL::StringS     LinesPointsString;
	UTL::StringS		TerminalString;
	UTL::BoolS		BinaryMode;
	UTL::BoolS		PersistMode;
	UTL::StringS		PersistModeString;

	UTL::StringS		XLabel;
	UTL::StringS		YLabel;
	UTL::StringS 	GridString;
	UTL::StringS		TitleString;

	UTL::StringS1D 	DataFileNames;
	UTL::StringS1D   DataFormatStrings;

	UTL::StringS1D 	Headers;     // These are the Y-data series labels

	UTL::IntS		NumLines;    // This is the qty of y curves

	UTL::IntS WhichGnuplot();
	UTL::IntS SetRamDiskMode(UTL::BoolS RamDisk_On = true);
	UTL::StringS GetSeriesName(UTL::StringS SeriesName, UTL::IntS SeriesIndex);
	UTL::StringS GetFileName(UTL::StringS FileName, UTL::IntS SeriesIndex);
	UTL::IntS SetDataFormat(UTL::IntS SeriesIndex, UTL::FloatS X_Step = 0);


public:
	UTL::StringS 		RootFileName;

	GNUPlotSV(UTL::StringS FileName, UTL::StringS Title = "");
	/* 
	Constuctor for GNUPlotSV Object
	This object is the handle for a unique gnuplot window
	Filename must be a unique string containing only alpha-numeric characters and _-
	If multiple GNUPlotSV objects exist in a program with the same filename, the data will be corrupted
	Future improvements to GnuplotSV will autogenerate unique filenames

	If a title string is passed into the constructor, this title will appear as the tile 
	in the gnuplot window
	*/

    	UTL::IntS SetBinaryDataFileMode(UTL::BoolS Binary_On = true);
	/*
		the data file referenced below is the same name as FileName in the GNUPlotSV constructor
		
		Binary_On = true : data file is binary with a .dat extension
		Binary_On = false : data file is ascii with a .txt extension
	*/
	UTL::IntS SetDebugLevel(UTL::IntS Level = 0);
	/*
		Level = 0 :  No debug information written to stdout
		Level = 1 :  Some Debug information written to stdout/dataviewer*
	*/

	UTL::IntS SetPersist(UTL::BoolS Persist = true);
	/*
	Setting Persist to True will keep gnuplot window active after program exit or .close()
    */

	UTL::IntS SetTerminal(UTL::BoolS ForceX11 = false);
	/*
	Default Terminal Mode = wxt (if available)

	if ForceX11 = True    or wxt is not available
			gnuplot will use an x11 termincal to render graphics

		X11 is profiled to be ~15% faster that wxt for large arrays ( > 1M )

    */

	UTL::IntS SetXLabel(UTL::StringS Title);
	/*
	Sets/resets the Label for the x-axis
    */

	UTL::IntS SetYLabel(UTL::StringS Title);
	/*
	Sets/resets the Label for the y-axis
	*/

	UTL::IntS SetTitle(UTL::StringS Title);
	/*
	Sets the title for the gnuplot window 
	*/

	UTL::IntS SetGrid(UTL::BoolS Grid_On = true);
	/*
	Turns on gnuplot grid
    */

	UTL::IntS SetLinesPointsStyle(UTL::IntS LinesPointsStyle);
	/*
	Sets linespoints style in gnuplot uses to render,
		options are:
		0: with lines  (default)
		1: with points
		2: with linespoints
    */

	UTL::IntS WriteToPipe(UTL::StringS PipeString);
	/*
	Convenience function to allow any arbitrary string to written to gnuplot pipe,
	This allows the testprogram to use features in gnuplot that are not directly 
	supported by the GNUplotSV API
    */

	UTL::IntS PlotXYSeries(UTL::IntS SeriesIndex, UTL::FloatS2D XY_Data, UTL::StringS SeriesName = "", UTL::StringS FileName = "", UTL::BoolS PlotNow = true);
	/*
	Plots the xy data contained in XY_data

	If SeriesIndex = 0:  This is a new series for this plot, and it will be added to the plot
		otherwise the object will attempt to modify the series referenced by SeriesIndex

	Series Name(optional) represents the label of the current series and will be displayed in the legend

	DataFileName(optional) allows for a custom filename

	PlotNow(optional, default = True) : this tells the object whether to render immediately, or simply prepare the plot data, but not render

	Returns current series index (UTL::IntS)
	*/

	UTL::IntS PlotYSeries(UTL::IntS SeriesIndex, UTL::FloatS1D Y_Data, UTL::FloatS X_Increment = 1, UTL::StringS SeriesName = "", UTL::StringS FileName = "", UTL::BoolS PlotNow = true);
	/*
	Plots y data contained in Y_data

	If SeriesIndex = 0:  This is a new series for this plot, and it will be added to the plot
		otherwise the object will attempt to modify the series referenced by SeriesIndex

	X_Increment(optional, default = 1) :  scaling factor of the x-axis  (eg, sampling period(time domain plot) or freq step (freq domain plot))

	Series Name(optional) represents the label of the current series and will be displayed in the legend

	DataFileName(optional) allows for a custom filename

	PlotNow(optional, default = True) : this tells the object whether to render immediately, or simply prepare the plot data, but not render

	Returns current series index (UTL::IntS)
	*/

	UTL::IntS PlotTimeDomain(UTL::IntS SeriesIndex, UTL::FloatS1D TimeDomainData, UTL::FloatS Sampling_Freq = 0.0, UTL::StringS SeriesName = "", UTL::StringS FileName = "", UTL::BoolS PlotNow = true);
	/*
	Convenience Method to plot a waveform of time-domain data 

	If SeriesIndex = 0:  This is a new series for this plot, and it will be added to the plot
		otherwise the object will attempt to modify the series referenced by SeriesIndex

	Sampling_Freq(optional, default = 1):  This is the sampling freq in Hz for the sampled data

	Series Name(optional) represents the label of the current series and will be displayed in the legend

	DataFileName(optional) allows for a custom filename

	PlotNow(optional, default = True) : this tells the object whether to render immediately, or simply prepare the plot data, but not render

	Returns current series index (UTL::IntS)
	*/

	UTL::IntS PlotdBm(UTL::IntS SeriesIndex, UTL::FloatS1D TimeDomainData, UTL::FloatS Sampling_Freq = 0.0, UTL::StringS SeriesName = "", UTL::StringS FileName = "", UTL::BoolS PlotNow = true);
	/*
	Convenience Method to plot frequency domain data from a time-domain waveform

	If SeriesIndex = 0:  This is a new series for this plot, and it will be added to the plot
		otherwise the object will attempt to modify the series referenced by SeriesIndex

	Sampling_Freq(optional, default = 1):  This is the sampling freq in Hz for the sampled data

	Series Name(optional) represents the label of the current series and will be displayed in the legend

	DataFileName(optional) allows for a custom filename

	PlotNow(optional, default = True) : this tells the object whether to render immediately, or simply prepare the plot data, but not render

	Returns current series index (UTL::IntS)
	*/

	UTL::IntS PlotXY(UTL::FloatS2D XY_Data, UTL::StringS1D Headers = UTL::StringS1D(), UTL::StringS DataFileName = "", UTL::StringS ImageFileName = "", UTL::BoolS PlotNow = true, UTL::BoolS EnableTranspose = true);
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

	ImageFileName(optional):  If imagefilename is given, output will be saved to this file instead of being displayed on screen

	PlotNow(optional, default = True) : this tells the object whether to render immediately, or simply prepare the plot data, but not render

	returns series index (UTL::IntS)
	*/

	UTL::IntS DoPlot(UTL::StringS ImageFileName= "");
	/*
	Forces the plot to be rendered.
    */

	UTL::IntS Close();

    StringS StringReplaceChar(StringS strS, char replaceChar, char withChar);
};


#endif

