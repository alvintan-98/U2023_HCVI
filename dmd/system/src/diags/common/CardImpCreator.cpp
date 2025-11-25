/*-----------------------------------------------------------------------------
 *
 *
 *
 *
 *
 *-----------------------------------------------------------------------------
 */

#include <string>

#include <set>
#include <vector>
#include <map>
#include "CardImpCreator.h"


//-----------------------------------------------------------------------------
//
using namespace csc;
using namespace CSC::Services::Dibu;
using namespace LTXC;

//-----------------------------------------------------------------------------
//
//
CSCCardImpBase *CardImpCreator::getNewCardImp(unsigned int slot, teInstrumentType instrumentType)
{
    CSCCardImpBase* cardImp = 0;

    const CSCTHConfigMap::SlotConfigMap &entry = CSCTHConfigMap::getInstance()->getConfigMapBySlot(slot);

    Core::InstrumentInfo const * instInfo(entry.get_m_instInfoPtr ( ));

    if ( entry.get_m_instrumentType ( ) == instrumentType ) {
	switch ( entry.get_m_instrumentType ( ) ) {
	case keInstrumentType_DIBU:
	    cardImp = new DIBUCardImp(instInfo, slot, " ");
	    break;
	case keInstrumentType_DPin96:
	    cardImp = new CSCDPIN96CardImp(instInfo, slot, " ");
	    break;
	case keInstrumentType_DPS16:
	    cardImp = new CSCDPS16CardImp(instInfo, slot, " ");
	    break;
	default:
	    break;
	}
    }

    return cardImp;
}

//-----------------------------------------------------------------------------
//
//
DIBUCardImp *CardImpCreator::getNewDibuCard(unsigned int slot)
{
    CSCCardImpBase *cardImp = getNewCardImp(slot, keInstrumentType_DIBU);
    return static_cast<DIBUCardImp*>( cardImp );
}

//-----------------------------------------------------------------------------
//
//
CSCDPIN96CardImp*
CardImpCreator::getNewDpin96Card(unsigned int slot)
{
    CSCCardImpBase *cardImp = getNewCardImp(slot, keInstrumentType_DPin96);
    return static_cast<CSCDPIN96CardImp*>( cardImp );
}

