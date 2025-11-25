////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#include <dirent.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <errno.h>
#include <sys/utsname.h>
#include "cosmlib/file/FileUtil.h"

#include "filestuff.h"
#include "primitives.h"
#include "EV_TesterName.hxx"
#include "EVP_TesterType.hxx"
#include "mtplib/mtp_find_file.hxx"

using namespace std;

// CONSTANT DECLARATION ********************************************************

TargetNameKeeper* TargetNameKeeper::my_instance = NULL;
int               TargetNameKeeper::my_current  = -1;


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

EV_TesterName::EV_TesterName(const char * /*argv0*/,
                             bool        /*printErrorMsgs*/,
                             bool        /*exitIfError*/)
{
	// FindAbsoluteExePath(argv0);
	// MakeArchName();

	// if (!FindTarget() && printErrorMsgs)
	// {
	// 	cerr << endl
	// 	     << "  Unable to locate the fullpath to enVision, " << targetName << endl
	// 	     << "  The search path: " << endl
	// 	     << "    " << dir_part( absoluteExePath.c_str() ) << endl << endl
	// 	     << "  None of the components of the search path has a subdirectory of:" << endl
	// 	     << "    " << archName << endl << endl;

	// if (exitIfError)
	// 	exit(1);
	// }

	// archPath    = targetPath + "/$ARCH_NAME";
	// customerDir = targetPath + "/$ARCH_NAME/customer";
	// customerBin = customerDir + "/bin";
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

EV_TesterName::~EV_TesterName()
{
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

void EV_TesterName::FindAbsoluteExePath(const char */*argv0*/)
{
	// char path[PATH_MAX];

	// // The easy case.

	// if (argv0[0] == '/')
	// 	absoluteExePath = argv0;
	// else
	// {
	// 	// Otherwise lets search through the path.

	// 	path[0] = '\0';
	// 	mtp_find_file(path, argv0, getenv("PATH"));
	// 	if (*path)
	// 		absoluteExePath = path;
	// 	else
	// 	{
	// 		// If its not found in the path, try checking /proc.
	// 		// In general we want to avoid this because it returns weird
	// 		// paths for executables found in a clearcase vob.

	// 		absoluteExePath = "/proc/self/exe";
	// 	}
	// }

	// // If we found a symbolic link, then lets resolve it.

	// int numChars;
	// while ((numChars = readlink(absoluteExePath.c_str(), path, PATH_MAX-1)) > 0)
	// {
	// 	path[numChars] = '\0';	// Readlink doesn't delimit!
	// 	absoluteExePath = path;
	// }
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

bool EV_TesterName::FindTarget()
{
	// size_t prev = 0;
	// size_t next;

	// while ((next = absoluteExePath.find('/', prev)) != string::npos)
	// {
	// 	string path(absoluteExePath, 0, next);
	// 	path += "/" + archName;

	// 	if (access(path.c_str(), R_OK|X_OK) == 0)
	// 	{
	// 		targetPath = path.substr(0, next);
	// 		targetName = path.substr(prev, next-prev);
	// 		return true;
	// 	}

	// 	prev = next+1;
	// }

	return false;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

void EV_TesterName::MakeArchName()
{
	// utsname buf;
	// if (uname(&buf) == 0)
	// {
	// 	for (char *ptr = buf.sysname; *ptr; ++ptr)
	// 		*ptr = tolower(*ptr);

	// 	for (char *ptr = buf.release; *ptr; ++ptr)
	// 	{
	// 		if (*ptr == '-')
	// 		{
	// 			*ptr = 0;
	// 			break;
	// 		}
	// 	}

	// 	archName = buf.machine;
	// 	archName += "_";
	// 	archName += buf.sysname;
	// 	archName += "_";
	// 	archName += buf.release;
	// }
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

const string &EV_TesterName::GetCustomerBin() const
{
    static std::string rval = GetCustomerDir() + "/bin";
	return rval;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

const string &EV_TesterName::GetTarget() const
{
	// return targetName;
    static std::string rval = LTXC::Cosmos::FileUtil::getTargetName();
	return rval;
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

const string &EV_TesterName::GetArchName() const
{
	// return archName;
    static std::string rval = LTXC::Cosmos::FileUtil::getArchName();
	return rval;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

const string &EV_TesterName::GetArchPath() const
{
	// return archPath;
    static std::string rval = LTXC::Cosmos::FileUtil::getArchPath();
	return rval;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

const string &EV_TesterName::GetCustomerDir() const
{
	// return customerDir;
    static std::string rval = LTXC::Cosmos::FileUtil::getArchPath();
	return rval;
}

//------------------------------------------------------------------------------
TargetNameKeeper::TargetNameKeeper( void )
{}


//------------------------------------------------------------------------------
int TargetNameKeeper::currentLocationCompiledTarget( void )
{
   return( my_instance ? my_instance->my_current : -1 );
}

//==============================================================================
const char* EVP_TesterTypeName( EVP_TesterType type, int build_name )
{
   switch (type) 
   {
      case EVP_DNT:   return( build_name ? "DNT" : "VX250" );

      case EVP_VX500: return "VX500";
      case EVP_VX4:   return "VX4";
      case EVP_VX6:   return "VX6";
      case EVP_FX1:   return "FX1";
      case EVP_FX2:   return "FX2";

      case EVP_NO_TESTER:
      case EVP_END_TESTER_TYPES:
      default:
         return "";
   }
} // EVP_TesterTypeName */

//==============================================================================
