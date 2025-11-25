#ifndef PHIF_HXX
#define PHIF_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eVt_phif class is used to communicate to the PHIF hardware controllers.  A description is as follows:                 //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//    DebugDump                           Allows a dump of the debug information.                                             //
//                                                                                                                            //
//    error                               Returns TRUE if there has been an error on the PHIF line, FALSE if all is well.     //
//                                        This routine also passes back the status code and text representing the status.     //
//                                        If the "clear" parameter is TRUE, the status is cleared.                            //
//                                                                                                                            //
//    eVt_phif                            Create a PHIF object. Optionally specify the head number, the pointer to the calling//
//                                        method and the modulo value for the category lines.                                 //
//                                                                                                                            //
//    initialize                          Initialize the PHIF port.                                                           //
//                                                                                                                            //
//    get_input_event                     Returns the input event that cause the EIM to be notified. This event is an         //
//                                        enumeration specifing one of the three posibilities; start, restart or EOW          //
//                                        (End of Wafer). Returns TRUE if the read operations were successfull, FALSE         //
//                                        otherwise.                                                                          //
//                                                                                                                            //
//    input_pending                       Determines if there is any input data pending from the PHIF port. TRUE means that   //
//                                        there is data waiting while FALSE means that there is no data waiting. Returns TRUE //
//                                        if the read was correctly performed, FALSE otherwise.                               //
//                                                                                                                            //
//    send_category                       Sends a decoded(only one line active at a time) category to the PHIF port. Returns  //
//                                        TRUE if the category was properly send, FALSE otherwise.                            //
//                                                                                                                            //
//    valid                               Returns TRUE if this PHIF object is valid (good), FALSE otherwise.                  //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <tr_typedefs.h>
#ifndef EXTINTFMID_HXX
#include <ExtIntfMid.hxx>
#endif

enum eVt_phif_input_event {eV_phif_start_input_event, eV_phif_restart_input_event, eV_phif_EOW_input_event };

class eVt_phif
  { // eVt_phif
    public:
                       eVt_phif           (int port_number = 0, int category_modulo = 32, int head = 1, void *method = NULL);  // Primary constructor.
                       ~eVt_phif          (void);                   // destructor.
      void             DebugDump          (FILE *fout = stderr, int indent = 0);
      boolean          input_pending      (boolean& inputs_available);

    private:
                       eVt_phif           (eVt_phif&);   // Declared so the compiler won't generate a default instance.
     eVt_phif&         operator =         (eVt_phif&);   // Declared so the compiler won't generate a default instance.
      void*            phif_support;                     // Pointer to PHIF support object.
      int              phif_number;                      // PHIF controller number for this object.
      int              category_modulus;                 // Modulus for category values.
      boolean          object_ok;                        // Object is valid.
  };// eVt_phif

#endif
