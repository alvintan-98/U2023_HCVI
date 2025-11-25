/*******************************************************************************
      
	Copyright:	(C) LTX 2005. All rights reserved
	Filename:	MSTriggers.cxx
	Purpose:	Interface between the pattern executive and the
			mixed-signal source and measure drivers to implement
			pattern triggers for analog instruments. This is related
			with the generic mixed-signal programming model, in which
			the user is kept away from the instrument trigger buses -
			Action Bus (HF/HFi) and Sync Bus (EX, MX, CX).

        11/09/05   TKP  Created.
*******************************************************************************/

#include "BaseSharedObject.hxx"
#include "symtab.hxx"
#include "array_typedefs.hxx"
#include "Chrptr1dArray.hxx"
#include "SiteSegmentMap.hxx"
#include "set"
#include "iosfwd"
#include "PinType.hxx"

