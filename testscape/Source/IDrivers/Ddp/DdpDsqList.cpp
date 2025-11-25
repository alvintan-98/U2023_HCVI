#include "DdpDsqList.h"

DDP_CAGE cage_list[MAX_DSQ_BOARDS] = {
	{ 0, NULL },
    	{ 0, NULL },
    	{ 0, NULL },
	{ 0, NULL }
};

DsqList* DsqList::m_masterList = NULL;

/////////////////////DsqList Implementation/////////////////////
DsqList::DsqList (BOOL ignoreNestedLoops)
{
    m_ignoreNestedLoops = ignoreNestedLoops;
    if (NULL == m_masterList)
      m_masterList = this;

    Reset();
}

// Destructor  
DsqList::~DsqList ()
{
    if (m_masterList == this) 
        m_masterList = NULL;
}

// iterate forward 
const DsqList &DsqList::operator ++ ( void )
{
	if (m_masterList == this || m_ignoreNestedLoops) {
		do {
			m_cage++;
			if (m_cage >= OEM_CAGES) 
				break;
		} while (!cage_list[m_cage].selected);
	}
	else {
		// only dsq selected by the master list is shown, so iteration ends immediately
		m_cage = OEM_CAGES;
	}

	return *this;
}

// returns FALSE if list is over
DsqList::operator bool ( void ) const
{
	if (m_cage >=0 && m_cage < OEM_CAGES)
		return true;
	else
		return false;
}

// get current DsqSys pointer
DsqSys * DsqList::DsqObj() const
{
	if ((m_cage >=0) && (m_cage < OEM_CAGES))
	return cage_list[m_cage].dsq;
	else 
		return NULL;	
}

//get DsqSys pointer from the cage
DsqSys * DsqList::DsqObj(int cage, BOOL showAll)
{
	if (showAll == TRUE) {
		return cage_list[cage-1].dsq;
	} else {
		if (cage_list[cage-1].selected == TRUE)
			return cage_list[cage-1].dsq;
		else 
			return NULL;
	}
}


// resets current value to the first dsq in the sequence
void DsqList::Reset ( void )
{
  if (m_masterList == this || m_ignoreNestedLoops) {
	m_cage = -1;
	do {
		m_cage++;
		if (m_cage >= OEM_CAGES) break;
	} while (!cage_list[m_cage].selected);
  }
  else {
    m_cage = m_masterList->m_cage;
  }
}


PatternList	* DsqList::pList()
{
	return &(cage_list[m_cage].dsq->pList);
}

BOOL DsqList::IsInCage (int dpcSlot, DsqSys* dsq)
{
	int dsqSlot = dsq->BaseBoard()->GetSlotNum();
	BOOL res = ((dpcSlot / OEM_TESTHEAD_SLOTS) == (dsqSlot / OEM_TESTHEAD_SLOTS));
	return res;
}
