// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 20, 2010
// File: GnuPlot.h
// Description: Basic plotting using GnuPlot
//


#ifndef GNUPLOT_H
#define GNUPLOT_H



// Class Definition
class GnuPlot
{
public:

    GnuPlot();
    ~GnuPlot();
    bool SaveData( const char* dataFileName, double* dataArray, int dataArrayLength );
    bool PlotData( bool enablePlot, const char* dataFileName, const char* graphTitle, const char* xLabel, double xMin, double xMax, bool xlogscale, const char* yLabel, double yMin, double yMax, bool ylogscale, const char* dataTitle, bool withlines=true, bool withpoints=false, int xticNum = 0,double xticMin=0.0,double xticMax=0.0 );
    bool PlotData( bool enablePlot, const char* dataFileName1, const char* dataFileName2, const char* graphTitle, const char* xLabel, double xMin, double xMax, bool xlogscale, const char* yLabel, double yMin, double yMax, bool ylogscale, const char* dataTitle1, const char* dataTitle2, bool showPoints );

    bool SaveColumnData( const char* dataFileName, double* pMultiColArray, int numCols, int ColLen );
    bool PlotColumnData( bool enablePlot, const char* dataFileName, int numYCols, const char* graphTitle,
                         const char* xLabel, double xMin, double xMax, bool xlogscale,
                         const char* yLabel, double yMin, double yMax, bool ylogscale,
                         const char* dataTitlePrefix, bool withlines=true, bool withpoints=false,
                         int xticNum = 0,double xticMin=0.0,double xticMax=0.0 );


    // Note:  PlotFFTData() and PlotBWFFTData() not ported since they depended upon EVM_AveArray() and EVM_MagFFT() from #include </vobs/src/include/ArrayMath.hxx> which can not be used in UTL.
};

/*  Use GnuPlot class Examples:

    GnuPlot plot;

    // Use GunPlot class - Single line with points
    for(int t=0; t<50; t++)
    {
        testarray[t] = ((double)t)/25.0 - 1.0;
    }
    plot.SaveData( "/tmp/GnuPlotDataFileName", testarray, 50 );
    plot.PlotData( true, "/tmp/GnuPlotDataFileName", "DEMO TITLE", "X LABEL", 0.0, 50.0, false, "Y LABEL", -2.0, +2.0, false, "LINE 1", true, true );


	// Use GnuPlot class - multiple lines with lines but no points
    double dataarray[33][100]; // [0][0..99] x-axis,  [1..32][0..99] y-axis
    for( int i=0; i<100; i++) dataarray[0][i] = i; // x-axis
    for( int y=1; y<=32; y++)
    {
        for( int i=0; i<100; i++) dataarray[y][i] = 20.0 -(((double)i)+2*y)*0.1; // y-axis
    }
    plot.SaveColumnData( "/tmp/dataarray.dat", &dataarray[0][0], 33, 100 );
    plot.PlotColumnData( true, "/tmp/dataarray.dat", 32, "32 Column Plot",
                         "INPUT", 0.0, +100.0, false,
                         "OUTPUT", 0.0, +20.0, false,
                         "RF32_",
                         true, //  bool withlines=true,
                         false, //  bool withpoints=false,
                         0,    // int xticNum = 0,
                         0.0,  //double xticMin=0.0,
                         0.0   //double xticMax=0.0 );
                         );
*/
#endif
