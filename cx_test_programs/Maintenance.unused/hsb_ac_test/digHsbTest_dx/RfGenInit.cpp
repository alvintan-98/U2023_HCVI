#include "stdafx.h"
#include "TestExecApi.h"
#include "Rf16/RfGenArr.h"

extern IDRIVERS_API CRfGenArr RfGenerators;

bool Rf16GeneratorInit()
{
	RfGenerators.clear();

	for ( unsigned int box = 0;  box < OEM_BOXES;  box++ )
	{
		if ( CRfGen::GetRfBoxAddr(box) > 0 )
		{
			CRfGen *pGen = new CRfGen( CRfGen::GetRfBoxAddr(box) );
			assert( pGen );
			RfGenerators.push_back( pGen );
		}
	}

	return RfGenerators.Init();
}
