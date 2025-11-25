//*****************************************************************************
//
//  $Workfile: CSCEnv.h $
//
//-----------------------------------------------------------------------------
//
// Copyright (C) 2005 Credence Systems Corporation
// All rights reserved
//
// @Version:
//*****************************************************************************
#ifndef INCLUDE_Env_H
#define INCLUDE_Env_H

#include <string>
#include <map>

//##----------------------------------------------------------------------------
//## CLASS
//##
//##     CSCEnv
//##
//## DESCRIPTIONS
//##
//##     This class is to manage the variables in the dmd.env file
//##
//##----------------------------------------------------------------------------
static const std::string DMDENV_FILE("sys/dmd.env");
class CSCEnv {
  public:

   ~CSCEnv();

   static CSCEnv* getInstance();

   void setEnv(std::string name, std::string value);

   std::string getEnv(const std::string &name);

   void setVersion(std::string version);

   void setTitle(std::string title);

   void setDate(std::string date);

   void load();

  private:
   CSCEnv();

   static CSCEnv * m_instance;

   std::map <std::string, std::string>  m_EnvMap;

   std::string m_version;

   std::string m_title;

   std::string m_date;

   static bool m_load;

};

#endif // INCLUDE_Env_H
