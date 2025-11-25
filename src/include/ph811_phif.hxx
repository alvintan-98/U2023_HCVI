#ifndef PH811_PHIF_HXX
#define PH811_PHIF_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eV_ph811_phif class is used to interface with the Micromaster/Deltamaster PH811 Universal Prober/Handler Interface.   //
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

const int eV_ph811_phif_number_of_channels = 2;

class eV_ph811_phif
  { // eV_ph811_phif
    public:
      static void initialize    (int phif_channel);
      static void send_category (int phif_channel, int category, int modulus = 32);

    private:
      eV_ph811_phif  (void);  // constructor
      ~eV_ph811_phif (void);  // destructor
  };// eV_ph811_phif

#endif

