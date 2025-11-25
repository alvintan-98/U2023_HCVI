// GNUplot.h Project specific include files that are used frequently, but
// are changed infrequently
//
// GNUplot.h Project specific include files that are used frequently, but
// are changed infrequently
//

#include <stdlib.h>		// fopen(), fclose(), fprintf()
#include <string>		// std::string
#include <process.h>	// system()
#ifndef GNU_PLOT_H
#define GNU_PLOT_H

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label,bool gridOn, 
						   const char *Plabel1, const char *Plabel2, 
						   const char *Plabel3, const char *Plabel4, 
						   const char *Plabel5, const char *Plabel6);
void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label,bool gridOn, 
						   const char *Plabel1, const char *Plabel2, 
						   const char *Plabel3, const char *Plabel4, 
						   const char *Plabel5 );
void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label,bool gridOn, 
						   const char *Plabel1, const char *Plabel2, 
						   const char *Plabel3, const char *Plabel4);
void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label,bool gridOn, 
						   const char *Plabel1, const char *Plabel2, 
						   const char *Plabel3);
void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label,bool gridOn,  
						   const char *Plabel1, const char *Plabel2);
void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label,bool gridOn, 
						   const char *Plabel1);

void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel, bool gridOn, 
						   const char *Plabel1,const char *Plabel2,
						   const char *Plabel3,const char *Plabel4,
						   const char *Plabel5,const char *Plabel6);
void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel,bool gridOn,  
						   const char *Plabel1,const char *Plabel2,
						   const char *Plabel3,const char *Plabel4,
						   const char *Plabel5);
void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel,bool gridOn, 
						   const char *Plabel1,const char *Plabel2,
						   const char *Plabel3,const char *Plabel4);
void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel, bool gridOn, 
						   const char *Plabel1,const char *Plabel2,
						   const char *Plabel3);
void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel, bool gridOn,
						   const char *Plabel1,const char *Plabel2);
void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel,bool gridOn, 
						   const char *Plabel1);


void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *X2label, const char *Ylabel, const char *Y2label, bool gridOn );
void SetGNUplotGraphLabels(const char *Title, const char *Xlabel, const char *Ylabel, bool gridOn);

bool GNUplot( float *xArray, float *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( unsigned int *xArray, float *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( int *xArray, float *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( double *xArray, double *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( unsigned int *xArray, double *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( int *xArray, double *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( int *xArray, int *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( unsigned int *xArray, int *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( float *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( double *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( int *yArray, unsigned int sz, const char *PicFname, bool bView );

#endif

// TODO: reference additional headers your program requires here
