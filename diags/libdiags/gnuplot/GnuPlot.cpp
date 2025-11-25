// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 20, 2010
// File: GnuPlot.cpp
// Description: Basic plotting using GnuPlot
//

#include "GnuPlot.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>

// Class Implemenation
GnuPlot::GnuPlot()
{
}

GnuPlot::~GnuPlot()
{
}

//------------------------------------------------------------------------------
// Method: 			SaveData
// Description:		Creates a GnuPlot data file for the specified array
// Preconditions:
// Inputs:          dataFileName is a file to put the data in ( usually <name>.dat
//                  dataArray is an array of data to plot. dataArray[0] = first element
//                  dataArrayLen is the number of points in the data Array
// Return:          true=successful, false=unsuccessful
// Notes:
//------------------------------------------------------------------------------
bool GnuPlot::SaveData( const char* dataFileName, double* dataArray, int dataArrayLen )
{
    bool rtnBool = false;
    FILE* fp;
    int numPnts = dataArrayLen;

//     if( (dataFileName!=NULL) && (numPnts< 2^16+2) ) //protect from bad input arguments
    if( dataFileName!=NULL)  //protect from bad input arguments
    {
        // Open dataFileName for writing
        fp = fopen( dataFileName, "w+" ); // writing + reading
        if( fp!=NULL )
        {
            // Write a Comment line and dataArray into dataFileName line by line
            fprintf( fp, "# %s \n", dataFileName );
            for( int pnt=0; pnt<numPnts; pnt++)
            {
                fprintf( fp, "%i\t%12.10f\n", pnt+1, dataArray[pnt] );
            }
            // Close dataFileName
            if( fp!=NULL ) fclose( fp );
            rtnBool=true;
        }
        else
        {
            rtnBool=false;
        }
     }
    else
    {
        rtnBool=false;
    }
   return( rtnBool );
} // GnuPlot::SaveData( )

//------------------------------------------------------------------------------
// Method: 			PlotData
// Description:		Plots a ONE Line presistent Graph of the GnuPlot data file
// Preconditions:
// Inputs:          dataFileName is a gnuplot data file ( usually <name>.dat )
//                  other inputs are self-explainitory
// Return:          true=successful, false=unsuccessful
// Notes:
//------------------------------------------------------------------------------
bool GnuPlot::PlotData( bool enablePlot, const char* dataFileName, const char* graphTitle, const char* xLabel, double xMin, double xMax, bool xlogscale, const char* yLabel, double yMin, double yMax, bool ylogscale, const char* dataTitle, bool withlines, bool withpoints, int xticNum,double xticMin,double xticMax )
{
    bool rtnBool = false;
    char ticstr[4096] = "";
    char buf[1001] = "";
    char linesPointsStr[1001] = "";

    FILE* fp;
    char cmdStr[4096] = "";
    bool fileExistedBefore=false;

    if( (enablePlot==true) && (dataFileName!=NULL) ) //Chech enable and protect from bad input arguments
    {
        // determine if the gnuplotscript file already exists ( we will assume that if it exists that it is executable but owned by someone else.)
        fp=fopen( "/tmp/gnuplotscript", "r" );
        if( fp!=NULL )
        {
            fileExistedBefore=true;
            fclose( fp );
        }
        // Create gnuplotscript file for writing
        fp=fopen( "/tmp/gnuplotscript", "w+" );
        if( fp!=NULL )
        {
            // Create a gnuplot script file to plot the dataFileName
            fprintf( fp, "set nomultiplot;\n");
            fprintf( fp, "set title \"%s\";\n", graphTitle);
            fprintf( fp, "set xlabel \"%s\";\n", xLabel);
            fprintf( fp, "set ylabel \"%s\";\n", yLabel);
            fprintf( fp, "set xrange [%E:%E];\n", xMin,xMax);
            fprintf( fp, "set yrange [%E:%E];\n", yMin, yMax);
            if( xlogscale==true && xMin>0.0 && xMax>0.0 )
                fprintf( fp, "set logscale x;\n");
            if( ylogscale==true && yMin>0.0 && yMax>0.0 )
                fprintf( fp, "set logscale y;\n");
            fprintf( fp, "set grid;\n");

            if (xticNum > 0)
            {
                strncpy(ticstr, "set xtics(", 1000);
                for (int n=0; n< xticNum; n++)
                {
                    //ticstr.concatSprintf( "\"%.2E\" %.2E,",xticMin+((double)n/xticNum)*(xticMax-xticMin) ,(xMax-xMin)*((double)n/xticNum));
                    snprintf( buf, sizeof(buf), "\"%.2E\" %.2E,",xticMin+((double)n/xticNum)*(xticMax-xticMin) ,(xMax-xMin)*((double)n/xticNum));
                    strcat( ticstr, buf );
                }

                //ticstr.concatSprintf( "\"%f\" %f)",xticMax,xMax);
                sprintf( ticstr, "\"%f\" %f)",xticMax,xMax);
                strcat( ticstr, buf );

               // printf( "%s\n",ticstr.getSafeString());
                fprintf( fp, "%s\n",ticstr );
            }
            //fprintf( fp, "plot \"%s\" title \"%s\" with linespoints;\n", dataFileName, dataTitle);
            if( withlines==true || withpoints==true)
            {
                strncpy( linesPointsStr , "with ", 1000 );
                if( withlines==true) strcat( linesPointsStr, "lines");
                if( withpoints==true) strcat(linesPointsStr, "points");
            }
            fprintf( fp, "plot \"%s\" title \"%s\" %s;\n", dataFileName, dataTitle, linesPointsStr );

            // close the gnuplot script file
            if (fp!=NULL) fclose( fp );

            // make the script file executable if it didn't already exist
            if( fileExistedBefore==false )
            {
                sprintf( cmdStr, "chmod +x /tmp/gnuplotscript" );
                system( cmdStr );
            }

            // Run the gnuplot script file to perform the actual plot
            system( "gnuplot -persist /tmp/gnuplotscript" );

            rtnBool=true;
         }
        else
        {
            rtnBool=false;
        }
    }
    else
    {
        rtnBool=false;
    }

   return( rtnBool);
} // GnuPlot::PlotData( )




//------------------------------------------------------------------------------
// Method: 			PlotData
// Description:		Plots a TWO Line presistent Graph of two GnuPlot data files
// Preconditions:
// Inputs:          dataFileName is a gnuplot data file ( usually <name>.dat )
//                  other inputs are self-explainitory
//                  showPoint plots the points as well as the line between points when true (default)
// Return:          true=successful, false=unsuccessful
// Notes:
//------------------------------------------------------------------------------
bool GnuPlot::PlotData( bool enablePlot, const char* dataFileName1, const char* dataFileName2, const char* graphTitle, const char* xLabel, double xMin, double xMax, bool xlogscale, const char* yLabel, double yMin, double yMax, bool ylogscale, const char* dataTitle1, const char* dataTitle2, bool showPoints )
{
    bool rtnBool = false;
    FILE* fp;
    char cmdStr[4096] = "";
    bool fileExistedBefore=false;

    //printf("in gnu plot\n");
    if( (enablePlot==true) && (dataFileName1!=NULL) && (dataFileName2!=NULL ) ) //Chech enable and protect from bad input arguments
    {
        fp=fopen( "/tmp/gnuplotscript", "w+" );
        if( fp!=NULL )
        {
            // determine if the gnuplotscript file already exists ( we will assume that if it exists that it is executable but owned by someone else.)
            fp=fopen( "/tmp/gnuplotscript", "r" );
            if( fp!=NULL )
            {
                fileExistedBefore=true;
                fclose( fp );
            }
            // Create a gnuplot script file to plot the dataFileName
            fprintf( fp, "set nomultiplot;\n");
            fprintf( fp, "set title \"%s\";\n", graphTitle);
            fprintf( fp, "set xlabel \"%s\";\n", xLabel);
            fprintf( fp, "set ylabel \"%s\";\n", yLabel);
            fprintf( fp, "set xrange [%f:%f];\n", xMin,xMax);
            fprintf( fp, "set yrange [%E:%E];\n", yMin, yMax);
            if( xlogscale==true && xMin>0.0 && xMax>0.0 )
                fprintf( fp, "set logscale x;\n");
            if( ylogscale==true && yMin>0.0 && yMax>0.0 )
                fprintf( fp, "set logscale y;\n");
            fprintf( fp, "set grid;\n");
            if( showPoints==true )
                fprintf( fp, "plot \"%s\" title \"%s\" with linespoints, \"%s\" title \"%s\" with linespoints;\n", dataFileName1, dataTitle1, dataFileName2, dataTitle2);
            else
                fprintf( fp, "plot \"%s\" title \"%s\" with lines, \"%s\" title \"%s\" with lines;\n", dataFileName1, dataTitle1, dataFileName2,  dataTitle2);
            // close the gnuplot script file
            if (fp!=NULL) fclose( fp );

            // make the script file executable if i
            if( fileExistedBefore==false )
            {
                sprintf( cmdStr, "chmod +x /tmp/gnuplotscript" );
                system( cmdStr );
            }

            // Run the gnuplot script file to perform the actual plot
            system( "gnuplot -persist /tmp/gnuplotscript" );

        rtnBool=true;
         }
        else
        {
            rtnBool=false;
        }
    }
    else
    {
        rtnBool=false;
    }

   return( rtnBool);
} // GnuPlot::PlotData( )


// Note:  PlotFFTData() and PlotBWFFTData() not ported since they depended upon EVM_AveArray() and EVM_MagFFT() from #include </vobs/src/include/ArrayMath.hxx> which can not be used in UTL.


/*  Use GnuPlot class - multiple lines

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

//------------------------------------------------------------------------------
// Method: 			SaveData
// Description:		Creates a GnuPlot data file for the specified multi-column array
// Preconditions:
// Inputs:          dataFileName is a file to put the data in ( usually <name>.dat
//                  dataArray is an array of data to plot.
//                  dataArray[numCols][ColLen]
//                  column 0 is the x-axis,
//                  column 1 to ColLen are the multiple y-axis
//                  ColLen is the number of points in each Column
// Return:          true=successful, false=unsuccessful
// Notes:
//------------------------------------------------------------------------------
bool GnuPlot::SaveColumnData( const char* dataFileName, double* pMultiColArray, int numCols, int ColLen )
{
    bool rtnBool = false;
    FILE* fp;

    if( (dataFileName!=NULL) ) // && (numCols<=65) )  //protect from bad input arguments
    {
        // Open dataFileName for writing
        fp = fopen( dataFileName, "w+" ); // writing + reading
        if( fp!=NULL )
        {
            // Write a Comment line and pMultiColArray into dataFileName line by line
            fprintf( fp, "# %s \n", dataFileName );

            // for the Length of the data
            for( int row=0; row<ColLen; row++)
            {
                // for each columns
                for( int col=0; col<numCols; col++ ) // y-axis points
                {
                    fprintf( fp, "\t%12.10f", *(pMultiColArray+(ColLen*col)+row) );
                }
                fprintf( fp, "\n" );
            }
            // Close dataFileName
            if( fp!=NULL ) fclose( fp );
            rtnBool=true;
        }
        else
        {
            rtnBool=false;
        }
     }
    else
    {
        rtnBool=false;
    }
   return( rtnBool );
} // GnuPlot::SaveData( )

//------------------------------------------------------------------------------
// Method: 			PlotColumnData
// Description:		Plots a multiple Line presistent Graph of the GnuPlot column data file
// Preconditions:
// Inputs:          dataFileName is a gnuplot data file ( usually <name>.dat )
//                  the datafile has one X column and multiple Y columns
//                  other inputs are self-explainitory
// Return:          true=successful, false=unsuccessful
// Notes:
//------------------------------------------------------------------------------
bool GnuPlot::PlotColumnData( bool enablePlot, const char* dataFileName, int numYCols, const char* graphTitle,
                         const char* xLabel, double xMin, double xMax, bool xlogscale,
                         const char* yLabel, double yMin, double yMax, bool ylogscale,
                         const char* dataTitlePrefix, bool withlines, bool withpoints, // withlines default true, with points default false
                         int xticNum, double xticMin,double xticMax )  // xticNum default 0, xticMin default 0.0, xticMax default 0.0
{
    bool rtnBool = false;
    char ticstr[4096] = "";
    char buf[1001] = "";
    char linesPointsStr[1001] = "";
    char plotStr[8001] = "";
	char scriptFileName[1011] = "";

    FILE* fp;
    char cmdStr[4096] = "";
    bool fileExistedBefore=false;

    if( (enablePlot==true) && (dataFileName!=NULL) ) //Chech enable and protect from bad input arguments
    {
        // determine if the gnuplotscript file already exists ( we will assume that if it exists that it is executable but owned by someone else.)
		strncpy( scriptFileName, dataFileName , 1000 );
		strcat( scriptFileName, ".gpscript" );
        fp=fopen( scriptFileName, "r" );
        if( fp!=NULL )
        {
            fileExistedBefore=true;
            fclose( fp );
        }
        // Create gnuplotscript file for writing
        fp=fopen( scriptFileName, "w+" );
		printf( "scriptFileName=%s\n",scriptFileName ); //TODO: debug
        if( fp!=NULL )
        {
            // Create a gnuplot script file to plot the dataFileName
            fprintf( fp, "set nomultiplot;\n");
            fprintf( fp, "set title \"%s\";\n", graphTitle);
            fprintf( fp, "set xlabel \"%s\";\n", xLabel);
            fprintf( fp, "set ylabel \"%s\";\n", yLabel);
            fprintf( fp, "set xrange [%E:%E];\n", xMin,xMax);
            fprintf( fp, "set yrange [%E:%E];\n", yMin, yMax);
            if( xlogscale==true && xMin>0.0 && xMax>0.0 )
                fprintf( fp, "set logscale x;\n");
            if( ylogscale==true && yMin>0.0 && yMax>0.0 )
                fprintf( fp, "set logscale y;\n");
            fprintf( fp, "set grid;\n");

            // Tick marks
            if (xticNum > 0)
            {
                strncpy(ticstr, "set xtics(", 1000);
                for (int n=0; n< xticNum; n++)
                {
                    snprintf( buf, sizeof(buf), "\"%.2E\" %.2E,",xticMin+((double)n/xticNum)*(xticMax-xticMin) ,(xMax-xMin)*((double)n/xticNum));
                    strcat( ticstr, buf );
                }

                sprintf( ticstr, "\"%f\" %f)",xticMax,xMax);
                strcat( ticstr, buf );

               // printf( "%s\n",ticstr.getSafeString());
                fprintf( fp, "%s\n",ticstr );
            }

            // Lines and Points
            if( withlines==true || withpoints==true)
            {
                strncpy( linesPointsStr , "with ", 1000 );
                if( withlines==true) strcat( linesPointsStr, "lines");
                if( withpoints==true) strcat(linesPointsStr, "points");
            }

            // Columns
            int ycol = 1;
            strncpy( plotStr, "plot ", 10 );
            snprintf( buf, sizeof(buf), " \"%s\" using 1:%i title \"%s%i\" %s ",  dataFileName, ycol+1, dataTitlePrefix, ycol, linesPointsStr );
            strcat( plotStr, buf );
            for( ycol=2; ycol<=numYCols; ycol++)
            {
                snprintf( buf, sizeof(buf), ", \"%s\" using 1:%i title \"%s%i\" %s ",  dataFileName, ycol+1, dataTitlePrefix, ycol, linesPointsStr );
                strcat( plotStr, buf );
            }

            // Plot
            fprintf( fp, " %s;\n", plotStr );

            // close the gnuplot script file
            if (fp!=NULL) fclose( fp );

            // make the script file executable if it didn't already exist
            if( fileExistedBefore==false )
            {
                sprintf( cmdStr, "chmod +x %s", scriptFileName );
				printf( "cmdStr=%s\n",cmdStr ); //TODO: debug
                system( cmdStr );
            }

            // Run the gnuplot script file to perform the actual plot
			sprintf( cmdStr, "gnuplot -persist %s", scriptFileName );
			printf( "cmdStr=%s\n",cmdStr ); //TODO: debug
            system( cmdStr );

            rtnBool=true;
         }
        else
        {
            rtnBool=false;
        }
    }
    else
    {
        rtnBool=false;
    }

    return( rtnBool );
} // PlotColumnData



