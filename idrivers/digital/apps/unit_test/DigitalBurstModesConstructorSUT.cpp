#include <unit_test/LtxSutMacros.h>
#include <UTLDigitalSupport.h>

using namespace UTL;
bool CompareDBMObjects( DigitalBurstModes &obj1, DigitalBurstModes &obj2 )
{
   if ( ( obj1.IgnoreCount == obj2.IgnoreCount ) &&
	( obj1.CollectMode == obj2.CollectMode ) &&
	( obj1.CollectSize == obj2.CollectSize ) )
   {
       return true;
   }
   return false;
}

TEST( Constructors)
{

	UTL::DigitalBurstModes A;

	IntS ignoreCount( 10 );

	UTL::DigitalBurstModes E( ignoreCount );
	UTL::DigitalBurstModes E1( 10 );
	UTL::DigitalBurstModes E2((unsigned) 10);
	UTL::DigitalBurstModes E3('?');

        DigitalCollectModeS collectMode( DIGITAL_COLLECT_PATTERN );

	IntS collectSize( 5 );
	UTL::DigitalBurstModes G( collectMode, collectSize );
	UTL::DigitalBurstModes G1( DIGITAL_COLLECT_PATTERN, collectSize );
	UTL::DigitalBurstModes G2( collectMode, 5 );
	UTL::DigitalBurstModes G3( DIGITAL_COLLECT_PATTERN, 5 );

	UTL::DigitalBurstModes H( ignoreCount, collectMode, collectSize );
	UTL::DigitalBurstModes H1( ignoreCount, DIGITAL_COLLECT_PATTERN, collectSize );
	UTL::DigitalBurstModes H2( ignoreCount, collectMode, 5 );
	UTL::DigitalBurstModes H3( ignoreCount, DIGITAL_COLLECT_PATTERN, 5 );
	UTL::DigitalBurstModes H4( 10, collectMode, collectSize );
	UTL::DigitalBurstModes H5( 10, DIGITAL_COLLECT_PATTERN, collectSize );
	UTL::DigitalBurstModes H6( 10, collectMode, 5 );
	UTL::DigitalBurstModes H7( 10, DIGITAL_COLLECT_PATTERN, 5 );

        CHECK( A.IgnoreCount == UTL::UTL_VOID );
        CHECK( A.CollectMode == UTL::UTL_VOID );
        CHECK( A.CollectSize == UTL::UTL_VOID );

        CHECK( E.IgnoreCount == ignoreCount );
        CHECK( E.CollectMode == UTL::UTL_VOID );
        CHECK( E.CollectSize == UTL::UTL_VOID );

        CHECK( CompareDBMObjects( E, E1 ) );
        CHECK( CompareDBMObjects( E, E2 ) );
	// note E3 should not equal E...
        CHECK( ! CompareDBMObjects( E, E3 ) );
        CHECK( E3.IgnoreCount == '?' );

        CHECK( G.IgnoreCount == UTL::UTL_VOID );
        CHECK( G.CollectMode == collectMode );
        CHECK( G.CollectSize == collectSize );

        CHECK( CompareDBMObjects( G, G1 ) );
        CHECK( CompareDBMObjects( G, G2 ) );
        CHECK( CompareDBMObjects( G, G3 ) );

        CHECK( H.IgnoreCount == ignoreCount );
        CHECK( H.CollectMode == collectMode );
        CHECK( H.CollectSize == collectSize );

        CHECK( CompareDBMObjects( H, H1 ) );
        CHECK( CompareDBMObjects( H, H2 ) );
        CHECK( CompareDBMObjects( H, H3 ) );
        CHECK( CompareDBMObjects( H, H4 ) );
        CHECK( CompareDBMObjects( H, H5 ) );
        CHECK( CompareDBMObjects( H, H6 ) );
        CHECK( CompareDBMObjects( H, H7 ) );

}

SIMPLE_RUN_ALL()

