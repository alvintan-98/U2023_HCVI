#pragma once
// this code is based on VIS16
#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "VIS16.h"         // including Diamond VIS16 defines
#include "vi1.h"

typedef enum {
    VI1_VRANGE_ENUM_60V = 1,
    VI1_VRANGE_ENUM_20V = 2,
    VI1_VRANGE_ENUM_6V  = 3,
    VI1_VRANGE_ENUM_2V  = 4
} VI1_VRANGE_ENUM;

typedef enum {
    VI1_IRANGE_ENUM_300NA = 1,
    VI1_IRANGE_ENUM_3UA   = 2,
    VI1_IRANGE_ENUM_300UA = 3,
    VI1_IRANGE_ENUM_3MA   = 4,
    VI1_IRANGE_ENUM_30MA  = 5,
    VI1_IRANGE_ENUM_300MA = 6
} VI1_IRANGE_ENUM;

class VI1CompensationMap {
  public:
    static VI1CompensationMap* getInstance();
    ~VI1CompensationMap() { deleteData(); }
    CSC::DMD::CSCCompensationSetting getCompSetting ( VI1_VRANGE_ENUM vrange,
                                                      VI1_IRANGE_ENUM irange,
                                                      double            cload,
                                                      VI_COMPENSATION_TYPE ctype );

    CSC::DMD::CSCCompensationSetting getCompSetting ( VI1_VRANGE_ENUM vrange,
                                                      double            frequency );
    void print();

    struct VI1Compensation {
        VI1Compensation() :
            m_cmpnsation( CSC::DMD::COMP_VERY_FAST ), 
            m_edge( 0.0 )
        { };
 
        VI1Compensation(CSC::DMD::CSCCompensationSetting cmpSetting, double edge) :
            m_cmpnsation( cmpSetting ), 
            m_edge( edge )
        {  };

        CSC::DMD::CSCCompensationSetting m_cmpnsation; 
        double                           m_edge;
    };

  private:
    VI1CompensationMap() { insertOvershootData(); insertSettlingData(); insertFrequencyData(); }
    VI1CompensationMap( const VI1CompensationMap & src ) { }
    void insertOvershootData();
    void insertSettlingData();
    void insertFrequencyData();
    void deleteData();
    std::multimap< unsigned int, VI1Compensation *> m_mapOvershootData;
    std::multimap< unsigned int, VI1Compensation *> m_mapSettlingData;
    std::multimap< unsigned int, VI1Compensation *> m_mapFrequencyData;
};
