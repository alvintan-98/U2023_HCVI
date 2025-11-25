#include "qfviCompensationMap.h"
#include "config/xseries_qfvi/QFVIGlobals.h"

using namespace std;


QFVICompensationMap* QFVICompensationMap::getInstance()
{
    static QFVICompensationMap qfviCmpInstance;
    return &qfviCmpInstance;
}

void QFVICompensationMap::deleteData()
{

	QFVIVRange::iterator iter;
	QFVIIRange::iterator inerIter;
	for( iter = m_mapFVData.begin(); iter != m_mapFVData.end(); ++iter )
	{
		for( inerIter = iter->second->begin(); inerIter != iter->second->end(); ++inerIter )
			delete inerIter->second;
		iter->second->clear();
		delete iter->second;
	}
	m_mapFVData.clear();
}

double QFVICompensationMap::getFVSettlingTime ( double V1, double V2,
								double freq, double vRange, double iRange, bool addRelay )
{
	double time = 0.0;

	QFVIVRange::const_iterator VR_iter = m_mapFVData.lower_bound( vRange );
	QFVIIRange::const_iterator IR_iter = VR_iter->second->lower_bound( iRange );
	QFVIFrequency::const_iterator Freq_iter = IR_iter->second->lower_bound( freq );

	time = Freq_iter->second.first * fabs( V1 - V2 ) + Freq_iter->second.second;
	time = ( time < 0.0 ? 0.0 : time );
	if( addRelay )	time += QFVI_RELAY_SETTLING;
	return ( time < 0.0 ? 0.0 : time );
}

void QFVICompensationMap::insertFVData()
{
	QFVIFrequency 	*tempFrequency 	= new QFVIFrequency;
	QFVIIRange		*tempIRange		= new QFVIIRange;

	//	2.5V	5uA
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.00026,0.000453 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000183,0.000393 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.00028,0.00019 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.000383,-0.0001 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000386,-0.00014 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.00038,-0.000133 ) ) );

	tempIRange->insert( make_pair( 0.000005, tempFrequency ) );

	//	2.5V	50uA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000063,0.000153 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000053,0.00018 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.00003,0.000123 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0,0.000107 ) ) );

	tempIRange->insert( make_pair( 0.00005, tempFrequency ) );

	//	2.5V	500uA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000033,0.000107 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0,0.00013 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0,0.000107 ) ) );

	tempIRange->insert( make_pair( 0.0005, tempFrequency ) );

	//	2.5V	5mA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000033,0.00013 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0,0.000107 ) ) );

	tempIRange->insert( make_pair( 0.005, tempFrequency ) );

	//	2.5V	50mA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000037,0.000107 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0,0.000107 ) ) );

	tempIRange->insert( make_pair( 0.05, tempFrequency ) );

	//	2.5V	500mA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000033,0.00011 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0,0.000107 ) ) );

	tempIRange->insert( make_pair( 0.5, tempFrequency ) );

	//	2.5V	5A
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.00003,0.000123 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0,0.000107 ) ) );

	tempIRange->insert( make_pair( 5, tempFrequency ) );

	m_mapFVData.insert( make_pair( 2.5, tempIRange ) );


	//	5V	5uA
	tempIRange		= new QFVIIRange;

	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000266,0.000666 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.00045,0.000117 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.00044,-0.000133 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.000436,-0.000283 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000436,-0.00022 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.00043,-0.000256 ) ) );

	tempIRange->insert( make_pair( 0.000005, tempFrequency ) );

	//	5V	50uA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.00007,0.000257 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.00006,0.000087 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.00008,0.000047 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.000043,0.000107 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.00004,0.000107 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.000027,0.000107 ) ) );

	tempIRange->insert( make_pair( 0.00005, tempFrequency ) );

	//	5V	500uA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.00004,0.00019 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000023,0.000107 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000007,0.000107 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0,0.000107 ) ) );

	tempIRange->insert( make_pair( 0.0005, tempFrequency ) );

	//	5V	5mA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.00004,0.000073 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000013,0.000107 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0,0.000107 ) ) );

	tempIRange->insert( make_pair( 0.005, tempFrequency ) );

	//	5V	50mA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000037,0.000047 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.00001,0.000107 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0,0.000107 ) ) );

	tempIRange->insert( make_pair( 0.05, tempFrequency ) );

	//	5V	500mA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000037,0.000047 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000013,0.000107 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0,0.000107 ) ) );

	tempIRange->insert( make_pair( 0.5, tempFrequency ) );

	//	5V	5A
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000037,0.000093 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.00001,0.000107 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0,0.000107 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0,0.000107 ) ) );

	tempIRange->insert( make_pair( 5, tempFrequency ) );

	m_mapFVData.insert( make_pair( 5, tempIRange ) );


	//	10V	5uA
	tempIRange		= new QFVIIRange;

	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000472,-0.000409 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000454,-0.000416 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000454,-0.000413 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.000444,-0.000386 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000444,-0.000386 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.000444,-0.000413 ) ) );

	tempIRange->insert( make_pair( 0.000005, tempFrequency ) );

	//	10V	50uA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000064,0.00022 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000053,0.000093 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000058,0.000113 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.000063,0.000057 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000062,0.00002 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.000063,-0.000013 ) ) );

	tempIRange->insert( make_pair( 0.00005, tempFrequency ) );

	//	10V	500uA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000038,0.000027 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000055,0.000047 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000072,0.000067 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.00006,0.000107 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000065,0.000107 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.000068,0.000107 ) ) );

	tempIRange->insert( make_pair( 0.0005, tempFrequency ) );

	//	10V	5mA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000031,0.000043 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000048,0.000087 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000071,0.000107 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.000069,0.000107 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000074,0.000107 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.000077,0.000107 ) ) );

	tempIRange->insert( make_pair( 0.005, tempFrequency ) );

	//	10V	50mA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000033,0.00005 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.00005,0.000087 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000071,0.000107 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.00007,0.000107 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000073,0.000107 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.000077,0.000107 ) ) );

	tempIRange->insert( make_pair( 0.05, tempFrequency ) );

	//	10V	500mA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000033,0.000037 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000048,0.000067 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000072,0.000107 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.00007,0.000107 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000074,0.000107 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.000078,0.000107 ) ) );

	tempIRange->insert( make_pair( 0.5, tempFrequency ) );

	//	10V	5A
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000044,0.000027 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.00005,0.00008 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000069,0.000107 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.000069,0.000107 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000074,0.000107 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.000077,0.000107 ) ) );

	tempIRange->insert( make_pair( 5, tempFrequency ) );

	m_mapFVData.insert( make_pair( 10, tempIRange ) );


	//	25V	5uA
	tempIRange		= new QFVIIRange;

	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000474,-0.000729 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.00046,-0.00073 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000454,-0.000751 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.00045,-0.000748 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000448,-0.000764 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.000447,-0.000769 ) ) );

	tempIRange->insert( make_pair( 0.000005, tempFrequency ) );

	//	25V	50uA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.00071,-0.009315 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000554,-0.006994 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000481,-0.006045 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.000445,-0.005668 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000434,-0.005199 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.000427,-0.005169 ) ) );

	tempIRange->insert( make_pair( 0.00005, tempFrequency ) );

	//	25V	500uA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000692,-0.008849 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000539,-0.006809 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000475,-0.005972 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.000443,-0.005275 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000431,-0.005133 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.000435,-0.005258 ) ) );

	tempIRange->insert( make_pair( 0.0005, tempFrequency ) );

	//	25V	5mA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.00069,-0.008822 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000539,-0.006809 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000473,-0.005951 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.000441,-0.005296 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000432,-0.00519 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.00043,-0.005638 ) ) );

	tempIRange->insert( make_pair( 0.005, tempFrequency ) );

	//	25V	50mA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.00069,-0.008816 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000542,-0.006786 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000472,-0.005943 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.00044,-0.005299 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000432,-0.005174 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.00043,-0.005629 ) ) );

	tempIRange->insert( make_pair( 0.05, tempFrequency ) );

	//	25V	500mA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000691,-0.008821 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000539,-0.006809 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000473,-0.005931 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.000441,-0.005296 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000432,-0.005179 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.00043,-0.005631 ) ) );

	tempIRange->insert( make_pair( 0.5, tempFrequency ) );

	//	25V	5A
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000691,-0.008812 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000539,-0.006803 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000473,-0.005928 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.00044,-0.005281 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000432,-0.005181 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.00043,-0.00562 ) ) );

	tempIRange->insert( make_pair( 5, tempFrequency ) );

	m_mapFVData.insert( make_pair( 25, tempIRange ) );


	//	60V	5uA
	tempIRange		= new QFVIIRange;
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000488,-0.002342 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000489,-0.003125 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000476,-0.002997 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.000472,-0.002928 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000462,-0.002776 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.000451,-0.00239 ) ) );

	tempIRange->insert( make_pair( 0.000005, tempFrequency ) );

	//	60V	50uA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000144,0.001992 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000137,0.000474 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000146,-0.00071 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.00015,-0.001316 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000153,-0.001628 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.000153,-0.001275 ) ) );

	tempIRange->insert( make_pair( 0.00005, tempFrequency ) );

	//	60V	500uA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.00012,0.002197 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000136,0.000162 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000146,-0.000762 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.00015,-0.001288 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000152,-0.001161 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.000154,-0.001283 ) ) );

	tempIRange->insert( make_pair( 0.0005, tempFrequency ) );

	//	60V	5mA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000121,0.002223 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000136,0.00019 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000146,-0.000776 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.000149,-0.001286 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000152,-0.001161 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.000155,-0.001351 ) ) );

	tempIRange->insert( make_pair( 0.005, tempFrequency ) );

	//	60V	50mA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000122,0.002194 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000138,0.000166 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000146,-0.00079 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.000149,-0.001296 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000156,-0.001185 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.000154,-0.00148 ) ) );

	tempIRange->insert( make_pair( 0.05, tempFrequency ) );

	//	60V	500mA
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.00012,0.002194 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000138,0.00018 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000146,-0.00079 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.000149,-0.001293 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000153,-0.001175 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.000154,-0.001311 ) ) );

	tempIRange->insert( make_pair( 0.5, tempFrequency ) );

	//	60V	5A
	tempFrequency 	= new QFVIFrequency;
	tempFrequency->insert( make_pair( 5000.0, make_pair(	0.000122,0.002219 ) ) );
	tempFrequency->insert( make_pair( 10000.0, make_pair(	0.000135,0.000206 ) ) );
	tempFrequency->insert( make_pair( 20000.0, make_pair(	0.000146,-0.000769 ) ) );
	tempFrequency->insert( make_pair( 40000.0, make_pair(	0.000149,-0.001304 ) ) );
	tempFrequency->insert( make_pair( 80000.0, make_pair(	0.000153,-0.001157 ) ) );
	tempFrequency->insert( make_pair( 160000.0, make_pair(	0.000154,-0.00134 ) ) );

	tempIRange->insert( make_pair( 5, tempFrequency ) );

	m_mapFVData.insert( make_pair( 60, tempIRange ) );





//	tempFrequency 	= new QFVIFrequency;
//	tempFrequency->insert( make_pair( 5000.0, make_pair(	 ) ) );
//	tempFrequency->insert( make_pair( 10000.0, make_pair(	 ) ) );
//	tempFrequency->insert( make_pair( 20000.0, make_pair(	 ) ) );
//	tempFrequency->insert( make_pair( 40000.0, make_pair(	 ) ) );
//	tempFrequency->insert( make_pair( 80000.0, make_pair(	 ) ) );
//	tempFrequency->insert( make_pair( 160000.0, make_pair(	 ) ) );

}
