#ifndef _KALOS_COMPAT_H_INCLUDED_

// For ealier versions
#ifndef KALOS_ARCH_1
#ifndef KALOS_ARCH_2
#define KALOS_ARCH_1
#endif
#endif


/********************************************************************/
// Class to allow for differing sizes of DUT_MASK between Kalos
// releases.
/********************************************************************/

#define MAX_KPH_SUPPORTED_DUT_STRUCT  (32)
#define SIZEOF_ULONG  (sizeof(unsigned long))
#define SHIFT_BANK    (sizeof(unsigned long) + 1)
#define BITSOF_ULONG  (SIZEOF_ULONG*8)
#define P_DUT_MASK	  (unsigned long *)

#define SET_DUT_A_B(a, b) {a = (offset>>SHIFT_BANK); b = (offset%BITSOF_ULONG); }

class _kph_dutMask {
private:
  unsigned long *_dut_bits;
  unsigned int _size;
  unsigned int a, b;
  bool _noDelete;

public:
  _kph_dutMask(void) { _dut_bits = new unsigned long [MAX_KPH_SUPPORTED_DUT_STRUCT] ; _size = MAX_KPH_SUPPORTED_DUT_STRUCT; zero(); _noDelete = false; }
  _kph_dutMask(unsigned int size) { _dut_bits = new unsigned long [size] ; _size = size;  zero(); _noDelete = false; }
  _kph_dutMask(unsigned long *v, unsigned int size) { _dut_bits = v; _size = size; _noDelete = true;}

  ~_kph_dutMask(void) { if (_dut_bits && !_noDelete) delete _dut_bits; _dut_bits = NULL; }

  void setSize(unsigned int size) { if (_dut_bits) delete _dut_bits; _dut_bits = NULL; _dut_bits = new unsigned long [size]; _size = size; }

  inline bool isSet(unsigned int offset) { SET_DUT_A_B(a, b); return ( (_dut_bits[a] & (0x01<<b)) ? true : false); }
  inline bool zero(void) { if (!_dut_bits) return false; memset(_dut_bits, 0, (_size * SIZEOF_ULONG)); return true; }

  inline bool set(unsigned int offset) { SET_DUT_A_B(a, b); return ( (_dut_bits[a] |= (0x01<<b)) ? true : false); }
  inline bool clear(unsigned int offset) { SET_DUT_A_B(a, b); return ( (_dut_bits[a] &= ~(0x01<<b)) ? true : false); }

  const _kph_dutMask & operator+=(unsigned int offset) { set(offset); return *this; }

  const _kph_dutMask & operator=(unsigned long *v) {memcpy(_dut_bits, v, (_size * SIZEOF_ULONG)); return *this;}
  const _kph_dutMask & operator=(unsigned long v) {memcpy(_dut_bits, &v, (_size * SIZEOF_ULONG)); return *this;}
//  _kph_dutMask operator=(unsigned long *v[]) {memcpy(_dut_bits, *v, (_size * SIZEOF_ULONG)); return *this;}

  const _kph_dutMask & operator=(_kph_dutMask v) { memcpy(_dut_bits, v._dut_bits, (_size * SIZEOF_ULONG)); return *this;}
  const _kph_dutMask & operator=(_kph_dutMask *v) { memcpy(_dut_bits, v->_dut_bits, (_size * SIZEOF_ULONG)); return *this;}

  operator unsigned long *() const {return _dut_bits; }
};


/********************************************************************/

typedef struct {
	char verStr[64];
	int  Tester_Version;
	int  OS_major_Version;
	int  OS_minor_Version;
	int  OS_patch_Version;
} knet_version;

int k_compat_learn_library(knet_version *loadVersion);

int          k_compat_GetCurrentFlow(char *f);
int          k_compat_SetCurrentFlow(char *f);
void         k_compat_SetDevice(const char * pStr);
bool         k_compat_GetFPDutMask(_kph_dutMask & dMask, unsigned long lowMask, int dutsPerMod);
bool         k_compat_update_wafer_info(void);
const char * k_compat_GetKpjConfig(void);
const char * k_compat_GetKpjSelection(void);
bool         k_compat_SendWaferMaskReady(void);
const char * k_compat_GetDevice(void);



#define _KALOS_COMPAT_H_INCLUDED_
#endif // _KALOS_COMPAT_H_INCLUDED_
