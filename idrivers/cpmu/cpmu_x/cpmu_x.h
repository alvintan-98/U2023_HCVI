
#ifndef		CPMU_X_DRVR_H
#define		CPMU_X_DRVR_H

#include "UnisonDriver.h"

#define CPMU_X_NAME           "cpmu_x"
#define CPMU_X_GENERIC_NAME   "cpmu"
#define CPMU_X_VERSION        BUILD_ID

class CPMU_X_DRIVER : public UTL_DRIVER
    {
public:
    
    int     HWTypeSYS;
    int     HWTypeOVI;
    int     HWTypeFXHV;
    int     HWTypeFX2;
    int     HWTypeFXHS;
    int     HWTypeFX1;
    int     HWTypeAWGHSB;
    int     HWTypeAWGHSB_BL2;
    int     HWTypeAWGHSB_BL3;
    int     HWTypeSWGHSB;
    int     HWTypeDIGHSB;
    int     HWTypeDIGHSB_BL3;
    
    // constructor creates single object 
    CPMU_X_DRIVER( void  );
    
    // create and register resource and properties
    void Initialize( UTL_DRIVER_MODE driver_mode );
    
    // handle each event accordingly
    void ProcessEvent( UTL_DRIVER_EVENT driver_event );
    void SetBoardIDs(UTL_DRIVER::UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
    void InitializeEntirePropertyCache ();
    
    bool GetParallelOviPins(const utl_IPinML& pins, bool serialMeas);
    bool  ReleaseParallelOviPins();
    
    PinML GetOviPins(const utl_IPinML& pins);
    bool  ReleaseOviPins(const PinML& pins);
/*     void  StartMeasureTask(const utl_IPinML& pins, const UTL_CPMU_MEASURE_SETUP_STRUCT& st); */
    };


class cpmu_x_meas_element
    {
public:
    
   ~cpmu_x_meas_element ();
    
   cpmu_x_meas_element (PinM& opin, PinM& dpin, int omask, bool serial);

   cpmu_x_meas_element (const cpmu_x_meas_element& me);

   cpmu_x_meas_element ();
       
   cpmu_x_meas_element (int omask, bool serial);


    //protected:
    PinML OviPinML;
    PinML DigPinML;
    int   oviMask;
    bool  siteSerialize;


    };





#endif

 
