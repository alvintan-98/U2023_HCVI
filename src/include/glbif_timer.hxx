#ifndef GLBIF_TIMER_HXX
#define GLBIF_TIMER_HXX

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

   //
   // 48-bit counter/timer
   //
   class eV_glbif_timer
   { // eV_glbif_timer
      private:
         eV_glbif_timer  (void);     // constructor
         ~eV_glbif_timer (void);     // destructor

         static unsigned32  upper16;  // holds virtual bits 48-63

      public:
         static boolean running    (void);
         static double  read       (void);
         static double  resolution (void);
   };// eV_glbif_timer

//
//  24-bit counter/timer
//
class eV_glbif_low_res_timer
{ // eV_glbif_low_res_timer
   private:
      eV_glbif_low_res_timer  (void);     // constructor
      ~eV_glbif_low_res_timer (void);     // destructor

   public:
      static boolean running    (void);
      static double  read       (void);
      static double  resolution (void);
};// eV_glbif_low_res_timer

#endif
