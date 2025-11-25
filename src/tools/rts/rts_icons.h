/////////////////////////////////////////////////////////////////////////////
// Name:        rts_icons.h 
// Purpose:     wx version of real time stats
// Author:      
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_ICONS_H  
#define RTS_ICONS_H   

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif

#include <wx/imaglist.h>


extern const char *enVision_logo1[];
extern const char *enVision_logo2[];
extern const char *green_button[];
extern const char *yellow_button[];
extern const char *red_button[];
extern const char *sort_up[];
extern const char *sort_down[];

enum
{
	RTS_LEAVE_ICON = 0,///< Leave icon
	RTS_ENTER_ICON,///< Enter Icon
	RTS_MAX_LOGO = RTS_ENTER_ICON
};

enum{
	RTS_GREEN_LIGHT = 0,///< Green LED
	RTS_MIN_LIGHT = RTS_GREEN_LIGHT,
	RTS_YELLOW_LIGHT,///< Yellow LED
	RTS_RED_LIGHT,///< Red LED
	RTS_MAX_LIGHT = RTS_RED_LIGHT
};



extern  void BundleLogos(wxImageList& il); ///<packs the logos into the supplied image list
extern  void BundleLights(wxImageList& il); ///<packs the lights into the supplied image list


#endif // RTS_ICONS_H
