#!/usr/bin/python3
import os, sys, re, time

from ..generic.registry import registry, Registry
from .tbus import *
from .peek import peek
from .poke import poke
from .regfile import *

class HCVICALDUMP:

    @staticmethod
    def caldump(params):
        '''
        Display calibration coefficients for HCVI channels.
        
        Usage: 
            hcvi caldump [--pins=pin] [--slots=slot] [--segs=seg]

        Output:
            Shows hex value and floating point value (multiplied by LSB) for each coefficient

        Examples:
            hcvi caldump --pins=v1a           # Show cal coefficients for v1a
            hcvi caldump --pins=v1a,v2a       # Show cal coefficients for v1a and v2a
            hcvi caldump --slots=1            # Show cal coefficients for all channels in slot 1
            hcvi caldump --segs=2             # Show cal coefficients for all channels in segment 2
        '''
        completedPin = []
        completedSlot = []
        
        # Range definitions with their LSB values and coefficient indices
        # Format: (range_name, start_coeff_idx, lsb_value)
        voltage_ranges = [
            ("100mV",   0,  3.8147e-6),      # COEFF_CAL_CALDAT_LSB_arr[0] - M100MV
            ("1V",      4,  38.1470e-6),     # COEFF_CAL_CALDAT_LSB_arr[1] - M1V
            ("2.5V",    8,  96.9428e-6),     # COEFF_CAL_CALDAT_LSB_arr[2] - M2P5V
            ("5V",      12, 195.6255e-6),    # COEFF_CAL_CALDAT_LSB_arr[3] - M5V
            ("10V",     16, 381.4697e-6),    # COEFF_CAL_CALDAT_LSB_arr[4] - M10V
            ("25V",     20, 969.4275e-6),    # COEFF_CAL_CALDAT_LSB_arr[5] - M25V
            ("60V",     24, 2.2980e-3),      # COEFF_CAL_CALDAT_LSB_arr[6] - M60V
        ]
        
        current_ranges = [
            ("5uA",     96,  188.9422e-12),  # COEFF_CAL_CALDAT_LSB_arr[7] - M5UA
            ("50uA",    100, 1.8894e-9),     # COEFF_CAL_CALDAT_LSB_arr[8] - M50UA
            ("500uA",   104, 18.8961e-9),    # COEFF_CAL_CALDAT_LSB_arr[9] - M500UA
            ("5mA",     108, 189.1293e-9),   # COEFF_CAL_CALDAT_LSB_arr[10] - M5MA
            ("50mA",    112, 1.9083e-6),     # COEFF_CAL_CALDAT_LSB_arr[11] - M50MA
            ("500mA",   116, 19.0831e-6),    # COEFF_CAL_CALDAT_LSB_arr[12] - M500MA
            ("5A",      120, 190.8314e-6),   # COEFF_CAL_CALDAT_LSB_arr[13] - M5A
            ("30A",     124, 1.1427e-3),     # COEFF_CAL_CALDAT_LSB_arr[14] - M30A
        ]
        
        # Number of coefficients per range
        NUM_COEFFS = 4  # C0, C1, C2, C3
        # C1 normalization factor (matches C++ code line 62)
        C1_LSB = 1.0 / (2**15)  # = 1/32768. 0x8000 (32768) represents gain of 1.0 for 16-bit ADC

        for slot, seg, chan, pin in params.pins.pinContext:
            if slot not in completedSlot:
                for islot, iseg, ichan, ipin in params.pins.pinContext:
                    if slot == islot:
                        pinString = "slot" + str(slot) + "_" + ipin.name
                        if pinString not in completedPin:
                            reg = getRegister()
                            reg.setResource(getResource(ipin))
                            
                            print(f"\nCh {ichan} (Slot {slot}, Seg {iseg}, {ipin.name})")
                            print(f"Range    | C0           C1           C2           C3")
                            print("-" * 62)
                            
                            # Read voltage range coefficients
                            for range_name, start_idx, lsb in voltage_ranges:
                                coeff_values = []
                                
                                # Set pointer to start of this range's coefficients
                                reg.write(HCVIVIC.COEFF_CAL_P, start_idx)
                                
                                for coeff_offset in range(NUM_COEFFS):
                                    try:
                                        coeff_raw = reg.read(HCVIVIC.COEFF_CAL)
                                        coeff_raw = coeff_raw & HCVIVIC.COEFF_CAL_CALDAT
                                        
                                        # C1 is UNSIGNED with gain of 1 at 0x8000 for 16-bit ADC
                                        # C0, C2, C3 are signed 2's complement
                                        if coeff_offset == 1:
                                            coeff_signed = coeff_raw 
                                            coeff_float = coeff_raw * C1_LSB #C1_LSB (1/2^15) represents gain of 1.0 for 16-bit ADC
                                        else:
                                            # C0, C2, C3: Signed 2's complement (matches C++ lines 181-186)
                                            # Convert from unsigned 16-bit to signed
                                            if coeff_raw & 0x8000:
                                                coeff_signed = coeff_raw - 0x10000
                                            else:
                                                coeff_signed = coeff_raw
                                            
                                            # Apply LSB based on coefficient index
                                            if coeff_offset == 0: 
                                                # C0_LSB = lsb
                                                coeff_float = coeff_signed * lsb
                                            elif coeff_offset == 2:
                                                # C2_LSB = (1/2^30) * lsb
                                                c2_lsb = (C1_LSB ** 2) * lsb
                                                coeff_float = coeff_signed * c2_lsb
                                            elif coeff_offset == 3:
                                                # C3_LSB = (1/2^45) * lsb^2
                                                c3_lsb = (C1_LSB ** 3) * (lsb ** 2)
                                                coeff_float = coeff_signed * c3_lsb
                                        
                                        coeff_values.append((coeff_raw, coeff_float))
                                    except Exception as e:
                                        coeff_values.append((0, 0.0))
                                        # Reset pointer if error occurs
                                        reg.write(HCVIVIC.COEFF_CAL_P, start_idx + coeff_offset + 1)
                                
                                # Format and print the row
                                range_str = f"{range_name:<8}"
                                coeff_strs = [f"0x{val[0]:04X}({val[1]:.1f})" for val in coeff_values]
                                print(f"{range_str} | {coeff_strs[0]:<11} {coeff_strs[1]:<11} {coeff_strs[2]:<11} {coeff_strs[3]:<11}")
                            
                            # Read current range coefficients
                            for range_name, start_idx, lsb in current_ranges:
                                coeff_values = []
                                
                                # Set pointer to start of this range's coefficients
                                reg.write(HCVIVIC.COEFF_CAL_P, start_idx)
                                
                                for coeff_offset in range(NUM_COEFFS):
                                    try:
                                        coeff_raw = reg.read(HCVIVIC.COEFF_CAL)
                                        coeff_raw = coeff_raw & HCVIVIC.COEFF_CAL_CALDAT

                                        # C1 is UNSIGNED with gain of 1 at 0x8000
                                        # C0, C2, C3 are signed 2's complement
                                        if coeff_offset == 1:
                                            # C1: Unsigned gain coefficient
                                            coeff_signed = coeff_raw
                                            coeff_float = coeff_raw * C1_LSB #C1_LSB (1/2^15) represents gain of 1.0 for 16-bit ADC
                                        else:
                                            # C0, C2, C3: Signed 2's complement
                                            if coeff_raw & 0x8000:
                                                coeff_signed = coeff_raw - 0x10000
                                            else:
                                                coeff_signed = coeff_raw
                                            
                                            if coeff_offset == 0:
                                                # C0_LSB = lsb
                                                coeff_float = coeff_signed * lsb
                                            elif coeff_offset == 2:
                                                # C2_LSB = (1/2^30) * lsb
                                                c2_lsb = (C1_LSB ** 2) * lsb
                                                coeff_float = coeff_signed * c2_lsb
                                            elif coeff_offset == 3:
                                                # C3_LSB = (1/2^45) * lsb^2
                                                c3_lsb = (C1_LSB ** 3) * (lsb ** 2)
                                                coeff_float = coeff_signed * c3_lsb

                                        coeff_values.append((coeff_raw, coeff_float))
                                    except Exception as e:
                                        coeff_values.append((0, 0.0))
                                        # Reset pointer if error occurs
                                        reg.write(HCVIVIC.COEFF_CAL_P, start_idx + coeff_offset + 1)
                                
                                # Format and print the row
                                range_str = f"{range_name:<8}"
                                coeff_strs = [f"0x{val[0]:04X}({val[1]:.1f})" for val in coeff_values]
                                print(f"{range_str} | {coeff_strs[0]:<11} {coeff_strs[1]:<11} {coeff_strs[2]:<11} {coeff_strs[3]:<11}")
                            
                            print()  # Blank line after each channel
                            completedPin.append(pinString)
                
                completedSlot.append(slot)
        
        return True

    @staticmethod
    def help(params=None):
        print(HCVICALDUMP.caldump.__doc__)
        return True

    @staticmethod
    def dispatch(params):
        params['args'].remove("caldump")
        
        # If no specific command, default to caldump display
        if len(params['args']) == 0:
            return HCVICALDUMP.caldump(params)
        
        printHelp = True
        for funcName in params['args']:
            if funcName[0] == '_' or funcName[0] == '-':
                continue
            
            if 'help' in params['args'] and 'help' != funcName:
                if funcName in HCVICALDUMP.__dict__:
                    print("%s" % (HCVICALDUMP.__dict__[funcName].__func__.__doc__))
                    return False
            
            try:
                intval = int(funcName, 0)
                continue
            except:
                pass
            
            if funcName in HCVICALDUMP.__dict__:
                result = HCVICALDUMP.__dict__[funcName].__func__(params)
                if result is False:
                    printHelp = True
                    print("%s" % (HCVICALDUMP.__dict__[funcName].__func__.__doc__))
                    break
                else:
                    printHelp = False
                if funcName in {"help"}:
                    return
            else:
                print("skipping unknown caldump command: %s" % (funcName))
        
        if printHelp is True:
            HCVICALDUMP.help(params)


# Register the command
registry['commands']['caldump'] = HCVICALDUMP.dispatch, "Display calibration coefficients"
registry['help']['commands']['caldump'] = HCVICALDUMP.caldump.__doc__