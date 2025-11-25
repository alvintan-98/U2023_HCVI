// GnuPlot Class
// GnuPlot.cxx
// 
#include "GnuPlot.h"
#include "include/ArrayMath.hxx"
#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "string_typedefs.hxx"

// Class Implemenation
DctmPnuPlot::DctmPnuPlot()
{
}

DctmPnuPlot::~DctmPnuPlot()
{
}


//------------------------------------------------------------------------------
// Method: 			SaveData
// Description:		Creates a DctmPnuPlot data file for the specified array                 
// Preconditions:	dataArray[0] = length of the array to plot
// Inputs:          dataFileName is a file to put the data in ( usually <name>.dat
//                  dataArray is and array of data to plot
// Return:          true=successful, false=unsuccessful
// Notes:           
//------------------------------------------------------------------------------
bool DctmPnuPlot::SaveData( const char* dataFileName, double* dataArray )
{
    bool rtnBool = false;
    FILE* fp;
    int numPnts = (int)( dataArray[0] );

    if( (dataFileName!=NULL) && (numPnts<65538/*((2^16)+2)*/) ) //protect from bad input arguments
    {
        // Open dataFileName for writing
        fp = fopen( dataFileName, "w+" ); // writing + reading
        if( fp!=NULL )
        {
            // Write a Comment line and dataArray into dataFileName line by line
            fprintf( fp, "# %s \n", dataFileName );
            for( int pnt=1; pnt<=numPnts; pnt++)
            {
                fprintf( fp, "%i\t%12.8f\n", pnt, dataArray[pnt] );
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
} // DctmPnuPlot::SaveData( )

//------------------------------------------------------------------------------
// Method: 			SaveData
// Description:		Creates a DctmPnuPlot data file for the specified array                 
// Preconditions:	
// Inputs:          dataFileName is a file to put the data in ( usually <name>.dat
//                  dataArray is an array of data to plot. dataArray[0] = first element
//                  dataArrayLen is the number of points in the data Array
// Return:          true=successful, false=unsuccessful
// Notes:            
//------------------------------------------------------------------------------
bool DctmPnuPlot::SaveData( const char* dataFileName, double* dataArray, int dataArrayLen )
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
} // DctmPnuPlot::SaveData( )

//------------------------------------------------------------------------------
// Method: 			PlotData
// Description:		Plots a ONE Line presistent Graph of the DctmPnuPlot data file
// Preconditions:   
// Inputs:          dataFileName is a gnuplot data file ( usually <name>.dat )
//                  other inputs are self-explainitory
// Return:          true=successful, false=unsuccessful
// Notes:           
//------------------------------------------------------------------------------
bool DctmPnuPlot::PlotData( bool enablePlot, const char* dataFileName, const char* graphTitle, const char* xLabel, double xMin, double xMax, bool xlogscale, const char* yLabel, double yMin, double yMax, bool ylogscale, const char* dataTitle, bool withlines, bool withpoints, int xticNum,double xticMin,double xticMax )
{
    bool rtnBool = false;
    EV_String ticstr = "";
    EV_String linesPointsStr = "";
    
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
                ticstr="set xtics(";
                for (int n=0; n< xticNum; n++)
                    ticstr.concatSprintf( "\"%.2E\" %.2E,",xticMin+((double)n/xticNum)*(xticMax-xticMin) ,(xMax-xMin)*((double)n/xticNum)); 
                ticstr.concatSprintf( "\"%f\" %f)",xticMax,xMax);
               // printf( "%s\n",ticstr.getSafeString());
                fprintf( fp, "%s\n",ticstr.getSafeString());            
            }
            //fprintf( fp, "plot \"%s\" title \"%s\" with linespoints;\n", dataFileName, dataTitle);
            if( withlines==true || withpoints==true)
            {
                linesPointsStr = "with ";
                if( withlines==true) linesPointsStr.concat( "lines");
                if( withpoints==true) linesPointsStr.concat( "points");
            }
            fprintf( fp, "plot \"%s\" title \"%s\" %s;\n", dataFileName, dataTitle, linesPointsStr.getSafeString() );
            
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
} // DctmPnuPlot::PlotData( )





//------------------------------------------------------------------------------
// Method: 			MultiPlotData
// Description:		Plots multiple single array plots in one window frame.
//                  The each plot is auto scaled and plots are auto arranged vertically.
//                  The data in each plot is labelled with the dataFileName.
//                  There is no title or axis labels.
// Preconditions:   
// Inputs:          dataFileNameArray is an array of gnuplot data file names ( usually <name>.dat )
//                  numDataFiles is the number of data file names in the array
// Return:          true=successful, false=unsuccessful
// Notes:           
//------------------------------------------------------------------------------
bool DctmPnuPlot::MultiPlotData( const char** dataFileNameArray, int numDataFiles )
{
    bool rtnBool = false;
    FILE* fp;
//    char cmdStr[4096] = "";
    double windowratio = 1.0/numDataFiles;

    if( dataFileNameArray!=NULL && numDataFiles>=1 && numDataFiles<10 ) //protect from bad input arguments
    {
        fp=fopen( "/tmp/gnumultiplotscript", "w+" );
        if( fp!=NULL )
        {
            // Create a gnuplot script file to plot the dataFileName
            fprintf( fp, "set multiplot;\n");
            fprintf( fp, "set size 1.0,%f;\n", windowratio);
            //fprintf( fp, "set xrange [%f:%f];\n", xMin,xMax);
            //fprintf( fp, "set yrange [%f:%f];\n", yMin, yMax);
            for( int plotNum=0; plotNum<numDataFiles; plotNum++)
            {
                fprintf( fp, "set origin 0.0, %f;\n", (plotNum)*windowratio );
                fprintf( fp, "plot \"%s\" title \"%s\" with linespoints;\n", dataFileNameArray[plotNum], dataFileNameArray[plotNum]);
            }
            fprintf( fp, "set nomultiplot;\n");
            // close the gnuplot script file
            if (fp!=NULL) fclose( fp );
            
            // Run the gnuplot script file to perform the actual plot
            system( "gnuplot -persist gnumultiplotscript" );
               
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
} // DctmPnuPlot::MultiPlotData( ) 


  
//------------------------------------------------------------------------------
// Method: 			PlotFFTData
// Description:		Computes and plots the fft of upto 16 data series with max data series length of 2^16
// Preconditions:   
// Inputs:bool enablePlot                Enable the plot
//        bool removeDC                  removes the DC from the input array before doing the FFT
//       const char* dataFileName           Name of temp file to stre data
//       const char* graphTitle             Title on graph
//       char** plotNames                   labels for plots (Array of char[4096]
//       double dataArray[][16]             Array for holding data  datarray[data,plot]
//       unsigned int numOfPlots            Number of series to plot(max 16)
//       unsigned int dataArrayLen          Size of each data series (max 2^16) must be a power of 2
//       long int samplingFreq              Sampling frequency in Hz
//  
// Notes:           
//------------------------------------------------------------------------------


bool DctmPnuPlot::PlotFFTData(bool enablePlot,bool removeDC,const char* dataFileName,const char* graphTitle,char** plotNames,
                             double dataArray[][16],unsigned int numOfPlots,unsigned int dataArrayLen,signed int samplingFreq,
                             double xMin,double xMax,double yMin,double yMax,bool xlogscale,bool ylogscale)
{  
   bool rtnBool = false;
    FILE* fp;
    char cmdStr[4096] = "";
    //TODO dynamically allocate these arrays
//     float floatArray[1310074];
//     float retFloatArray[1310074];
//     double plotFFTArray[1310074][17]; 
    double floatArray[65538];
    double retFloatArray[65538];
    double plotFFTArray[65538][17]; 
    double myarray;

    char xLabel[4096] = "Frequency";
    char yLabel[4096]= "Magnitude";
    char src[4096] ="";
    char plotString[4096] ="plot";
    float average;

    if (enablePlot==true)
    {
        if ((ylogscale == true) && (yMax ==0))
            yMax = 1;
        if ((ylogscale == true) && (yMin ==0))
            yMin = 0.000000001;


        //TODO Check that input array size is a power of 2
        if ((dataArrayLen-1) &dataArrayLen)
        {
            printf("Error Data Array length not a power of 2\n");
            return( false);
        }

        //do the fft
        for ( unsigned int m=0; m<numOfPlots; m++)
        {
            for (unsigned int n = 0;n < dataArrayLen; n++)
               { 
                floatArray[n]=dataArray[n][m];
               }

            if (removeDC ==true)
            {   average = EVM_AveArray(floatArray,dataArrayLen);
                for (unsigned int n = 0;n < dataArrayLen; n++)
                    floatArray[n]=dataArray[n][m]-average; 
            }
            EVM_MagFFT(retFloatArray,floatArray,dataArrayLen);
            for (unsigned int n = 0;n < dataArrayLen/2; n++)
            { 
                plotFFTArray[n][m] = retFloatArray[n];

            }
        } 
        
        double freqBin;


        //save the data File
//         if ( (dataFileName!=NULL) && (dataArrayLen< 2^17+2) ) //protect from bad input arguments
        if ( (dataFileName!=NULL) && (dataArrayLen< 65538/*((2^16)+2)*/) ) //protect from bad input arguments
        {
            // Open dataFileName for writing
            fp = fopen( dataFileName, "w+" ); // writing + reading
            if ( fp!=NULL )
            {
                for ( unsigned int pnt=0; pnt<dataArrayLen/2; pnt++)
                {

                    freqBin = double (double(pnt)*double(samplingFreq)/double(dataArrayLen));
                    fprintf( fp,"%f\t",freqBin);
                    for ( unsigned int n=0; n<numOfPlots; n++)
                    {
                        myarray= plotFFTArray[pnt][n];
                        fprintf( fp,"%E\t",myarray);
                    }
                    fprintf( fp,"\n");
                }        
                if ( fp!=NULL ) fclose( fp );
                rtnBool=true;
            }
            else
                rtnBool=false;
        }
        else
        {
            printf("Data Array too Large limit is 2^17 per plot");
            rtnBool=false; 
        }

        //Use default xMax
        if (xMax ==0)
            xMax=samplingFreq/2;  
        if (xMin ==0)
            xMin =  double(samplingFreq)/double(dataArrayLen);



        //Create the Script
        if( dataFileName!=NULL)  //Check enable and protect from bad input arguments
        {
            //********     calculate the plot parameters     *********
            //set the x-axes umber of points
            for (unsigned int n = 1;n < (numOfPlots); n++)
            {
                sprintf( src,""); 
                sprintf(src," \"%s\" using 1:%d title  \"%s\" with lines," ,dataFileName,n+1,plotNames[n-1] );
                strcat(plotString,src);
            }
            sprintf( src,""); 
            sprintf(src," \"%s\" using 1:%d title \"%s\" with lines ",dataFileName,numOfPlots+1,plotNames[numOfPlots-1] );
            strcat(plotString,src);
            //Save the script
            fp=fopen( "gnuplotscript", "w+" );
            if ( fp!=NULL )
            {
                // Create a gnuplot script file to plot the dataFileName
                fprintf( fp, "set nomultiplot;\n");
                fprintf( fp, "set title \"%s\";\n", graphTitle);
                fprintf( fp, "set xlabel \"%s\";\n", xLabel);
                fprintf( fp, "set ylabel \"%s\";\n", yLabel);
                fprintf( fp, "set xrange [%E:%E];\n", xMin,xMax);

                   
                if( xlogscale==true && xMin>0.0 && xMax>0.0 )
                    fprintf( fp, "set logscale x;\n");
                if( ylogscale==true && yMin>0.0 && yMax>0.0 )
                {
                    fprintf( fp, "set yrange [%E:%E];\n", yMin, yMax);
                    fprintf( fp, "set logscale y;\n");
                }
                    fprintf( fp, "set grid;\n");
                fprintf( fp, "%s\n", plotString);
                // close the gnuplot script file
                if (fp!=NULL) fclose( fp );
                // make the script file executable
                sprintf( cmdStr, "chmod +x gnuplotscript" );
                system( cmdStr );
                // Run the gnuplot script file to perform the actual plot
                system( "gnuplot -persist gnuplotscript" );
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
    }
	return( rtnBool);
}

   
//------------------------------------------------------------------------------
// Method: 			PlotBWFFTData
// Description:		Computes and plots the fft of upto 16 data series with max data series length of 2^16
// Preconditions:   
// Inputs:bool enablePlot                Enable the plot
//        bool removeDC                  removes the DC from the input array before doing the FFT
//       const char* dataFileName           Name of temp file to stre data
//       const char* graphTitle             Title on graph
//       char** plotNames                   labels for plots (Array of char[4096]
//       double dataArray[][16]             Array for holding data  datarray[data,plot]
//       unsigned int numOfPlots            Number of series to plot(max 16)
//       unsigned int dataArrayLen          Size of each data series (max 2^16) must be a power of 2
//       long int samplingFreq              Sampling frequency in Hz
//  
// Notes:           
//------------------------------------------------------------------------------

   
