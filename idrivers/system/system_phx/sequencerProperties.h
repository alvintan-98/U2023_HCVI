#ifndef SYSTEM_PHX_SEQ_PROPERTIES_H
#define SYSTEM_PHX_SEQ_PROPERTIES_H
///////////////////////////////////////////////////////
// SEQuencer Properties for SYSTEM driver on Phoenix
///////////////////////////////////////////////////////

#include "UTLPropertyS.h"
#include "UTLSysSupport.h"
#include "UTLPropertyPM1D.h"

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

class UTL_PROPERTY_MANAGER; // forward declaration

//---------------------------------------------------------------------------
// Property               TASK   Syntax
//---------------------------------------------------------------------------
// SYSTEM_PR_SEQ_TIMEOUT  n/a    SEQ.SetTimeout(time)
//                               SEQ.GetTimeout()
//---------------------------------------------------------------------------
class SYSTEM_PR_SEQ_TIMEOUT_PHX : public UTL_PROPERTY_FLOAT_S 
{
public:
  SYSTEM_PR_SEQ_TIMEOUT_PHX();

  void GetConstraints(double &min, double &max) const;
};

//---------------------------------------------------------------------------
// Property                   TASK                               Syntax
//---------------------------------------------------------------------------
// SYSTEM_PR_SEQ_DELAY_SETUP  SYSTEM_SEQ_QUEUE_DELAY_TASK        SEQ.QueueDelay(DelayName, Time)
//                            SYSTEM_SEQ_WAIT_QUEUED_DELAY_TASK  SEQ.Wait(DelayName)
//                            SYSTEM_SEQ_WAIT_DELAY_TASK         SEQ.Wait(1.0)
//---------------------------------------------------------------------------
class SYSTEM_PR_SEQ_DELAY_SETUP_PHX : public UTL_PROPERTY_STRUCT
{
public:
  SYSTEM_PR_SEQ_DELAY_SETUP_PHX(UTL_PROPERTY_MANAGER const *const propMgr) :
    UTL_PROPERTY_STRUCT(SYSTEM_PR_SEQ_DELAY_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY)),
    propMgr(propMgr)
  {}

  bool Validate(UTL_GENERIC_STRUCT const &value) const;
  void Write(UTL_GENERIC_STRUCT const &value);

private:
  UTL_PROPERTY_MANAGER const *const propMgr;
};

//---------------------------------------------------------------------------
// Property             TASK                             Syntax
//---------------------------------------------------------------------------
// SYSTEM_PR_SEQ_SETUP  SYSTEM_SEQ_BEGIN_RECORDING_TASK  SEQ.BeginRecording()
//                      SYSTEM_SEQ_END_RECORDING_TASK    SEQ.EndRecording()
//                      SYSTEM_SEQ_DELETE_TASK           SEQ.Delete()
//                      SYSTEM_SEQ_DELETE_ALL_TASK       SEQ.DeleteAll()
//                      SYSTEM_SEQ_START_TASK            SEQ.Start()
//                      SYSTEM_SEQ_STOP_TASK             SEQ.Stop()
//---------------------------------------------------------------------------
class SYSTEM_PR_SEQ_SETUP_PHX : public UTL_PROPERTY_STRUCT
{
public:
  SYSTEM_PR_SEQ_SETUP_PHX(UTL_PROPERTY_MANAGER *const propMgr) :
    UTL_PROPERTY_STRUCT(SYSTEM_PR_SEQ_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY)),
    propMgr(propMgr)
 {}

  bool Validate(UTL_GENERIC_STRUCT const &value) const;
  void Write(UTL_GENERIC_STRUCT const &value);

protected:
  UTL_PROPERTY_MANAGER *const propMgr;
  std::map<StringS, int> storedStateMap;
};

//---------------------------------------------------------------------------
// Property            TASK   Syntax
//---------------------------------------------------------------------------
// SYSTEM_PR_SEQ_WAIT  n/a    SEQ.Wait()
//---------------------------------------------------------------------------
class SYSTEM_PR_SEQ_WAIT_PHX : public UTL_PROPERTY_BOOL_S
{
public:
  SYSTEM_PR_SEQ_WAIT_PHX(UTL_PROPERTY_MANAGER *const propMgr) :
    UTL_PROPERTY_BOOL_S(SYSTEM_PR_SEQ_WAIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), true),
    propMgr(propMgr)
  {}

  void Read(BoolS &value);

private:
  UTL_PROPERTY_MANAGER *const propMgr;
};

//---------------------------------------------------------------------------
// Property                     TASK                          Syntax
//---------------------------------------------------------------------------
// SYSTEM_PR_SEQ_TRIGGER_SETUP  SYSTEM_SEQ_WAIT_TRIGGER_TASK  SEQ.WaitForTrigger(pin)
//---------------------------------------------------------------------------
class SYSTEM_PR_SEQ_TRIGGER_SETUP_PHX : public UTL_PROPERTY_STRUCT_PINML
{
public:
  SYSTEM_PR_SEQ_TRIGGER_SETUP_PHX(UTL_PROPERTY_MANAGER *const propMgr) :
    UTL_PROPERTY_STRUCT_PINML(SYSTEM_PR_SEQ_TRIGGER_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY)),
    propMgr(propMgr)
  {}

  bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
  void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

private:
  UTL_PROPERTY_MANAGER *const propMgr;
};

//---------------------------------------------------------------------------
//        Property                      TASK                          Syntax
//---------------------------------------------------------------------------
//  SYSTEM_PR_SEQ_NAMES                  n/a                           n/a  
//---------------------------------------------------------------------------
class SYSTEM_PR_SEQ_NAMES_PHX: public UTL_PROPERTY_STRING_S1D
{
public:
    SYSTEM_PR_SEQ_NAMES_PHX() : UTL_PROPERTY_STRING_S1D(UTL::SYSTEM_PR_SEQ_NAMES, // property id
						      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY)) {}

    void Read( StringS1D &Value );
};

#if 0
//---------------------------------------------------------------------------
//        Property                      TASK                          Syntax
//---------------------------------------------------------------------------
//  SYSTEM_PR_SEQ_MEM_SIZE              n/a                           n/a
//---------------------------------------------------------------------------
class SYSTEM_PR_SEQ_MEM_SIZE_PHX: public UTL_PROPERTY_UNSIGNED_S
{
public:
    SYSTEM_PR_SEQ_MEM_SIZE_PHX() : UTL_PROPERTY_UNSIGNED_S(UTL::SYSTEM_PR_SEQ_MEM_SIZE, // property id
							 (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY), 
							 0) {}

    void Read( UnsignedS &Value );
};
#endif

#endif

