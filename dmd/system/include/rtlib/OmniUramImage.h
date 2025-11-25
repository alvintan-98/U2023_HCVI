
#if !defined( __OMNI_URAM_IMAGE__H )
#define __OMNI_URAM_IMAGE__H 

#include <vector>

#include "csc_rt.h"
#include "ktypes.h"
#include <assert.h>

class OmniOneUramImage {

 public:
    typedef unsigned int  OneUramImageBuffer[ 8000 ];

 public:
    OmniOneUramImage ( RtAddress     m_rtAdrs, 
		       unsigned int  offset, 
		       int           blockSize, 
		       csc_rt::UINT* buf );

    ~OmniOneUramImage ( ) {; }

    RtAddress rtAddress ( ) const { return m_rtAdrs; }

    unsigned int offset ( ) const { return m_offset; }

    unsigned int size ( ) const { return m_size; }

    const OneUramImageBuffer& imageBuffer ( ) const { return m_imageBuffer; }

 private:
    RtAddress          m_rtAdrs;
    unsigned int       m_offset;
    unsigned int       m_size;
    OneUramImageBuffer m_imageBuffer;
};

class OmniUramImage {
 public:
    OmniUramImage ( ) {;}

    unsigned int size ( ) const { return omniUramsImage.size ( ); }

    const OmniOneUramImage& getOneUramImage ( unsigned int ramNumber ) const;

    void add (RtAddress m_rtAdrs, unsigned int offset, int blkSize, csc_rt::UINT* buf );
	
    void clear ( ) { omniUramsImage.clear (); }

 private:
    std::vector<OmniOneUramImage> omniUramsImage;
};

#endif // __OMNI_URAM_IMAGE__H 
