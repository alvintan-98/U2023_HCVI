#pragma once
/*************************************************************************\
* (c) Copyright 2013-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  GX Digital Support methods.
 * 
*/
/*
 * History:
 *   20150422 Niraj Rangwala
*/

#include "dev/PinSupport.h"
#include "UnisonDriver.h"

namespace GX {



    // This class contains methods which are needed by GX Digital driver as well as other support driver.
    class GXDigitalSupport {
    public:
        GXDigitalSupport();
        ~GXDigitalSupport();
        static GXDigitalSupport &reference();

		    enum CalSections
		    {
		    	ALL_CALS = 0,
		    	VIH_CALS,
		    	VIL_CALS,
		    	VTT_CALS,
		    	RLOAD_CALS,
		    	PREROUT_CALS,
		    	ROUT_CALS
		    };

        static utl_HWAttr &GetGXHWAttrFilter();
        static int GetGXBoardVariation(int slot);
        static bool IsSpearRevABorC(int slot);
        static bool IsSpearRevD(int slot);
        void useCalMode(const utl_IPinML &ipins, int mode);
        bool updateCal(const utl_IPinML &ipins, int mode, CalSections item = ALL_CALS);
        bool isLessThanRevD(int slot);
        bool isLessThanRevD(const utl_IPinML &ipins);
        void setSuperSpeedMode(const utl_IPinML &iPins);
        void FindClosestTo50pct( int samplesArr[], int searchStep, int nCount, double & foundCenterAdj, bool dbg );

        // Get/Set for getting access to physical driver properties across different physical drivers

    private:
        GXDigitalSupport(const GXDigitalSupport&);
        GXDigitalSupport &operator=(const GXDigitalSupport&);

    }; // class GXDigitalSupport
    
}; // end namespace GX
