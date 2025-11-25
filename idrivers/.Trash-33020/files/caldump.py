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
            ("100mV",   0,  3.8147e-6),      # c0-c3
            ("1V",      4,  96.9428e-6),     # c4-c7
            ("2.5V",    8,  195.6255e-6),    # c8-c10 (M5V LSB, but labeled as 2.5V range)
            ("5V",      11, 96.9428e-6),     # c11-c14 (uses M25V LSB)
            ("10V",     15, 381.4697e-6),    # c15-c18 (M10V LSB) - note: could also be c20-c23
            ("25V",     19, 96.9428e-6),     # c19-c22 (M25V LSB)
            ("60V",     32, 2.2980e-3),      # c32-c35
        ]
        
        current_ranges = [
            ("5uA",     96,  188.9422e-12),  # c96-c99
            ("50uA",    100, 1.8794e-9),     # c100-c103
            ("500uA",   120, 18.8961e-9),    # c120-c123
            ("5mA",     128, 189.1293e-9),   # c128-c131
            ("50mA",    132, 1.9083e-6),     # c132-c135
            ("500mA",   136, 19.0831e-6),    # c136-c139
            ("5A",      140, 190.8314e-6),   # c140-c143
            ("30A",     144, 1.1427e-3),     # c144-c147
        ]
        
        # Number of coefficients per range
        NUM_COEFFS = 4  # C0, C1, C2, C3

        for slot, seg, chan, pin in params.pins.pinContext:
            if slot not in completedSlot:
                for islot, iseg, ichan, ipin in params.pins.pinContext:
                    if slot == islot:
                        pinString = "slot" + str(slot) + "_" + ipin.name
                        if pinString not in completedPin:
                            reg = getRegister()
                            reg.setResource(getResource(ipin))
                            
                            print(f"\nCh {ichan} (Slot {slot}, Seg {iseg}, {ipin.name})")
                            print(f"Range    | C0          C1          C2          C3")
                            print("-" * 58)
                            
                            # Read voltage range coefficients
                            for range_name, start_idx, lsb in voltage_ranges:
                                coeff_values = []
                                
                                # Set pointer to start of this range's coefficients
                                # Must set pointer before each range to ensure correct starting position
                                reg.write(HCVIVIC.COEFF_CAL_P, start_idx)
                                
                                for coeff_offset in range(NUM_COEFFS):
                                    try:
                                        # Read coefficient - pointer auto-increments after read
                                        coeff_raw = reg.read(HCVIVIC.COEFF_CAL)
                                        
                                        # Mask to 16-bit value (lower 16 bits of COEFF_CAL)
                                        coeff_raw = coeff_raw & 0xFFFF
                                        
                                        # Convert to signed 16-bit value (2's complement)
                                        if coeff_raw & 0x8000:
                                            coeff_signed = coeff_raw - 0x10000
                                        else:
                                            coeff_signed = coeff_raw
                                        
                                        # Calculate floating point value using range-specific LSB
                                        coeff_float = coeff_signed * lsb
                                        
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
                                        # Read coefficient - pointer auto-increments after read
                                        coeff_raw = reg.read(HCVIVIC.COEFF_CAL)
                                        
                                        # Mask to 16-bit value (lower 16 bits of COEFF_CAL)
                                        coeff_raw = coeff_raw & 0xFFFF
                                        
                                        # Convert to signed 16-bit value (2's complement)
                                        if coeff_raw & 0x8000:
                                            coeff_signed = coeff_raw - 0x10000
                                        else:
                                            coeff_signed = coeff_raw
                                        
                                        # Calculate floating point value using range-specific LSB
                                        coeff_float = coeff_signed * lsb
                                        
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