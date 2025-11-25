/* Diagnostic Decompression -- Governs all aspects of decompressing a repetitive pattern in 
                               Dpm memory.  The pattern must be prepared to precise 
                               specifications which are indicated below.

	Copyright (C) Trillium A Division of LTX 1988. Allrights reserved.
*/
     


#include <diagDecompress.hxx>



/* The following externs are used for VX4 decompression */

enum {MAX_GWID_SIZE     = 1024,                           // number of bytes per pin for 
                                                          // gwid.
      PattiqPinMask     = PINS_PER_PATI - 1               // Pattiq serves n pins
      };


unsigned DiagDecompress::address   = 0;
unsigned DiagDecompress::nextDelta = 0;

unsigned DiagDecompress::cmpDataAddr[4];              // Compressed Data Address as loaded
unsigned DiagDecompress::noWordsCmpData;              // No words in compressed data
bool     DiagDecompress::dpcastWritten;               // A flag that allows writing to 
                                                      // dpcast only once per execution.


// A little class to read back the compressed data after storing

class CompressedData {

int state;
int quad;

public:

  CompressedData() {state = 0;}
 ~CompressedData() {}
private:

  unsigned startLoop(int pin, unsigned addr);               // Returns start address

  unsigned next();                                          // returns next compressed word
  };


void DiagDecompress::clearApgins() {
int i;

  for (i = 0; i < EV_MAX_CPM_SIZE; i += 2) 
                                 {evReg.Write(CPMPTR_APG, 0, i); evReg.Write(APGINS, 0, 0);}
  }



// Download the Lookup Table (Gwid) to hardware.
// write the litData to hardware
// For VX4 need to write even gwids to FACPM pin2 memory and write odd gwids to FACPM 
// pin3 memory.  This needs to be done with EXEC only on when writing pin3

// Gwid data comes down in 32 bit words in the following form: D0D1D2D3D4D5D6D7

// The Gwid data written to FACPM pin 2 is:                    D0D1D4D5

// The Gwid data written to FACPM pin 3 is:                            D2D3D6D7


bool DiagDecompress::loadLit(unsigned pin, unsigned noWords, unsigned* litData) {
//short* p;
//short* e      = ((short*) litData) + (noWords * 2);
//int    word;
int    i;
int    quad   =  pin & ~PattiqPinMask;
  
  if (noWords > 2*MAX_GWID_SIZE/4 || (noWords & 1)) return false;

  // write start address to the GWID Address Register

  evReg.Write(CPMPTR_D2, 0, (pin & PattiqPinMask) * MAX_GWID_SIZE);
  
  // download the gwids to even and odd pins...

  for (i = 0; i < noWords; i++) {
    if (i & 1) {evReg.Write(CBALL, 0, 0xe); evReg.Write(FACPM, quad + 3, litData[i]);}
    else       {evReg.Write(CBALL, 0, 0xa); evReg.Write(FACPM, quad + 2, litData[i]);}
    }
  
  evReg.Write(CBALL, 0, 0xa);                                         // turn EXEC OFF
  return true;  
  }


void DiagDecompress::ld(unsigned pin, unsigned noWords, unsigned* cmpData, 
                                                                         unsigned realLng) {
int i;
int quad = pin % 4;
   
  noWordsCmpData = noWords;

  cmpDataAddr[quad] = (1 << 26) - (4 - quad) * noWords * 4;

  evReg.Write(CBALL, 0, 0xa);                                           // turn EXEC,APW OFF

  dpcast(); evReg.Write(CDPTR, pin, cmpDataAddr[quad]);

  for (i = 0; i < noWords; i++) evReg.Write(DPCMP, pin, cmpData[i]);

  nextDelta = realLng; firstWord = cmpData[0];
  }



// Execute Decompression
// after all pins have been loaded then start decompression.
// stay here until all decompression has finished

void DiagDecompress::execute() {
static const tr_float_t time_to_wait = 100e-6;                // wait 100 us
unsigned32              new_addr     = 0;

  evReg.Write(CPMPTR, 0, 0);                                  // To correct a feature!

  evReg.Write(DCMPSTS, 0, 0x500);                             // start decompression

    unsigned                status;
    do {
      
      if (ev_tpa_pause_flag) {evReg.Write(DCMPSTS, 0, 0x1800); break;}              // Reset
      
      ev_delay(time_to_wait);    
      
      status = evReg.Read(DCMPSTS, 0);

      } while (status & 0x100);


  address += nextDelta; dpcastWritten = false;
  }



static int junk;

