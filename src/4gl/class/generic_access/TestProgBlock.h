//================================================================
//TestProgBlock - general test program services
// object finder, pin finder, etc  
//================================================================
#pragma once

#include <vector>
#include <string>
#include <BlockServant.h>
 

class TestProgBlock : public UnisonBlockBase 
{
 public:
  /** Constructor. **/
  TestProgBlock ( const std::string &name ); 
  
  /** Destructor **/
  virtual ~TestProgBlock();  

  // forward token to servant that will handle it.
  int SetServantS ( std::string name, const std::string & ); 
  int GetServantS ( std::string name, std::string & ); 
  
  //report contents
  virtual void DebugDump( const std::string & );  // report
};


class TestProgServantFactory
{
 public :
  TestProgServantFactory();
  ~TestProgServantFactory();
  BlockServant* CreateServant ( const std::string &name );
};


class ObjectFinderServant : public BlockListServant  
{
 protected :
  std::string m_object;
 public:
  ObjectFinderServant ( UnisonBlockBase *, const std::string &datatoken );
  virtual ~ObjectFinderServant();
  int SetAdapterString ( const std::string & ); 
  int GetAdapterString(std::string &str); 
  //report contents
  void DebugDump( const std::string & );  // report
};

class PinAbFinderServant : public BlockItemServant  
{
 public:
  PinAbFinderServant( UnisonBlockBase *, const std::string &datatoken );
  virtual ~PinAbFinderServant();
  int SetAdapterString ( const std::string & ); 
  int GetAdapterString(std::string &str); 
  //report contents
  void DebugDump( const std::string & );  // report
};

class PinPinFinderServant : public BlockListServant  
{
 public:
  PinPinFinderServant( UnisonBlockBase *, const std::string &datatoken );
  virtual ~PinPinFinderServant();
  int SetAdapterString ( const std::string & ); 
  int GetAdapterString(std::string &str); 
  //report contents
  void DebugDump( const std::string & );  // report
};

class PinGroupFinderServant : public BlockListServant  
{
 public:
  PinGroupFinderServant( UnisonBlockBase *, const std::string &datatoken );
  virtual ~PinGroupFinderServant();
  int SetAdapterString ( const std::string & ); 
  int GetAdapterString(std::string &str); 
  //report contents
  void DebugDump( const std::string & );  // report
};

