//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Description: Contains code for parsing the diagnostic pattern and timing
//              data.      
//


#include "yy_ast.h"
#include "yy_err.h"
#include "yy_sym.h"
#include "yy_myref.h"
#include "yy_psrsm.h"
#include "yy_lexsm.h"



//HsioPattern Constructor

HsioPattern::HsioPattern(DiagPatternParser& Parser) 
	: parser(Parser),
		name(0),
		type(sTx), //is default??
		loadAddr(-1),
		rowCount(0),
		lineCount(0),
		dupPins(FALSE)
{
	memset(lines,-1,sizeof(lines));
}

bool HsioPattern::SetLines(int line)
{
	if(lineCount == MAX_PAT_LINES)
		return false;
		
	lines[lineCount++] = line;
	return true;
	
}	


//HsioPatternRow Constructor
HsioPatternRow::HsioPatternRow(int n):
	lineCount(n),                             // Determines maximum no of entries in
  patLenght(0),
  patData(NULL),
  label()	
{
	patData = new int32[lineCount];	
	memset(patData, 0, lineCount * sizeof(int32));
}	

HsioPatternRow::~HsioPatternRow()
{
	if( NULL != patData )
	{
		delete[] patData;
	}
}

bool HsioPatternRow::SetVectorData(int data)
{
	
	if(patLenght < lineCount)
	{	
		patData[patLenght++] = data;
		return true;
	}	

	return false;
			
}	

int32 HsioPatternRow::GetVectorData(int num) const
{
		return ( num < patLenght ) ? patData[num] : -1;
}		

/*
HsioLanes::HsioLanes():
	laneCount(0),
	grpName(0)
{
	laneList = new unsigned8;
	
}	

HsioLanes::~HsioLanes()
{
	if( NULL != laneList )
	{
		delete[] laneList;
	}
	
}	

void HsioLanes::SetLane(int lane)
{
	laneList[laneCount] = (unsigned8)lane;
	laneCount++;
	
};
*/
