#ifndef _CSC_FPGA_VERSION_
#define _CSC_FPGA_VERSION_

#include <string>
#include "CSCBasicTypes.h"

class CSCFPGAVersion{

 public:

  CSCFPGAVersion( std::string name, csc::UINT32 major_ver,
		  csc::UINT32 minor_ver, csc::UINT32 build );

  CSCFPGAVersion( CSCFPGAVersion & param_in );
    
  ~CSCFPGAVersion();
  
  CSCFPGAVersion& operator=(const CSCFPGAVersion& rhs);

  bool operator < (const CSCFPGAVersion & param_in );

  bool operator > (const CSCFPGAVersion & param_in );

  bool operator == (const CSCFPGAVersion & param_in );

  bool operator != (const CSCFPGAVersion & param_in );

  void setName( std::string name) { m_strName = name; }
  std::string getName() { return m_strName; }

  void setMajorVer( csc::UINT32 major) { m_uiMajor = major; }
  csc::UINT32 getMajorVer() { return m_uiMajor; }

  void setMinorVer( csc::UINT32 minor) { m_uiMinor = minor; }
  csc::UINT32 getMinorVer() { return m_uiMinor; }

  void setBuildVer( csc::UINT32 build) { m_uiBuild = build; }
  csc::UINT32 getBuildVer() { return m_uiBuild; }


  friend std::ostream& operator <<(std::ostream& os,const CSCFPGAVersion &param_in);

 private:

  std::string m_strName;
  csc::UINT32 m_uiMajor;
  csc::UINT32 m_uiMinor;
  csc::UINT32 m_uiBuild;

};

#endif
