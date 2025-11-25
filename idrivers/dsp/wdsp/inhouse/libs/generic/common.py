#!/usr/bin/python3
import struct


def floatToBits(val):
    floatStruct = struct.pack('>f', val)
    return struct.unpack('>l', floatStruct)[0]

def twos_complement(val, sign):
    if val < 0:
        val = ((1 << sign) + int(val))
    else:
        if (int(val) & (1 << (sign))) != 0:
            val = int(val) - (1 << sign)
    return val

def untwos_complement(value, sign):
    return (-1*(value & (1<<(sign)))) | (value & (0xffffffff>>(31-sign)))
