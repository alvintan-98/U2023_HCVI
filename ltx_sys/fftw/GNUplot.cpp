//#include "StdAfx.h"
#include "mathConstants.h"
#include <dirent.h>

static FILE *gnuPlotPipe = NULL;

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
//const char cmd[] = "GNUplot/bin/pgnuplot";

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
	if ( !f )
		return false;
	else
	{
		for ( unsigned int i = 0;  i < sz;  i++ )
		{
			fprintf( f, "%lf %lf\n", (double) xArray[i],(double) yArray[i] );
		}
		fclose( f );
		return true;
	}
}



// Uses gnuplot to plot a data array.
// arr[] - data array to plot;
// sz - array size (number of elements);
// PicFname - filename of picture to create;
// bView - view picture immediately.
//		false - create picture file only, don't open it;
//		true  - create picture file and open it

template <class T, class U >
bool GNUplotTemplate( T *xArray, U *yArray, U *yArray2, U *yArray3, U *yArray4, U *yArray5, unsigned int sz, unsigned int num_arrays, const char *PicFname, bool bView )
{

	// Filename constants for data and batch files. Files will be reused and rewritten every time GNUplot is called.

//	gnuPlotPipe = popen("/usr/bin/gnuplot -persist", "w" );

	
	bool rftools = false;

	DIR *dp;	
	dp = opendir ("/opt/RFTOOLS");
	if (dp != NULL)
	{
		rftools = true;
	}	
	
	if (!gnuPlotPipe)
	{
		if (rftools)
		gnuPlotPipe = popen("/opt/RFTOOLS/bin/gnuplot", "w" );		
		else
		gnuPlotPipe = popen("/usr/bin/gnuplot", "w" );
	}
//	File *gnuPlotPipe;

	const char *tempDataFileName = "/tmp/GNUplotTempData";
	const char *tempDataFileName2 = "/tmp/GNUplotTempData2";
	const char *tempDataFileName3 = "/tmp/GNUplotTempData3";
	const char *tempDataFileName4 = "/tmp/GNUplotTempData4";
	const char *tempDataFileName5 = "/tmp/GNUplotTempData5";
	bool a0k = false;

	if (num_arrays >= 1)
		a0k = CreateGNUplotDataFile(xArray, yArray, sz, tempDataFileName);		
	if (num_arrays >= 2)
		a0k = CreateGNUplotDataFile(xArray, yArray2, sz, tempDataFileName2);
	if (num_arrays >= 3)
		a0k = CreateGNUplotDataFile(xArray, yArray3, sz, tempDataFileName3);
	if (num_arrays >= 4)
		a0k = CreateGNUplotDataFile(xArray, yArray4, sz, tempDataFileName4);
	if (num_arrays >= 5)
		a0k = CreateGNUplotDataFile(xArray, yArray5, sz, tempDataFileName5);

	if (a0k)	// if all the tempDataFiles are created successfully....																					// so is batch file
	{
		if ( gnuPlotPipe )
		{
			if (bView)
			{
				fprintf( gnuPlotPipe, "set terminal jpeg medium size 640,480 ; " );	// gnuplot: set terminal type to gif with canvas size of 1024x768 pixels
				fprintf( gnuPlotPipe, "set output '%s' ; ", PicFname );		// gnuplot: open output file
				//printf("jpeg image\n");
			}
			else
				if (rftools)
					fprintf( gnuPlotPipe, "set terminal wxt ; " ); // wxt is a better terminal with control functions
				else
					fprintf( gnuPlotPipe, "set terminal X11 ; " ); // wxt is a better terminal with control functions
					// gnuplot: set terminal type to gif with canvas size of 1024x768 pixels

			if (GNUplot_Showgrid)
			{
				fprintf( gnuPlotPipe, "set grid; ");	// gnuplot: Add grid
			}
			if (strcmp(GNUplot_Plabel1,"")!= 0)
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
				fprintf( gnuPlotPipe, "set label '%s' at %f, %f ; ", LOCAL_LABEL, xPosition, yPosition );	// gnuplot: Add Plabel1 to plot

				//delete xPos;
				//delete yPos;
				//delete LOCAL_LABEL;
				//delete []locXY;

			}
			if (strcmp(GNUplot_Plabel2,"")!= 0)
			{
				std::string sLabel = GNUplot_Plabel2;
				int startLoc = sLabel.find("@");
				int endLoc   = sLabel.find(")");
				int cLoc     = endLoc-startLoc -1;
				char *locXY  = new char[cLoc];
				char *LOCAL_LABEL2 = new char[startLoc];
				sLabel.copy(LOCAL_LABEL2,startLoc,0);
				LOCAL_LABEL2[startLoc] = '\0';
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
				fprintf( gnuPlotPipe, "set label '%s' at %f, %f ; ", LOCAL_LABEL2, xPosition, yPosition );	// gnuplot: Add Plabel2 to plot
			}
			if (strcmp(GNUplot_Plabel3,"")!= 0)
			{
				std::string sLabel = GNUplot_Plabel3;
				int startLoc = sLabel.find("@");
				int endLoc   = sLabel.find(")");
				int cLoc     = endLoc-startLoc -1;
				char *locXY  = new char[cLoc];
				char *LOCAL_LABEL3 = new char[startLoc];
				sLabel.copy(LOCAL_LABEL3,startLoc,0);
				LOCAL_LABEL3[startLoc] = '\0';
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
				fprintf( gnuPlotPipe, "set label '%s' at %f, %f ; ", LOCAL_LABEL3, xPosition, yPosition );	// gnuplot: Add Plabel3 to plot
			}
			if (strcmp(GNUplot_Plabel4,"")!= 0)
			{
				std::string sLabel = GNUplot_Plabel4;
				int startLoc = sLabel.find("@");
				int endLoc   = sLabel.find(")");
				int cLoc     = endLoc-startLoc -1;
				char *locXY  = new char[cLoc];
				char *LOCAL_LABEL4 = new char[startLoc];
				sLabel.copy(LOCAL_LABEL4,startLoc,0);
				LOCAL_LABEL4[startLoc] = '\0';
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
				fprintf( gnuPlotPipe, "set label '%s' at %f, %f ; ", LOCAL_LABEL4, xPosition, yPosition );	// gnuplot: Add Plabel4 to plot
			}
			if (strcmp(GNUplot_Plabel5,"")!= 0)
			{
				std::string sLabel = GNUplot_Plabel5;
				int startLoc = sLabel.find("@");
				int endLoc   = sLabel.find(")");
				int cLoc     = endLoc-startLoc -1;
				char *locXY  = new char[cLoc];
				char *LOCAL_LABEL5 = new char[startLoc];
				sLabel.copy(LOCAL_LABEL5,startLoc,0);
				LOCAL_LABEL5[startLoc] = '\0';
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
				fprintf( gnuPlotPipe, "set label '%s' at %f, %f ; ", LOCAL_LABEL5, xPosition, yPosition );	// gnuplot: Add Plabel5 to plot
			}
			if (strcmp(GNUplot_Plabel6,"")!= 0)
			{
				std::string sLabel = GNUplot_Plabel6;
				int startLoc = sLabel.find("@");
				int endLoc   = sLabel.find(")");
				int cLoc     = endLoc-startLoc -1;
				char *locXY  = new char[cLoc];
				char *LOCAL_LABEL6 = new char[startLoc];
				sLabel.copy(LOCAL_LABEL6,startLoc,0);
				LOCAL_LABEL6[startLoc] = '\0';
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
				fprintf( gnuPlotPipe, "set label '%s' at %f, %f ; ", LOCAL_LABEL6, xPosition, yPosition );	// gnuplot: Add Plabel6 to plot
			}

			if (strcmp(GNUplot_Xlabel,"")!= 0)
			{
				fprintf( gnuPlotPipe, "set xlabel '%s' ; ", GNUplot_Xlabel );	// gnuplot: Add label on bottom x axis
			}
			if (strcmp(GNUplot_Ylabel,"")!= 0)
			{
				fprintf( gnuPlotPipe, "set ylabel '%s' ; ", GNUplot_Ylabel );	// gnuplot: Add label on left y axis
			}
			if (strcmp(GNUplot_X2label,"")!= 0)
			{
				fprintf( gnuPlotPipe, "set x2label '%s' ; ", GNUplot_X2label );	// gnuplot: Add label on top x axis
			}
			if (strcmp(GNUplot_Y2label,"")!= 0)
			{
				fprintf( gnuPlotPipe, "set y2label '%s' ; ", GNUplot_Y2label );	// gnuplot: Add label on right y axis
			}
			if (strcmp(GNUplot_Title,"")!= 0)
			{
				fprintf( gnuPlotPipe, "set title '%s' ; ", GNUplot_Title );	// gnuplot: Add Graph Title
			}


			switch (num_arrays)
			{
			case 1:
				fprintf( gnuPlotPipe, "plot '%s' with lines\n", tempDataFileName );
				break;	
			case 2:
				fprintf( gnuPlotPipe, "plot '%s' with lines, '%s' with lines\n", tempDataFileName, tempDataFileName2 );
				break;	
			case 3:
				fprintf( gnuPlotPipe, "plot '%s' with lines, '%s' with lines, '%s' with lines\n", tempDataFileName, tempDataFileName2, tempDataFileName3);
				break;	
			case 4:
				fprintf( gnuPlotPipe, "plot '%s' with lines, '%s' with lines, '%s' with lines, '%s' with lines\n", tempDataFileName, tempDataFileName2, tempDataFileName3, tempDataFileName4);
				break;	
			case 5:
				fprintf( gnuPlotPipe, "plot '%s' with lines, '%s' with lines, '%s' with lines, '%s' with lines, '%s' with lines\n", tempDataFileName, tempDataFileName2, tempDataFileName3, tempDataFileName4, tempDataFileName5 );
				break;	
			}
			
			fflush(gnuPlotPipe);
				
		}
		else
		{
			printf("no GNUplot pipe\n");
			return false;
		}
	}
	else
	{
		printf("no dataFile\n");
		return false;
		
	}

	return true;
}

template <class T, class U >
bool GNUplotxyTemplate( T *xArray, U *yArray, T *xArray2, U *yArray2, T *xArray3, U *yArray3,  T *xArray4, U *yArray4,  T *xArray5, U *yArray5, unsigned int sz, unsigned int num_arrays, const char *PicFname, bool bView )
{

	// Filename constants for data and batch files. Files will be reused and rewritten every time GNUplot is called.

//	gnuPlotPipe = popen("/usr/bin/gnuplot -persist", "w" );

	
	bool rftools = false;

	DIR *dp;	
	dp = opendir ("/opt/RFTOOLS");
	if (dp != NULL)
	{
		rftools = true;
	}	
	
	if (!gnuPlotPipe)
	{
		if (rftools)
		gnuPlotPipe = popen("/opt/RFTOOLS/bin/gnuplot", "w" );		
		else
		gnuPlotPipe = popen("/usr/bin/gnuplot", "w" );
	}
//	File *gnuPlotPipe;

	const char *tempDataFileName = "/tmp/GNUplotTempData";
	const char *tempDataFileName2 = "/tmp/GNUplotTempData2";
	const char *tempDataFileName3 = "/tmp/GNUplotTempData3";
	const char *tempDataFileName4 = "/tmp/GNUplotTempData4";
	const char *tempDataFileName5 = "/tmp/GNUplotTempData5";
	bool a0k = false;

	if (num_arrays >= 1)
		a0k = CreateGNUplotDataFile(xArray, yArray, sz, tempDataFileName);		
	if (num_arrays >= 2)
		a0k = CreateGNUplotDataFile(xArray2, yArray2, sz, tempDataFileName2);
	if (num_arrays >= 3)
		a0k = CreateGNUplotDataFile(xArray3, yArray3, sz, tempDataFileName3);
	if (num_arrays >= 4)
		a0k = CreateGNUplotDataFile(xArray4, yArray4, sz, tempDataFileName4);
	if (num_arrays >= 5)
		a0k = CreateGNUplotDataFile(xArray5, yArray5, sz, tempDataFileName5);

	if (a0k)	// if all the tempDataFiles are created successfully....																					// so is batch file
	{
		if ( gnuPlotPipe )
		{
			if (bView)
			{
				fprintf( gnuPlotPipe, "set terminal jpeg medium size 640,480 ; " );	// gnuplot: set terminal type to gif with canvas size of 1024x768 pixels
				fprintf( gnuPlotPipe, "set output '%s' ; ", PicFname );		// gnuplot: open output file
				//printf("jpeg image\n");
			}
			else
				if (rftools)
					fprintf( gnuPlotPipe, "set terminal wxt ; " ); // wxt is a better terminal with control functions
				else
					fprintf( gnuPlotPipe, "set terminal X11 ; " ); // wxt is a better terminal with control functions
					// gnuplot: set terminal type to gif with canvas size of 1024x768 pixels

			if (GNUplot_Showgrid)
			{
				fprintf( gnuPlotPipe, "set grid; ");	// gnuplot: Add grid
			}
			if (strcmp(GNUplot_Plabel1,"")!= 0)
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
				fprintf( gnuPlotPipe, "set label '%s' at %f, %f ; ", LOCAL_LABEL, xPosition, yPosition );	// gnuplot: Add Plabel1 to plot

				//delete xPos;
				//delete yPos;
				//delete LOCAL_LABEL;
				//delete []locXY;

			}
			if (strcmp(GNUplot_Plabel2,"")!= 0)
			{
				std::string sLabel = GNUplot_Plabel2;
				int startLoc = sLabel.find("@");
				int endLoc   = sLabel.find(")");
				int cLoc     = endLoc-startLoc -1;
				char *locXY  = new char[cLoc];
				char *LOCAL_LABEL2 = new char[startLoc];
				sLabel.copy(LOCAL_LABEL2,startLoc,0);
				LOCAL_LABEL2[startLoc] = '\0';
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
				fprintf( gnuPlotPipe, "set label '%s' at %f, %f ; ", LOCAL_LABEL2, xPosition, yPosition );	// gnuplot: Add Plabel2 to plot
			}
			if (strcmp(GNUplot_Plabel3,"")!= 0)
			{
				std::string sLabel = GNUplot_Plabel3;
				int startLoc = sLabel.find("@");
				int endLoc   = sLabel.find(")");
				int cLoc     = endLoc-startLoc -1;
				char *locXY  = new char[cLoc];
				char *LOCAL_LABEL3 = new char[startLoc];
				sLabel.copy(LOCAL_LABEL3,startLoc,0);
				LOCAL_LABEL3[startLoc] = '\0';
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
				fprintf( gnuPlotPipe, "set label '%s' at %f, %f ; ", LOCAL_LABEL3, xPosition, yPosition );	// gnuplot: Add Plabel3 to plot
			}
			if (strcmp(GNUplot_Plabel4,"")!= 0)
			{
				std::string sLabel = GNUplot_Plabel4;
				int startLoc = sLabel.find("@");
				int endLoc   = sLabel.find(")");
				int cLoc     = endLoc-startLoc -1;
				char *locXY  = new char[cLoc];
				char *LOCAL_LABEL4 = new char[startLoc];
				sLabel.copy(LOCAL_LABEL4,startLoc,0);
				LOCAL_LABEL4[startLoc] = '\0';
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
				fprintf( gnuPlotPipe, "set label '%s' at %f, %f ; ", LOCAL_LABEL4, xPosition, yPosition );	// gnuplot: Add Plabel4 to plot
			}
			if (strcmp(GNUplot_Plabel5,"")!= 0)
			{
				std::string sLabel = GNUplot_Plabel5;
				int startLoc = sLabel.find("@");
				int endLoc   = sLabel.find(")");
				int cLoc     = endLoc-startLoc -1;
				char *locXY  = new char[cLoc];
				char *LOCAL_LABEL5 = new char[startLoc];
				sLabel.copy(LOCAL_LABEL5,startLoc,0);
				LOCAL_LABEL5[startLoc] = '\0';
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
				fprintf( gnuPlotPipe, "set label '%s' at %f, %f ; ", LOCAL_LABEL5, xPosition, yPosition );	// gnuplot: Add Plabel5 to plot
			}
			if (strcmp(GNUplot_Plabel6,"")!= 0)
			{
				std::string sLabel = GNUplot_Plabel6;
				int startLoc = sLabel.find("@");
				int endLoc   = sLabel.find(")");
				int cLoc     = endLoc-startLoc -1;
				char *locXY  = new char[cLoc];
				char *LOCAL_LABEL6 = new char[startLoc];
				sLabel.copy(LOCAL_LABEL6,startLoc,0);
				LOCAL_LABEL6[startLoc] = '\0';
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
				fprintf( gnuPlotPipe, "set label '%s' at %f, %f ; ", LOCAL_LABEL6, xPosition, yPosition );	// gnuplot: Add Plabel6 to plot
			}

			if (strcmp(GNUplot_Xlabel,"")!= 0)
			{
				fprintf( gnuPlotPipe, "set xlabel '%s' ; ", GNUplot_Xlabel );	// gnuplot: Add label on bottom x axis
			}
			if (strcmp(GNUplot_Ylabel,"")!= 0)
			{
				fprintf( gnuPlotPipe, "set ylabel '%s' ; ", GNUplot_Ylabel );	// gnuplot: Add label on left y axis
			}
			if (strcmp(GNUplot_X2label,"")!= 0)
			{
				fprintf( gnuPlotPipe, "set x2label '%s' ; ", GNUplot_X2label );	// gnuplot: Add label on top x axis
			}
			if (strcmp(GNUplot_Y2label,"")!= 0)
			{
				fprintf( gnuPlotPipe, "set y2label '%s' ; ", GNUplot_Y2label );	// gnuplot: Add label on right y axis
			}
			if (strcmp(GNUplot_Title,"")!= 0)
			{
				fprintf( gnuPlotPipe, "set title '%s' ; ", GNUplot_Title );	// gnuplot: Add Graph Title
			}


			switch (num_arrays)
			{
			case 1:
				fprintf( gnuPlotPipe, "plot '%s' with lines\n", tempDataFileName );
				break;	
			case 2:
				fprintf( gnuPlotPipe, "plot '%s' with lines, '%s' with lines\n", tempDataFileName, tempDataFileName2 );
				break;	
			case 3:
				fprintf( gnuPlotPipe, "plot '%s' with lines, '%s' with lines, '%s' with lines\n", tempDataFileName, tempDataFileName2, tempDataFileName3);
				break;	
			case 4:
				fprintf( gnuPlotPipe, "plot '%s' with lines, '%s' with lines, '%s' with lines, '%s' with lines\n", tempDataFileName, tempDataFileName2, tempDataFileName3, tempDataFileName4);
				break;	
			case 5:
				fprintf( gnuPlotPipe, "plot '%s' with lines, '%s' with lines, '%s' with lines, '%s' with lines, '%s' with lines\n", tempDataFileName, tempDataFileName2, tempDataFileName3, tempDataFileName4, tempDataFileName5 );
				break;	
			}
			
			fflush(gnuPlotPipe);
				
		}
		else
		{
			printf("no GNUplot pipe\n");
			return false;
		}
	}
	else
	{
		printf("no dataFile\n");
		return false;
		
	}

	return true;
}



// Define Variants of Templates
bool CloseGNUplot()
{
    const char *tempDataFileName = "/tmp/GNUplotTempData";
    const char *tempDataFileName2 = "/tmp/GNUplotTempData2";
    const char *tempDataFileName3 = "/tmp/GNUplotTempData3";
    const char *tempDataFileName4 = "/tmp/GNUplotTempData4";
    const char *tempDataFileName5 = "/tmp/GNUplotTempData5";
    bool a0k = false;    
	if (gnuPlotPipe)
	{
		fclose( gnuPlotPipe );
		a0k = true;
	}
	RemoveGNUplotDataFile(tempDataFileName);							
	RemoveGNUplotDataFile(tempDataFileName2);							
	RemoveGNUplotDataFile(tempDataFileName3);							
	RemoveGNUplotDataFile(tempDataFileName4);							
	RemoveGNUplotDataFile(tempDataFileName5);							
	return(a0k);
}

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
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, X2label, Ylabel, Y2label, gridOn ,Plabel1, Plabel2, Plabel3, Plabel4, Plabel5, (const char*)"");
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label, bool gridOn,  
						   const char *Plabel1, const char *Plabel2, 
						   const char *Plabel3, const char *Plabel4 )
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, X2label, Ylabel, Y2label, gridOn , Plabel1, Plabel2, Plabel3, Plabel4, (const char*)"", (const char*)"" );
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label, bool gridOn,  
						   const char *Plabel1, const char *Plabel2, 
						   const char *Plabel3)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, X2label, Ylabel, Y2label, gridOn, Plabel1, Plabel2, Plabel3, (const char*)"", (const char*)"", (const char*)"" );
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label, bool gridOn, 
						   const char *Plabel1, const char *Plabel2)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, X2label, Ylabel, Y2label, gridOn , Plabel1, Plabel2, (const char*)"", (const char*)"", (const char*)"", (const char*)"");
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label, bool gridOn,
						   const char *Plabel1)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, X2label, Ylabel, Y2label,gridOn , Plabel1, (const char*)"", (const char*)"", (const char*)"", (const char*)"", (const char*)"");
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label, bool gridOn )
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, X2label, Ylabel, Y2label,gridOn , (const char*)"", (const char*)"", (const char*)"", (const char*)"", (const char*)"", (const char*)"");
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel, bool gridOn,
						   const char *Plabel1, const char *Plabel2,
						   const char *Plabel3, const char *Plabel4,
						   const char *Plabel5, const char *Plabel6)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, (const char*)"", Ylabel, (const char*)"",gridOn,Plabel1, Plabel2, Plabel3, Plabel4, Plabel5, Plabel6);
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel,bool gridOn , 
						   const char *Plabel1, const char *Plabel2,
						   const char *Plabel3, const char *Plabel4,
						   const char *Plabel5)  
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, (const char*)"", Ylabel, (const char*)"", gridOn, Plabel1, Plabel2, Plabel3, Plabel4, Plabel5, (const char*)"" );
}																						// so is batch file


void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel, bool gridOn, 
						   const char *Plabel1, const char *Plabel2,
						   const char *Plabel3, const char *Plabel4)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, (const char*)"", Ylabel, (const char*)"", gridOn ,Plabel1, Plabel2, Plabel3, Plabel4, (const char*)"", (const char*)"");
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel,bool gridOn, 
						   const char *Plabel1, const char *Plabel2,
						   const char *Plabel3)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, (const char*)"", Ylabel, (const char*)"",gridOn, Plabel1, Plabel2, Plabel3, (const char*)"", (const char*)"", (const char*)"" );
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel, bool gridOn,
						   const char *Plabel1, const char *Plabel2)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, (const char*)"", Ylabel, (const char*)"", gridOn,Plabel1, Plabel2, (const char*)"", (const char*)"", (const char*)"", (const char*)"" );
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel, bool gridOn, 
						   const char *Plabel1)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, (const char*)"", Ylabel, (const char*)"", gridOn, Plabel1, (const char*)"", (const char*)"", (const char*)"", (const char*)"", (const char*)"" );
}

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel, bool gridOn)
{
	SetGNUplotGraphLabelsTemplate(Title, Xlabel, (const char*)"", Ylabel, (const char*)"", gridOn, (const char*)"", (const char*)"", (const char*)"", (const char*)"", (const char*)"", (const char*)"" );
}

bool CreateGNUplotDataFile( float *xArray, float *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}
bool CreateGNUplotDataFile( float *xArray, int *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}
bool CreateGNUplotDataFile( float *xArray, unsigned int *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}

bool CreateGNUplotDataFile( float *xArray, double *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}


bool CreateGNUplotDataFile( unsigned int *xArray, float *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}
bool CreateGNUplotDataFile( unsigned int *xArray, double *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}
bool CreateGNUplotDataFile( unsigned int *xArray, int *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}
bool CreateGNUplotDataFile( unsigned int *xArray, unsigned int *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}

bool CreateGNUplotDataFile( int *xArray, float *yArray, unsigned int sz, const char *fname )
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

bool CreateGNUplotDataFile( int *xArray, unsigned int *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}

bool CreateGNUplotDataFile( double *xArray, double *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}
bool CreateGNUplotDataFile( double *xArray, int *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}
bool CreateGNUplotDataFile( double *xArray, float *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}
bool CreateGNUplotDataFile( double *xArray, unsigned int *yArray, unsigned int sz, const char *fname )
{
	return(CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname ));
}


bool RemoveGNUplotDataFile( const char *fname )
{
	bool a0k;
	FILE *fp = fopen("fname","r");
	if( fp ) {
	// exists
	fclose(fp);
	remove(fname);	// cleanup tempData File
	a0k = true;
	} 
	else 
	{
	a0k = false;
	}	
	return(a0k);
}


bool CreateGNUplotDataFile( float *yArray, unsigned int sz, const char *fname )
{
	unsigned int *xArray;
	bool a0k;
	xArray = new unsigned int [sz];
	for ( unsigned int i = 0;  i < sz;  i++ )
	{
		xArray[i] = i;
	}
	a0k = CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname );
	delete [] xArray;
	return(a0k);
}
bool CreateGNUplotDataFile( double *yArray, unsigned int sz, const char *fname )
{
	unsigned int *xArray;
	bool a0k;
	xArray = new unsigned int [sz];
	for ( unsigned int i = 0;  i < sz;  i++ )
	{
		xArray[i] = i;
	}
	a0k = CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname );
	delete [] xArray;
	return(a0k);
}
bool CreateGNUplotDataFile( int *yArray, unsigned int sz, const char *fname )
{
	unsigned int *xArray;
	bool a0k;
	xArray = new unsigned int [sz];
	for ( unsigned int i = 0;  i < sz;  i++ )
	{
		xArray[i] = i;
	}
	a0k = CreateGNUplotDataFileTemplate(xArray, yArray, sz, fname );
	delete [] xArray;
	return(a0k);
}

bool GNUplot( float *xArray, float *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	float *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( float *xArray, float *yArray, float *yArray2, unsigned int sz, const char *PicFname, bool bView )
{
	float *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( float *xArray, float *yArray, float *yArray2, float *yArray3, unsigned int sz, const char *PicFname, bool bView )
{
	float *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( float *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz, const char *PicFname, bool bView )
{
	float *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( float *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	unsigned int numArrays  = 5;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}


bool GNUplot( unsigned int *xArray, float *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	float *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, float *yArray, float *yArray2, unsigned int sz, const char *PicFname, bool bView )
{
	float *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, float *yArray, float *yArray2, float *yArray3, unsigned int sz, const char *PicFname, bool bView )
{
	float *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz, const char *PicFname, bool bView )
{
	float *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	unsigned int numArrays  = 5;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( int *xArray, float *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	float *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, float *yArray, float *yArray2, unsigned int sz, const char *PicFname, bool bView )
{
	float *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, float *yArray, float *yArray2, float *yArray3, unsigned int sz, const char *PicFname, bool bView )
{
	float *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz, const char *PicFname, bool bView )
{
	float *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	unsigned int numArrays  = 5;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( double *xArray, double *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	double *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( double *xArray, double *yArray, double *yArray2, unsigned int sz, const char *PicFname, bool bView )
{
	double *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( double *xArray, double *yArray, double *yArray2, double *yArray3, unsigned int sz, const char *PicFname, bool bView )
{
	double *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( double *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz, const char *PicFname, bool bView )
{
	double *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( double *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	unsigned int numArrays  = 5;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( unsigned int *xArray, double *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	double *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, double *yArray, double *yArray2, unsigned int sz, const char *PicFname, bool bView )
{
	double *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, double *yArray, double *yArray2, double *yArray3, unsigned int sz, const char *PicFname, bool bView )
{
	double *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz, const char *PicFname, bool bView )
{
	double *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	unsigned int numArrays  = 5;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, double *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	double *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, double *yArray, double *yArray2, unsigned int sz, const char *PicFname, bool bView )
{
	double *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, double *yArray, double *yArray2, double *yArray3, unsigned int sz, const char *PicFname, bool bView )
{
	double *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz, const char *PicFname, bool bView )
{
	double *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	unsigned int numArrays  = 5;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, int *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	int *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, int *yArray, int *yArray2, unsigned int sz, const char *PicFname, bool bView )
{
	int *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, int *yArray, int *yArray2, int *yArray3, unsigned int sz, const char *PicFname, bool bView )
{
	int *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz, const char *PicFname, bool bView )
{
	int *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	unsigned int numArrays  = 5;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, int *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	int *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, int *yArray, int *yArray2, unsigned int sz, const char *PicFname, bool bView )
{
	int *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, int *yArray, int *yArray2, int *yArray3, unsigned int sz, const char *PicFname, bool bView )
{
	int *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz, const char *PicFname, bool bView )
{
	int *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	unsigned int numArrays  = 5;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( int *xArray, int *yArray, unsigned int sz )
{
	int *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( int *xArray, int *yArray, int *yArray2, unsigned int sz)
{
	int *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, int *yArray, int *yArray2, int *yArray3, unsigned int sz)
{
	int *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz)
{
	int *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz)
{
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}


bool GNUplot(unsigned int *xArray, int *yArray, unsigned int sz )
{
	int *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot(unsigned int *xArray, int *yArray, int *yArray2, unsigned int sz)
{
	int *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot(unsigned int *xArray, int *yArray, int *yArray2, int *yArray3, unsigned int sz)
{
	int *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot(unsigned int *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz)
{
	int *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot(unsigned int *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz)
{
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}


bool GNUplot( float *xArray, int *yArray, unsigned int sz )
{
	int *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( float *xArray, int *yArray, int *yArray2, unsigned int sz)
{
	int *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( float *xArray, int *yArray, int *yArray2, int *yArray3, unsigned int sz)
{
	int *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( float *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz)
{
	int *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( float *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz)
{
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}


bool GNUplot( double *xArray, int *yArray, unsigned int sz )
{
	int *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( double *xArray, int *yArray, int *yArray2, unsigned int sz)
{
	int *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( double *xArray, int *yArray, int *yArray2, int *yArray3, unsigned int sz)
{
	int *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( double *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz)
{
	int *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( double *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz)
{
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}



bool GNUplot( double *xArray, unsigned int *yArray, unsigned int sz )
{
	unsigned int *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( double *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int sz)
{
	unsigned int *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( double *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int sz)
{
	unsigned int *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( double *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int *yArray4, unsigned int sz)
{
	unsigned int *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( double *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int *yArray4, unsigned int *yArray5, unsigned int sz)
{
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( float *xArray, unsigned int *yArray, unsigned int sz )
{
	unsigned int *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( float *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int sz)
{
	unsigned int *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( float *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int sz)
{
	unsigned int *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( float *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int *yArray4, unsigned int sz)
{
	unsigned int *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( float *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int *yArray4, unsigned int *yArray5, unsigned int sz)
{
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( int *xArray, unsigned int *yArray, unsigned int sz )
{
	unsigned int *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( int *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int sz)
{
	unsigned int *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int sz)
{
	unsigned int *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int *yArray4, unsigned int sz)
{
	unsigned int *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int *yArray4, unsigned int *yArray5, unsigned int sz)
{
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( unsigned int *xArray, unsigned int *yArray, unsigned int sz )
{
	unsigned int *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( unsigned int *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int sz)
{
	unsigned int *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int sz)
{
	unsigned int *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int *yArray4, unsigned int sz)
{
	unsigned int *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int *yArray4, unsigned int *yArray5, unsigned int sz)
{
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( unsigned int *xArray, float *yArray, unsigned int sz )
{
	float *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( unsigned int *xArray, float *yArray, float *yArray2, unsigned int sz)
{
	float  *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, float *yArray, float *yArray2, float *yArray3, unsigned int sz)
{
	float *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz)
{
	float *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz)
{
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}


bool GNUplot( int *xArray, float *yArray, unsigned int sz )
{
	float *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( int *xArray, float *yArray, float *yArray2, unsigned int sz)
{
	float  *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, float *yArray, float *yArray2, float *yArray3, unsigned int sz)
{
	float  *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz)
{
	float *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz)
{
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}


bool GNUplot( float *xArray, float *yArray, unsigned int sz )
{
	float  *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( float *xArray, float *yArray, float *yArray2, unsigned int sz)
{
	float  *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( float *xArray, float *yArray, float *yArray2, float *yArray3, unsigned int sz)
{
	float *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( float *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz)
{
	float  *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( float *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz)
{
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( double *xArray, float *yArray, unsigned int sz )
{
	float  *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( double *xArray, float *yArray, float *yArray2, unsigned int sz)
{
	float  *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( double *xArray, float *yArray, float *yArray2, float *yArray3, unsigned int sz)
{
	float  *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( double *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz)
{
	float  *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( double *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz)
{
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}


bool GNUplot( double *xArray, double *yArray, unsigned int sz )
{
	double  *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( double *xArray, double *yArray, double *yArray2, unsigned int sz)
{
	double  *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( double *xArray, double *yArray, double *yArray2, double *yArray3, unsigned int sz)
{
	double  *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( double *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz)
{
	double  *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( double *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz)
{
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}


bool GNUplot( int *xArray, double *yArray, unsigned int sz )
{
	double  *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( int *xArray, double *yArray, double *yArray2, unsigned int sz)
{
	double  *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, double *yArray, double *yArray2, double *yArray3, unsigned int sz)
{
	double  *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz)
{
	double  *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( int  *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz)
{
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}


bool GNUplot( unsigned int *xArray, double *yArray, unsigned int sz )
{
	double  *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( unsigned int *xArray, double *yArray, double *yArray2, unsigned int sz)
{
	double  *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, double *yArray, double *yArray2, double *yArray3, unsigned int sz)
{
	double  *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz)
{
	double *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( unsigned int  *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz)
{
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}


bool GNUplot( float *xArray, double *yArray, unsigned int sz )
{
	double  *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot( float *xArray, double *yArray, double *yArray2, unsigned int sz)
{
	double  *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( float *xArray, double *yArray, double *yArray2, double *yArray3, unsigned int sz)
{
	double *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( float *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz)
{
	double  *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot( float *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz)
{
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/xyPlot.jpeg";
	bool bView = false;
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}


// These functions can't pass multiple y plots because the prototype functions would have two meanings when two arrays are passed 
bool GNUplot( float *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	unsigned int *xArray;
	bool a0k;
	float *yArray2, *yArray3, *yArray4, *yArray5;
	unsigned int numArrays = 1;
	xArray = new unsigned int [sz];
	for ( unsigned int i = 0;  i < sz;  i++ )
	{
		xArray[i] = i;
	}
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot( double *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	unsigned int numArrays = 1;
	unsigned int *xArray;
	bool a0k;
	double *yArray2, *yArray3, *yArray4, *yArray5;
	xArray = new unsigned int [sz];
	for ( unsigned int i = 0;  i < sz;  i++ )
	{
		xArray[i] = i;
	}
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot( int *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	unsigned int numArrays = 1;
	unsigned int *xArray;
	bool a0k;
	int *yArray2, *yArray3, *yArray4, *yArray5;
	xArray = new unsigned int [sz];
	for ( unsigned int i = 0;  i < sz;  i++ )
	{
		xArray[i] = i;
	}
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}


bool GNUplot_dBm(double *yArray, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	double *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	double impedance = 50.0;
	unsigned int numArrays = 1;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new double [sz/2];
	dBmArray = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, dataSampleRate/double(sz) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	return(a0k);
}


bool GNUplot_dBm(double *yArray, double *yArray2, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	double *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	double impedance = 50.0;
	unsigned int numArrays = 2;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new double [sz/2];
	dBmArray = new double [sz/2];
	dBmArray2 = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, dataSampleRate/double(sz) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	return(a0k);
}


bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	double *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	double impedance = 50.0;
	unsigned int numArrays = 3;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new double [sz/2];
	dBmArray = new double [sz/2];
	dBmArray2 = new double [sz/2];
	dBmArray3 = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, dataSampleRate/double(sz) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	return(a0k);
}


bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	double *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	double impedance = 50.0;
	unsigned int numArrays = 4;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new double [sz/2];
	dBmArray = new double [sz/2];
	dBmArray2 = new double [sz/2];
	dBmArray3 = new double [sz/2];
	dBmArray4 = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, dataSampleRate/double(sz) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	LogdBm ((int) sz, impedance, yArray4 ,dBmArray4);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	delete [] dBmArray4;
	return(a0k);
}


bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	double *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	double impedance = 50.0;
	unsigned int numArrays = 5;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new double [sz/2];
	dBmArray = new double [sz/2];
	dBmArray2 = new double [sz/2];
	dBmArray3 = new double [sz/2];
	dBmArray4 = new double [sz/2];
	dBmArray5 = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, dataSampleRate/double(sz) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	LogdBm ((int) sz, impedance, yArray4 ,dBmArray4);
	LogdBm ((int) sz, impedance, yArray5 ,dBmArray5);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	delete [] dBmArray4;
	delete [] dBmArray5;
	return(a0k);
}


bool GNUplot_dBm(double *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	double impedance = 50.0;
	unsigned int numArrays = 1;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	return(a0k);
}


bool GNUplot_dBm(double *yArray, double *yArray2, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	double impedance = 50.0;
	unsigned int numArrays = 2;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new double [sz/2];
	dBmArray2 = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray);
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	return(a0k);
}


bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	double impedance = 50.0;
	unsigned int numArrays = 3;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new double [sz/2];
	dBmArray2 = new double [sz/2];
	dBmArray3 = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	return(a0k);
}


bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	double impedance = 50.0;
	unsigned int numArrays = 4;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new double [sz/2];
	dBmArray2 = new double [sz/2];
	dBmArray3 = new double [sz/2];
	dBmArray4 = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	LogdBm ((int) sz, impedance, yArray4 ,dBmArray4);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	delete [] dBmArray4;
	return(a0k);
}


bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	double impedance = 50.0;
	unsigned int numArrays = 5;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new double [sz/2];
	dBmArray2 = new double [sz/2];
	dBmArray3 = new double [sz/2];
	dBmArray4 = new double [sz/2];
	dBmArray5 = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	LogdBm ((int) sz, impedance, yArray4 ,dBmArray4);
	LogdBm ((int) sz, impedance, yArray5 ,dBmArray5);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	delete [] dBmArray4;
	delete [] dBmArray5;
	return(a0k);
}

bool GNUplot_dBm(double *yArray, unsigned int sz, double dataSampleRate )
{
	double *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double impedance = 50.0;
	unsigned int numArrays = 1;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new double [sz/2];
	dBmArray = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, dataSampleRate/double(sz) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	return(a0k);
}


bool GNUplot_dBm(double *yArray, double *yArray2, unsigned int sz, double dataSampleRate )
{
	double *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double impedance = 50.0;
	unsigned int numArrays = 2;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new double [sz/2];
	dBmArray = new double [sz/2];
	dBmArray2 = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, dataSampleRate/double(sz) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	return(a0k);
}


bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, unsigned int sz, double dataSampleRate )
{
	double *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double impedance = 50.0;
	unsigned int numArrays = 3;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new double [sz/2];
	dBmArray = new double [sz/2];
	dBmArray2 = new double [sz/2];
	dBmArray3 = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, dataSampleRate/double(sz) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	return(a0k);
}


bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz, double dataSampleRate )
{
	double *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double impedance = 50.0;
	unsigned int numArrays = 4;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new double [sz/2];
	dBmArray = new double [sz/2];
	dBmArray2 = new double [sz/2];
	dBmArray3 = new double [sz/2];
	dBmArray4 = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, dataSampleRate/double(sz) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	LogdBm ((int) sz, impedance, yArray4 ,dBmArray4);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	delete [] dBmArray4;
	return(a0k);
}


bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz, double dataSampleRate )
{
	double *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double impedance = 50.0;
	unsigned int numArrays = 5;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new double [sz/2];
	dBmArray = new double [sz/2];
	dBmArray2 = new double [sz/2];
	dBmArray3 = new double [sz/2];
	dBmArray4 = new double [sz/2];
	dBmArray5 = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, dataSampleRate/double(sz) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	LogdBm ((int) sz, impedance, yArray4 ,dBmArray4);
	LogdBm ((int) sz, impedance, yArray5 ,dBmArray5);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	delete [] dBmArray4;
	delete [] dBmArray5;
	return(a0k);
}

bool GNUplot_dBm(double *yArray, unsigned int sz)
{
	int *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double impedance = 50.0;
	unsigned int numArrays = 1;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray);
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	return(a0k);
}


bool GNUplot_dBm(double *yArray, double *yArray2, unsigned int sz )
{
	int *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double impedance = 50.0;
	unsigned int numArrays = 2;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new double [sz/2];
	dBmArray2 = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray);
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	return(a0k);
}


bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, unsigned int sz )
{
	int *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double impedance = 50.0;
	unsigned int numArrays = 3;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new double [sz/2];
	dBmArray2 = new double [sz/2];
	dBmArray3 = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray);
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	return(a0k);
}


bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz )
{
	int *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double impedance = 50.0;
	unsigned int numArrays = 4;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new double [sz/2];
	dBmArray2 = new double [sz/2];
	dBmArray3 = new double [sz/2];
	dBmArray4 = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray);
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	LogdBm ((int) sz, impedance, yArray4 ,dBmArray4);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	delete [] dBmArray4;
	return(a0k);
}


bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz )
{
	int *xArray;
	double *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double impedance = 50.0;
	unsigned int numArrays = 5;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new double [sz/2];
	dBmArray2 = new double [sz/2];
	dBmArray3 = new double [sz/2];
	dBmArray4 = new double [sz/2];
	dBmArray5 = new double [sz/2];
	ArrayOfIndices ((int) sz/2, xArray);
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	LogdBm ((int) sz, impedance, yArray4 ,dBmArray4);
	LogdBm ((int) sz, impedance, yArray5 ,dBmArray5);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	delete [] dBmArray4;
	delete [] dBmArray5;
	return(a0k);
}

bool GNUplot_time(double *yArray, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	double *xArray;
	double *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(double *yArray, double *yArray2, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	double *xArray;
	double *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	double *xArray;
	double *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	double *xArray;
	double *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	double *xArray;
	bool a0k;
	unsigned int numArrays  = 5;
	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}


bool GNUplot_time(double *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	double *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	SetGNUplotGraphLabels("Voltage plot vs Sample#", "Sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(double *yArray, double *yArray2, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	double *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	SetGNUplotGraphLabels("Voltage plot vs Sample#", "Sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	double *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	SetGNUplotGraphLabels("Voltage plot vs Sample#", "Sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	double *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	SetGNUplotGraphLabels("Voltage plot vs Sample#", "Sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	bool a0k;
	unsigned int numArrays  = 5;
	SetGNUplotGraphLabels("Voltage plot vs Sample#", "Sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}

bool GNUplot_time(double *yArray, unsigned int sz, double dataSampleRate )
{
	double *xArray;
	double *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(double *yArray, double *yArray2, unsigned int sz, double dataSampleRate )
{
	double *xArray;
	double *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, unsigned int sz, double dataSampleRate )
{
	double *xArray;
	double *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz, double dataSampleRate )
{
	double *xArray;
	double *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz, double dataSampleRate )
{
	double *xArray;
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}

bool GNUplot_time(double *yArray, unsigned int sz)
{
	int *xArray;
	double *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Voltage plot vs Sample#", "Sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(double *yArray, double *yArray2, unsigned int sz )
{
	int *xArray;
	double *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Voltage plot vs Sample#", "Sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, unsigned int sz )
{
	int *xArray;
	double *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Voltage plot vs Sample#", "Sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz )
{
	int *xArray;
	double *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Voltage plot vs Sample#", "Sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz )
{
	int *xArray;
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Voltage plot vs Sample#", "Sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}

bool GNUplot_time(int *yArray, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	double *xArray;
	int *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	SetGNUplotGraphLabels("Value vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(int *yArray, int *yArray2, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	double *xArray;
	int *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	SetGNUplotGraphLabels("Value vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	double *xArray;
	int *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	SetGNUplotGraphLabels("Value vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	double *xArray;
	int *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	SetGNUplotGraphLabels("Value vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	double *xArray;
	bool a0k;
	unsigned int numArrays  = 5;
	SetGNUplotGraphLabels("Value vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}


bool GNUplot_time(int *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	int *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	SetGNUplotGraphLabels("Value vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(int  *yArray, int  *yArray2, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	int  *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	SetGNUplotGraphLabels("Value vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(int  *yArray, int  *yArray2, int  *yArray3, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	int  *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	SetGNUplotGraphLabels("Value vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(int  *yArray, int  *yArray2, int  *yArray3, int  *yArray4, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	int  *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	SetGNUplotGraphLabels("Value vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(int  *yArray, int  *yArray2, int  *yArray3, int  *yArray4, int  *yArray5, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	bool a0k;
	unsigned int numArrays  = 5;
	SetGNUplotGraphLabels("Value vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}

bool GNUplot_time(int  *yArray, unsigned int sz, double dataSampleRate )
{
	double *xArray;
	int *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Value vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(int *yArray, int *yArray2, unsigned int sz, double dataSampleRate )
{
	double *xArray;
	int *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Value vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, unsigned int sz, double dataSampleRate )
{
	double *xArray;
	int *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Value vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz, double dataSampleRate )
{
	double *xArray;
	int *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Value vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz, double dataSampleRate )
{
	double *xArray;
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Value vs time", "sec", "V", false);
	xArray = new double [sz];
	ArrayOfIndices ((int) sz, xArray, double(sz)/dataSampleRate );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}

bool GNUplot_time(int *yArray, unsigned int sz)
{
	int *xArray;
	int *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 1;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Value vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(int *yArray, int *yArray2, unsigned int sz )
{
	int *xArray;
	int *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 2;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Value vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, unsigned int sz )
{
	int *xArray;
	int *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays  = 3;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Value vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz )
{
	int *xArray;
	int *yArray5;
	bool a0k;
	unsigned int numArrays  = 4;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Value vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz )
{
	int *xArray;
	bool a0k;
	unsigned int numArrays  = 5;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;

	SetGNUplotGraphLabels("Value vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray );
	
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}

bool GNUplot_dBm(float *yArray, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	float *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	float impedance = 50.0;
	unsigned int numArrays = 1;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new float [sz/2];
	dBmArray = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, (float)(dataSampleRate/double(sz)) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	return(a0k);
}


bool GNUplot_dBm(float *yArray, float *yArray2, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	float *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	float impedance = 50.0;
	unsigned int numArrays = 2;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new float [sz/2];
	dBmArray = new float [sz/2];
	dBmArray2 = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, (float)(dataSampleRate/double(sz)) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	return(a0k);
}


bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	float *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	float impedance = 50.0;
	unsigned int numArrays = 3;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new float [sz/2];
	dBmArray = new float [sz/2];
	dBmArray2 = new float [sz/2];
	dBmArray3 = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, (float)(dataSampleRate/double(sz)) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	return(a0k);
}


bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	float *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	float impedance = 50.0;
	unsigned int numArrays = 4;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new float [sz/2];
	dBmArray = new float [sz/2];
	dBmArray2 = new float [sz/2];
	dBmArray3 = new float [sz/2];
	dBmArray4 = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, (float)(dataSampleRate/double(sz)) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	LogdBm ((int) sz, impedance, yArray4 ,dBmArray4);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	delete [] dBmArray4;
	return(a0k);
}


bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	float *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	float impedance = 50.0;
	unsigned int numArrays = 5;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new float [sz/2];
	dBmArray = new float [sz/2];
	dBmArray2 = new float [sz/2];
	dBmArray3 = new float [sz/2];
	dBmArray4 = new float [sz/2];
	dBmArray5 = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, (float)(dataSampleRate/double(sz)) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	LogdBm ((int) sz, impedance, yArray4 ,dBmArray4);
	LogdBm ((int) sz, impedance, yArray5 ,dBmArray5);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	delete [] dBmArray4;
	delete [] dBmArray5;
	return(a0k);
}


bool GNUplot_dBm(float *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	float impedance = 50.0;
	unsigned int numArrays = 1;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	return(a0k);
}


bool GNUplot_dBm(float *yArray, float *yArray2, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	float impedance = 50.0;
	unsigned int numArrays = 2;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new float [sz/2];
	dBmArray2 = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray);
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	return(a0k);
}


bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	float impedance = 50.0;
	unsigned int numArrays = 3;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new float [sz/2];
	dBmArray2 = new float [sz/2];
	dBmArray3 = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	return(a0k);
}


bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	float impedance = 50.0;
	unsigned int numArrays = 4;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new float [sz/2];
	dBmArray2 = new float [sz/2];
	dBmArray3 = new float [sz/2];
	dBmArray4 = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	LogdBm ((int) sz, impedance, yArray4 ,dBmArray4);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	delete [] dBmArray4;
	return(a0k);
}


bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	float impedance = 50.0;
	unsigned int numArrays = 5;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new float [sz/2];
	dBmArray2 = new float [sz/2];
	dBmArray3 = new float [sz/2];
	dBmArray4 = new float [sz/2];
	dBmArray5 = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	LogdBm ((int) sz, impedance, yArray4 ,dBmArray4);
	LogdBm ((int) sz, impedance, yArray5 ,dBmArray5);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	delete [] dBmArray4;
	delete [] dBmArray5;
	return(a0k);
}

bool GNUplot_dBm(float *yArray, unsigned int sz, double dataSampleRate )
{
	float *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double impedance = 50.0;
	unsigned int numArrays = 1;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new float [sz/2];
	dBmArray = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, (float) (dataSampleRate/double(sz)) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	return(a0k);
}


bool GNUplot_dBm(float *yArray, float *yArray2, unsigned int sz, double dataSampleRate )
{
	float *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double impedance = 50.0;
	unsigned int numArrays = 2;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new float [sz/2];
	dBmArray = new float [sz/2];
	dBmArray2 = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, (float) (dataSampleRate/double(sz)) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	return(a0k);
}


bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, unsigned int sz, double dataSampleRate )
{
	float *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double impedance = 50.0;
	unsigned int numArrays = 3;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new float [sz/2];
	dBmArray = new float [sz/2];
	dBmArray2 = new float [sz/2];
	dBmArray3 = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, (float) (dataSampleRate/double(sz)) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	return(a0k);
}


bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz, double dataSampleRate )
{
	float *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double impedance = 50.0;
	unsigned int numArrays = 4;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new float [sz/2];
	dBmArray = new float [sz/2];
	dBmArray2 = new float [sz/2];
	dBmArray3 = new float [sz/2];
	dBmArray4 = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, (float) (dataSampleRate/double(sz)) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	LogdBm ((int) sz, impedance, yArray4 ,dBmArray4);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	delete [] dBmArray4;
	return(a0k);
}


bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz, double dataSampleRate )
{
	float *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double impedance = 50.0;
	unsigned int numArrays = 5;

	SetGNUplotGraphLabels("Log dBm plot vs Frequency", "Freq Hz", "dBm", false);
	xArray = new float [sz/2];
	dBmArray = new float [sz/2];
	dBmArray2 = new float [sz/2];
	dBmArray3 = new float [sz/2];
	dBmArray4 = new float [sz/2];
	dBmArray5 = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray, (float) (dataSampleRate/double(sz)) );
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	LogdBm ((int) sz, impedance, yArray4 ,dBmArray4);
	LogdBm ((int) sz, impedance, yArray5 ,dBmArray5);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	delete [] dBmArray4;
	delete [] dBmArray5;
	return(a0k);
}

bool GNUplot_dBm(float *yArray, unsigned int sz)
{
	int *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	float impedance = 50.0;
	unsigned int numArrays = 1;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray);
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	return(a0k);
}


bool GNUplot_dBm(float *yArray, float *yArray2, unsigned int sz )
{
	int *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	float impedance = 50.0;
	unsigned int numArrays = 2;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new float [sz/2];
	dBmArray2 = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray);
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	return(a0k);
}


bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, unsigned int sz )
{
	int *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	float impedance = 50.0;
	unsigned int numArrays = 3;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new float [sz/2];
	dBmArray2 = new float [sz/2];
	dBmArray3 = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray);
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	return(a0k);
}


bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz )
{
	int *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	float impedance = 50.0;
	unsigned int numArrays = 4;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new float [sz/2];
	dBmArray2 = new float [sz/2];
	dBmArray3 = new float [sz/2];
	dBmArray4 = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray);
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	LogdBm ((int) sz, impedance, yArray4 ,dBmArray4);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	delete [] dBmArray4;
	return(a0k);
}


bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz )
{
	int *xArray;
	float *dBmArray, *dBmArray2, *dBmArray3, *dBmArray4, *dBmArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	float impedance = 50.0;
	unsigned int numArrays = 5;

	SetGNUplotGraphLabels("Log dBm plot vs Bin#", "Bin #", "dBm", false);
	xArray = new int [sz/2];
	dBmArray = new float [sz/2];
	dBmArray2 = new float [sz/2];
	dBmArray3 = new float [sz/2];
	dBmArray4 = new float [sz/2];
	dBmArray5 = new float [sz/2];
	ArrayOfIndices ((int) sz/2, xArray);
	LogdBm ((int) sz, impedance, yArray ,dBmArray);
	LogdBm ((int) sz, impedance, yArray2 ,dBmArray2);
	LogdBm ((int) sz, impedance, yArray3 ,dBmArray3);
	LogdBm ((int) sz, impedance, yArray4 ,dBmArray4);
	LogdBm ((int) sz, impedance, yArray5 ,dBmArray5);
	a0k = GNUplotTemplate(xArray, dBmArray, dBmArray2, dBmArray3, dBmArray4, dBmArray5, sz/2, numArrays, PicFname, bView );

	delete [] xArray;
	delete [] dBmArray;
	delete [] dBmArray2;
	delete [] dBmArray3;
	delete [] dBmArray4;
	delete [] dBmArray5;
	return(a0k);
}


bool GNUplot_time(float *yArray, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	float *xArray;
	float *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	float timeScale;
	unsigned int numArrays = 1;
	timeScale = (float)(double(sz)/dataSampleRate);

	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new float [sz];
	ArrayOfIndices ((int) sz, xArray, timeScale );
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );

	delete [] xArray;
	return(a0k);
}

bool GNUplot_time(float *yArray, float *yArray2, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	float *xArray;
	float *yArray3, *yArray4, *yArray5;
	bool a0k;
	float timeScale;
	unsigned int numArrays = 2;
	timeScale = (float)(double(sz)/dataSampleRate);

	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new float [sz];
	ArrayOfIndices ((int) sz, xArray, timeScale );
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );

	delete [] xArray;
	return(a0k);
}

bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	float *xArray;
	float *yArray4, *yArray5;
	bool a0k;
	float timeScale;
	unsigned int numArrays = 3;
	timeScale = (float)(double(sz)/dataSampleRate);

	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new float [sz];
	ArrayOfIndices ((int) sz, xArray, timeScale );
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );

	delete [] xArray;
	return(a0k);
}

bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	float *xArray;
	float *yArray5;
	bool a0k;
	float timeScale;
	unsigned int numArrays = 4;
	timeScale = (float)(double(sz)/dataSampleRate);

	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new float [sz];
	ArrayOfIndices ((int) sz, xArray, timeScale );
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );

	delete [] xArray;
	return(a0k);
}

bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView )
{
	float *xArray;
	bool a0k;
	float timeScale;
	unsigned int numArrays = 5;
	timeScale = (float)(double(sz)/dataSampleRate);

	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new float [sz];
	ArrayOfIndices ((int) sz, xArray, timeScale );
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );

	delete [] xArray;
	return(a0k);
}

bool GNUplot_time(float *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	float *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays = 1;

	SetGNUplotGraphLabels("Voltage plot vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray);
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );

	delete [] xArray;
	return(a0k);
}

bool GNUplot_time(float *yArray, float *yArray2, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	float *yArray3, *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays = 2;

	SetGNUplotGraphLabels("Voltage plot vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray);
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );

	delete [] xArray;
	return(a0k);
}

bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	float *yArray4, *yArray5;
	bool a0k;
	unsigned int numArrays = 3;

	SetGNUplotGraphLabels("Voltage plot vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray);
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );

	delete [] xArray;
	return(a0k);
}

bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	float *yArray5;
	bool a0k;
	unsigned int numArrays = 4;

	SetGNUplotGraphLabels("Voltage plot vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray);
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );

	delete [] xArray;
	return(a0k);
}

bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz, const char *PicFname, bool bView )
{
	int *xArray;
	bool a0k;
	unsigned int numArrays = 5;

	SetGNUplotGraphLabels("Voltage plot vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray);
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );

	delete [] xArray;
	return(a0k);
}



bool GNUplot_time(float *yArray, unsigned int sz, double dataSampleRate )
{
	float *xArray;
	float *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	float timeScale;
	timeScale = (float)(double(sz)/dataSampleRate);
	unsigned int numArrays = 1;

	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new float [sz];
	ArrayOfIndices ((int) sz, xArray, timeScale );
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );

	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(float *yArray, float *yArray2, unsigned int sz, double dataSampleRate )
{
	float *xArray;
	float *yArray3, *yArray4, *yArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	float timeScale;
	timeScale = (float)(double(sz)/dataSampleRate);
	unsigned int numArrays = 2;

	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new float [sz];
	ArrayOfIndices ((int) sz, xArray, timeScale );
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );

	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, unsigned int sz, double dataSampleRate )
{
	float *xArray;
	float *yArray4, *yArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	float timeScale;
	timeScale = (float)(double(sz)/dataSampleRate);
	unsigned int numArrays = 3;

	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new float [sz];
	ArrayOfIndices ((int) sz, xArray, timeScale );
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );

	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz, double dataSampleRate )
{
	float *xArray;
	float *yArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	float timeScale;
	timeScale = (float)(double(sz)/dataSampleRate);
	unsigned int numArrays = 4;

	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new float [sz];
	ArrayOfIndices ((int) sz, xArray, timeScale );
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );

	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz, double dataSampleRate )
{
	float *xArray;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	float timeScale;
	timeScale = (float)(double(sz)/dataSampleRate);
	unsigned int numArrays = 5;

	SetGNUplotGraphLabels("Voltage plot vs time", "sec", "V", false);
	xArray = new float [sz];
	ArrayOfIndices ((int) sz, xArray, timeScale );
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );

	delete [] xArray;
	return(a0k);
}

bool GNUplot_time(float *yArray, unsigned int sz)
{
	int *xArray;
	float *yArray2, *yArray3, *yArray4, *yArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	unsigned int numArrays = 1;

	SetGNUplotGraphLabels("Voltage plot vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray);
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(float *yArray, float *yArray2, unsigned int sz)
{
	int *xArray;
	float *yArray3, *yArray4, *yArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	unsigned int numArrays = 2;

	SetGNUplotGraphLabels("Voltage plot vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray);
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, unsigned int sz)
{
	int *xArray;
	float *yArray4, *yArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	unsigned int numArrays = 3;

	SetGNUplotGraphLabels("Voltage plot vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray);
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz)
{
	int *xArray;
	float *yArray5;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	unsigned int numArrays = 4;

	SetGNUplotGraphLabels("Voltage plot vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray);
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}
bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz)
{
	int *xArray;
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	unsigned int numArrays = 5;

	SetGNUplotGraphLabels("Voltage plot vs sample", "sample #", "V", false);
	xArray = new int [sz];
	ArrayOfIndices ((int) sz, xArray);
	a0k = GNUplotTemplate(xArray, yArray, yArray2, yArray3, yArray4, yArray5, sz, numArrays, PicFname, bView );
	delete [] xArray;
	return(a0k);
}

bool GNUplot_xy( float *xArray, float *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	float *xArray2, *xArray3, *xArray4, *xArray5;
	float *yArray2, *yArray3, *yArray4, *yArray5;
	unsigned int numArrays  = 1;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot_xy( float *xArray, float *yArray, float *xArray2, float *yArray2, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	float *xArray3, *xArray4, *xArray5;
	float *yArray3, *yArray4, *yArray5;
	unsigned int numArrays  = 2;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( float *xArray, float *yArray, float *xArray2, float *yArray2, float *xArray3, float *yArray3, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	float *xArray4, *xArray5;
	float *yArray4, *yArray5;
	unsigned int numArrays  = 3;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( float *xArray, float *yArray, float *xArray2, float *yArray2, float *xArray3, float *yArray3, float *xArray4, float *yArray4, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	float *xArray5;
	float *yArray5;
	unsigned int numArrays  = 4;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( float *xArray, float *yArray, float *xArray2, float *yArray2, float *xArray3, float *yArray3, float *xArray4, float *yArray4, float *xArray5, float *yArray5, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	unsigned int numArrays  = 5;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}


bool GNUplot_xy( int *xArray, int *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	int *xArray2, *xArray3, *xArray4, *xArray5;
	int *yArray2, *yArray3, *yArray4, *yArray5;
	unsigned int numArrays  = 1;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot_xy( int *xArray, int *yArray, int *xArray2, int *yArray2, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	int *xArray3, *xArray4, *xArray5;
	int *yArray3, *yArray4, *yArray5;
	unsigned int numArrays  = 2;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( int *xArray, int *yArray, int *xArray2, int *yArray2, int *xArray3, int *yArray3, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	int *xArray4, *xArray5;
	int *yArray4, *yArray5;
	unsigned int numArrays  = 3;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( int *xArray, int *yArray, int *xArray2, int *yArray2, int *xArray3, int *yArray3, int *xArray4, int *yArray4, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	int *xArray5;
	int *yArray5;
	unsigned int numArrays  = 4;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( int *xArray, int *yArray, int *xArray2, int *yArray2, int *xArray3, int *yArray3, int *xArray4, int *yArray4, int *xArray5, int *yArray5, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	unsigned int numArrays  = 5;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}


bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	unsigned int *xArray2, *xArray3, *xArray4, *xArray5;
	unsigned int *yArray2, *yArray3, *yArray4, *yArray5;
	unsigned int numArrays  = 1;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int *xArray2, unsigned int *yArray2, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	unsigned int *xArray3, *xArray4, *xArray5;
	unsigned int *yArray3, *yArray4, *yArray5;
	unsigned int numArrays  = 2;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int *xArray2, unsigned int *yArray2, unsigned int *xArray3, unsigned int *yArray3, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	unsigned int *xArray4, *xArray5;
	unsigned int *yArray4, *yArray5;
	unsigned int numArrays  = 3;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int *xArray2, unsigned int *yArray2, unsigned int *xArray3, unsigned int *yArray3, unsigned int *xArray4, unsigned int *yArray4, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	unsigned int *xArray5;
	unsigned int *yArray5;
	unsigned int numArrays  = 4;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int *xArray2, unsigned int *yArray2, unsigned int *xArray3, unsigned int *yArray3, unsigned int *xArray4, unsigned int *yArray4, unsigned int *xArray5, unsigned int *yArray5, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	unsigned int numArrays  = 5;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}


bool GNUplot_xy( double *xArray, double *yArray, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	double  *xArray2, *xArray3, *xArray4, *xArray5;
	double  *yArray2, *yArray3, *yArray4, *yArray5;
	unsigned int numArrays  = 1;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot_xy( double  *xArray, double  *yArray, double  *xArray2, double  *yArray2, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	double  *xArray3, *xArray4, *xArray5;
	double  *yArray3, *yArray4, *yArray5;
	unsigned int numArrays  = 2;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( double  *xArray, double  *yArray, double  *xArray2, double  *yArray2, double  *xArray3, double  *yArray3, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	double  *xArray4, *xArray5;
	double  *yArray4, *yArray5;
	unsigned int numArrays  = 3;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( double  *xArray, double  *yArray, double  *xArray2, double  *yArray2, double  *xArray3, double  *yArray3, double  *xArray4, double  *yArray4, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	double  *xArray5;
	double  *yArray5;
	unsigned int numArrays  = 4;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( double  *xArray, double  *yArray, double  *xArray2, double  *yArray2, double  *xArray3, double *yArray3, double  *xArray4, double  *yArray4, double  *xArray5, double  *yArray5, unsigned int sz, const char *PicFname, bool bView )
{
	bool a0k;
	unsigned int numArrays  = 5;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}



bool GNUplot_xy( float *xArray, float *yArray, unsigned int sz)
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	float *xArray2, *xArray3, *xArray4, *xArray5;
	float *yArray2, *yArray3, *yArray4, *yArray5;
	unsigned int numArrays  = 1;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot_xy( float *xArray, float *yArray, float *xArray2, float *yArray2, unsigned int sz)
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	float *xArray3, *xArray4, *xArray5;
	float *yArray3, *yArray4, *yArray5;
	unsigned int numArrays  = 2;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( float *xArray, float *yArray, float *xArray2, float *yArray2, float *xArray3, float *yArray3, unsigned int sz)
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	float *xArray4, *xArray5;
	float *yArray4, *yArray5;
	unsigned int numArrays  = 3;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( float *xArray, float *yArray, float *xArray2, float *yArray2, float *xArray3, float *yArray3, float *xArray4, float *yArray4, unsigned int sz )
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	float *xArray5;
	float *yArray5;
	unsigned int numArrays  = 4;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( float *xArray, float *yArray, float *xArray2, float *yArray2, float *xArray3, float *yArray3, float *xArray4, float *yArray4, float *xArray5, float *yArray5, unsigned int sz)
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	unsigned int numArrays  = 5;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}


bool GNUplot_xy( int *xArray, int *yArray, unsigned int sz)
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	int *xArray2, *xArray3, *xArray4, *xArray5;
	int *yArray2, *yArray3, *yArray4, *yArray5;
	unsigned int numArrays  = 1;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot_xy( int *xArray, int *yArray, int *xArray2, int *yArray2, unsigned int sz)
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	int *xArray3, *xArray4, *xArray5;
	int *yArray3, *yArray4, *yArray5;
	unsigned int numArrays  = 2;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( int *xArray, int *yArray, int *xArray2, int *yArray2, int *xArray3, int *yArray3, unsigned int sz)
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	int *xArray4, *xArray5;
	int *yArray4, *yArray5;
	unsigned int numArrays  = 3;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( int *xArray, int *yArray, int *xArray2, int *yArray2, int *xArray3, int *yArray3, int *xArray4, int *yArray4, unsigned int sz)
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	int *xArray5;
	int *yArray5;
	unsigned int numArrays  = 4;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( int *xArray, int *yArray, int *xArray2, int *yArray2, int *xArray3, int *yArray3, int *xArray4, int *yArray4, int *xArray5, int *yArray5, unsigned int sz )
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	unsigned int numArrays  = 5;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}


bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int sz )
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	unsigned int *xArray2, *xArray3, *xArray4, *xArray5;
	unsigned int *yArray2, *yArray3, *yArray4, *yArray5;
	unsigned int numArrays  = 1;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int *xArray2, unsigned int *yArray2, unsigned int sz)
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	unsigned int *xArray3, *xArray4, *xArray5;
	unsigned int *yArray3, *yArray4, *yArray5;
	unsigned int numArrays  = 2;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int *xArray2, unsigned int *yArray2, unsigned int *xArray3, unsigned int *yArray3, unsigned int sz)
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	unsigned int *xArray4, *xArray5;
	unsigned int *yArray4, *yArray5;
	unsigned int numArrays  = 3;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int *xArray2, unsigned int *yArray2, unsigned int *xArray3, unsigned int *yArray3, unsigned int *xArray4, unsigned int *yArray4, unsigned int sz )
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	unsigned int *xArray5;
	unsigned int *yArray5;
	unsigned int numArrays  = 4;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int *xArray2, unsigned int *yArray2, unsigned int *xArray3, unsigned int *yArray3, unsigned int *xArray4, unsigned int *yArray4, unsigned int *xArray5, unsigned int *yArray5, unsigned int sz )
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	unsigned int numArrays  = 5;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}


bool GNUplot_xy( double *xArray, double *yArray, unsigned int sz)
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double  *xArray2, *xArray3, *xArray4, *xArray5;
	double  *yArray2, *yArray3, *yArray4, *yArray5;
	unsigned int numArrays  = 1;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

bool GNUplot_xy( double  *xArray, double  *yArray, double  *xArray2, double  *yArray2, unsigned int sz )
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double  *xArray3, *xArray4, *xArray5;
	double  *yArray3, *yArray4, *yArray5;
	unsigned int numArrays  = 2;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( double  *xArray, double  *yArray, double  *xArray2, double  *yArray2, double  *xArray3, double  *yArray3, unsigned int sz )
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double  *xArray4, *xArray5;
	double  *yArray4, *yArray5;
	unsigned int numArrays  = 3;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( double  *xArray, double  *yArray, double  *xArray2, double  *yArray2, double  *xArray3, double  *yArray3, double  *xArray4, double  *yArray4, unsigned int sz)
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	double  *xArray5;
	double  *yArray5;
	unsigned int numArrays  = 4;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}
bool GNUplot_xy( double  *xArray, double  *yArray, double  *xArray2, double  *yArray2, double  *xArray3, double *yArray3, double  *xArray4, double  *yArray4, double  *xArray5, double  *yArray5, unsigned int sz )
{
	bool a0k;
	const char *PicFname = "/tmp/dBmPlot.jpeg";
	bool bView = false;
	unsigned int numArrays  = 5;
	
	a0k = GNUplotxyTemplate(xArray, yArray, xArray2, yArray2, xArray3, yArray3, xArray4, yArray4, xArray5, yArray5, sz, numArrays, PicFname, bView );
	return(a0k);
}

// Example using GNUplot.
/*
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
*/
