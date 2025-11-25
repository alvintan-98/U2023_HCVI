#ifndef TPA2_TIMER_HXX
#define TPA2_TIMER_HXX

#include <tr_typedefs.h>

class eV_tpa2_timer
  { // eV_tpa2_timer
    private:
      eV_tpa2_timer  (void);     // constructor
      ~eV_tpa2_timer (void);     // destructor

    public:
      static boolean initialize (void);
      static boolean valid      (void);
      static boolean running    (void);
      static void    enable     (void);
      static void    disable    (void);
      static void    start      (void);
      static void    stop       (void);
      static void    set        (void);   // set to computer's time
      static void    set        (double); // set to anytime
      static double  read       (void);
      static double  resolution (void);
  };// eV_tpa2_timer

#endif
