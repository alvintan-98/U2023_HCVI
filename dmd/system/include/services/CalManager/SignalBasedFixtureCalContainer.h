#pragma once
#ifndef __SIGNAL_BASEDFIXTURE_CAL_CONTAINER_H__
#define __SIGNAL_BASEDFIXTURE_CAL_CONTAINER_H__


#include "FixtureCalContainer.h"

namespace CSC {
    namespace DMD {
	namespace CalManager {

	    //----------------------------------------------------------------------------
	    // This is defined in FixtuerCalContainer.h
	    // typedef std::map<int /*site */, double /* cal value*/> AsiagnalsPerSiteDataValues;

	    class AsignalsFixtureDataContainer;
	    typedef std::map<std::string /* signalName */, AsignalsFixtureDataContainer*> AllSignalsFixtureDataValueList;

	    //----------------------------------------------------------------------------
	    //
	    class AsignalsFixtureDataContainer {

	    public:
	    
		AsignalsFixtureDataContainer ( const std::string& signame );

		void addDataValue( int siteNumber, double dataValue,
				   double valueBaseInFile );

		double dataValue ( int siteNumber );

		void displayCal ( std::ostream& oStream,
				  double        calValueBaseInFile );

	    private:
		AsignalsFixtureDataContainer ( );

	    private:

		std::string                 m_signalName;

		AsiagnalsPerSiteDataValues   m_calValues;
	    };

	    ///-------------------------------------------------------------------
	    //
	    class SignalBasedFixtureDataContainer : public FixtureDataContainer {
	    public:
		SignalBasedFixtureDataContainer ( );

		~SignalBasedFixtureDataContainer( );

		bool calDataHasSignal ( const std::string& signalName ) {
		    return hasSignal ( m_allSignalsCalValueList, signalName );
		}

		bool resistanceDataHasSignal ( const std::string& signalName ) {
		    return hasSignal ( m_allSignalsResistanceValueList, signalName );
		}

		void addOneAsignalCal ( const std::string& signalName,
					const AsiagnalsPerSiteDataValues& aSigPerSiteCal ) {
		    addOneAsignalData( m_allSignalsCalValueList, signalName, aSigPerSiteCal,
				       m_calValueTimeScale ) ;
		}

		void addOneAsignalResistance ( const std::string& signalName,
					       const AsiagnalsPerSiteDataValues& aSigPerSiteRsistance ) {
		    addOneAsignalData( m_allSignalsResistanceValueList, signalName , aSigPerSiteRsistance,
				       m_ResistanceValueScale ) ;
		}

		double calValue ( const std::string& signalName, int site ) {
		    return dataValue ( m_allSignalsCalValueList, signalName, site );
		}
	    
		double resistanceValue ( const std::string& signalName, int site ) {
		    return dataValue ( m_allSignalsResistanceValueList, signalName, site );
		}
	    
		void getAllCalSignalNames ( std::vector<std::string>& signalNames ) {
		    getAllSignalNames (  m_allSignalsCalValueList, signalNames );
		}

		void getAllResistanceSignalNames ( std::vector<std::string>& signalNames ) {
		    getAllSignalNames ( m_allSignalsResistanceValueList, signalNames );
		}

		void displayCal ( std::ostream& oStream,
				  bool          scaled  = true ) {
		    oStream << std::endl << "Timing Cal Data Start :-" << std::endl;
		    displayData ( m_allSignalsCalValueList, oStream, scaled,
				  m_calValueTimeScale ) ;
		    oStream << "Timing Cal Data End" << std::endl;
		    
		}

		void displayResistance ( std::ostream& oStream,
					 bool          scaled  = true ) {
		    oStream << std::endl << "Resisitence Cal Data Start:-" << std::endl;
		    displayData ( m_allSignalsResistanceValueList, oStream, scaled,
				  m_ResistanceValueScale ) ;
		    oStream << "Resisitence Cal Data End" << std::endl;
		}

	    private:
		void getAllSignalNames ( AllSignalsFixtureDataValueList& valueDataList,
					 std::vector<std::string>& signalNames );

		bool hasSignal ( AllSignalsFixtureDataValueList& valueDataList,
				 const std::string&             signalName );

		void addOneAsignalData ( AllSignalsFixtureDataValueList&    valueDataList,
					 const std::string&                signalName,
					 const AsiagnalsPerSiteDataValues& aSigPerSiteCalCal,
					 double                            dataScale);

		double dataValue ( AllSignalsFixtureDataValueList& valueDataList,
				   const std::string& signalName, int site );
	    
		void displayData (  AllSignalsFixtureDataValueList& valueDataList,
				    std::ostream&                  oStream,
				    bool                           scaled,
				    double                         dataScale);

		void displayMissingSignalWarning ( const std::string& signalName );

	    private:

		AllSignalsFixtureDataValueList m_allSignalsCalValueList;

		AllSignalsFixtureDataValueList m_allSignalsResistanceValueList;
	    };


	} // namespace CalManager
    } // namespace DMD
} // namespace CSC

#endif // __SIGNAL_BASED_FIXTURE_CAL_CONTAINER_H__
