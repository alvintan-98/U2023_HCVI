#pragma once
#ifndef __INTER_SLOT_CAL_CONTAINER_H__
#define __INTER_SLOT_CAL_CONTAINER_H__

#include <iostream>
#include <map>
#include <vector>

namespace CSC {
    namespace DMD {
	namespace CalManager {

	    //----------------------------------------------------------------------------
	    //
	    class AslotCalContainer;
	    typedef std::vector<AslotCalContainer* >   InterSlotsCalList;
	    typedef std::map<int, InterSlotsCalList* > PerModuleInterSlotsCalList;

	    typedef std::map<int /* slot */, double /* calValue */> InterSlotCalValuesMap;
	    typedef std::map<int /* module */, InterSlotCalValuesMap> AllModuleInterSlotCalMap;

	    //----------------------------------------------------------------------------
	    //
	    class AslotCalContainer {

	    public:
	    
		AslotCalContainer(int slotNumber, double calValue);

		int slotNumber ( ) const { return m_slotNumber ; } 

		void setCalValue ( double _calValue ) { m_calValue = _calValue; }

		double calValue ( ) const { return m_calValue ; } 

		static void setDefaultCalValue ( double theDefaultCalValue );

		static double defaultCalValue ( ) { return m_defaultCalValue; };
		    
		void displayCal ( std::ostream& oStream,
				  double        calValueTimeScale ) const;

	    private:
		AslotCalContainer ( );

	    private:
		int      m_slotNumber;

		double   m_calValue;

		static   double m_defaultCalValue;
	    };

	    ///-------------------------------------------------------------------
	    //
	    
	    class InterSlotCalContainer {
	    public:
		InterSlotCalContainer ( );

		~InterSlotCalContainer( );

		void setCalValueTimeScale ( double calValueTimeScale );

		double calValueTimeScale (  );

		const AslotCalContainer*
		    getSlotCalContainer(int slotNumber) const;

		bool hasSlot(int slotNumber);

		void addOneSlotCal(int slotNumber,double calValue);

		double calValue(int slotNumber) const;

		void setDefaultCalValue ( );

		void setDefaultCalValue ( double theDefaultCalValue );

		double defaultCalValue (  ) const;
	    
		void getAllSlotNumbers(std::vector<int>& slotNumbers) const;

		void getAmodulesInterSlotCalData(InterSlotCalValuesMap &interSlotCalValues) const;

		void getAllModuleNumbers ( std::vector<int>& moduleNumbers ) const;

		void getAllInterSlotCalValues ( AllModuleInterSlotCalMap& 
						modulesInterSlotCal ) const;

		void displayCal (  std::ostream& oStream,
				   bool scaled = true ) const;

	    private:

		void deleteInterSlotsCalList ( InterSlotsCalList& slotsCalList );

		InterSlotsCalList* getAmodulesSlotsCalContainer(bool create = false) const; 

		double calcDefaultCalValue ( );

		void sumAmodulesCalValues ( InterSlotsCalList& slotsCalList,
					      double&       sumOfCalValues,
					      int&          numberOfSlots );

		void displayCal ( std::ostream&       oStream,
				  bool                scaled,
				  const InterSlotsCalList& slotsCalList) const;

	    private:

		// the cal value is stored in the file
		// in milli, nano, peco etc seconds
		// this variable will be used to normalize the cal to seconds
		double                       m_calValueTimeScale;

		PerModuleInterSlotsCalList        m_perModuleInterSlotsCalList;
	    };

	} // namespace CalManager
    } // namespace DMD
} // namespace CSC

#endif // __INTER_SLOT_CAL_CONTAINER_H__



    
