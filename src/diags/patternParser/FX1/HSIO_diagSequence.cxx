// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
// Description: Provides an interface between the Yacc++ parser and the diagnostic pattern
//              loader for sequence table information.


#include "yy_ast.h"
#include "yy_err.h"
#include "yy_sym.h"
#include "yy_myref.h"
#include "yy_psrsm.h"
#include "yy_lexsm.h"

  
HsioSequence::HsioSequence():
	name(0),       
	loadAddress(0),
	disparity(FALSE),
	frequency(0),
	lineCount(0),
	hsioMatch0A(0x5C171), hsioMatch0B(0x1C5317),
	hsioMaskMatch0A(0x0), hsioMaskMatch0B(0x0),
	hsioMatch1A(0x5C171), hsioMatch1B(0x1C5317),
	hsioMaskMatch1A(0x0), hsioMaskMatch1B(0x0),
	hsioMatch2A(0x5C171), hsioMatch2B(0x1C5317),
	hsioMaskMatch2A(0x0), hsioMaskMatch2B(0x0),
	hsioMatch3A(0x5C171), hsioMatch3B(0x1C5317),
	hsioMaskMatch3A(0x0), hsioMaskMatch3B(0x0),
	prbs(7), prbsSeed(1), idleSymbol(0x1),
	syncSym(0x155), nSyncSym(0x2AA), syncBoth(FALSE),
	matchTO(600), acquireStartAddr(0), acquireSize(10000)
{
	memset( lines, -1, sizeof(lines) ); 
}
 
HsioSequence::~HsioSequence()
{
  delete name;
}
 
void HsioSequence::SetTimingValue(double freq)
{
	frequency = freq;
}		

bool HsioSequence::SetLines(int line)
{
	if(lineCount == MAX_LINE_COUNT)
		return false;
		
	lines[lineCount++] = line;
	return true;
	
}	


HsioPatternSegment::HsioPatternSegment()
	:startAddress(0),
	length(16)
{
	  
}		
HsioPatternSegment::~HsioPatternSegment()
{	  
}		
 
//Initialize default value for attributes in construstor  
HsioPatAttributes::HsioPatAttributes()
	:sel(HsioPatAttributes::SR),
	nTrack(HsioPatAttributes::TrackSelf),
	repeat(1), 		
	subPeriod(1), 	
	outOfBand(FALSE), 	
	plog(FALSE),
	track(FALSE),			
	jitterInj(FALSE),		
	eyeMask(FALSE),		
	cmode(HsioPatAttributes::NOCMPACQ),
	match(5),
	syncSeg(FALSE)
{	
} 

HsioPatAttributes::~HsioPatAttributes()
{
}

 
 
 
 
 
 
