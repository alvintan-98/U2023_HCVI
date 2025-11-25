#include "XW_Interface.h"

//using namespace std;

XW_Interface::XW_Interface()
{
}

XW_Interface::XW_Interface( char *text1, char *text2,char * hostapplication )
{
	m_control = NULL;
	m_control = new XW_Controller ( text1, text2, hostapplication );
}

XW_Interface::~XW_Interface()
{
	if( m_control != NULL )
	{
		delete( m_control );
	}
}



void 
XW_Interface::BenchmarkValue( const double value )
{
    char buffer[40];
    sprintf(buffer,"%f",value);
	m_control->BenchmarkValue( buffer );

	return;
}

void 
XW_Interface::BenchmarkValue( const long value )
{
    char buffer[40];
    sprintf(buffer,"%d",value);
	m_control->BenchmarkValue( buffer );

	return;
}

void 
XW_Interface::BenchmarkValue( const char *value )
{
	m_control->BenchmarkValue( value );

	return;
}

HDATASET 
XW_Interface::DataSetName( const char *name )
{
	return m_control->DataSetName( name );

}

void 
XW_Interface::DataSetComments( const char *comments,HDATASET hDataset )
{
	m_control->DataSetComments( comments );

	return;
}
HDATASET 
XW_Interface::DataSetName_N_Comments( const char *name,const char *comments )
{
    HDATASET hDataset = NULL;
    hDataset = m_control->DataSetName( name );
    m_control->DataSetComments( comments );
    return hDataset;

}
void 
XW_Interface::DataSetValue( const char *value ,HDATASET hDataset )
{
	m_control->DataSetValue( value ,hDataset );

	return;


}

void 
XW_Interface::DataSetValue( const double value, HDATASET hDataset )
{
    char buffer[40];
    sprintf(buffer,"%f",value);
	m_control->DataSetValue( buffer,hDataset );

	return;
}

void 
XW_Interface::DataSetValue( const long value,HDATASET hDataset )
{
    char buffer[40];
    sprintf(buffer,"%d",value);
	m_control->DataSetValue( buffer,hDataset );

	return;
}


void 
XW_Interface::ExitCondition( const char *condition )
{
	m_control->ExitCondition( condition );

	return;
}

void 
XW_Interface::ExitCondition( const int condition )
{
    
    char buffer[40];
    sprintf(buffer,"%d",condition);

	m_control->ExitCondition(  buffer );

	return;
}

void 
XW_Interface::Write( const char *name )
{
	m_control->Write( name );

	return;
}

void
XW_Interface::SetAppName( const char * name )
{
	m_control->SetAppName( name );

	return;
}

