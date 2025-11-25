////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <string>
#include "pointer_base.hxx"


// Find all the tester name of the current target (TARGET_NAME) in the library.

class EV_TesterName
{
public:
	EV_TesterName(const char *argv0,
	              bool        printErrorMsgs,
	              bool        exitIfError);
	~EV_TesterName();

	const std::string &GetTarget() const;
	const std::string &GetArchName() const;
	const std::string &GetArchPath() const;
	const std::string &GetCustomerDir() const;
	const std::string &GetCustomerBin() const;

private:
	void FindAbsoluteExePath(const char *argv0);
	bool FindTarget();
	void MakeArchName();

	std::string absoluteExePath;
	std::string archName;
	std::string archPath;
	std::string targetName;
	std::string targetPath;
	std::string customerDir;
	std::string customerBin;
};

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class TargetNameKeeper : public PointerKeeper<EV_TesterName>
{
   public:
      static TargetNameKeeper* instance( void );
      static int currentLocationCompiledTarget( void );
   protected:
      TargetNameKeeper( void );

   private:
      static TargetNameKeeper* my_instance;
      static int               my_current;  // position of current target compiled
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************


// INLINE DEFINITIONS **********************************************************


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
inline TargetNameKeeper* TargetNameKeeper::instance( void )
{
   return my_instance;
} // TargetNameKeeper::instance */

//------------------------------------------------------------------------------

