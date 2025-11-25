#ifndef INCLUDE_CDB_CSCCmi_H_HEADER_INCLUDED
#define INCLUDE_CDB_CSCCmi_H_HEADER_INCLUDED

#include <iostream>
#include <sys/param.h>
#include <sys/stat.h>
#include <unistd.h>

#define CMI_DB_VERSION "1"
#define CMI_PCI_DRIVER "20080116"

// CMI Utilities for the CDB Database
class CSCCdbCmi
{
 public:

  CSCCdbCmi() {};
  ~CSCCdbCmi() {};

  std::string getCMIHomeDir()
  {
      std::string releaseDir = "/usr/dmd/cmi/default_cdb";
      std::string curDir, envDir;
      struct stat fileStat;
      char *dmd_cmi_env = getenv("CSC_CMI_HOME");

      if (dmd_cmi_env != NULL) {
        envDir = dmd_cmi_env;
        if (stat(envDir.c_str(), &fileStat) == 0) {
      return envDir;
        }
      }
      if (stat(releaseDir.c_str(), &fileStat) == 0) {
          return releaseDir;
      } else {
          char cwd[MAXPATHLEN +1];
          ::getcwd(cwd, sizeof(cwd));
          curDir = cwd;
          return curDir;
      }

  }

  std::string getCdbHomeDir() {
    std::string releaseDir = "/usr/dmd/cmi/default_cdb";
    std::string curDir, envDir;
    std::string cmiHome = getCMIHomeDir();
    struct stat fileStat;

    // Environment variable overrides all
    envDir=cmiHome+"/default_cdb";
    if (stat(envDir.c_str(), &fileStat) == 0) {
        return envDir;
    }
    else if (stat(releaseDir.c_str(), &fileStat) == 0) {
      return releaseDir;
    } else {
      char cwd[MAXPATHLEN +1];
      ::getcwd(cwd, sizeof(cwd));
      curDir = cwd;
      return curDir;
    }
  };
  

  std::string getCmiFirmwareDir() {
    std::string releaseDir = "/usr/dmd/cmi/firmware";
    std::string cmiHome = getCMIHomeDir();
    std::string envDir;
    struct stat fileStat;

    envDir=cmiHome+"/firmware";
    if (stat(envDir.c_str(), &fileStat)==0) {
        return envDir;
    }
    else {
      return releaseDir;
    }
  };

  std::string getCmiSysDir() {
    std::string releaseDir = "/usr/dmd/cmi/sys";
    std::string cmiHome = getCMIHomeDir();
    std::string envDir;
    struct stat fileStat;

    envDir = cmiHome + "/sys";
    if (stat(envDir.c_str(), &fileStat) == 0) {
      return envDir;
    } else {
      return releaseDir;
    }
  };
  
  private:

};

#endif /* INCLUDE_CDB_CSCcmi_H_HEADER_INCLUDED */
