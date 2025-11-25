/////////////////////////////////////////////////////////////////////////////
// Name:        svTransport.h
// Purpose:     Virtual memory object that stores structured variable data.
// Author:      Val Greene
// Copyright:   (C) Val Greene 2008
// License:     LTX-Credence propriety source code license
///////////////////////////////////////////////////////////////////////////// 

#ifndef SVTRANSPORT_H
#define SVTRANSPORT_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string>
#include <vector>
#include <Unison.h>	
#include <UnisonGlobals.h>              // global definitions 

//  class for pod data
class podSrc
{
 protected :
  int *m_idata; 
  unsigned *m_udata; 
  double *m_ddata; 
  std::string *m_sdata;
  bool *m_bdata;
  int m_dim0;
  int m_dim1;
  int m_dirty; 
  int m_viewable;

 public:
  podSrc (); // constructor, creates data buffer
  podSrc ( const podSrc & ); // constructor, copies data buffer
  ~podSrc (); // destructor, deletes buffer if necessary
  void zap(); // deletes buffer if necessary
  int isOk() const; // is the data buffer created
  void setDirty(); // sets the dirty flag
  int getMaxDim0() const; // num of "rows"
  int getMaxDim1() const; // number of "columns"
  void setDimensions ( int, int ); // number of sizes for the dimensions
  void setViewable(int); // should the site be viewed?
  int getViewable() const; // is the site viewable ?
  int createInt ( int rows, int cols );  // deletes buffer if necessary, creates data buffer
  int createUnsigned ( int rows, int cols );  // deletes buffer if necessary, creates data buffer
  int createFloat ( int rows, int cols );  // deletes buffer if necessary, creates data buffer
  int createString ( int rows, int cols );  // deletes buffer if necessary, creates data
  int createBool   ( int rows, int cols );  // deletes buffer if necessary, creates data buffer
  int copyInt      ( const int num, const int *data, const bool singleValue = false ); 
  int copyUnsigned ( const int num, const unsigned *data, const bool singleValue = false ); 
  int copyFloat    ( const int num, const double *data, const bool singleValue = false );
  int copyBool     ( const int num, const std::vector<bool> data, const bool singleValue = false );
  int copyBool     ( const int num, const bool *data, const bool singleValue = false );
  int copyString   ( const std::vector<std::string>& data );
  int copyString   (const int num, const std::string& data);
  int getInt(int,int); // returns a value from the buffer
  unsigned getUnsigned(int,int); // returns a value from the buffer
  double getFloat(int,int); // returns a value from the buffer
  const char *getString(int,int); // returns a value from the buffer
  bool getBool(int,int); // returns a value from the buffer
  void setInt(int,int,int); // sets a value in the buffer
  void setUnsigned(int,int,unsigned); // sets a value in the buffer
  void setFloat(int,int,double); // sets a value in the buffer
  void setString(int,int, const std::string& ); // sets a value in the buffer
  void setBool(int,int, bool ); // sets a value in the buffer

  const int *readInt(); // sv write 3-10-2009 VG
  const unsigned *readUnsigned();
  const double *readFloat(); 
  const bool *readBool();

};

 
// this is the container that encapsulates the SV
// data and can be used w/o the need for SM,utlrt.
class svTransport
{
 protected :
  UTL::SV_TYPE m_property_type;        // type of data in SV terms 
  UTL::SV_CONFIG m_property_config;    // variable configuration in SV terms
  UTL::SV_UNIT_RANGE m_property_range; // SV unit range for Float data 
  podSrc *m_sites;                // sites which contain data
  int m_dimensions;               // number of SV dimensions
  int m_dim0_max;                 // maximum dim0 entry
  int m_dim1_max;                 // maximum dim1 entry
  // maximum dim2 entry --technically not avaliable...
  std::string m_svname;                // name of contained sv
  UTL::BasicVar * m_basicvar_ptr; // SV BasicVar ptr
  time_t m_timestamp;             // time context information 3-23-09 VG
  std::string m_filename;   // file the sv comes from
  int m_line;          // line the sv comes from
  int m_serialnum;     // this is the current unison run number
  std::string m_comment;    // sv comment
  double m_v1,m_v2, m_v3, m_v4; // graph viewport 125069
 
  // for ACTIVE_SITES,LOADED_SITES merged view display support
  int m_int_first, m_int_last;  
  unsigned m_unsigned_first, m_unsigned_last;  
  double m_double_first, m_double_last; 
  const char *m_char_first, *m_char_last; 
  bool m_bool_first, m_bool_last;  

 public :
  svTransport();
  virtual ~svTransport();
  
  void setProperties ( UTL::SV_TYPE, UTL::SV_CONFIG, UTL::SV_UNIT_RANGE );
  UTL::SV_TYPE getType();
  UTL::SV_CONFIG getConfig();
  int setDimensions ( int num, int d0max, int d1max );
  void setSVName ( const std::string & );
  const char *getSVName();
  void setVarPtr( UTL::BasicVar * );
  UTL::BasicVar * getVarPtr(); 

  void setContext ( const std::string &file, int line, int ser, time_t attime );
  void setLine ( int );
  int getSerialNumber();
  time_t getTimestamp();
  
  int maxDimension0(); // max number of elements for dimension 0
  int maxDimension1(); // max number of elements for dimension 1

  void setFloat ( UTL::SITE site, int len, const double *Floats );
  void setFloat ( UTL::SITE site, int len, const double Floats );
  void setInt ( UTL::SITE site, int len, const int *Ints);
  void setInt ( UTL::SITE site, int len, const int Ints);
  void setUnsigned ( UTL::SITE site, int len, const unsigned *Unsigneds );
  void setUnsigned ( UTL::SITE site, int len, const unsigned Unsigneds );
  void setBool ( UTL::SITE site, int len, const std::vector<bool> Bools );
  void setBool ( UTL::SITE site, int len, const bool *Bools );
  void setBool ( UTL::SITE site, int len, const bool Bools );
  void setString ( UTL::SITE site, const std::vector<std::string>& Strings);
  void setString ( UTL::SITE site,  int len, const std::string& Strings);

  void setFloat ( UTL::SITE site, int d0, int d1, double podFloat );
  void setInt ( UTL::SITE site, int d0, int d1, int podInt );
  void setUnsigned ( UTL::SITE site, int d0, int d1, unsigned podUnsigned );
  void setString ( UTL::SITE site, int d0, int d1, const char *podString ); 
  void setBool ( UTL::SITE site, int d0, int d1, bool boolString ); 

  double getFloat ( UTL::SITE site, int d0, int d1 );
  int getInt ( UTL::SITE site, int d0, int d1 );
  unsigned getUnsigned ( UTL::SITE site, int d0, int d1 );
  const char *getString ( UTL::SITE site, int d0, int d1 );
  bool getBool ( UTL::SITE site, int d0, int d1 );

  int getAnyString ( char *retstr, UTL::SITE site, int d0, int d1 );
  
  void setSiteViewable ( UTL::SITE site, int value );
  int getSiteViewable ( UTL::SITE site ) const;
  int isSiteOk ( UTL::SITE site ) const;

  const int *readInt( UTL::SITE site );
  const unsigned *readUnsigned( UTL::SITE site );
  const double *readFloat( UTL::SITE site ); 
  const bool *readBool( UTL::SITE site );

};
 

#endif
