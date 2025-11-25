#ifndef GLBIF_INTERRUPTS_HXX
#define GLBIF_INTERRUPTS_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eV_glbif_interrupts class is used to handle the GLBIF interrupts from the TC's perspective.                             //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//                                                                                                                            //
//    acknowledge_interrupt               The acknowledge_interrupt function does the GLBIF hardware specific work to          //
//                                        handle the interrupts and determine which hardware resource is doing the            //
//                                        interrupting.  The hardware device ID (as described in <interrupts.hxx>) is         //
//                                        returned from this function call.                                                   //
//                                                                                                                            //
//    initialize                          Initializes the GLBIF's interrupt system.  Returns TRUE if all is well, FALSE        //
//                                        otherwise.                                                                          //
//                                                                                                                            //
//    interrupt_pending                   Returns TRUE if an unacknowledged interrupt is pending, FALSE otherwise.            //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

class eV_glbif_interrupts
  { // eV_glbif_interrupts
    public:
      static boolean       initialize            (void);

    private:
      eV_glbif_interrupts   (void);  // constructor
      ~eV_glbif_interrupts  (void);  // destructor
  };// eV_glbif_interrupts

#endif

