#pragma once

#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "VIS16.h"         // including Diamond VIS16 definied
#include "vis16.h"

typedef enum {
    VIS16_VRANGE_ENUM_60V = 1,
    VIS16_VRANGE_ENUM_20V = 2,
    VIS16_VRANGE_ENUM_6V  = 3,
    VIS16_VRANGE_ENUM_2V  = 4
} VIS16_VRANGE_ENUM;

typedef enum {
    VIS16_IRANGE_ENUM_300NA = 1,
    VIS16_IRANGE_ENUM_3UA   = 2,
    VIS16_IRANGE_ENUM_300UA = 3,
    VIS16_IRANGE_ENUM_3MA   = 4,
    VIS16_IRANGE_ENUM_30MA  = 5,
    VIS16_IRANGE_ENUM_300MA = 6
} VIS16_IRANGE_ENUM;

class VIS16CompensationMap {
    public:


    static VIS16CompensationMap* getInstance();
    ~VIS16CompensationMap() { deleteData(); }
    CSC::DMD::CSCCompensationSetting getCompSetting ( VIS16_VRANGE_ENUM vrange, 
                                                      VIS16_IRANGE_ENUM irange,
                                                      double            cload,
                                                      VI_COMPENSATION_TYPE ctype );

    CSC::DMD::CSCCompensationSetting getCompSetting ( VIS16_VRANGE_ENUM vrange,
                                                      double            frequency );
    void print();

    struct VIS16Compensation{

        VIS16Compensation():
            m_cmpnsation( CSC::DMD::COMP_VERY_FAST ), 
            m_edge( 0.0 )
        { };
 
        VIS16Compensation(CSC::DMD::CSCCompensationSetting cmpSetting, double edge ):
            m_cmpnsation( cmpSetting ), 
            m_edge( edge )
        {  };

        CSC::DMD::CSCCompensationSetting m_cmpnsation; 
        double                           m_edge;
    };

    private:
      VIS16CompensationMap() { insertOvershootData(); insertSettlingData(); insertFrequencyData(); }
      VIS16CompensationMap( const VIS16CompensationMap & src ) { }
      void insertOvershootData();
      void insertSettlingData();
      void insertFrequencyData();
      void deleteData();
      std::multimap< unsigned int, VIS16Compensation *> m_mapOvershootData;
      std::multimap< unsigned int, VIS16Compensation *> m_mapSettlingData;
      std::multimap< unsigned int, VIS16Compensation *> m_mapFrequencyData;
};
