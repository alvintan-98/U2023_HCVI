// GNUplot.h Project specific include files that are used frequently, but
// are changed infrequently
//
#ifndef GNU_PLOT_H
#define GNU_PLOT_H
bool CloseGNUplot();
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
bool GNUplot( float *xArray, float *yArray, float *yArray2, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( float *xArray, float *yArray, float *yArray2, float *yArray3, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( float *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( float *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz, const char *PicFname, bool bView );

bool GNUplot( unsigned int *xArray, float *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( unsigned int *xArray, float *yArray, float *yArray2, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( unsigned int *xArray, float *yArray, float *yArray2, float *yArray3, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( unsigned int *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( unsigned int *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz, const char *PicFname, bool bView );

bool GNUplot( int *xArray, float *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( int *xArray, float *yArray, float *yArray2, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( int *xArray, float *yArray, float *yArray2, float *yArray3, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( int *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( int *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz, const char *PicFname, bool bView );

bool GNUplot( double *xArray, double *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( double *xArray, double *yArray, double *yArray2, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( double *xArray, double *yArray, double *yArray2, double *yArray3, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( double *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( double *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz, const char *PicFname, bool bView );

bool GNUplot( unsigned int *xArray, double *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( unsigned int *xArray, double *yArray, double *yArray2, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( unsigned int *xArray, double *yArray, double *yArray2, double *yArray3, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( unsigned int *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( unsigned int *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz, const char *PicFname, bool bView );

bool GNUplot( int *xArray, double *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( int *xArray, double *yArray, double *yArray2, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( int *xArray, double *yArray, double *yArray2, double *yArray3, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( int *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( int *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz, const char *PicFname, bool bView );

bool GNUplot( int *xArray, int *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( int *xArray, int *yArray, int *yArray2, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( int *xArray, int *yArray, int *yArray2, int *yArray3, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( int *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( int *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz, const char *PicFname, bool bView );

bool GNUplot( unsigned int *xArray, int *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( unsigned int *xArray, int *yArray, int *yArray2, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( unsigned int *xArray, int *yArray, int *yArray2, int *yArray3, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( unsigned int *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( unsigned int *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz, const char *PicFname, bool bView );


bool GNUplot( int *xArray, int *yArray, unsigned int sz);
bool GNUplot( int *xArray, int *yArray, int *yArray2, unsigned int sz);
bool GNUplot( int *xArray, int *yArray, int *yArray2, int *yArray3, unsigned int sz);
bool GNUplot( int *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz);
bool GNUplot( int *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz);

bool GNUplot( int *xArray, unsigned int *yArray, unsigned int sz);
bool GNUplot( int *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int sz);
bool GNUplot( int *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int sz);
bool GNUplot( int *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int *yArray4, unsigned int sz);
bool GNUplot( int *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int *yArray4, unsigned int *yArray5, unsigned int sz);

bool GNUplot( int *xArray, float *yArray, unsigned int sz);
bool GNUplot( int *xArray, float *yArray, float *yArray2, unsigned int sz);
bool GNUplot( int *xArray, float *yArray, float *yArray2, float *yArray3, unsigned int sz);
bool GNUplot( int *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz);
bool GNUplot( int *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz);

bool GNUplot( int *xArray, double *yArray, unsigned int sz);
bool GNUplot( int *xArray, double *yArray, double *yArray2, unsigned int sz);
bool GNUplot( int *xArray, double *yArray, double *yArray2, double *yArray3, unsigned int sz);
bool GNUplot( int *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz);
bool GNUplot( int *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz);


bool GNUplot( unsigned int *xArray, int *yArray, unsigned int sz);
bool GNUplot( unsigned int *xArray, int *yArray, int *yArray2, unsigned int sz);
bool GNUplot( unsigned int *xArray, int *yArray, int *yArray2, int *yArray3, unsigned int sz);
bool GNUplot( unsigned int *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz);
bool GNUplot( unsigned int *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz);

bool GNUplot( unsigned int *xArray, unsigned int *yArray, unsigned int sz);
bool GNUplot( unsigned int *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int sz);
bool GNUplot( unsigned int *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int sz);
bool GNUplot( unsigned int *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int *yArray4, unsigned int sz);
bool GNUplot( unsigned int *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int *yArray4, unsigned int *yArray5, unsigned int sz);

bool GNUplot( unsigned int *xArray, float *yArray, unsigned int sz);
bool GNUplot( unsigned int *xArray, float *yArray, float *yArray2, unsigned int sz);
bool GNUplot( unsigned int *xArray, float *yArray, float *yArray2, float *yArray3, unsigned int sz);
bool GNUplot( unsigned int *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz);
bool GNUplot( unsigned int *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz);

bool GNUplot( unsigned int *xArray, double *yArray, unsigned int sz);
bool GNUplot( unsigned int *xArray, double *yArray, double *yArray2, unsigned int sz);
bool GNUplot( unsigned int *xArray, double *yArray, double *yArray2, double *yArray3, unsigned int sz);
bool GNUplot( unsigned int *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz);
bool GNUplot( unsigned int *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz);

bool GNUplot( float *xArray, int *yArray, unsigned int sz);
bool GNUplot( float *xArray, int *yArray, int *yArray2, unsigned int sz);
bool GNUplot( float *xArray, int *yArray, int *yArray2, int *yArray3, unsigned int sz);
bool GNUplot( float *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz);
bool GNUplot( float *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz);

bool GNUplot( float *xArray, unsigned int *yArray, unsigned int sz);
bool GNUplot( float *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int sz);
bool GNUplot( float *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int sz);
bool GNUplot( float *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int *yArray4, unsigned int sz);
bool GNUplot( float *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int *yArray4, unsigned int *yArray5, unsigned int sz);

bool GNUplot( float *xArray, float *yArray, unsigned int sz);
bool GNUplot( float *xArray, float *yArray, float *yArray2, unsigned int sz);
bool GNUplot( float *xArray, float *yArray, float *yArray2, float *yArray3, unsigned int sz);
bool GNUplot( float *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz);
bool GNUplot( float *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz);

bool GNUplot( float *xArray, double *yArray, unsigned int sz);
bool GNUplot( float *xArray, double *yArray, double *yArray2, unsigned int sz);
bool GNUplot( float *xArray, double *yArray, double *yArray2, double *yArray3, unsigned int sz);
bool GNUplot( float *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz);
bool GNUplot( float *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz);


bool GNUplot( double *xArray, int *yArray, unsigned int sz);
bool GNUplot( double *xArray, int *yArray, int *yArray2, unsigned int sz);
bool GNUplot( double *xArray, int *yArray, int *yArray2, int *yArray3, unsigned int sz);
bool GNUplot( double *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz);
bool GNUplot( double *xArray, int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz);

bool GNUplot( double *xArray, unsigned int *yArray, unsigned int sz);
bool GNUplot( double *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int sz);
bool GNUplot( double *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int sz);
bool GNUplot( double *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int *yArray4, unsigned int sz);
bool GNUplot( double *xArray, unsigned int *yArray, unsigned int *yArray2, unsigned int *yArray3, unsigned int *yArray4, unsigned int *yArray5, unsigned int sz);

bool GNUplot( double *xArray, float *yArray, unsigned int sz);
bool GNUplot( double *xArray, float *yArray, float *yArray2, unsigned int sz);
bool GNUplot( double *xArray, float *yArray, float *yArray2, float *yArray3, unsigned int sz);
bool GNUplot( double *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz);
bool GNUplot( double *xArray, float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz);

bool GNUplot( double *xArray, double *yArray, unsigned int sz);
bool GNUplot( double *xArray, double *yArray, double *yArray2, unsigned int sz);
bool GNUplot( double *xArray, double *yArray, double *yArray2, double *yArray3, unsigned int sz);
bool GNUplot( double *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz);
bool GNUplot( double *xArray, double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz);



bool GNUplot( float *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( double *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot( int *yArray, unsigned int sz, const char *PicFname, bool bView );


bool CreateGNUplotDataFile( float *xArray, int *yArray, unsigned int sz, const char *fname );
bool CreateGNUplotDataFile( float *xArray, float *yArray, unsigned int sz, const char *fname );
bool CreateGNUplotDataFile( float *xArray, double *yArray, unsigned int sz, const char *fname );
bool CreateGNUplotDataFile( float *xArray, unsigned int *yArray, unsigned int sz, const char *fname );

bool CreateGNUplotDataFile( unsigned int *xArray, float *yArray, unsigned int sz, const char *fname );
bool CreateGNUplotDataFile( unsigned int *xArray, double *yArray, unsigned int sz, const char *fname );
bool CreateGNUplotDataFile( unsigned int *xArray, int *yArray, unsigned int sz, const char *fname );
bool CreateGNUplotDataFile( unsigned int *xArray, unsigned int *yArray, unsigned int sz, const char *fname );


bool CreateGNUplotDataFile( double *xArray, double *yArray, unsigned int sz, const char *fname );
bool CreateGNUplotDataFile( double *xArray, float *yArray, unsigned int sz, const char *fname );
bool CreateGNUplotDataFile( double *xArray, int *yArray, unsigned int sz, const char *fname );
bool CreateGNUplotDataFile( double *xArray, unsigned int *yArray, unsigned int sz, const char *fname );


bool CreateGNUplotDataFile( int *xArray, float *yArray, unsigned int sz, const char *fname );
bool CreateGNUplotDataFile( int *xArray, double *yArray, unsigned int sz, const char *fname );
bool CreateGNUplotDataFile( int *xArray, int *yArray, unsigned int sz, const char *fname );
bool CreateGNUplotDataFile( int *xArray, unsigned int *yArray, unsigned int sz, const char *fname );


bool RemoveGNUplotDataFile( const char *fname );

bool GNUplot_dBm(double *yArray, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_dBm(double *yArray, double *yArray2, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );

bool GNUplot_dBm(double *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_dBm(double *yArray, double *yArray2, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz, const char *PicFname, bool bView );

bool GNUplot_dBm(double *yArray, unsigned int sz, double dataSampleRate );
bool GNUplot_dBm(double *yArray, double *yArray2, unsigned int sz, double dataSampleRate );
bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, unsigned int sz, double dataSampleRate );
bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz, double dataSampleRate );
bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz, double dataSampleRate );

bool GNUplot_dBm(double *yArray, unsigned int sz);
bool GNUplot_dBm(double *yArray, double *yArray2, unsigned int sz);
bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, unsigned int sz);
bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz);
bool GNUplot_dBm(double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz);

bool GNUplot_time(double *yArray, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_time(double *yArray, double *yArray2, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );

bool GNUplot_time(double *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_time(double *yArray, double *yArray2, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz, const char *PicFname, bool bView );

bool GNUplot_time(double *yArray, unsigned int sz, double dataSampleRate );
bool GNUplot_time(double *yArray, double *yArray2, unsigned int sz, double dataSampleRate );
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, unsigned int sz, double dataSampleRate );
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz, double dataSampleRate );
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz, double dataSampleRate );

bool GNUplot_time(double *yArray, unsigned int sz);
bool GNUplot_time(double *yArray, double *yArray2, unsigned int sz);
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, unsigned int sz);
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, double *yArray4, unsigned int sz);
bool GNUplot_time(double *yArray, double *yArray2, double *yArray3, double *yArray4, double *yArray5, unsigned int sz);

bool GNUplot_dBm(float *yArray, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_dBm(float *yArray, float *yArray2, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );

bool GNUplot_dBm(float *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_dBm(float *yArray, float *yArray2, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz, const char *PicFname, bool bView );

bool GNUplot_dBm(float *yArray, unsigned int sz, double dataSampleRate );
bool GNUplot_dBm(float *yArray, float *yArray2, unsigned int sz, double dataSampleRate );
bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, unsigned int sz, double dataSampleRate );
bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz, double dataSampleRate );
bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz, double dataSampleRate );

bool GNUplot_dBm(float *yArray, unsigned int sz);
bool GNUplot_dBm(float *yArray, float *yArray2, unsigned int sz);
bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, unsigned int sz);
bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz);
bool GNUplot_dBm(float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz);

bool GNUplot_time(float *yArray, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_time(float *yArray, float *yArray2, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );

bool GNUplot_time(float *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_time(float *yArray, float *yArray2, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz, const char *PicFname, bool bView );

bool GNUplot_time(float *yArray, unsigned int sz, double dataSampleRate );
bool GNUplot_time(float *yArray, float *yArray2, unsigned int sz, double dataSampleRate );
bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, unsigned int sz, double dataSampleRate );
bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz, double dataSampleRate );
bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz, double dataSampleRate );

bool GNUplot_time(float *yArray, unsigned int sz);
bool GNUplot_time(float *yArray, float *yArray2, unsigned int sz);
bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, unsigned int sz);
bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, float *yArray4, unsigned int sz);
bool GNUplot_time(float *yArray, float *yArray2, float *yArray3, float *yArray4, float *yArray5, unsigned int sz);

bool GNUplot_time(int *yArray, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_time(int *yArray, int *yArray2, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz, double dataSampleRate, const char *PicFname, bool bView );

bool GNUplot_time(int *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_time(int *yArray, int *yArray2, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz, const char *PicFname, bool bView );

bool GNUplot_time(int *yArray, unsigned int sz, double dataSampleRate );
bool GNUplot_time(int *yArray, int *yArray2, unsigned int sz, double dataSampleRate);
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, unsigned int sz, double dataSampleRate);
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz, double dataSampleRate);
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz, double dataSampleRate);

bool GNUplot_time(int *yArray, unsigned int sz);
bool GNUplot_time(int *yArray, int *yArray2, unsigned int sz);
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, unsigned int sz);
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, int *yArray4, unsigned int sz);
bool GNUplot_time(int *yArray, int *yArray2, int *yArray3, int *yArray4, int *yArray5, unsigned int sz);


bool GNUplot_xy( float *xArray, float *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_xy( float *xArray, float *yArray, float *xArray2, float *yArray2, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_xy( float *xArray, float *yArray, float *xArray2, float *yArray2, float *xArray3, float *yArray3, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_xy( float *xArray, float *yArray, float *xArray2, float *yArray2, float *xArray3, float *yArray3, float *xArray4, float *yArray4, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_xy( float *xArray, float *yArray, float *xArray2, float *yArray2, float *xArray3, float *yArray3, float *xArray4, float *yArray4, float *xArray5, float *yArray5,unsigned int sz, const char *PicFname, bool bView );


bool GNUplot_xy( int *xArray, int *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_xy( int *xArray, int *yArray, int *xArray2, int *yArray2, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_xy( int *xArray, int *yArray, int *xArray2, int *yArray2, int *xArray3, int *yArray3, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_xy( int *xArray, int *yArray, int *xArray2, int *yArray2, int *xArray3, int *yArray3, int *xArray4, int *yArray4, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_xy( int *xArray, int *yArray, int *xArray2, int *yArray2, int *xArray3, int *yArray3, int *xArray4, int *yArray4, int *xArray5, int *yArray5, unsigned int sz, const char *PicFname, bool bView );

bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int *xArray2, unsigned int *yArray2, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int *xArray2, unsigned int *yArray2, unsigned int *xArray3, unsigned int *yArray3, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int *xArray2, unsigned int *yArray2, unsigned int *xArray3, unsigned int *yArray3, unsigned int *xArray4, unsigned int *yArray4, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int *xArray2, unsigned int *yArray2, unsigned int *xArray3, unsigned int *yArray3, unsigned int *xArray4, unsigned int *yArray4, unsigned int *xArray5, unsigned int *yArray5, unsigned int sz, const char *PicFname, bool bView );


bool GNUplot_xy( double *xArray, double *yArray, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_xy( double  *xArray, double  *yArray, double  *xArray2, double  *yArray2, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_xy( double  *xArray, double  *yArray, double  *xArray2, double  *yArray2, double  *xArray3, double  *yArray3, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_xy( double  *xArray, double  *yArray, double  *xArray2, double  *yArray2, double  *xArray3, double  *yArray3, double  *xArray4, double  *yArray4, unsigned int sz, const char *PicFname, bool bView );
bool GNUplot_xy( double  *xArray, double  *yArray, double  *xArray2, double  *yArray2, double  *xArray3, double *yArray3, double  *xArray4, double  *yArray4, double  *xArray5, double  *yArray5, unsigned int sz, const char *PicFname, bool bView );

bool GNUplot_xy( float *xArray, float *yArray, unsigned int sz);
bool GNUplot_xy( float *xArray, float *yArray, float *xArray2, float *yArray2, unsigned int sz);
bool GNUplot_xy( float *xArray, float *yArray, float *xArray2, float *yArray2, float *xArray3, float *yArray3, unsigned int sz);
bool GNUplot_xy( float *xArray, float *yArray, float *xArray2, float *yArray2, float *xArray3, float *yArray3, float *xArray4, float *yArray4, unsigned int sz );
bool GNUplot_xy( float *xArray, float *yArray, float *xArray2, float *yArray2, float *xArray3, float *yArray3, float *xArray4, float *yArray4, float *xArray5, float *yArray5, unsigned int sz);

bool GNUplot_xy( int *xArray, int *yArray, unsigned int sz);
bool GNUplot_xy( int *xArray, int *yArray, int *xArray2, int *yArray2, unsigned int sz);
bool GNUplot_xy( int *xArray, int *yArray, int *xArray2, int *yArray2, int *xArray3, int *yArray3, unsigned int sz);
bool GNUplot_xy( int *xArray, int *yArray, int *xArray2, int *yArray2, int *xArray3, int *yArray3, int *xArray4, int *yArray4, unsigned int sz);
bool GNUplot_xy( int *xArray, int *yArray, int *xArray2, int *yArray2, int *xArray3, int *yArray3, int *xArray4, int *yArray4, int *xArray5, int *yArray5, unsigned int sz );

bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int sz);
bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int *xArray2, unsigned int *yArray2, unsigned int sz);
bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int *xArray2, unsigned int *yArray2, unsigned int *xArray3, unsigned int *yArray3, unsigned int sz);
bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int *xArray2, unsigned int *yArray2, unsigned int *xArray3, unsigned int *yArray3, unsigned int *xArray4, unsigned int *yArray4, unsigned int sz );
bool GNUplot_xy( unsigned int *xArray, unsigned int *yArray, unsigned int *xArray2, unsigned int *yArray2, unsigned int *xArray3, unsigned int *yArray3, unsigned int *xArray4, unsigned int *yArray4, unsigned int *xArray5, unsigned int *yArray5, unsigned int sz );

bool GNUplot_xy( double *xArray, double *yArray, unsigned int sz);
bool GNUplot_xy( double  *xArray, double  *yArray, double  *xArray2, double  *yArray2, unsigned int sz );
bool GNUplot_xy( double  *xArray, double  *yArray, double  *xArray2, double  *yArray2, double  *xArray3, double  *yArray3, unsigned int sz );
bool GNUplot_xy( double  *xArray, double  *yArray, double  *xArray2, double  *yArray2, double  *xArray3, double  *yArray3, double  *xArray4, double  *yArray4, unsigned int sz);
bool GNUplot_xy( double  *xArray, double  *yArray, double  *xArray2, double  *yArray2, double  *xArray3, double *yArray3, double  *xArray4, double  *yArray4, double  *xArray5, double  *yArray5, unsigned int sz );




#endif

// TODO: reference additional headers your program requires here
