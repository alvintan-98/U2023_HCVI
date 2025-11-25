#ifndef EPIF_TIMER_HXX
#define EPIF_TIMER_HXX

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

class eV_epif_timer
  { // eV_epif_timer
    private:
      eV_epif_timer  (void);     // constructor
      ~eV_epif_timer (void);     // destructor

    public:
      static boolean initialize (void);
      static boolean valid      (void);
      static boolean running    (void);
      static void    start      (void);
      static void    stop       (void);
      static void    set        (void);   // set to computer's time
      static void    set        (double); // set to anytime
      static double  read       (void);
      static double  resolution (void);
  };// eV_epif_timer

#endif
