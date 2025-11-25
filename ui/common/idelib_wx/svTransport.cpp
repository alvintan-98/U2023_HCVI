//
// Copyright (C) LTX-Credence 2008,2009
//               ALL RIGHTS RESERVED
//
// Module: svTransport.cpp
// Created: Sep 4, 2008
// Description:  object to store SV data
//

#ifndef SVTRANSPORT_H
#include <svTransport.h>
#endif

#include <cstring>

using namespace std;

podSrc::podSrc () // constructor, creates data buffer
  : m_idata(NULL), m_udata(NULL), m_ddata(NULL), m_sdata(NULL), m_bdata(NULL),
    m_dim0(0), m_dim1(0), m_dirty(0), m_viewable (0)
{
}

podSrc::podSrc ( const podSrc &instigator )  // constructor, copies data buffer
{
  m_dim0 = instigator.getMaxDim0();
  m_dim1 = instigator.getMaxDim1();
  m_viewable = instigator.getViewable();
  if ( instigator.m_idata ) createInt ( m_dim0, m_dim1 );
  if ( instigator.m_udata ) createUnsigned ( m_dim0, m_dim1 );
  if ( instigator.m_ddata ) createFloat ( m_dim0, m_dim1 );
  if ( instigator.m_sdata ) createString ( m_dim0, m_dim1 );
  if ( instigator.m_bdata ) createBool ( m_dim0, m_dim1 );
  int nn = 0; //copy the data
  int nmax = ( m_dim0 > 0 ? m_dim0 : 1 ) * ( m_dim1 > 0 ? m_dim1 : 1 );
  for ( nn=0; nn<nmax; nn++)
    {
      if (instigator.m_idata) m_idata[nn] = instigator.m_idata[nn];
      if (instigator.m_udata) m_udata[nn] = instigator.m_udata[nn];
      if (instigator.m_ddata) m_ddata[nn] = instigator.m_ddata[nn];
      if (instigator.m_sdata) m_sdata[nn] = instigator.m_sdata[nn];
      if (instigator.m_bdata) m_bdata[nn] = instigator.m_bdata[nn];
    }
}

podSrc::~podSrc ()  // destructor, deletes buffer if necessary
{
  if (m_idata) delete [] m_idata; m_idata = NULL;
  if (m_udata) delete [] m_udata; m_udata = NULL;
  if (m_ddata) delete [] m_ddata; m_ddata = NULL;
  if (m_sdata) delete [] m_sdata; m_sdata = NULL;
  if (m_bdata) delete [] m_bdata; m_bdata = NULL;
}

void podSrc::zap()  // deletes buffer if necessary
{
  if (m_idata) delete [] m_idata; m_idata = NULL;
  if (m_udata) delete [] m_udata; m_udata = NULL;
  if (m_ddata) delete [] m_ddata; m_ddata = NULL;
  if (m_sdata) delete [] m_sdata; m_sdata = NULL;
  if (m_bdata) delete [] m_bdata; m_bdata = NULL;
}

int podSrc::isOk() const // is the data buffer created
{
  if (m_idata) return 1;
  if (m_udata) return 1; 
  if (m_ddata) return 1; 
  if (m_sdata) return 1; 
  if (m_bdata) return 1; 
  return 0;
}

void podSrc::setViewable(int value ) // should the site be viewed?
{
  m_viewable = value;
}

int podSrc::getViewable() const // is the site viewable ?
{
  return m_viewable;
}

void podSrc::setDirty()  // sets the dirty flag
{
  m_dirty = 1; 
}

int podSrc::getMaxDim0() const // num of "rows"
{
  return m_dim0;
}

int podSrc::getMaxDim1() const // number of "columns"
{
  return m_dim1;
}

void podSrc::setDimensions ( int rowsd, int colsd ) // number of sizes for the dimensions
{
  m_dim0 = rowsd;
  m_dim1 = colsd;
}

int podSrc::createInt ( int rows, int cols )  // deletes buffer if necessary, creates data buffer
{
  zap();
  m_dim0 = rows;
  m_dim1 = cols;
  int nmax = ( m_dim0 > 0 ? m_dim0 : 1 ) * ( m_dim1 > 0 ? m_dim1 : 1 );
  if ( nmax > 0 )
    m_idata = new int [nmax+1];
  m_viewable = 1;
  return nmax;
}

int podSrc::createUnsigned ( int rows, int cols )  // deletes buffer if necessary, creates data buffer
{
  zap();
  m_dim0 = rows;
  m_dim1 = cols;
  int nmax = ( m_dim0 > 0 ? m_dim0 : 1 ) * ( m_dim1 > 0 ? m_dim1 : 1 );
  if ( nmax > 0 )
    m_udata = new unsigned [nmax+1];
  m_viewable = 1;
  return nmax;
}

int podSrc::createFloat ( int rows, int cols )  // deletes buffer if necessary, creates data buffer
{
  zap();
  m_dim0 = rows;
  m_dim1 = cols;
  int nmax = ( m_dim0 > 0 ? m_dim0 : 1 ) * ( m_dim1 > 0 ? m_dim1 : 1 );
  if ( nmax > 0 )
    m_ddata = new double [nmax+1];
  m_viewable = 1;
  return nmax;
}

int podSrc::createString ( int rows, int cols )  // deletes buffer if necessary, creates data buffer
{
  zap();
  m_dim0 = rows;
  m_dim1 = cols;
  int nmax = ( m_dim0 > 0 ? m_dim0 : 1 ) * ( m_dim1 > 0 ? m_dim1 : 1 );
  if ( nmax > 0 )
    m_sdata = new string [nmax+1];
  m_viewable = 1;
  //  printf ( "podSrc::createString (%d,%d) max=%d\n", rows, cols, nmax ); 
  return nmax;
}

int podSrc::createBool ( int rows, int cols )  // deletes buffer if necessary, creates data buffer
{
  zap();
  m_dim0 = rows;
  m_dim1 = cols;
  int nmax = ( m_dim0 > 0 ? m_dim0 : 1 ) * ( m_dim1 > 0 ? m_dim1 : 1 );
  if ( nmax > 0 )
    m_bdata = new bool [nmax+1];
  m_viewable = 1;
  return nmax;
}

int podSrc::copyInt ( const int num, const int *data, const bool singleValue )   // deletes buffer if necessary, creates, copies data 
{
    zap();
    if ( num > 0 && data )
    {
        m_idata = new int[num+1];
        unsigned safe_size = (m_dim0 > 0 ? m_dim0 : 1) * (m_dim1 > 0 ? m_dim1 : 1);
        for(unsigned nn = 0; nn < num; ++nn)
        {
            if(nn >= safe_size)
                m_idata[nn] = 0;
            else
            {
                if(singleValue)
                    m_idata[nn] = data[0];
                else
	            m_idata[nn] = data[nn];
            }
        }
        m_viewable = 1;
        return num;
    }
    return -1;
}

int podSrc::copyUnsigned ( const int num, const unsigned *data, const bool singleValue )  // deletes buffer if necessary, creates, copies data
{
    zap();
    if ( num > 0 && data )
    {
        m_udata = new unsigned [num+1];
        unsigned safe_size = (m_dim0 > 0 ? m_dim0 : 1) * (m_dim1 > 0 ? m_dim1 : 1);
      
        for (unsigned nn=0; nn<num; nn++)
        {
            if(nn >= safe_size)
                m_udata[nn] = 0;
            else
            {
                if(singleValue)
                    m_udata[nn] = *data;
                else
                    m_udata[nn] = data[nn];
            }
        }
        m_viewable = 1;
        return num;
    }
    return -1;
}

int podSrc::copyFloat ( const int num, const double *data , const bool singleValue)   // deletes buffer if necessary, creates, copies data
{
    zap();
    if ( num > 0 && data )
    {
        m_ddata = new double [num+1];
        unsigned safe_size = (m_dim0 > 0 ? m_dim0 : 1) * (m_dim1 > 0 ? m_dim1 : 1);
      
        for (unsigned nn = 0; nn < num; ++nn)
        {
            if(nn >= safe_size)
                m_ddata[nn] = 0;
            else
            {
                if(singleValue)
                    m_ddata[nn] = *data;
                else
                    m_ddata[nn] = data[nn];
            }
        }
        m_viewable = 1;
        return num;
    }
    return -1;
}

int podSrc::copyBool ( const int num, const std::vector<bool> data, const bool singleValue )
{
    zap();
    if ( num > 0 && data.size() )
    {
        m_bdata = new bool [num+1];
        for (unsigned nn=0; nn<num; ++nn)
        {
            if(singleValue)
                m_bdata[nn] = data[0];
            else
                m_bdata[nn] = data[nn];
        }
        m_viewable = 1;
        return num;
    }
    return -1;
}


int podSrc::copyBool ( const int num, const bool *data, const bool singleValue )   // deletes buffer if necessary, creates, copies data
{
    zap();
    if ( num > 0 && data )
    {
        m_bdata = new bool [num+1];
        for (unsigned nn=0; nn<num; ++nn)
        {
            if(singleValue)
                m_bdata[nn] = *data;
            else
                m_bdata[nn] = data[nn];
        }
        m_viewable = 1;
        return num;
    }
    return -1;
} 

int podSrc::copyString (const std::vector<std::string>& data)
{
    zap();
    if ( data.size() )
    {
        m_sdata = new std::string [data.size()];
        std::copy(data.begin(), data.end(), m_sdata);
        m_viewable = 1;
        return data.size();
    }
    return -1;
}

int podSrc::copyString (const int num, const std::string& data)
{
    zap();
    std::vector<std::string> tempString(num);
    std::fill(tempString.begin(),tempString.end(),data);
    if ( num > 0 && tempString.size() )
    {
        m_sdata = new std::string [num+1];
        std::copy(tempString.begin(), tempString.end(), m_sdata);
        m_viewable = 1;
        return tempString.size();
    }
    return -1;
}


int podSrc::getInt(int row, int col ) // returns a value from the buffer
{
  int nn = (row * (m_dim0 > 0 ? m_dim0 : 1)) + col; // coordinate in the buffer
  int nmax = ( m_dim0 > 0 ? m_dim0 : 1 ) * ( m_dim1 > 0 ? m_dim1 : 1 );
  if ( nn < nmax && isOk() && m_idata )
    {
      return m_idata[nn];
    }
  return 0;
}

unsigned podSrc::getUnsigned(int row, int col ) // returns a value from the buffer
{
  int nn = (row * (m_dim0 > 0 ? m_dim0 : 1)) + col; // coordinate in the buffer
  int nmax = ( m_dim0 > 0 ? m_dim0 : 1 ) * ( m_dim1 > 0 ? m_dim1 : 1 );
  if ( nn < nmax && isOk() && m_udata )
    {
      return m_udata[nn];
    }
  return 0;
}

double podSrc::getFloat(int row, int col )  // returns a value from the buffer
{
  int nn = (row * (m_dim0 > 0 ? m_dim0 : 1)) + col; // coordinate in the buffer
  int nmax = ( m_dim0 > 0 ? m_dim0 : 1 ) * ( m_dim1 > 0 ? m_dim1 : 1 );
   if ( nn < nmax && isOk() && m_ddata )
    {
      //     fprintf ( stderr, "podSrc::getFloat(%d,%d) nn=%d, nmax=%d == %g\n", row, col, nn, nmax, m_ddata[nn] );
      return m_ddata[nn];
    }
  return 0;
}

const char *podSrc::getString(int row, int col )  // returns a value from the buffer
{
  int nn = (row * (m_dim0 > 0 ? m_dim0 : 1)) + col; // coordinate in the buffer
  int nmax = ( m_dim0 > 0 ? m_dim0 : 1 ) * ( m_dim1 > 0 ? m_dim1 : 1 );
  if ( nn < nmax && isOk() && m_sdata )
    {
//       printf ( "podSrc::getString[%d] r%d,c%d nmax=%d == %s\n",
// 	       nn, row, col, nmax, m_sdata[nn].c_str() );
      return (const char*) m_sdata[nn].c_str();
    }
  return NULL;
}

bool podSrc::getBool(int row, int col )  // returns a value from the buffer
{
  int nn = (row * (m_dim0 > 0 ? m_dim0 : 1)) + col; // coordinate in the buffer
  int nmax = ( m_dim0 > 0 ? m_dim0 : 1 ) * ( m_dim1 > 0 ? m_dim1 : 1 );
  if ( nn < nmax && isOk() && m_bdata )
    {
      return m_bdata[nn];
    }
  return false;
}
void podSrc::setInt( int row, int col, int value )  // sets a value in the buffer
{
  int nn = (row * (m_dim0 > 0 ? m_dim0 : 1)) + col; // coordinate in the buffer
  int nmax = ( m_dim0 > 0 ? m_dim0 : 1 ) * ( m_dim1 > 0 ? m_dim1 : 1 );
  if ( nn < nmax && isOk() && m_idata )
    {
      setDirty();
      m_idata[nn] = value;
    }
}

void podSrc::setUnsigned(int row, int col, unsigned value )  // sets a value in the buffer
{
  int nn = (row * (m_dim0 > 0 ? m_dim0 : 1)) + col; // coordinate in the buffer
  int nmax = ( m_dim0 > 0 ? m_dim0 : 1 ) * ( m_dim1 > 0 ? m_dim1 : 1 );
  if ( nn < nmax && isOk() && m_udata )
    {
      setDirty();
      m_udata[nn] = value;
    }
}

void podSrc::setFloat(int row, int col, double value )  // sets a value in the buffer
{
  int nn = (row * (m_dim0 > 0 ? m_dim0 : 1)) + col; // coordinate in the buffer
  int nmax = ( m_dim0 > 0 ? m_dim0 : 1 ) * ( m_dim1 > 0 ? m_dim1 : 1 );
  if ( nn < nmax && isOk() && m_ddata )
    {
      setDirty();
      m_ddata[nn] = value;
    }
}

void podSrc::setString(int row, int col, const string &value )  // sets a value in the buffer
{ 
  int nn = (row * (m_dim0 > 0 ? m_dim0 : 1)) + col; // coordinate in the buffer
  int nmax = ( m_dim0 > 0 ? m_dim0 : 1 ) * ( m_dim1 > 0 ? m_dim1 : 1 );
//   printf ( "podSrc::setString ([%d] r%d,c%d, `%s`) m=%d, isok=%d sd=0x%X\n",
// 	   nn, row, col, value.c_str(), nmax, isOk(), m_sdata );
    if ( nn < nmax && isOk() && m_sdata )
    {
      setDirty();
//   printf ( "podSrc::setString ([%d] r%d,c%d, `%s`) m=%d, isok=%d\n",
// 	   nn, row, col, value.c_str(), nmax, isOk() );
      m_sdata[nn] = (const char *)value.c_str();
    }
}

void podSrc::setBool(int row, int col, bool value )  // sets a value in the buffer
{
  int nn = (row * (m_dim0 > 0 ? m_dim0 : 1)) + col; // coordinate in the buffer
  int nmax = ( m_dim0 > 0 ? m_dim0 : 1 ) * ( m_dim1 > 0 ? m_dim1 : 1 );
  if ( nn < nmax && isOk() && m_bdata )
    {
      setDirty();
      m_bdata[nn] = value;
    }
}

const int *podSrc::readInt() 
{
  return m_idata;
}
const unsigned *podSrc::readUnsigned() 
{
  return m_udata;
}
const double *podSrc::readFloat() 
{
  return m_ddata;
}
const bool *podSrc::readBool() 
{
  return m_bdata;
}

  
svTransport::svTransport() 
  : m_property_type(SV_TYPE_NONE),     // type of data in SV terms 
    m_property_config(SV_CONFIG_NONE),   // variable configuration in SV terms
    m_property_range(SV_RANGE_AUTO),    // SV unit range for Float data 
    m_sites(NULL),          // sites which contain data
    m_dimensions(0),        // number of SV dimensions
    m_dim0_max(0),          // maximum dim0 entry
    m_dim1_max(0),          // maximum dim1 entry
    m_svname(),             // name of the sv in user source code
    m_basicvar_ptr(),       // ptr for the sv
    m_timestamp(0),         // time context information 3-23-09 VG
    m_filename(),           // file the sv comes from
    m_line(-1),             // line the sv comes from
    m_serialnum(-1),        // this is the current unison run number
    m_comment(),            // sv comment
    m_v1(0.0),
    m_v2(0.0), 
    m_v3(0.0), 
    m_v4(0.0),
    m_int_first(0), m_int_last(0), 
    m_unsigned_first(0), m_unsigned_last(0), 
    m_double_first(0.0), m_double_last(0.0),
    m_char_first(NULL), m_char_last(NULL),
    m_bool_first(false), m_bool_last(false) 
{
  m_sites = new podSrc[MAX_SUPPORTED_SITES]; // make the data caches
}


svTransport::~svTransport()
{
  if (m_sites)
    delete [] m_sites;
}
    
void svTransport::setProperties ( SV_TYPE stype, SV_CONFIG sconf, SV_UNIT_RANGE srang )
{
  m_property_type = stype;     // type of data in SV terms 
  m_property_config = sconf;   // variable configuration in SV terms
  m_property_range = srang;    // SV unit range for Float data 
}

int svTransport::getSerialNumber() 
{
  return m_serialnum;
}

time_t svTransport::getTimestamp() 
{
  return m_timestamp;
}

void svTransport::setContext ( const string &file, int line, int ser, time_t attime )
{
  m_filename = file;
  m_line = line;
  m_serialnum = ser;
  m_timestamp = attime;
}

void svTransport::setSVName ( const string &name ) {  m_svname = name; }

const char *svTransport::getSVName() { return m_svname.c_str(); }

void svTransport::setVarPtr( UTL::BasicVar * ptr ){ m_basicvar_ptr = ptr; }

UTL::BasicVar * svTransport::getVarPtr() { return m_basicvar_ptr; }

SV_TYPE svTransport::getType() { return m_property_type; }

SV_CONFIG svTransport::getConfig() { return m_property_config; }

int svTransport::setDimensions ( int num, int d0max, int d1max ) 
{
  m_dimensions = num; // number of SV dimensions
  m_dim0_max = d0max; // maximum dim0 entry
  m_dim1_max = d1max; // maximum dim1 entry
  int nn = 0;
  for ( nn=SITE_1; nn<MAX_SUPPORTED_SITES; nn++) // broadcast change
    {
      m_sites[nn].setDimensions ( m_dim0_max, m_dim1_max ); 
    }  
  return 0;
}

int svTransport::maxDimension0() { return m_dim0_max; }  // max number of elements for dimension 0

int svTransport::maxDimension1() { return m_dim1_max; }  // max number of elements for dimension 1

// copy in data from SVs
void svTransport::setFloat ( SITE site, int len, const double *Floats )
{
  if ( site < MAX_SUPPORTED_SITES && site > NO_SITES )
    {
      m_sites[site].copyFloat ( len, Floats ); 
    } 
}

void svTransport::setFloat ( SITE site, int len, const double Floats )
{
    double tempFloat = Floats;
    if ( site < MAX_SUPPORTED_SITES && site > NO_SITES )
    {
      m_sites[site].copyFloat ( len, &tempFloat, true );
    }
}


void svTransport::setInt ( SITE site, int len, const int *Ints )
{
    if ( site < MAX_SUPPORTED_SITES && site > NO_SITES )
    {
      m_sites[site].copyInt ( len, Ints ); 
    } 
}

void svTransport::setInt ( SITE site, const int len, const int Ints )
{
    int tempInt = Ints;
    if ( site < MAX_SUPPORTED_SITES && site > NO_SITES )
    {
        m_sites[site].copyInt ( len, &tempInt, true);
    }
}

void svTransport::setUnsigned ( SITE site, int len, const unsigned *Unsigneds )
{
    if ( site < MAX_SUPPORTED_SITES && site > NO_SITES )
    {
        m_sites[site].copyUnsigned ( len, Unsigneds ); 
    } 
}

void svTransport::setUnsigned ( SITE site, int len, const unsigned Unsigneds )
{
    unsigned tempU = Unsigneds;
    if ( site < MAX_SUPPORTED_SITES && site > NO_SITES )
    {
        m_sites[site].copyUnsigned ( len, &tempU, true );
    }
}


void svTransport::setBool ( SITE site, int len, const std::vector<bool> Bools )
{
  if ( site < MAX_SUPPORTED_SITES && site > NO_SITES )
    {
      m_sites[site].copyBool ( len, Bools );
    }
}

void svTransport::setBool ( SITE site, int len, const bool *Bools )
{
  if ( site < MAX_SUPPORTED_SITES && site > NO_SITES )
    {
      m_sites[site].copyBool ( len, Bools ); 
    } 
}

void svTransport::setBool ( SITE site, int len, const bool Bools )
{
    bool tempBool = Bools;
    if ( site < MAX_SUPPORTED_SITES && site > NO_SITES )
    {
        m_sites[site].copyBool ( len, &tempBool, true );
    }
}

void svTransport::setString ( SITE site, const std::vector<std::string>& Strings )
{
    if ( site < MAX_SUPPORTED_SITES && site > NO_SITES )
    {
        m_sites[site].copyString (Strings);
    }
}

void svTransport::setString ( SITE site, int len, const std::string& Strings )
{
    if ( site < MAX_SUPPORTED_SITES && site > NO_SITES )
    {
        m_sites[site].copyString (len, Strings);
    }
}



void svTransport::setFloat ( SITE site, int d0, int d1, double podFloat ) 
{  
  int nn = 0;
  if ( site == LOADED_SITES ) // signal to do all
    {
      for ( nn=SITE_1; nn<MAX_SUPPORTED_SITES; nn++)
	{
	  if (!m_sites[nn].isOk() ) m_sites[nn].createFloat ( m_dim0_max, m_dim1_max ); 
	  m_sites[nn].setFloat( d0,d1, podFloat );
	}
    }
  else if (site == ACTIVE_SITES ) // do ones that are "active" (viewable)  
    {
      for ( nn=SITE_1; nn<MAX_SUPPORTED_SITES; nn++)
	{
	  if ( getSiteViewable((SITE)nn) )
	    {
	      if (!m_sites[nn].isOk() ) m_sites[nn].createFloat ( m_dim0_max, m_dim1_max ); 
	      m_sites[nn].setFloat( d0,d1, podFloat );
	    }
	}
    }
  else if ( site < MAX_SUPPORTED_SITES && site > NO_SITES )
    {
      if (!m_sites[site].isOk() ) m_sites[site].createFloat ( m_dim0_max, m_dim1_max ); 
      m_sites[site].setFloat( d0,d1, podFloat ); 
    } 
}

void svTransport::setInt ( SITE site, int d0, int d1, int podInt ) 
{
  int nn = 0;
  if (site == LOADED_SITES ) // signal to do all 
    {
      for ( nn=SITE_1; nn<MAX_SUPPORTED_SITES; nn++)
	{
	  if (!m_sites[nn].isOk() ) m_sites[nn].createInt ( m_dim0_max, m_dim1_max ); 
	  m_sites[nn].setInt( d0,d1, podInt );
	}
    }
  else if (site == ACTIVE_SITES ) // do ones that are "active" (viewable)
    {
      for ( nn=SITE_1; nn<MAX_SUPPORTED_SITES; nn++)
	{
	  if ( getSiteViewable((SITE)nn) )
	    {
	      if (!m_sites[nn].isOk() ) m_sites[nn].createInt ( m_dim0_max, m_dim1_max ); 
	      m_sites[nn].setInt( d0,d1, podInt );
	    }
	}
    }  
  else if (site < MAX_SUPPORTED_SITES && site > NO_SITES )
    {
      if (!m_sites[site].isOk() ) m_sites[site].createInt ( m_dim0_max, m_dim1_max ); 
      m_sites[site].setInt( d0,d1, podInt );
    }  
}

void svTransport::setUnsigned ( SITE site, int d0, int d1, unsigned podUnsigned ) 
{
  if (site == LOADED_SITES ) // signal to do all 
    {
      int nn = 0;
      for ( nn=SITE_1; nn<MAX_SUPPORTED_SITES; nn++)
	{
	  if (!m_sites[nn].isOk() ) m_sites[nn].createUnsigned( m_dim0_max, m_dim1_max ); 
	  m_sites[nn].setUnsigned( d0,d1, podUnsigned );
	}
    }
  else if (site == ACTIVE_SITES ) // do ones that are "active" (viewable)
    {
      int nn = 0;
      for ( nn=SITE_1; nn<MAX_SUPPORTED_SITES; nn++)
	{
	  if ( getSiteViewable((SITE)nn) )
	    {
	      if (!m_sites[nn].isOk() ) m_sites[nn].createUnsigned( m_dim0_max, m_dim1_max ); 
	      m_sites[nn].setUnsigned( d0,d1, podUnsigned );
	    }
	}
    }
  else if (site < MAX_SUPPORTED_SITES && site > NO_SITES )
    {
      if (!m_sites[site].isOk() ) m_sites[site].createUnsigned( m_dim0_max, m_dim1_max  ); 
      m_sites[site].setUnsigned( d0,d1, podUnsigned );  
    }
}

void svTransport::setString ( SITE site, int d0, int d1, const char *podString ) 
{
//   printf ( "svTransport::setString (%d,%d,%d,`%s`)0 \n", 
// 	   (int)site, d0, d1, podString?podString:"(null)" ); 

  if (site == LOADED_SITES ) // signal to do all 
    {
      int nn = 0;
      for ( nn=SITE_1; nn<MAX_SUPPORTED_SITES; nn++)
	{
	  if (!m_sites[nn].isOk() ) m_sites[nn].createString( m_dim0_max, m_dim1_max ); 
	  m_sites[nn].setString( d0,d1, podString );
	}
    }
  else if (site == ACTIVE_SITES ) // do ones that are "active" (viewable)
    {
      int nn = 0;
      for ( nn=SITE_1; nn<MAX_SUPPORTED_SITES; nn++)
	{
	  if ( getSiteViewable((SITE)nn) )
	    {
	      if (!m_sites[nn].isOk() ) m_sites[nn].createString( m_dim0_max, m_dim1_max ); 
	      m_sites[nn].setString( d0,d1, podString );
	    }
	}
    }
  else if (site < MAX_SUPPORTED_SITES && site > NO_SITES ) // do single site
    {
//   printf ( "svTransport::setString (%d,%d,%d,%s)3 sok=%d\n", 
// 	   (int)site, d0, d1, podString?podString:"(null)", m_sites[site].isOk() ); 
      if (!m_sites[site].isOk() ) m_sites[site].createString( m_dim0_max, m_dim1_max ); 
      m_sites[site].setString( d0, d1, podString );
    }
}

void svTransport::setBool ( SITE site, int d0, int d1, bool podBool ) 
{
  int nn = 0;
  if (site == LOADED_SITES ) // signal to do all 
    {
      for ( nn=SITE_1; nn<MAX_SUPPORTED_SITES; nn++)
	{
	  if (!m_sites[nn].isOk() ) m_sites[nn].createBool ( m_dim0_max, m_dim1_max ); 
	  m_sites[nn].setBool( d0,d1, podBool );
	}
    }
  else if (site == ACTIVE_SITES ) // do ones that are "active" (viewable)
    {
      for ( nn=SITE_1; nn<MAX_SUPPORTED_SITES; nn++)
	{
	  if ( getSiteViewable((SITE)nn) )
	    {
	      if (!m_sites[nn].isOk() ) m_sites[nn].createBool ( m_dim0_max, m_dim1_max ); 
	      m_sites[nn].setBool( d0,d1, podBool );
	    }
	}
    }  
  else if (site < MAX_SUPPORTED_SITES && site > NO_SITES )
    {
      if (!m_sites[site].isOk() ) m_sites[site].createBool ( m_dim0_max, m_dim1_max ); 
      m_sites[site].setBool( d0,d1, podBool );
    }  
}

double svTransport::getFloat ( SITE site, int d0, int d1 )
{
  if (site >= SITE_1 && site < MAX_SUPPORTED_SITES )
    return m_sites[site].getFloat( d0,d1 );  
  return 0.0;
}

int svTransport::getInt ( SITE site, int d0, int d1 ) 
{
  if (site >= SITE_1 && site < MAX_SUPPORTED_SITES )
    return m_sites[site].getInt( d0,d1 );  
  return 0;
}

unsigned svTransport::getUnsigned ( SITE site, int d0, int d1 ) 
{
  if (site >= SITE_1 && site < MAX_SUPPORTED_SITES )
    return m_sites[site].getUnsigned( d0,d1 );  
  return 0;
}

const char *svTransport::getString ( SITE site, int d0, int d1 ) 
{
  //  printf ( "svTransport::getString (%d,%d,%d)\n", (int)site, d0, d1 );
  if (site >= SITE_1 && site < MAX_SUPPORTED_SITES )
    {
//       printf ( "svTransport::getString (%d,%d,%d) = %s\n",
//  (int)site, d0, d1, m_sites[site].getString( d0,d1 )?m_sites[site].getString( d0,d1 ):"(null)" );
      
    return m_sites[site].getString( d0,d1 );
    }  
  return NULL;
}

bool svTransport::getBool ( SITE site, int d0, int d1 ) 
{
  if (site >= SITE_1 && site < MAX_SUPPORTED_SITES )
    return m_sites[site].getBool( d0,d1 );  
  return false;
}


// for the SITE argument : 
// LOADED_SITES = all sites with values will be interrogated
// ACTIVE_SITES = only viewed (and valued) sites will be interrogated
// SITE_1 - SITE_64 = only the arg sites will be interrogated
// NO_SITES or MAX_SUPPORTED_SITES = no action, return ""
// technically, if there is only 1 site viewed in the ACTIVE_SITES,
//   it should behave as a single site was selected.
int svTransport::getAnyString ( char *return_str, SITE site, int d0, int d1 )
{
  int nn = (int)NO_SITES;  // general site counter
  int aok = 0;             // number of active (viewed sites) 
  int setfirst = false;    // flag for ranged value generation
  //SITE lastsite = NO_SITES; // last site that has value(s)
  SITE do_site = site;

  if ( return_str == NULL ) return 1; // input failed, return, next time pass in something
  *return_str = '\0'; // clear it

 
  if (do_site == LOADED_SITES ) // signal to do all valid 
    {
      //  printf ("svTransport::getAnyString (%d,%d,%d)LOADED_SITES \n", (int) site,  d0,  d1 );
      for ( nn=SITE_1; nn<MAX_SUPPORTED_SITES; nn++)
 	{
	  if ( isSiteOk((SITE)nn ) )
	    {
	      if ( m_property_type == SV_INT
		   || m_property_type == SV_ENUM // 126393
		   || m_property_type == SV_PIN )
		{
		  if ( setfirst == false )
		    {
		      m_int_first = getInt((SITE)nn, d0, d1);
		      m_int_last = m_int_first;
		      setfirst = true;
		    }
		  else
		    {
		      int nexti = getInt((SITE)nn, d0, d1);
		      if (nexti < m_int_first ) m_int_first = nexti;
		      if (nexti > m_int_last ) m_int_last = nexti;
		    }
		}
	      else if (  m_property_type == SV_BOOL )
		{
		  if ( setfirst == false )
		    {
		      m_bool_first = getBool((SITE)nn, d0, d1);
		      m_bool_last = m_bool_first;
		      setfirst = true;
		    }
		  else
		    {
		      bool nextb = getBool((SITE)nn, d0, d1);
		      if (nextb != m_int_first ) m_int_last = nextb;
		    }
		}
	      else if ( m_property_type == SV_UINT )
		{
		  if ( setfirst == false ) 
		    {
		      m_unsigned_first = getUnsigned((SITE)nn, d0, d1);;
		      m_unsigned_last = m_unsigned_first;
		      setfirst = true;
		    }
		  else
		    {
		      unsigned nextu = getUnsigned((SITE)nn, d0, d1);
		      if (nextu < m_unsigned_first ) m_unsigned_first = nextu;
		      if (nextu > m_unsigned_last ) m_unsigned_last = nextu;
		    }
		}
	      if ( m_property_type == SV_FLOAT )
		{ 
		  if ( setfirst == false ) 
		    {
		      m_double_first = getFloat((SITE)nn, d0, d1);
		      m_double_last = m_double_first;
		      setfirst = true;
		    }
		  else
		    {
		      double nextf = getFloat((SITE)nn, d0, d1);
		      if (nextf < m_double_first ) m_double_first = nextf;
		      if (nextf > m_double_last) m_double_last = nextf;
		    }
		}
	      if ( m_property_type == SV_STRING  
		   || m_property_type == SV_OBJECT ) // this is a llittle hackish...
		{
		  if ( m_char_first == NULL )
		    m_char_first = getString ((SITE)nn, d0, d1); 
		  
		  if ( getString ((SITE)nn, d0, d1) )
		    m_char_last = getString ((SITE)nn, d0, d1);
		}
	    } 
	}
      if ( m_property_type == SV_INT
	   || m_property_type == SV_ENUM // 126393
	   || m_property_type == SV_PIN )
	{
	  sprintf ( return_str, "%d..%d", (signed int)m_int_first, (signed int)m_int_last );
	}
      else if ( m_property_type == SV_BOOL )
	{
	  sprintf ( return_str, "%s..%s", m_unsigned_first ? "true" : "false", 
		    m_unsigned_last ? "true" : "false");
	}
      else if ( m_property_type == SV_UINT )
	{
	  sprintf ( return_str, "%u..%u", (unsigned int) m_unsigned_first, (unsigned int)m_unsigned_last );
	}
      else if ( m_property_type == SV_FLOAT )
	{ 
	  sprintf ( return_str, "%f..%f", m_double_first, m_double_last );
	}
      else if ( m_property_type == SV_STRING  
		|| m_property_type == SV_OBJECT )
	{
	  sprintf ( return_str, "%s..%s", m_char_first?m_char_first:"", m_char_last?m_char_last:"" );
	}
      else
	{
	  sprintf ( return_str, "%s", "???" );
	  return 1; // failed
	}      
    }
  else if (do_site == ACTIVE_SITES ) // signal to do all valid 
    {
       for ( nn=SITE_1; nn<MAX_SUPPORTED_SITES; nn++)
 	{
 	  if ( isSiteOk((SITE)nn ) && getSiteViewable((SITE)nn) )
	    {
//   printf ("svTransport::getAnyString (%d,%d,%d) ACTIVE_SITES %d\n", 
// 	  (int) site, d0, d1, (int) nn );
	      if ( m_property_type == SV_INT
		   || m_property_type == SV_ENUM // 126393
		   || m_property_type == SV_PIN )
		{
		  if ( setfirst == false )
		    {
		      m_int_first = getInt((SITE)nn, d0, d1);
		      m_int_last = m_int_first;
		      setfirst = true;
		    }
		  else
		    {
		      int nexti = getInt((SITE)nn, d0, d1);
		      if (nexti < m_int_first ) m_int_first = nexti;
		      if (nexti > m_int_last ) m_int_last = nexti;
		    }
		}
	      else if ( m_property_type == SV_BOOL )
		{
		  if ( setfirst == false )
		    {
		      m_bool_first = getBool((SITE)nn, d0, d1);
		      m_bool_last = m_bool_first;
		      setfirst = true;
		    }
		  else
		    {
		      bool nextb = getBool((SITE)nn, d0, d1);
		      if (nextb != m_bool_first ) m_bool_last = nextb;
		    }
		}
	      else if ( m_property_type == SV_UINT )
		{
		  if ( setfirst == false ) 
		    {
		      m_unsigned_first = getUnsigned((SITE)nn, d0, d1);;
		      m_unsigned_last = m_unsigned_first;
		      setfirst = true;
		    }
		  else
		    {
		      unsigned nextu = getUnsigned((SITE)nn, d0, d1);
		      if (nextu < m_unsigned_first ) m_unsigned_first = nextu;
		      if (nextu > m_unsigned_last ) m_unsigned_last = nextu;
		    }
		}
	      else if ( m_property_type == SV_FLOAT )
		{ 
		  if ( setfirst == false ) 
		    {
		      m_double_first = getFloat((SITE)nn, d0, d1);
		      m_double_last = m_double_first;
		      setfirst = true;
		    }
		  else
		    {
		      double nextf = getFloat((SITE)nn, d0, d1);
		      if (nextf < m_double_first ) m_double_first = nextf;
		      if (nextf > m_double_last) m_double_last = nextf;
		    }
		}
	      else if ( m_property_type == SV_STRING  
		   || m_property_type == SV_OBJECT ) // this is a llittle hackish...
		{
		  if ( setfirst == false ) 
		    {
		      //   if ( m_char_first == NULL )
			{
			  m_char_first = getString ((SITE)nn, d0, d1); 
			  setfirst = true;
			}
		    }
		  else
		    {
		      if ( getString ((SITE)nn, d0, d1) )
			m_char_last = getString ((SITE)nn, d0, d1);
		    }
		}
	      aok++; // count num visible
	      //lastsite = (SITE)nn; // last visible site
	    } 
	}

      // check number visible ...
      // if its 0, we bail.
      // if its == 1, the we only show 1 value
      // if its > 1 then we do the prime directive and show a range 
      if ( aok == 0 ) // none visible
	{
	  return_str[0] = '\0';
	  return 1;
	}
      
      if ( m_property_type == SV_INT
	   || m_property_type == SV_ENUM // 126393
	   || m_property_type == SV_PIN )
	{
	  if (aok == 1) 
	    sprintf ( return_str, "%d", (signed int)m_int_first );
	  else
	    sprintf ( return_str, "%d..%d", (signed int)m_int_first, (signed int)m_int_last );
	}
      else if ( m_property_type == SV_BOOL )
	{
	  if (aok == 1) 
	    sprintf ( return_str, "%s", m_bool_first ? "true" : "false" ); 
	  else
	    sprintf ( return_str, "%s..%s", m_bool_first ? "true" : "false", m_bool_last ? "true" : "false");
	}
      else if ( m_property_type == SV_UINT )
	{
	  if (aok == 1) 
	    sprintf ( return_str, "%u", (unsigned int) m_unsigned_first ); 
	  else
	    sprintf ( return_str, "%u..%u", (unsigned int) m_unsigned_first, (unsigned int)m_unsigned_last );
	}
      else if ( m_property_type == SV_FLOAT )
	{ 
	  if (aok == 1) 
	    sprintf ( return_str,"%f", m_double_first  );  
	  else
	    sprintf ( return_str, "%f..%f", m_double_first, m_double_last );
	}
      else if ( m_property_type == SV_STRING  
		|| m_property_type == SV_OBJECT )
	{
	  if (aok == 1) 
	    sprintf ( return_str, "%s", m_char_first?m_char_first:"" ); 
	  else
	    sprintf ( return_str, "%s..%s", m_char_first?m_char_first:"", m_char_last?m_char_last:"" );
	}
      else
	{
	  sprintf ( return_str, "%s", "???" );
	  return 1; // failed
	}      
    }
  else if ( do_site < MAX_SUPPORTED_SITES && do_site > NO_SITES ) // do a single site
    {
      // printf ("svTransport::getAnyString (%d,%d,%d) Single site %d \n", (int) site, d0,  d1, (int)do_site );
      if ( isSiteOk (do_site) )
	{
	  if (m_property_type == SV_INT
	      || m_property_type == SV_ENUM // 126393
	      || m_property_type == SV_PIN )
	    {
	      sprintf ( return_str, "%d", (signed int)getInt(do_site, d0, d1) );
	    }
	  else if (m_property_type == SV_BOOL )
	    {
	      sprintf ( return_str, "%s", getBool(do_site, d0, d1) ? "true" : "false" );
	    }
	  else if (m_property_type == SV_UINT )
	    {
	      sprintf ( return_str, "%u", (unsigned int)getUnsigned(do_site, d0, d1) );
	    }
	  else if (m_property_type == SV_FLOAT )
	    { 
	      sprintf ( return_str, "%f", getFloat(do_site, d0, d1) );
	    }
	  else if (m_property_type == SV_STRING  
		   || m_property_type == SV_OBJECT )
	    {
	      const char *what = getString (do_site,d0,d1);
	      sprintf ( return_str, "%s", what?what:"" );
	    }
	  else
	    {
	      sprintf ( return_str, "%s", "???" );
	      return 1; // failed
	    }
	}
      else
	{
	  sprintf ( return_str, "%s", "NOK" );
	  return 1; // failed
	}
    }
  return 0;
}

void svTransport::setSiteViewable ( SITE site, int value )
{
  if (site == 0) // signal to do all ??
    {
      int nn = 0;
      for ( nn=1; nn<MAX_SUPPORTED_SITES; nn++)
	m_sites[nn].setViewable(value);
    }
  else if (site < MAX_SUPPORTED_SITES )
	m_sites[site].setViewable(value);
}

int svTransport::getSiteViewable ( SITE site ) const
{
  if (site >= 1 && site < MAX_SUPPORTED_SITES && isSiteOk(site) )
    return m_sites[site].getViewable();  
  return 0;
}
 
int svTransport::isSiteOk ( SITE site ) const
{
  if (site >= 1 && site < MAX_SUPPORTED_SITES )
    return m_sites[site].isOk();
  return false;
}

const int *svTransport::readInt( SITE site ) 
{
  if (site >= 1 && site < MAX_SUPPORTED_SITES )
    return m_sites[site].readInt();
  return NULL;
}

const unsigned *svTransport::readUnsigned( SITE site ) 
{
  if (site >= 1 && site < MAX_SUPPORTED_SITES )
    return m_sites[site].readUnsigned();
  return NULL;
}

const double *svTransport::readFloat( SITE site ) 
{
  if (site >= 1 && site < MAX_SUPPORTED_SITES )
    return m_sites[site].readFloat();
  return NULL;
}

const bool *svTransport::readBool( SITE site ) 
{
  if (site >= 1 && site < MAX_SUPPORTED_SITES )
    return m_sites[site].readBool();
  return NULL;
}
