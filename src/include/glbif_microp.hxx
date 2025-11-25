#ifdef UNUSED_CADENCE
#ifndef GLBIF_MICROP_HXX
#define GLBIF_MICROP_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eV_glbif_microp class is used to interface/execute code relating to the GLBIF's microprocessor.                         //
//                                                                                                                            //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//                                                                                                                            //
//      reset                               Resets the GLBIF board and all its peripherals.                                    //
//                                                                                                                            //
//      hw_internal_interrupt               Performs the functions that the microprocessor normally would when a hardware     //
//                                          interrupt occurs.                                                                 //
//                                                                                                                            //
//      sw_internal_interrupt               Performs the functions that the microprocessor normally would when a software     //
//                                          interrupt occurs.                                                                 //
//                                                                                                                            //
//                                                                                                                            //
//     get_command_data_pointer             Returns a pointer to the first location of the GLBIF command data queue           //
//                                                                                                                            //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef TR_TYPEDEFS
#endif

class eV_glbif_microp
  { // eV_glbif_microp
    public:
      static void        reset (void);
      static void        reset_gpib (void);
      static void        reset_phif (int phif_port);

    private:
      eV_glbif_microp   (void);  // constructor
      ~eV_glbif_microp  (void);  // destructor
  };// eV_glbif_microp

#endif

#endif // UNUSED_CADENCE
