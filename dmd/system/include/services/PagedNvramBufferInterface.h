//
//**************************************************************
//
//  PagedNvramBufferInterface.h
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2006
//
//  Author:     Belayneh Zawde
//
//  Description:    
//
//
//--------------------------------------------------------------
#ifndef __PAGED_NVRAM_INTERFACE_H__
#define __PAGED_NVRAM_INTERFACE_H__

#include <sstream>
#include <vector>
#include <map>


//-----------------------------------------------------------------------------
//

namespace CSC {
    namespace Services {

	    typedef std::vector<unsigned int> NvramDataVec;

	    // a map of index and data
	    // The key of the map is the index to weite to 
	    // and the value od the map is the data to write.
	    typedef std::map<unsigned int, unsigned int> NvramDataMap;

	    //-----------------------------------------------------------------------------
	    //
	    class PagedNvramBufferInterface {
	    public:
		PagedNvramBufferInterface ( int nvramSize,
					    int nvramSegmentSize );

		PagedNvramBufferInterface ( PagedNvramBufferInterface& rhs );

		virtual ~PagedNvramBufferInterface ( );

		void clear ( );
	

		unsigned int& operator[] ( unsigned int index );


		const NvramDataVec& data ( )  { return  m_data; }

		virtual void print ( std::stringstream& oStream );

		protected :
		     PagedNvramBufferInterface ( );

		virtual void readOneSegment ( unsigned int index ) = 0;

		virtual void writeOneSegment ( unsigned int index ) = 0;

	    protected:

		int                   m_nvramSegmentSize;

		int                   m_nvramSize;

		size_t                m_userDataSize;

		unsigned int          m_userStartIndexInData;

		unsigned int          m_nvramStartIndex;

		NvramDataVec          m_data;
	    };



    } // Services
} // CSC

#endif // __PAGED_NVRAM_INTERFACE_H__
