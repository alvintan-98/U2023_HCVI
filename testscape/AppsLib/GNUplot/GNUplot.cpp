#include "StdAfx.h"
#include "GNUplot.h"

const char *GNUplot_Title;
const char *GNUplot_Xlabel;
const char *GNUplot_X2label;
const char *GNUplot_Ylabel;
const char *GNUplot_Y2label;
const char *GNUplot_Plabel1;
const char *GNUplot_Plabel2;
const char *GNUplot_Plabel3;
const char *GNUplot_Plabel4;
const char *GNUplot_Plabel5;
const char *GNUplot_Plabel6;

bool GNUplot_Showgrid;

//const char cmd[] = "C:/Cdevelopment/AppsLib/GNUplot/bin/pgnuplot";
const char cmd[] = "C:/TestScape/AppsLib/GNUplot/bin/pgnuplot";

template <class T>
void SetGNUplotGraphLabelsTemplate(T *Title, T *Xlabel, T *X2label, T *Ylabel, T *Y2label, bool gridOn, 
								   T *Plabel1, T *Plabel2, T *Plabel3, T *Plabel4, T *Plabel5, T *Plabel6)
{
	GNUplot_Title   = Title;
	GNUplot_Xlabel  = Xlabel;
	GNUplot_X2label = X2label;
	GNUplot_Ylabel	= Ylabel;
	GNUplot_Y2label	= Y2label;
	GNUplot_Plabel1 = Plabel1;
	GNUplot_Plabel2 = Plabel2;
	GNUplot_Plabel3 = Plabel3;
	GNUplot_Plabel4 = Plabel4;
	GNUplot_Plabel5 = Plabel5;
	GNUplot_Plabel6 = Plabel6;
	GNUplot_Showgrid = gridOn;
}

// Creates file of data to plot. Passed as a parameter to gnuplot 'plot' command.
// arr[] - array to plot;
// sz - array size (number of elements);
// fname - name of data file to create.
// Saves data in ASCII format in two columns (x-y pairs).
// Returns false if fails to create the file.
template <class T, class U >
bool CreateGNUplotDataFileTemplate( T *xArray, U *yArray, unsigned int sz, const char *fname )
{
	// Creates data file for GNU plot.  yArray can be multidimensional so that plots can be 
	// overlapped.  Each column of Y is plotted against X.
	FILE *f = fopen( fname, "w" );
//	const char *printInstr, *xType, *yType;
//	xType = 
	if ( !f ) return false;

	for ( unsigned int i = 0;  i < sz;  i++ )
		fprintf( f, "%f\t%lf\n", xArray[i], yArray[i] );

	fclose( f );

	return true;
}

// Creates gnuplot batch file.
// ScriptFname - name of batch file;
// PicFname - filename of picture to save;
// DataFname - name of data file to plot.
// Returns false if fails to create the file.
bool CreateGNUplotScriptFile( const char *ScriptFname, const char *PicFname, const char *DataFname )
{
	FILE *f = fopen( ScriptFname, "w" );
	if ( f )
	{
		fprintf( f, "set terminal gif size 1024,768\n" );	// gnuplot: set terminal type to gif with canvas size of 1024x768 pixels
		fprintf( f, "set output '%s'\n", PicFname );		// gnuplot: open output file
		if (GNUplot_Showgrid)
		{
			fprintf( f, "set grid\n");	// gnuplot: Add grid
		}
		if (GNUplot_Plabel1!="")
		{
			
			std::string sLabel = GNUplot_Plabel1;
			int startLoc = sLabel.find("@");
			int endLoc   = sLabel.find(")");
			int cLoc     = endLoc-startLoc -1;
			char *locXY  = new char[cLoc];
			char *LOCAL_LABEL = new char[startLoc];
			sLabel.copy(LOCAL_LABEL,startLoc,0);
			LOCAL_LABEL[startLoc] = '\0';
			sLabel.copy(locXY,endLoc,(startLoc+1));
			
			std::string sXY = locXY;
			int startX = sXY.find("(");
			int startY = sXY.find(",");
			int endY   = sXY.find(")");
			char *xPos = new char[startY+1];
			char *yPos = new char[endY-startY + 1];

			sXY.copy(xPos,(startY-startX-1),(startX+1));
			xPos[(startY-startX)+1]= '\0';
			sXY.copy(yPos,endY-1,(startY+1));
			yPos[endY]= '\0';
			float xPosition = atof(xPos);
			float yPosition = atof(yPos);
			fprintf( f, "set label '%s' at %f, %f\n", LOCAL_LABEL, xPosition, yPosition );	// gnuplot: Add Plabel1 to plot
		
			//delete xPos;
			//delete yPos;
			//delete LOCAL_LABEL;
			//delete []locXY;
		
		}
		if (GNUplot_Plabel2!="")
		{
			std::string sLabel = GNUplot_Plabel2;
			int startLoc = sLabel.find("@");
			int endLoc   = sLabel.find(")");
			int cLoc     = endLoc-startLoc -1;
			char *locXY  = new char[cLoc];
			char *LOCAL_LABEL = new char[startLoc];
			sLabel.copy(LOCAL_LABEL,startLoc,0);
			LOCAL_LABEL[startLoc] = '\0';
			sLabel.copy(locXY,endLoc,(startLoc+1));
			
			std::string sXY = locXY;
			int startX = sXY.find("(");
			int startY = sXY.find(",");
			int endY   = sXY.find(")");
			char *xPos = new char[startY+1];
			char *yPos = new char[endY-startY + 1];

			sXY.copy(xPos,(startY-startX-1),(startX+1));
			xPos[(startY-startX)+1]= '\0';
			sXY.copy(yPos,endY-1,(startY+1));
			yPos[endY]= '\0';
			float xPosition = atof(xPos);
			float yPosition = atof(yPos);
			fprintf( f, "set label '%s' at %f, %f\n", LOCAL_LABEL, xPosition, yPosition );	// gnuplot: Add Plabel2 to plot
		}
		if (GNUplot_Plabel3!="")
		{
			std::string sLabel = GNUplot_Plabel3;
			int startLoc = sLabel.find("@");
			int endLoc   = sLabel.find(")");
			int cLoc     = endLoc-startLoc -1;
			char *locXY  = new char[cLoc];
			char *LOCAL_LABEL = new char[startLoc];
			sLabel.copy(LOCAL_LABEL,startLoc,0);
			LOCAL_LABEL[startLoc] = '\0';
			sLabel.copy(locXY,endLoc,(startLoc+1));
			
			std::string sXY = locXY;
			int startX = sXY.find("(");
			int startY = sXY.find(",");
			int endY   = sXY.find(")");
			char *xPos = new char[startY+1];
			char *yPos = new char[endY-startY + 1];

			sXY.copy(xPos,(startY-startX-1),(startX+1));
			xPos[(startY-startX)+1]= '\0';
			sXY.copy(yPos,endY-1,(startY+1));
			yPos[endY]= '\0';
			float xPosition = atof(xPos);
			float yPosition = atof(yPos);
			fprintf( f, "set label '%s' at %f, %f\n", LOCAL_LABEL, xPosition, yPosition );	// gnuplot: Add Plabel3 to plot
		}
		if (GNUplot_Plabel4!="")
		{
			std::string sLabel = GNUplot_Plabel4;
			int startLoc = sLabel.find("@");
			int endLoc   = sLabel.find(")");
			int cLoc     = endLoc-startLoc -1;
			char *locXY  = new char[cLoc];
			char *LOCAL_LABEL = new char[startLoc];
			sLabel.copy(LOCAL_LABEL,startLoc,0);
			LOCAL_LABEL[startLoc] = '\0';
			sLabel.copy(locXY,endLoc,(startLoc+1));
			
			std::string sXY = locXY;
			int startX = sXY.find("(");
			int startY = sXY.find(",");
			int endY   = sXY.find(")");
			char *xPos = new char[startY+1];
			char *yPos = new char[endY-startY + 1];

			sXY.copy(xPos,(startY-startX-1),(startX+1));
			xPos[(startY-startX)+1]= '\0';
			sXY.copy(yPos,endY-1,(startY+1));
			yPos[endY]= '\0';
			float xPosition = atof(xPos);
			float yPosition = atof(yPos);
			fprintf( f, "set label '%s' at %f, %f\n", LOCAL_LABEL, xPosition, yPosition );	// gnuplot: Add Plabel4 to plot
		}
		if (GNUplot_Plabel5!="")
		{
			std::string sLabel = GNUplot_Plabel5;
			int startLoc = sLabel.find("@");
			int endLoc   = sLabel.find(")");
			int cLoc     = endLoc-startLoc -1;
			char *locXY  = new char[cLoc];
			char *LOCAL_LABEL = new char[startLoc];
			sLabel.copy(LOCAL_LABEL,startLoc,0);
			LOCAL_LABEL[startLoc] = '\0';
			sLabel.copy(locXY,endLoc,(startLoc+1));
			
			std::string sXY = locXY;
			int startX = sXY.find("(");
			int startY = sXY.find(",");
			int endY   = sXY.find(")");
			char *xPos = new char[startY+1];
			char *yPos = new char[endY-startY + 1];

			sXY.copy(xPos,(startY-startX-1),(startX+1));
			xPos[(startY-startX)+1]= '\0';
			sXY.copy(yPos,endY-1,(startY+1));
			yPos[endY]= '\0';
			float xPosition = atof(xPos);
			float yPosition = atof(yPos);
			fprintf( f, "set label '%s' at %f, %f\n", LOCAL_LABEL, xPosition, yPosition );	// gnuplot: Add Plabel5 to plot
		}
		if (GNUplot_Plabel6!="")
		{
			std::string sLabel = GNUplot_Plabel6;
			int startLoc = sLabel.find("@");
			int endLoc   = sLabel.find(")");
			int cLoc     = endLoc-startLoc -1;
			char *locXY  = new char[cLoc];
			char *LOCAL_LABEL = new char[startLoc];
			sLabel.copy(LOCAL_LABEL,startLoc,0);
			LOCAL_LABEL[startLoc] = '\0';
			sLabel.copy(locXY,endLoc,(startLoc+1));
			
			std::string sXY = locXY;
			int startX = sXY.find("(");
			int startY = sXY.find(",");
			int endY   = sXY.find(")");
			char *xPos = new char[startY+1];
			char *yPos = new char[endY-startY + 1];

			sXY.copy(xPos,(startY-startX-1),(startX+1));
			xPos[(startY-startX)+1]= '\0';
			sXY.copy(yPos,endY-1,(startY+1));
			yPos[endY]= '\0';
			float xPosition = atof(xPos);
			float yPosition = atof(yPos);
			fprintf( f, "set label '%s' at %f, %f\n", LOCAL_LABEL, xPosition, yPosition );	// gnuplot: Add Plabel6 to plot
		}

		if (GNUplot_Xlabel!="")
		{
			fprintf( f, "set xlabel '%s' \n", GNUplot_Xlabel );	// gnuplot: Add label on bottom x axis
		}
		if (GNUplot_Ylabel!="")
		{
			fprintf( f, "set ylabel '%s' \n", GNUplot_Ylabel );	// gnuplot: Add label on left y axis
		}
		if (GNUplot_X2label!="")
		{
			fprintf( f, "set x2label '%s' \n", GNUplot_X2label );	// gnuplot: Add label on top x axis
		}
		if (GNUplot_Y2label!="")
		{
			fprintf( f, "set y2label '%s' \n", GNUplot_Y2label );	// gnuplot: Add label on right y axis
		}
		if (GNUplot_Title!="")
		{
			fprintf( f, "set title '%s' \n", GNUplot_Title );	// gnuplot: Add Graph Title
		}
		fprintf( f, "plot '%s' with lines\n", DataFname );	// gnuplot: plot array with lines (there're other options available) into file
		fprintf( f, "set output\n" );						// gnuplot: close output file
		fclose( f );
		return true;
	} else
		return false;
}


// Uses gnuplot to plot a data array.
// arr[] - data array to plot;
// sz - array size (number of elements);
// PicFname - filename of picture to create;
// bView - view picture immediately.
//		false - create picture file only, don't open it;
//		true  - create picture file and open it
template <class T, class U >
bool GNUplotTemplate( T *xArray, U *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	// Filename constants for data and batch files. Files will be reused and rewritten every time GNUplot is called.
	const char	DataFname[] = "C:/Temp/GNUplotData.txt",
				ScriptFname[] = "C:/Temp/GNUplotScript.txt";

	if ( CreateGNUplotDataFile(xArray, yArray, sz, DataFname)  &&		// if data file is successfully created and
		 CreateGNUplotScriptFile(ScriptFname, PicFname, DataFname) )	// so is batch file
	{
		// create command string for Windows to execute
		std::string str_cmd( cmd );
		str_cmd.append( " " );
		str_cmd.append( ScriptFname );
		system( str_cmd.c_str() );	// ...and execute it.

		if ( bView )
			system( PicFname );	// open created picture with default viewer (as if double-clicking the file)
		
		return true;
	}

	return false;
}

// Define Variants of Templates
void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label, bool gridOn,
						   const char *Plabel1, const char *Plabel2, 
						   const char *Plabel3, const char *Plabel4, 
						   const char *Plabel5, const char *Plabel6)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, X2label, Ylabel, Y2label, gridOn, Plabel1, Plabel2, Plabel3, Plabel4, Plabel5, Plabel6 );
	
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label,bool gridOn, 
						   const char *Plabel1, const char *Plabel2, 
						   const char *Plabel3, const char *Plabel4, 
						   const char *Plabel5)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, X2label, Ylabel, Y2label, gridOn ,Plabel1, Plabel2, Plabel3, Plabel4, Plabel5, "");
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label, bool gridOn,  
						   const char *Plabel1, const char *Plabel2, 
						   const char *Plabel3, const char *Plabel4 )
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, X2label, Ylabel, Y2label, gridOn , Plabel1, Plabel2, Plabel3, Plabel4, "", "" );
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label, bool gridOn,  
						   const char *Plabel1, const char *Plabel2, 
						   const char *Plabel3)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, X2label, Ylabel, Y2label, gridOn, Plabel1, Plabel2, Plabel3, "", "", "" );
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label, bool gridOn, 
						   const char *Plabel1, const char *Plabel2)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, X2label, Ylabel, Y2label, gridOn , Plabel1, Plabel2, "", "", "", "");
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label, bool gridOn,
						   const char *Plabel1)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, X2label, Ylabel, Y2label,gridOn , Plabel1, "", "", "", "", "");
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label, bool gridOn )
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, X2label, Ylabel, Y2label,gridOn ,"", "", "", "", "", "");
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel, bool gridOn,
						   const char *Plabel1,const char *Plabel2,
						   const char *Plabel3,const char *Plabel4,
						   const char *Plabel5,const char *Plabel6)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, "", Ylabel, "",gridOn,Plabel1, Plabel2, Plabel3, Plabel4, Plabel5, Plabel6);
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel,bool gridOn , 
						   const char *Plabel1,const char *Plabel2,
						   const char *Plabel3,const char *Plabel4,
						   const char *Plabel5)  
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, "", Ylabel, "", gridOn, Plabel1, Plabel2, Plabel3, Plabel4, Plabel5, "" );
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel, bool gridOn, 
						   const char *Plabel1,const char *Plabel2,
						   const char *Plabel3,const char *Plabel4)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, "", Ylabel, "", gridOn ,Plabel1, Plabel2, Plabel3, Plabel4, "", "");
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel,bool gridOn, 
						   const char *Plabel1,const char *Plabel2,
						   const char *Plabel3)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, "", Ylabel, "",gridOn, Plabel1, Plabel2, Plabel3, "", "", "" );
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel, bool gridOn,
						   const char *Plabel1,const char *Plabel2)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, "", Ylabel, "", gridOn,Plabel1, Plabel2, "", "", "", "" );
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel, bool gridOn, 
						   const char *Plabel1)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, "", Ylabel, "", gridOn, Plabel1, "", "", "", "", "" );
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel, bool gridOn)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, "", Ylabel, "", gridOn, "", "", "", "", "", "" );
}

bool CreateGNUplotDataFile( float *xArray, float *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}
bool CreateGNUplotDataFile( unsigned int *xArray, float *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}
bool CreateGNUplotDataFile( int *xArray, float *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}
bool CreateGNUplotDataFile( double *xArray, double *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}
bool CreateGNUplotDataFile( unsigned int *xArray, double *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}
bool CreateGNUplotDataFile( int *xArray, double *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}
bool CreateGNUplotDataFile( int *xArray, int *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}
bool CreateGNUplotDataFile( unsigned int *xArray, int *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}

bool CreateGNUplotDataFile( float *yArray, unsigned int sz, const char *fname )
{
	unsigned int *xArray;
	bool aOk;
	xArray = new unsigned int [sz];
	for ( unsigned int i = 0;  i < sz;  i++ )
	{
		xArray[i] = i;
	}
	aOk = CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname );
	delete [] xArray;
	return(aOk);
}
bool CreateGNUplotDataFile( double *yArray, unsigned int sz, const char *fname )
{
	unsigned int *xArray;
	bool aOk;
	xArray = new unsigned int [sz];
	for ( unsigned int i = 0;  i < sz;  i++ )
	{
		xArray[i] = i;
	}
	aOk = CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname );
	delete [] xArray;
	return(aOk);
}
bool CreateGNUplotDataFile( int *yArray, unsigned int sz, const char *fname )
{
	unsigned int *xArray;
	bool aOk;
	xArray = new unsigned int [sz];
	for ( unsigned int i = 0;  i < sz;  i++ )
	{
		xArray[i] = i;
	}
	aOk = CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname );
	delete [] xArray;
	return(aOk);
}

bool GNUplot( float *xArray, float *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	return(GNUplotTemplate(xArray, yArray, sz, PicFname, bView ));
}
bool GNUplot( unsigned int *xArray, float *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	return(GNUplotTemplate(xArray, yArray, sz, PicFname, bView ));
}
bool GNUplot( int *xArray, float *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	return(GNUplotTemplate(xArray, yArray, sz, PicFname, bView ));
}
bool GNUplot( double *xArray, double *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	return(GNUplotTemplate(xArray, yArray, sz, PicFname, bView ));
}
bool GNUplot( unsigned int *xArray, double *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	return(GNUplotTemplate(xArray, yArray, sz, PicFname, bView ));
}
bool GNUplot( int *xArray, double *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	return(GNUplotTemplate(xArray, yArray, sz, PicFname, bView ));
}
bool GNUplot( unsigned int *xArray, int *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	return(GNUplotTemplate(xArray, yArray, sz, PicFname, bView ));
}
bool GNUplot( int *xArray, int *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	return(GNUplotTemplate(xArray, yArray, sz, PicFname, bView ));
}
bool GNUplot( float *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	unsigned int *xArray;
	bool aOk;
	xArray = new unsigned int [sz];
	for ( unsigned int i = 0;  i < sz;  i++ )
	{
		xArray[i] = i;
	}
	aOk = GNUplotTemplate(xArray, yArray, sz, PicFname, bView );
	delete [] xArray;
	return(aOk);
}
bool GNUplot( double *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	unsigned int *xArray;
	bool aOk;
	xArray = new unsigned int [sz];
	for ( unsigned int i = 0;  i < sz;  i++ )
	{
		xArray[i] = i;
	}
	aOk = GNUplotTemplate(xArray, yArray, sz, PicFname, bView );
	delete [] xArray;
	return(aOk);
}
bool GNUplot( int *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	unsigned int *xArray;
	bool aOk;
	xArray = new unsigned int [sz];
	for ( unsigned int i = 0;  i < sz;  i++ )
	{
		xArray[i] = i;
	}
	aOk = GNUplotTemplate(xArray, yArray, sz, PicFname, bView );
	delete [] xArray;
	return(aOk);
}

// Example using GNUplot.

void main()
{
	const unsigned int sz = 4;
	const char *Title;
	const char *Xlabel,*Ylabel, *Label1;
	Title = "Test Title";
	Xlabel = "Sample #";
	Ylabel = "Level (dBm)";
	Label1 = "SFDR = 90 @(4,4)"; 
	bool gridOn = true;
	double arr[sz] = {1.0, 0.3, 0.5, 5.0};	// example array
	double xArr[sz] = {-1.0, -0.3, 0.2, 5.0};	// example array
	SetGNUplotGraphLabels(Title, Xlabel, Ylabel, gridOn, Label1);
	GNUplot( xArr, arr, sz, "C:/Temp/out.gif", true );	// create "C:/Temp/out.gif", don't open it
}
