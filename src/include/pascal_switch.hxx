#ifndef PASCAL_SWITCH_HXX
#define PASCAL_SWITCH_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eV_pascal_switch class is used to implement the switching between pascal software and enVision.  The class is as      //
//  described below:                                                                                                          //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//                                                                                                                            //
//    rtm_ready                           Determine if RTM (on Pascal computer) is ready for enVision to take over.  Return   //
//                                        TRUE if it is ready, FALSE if it is not.                                            //
//                                                                                                                            //
//    semaphore_acquire                   Get the tester semaphore.  Return TRUE if tester is now owned by enVision, FALSE    //
//                                        if it is not.                                                                       //
//                                                                                                                            //
//    semaphore_release                   Release the tester semaphore (make it available for Pascal).                        //
//                                                                                                                            //
//    semaphore_status                    Pass back the present owner of the tester and the last owner.  Return TRUE if the   //
//                                        owners were properly determined, FALSE if they could not be determined.             //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <tr_typedefs.h>

typedef unsigned16 eVt_semaphore_owner;

class eV_pascal_switch
  { // eV_pascal_switch
    public:
      enum {owner_none = 0, owner_pascal = 1, owner_envision = 2};

      static boolean rtm_ready (void);
      static boolean semaphore_acquire (void);
      static void    semaphore_release (void);
      static boolean semaphore_status  (eVt_semaphore_owner &owner, eVt_semaphore_owner &last_owner);

    private:
      eV_pascal_switch  (void);     // constructor
      ~eV_pascal_switch (void);     // destructor
  };// eV_pascal_switch

#endif

