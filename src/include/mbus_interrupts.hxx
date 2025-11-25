#ifndef MBUS_INTERRUPTS_HXX
#define MBUS_INTERRUPTS_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eV_mbus_interrupts class is used to handle the multibus interrupts from the TC's perspective.                         //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//                                                                                                                            //
//    acknowledge_interrupt               The acknowledge_interrupt function does the multibus hardware specific work to      //
//                                        handle the interrupts and determine which hardware resource is doing the            //
//                                        interrupting.  The hardware device ID (as described in <interrupts.hxx>) is         //
//                                        returned from this function call.                                                   //
//                                                                                                                            //
//    initialize                          Initializes the multibus interrupt system.  Returns TRUE if all is well, FALSE      //
//                                        otherwise.                                                                          //
//                                                                                                                            //
//    interrupt_pending                   Returns TRUE if an unacknowledged interrupt is pending, FALSE otherwise.            //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

class eV_mbus_interrupts
  { // eV_mbus_interrupts
    public:
      static unsigned32    acknowledge_interrupt (void);
      static boolean       initialize            (void);
      static boolean       interrupt_pending     (void);

    private:
      eV_mbus_interrupts   (void);  // constructor
      ~eV_mbus_interrupts  (void);  // destructor
  };// eV_mbus_interrupts

#endif

