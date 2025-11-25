 /******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveDMMTypes.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2007-07-18 13:58:40 +0200 (Wed, 18 Jul 2007) $
\version    1.0
\par        $Revision: 2299 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MULTI_WAVE_8_DMM_TYPES_H
#define CSC_MULTI_WAVE_8_DMM_TYPES_H

namespace multiwave
{
	namespace dmm
	{
		typedef enum // dmm connection
		{
			OPEN          ,
			VMEAS_CALN	  ,
			VMEAS_CALP    ,
			VMEAS_RSENSE  ,
			IMEAS_CALP    ,			
			RMEAS_KELVIN  ,
			MEAS_DIFF
					
		} connection_t;
	}
};

#endif
