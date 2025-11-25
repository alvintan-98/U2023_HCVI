#ifndef H_XW_INTERFACE
#define H_XW_INTERFACE

#include "XW_Controller.h"
#define HDATASET DOMElement * 

class XW_Interface
{
 public:
	XW_Interface( char *text1, char *text2 , char * hostapplication = NULL);
	~XW_Interface();

	void BenchmarkValue( const char *value );
    void BenchmarkValue( const double value );
    void BenchmarkValue( const long value );

    HDATASET  DataSetName( const char *name );
	void DataSetComments( const char *comments,HDATASET hDataset = NULL );
    
    HDATASET  DataSetName_N_Comments( const char *name,const char *comments );

	void DataSetValue( const char *value,HDATASET hDataset = NULL );
    void DataSetValue( const double value, HDATASET hDataset = NULL );
    void DataSetValue( const long value, HDATASET hDataset = NULL );

	void ExitCondition( const char *condition );
    void ExitCondition( const int condition );

	void Write( const char *name );
	void SetAppName( const char *name );

 private:
	XW_Controller *m_control;
	 
	XW_Interface();
};



#endif
