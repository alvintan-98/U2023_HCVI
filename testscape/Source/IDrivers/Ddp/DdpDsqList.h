#ifndef DDPDSQLIST_H
#define DDPDSQLIST_H

#ifdef WIN32
#pragma inline_depth( 8 )       // To get the proper recursion on inline functions.
#endif


#include "../../../Core/DynamicDigital/Include/PatternList.h"

#include "DdpAIDriver.h"

/* Class DsqList is used to uterate through selected digital sub-systems on Fusion EX testers
 * Subsystems are also called cages or quadrants. Fusion CX, DX and RX testers have only one digital subsystem
 * 
 * To iterate through cages, simply create DsqList object and use operator++. 
 * The first DsqList created in a sequence of API calls becomes "master list", and all other DsqLists 
 * will return only the DsqSys object selected by master list. This is to make sure that nested API calls
 * operate on the same DsqSys and avoid using global dsqInstance variable. 
 * This behavior can be overridden by using "ignoreNestedLoops" parameter in the constructor
 */

class IDRIVERS_API DsqList
{
public:
	
	// Creates dsq list based on m_cage_enabled value and cage_type array
	DsqList (BOOL ignoreNestedLoops = false);
	
	// Destructor  
	~DsqList ();
	
	// iterate forward 
	const DsqList &operator ++ ( void );
	
	// returns FALSE if list is over
	operator bool ( void ) const;
	
	// get current DsqSys pointer
	DsqSys * Dsq() const;

	// get DsqSys pointer from the cage
	static DsqSys * Dsq(int cage, BOOL showAll = FALSE);

	// the following two functions are aliases for Dsq() methods
	// they are needed for cases where ICompatibility.h defines
	// Dsq macro, which messes up this header and causes link errors
	DsqSys * DsqObj() const;
	static DsqSys * DsqObj(int cage, BOOL showAll = FALSE);
	
	// resets current value to the first dsq in the sequence
	void Reset ( void );
	static BOOL IsInCage (int dpcSlot, DsqSys* dsq);


	PatternList	* pList();
	char cageStr[8];

private:
   short * fullDsqList;
   short * dsqList;
   short numDsq;
   
   short m_cage;
   BOOL m_ignoreNestedLoops;

   static DsqList* m_masterList;
};

// inline definitions
inline DsqSys * DsqList::Dsq() const
{
  return DsqObj();
}

inline DsqSys * DsqList::Dsq(int cage, BOOL showAll)
{
  return DsqObj(cage, showAll);
}



#endif
