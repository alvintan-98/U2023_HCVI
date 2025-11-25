// global_vi driver
// 


#include "target_name.h"
#include "UnisonDriver.h"
#include <vector>


#ifndef     GLOBAL_VI_DRVR_H
#define     GLOBAL_VI_DRVR_H

const char *GLOBAL_VI_NAME          = "global_vi";
const char *GLOBAL_VI_GENERIC_NAME  = "vi";
const char *GLOBAL_VI_VERSION       = BUILD_ID;

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	HW Interaction class for properties which use UTL_PROPERTY_STRUCT_PINML
//  test this for read_HW properties
//
template <typename TbaseClass, typename TpropData>
class GLOBAL_VI_PR_HW_INTERACTION: public TbaseClass
{
public:
  GLOBAL_VI_PR_HW_INTERACTION (VI_PR propertyId, VI_PR propertyId_HW, UTL_PROPERTY_DESCRIPTION usageFlags)
	: TbaseClass(propertyId, usageFlags)
  {
	myProperty = propertyId;
	myHWProperty = propertyId_HW;
	writeNotRead = true;
  }
  GLOBAL_VI_PR_HW_INTERACTION (VI_PR propertyId, VI_PR propertyId_HW, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) // for PR_READ_MEASURE_AVERAGE
	: TbaseClass(propertyId, usageFlags, maxChannels, 0.0)
  {
	myProperty = propertyId;
	myHWProperty = propertyId_HW;
	writeNotRead = false;
  }
  
  bool	Validate (const utl_IPinML& pins, TpropData& value) const; //calls _HW version, not used for UTL_PROPERTY_STRUCT_INT_PINML version
  bool	Validate (int hw_type, int pin_index, TpropData& value) const; //not used
  //bool	Validate (const utl_IPinML& pins, const TpropData& value) const; //calls _HW version, not used for UTL_PROPERTY_STRUCT_INT_PINML version
  //bool	Validate (int hw_type, int pin_index, const TpropData& value) const; //not used

  void	Write	 (const utl_IPinML& pins, TpropData& value); //calls _HW version
  void  Read     (const utl_IPinML& pins, TpropData& retValue); // for PR_READ_MEASURE_DATA only
  //void	Write	 (const utl_IPinML& pins, const TpropData& value); //calls _HW version
  //void  Read     (const utl_IPinML& pins, const TpropData& retValue); // for PR_READ_MEASURE_DATA only
  
private:
  VI_PR myProperty;
  VI_PR myHWProperty;
  bool writeNotRead;
};

class GLOBAL_VI_DRIVER : public UTL_DRIVER
{
  static int HWTypeFX1;
  static int HWTypeFX2;
  static int HWTypeFXHV;
  static int HWTypeFXHS;
  
 public:
  std::vector<int> SupportedHardwareTypes;
  
  GLOBAL_VI_DRIVER( void );

  //	get board inventory from tester
  //  and tell the system not to unload you if there is HW which needs you
  // virtual method from /vobs/idrivers/include/dev/dev/UTLDriver.h
  void SetBoardIDs( std::vector< UTL_BOARD_ENTRY >&crate_board_info, bool &OkayToUnload );
  void Initialize (UTL_DRIVER_MODE driver_mode );
  void ProcessEvent( UTL_DRIVER_EVENT driver_event );
 private:
  utl_IPinML allMyChannels;
  GLOBAL_VI_PR_HW_INTERACTION<UTL_PROPERTY_INT_PINML, const int> *myInitProperty;
};

#endif
