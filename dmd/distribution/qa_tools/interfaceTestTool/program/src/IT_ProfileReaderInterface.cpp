#include <iostream>
#include "IT_ProfileReaderInterface.h"

using namespace std;

//##ModelId=404E416C00D5
IT_ProfileReaderInterface::IT_ProfileReaderInterface()
{
}

//##ModelId=404E416C0116
IT_ProfileReaderInterface::~IT_ProfileReaderInterface()
{
}

//##ModelId=3776C7274617
bool
IT_ProfileReaderInterface::SetProfileName( const string& name )
{
	return( m_control.SetProfileName( name ));
}

//##ModelId=1720E8734617
bool
IT_ProfileReaderInterface::GetVerboseMode()
{
	return( m_control.GetVerboseMode());
}

//##ModelId=274737244617
const char *
IT_ProfileReaderInterface::GetTestName( int index )
{
	return( m_control.GetTestName( index ));
}

//##ModelId=700C87074617
const char *
IT_ProfileReaderInterface::GetLogfileName()
{
	return( m_control.GetLogfileName());
}

//##ModelId=40587D6202AD
int
IT_ProfileReaderInterface::GetNumTests()
{
	return( m_control.GetNumTests());
}

