#include "vis16CompnsationMap.h"
#include "system/src/support_lib/vis16/services/include/VIS16RegDef.h"

using namespace std;

typedef std::multimap<unsigned int, VIS16CompensationMap::VIS16Compensation *> VIS16CompMap;

VIS16CompensationMap*
VIS16CompensationMap::getInstance()
{
    static VIS16CompensationMap vis16CmpInstance;
    return &vis16CmpInstance;
}

CSC::DMD::CSCCompensationSetting 
VIS16CompensationMap::getCompSetting ( VIS16_VRANGE_ENUM vrange_enum, 
                                       VIS16_IRANGE_ENUM irange_enum,
                                       double            cload,
                                       VI_COMPENSATION_TYPE ctype )
{
    CSC::DMD::CSCCompensationSetting setting = CSC::DMD::COMP_NORMAL;

    unsigned int sear_key =  ((unsigned int) vrange_enum) << 16;  
                  sear_key += ((unsigned int) irange_enum );

    VIS16CompMap::const_iterator low_iter;
    VIS16CompMap::const_iterator upper_iter;
    if(ctype == VI_COMP_MIN_OVERSHOOT)
    {
        low_iter   = m_mapOvershootData.lower_bound( sear_key );
        upper_iter = m_mapOvershootData.upper_bound( sear_key );
    }
    else if(ctype == VI_COMP_MIN_SETTLING_TIME )
    {
        low_iter   = m_mapSettlingData.lower_bound( sear_key );
        upper_iter = m_mapSettlingData.upper_bound( sear_key );
    }

    if( low_iter == upper_iter ) {
      return setting;
    }

    VIS16CompMap::const_iterator iter = low_iter;
    VIS16Compensation *pComp;
    double search_cload = 0.0;
    for( ; iter != upper_iter; ++iter ) {
        pComp = iter->second;
        if( pComp->m_edge <= cload && search_cload <= pComp->m_edge ) {
            search_cload = pComp->m_edge;
            setting = pComp->m_cmpnsation;
        } 
    }

    return setting;    
}

CSC::DMD::CSCCompensationSetting VIS16CompensationMap::getCompSetting ( VIS16_VRANGE_ENUM vrange,
                                                                        double            frequency )
{
    CSC::DMD::CSCCompensationSetting setting = CSC::DMD::COMP_NORMAL;

    unsigned int sear_key =  ((unsigned int) vrange);

    VIS16CompMap::const_iterator low_iter = m_mapFrequencyData.lower_bound( sear_key );
    VIS16CompMap::const_iterator upper_iter = m_mapFrequencyData.upper_bound( sear_key );


    if( low_iter == upper_iter ) {
      return setting;
    }

    VIS16CompMap::const_iterator iter = low_iter;
    VIS16Compensation *pComp;
    double search_frequency = 0.0;
    for( ; iter != upper_iter; ++iter ) {
        pComp = iter->second;
        if( pComp->m_edge <= frequency && search_frequency <= pComp->m_edge ) {
            search_frequency = pComp->m_edge;
            setting = pComp->m_cmpnsation;
        }
    }

    return setting;
}

void VIS16CompensationMap::insertOvershootData()
{
    // 60V range, 300NA
    unsigned int search_key  = (unsigned int) VIS16_VRANGE_ENUM_60V << 16;
    unsigned int sub_key     = (unsigned int) VIS16_IRANGE_ENUM_300NA;
                  search_key += sub_key;
    //cout << "60v 300 NA search key = " << hex << search_key << "\tsub key = " << sub_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );

    // 20V range, 300NA

    search_key  = (unsigned int) VIS16_VRANGE_ENUM_20V << 16;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300NA;

    //cout << "20v 300 NA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );

    // 6V range, 300NA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_6V << 16;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300NA;

    //cout << "6v 300 NA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );

    // 2V range, 300NA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_2V << 16;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300NA;

    //cout << "2v 300 NA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );

    // 60V range, 3uA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_60V << 16;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_3UA;

    //cout << "60v 3 uA search key = " << hex << search_key << "\tsub_key = " << sub_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );

    // 20V range, 3uA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_20V << 16;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_3UA;

    //cout << "20v 3 uA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );

    // 6V range, 3uA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_6V << 16;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_3UA;

    //cout << "6v 3 uA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );

    // 2V range, 3uA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_2V << 16;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_3UA;

    //cout << "2v 3 uA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );

    // 60V range, 300uA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_60V << 16;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300UA;

    //cout << "60V 300uA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      2.320121522E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      11.53529207E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 23.10750162E-09)) );

    // 20V range, 300uA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_20V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300UA;

    //cout << "20V 300uA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      0.768576595E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      3.821246179E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 7.654721851E-09)) );

    // 6V range, 300uA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_6V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300UA;

    //cout << "6V 300uA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      1.100014867E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      2.025967719E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 3.188759051E-09)) );

    // 2V range, 300uA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_2V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300UA;

    //cout << "2V 300uA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      1.375942037E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      1.69063241E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 2.085813695E-09)) );

    // 60V range, 3mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_60V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_3MA;

    //cout << "60V 3mA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      23E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      114.3525092E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 229.0709914E-09)) );

    // 20V range, 3mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_20V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_3MA;

    //cout << "20V 3mA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      7.619110256E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      37.8810598E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 75.88335392E-09)) );

    // 6V range, 3mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_6V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_3MA;

    //cout << "20V 3mA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      10.90474861E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      20.0839728E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 31.6110417E-09)) );

    // 2V range, 3mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_2V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_3MA;

    //cout << "2V 3mA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      13.64009021E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      16.75970205E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 20.67724235E-09)) );

    // 60V range, 30mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_60V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_30MA;

    //cout << "60V 30mA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      211.6448556E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      1052.266099E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 2107.899865E-09)) );

    // 20V range, 30mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_20V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_30MA;

    //cout << "20V 30mA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      70.11067346E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      348.5796274E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 698.2748469E-09)) );

    // 6V range, 30mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_6V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_30MA;

    //cout << "6V 30mA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      100.3449541E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      184.8117184E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 290.8832328E-09)) );

    // 2V range, 30mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_2V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_30MA;

    //cout << "2V 30mA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      125.5154314E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      154.2219443E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 190.2709552E-09)) );

    // 60V range, 300mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_60V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300MA;

    //cout << "60V 300mA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      1367.71437E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      6800.068262E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 13621.89942E-09)) );

    // 20V range, 300mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_20V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300MA;

    //cout << "20V 300mA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      453.0768079E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      2252.629123E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 4512.467547E-09)) );

    // 6V range, 300mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_6V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300MA;

    //cout << "6V 300mA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      648.4600598E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      1194.310357E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 1879.777216E-09)) );

    // 2V range, 300mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_2V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300MA;

    //cout << "2V 300mA search key = " << hex << search_key << endl;
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      811.1194514E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      996.629797E-09)) );
    m_mapOvershootData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 1229.58963E-09)) );
}

void VIS16CompensationMap::insertSettlingData()
{
    // 60V range, 300NA 
    unsigned int search_key  = (unsigned int) VIS16_VRANGE_ENUM_60V << 16; 
    unsigned int sub_key     = (unsigned int) VIS16_IRANGE_ENUM_300NA; 
                  search_key += sub_key;
    //cout << "60v 300 NA search key = " << hex << search_key << "\tsub key = " << sub_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );

    // 20V range, 300NA

    search_key  = (unsigned int) VIS16_VRANGE_ENUM_20V << 16;  
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300NA;

    //cout << "20v 300 NA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );

    // 6V range, 300NA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_6V << 16; 
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300NA;

    //cout << "6v 300 NA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );

    // 2V range, 300NA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_2V << 16;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300NA;

    //cout << "2v 300 NA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );

    // 60V range, 3uA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_60V << 16;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_3UA;

    //cout << "60v 3 uA search key = " << hex << search_key << "\tsub_key = " << sub_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );

    // 20V range, 3uA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_20V << 16; 
    search_key += (unsigned int) VIS16_IRANGE_ENUM_3UA;

    //cout << "20v 3 uA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );

    // 6V range, 3uA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_6V << 16; 
    search_key += (unsigned int) VIS16_IRANGE_ENUM_3UA;

    //cout << "6v 3 uA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );

    // 2V range, 3uA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_2V << 16; 
    search_key += (unsigned int) VIS16_IRANGE_ENUM_3UA;

    //cout << "2v 3 uA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );

    // 60V range, 300uA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_60V << 16; 
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300UA;

    //cout << "60V 300uA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      14.59465897E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      72.5624293E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 145.357087E-09)) );

    // 20V range, 300uA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_20V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300UA;

    //cout << "20V 300uA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      4.834709385E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      24.03744127E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 48.15181183E-09)) );

    // 6V range, 300uA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_6V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300UA;

    //cout << "6V 300uA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      6.919612485E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      12.74429277E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 20.05879884E-09)) );

    // 2V range, 300uA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_2V << 16 ; 
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300UA;

    //cout << "2V 300uA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      8.655324561E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      10.63487547E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 13.1207522E-09)) );

    // 60V range, 3mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_60V << 16 ; 
    search_key += (unsigned int) VIS16_IRANGE_ENUM_3MA;

    //cout << "60V 3mA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      144.6808511E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      719.3312326E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 1440.964608E-09)) );

    // 20V range, 3mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_20V << 16 ; 
    search_key += (unsigned int) VIS16_IRANGE_ENUM_3MA;

    //cout << "20V 3mA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      47.92779809E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      238.2897379E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 477.3420968E-09)) );

    // 6V range, 3mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_6V << 16 ; 
    search_key += (unsigned int) VIS16_IRANGE_ENUM_3MA;

    //cout << "20V 3mA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      68.59601347E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      126.3376642E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 198.8483659E-09)) );

    // 2V range, 3mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_2V << 16 ; 
    search_key += (unsigned int) VIS16_IRANGE_ENUM_3MA;

    //cout << "2V 3mA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      85.8026026E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      105.4264329E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 130.0696096E-09)) );

    // 60V range, 30mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_60V << 16 ; 
    search_key += (unsigned int) VIS16_IRANGE_ENUM_30MA;

    //cout << "60V 30mA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      1331.345992E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      6619.250209E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 13259.68463E-09)) );

    // 20V range, 30mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_20V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_30MA;

    //cout << "20V 30mA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      441.0292132E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      2192.730311E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 4392.478223E-09)) );

    // 6V range, 30mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_6V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_30MA;

    //cout << "6V 30mA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      631.2171027E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      1162.5529E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 1829.792769E-09)) );

    // 2V range, 30mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_2V << 16 ;
    search_key += (unsigned int) VIS16_IRANGE_ENUM_30MA;

    //cout << "2V 30mA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      789.5512797E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      970.1287896E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 1196.894075E-09)) );

    // 60V range, 300mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_60V << 16 ; 
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300MA;

    //cout << "60V 300mA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      8603.568654E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      42775.63754E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 85688.17397E-09)) );

    // 20V range, 300mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_20V << 16 ; 
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300MA;

    //cout << "20V 300mA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      2850.066877E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      14170.09994E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 28385.54979E-09)) );

    // 6V range, 300mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_6V << 16 ; 
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300MA;

    //cout << "6V 300mA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      4079.11971E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      7512.775601E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 11824.68554E-09)) );

    // 2V range, 300mA
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_2V << 16 ; 
    search_key += (unsigned int) VIS16_IRANGE_ENUM_300MA;

    //cout << "2V 300mA search key = " << hex << search_key << endl;
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 0.0)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      5102.324024E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      6269.271618E-09)) );
    m_mapSettlingData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 7734.698875E-09)) );
}

void VIS16CompensationMap::insertFrequencyData()
{
    // 60V range
    unsigned int search_key  = (unsigned int) VIS16_VRANGE_ENUM_60V;

    //cout << "60V search key = " << hex << search_key << endl;
    m_mapFrequencyData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 1784.0)) );
    m_mapFrequencyData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      359.0)) );
    m_mapFrequencyData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      179.0)) );
    m_mapFrequencyData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 0.0)) );

    // 20V range
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_20V;

    //cout << "20V search key = " << hex << search_key << endl;
    m_mapFrequencyData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 5387.0)) );
    m_mapFrequencyData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      1083.0)) );
    m_mapFrequencyData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      541.0)) );
    m_mapFrequencyData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 0.0)) );

    // 6V range
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_6V;

    //cout << "6V search key = " << hex << search_key << endl;
    m_mapFrequencyData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 3764.0)) );
    m_mapFrequencyData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      2044.0)) );
    m_mapFrequencyData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      1298.0)) );
    m_mapFrequencyData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 0.0)) );

    // 2V range
    search_key  = (unsigned int) VIS16_VRANGE_ENUM_2V;

    //cout << "2V search key = " << hex << search_key << endl;
    m_mapFrequencyData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_FAST, 3009.0)) );
    m_mapFrequencyData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_FAST,      2449.0)) );
    m_mapFrequencyData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_SLOW,      1985.0)) );
    m_mapFrequencyData.insert( make_pair( search_key,
                                 new VIS16Compensation(CSC::DMD::COMP_VERY_SLOW, 0.0)) );
}

void VIS16CompensationMap::deleteData()
{

  std::multimap< unsigned int, VIS16Compensation*>::iterator iter;

  for( iter = m_mapOvershootData.begin();
       iter != m_mapOvershootData.end();
       ++iter ) {
      delete iter->second;
  }
  m_mapOvershootData.clear();

  for( iter = m_mapSettlingData.begin();
       iter != m_mapSettlingData.end();
       ++iter ) {
      delete iter->second;
  }
  m_mapSettlingData.clear();

  for( iter = m_mapFrequencyData.begin();
       iter != m_mapFrequencyData.end();
       ++iter ) {
      delete iter->second;
  }
  m_mapFrequencyData.clear();
}


void VIS16CompensationMap::print()
{
  std::multimap< unsigned int, VIS16Compensation*>::iterator iter;
  for( iter = m_mapOvershootData.begin();
       iter != m_mapOvershootData.end();
       ++iter ) {
    cout << "key = 0x" << hex << iter->first ;
    cout << "\tcompsation= 0x" << hex << iter->second->m_cmpnsation;
    cout << "\tcload = " << iter->second->m_edge << endl;

  }

  for( iter = m_mapSettlingData.begin();
       iter != m_mapSettlingData.end();
       ++iter ) {
    cout << "key = 0x" << hex << iter->first ;
    cout << "\tcompsation= 0x" << hex << iter->second->m_cmpnsation;
    cout << "\tcload = " << iter->second->m_edge << endl;

  }

  for( iter = m_mapFrequencyData.begin();
       iter != m_mapFrequencyData.end();
       ++iter ) {
    cout << "key = 0x" << hex << iter->first ;
    cout << "\tcompsation= 0x" << hex << iter->second->m_cmpnsation;
    cout << "\tfrequency = " << iter->second->m_edge << endl;

  }
}
