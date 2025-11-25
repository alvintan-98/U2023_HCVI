#ifndef SYSTEM_PHX_MODELS_PROPERTIES_H
#define SYSTEM_PHX_MODELS_PROPERTIES_H
///////////////////////////////////////////////////////
// Models Properties for SYSTEM driver on Phoenix
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

#include "UTLPropertyS.h"
#include "UTLSysSupport.h"

void UTL_PHXSyncActiveSites();

/** This is class to load diamond resource. It fills up the resMap and load it to hardware.
    The caller for this class is from /vobs/objects/models/. 
    In this class, it also provide the service to get diamond SignalID from unison Pgid.
*/
class SYS_PR_ADAPTERBOARD_PHX: public UTL_PROPERTY_STRUCT
{
public:
  SYS_PR_ADAPTERBOARD_PHX() :
    UTL_PROPERTY_STRUCT(SYSTEM_PR_ADAPTERBOARD, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS)) {}
  ~SYS_PR_ADAPTERBOARD_PHX();

  void Write(UTL_GENERIC_STRUCT const &value);

  bool CheckForDiamondResources(utl_IPinML const &pins) const;
};

class SYS_PR_SITE_CHANGE_PHX: public UTL_PROPERTY_INT_S
{
public:
  SYS_PR_SITE_CHANGE_PHX() :
    UTL_PROPERTY_INT_S(SYSTEM_PR_SITE_CHANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ), 0) {}
  ~SYS_PR_SITE_CHANGE_PHX() {}

  void Write(IntS const &value);
};

class SYS_PR_SYNC_MODEL_TASK_PHX : public UTL_PROPERTY_STRUCT
{
public:
  SYS_PR_SYNC_MODEL_TASK_PHX() :
    UTL_PROPERTY_STRUCT(SYSTEM_PR_SYNC_MODEL_TASK, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS)) {}
  ~SYS_PR_SYNC_MODEL_TASK_PHX() {}

  bool Validate(UTL_GENERIC_STRUCT const &value) const;
  void Write(UTL_GENERIC_STRUCT const &value);
};

class SYS_PR_PIN_FILTER_PHX: public UTL_PROPERTY_INT_S
{
public:
  SYS_PR_PIN_FILTER_PHX() :
    UTL_PROPERTY_INT_S(SYSTEM_PR_PIN_FILTER, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ), 0) {}
  ~SYS_PR_PIN_FILTER_PHX() {}

  void Write(IntS const &value);
};

// ***************************************************************************** 
// Model interface for setting the master clock value
    
class SYS_PR_MASTER_CLOCK_PHX : public UTL_PROPERTY_FLOAT_S
{
public:
    SYS_PR_MASTER_CLOCK_PHX () : UTL_PROPERTY_FLOAT_S( UTL::SYSTEM_PR_MASTER_CLOCK,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS),
        0.0)
    {}
    ~SYS_PR_MASTER_CLOCK_PHX () {}

    void Write (const FloatS &clock_ticks);
    void Read (FloatS &value);
};  

class SYS_PR_MASTER_TICKS_PHX : public UTL_PROPERTY_FLOAT_S
{
public:
    SYS_PR_MASTER_TICKS_PHX () : UTL_PROPERTY_FLOAT_S( UTL::SYSTEM_PR_MASTER_TICKS,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS),
        0.0)
    {}
    ~SYS_PR_MASTER_TICKS_PHX () {}
    
    void Read (FloatS &value);
};  

#endif
