#ifndef EPIF_PHIF_HXX
#define EPIF_PHIF_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eV_epif_phif class is used to interface with the EPIF's Prober/Handler Interface.                                     //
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
#include <tr_typedefs.h>
#endif

const int eV_epif_phif_number_of_channels = 2; // The number of PHIF channels on the EPIF

class eV_epif_phif
  { // eV_epif_phif
    public:
    private:
      eV_epif_phif  (void);  // constructor
      ~eV_epif_phif (void);  // destructor
  };// eV_epif_phif

#endif

