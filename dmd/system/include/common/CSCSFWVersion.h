#ifndef __CSC_SFW_VERSION_H__
#define __CSC_SFW_VERSION_H__

#include <string>
#include "CSCBasicTypes.h"

class CSCSFWVersion{

 public:

  CSCSFWVersion( const std::string& name,
		 csc::UINT32        major_ver,
		 csc::UINT32        minor_ver, 
		 csc::UINT32        build );

  CSCSFWVersion( CSCSFWVersion & param_in );
    
  ~CSCSFWVersion();
  
  CSCSFWVersion& operator=(const CSCSFWVersion& rhs);

  bool operator < (const CSCSFWVersion & param_in ) const;

  bool operator > (const CSCSFWVersion & param_in ) const;

  bool operator == (const CSCSFWVersion & param_in ) const;

  bool operator != (const CSCSFWVersion & param_in ) const;

  bool operator >= (const CSCSFWVersion & param_in ) const;

  bool operator <= (const CSCSFWVersion & param_in ) const;

  void setName( std::string name) { m_strName = name; }
  std::string getName() { return m_strName; }

  void setMajorVer( csc::UINT32 major) { m_uiMajor = major; }
  csc::UINT32 getMajorVer() { return m_uiMajor; }

  void setMinorVer( csc::UINT32 minor) { m_uiMinor = minor; }
  csc::UINT32 getMinorVer() { return m_uiMinor; }

  void setBuildVer( csc::UINT32 build) { m_uiBuild = build; }
  csc::UINT32 getBuildVer() { return m_uiBuild; }

  unsigned int toUnsignedInt ( ) { return (m_uiMajor << 16 ) +
				       (m_uiMinor << 8 ) +
				       m_uiBuild; }

  friend std::ostream& operator <<(std::ostream& os,const CSCSFWVersion &param_in);

 private:

  std::string m_strName;
  csc::UINT32 m_uiMajor;
  csc::UINT32 m_uiMinor;
  csc::UINT32 m_uiBuild;

};

#endif // __CSC_SFW_VERSION_H__
