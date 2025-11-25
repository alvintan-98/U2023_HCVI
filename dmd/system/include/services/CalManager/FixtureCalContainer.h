#pragma once
#ifndef __FIXTURE_CAL_CONTAINER_H__
#define __FIXTURE_CAL_CONTAINER_H__

#include <iostream>
#include <map>
#include <vector>

namespace CSC {
    namespace DMD {
	namespace CalManager {

	    //----------------------------------------------------------------------------
	    //
	    typedef std::map<int /*site */, double /* cal value*/> AsiagnalsPerSiteDataValues;

	    ///-------------------------------------------------------------------
	    //
	    class ChannelID {
	    public:
		ChannelID(unsigned int slot, unsigned int pin);

		ChannelID ( const ChannelID& rhs) { m_channelId = rhs.m_channelId; }

		ChannelID& operator=( const ChannelID& rhs ) { m_channelId = rhs.m_channelId; return *this;}

		bool operator==( const ChannelID& rhs ) const { return m_channelId == rhs.m_channelId; }
		bool operator<=( const ChannelID& rhs ) const { return m_channelId <= rhs.m_channelId; }
		bool operator>=( const ChannelID& rhs ) const { return m_channelId >= rhs.m_channelId; }
		bool operator> ( const ChannelID& rhs ) const { return m_channelId > rhs.m_channelId; }
		bool operator< ( const ChannelID& rhs ) const { return m_channelId < rhs.m_channelId; }
		
		unsigned int slot ( ) const { return ( m_channelId >> 16 ) & 0xFFFF; }

		unsigned int pin ( ) const {return m_channelId & 0xFFFF; }

	    private:
		unsigned int m_channelId;
	    };

	    std::ostream& operator<<(  std::ostream& oStream, const ChannelID& chnlId );

	    ///-------------------------------------------------------------------
	    //
	    class FixtureDataContainer {
	    public:
		FixtureDataContainer ( );

		virtual ~FixtureDataContainer( );

		virtual void displayCal ( std::ostream& oStream,
					  bool          scaled  = true ) = 0;

		virtual void displayResistance ( std::ostream& oStream,
						 bool          scaled  = true ) = 0;

		virtual bool calDataHasSignal ( const std::string& signalName );

		virtual bool calDataHasChannel(unsigned int slot, unsigned int channel);

		virtual bool resistanceDataHasSignal ( const std::string& signalName );

		virtual bool resistanceDataHasSignal(unsigned int slot, unsigned int channel);

		virtual void addOneAsignalCal ( const std::string& signalName,
						const AsiagnalsPerSiteDataValues& aSigPerSiteCal );

		virtual void addOneChannelCal(unsigned int slot, unsigned int channel, double xcalValue);

		virtual void addOneAsignalResistance ( const std::string& signalName,
						       const AsiagnalsPerSiteDataValues& aSigPerSiteRsistance );

		virtual void addOneChannelResistance(unsigned int slot, unsigned int channel, double xcalValue);

		virtual double calValue ( const std::string& signalName,
					  int site );
	    
		virtual double calValue(unsigned int slot, unsigned int channel);

		virtual double resistanceValue ( const std::string& signalName,
						 int site );

		virtual double resistanceValue(unsigned int slot, unsigned int channel);

		virtual void getAllCalSignalNames ( std::vector<std::string>& signalNames );

		virtual void getAllResistanceSignalNames ( std::vector<std::string>& signalNames );

		virtual void getAllCalChannels ( std::vector<ChannelID>& channels );

		virtual void getAllResistanceChannels ( std::vector<ChannelID>& channels );

		void setRev ( double revLevel ) { m_fileRevLevel = revLevel; }

		double getRev ( ) { return m_fileRevLevel; }

		void setCalValueTimeScale ( double calValueTimeScale );

		void setResistanceValueScale ( double resistanceValueTimeScale );
		
		void displayAll ( std::ostream& oStream,
				  bool          scaled  = true ) {
		    displayCal ( oStream, scaled );
		    displayResistance ( oStream, scaled );
		}

	    protected:

		double                       m_fileRevLevel;

		int                          m_numberOfWarningsDisplayed;

		int                          m_warningLineLength;

		// the cal value is stored in the file
		// in milli, nano, peco etc seconds
		// this variable will be used to normalize the cal to seconds
		double                       m_calValueTimeScale;

		double                       m_ResistanceValueScale;

	    };

	} // namespace CalManager
    } // namespace DMD
} // namespace CSC

#endif // __FIXTURE_CAL_CONTAINER_H__
