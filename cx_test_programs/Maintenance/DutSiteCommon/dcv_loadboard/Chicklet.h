#ifndef CHICKLET_H
#define CHICKLET_H

// Chicklet Class Development Status:  Stubbed for SUSTAINING 04/23/04


#include "Pca9501.h"

typedef enum
{
	IO_BIT_0=0,
	IO_BIT_1,
	IO_BIT_2,
	IO_BIT_3,
	IO_BIT_4,
	IO_BIT_5,
	IO_BIT_6,
	IO_BIT_7
} IO_BIT;

inline IO_BIT &operator++(IO_BIT &ib) {return ib = IO_BIT(ib+1);}

typedef enum
{
	OFF=0,
	ON=1
} BIT_STATE;
inline BIT_STATE &operator!(BIT_STATE &bs) {return bs = (bs==OFF)?ON:OFF;}

class Chicklet : public Pca9501
{
public:
	Chicklet    (UINT instrumentSlot=0);
	~Chicklet   ();

#if 0

20080909 Lew Mullen
Note: Do not restore SetWorkingSlot().
SetWorking slot makes it impossible to maintain
the m_writePortShadow status, which is critical
for single-bit writes using WritePort(bit, state).

	// Set or change the addressed chicklet
	// this sets the device address and in CXe, the SBA/SSBA to use.
	STISTATUS  SetWorkingSlot(UINT instrumentSlot);
#endif /* 0 */

	// Read a header structure
	STISTATUS  ReadId			 (StiFlashHeader &header);
	

	// write an entire byte to the IO_EXPANDER port
	STISTATUS  WritePort         (UCHAR byte);

	// write the state of one bit to the IO_EXPANDER port
	STISTATUS  WritePort         (IO_BIT bit, BIT_STATE state);

	// read an entire byte from the IO_EXPANDER port
	STISTATUS  ReadPort          (UCHAR *byte);


	// retrieve the m_writePortShadow byte (without talking to hardware)
	UCHAR      GetPortShadow     (void);

private:

	UINT      m_address;
	UINT      m_thisChickletsSbaSlot;
	UCHAR     m_writePortShadow;
};
#endif
