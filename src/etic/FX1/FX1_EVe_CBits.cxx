//
//
// Author: Rajshri Kumar
// Module: EVe_CBits.cxx
// Description:
//
#include <ev_TM_cbit.hxx>
#include <etic/EVe_CBits.hxx>


ETIC_DEFINITIONS(EVe_CBits);

extern ev_TC_Globals *ev_TC_dpr;

static void WriteCbitMultisite( int32 t_pin, EVe_CBits::Action_E Action );
static void ReadCbitMultisite( int32 t_pin, int pinNum, int site, ev_multi_boolean *BoolValue );
extern int ev_fpga_cbit( int reg, int data );

void EVe_CBits::
Execute() {
    switch (Action) {
        case GET:
        {
            Region_Timer rt("EVe_CBits::Execute -- GET", __FILE__, __LINE__, this);
            RTTS_TRACE1(EV_GET_CBITS, "EVe_CBits::Execute-GET(%d)", (int) PinDef);
            int32 t_pin;
            int bit_num = 0;
            int Pin;
            evTestCh TestPin;
            TPAPinIterator PinLoop((int) PinDef);
            while ((Pin = PinLoop.Next()) != TR_NULL_PIN) {
                TPASinglePinIterator SLoop(Pin);
                while ((TestPin = SLoop.Next()) != TR_NULL_PIN) {
                    t_pin = TestPin.Get();
                    if ((t_pin >= FIRST_CBIT) && (t_pin <= LAST_DSCM_BITS)) {
                        int cbit = t_pin - FIRST_CBIT;
                        int reg_index = cbit / 8; // Each reg_index contains one byte of information
                        int bit_mask = 1 << (cbit & 0x7);
                        if ((ev_TC_dpr -> SCMData[reg_index + EV_TC_DPR_CBIT_OFFSET] & bit_mask) == 0) {
                            BitPattern[bit_num >> 5] |= (1 << (bit_num & 0x1F));
                        } else {
                            BitPattern[bit_num >> 5] |= 0;
                        }
                    }
                    if ((t_pin >= OVICBIT1) && (t_pin <= OVICBIT640)) {
                        int cbit = t_pin - OVICBIT1;
                        int reg_index = cbit / 8; // Each reg_index contains one byte of information
                        int bit_mask = 1 << (cbit & 0x7);
                        if ((ev_TC_dpr -> SCMData[reg_index + EV_TC_DPR_OVICBIT_OFFSET] & bit_mask) == 0) {
                            BitPattern[bit_num >> 5] |= (1 << (bit_num & 0x1F));
                        } else {
                            BitPattern[bit_num >> 5] |= 0;
                        }
                    }
                    if ((t_pin >= HCOVICBIT1) && (t_pin <= HCOVICBIT640)) {
                        int cbit = t_pin - HCOVICBIT1;
                        int reg_index = cbit / 8; // Each reg_index contains one byte of information
                        int bit_mask = 1 << (cbit & 0x7);
                        if ((ev_TC_dpr -> SCMData[reg_index + EV_TC_DPR_HCOVICBIT_OFFSET] & bit_mask) == 0) {
                            BitPattern[bit_num >> 5] |= (1 << (bit_num & 0x1F));
                        } else {
                            BitPattern[bit_num >> 5] |= 0;
                        }
                    }
                }
                bit_num++;
            }
            RTTS_TRACE0(EV_GET_CBITS, "EVe_CBits::Execute-GET complete");
        }
            break;
        case SET:
        {
            Region_Timer rt("EVe_CBits::Execute -- SET", __FILE__, __LINE__, this);

            RTTS_TRACE5(EV_SET_CBITS, "EVe_CBits::Execute-SET(%d, 0x%X, 0x%X, 0x%X, 0x%X)",
                    (int) PinDef, BitPattern[0], BitPattern[1], BitPattern[2], BitPattern[3]);

            // Determine cbit type
            TPAPinIterator PinLoop((int) PinDef);
            int Pin = PinLoop.Start(); // The first cbit pin only
            TPASinglePinIterator SLoop(Pin);
            evTestCh TestPin = SLoop.Start();
            int t_pin = TestPin.Get();

#define NUMTMBD 4
            int Tmbd[NUMTMBD], bit_mask;
            memset(Tmbd, char (0), sizeof (Tmbd));
            int bit_data = BitPattern[0] & 1;
            if ((t_pin >= FXCBIT1) && (t_pin <= FXCBIT64)) { // fxcbit
                TPAPinIterator PinLoop1((int) PinDef);
                while ((Pin = PinLoop1.Next()) != TR_NULL_PIN) {
                    TPASinglePinIterator SLoop1(Pin);
                    while ((TestPin = SLoop1.Next()) != TR_NULL_PIN) {
                        t_pin = TestPin.Get();
                        if ((t_pin >= FXCBIT1) && (t_pin <= FXCBIT64)) {
                            int cbit = t_pin - FXCBIT1;
                            int tmbd_index = cbit / 16; // Each tmbd contains 16-bit cbit data
                            if (((cbit / 8) % 2) == 0) // Lower half
                                bit_mask = 0x80 >> (cbit & 0x7); // bit0:fxcbit8 bit7:fxcbit1
                            else // Upper half
                                bit_mask = 0x800000 >> (cbit & 0x7); // bit23:fxcbit9 bit16:fxcbit16

                            Tmbd[tmbd_index] = 1;
                            BitPattern[tmbd_index] |= bit_mask;

                            if (bit_data == 1)
                                BitPattern[tmbd_index] &= ~bit_mask;
                        }
                    }
                }
                for (int i = 0; i < NUMTMBD; i++)
                    if (Tmbd[i]) {
                        int Cur_cbit_set = evReg.Read(TMCBITS, 128 * i); // Read the current cbit
                        int New_cbit_set = (bit_data == 1) ? (BitPattern[i] & Cur_cbit_set) : (BitPattern[i] | Cur_cbit_set); // Set new cbit
                        evReg.Write(TMCBITS, 128 * i, (0x01000100 | New_cbit_set));
                    }
            } else // others
                EVe_CBIT_Control(PinDef, BitPattern.GetArray(), CBitValue::NUM_WORDS);
        }
            break;
        case GET_MS: // multi-site get
        {
            Region_Timer rt("EVe_CBits::Execute -- GET_MS", __FILE__, __LINE__, this);
            int32 t_pin;
            int Pin;
            int pinNum = 0;
            evTestCh TestPin;
            TPAPinIterator PinLoop((int) PinDef);
            while ((Pin = PinLoop.Next()) != TR_NULL_PIN) {
                TPASinglePinIterator SLoop(Pin); // loop through sites on a single pin
                while ((TestPin = SLoop.Next()) != TR_NULL_PIN) {
                    int site = SLoop.GetSite();
                    t_pin = TestPin.Get();
                    // Read into the BoolValue multi-site array
                    ReadCbitMultisite(t_pin, pinNum, site, EVe_CBits::BoolValue);
                }
                pinNum++;
            }
        }
            break;
        case OPEN_MS:
        case CLOSE_MS:
        {
            Region_Timer rt("EVe_CBits::Execute -- OPEN_MS", __FILE__, __LINE__, this);
            int32 t_pin;
            int Pin;
            evTestCh TestPin;
            TPAPinIterator PinLoop((int) PinDef);
            while ((Pin = PinLoop.Next()) != TR_NULL_PIN) {
                TPASinglePinIterator SLoop(Pin);
                while ((TestPin = SLoop.Next()) != TR_NULL_PIN) {
                    t_pin = TestPin.Get();
                    WriteCbitMultisite(t_pin, Action);
                }
            }
        }
            break;
        case SET_PIN_MS:
        {
            Region_Timer rt("EVe_CBits::Execute -- SET_PIN_MS", __FILE__, __LINE__, this);
            int32 t_pin;
            int Pin1;
            TPAPinIterator PinLoop1((int) PinDef);
            while ((Pin1 = PinLoop1.Next()) != TR_NULL_PIN) {
                bool doClosePin = false;
                int Pin2;
                TPAPinIterator PinLoop2((int) PinDefExtra);
                while ((Pin2 = PinLoop2.Next()) != TR_NULL_PIN) {
                    if (Pin1 == Pin2) {
                        doClosePin = true;
                        break;
                    }
                }
                evTestCh TestPin;
                TPASinglePinIterator SLoop(Pin1);
                if (doClosePin) {
                    // close the cbit
                    while ((TestPin = SLoop.Next()) != TR_NULL_PIN) {
                        t_pin = TestPin.Get();
                        WriteCbitMultisite(t_pin, CLOSE_MS);
                    }
                } else {
                    // open the cbit
                    while ((TestPin = SLoop.Next()) != TR_NULL_PIN) {
                        t_pin = TestPin.Get();
                        WriteCbitMultisite(t_pin, OPEN_MS);
                    }
                }
            }
        }
            break;
        case SET_SET_MS:
        {
            Region_Timer rt("EVe_CBits::Execute -- SET_SET_MS", __FILE__, __LINE__, this);
            int setIdx = 0;
            int i = 1;
            int32 t_pin;
            int Pin;
            evTestCh TestPin;
            TPAPinIterator PinLoop((int) PinDef);
            while ((Pin = PinLoop.Next()) != TR_NULL_PIN) {
                TPASinglePinIterator SLoop(Pin);
                if (setIdx < CloseListLength && CloseList[setIdx] == i) {
                    // close the cbit
                    while ((TestPin = SLoop.Next()) != TR_NULL_PIN) {
                        t_pin = TestPin.Get();
                        WriteCbitMultisite(t_pin, CLOSE_MS);
                    }
                    setIdx++; // look for next pin in the list
                } else {
                    // open the cbit
                    while ((TestPin = SLoop.Next()) != TR_NULL_PIN) {
                        t_pin = TestPin.Get();
                        WriteCbitMultisite(t_pin, OPEN_MS);
                    }
                }
                i++;
            }
        }
    } // end switch
}

// Translates as follows:
// Input   0 1 2 3  4  5  6  7
// Output  3 4 5 6 12 13 14 15
// Note: This assumes that the input is 0 to 7
static int hwRegLookup(int hw_reg_offset) {
    if(hw_reg_offset < 4) {
        return hw_reg_offset + 3;
    } else {
        return hw_reg_offset + 12;
    }
}

static void ReadCbitMultisite( int32 t_pin, int pinNum, int site, ev_multi_boolean *BoolValue )
{
    // BoolValue must be all false (open) when passed in.
    // This is done by default in the constructor.
    // false = open, true = closed
    
    if (ev_CBIT_TM::ValidDigitalCBIT(t_pin)) {
        int cbit = t_pin - FIRST_CBIT;
        int hw_reg_index = hwRegLookup( cbit/8 ); // Each hardware reg_index contains one byte of information
        int hw_bit_mask = 1 << (cbit % 8);
        if ( ev_TC_dpr->SCMData[hw_reg_index] & hw_bit_mask ) {
            // closed
            BoolValue[pinNum][site] = true;
        } 
    } else if (ev_CBIT_TM::ValidDigitalFXCBIT(t_pin)) {
        int cbit = t_pin - FXCBIT1;
        int bit_mask;
        int tmbd_index = cbit / 16; // Each tmbd contains 16-bit cbit data
        if (((cbit / 8) % 2) == 0) // Lower half
            bit_mask = 0x80 >> (cbit & 0x7); // bit0:fxcbit8 bit7:fxcbit1
        else // Upper half
            bit_mask = 0x800000 >> (cbit & 0x7); // bit23:fxcbit9 bit16:fxcbit16

        int regValue = evReg.Read(TMCBITS, 128 * tmbd_index); // Read the current cbit
        if( regValue & bit_mask ) {
            BoolValue[pinNum][site] = true;
        }
    } else if (ev_CBIT_TM::ValidOVICBIT(t_pin) ) {
        int cbit = t_pin - OVICBIT1; 
        int ovi = cbit + OVI1; // convert from OviCbit to Ovi

        int state = ev_vi_get_cbit(ovi); // Testscape routines require an ovi resource
        if( state ) {
            BoolValue[pinNum][site] = true;
        }
    } else if (ev_CBIT_TM::ValidHCOVICBIT(t_pin)) {
        int cbit = t_pin - HCOVICBIT1;
        int hcovi = cbit + HCOVI1; // convert from HCOviCbit to HCOvi

        int state = ev_vi_get_cbit(hcovi); // Testscape routines require an ovi resource
        if( state ) {
            BoolValue[pinNum][site] = true;
        }
    }
}

static void WriteCbitMultisite( int32 t_pin, EVe_CBits::Action_E Action )
{
    if (ev_CBIT_TM::ValidDigitalCBIT(t_pin)) {
        int cbit = t_pin - FIRST_CBIT;
        int hw_reg_index = hwRegLookup( cbit/8 ); // Each hardware reg_index contains one byte of information
        int hw_bit_mask = 1 << (cbit % 8);

        if( Action ==  EVe_CBits::OPEN_MS) { 
            // open - clear bit in register
            ev_TC_dpr->SCMData[hw_reg_index] &= ~hw_bit_mask;
        } else {
            // close - set bit in register
            ev_TC_dpr->SCMData[hw_reg_index] |= hw_bit_mask;
        }
       	ev_fpga_cbit(hw_reg_index,ev_TC_dpr->SCMData[hw_reg_index]); // write to the hardware
    } else if (ev_CBIT_TM::ValidDigitalFXCBIT(t_pin)) {
        int cbit = t_pin - FXCBIT1;
        int bit_mask;
        int tmbd_index = cbit / 16; // Each tmbd contains 16-bit cbit data
        if (((cbit / 8) % 2) == 0) // Lower half
            bit_mask = 0x80 >> (cbit & 0x7); // bit0:fxcbit8 bit7:fxcbit1
        else // Upper half
            bit_mask = 0x800000 >> (cbit & 0x7); // bit23:fxcbit9 bit16:fxcbit16

        int regValue = evReg.Read(TMCBITS, 128 * tmbd_index); // Read the current cbit
        if( Action ==  EVe_CBits::OPEN_MS) {
            // open
            regValue &= ~bit_mask;
        } else {
            // close
            regValue |= bit_mask;
        }
        evReg.Write(TMCBITS, 128 * tmbd_index, (0x01000100 | regValue));
    } else if (ev_CBIT_TM::ValidOVICBIT(t_pin)) {
        int cbit = t_pin - OVICBIT1; 
        int ovi = cbit + OVI1; // convert from OviCbit to Ovi
        if( Action ==  EVe_CBits::OPEN_MS) { 
            // open
            ev_vi_cbit(ovi, 1); // Testscape routines require an ovi resource
        } else {
            // close
            ev_vi_cbit(ovi, 0); // Testscape routines require an ovi resource
        }
    } else if (ev_CBIT_TM::ValidHCOVICBIT(t_pin)) {
        int cbit = t_pin - HCOVICBIT1;
        int hcovi = cbit + HCOVI1; // convert from HCOviCbit to HCOvi
        if( Action ==  EVe_CBits::OPEN_MS) { 
            // open
            ev_vi_cbit(hcovi, 1); // Testscape routines require an ovi resource
        } else {
            // close
            ev_vi_cbit(hcovi, 0); // Testscape routines require an ovi resource
        }
    }
}


