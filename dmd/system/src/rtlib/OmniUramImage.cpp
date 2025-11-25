
/*------------------------------------------------------------------------------
 *
 *
 *
 */
#include <vector>
#include <string>
#include <cstring>
#include "OmniUramImage.h"

/*------------------------------------------------------------------------------
 *
 *
 */
OmniOneUramImage::OmniOneUramImage ( RtAddress     rtAdrs, 
				     unsigned int  offset, 
				     int           blockSize, 
				     UINT*         buf )
    : m_rtAdrs( rtAdrs ),
      m_offset ( offset),
      m_size ( blockSize )
{
    assert ( sizeof( UINT ) == sizeof ( unsigned int ) );

    memcpy ( &m_imageBuffer[ 0 ], buf, blockSize * sizeof ( csc_rt::UINT ) );
}

/*------------------------------------------------------------------------------
 *
 *
 */
void 
OmniUramImage::add ( RtAddress     rtAdrs, 
		     unsigned int  offset, 
		     int           blockSize, 
		     csc_rt::UINT* buf )
{
    OmniOneUramImage oneRam ( rtAdrs, offset, blockSize, buf );
    omniUramsImage.push_back ( oneRam );
}

/*------------------------------------------------------------------------------
 *
 *
 */
const OmniOneUramImage& 
OmniUramImage::getOneUramImage ( unsigned int ramNumber ) const
{
    static OmniOneUramImage dummyOneUramImage ( 0, 0, 0, 0 );

    if ( ramNumber < size ( ) ) {
	return omniUramsImage [ ramNumber ];
    }
    return dummyOneUramImage;
}
