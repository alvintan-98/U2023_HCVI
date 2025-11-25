#ifndef MSDPINLEVELS_H
#define MSDPINLEVELS_H

#include "EVm_Include.h"

class EVm_MsdPinLevels	{	// shadow area for the per pin levels to program
public:
	EVm_MsdPinLevels( void );
    void Init( void );

	void SetLoaded( bool state )    {  LevelsLoaded = state; }

	void  SetLevelValue( MSD_LEVEL_TYPE ltype, float val )    {  levelVal[ ltype ] = val; }
	float GetLevelValue( MSD_LEVEL_TYPE ltype )    {  return levelVal[ ltype ]; }
#if EVM_LEVELS_DEBUG
	void DebugDump( void );
#endif

private:
	bool	LevelsLoaded;
	float  levelVal[ MSD_MAX_LEVEL ];		
};


#endif //MSDPINLEVELS_H
