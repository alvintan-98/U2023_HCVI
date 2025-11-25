/*
** Copyright (C) LTX Corporation 2008
**               ALL RIGHTS RESERVED
**
** Author: Harrison Chu
** Module: GnuPlot.hxx
** Created: Jun 20, 2008
** Description:
**
*/

#ifndef GNUPLOT_HXX
#define GNUPLOT_HXX
#include <math.h>

//#include <tm_globals.hxx>


// Class Definition
class DctmPnuPlot
{
public:

    DctmPnuPlot();
    ~DctmPnuPlot();
    bool SaveData( const char* dataFileName, double* dataArray );
    bool SaveData( const char* dataFileName, double* dataArray, int dataArrayLength );
    bool PlotData( bool enablePlot, const char* dataFileName, const char* graphTitle, const char* xLabel, double xMin, double xMax, bool xlogscale, const char* yLabel, double yMin, double yMax, bool ylogscale, const char* dataTitle, bool withlines=true, bool withpoints=false, int xticNum = 0,double xticMin=0.0,double xticMax=0.0 );
    bool PlotFFTData(bool enablePlot,bool removeDC,const char* dataFileName,const char* graphTitle,char** plotNames,double dataArray[][16],unsigned int numOfPlots,unsigned int dataArrayLen,signed int samplingFreq,double xMin = 0.0,double xMax = 0.0,double yMin = 0.0 ,double yMax = 0.001,bool xlogscale = false,bool ylogscale = true);
	bool MultiPlotData( const char** dataFileNameArray, int numDataFiles );
};



/*
** Local Variables:
** c-file-style: "Ellemtel"
** mode: c
** End:
*/
#endif
