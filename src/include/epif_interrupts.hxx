#ifndef EPIF_INTERRUPTS_HXX
#define EPIF_INTERRUPTS_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eV_epif_interrupts class is used to handle the EPIF interrupts from the TC's perspective.                             //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//                                                                                                                            //
//    acknowledge_interrupt               The acknowledge_interrupt function does the EPIF hardware specific work to          //
//                                        handle the interrupts and determine which hardware resource is doing the            //
//                                        interrupting.  The hardware device ID (as described in <interrupts.hxx>) is         //
//                                        returned from this function call.                                                   //
//                                                                                                                            //
//    initialize                          Initializes the EPIF's interrupt system.  Returns TRUE if all is well, FALSE        //
//                                        otherwise.                                                                          //
//                                                                                                                            //
//    interrupt_pending                   Returns TRUE if an unacknowledged interrupt is pending, FALSE otherwise.            //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

class eV_epif_interrupts
  { // eV_epif_interrupts
    public:
      static boolean       interrupt_pending     (void);

    private:
      eV_epif_interrupts   (void);  // constructor
      ~eV_epif_interrupts  (void);  // destructor
  };// eV_epif_interrupts

#endif

