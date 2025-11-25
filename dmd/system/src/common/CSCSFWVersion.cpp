#include "CSCSFWVersion.h"

#include <string>
#include <iostream>
#include <iomanip>

using namespace csc;
using namespace std;

CSCSFWVersion::CSCSFWVersion( const string& name, 
			      UINT32       major_ver,
			      UINT32       minor_ver, 
			      UINT32       build ):
  m_strName( name ),
  m_uiMajor(major_ver),
  m_uiMinor(minor_ver),
  m_uiBuild(build)
{

}


CSCSFWVersion::CSCSFWVersion( CSCSFWVersion & param_in )
{
  m_strName   = param_in.m_strName;
  m_uiMajor   = param_in.m_uiMajor;
  m_uiMinor   = param_in.m_uiMinor;
  m_uiBuild   = param_in.m_uiBuild;
}

CSCSFWVersion::~CSCSFWVersion()
{

}

CSCSFWVersion& CSCSFWVersion::operator=(const CSCSFWVersion& rhs)
{
    if (this != &rhs) {
	m_strName   = rhs.m_strName;
	m_uiMajor   = rhs.m_uiMajor;
	m_uiMinor   = rhs.m_uiMinor;
	m_uiBuild   = rhs.m_uiBuild;
    }
    return *this;
}


bool CSCSFWVersion::operator < (const CSCSFWVersion & param_in ) const
{

  if( m_uiMajor < param_in.m_uiMajor ) {
    return true;
  } 

  if ( m_uiMajor > param_in.m_uiMajor ) {
      return false;
  }

  if( m_uiMinor < param_in.m_uiMinor ) {
      return true;
  } 

  if ( m_uiMinor > param_in.m_uiMinor ) {
      return false;
  }
  
  if( m_uiBuild <  param_in.m_uiBuild ) {
      return true;
  } 

  return false;
}


bool CSCSFWVersion::operator > (const CSCSFWVersion & param_in ) const
{

  if( m_uiMajor > param_in.m_uiMajor ) {
    return true;
  } 

  if ( m_uiMajor  < param_in.m_uiMajor ) {
      return false;
  }

  if( m_uiMinor > param_in.m_uiMinor ) {
      return true;
  } 

  if ( m_uiMinor < param_in.m_uiMinor ) {
      return false;
  }
  
  if( m_uiBuild >  param_in.m_uiBuild ) {
      return true;
  } 

  return false;
}


bool CSCSFWVersion::operator == (const CSCSFWVersion & param_in ) const
{
  return ( param_in.m_strName == m_strName ) &&
      ( param_in.m_uiMajor == m_uiMajor ) &&
      ( param_in.m_uiMinor == m_uiMinor ) &&
      ( param_in.m_uiBuild == m_uiBuild );
}

bool CSCSFWVersion::operator != (const CSCSFWVersion & param_in ) const
{
   return ( !operator==(param_in) );
}

bool CSCSFWVersion::operator >= (const CSCSFWVersion & param_in ) const
{
   return ( !operator<(param_in) );
}

bool CSCSFWVersion::operator <= (const CSCSFWVersion & param_in ) const
{
   return ( !operator>(param_in) );
}


ostream& operator <<(ostream& os, const CSCSFWVersion &param_in)
{

  ios:: fmtflags iosFlags = os.flags(ios::internal|ios::dec|ios::showbase);
  char cFill = os.fill('0');

  os << param_in.m_strName << " = ";
  os << setw(4) << dec << param_in.m_uiMajor;
  os << setw(4) << dec << param_in.m_uiMinor;
  os << setw(4) << dec << param_in.m_uiBuild;
  os << endl;
    
  //restore stream
  os.fill(cFill);
  os.flags(iosFlags);
  
  return os;
}
