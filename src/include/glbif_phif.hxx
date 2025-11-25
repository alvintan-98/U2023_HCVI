#ifndef GLBIF_PHIF_HXX
#define GLBIF_PHIF_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eV_glbif_phif class is used to interface with the GLBIF's Prober/Handler Interface.                                     //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//                                                                                                                            //
//    initialize                          The initialize function will do any hardware setups that are necessary.             //
//                                                                                                                            //
//    send_category                       Send category will execute the end-of-test sequence with the passed in category     //
//                                        value.  Optionally, the modulus of the category can be specified for larger         //
//                                        category wrap-around.                                                               //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef TR_TYPEDEFS
#endif

const int eV_glbif_phif_number_of_channels = 2; // The number of PHIF channels on the GLBIF

class eV_glbif_phif
  { // eV_glbif_phif
    public:

    private:
      eV_glbif_phif  (void);  // constructor
      ~eV_glbif_phif (void);  // destructor
  };// eV_glbif_phif

#endif

