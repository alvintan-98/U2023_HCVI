#ifndef TPA2_HXX
#define TPA2_HXX

#include <tr_typedefs.h>

class eV_tpa2
  { // eV_tpa2
    private:
      eV_tpa2  (void);     // constructor
      ~eV_tpa2 (void);     // destructor

    public:
      static boolean    valid       (void);
      static unsigned16 read16      (unsigned32);
      static unsigned32 read32      (unsigned32);
      static void       write16     (unsigned32, unsigned16);
      static void       write16_inc (unsigned32, unsigned16);
      static void       write16_inc (unsigned16);
      static void       write32     (unsigned32, unsigned32);
      static void       write32_inc (unsigned32, unsigned32);
      static void       write32_inc (unsigned32);
      static unsigned32 get_tester_type (void);
  };// eV_tpa2

#endif
