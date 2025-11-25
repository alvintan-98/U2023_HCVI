//
//------------------------------------------------------------------------------
//
//
//
//
//------------------------------------------------------------------------------
//

#if !defined ( __TG_EDGE_NAME_TO_ENUMMAP_H__ )
#define __TG_EDGE_NAME_TO_ENUMMAP_H__ 


#include "CSCFormatLogic.h"
#include "CDPIN96Nvm.h"
#include <sstream>                      // ostream
#include <iosfwd>                       // stream classes
#include <iostream>                     // stream classes
#include <iomanip>                      // stream manipulators
#include <time.h>
#include <fstream>                      // ofstream, ifsream
#include <vector>

class TgEdgeNameToEnumMap {

    typedef std::map< CSCFormatLogic::CalValueType, std::string > FmtLogicCalValueTypeEnumToEdgeNameMap;

    typedef std::map< std::string, CSCFormatLogic::CalValueType > EdgeNameToFmtLogicCalValueTypeEnumMap;

    typedef std::map< CSCSDPIN96Nvm::ENvmDataTag, std::string >   AcCalNvmEnumToEdgeNameMap;

    typedef std::map<  std::string, CSCSDPIN96Nvm::ENvmDataTag >  EdgeNameToAcCalNvmEnumMap;

 public:
    
    static const TgEdgeNameToEnumMap* getInstance ( );

    const std::string& getTgEdgeName ( CSCSDPIN96Nvm::ENvmDataTag envmDataTag ) const;

    const std::string& getTgEdgeName ( CSCFormatLogic::CalValueType edgeNameEnum ) const;

    CSCSDPIN96Nvm::ENvmDataTag getNvmEnum ( const std::string& edgeName ) const;


 private:
    TgEdgeNameToEnumMap ( );

    void createCalValueTypeNameEnumMap ( );

    void createEtAcCalEnumToEdgeMap ( );

 private:

    static TgEdgeNameToEnumMap*                  s_tgEdgeNameToEnumMap;

    static FmtLogicCalValueTypeEnumToEdgeNameMap s_fmtLogicEnumToEdgeNameMap;

    static EdgeNameToFmtLogicCalValueTypeEnumMap s_edgeNameToFmtLogicCalValueTypeEnumMap;

    static AcCalNvmEnumToEdgeNameMap             s_acCalNvmEnumToEdgeNameMap;

    static EdgeNameToAcCalNvmEnumMap             s_edgeNameToAcCalNvmEnumMap;

};

#endif // __TG_EDGE_NAME_TO_ENUMMAP_H__ )
