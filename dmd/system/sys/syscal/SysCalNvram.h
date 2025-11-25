//
//------------------------------------------------------------------------------
//
//
//
//
//------------------------------------------------------------------------------
//

#if !defined ( __SYS_CAL_NVRAM_H__ )
#define __SYS_CAL_NVRAM_H__ 

#include <vector>
#include <map>

#include "CscDmd.h"
#include "CSCAcCalInterface.h"
#include "CSCAcCalPerSignalInterface.h"


//------------------------------------------------------------------------------

class SysCalNvram {

 public:
    SysCalNvram ( const std::string signalName );
    ~SysCalNvram ( );

    void setCalibrationDate ( const time_t& date );
    void getCalibrationDate ( time_t& date );

    void setCalibratedState ( bool  calibratedState );
    void getCalibratedState ( bool& calibratedState );

    void setAcCalRevLevel ( unsigned int majorNumber,
			    unsigned int minorNumber );
    void getAcCalRevLevel ( unsigned int& majorNumber,
			    unsigned int& minorNumber );

    void setAcCalVenusType ( unsigned int venusType );
    void getAcCalVenusType ( unsigned int& venusType );

    void setAcCalTimeScale ( double timeScale );
    void getAcCalTimeScale ( double& timeScale );

    void setOneTgEdgeTypeCalibrationData ( const std::string&                              tgEdgeName,
					   const std::vector< std::vector<unsigned int> >& acCal);

    void getOneTgEdgeTypeCalibrationData ( const std::string&                        tgEdgeName,
					   std::vector< std::vector<unsigned int> >& acCal);

    void saveCalibrationData ( );
    void setAcCalTypeLegacyCommonNode  ( );
    const std::string& getAcCalSerialNum( );

 private:
    SysCalNvram (  );
    SysCalNvram ( const SysCalNvram& );

    void test ( );

 private:
    CSCAcCalPerSignalInterface* m_acCalPerSignalInterface; 
    std::string                 m_signalName;

};

#endif // __SYS_CAL_NVRAM_H__ 
