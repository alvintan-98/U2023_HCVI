#include "CSCFPGAVersion.h"

#include <string>
#include <iostream>
#include <iomanip>

using namespace csc;
using namespace std;

CSCFPGAVersion::CSCFPGAVersion( string name, 
				UINT32 major_ver,
				UINT32 minor_ver, 
				UINT32 build ):
  m_strName( name ),
  m_uiMajor(major_ver),
  m_uiMinor(minor_ver),
  m_uiBuild(build)
{

}

CSCFPGAVersion::CSCFPGAVersion( CSCFPGAVersion & param_in )
{
  m_strName   = param_in.m_strName;
  m_uiMajor   = param_in.m_uiMajor;
  m_uiMinor   = param_in.m_uiMinor;
  m_uiBuild   = param_in.m_uiBuild;
}

CSCFPGAVersion::~CSCFPGAVersion()
{

}

CSCFPGAVersion& CSCFPGAVersion::operator=(const CSCFPGAVersion& rhs)
{
	if (this != &rhs) {
		m_strName   = rhs.m_strName;
		m_uiMajor   = rhs.m_uiMajor;
		m_uiMinor   = rhs.m_uiMinor;
		m_uiBuild   = rhs.m_uiBuild;
	}
	return *this;
}


bool CSCFPGAVersion::operator < (const CSCFPGAVersion & param_in )
{

  if( m_uiMajor > param_in.m_uiMajor ) {
    return false;
  }

  if( m_uiMinor > param_in.m_uiMinor ) {
    return false;
  }

  if( m_uiBuild >=  param_in.m_uiBuild ) {
    return false;
  }

  return true;
}


bool CSCFPGAVersion::operator > (const CSCFPGAVersion & param_in )
{

  if( m_uiMajor > param_in.m_uiMajor ) {
    return true;
  }

  if( m_uiMinor > param_in.m_uiMinor ) {
    return true;
  }

  if( m_uiBuild >=  param_in.m_uiBuild ) {
    return true;
  }

  return false;
}


bool CSCFPGAVersion::operator == (const CSCFPGAVersion & param_in )
{
  if( param_in.m_strName != m_strName ) {
    return false;
  }

  if( param_in.m_uiMajor != m_uiMajor ) {
    return false;
  }

  if( param_in.m_uiMinor != m_uiMinor ) {
    return false;
  }

  if( param_in.m_uiBuild != m_uiBuild ) {
    return false;
  }

  return true;
}

bool CSCFPGAVersion::operator != (const CSCFPGAVersion & param_in )
{
   return ( !operator==(param_in) );
}

ostream& operator <<(ostream& os, const CSCFPGAVersion &param_in)
{

  ios:: fmtflags iosFlags = os.flags(ios::internal|ios::dec|ios::showbase);
  char cFill = os.fill('0');

  os << param_in.m_strName << "= ";
  os << setw(4) << dec << param_in.m_uiMajor;
  os << setw(4) << dec << param_in.m_uiMinor;
  os << setw(4) << dec << param_in.m_uiBuild;
  os << endl;
    
  //restore stream
  os.fill(cFill);
  os.flags(iosFlags);
  
  return os;
}
