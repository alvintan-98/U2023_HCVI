#!/usr/bin/python3
import os, sys, re
import random
import operator
import datetime
import collections
import pprint
import math
import numpy as np  
from   .decorators import memoized, delegate

################################################################################
# miscellaneous helper functions

################################################################################
#
def nohup(cmd):
    """nohup wrapper"""
    cmd = "nohup %s >/dev/null 2>&1 &" % cmd
#    print cmd
    pipe = os.popen(cmd)
    output = pipe.readlines()
    pipe.close()

    for line in output:
        print(line.rstrip())

################################################################################
#
def int32_t(x):
  '''converts int 64 to int 32'''
  if x > 0xFFFFFFFF:
    raise OverflowError
  if x > 0x7FFFFFFF:
    x = int(0x100000000 - x)
    if x < 2147483648:
      return -x
    else:
      return -2147483648
  return x

################################################################################
#
def FLOORM(a, m):
    return int(a / m) * m

def CEILM(a, m):
    return (((a) - 1) + (m) - ((a) - 1) % (m))

def CEIL2N(a, m):
    return (((a) + (m) - 1) & (-(m)))

################################################################################
#
def flatten(l):
    '''converts (sort of) tuples to list '''
    return [item for sublist in l  for item in sublist]

################################################################################
#
def swa2(data):
    '''swap odd-even elements in array'''
    return flatten(list(zip(data[1::2], data[::2])))
#-------------------------------------------------------------------------------
def swa3(data):
    '''swap 0 with 2 elements in array'''
    return flatten(list(zip(data[2::3], data[1::3], data[::3])))

#-------------------------------------------------------------------------------
def swa4(data):
    '''swap 0 with 3, 1 wit 2 elements in array'''
    return flatten(list(zip(data[3::4], data[2::4], data[1::4], data[::4])))

################################################################################
#
def bitset(data = [], bits = list(range(32))):
    """32 bit dump using given radix, alphabet, number of columns and screen width """
    mask = 0
    for bit in bits:
        mask |= 1 << bit;

    for i in range(len(data)):
        data[i] |= mask;

#-------------------------------------------------------------------------------
def bitclear(data = [], bits = list(range(32))):
    """32 bit dump using given radix, alphabet, number of columns and screen width """
    mask = 0
    for bit in bits:
        mask |= 1 << bit;

    mask = ~mask
    for i in range(len(data)):
        data[i] &= mask;

#-------------------------------------------------------------------------------
#
def bitReverse(x):
    "Reverses bit in 32 bit word "
    x = ((x & 0x55555555) << 1) | ((x & 0xAAAAAAAA) >> 1)
    x = ((x & 0x33333333) << 2) | ((x & 0xCCCCCCCC) >> 2)
    x = ((x & 0x0F0F0F0F) << 4) | ((x & 0xF0F0F0F0) >> 4)
    x = ((x & 0x00FF00FF) << 8) | ((x & 0xFF00FF00) >> 8)
    x = ((x & 0x0000FFFF) << 16) | ((x & 0xFFFF0000) >> 16)
    return x

#-------------------------------------------------------------------------------
#
def euclid(a, b):
    """Calculate the Greatest Common Divisor of a and b."""
    while b>1e-2:
        a, b = b, a%b
    return a

def gcd(numbers):
    """Calculate the Greatest Common Divisor of list of integers."""
    if (len(numbers) == 1):
        return numbers[0]
    else:
        return euclid(numbers[0], gcd(numbers[1:]))


################################################################################
#
clamp = lambda n, minn, maxn: max(min(maxn, n), minn)
################################################################################
#
def ltoa(x = 0, radix = 16, abc = '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ'):
    """converts32 integer to a string with leading zeros using given  radix and alphabet"""
    radix = clamp(radix, 2, 35)
    num_digits = [32, 32, 32, 20, 16, 14, 12, 11, 11, 10, 10, 9, 9, 9, 8, 8, 8, 8, 8, 8, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 6, 6, 6, 6, 6, 6][radix]
    s = ""
    for _ in range(num_digits):
        s = s + abc[x % radix]
        x /= radix;
    return s[-1::-1]

def ltoa64(x = 0, radix = 16, abc = '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ'):
    """converts32 integer to a string with leading zeros using given  radix and alphabet"""
    radix = clamp(radix, 2, 35)
    num_digits = [64, 64, 64, 40, 32, 28, 24, 22, 22, 20, 20, 18, 18, 18, 16, 16, 16, 16, 16, 16, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 12, 12, 12, 12, 12, 12][radix]
    s = ""
    for _ in range(num_digits):
        s = s + abc[x % radix]
        x /= radix;
    return s[-1::-1]

#-------------------------------------------------------------------------------
def dump(data = [], addr = 0, radix = 16, abc = '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ', columns = None, width = 80):
    """32 bit dump using given radix, alphabet, number of columns and screen width """
    data = list(data)
    if columns == None:
        columns = max(1, width / [32, 32, 32, 20, 16, 14, 12, 11, 11, 10, 10, 9, 9, 9, 8, 8, 8, 8, 8, 8, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 6, 6, 6, 6, 6, 6][radix])

    while data:
        line = data[:columns]
        data = data[columns:]
        print(("%s: %s" % (ltoa(addr, 16), " ".join(ltoa(c, radix = radix, abc = abc) for c in line))))
        #print ("%6s: %s" % (addr, " ".join(ltoa(c, radix = radix, abc = abc) for c in line)))
        addr += columns

#-------------------------------------------------------------------------------
def dump64(data = [], addr = 0, radix = 16, abc = '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ', columns = None, width = 80):
    """64 bit dump using given radix, alphabet, number of columns and screen width """
    data = list(data)
    
    if columns == None:
        columns = max(1, width / [32, 32, 32, 20, 16, 14, 12, 11, 11, 10, 10, 9, 9, 9, 8, 8, 8, 8, 8, 8, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 6, 6, 6, 6, 6, 6][radix])
         
    while data:
        line = data[:columns]
        data = data[columns:]
        print(("%6s: %s" % (addr, " ".join(ltoa64(c, radix = radix, abc = abc) for c in line))))
        addr += columns


#-------------------------------------------------------------------------------
def diff(data1, data2, addr = 0, mask = 0xFFFFFFFF, radix = 2, abc = '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ', opts = ["title"]):
    """Prints diff between 2 arrays using given radix and alphabet"""

    if 'title' in opts:
        print("               array 1 (expected)                   array 2 (actual)                diff  (xor)             ")
        print("          -------------------------------- -------------------------------- --------------------------------")

    for i in range(min(len(data1), len(data2))):

        val1 = data1[i] & mask;
        val2 = data2[i] & mask;

        if (val1 != val2):
            print(("%s: %s %s %s" % (ltoa(i + addr, 16), ltoa(val1, radix = radix, abc = abc), ltoa(val2, radix = radix, abc = abc), ltoa(val1 ^ val2, radix = radix, abc = '.FFFFFFFFFFFFFFF' if radix == 2 else abc))))

    if 'all' in opts:
        if len(data1) > len(data2):
            print ('Array 1 is longer than Array2')
            for i in range(len(data2), len(data1)):
                val1 = data1[i] & mask;
                print(("%s: %s %s %s" % (ltoa(i + addr, 16), ltoa(val1, radix = radix, abc = abc), ltoa(0, radix = radix, abc = '....................................'), ltoa(0, radix = radix, abc = '                                    '))))

        if len(data2) > len(data1):
            print ('Array 2 is longer than Array1')
            for i in range(len(data1), len(data2)):
                val2 = data2[i] & mask;
                print(("%s: %s %s %s" % (ltoa(i + addr, 16), ltoa(0, radix = radix, abc = '....................................'), ltoa(val2, radix = radix, abc = abc), ltoa(0, radix = radix, abc = '                                    '))))


################################################################################
# generic 32 bit memory class
class mem32(object):
    def __init__(self, size = 16):
        self.data = [0] * size

    def init(self):
        pass

    def size(self):
        return len(self.data)

    def peek(self, addr = 0):
        return self.read(addr = addr, num = 1)[0]

    def poke(self, addr = 0, data = 0):
        self.write(addr = addr, data = [data])

    def read(self, addr = 0, num = 256):
        return self.data[addr:addr + num]

    def write(self, addr = 0, data = []):
        self.data[addr:addr + len(data)] = data;

    def set(self, addr = 0, data = 0xFFFFFFFF, num = 0):
        if num == 0:
            num = self.size();
        else:    
            num = min(self.size(), num);    
        self.write(addr = addr, data = [data] * num)

    def clear(self, addr = 0, num = 0):
        if num == 0:
            num = min(self.size(),4096);
        else:    
            num = min(self.size(), num);    
        self.write(addr = addr, data = [0] * num)

    def test(self, addr = 0, num = 0, mask = 0xFFFFFFFF, seed = 0, loops = 4, num_writes = 34):
        """Memory Read/Write Test"""
        if num == 0:
            num = min(self.size(), 128);
        else:    
            num = min(self.size(), num);
            

#        print ("="*82)
        print ("Memory Read/Write Test")
        print()

        data_ref = [0] * num;
        self.write(addr = addr, data = data_ref)

        random.seed(seed)

        for loop in range(loops):
            print("Loop %3d " % (loop + 1), end=' ')

            for i in range(num_writes):
                offset = int32_t(random.randint(0, num - 1))
                num_words = int32_t(random.randint(1, num - offset))

                # print "    Write %4d words starting from address %d" % (num_words, offset)
                print('.', end=' ')
                sys.stdout.flush()
                data_out = [int32_t(random.randint(0, 0xFFFFFFFF)) & mask for r in range(num_words)]
                data_ref[offset:offset + num_words] = data_out

                self.write(addr = addr + offset, data = data_out)

            data_in = [0] * num;
            data_in = self.read(addr = addr, num = num)

            result = 'pass'
            for i in range(min(len(data_ref), len(data_in))):
                val1 = data_ref[i] & mask;
                val2 = data_in[i] & mask;
                if val1 != val2:
                    result = 'fail'
                    break

            print("%s" % result)

            if result == 'fail':
                diff(data_ref, data_in, addr = 0, mask = mask, radix = 2, abc = '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ')

        print()

    def dump(self, addr = 0, num = 256, radix = 16, abc = '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ', columns = None):
        if columns == None: columns = [2, 2, 2, 2, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 8 ][radix]
        while num:
            block_size = min(4096, num)
            data = self.read(addr = addr, num = block_size)
            dump(data, addr = addr, radix = radix, columns = columns, abc = abc)
            num = num - block_size
            addr = addr + block_size

    def diff(self, addr1 = 0, addr2 = 0, num = 32, mask = 0xFFFFFFFF, radix = 2, abc = '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ'):
        diff(self.read(addr = addr1, num = num), self.mem.read(addr = addr2, num = num), mask = mask, radix = radix, abc = abc)


################################################################################
# generic 64 bit memory class
class mem64(mem32):
    def __init__(self, size = 16):
        super(mem64, self).__init__(size = size)
    
    def dump(self, addr = 0, num = 256, radix = 16, abc = '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ', columns = None):
        if columns == None: columns = [2, 2, 2, 2, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 8 ][radix]
        while num:
            block_size = min(4096, num)
            data = self.read(addr = addr, num = block_size)
            dump64(data, addr = addr, radix = radix, columns = columns, abc = abc)
            num = num - block_size
            addr = addr + block_size
                
################################################################################
#
class rdict(dict):
    """recursive dictionary"""
    def __missing__(self, key):
        value = self[key] = type(self)()
        return value

    def dump(self):
        pprint.pprint(self)

################################################################################
#
#def feng(x, format = '{0:15.3f}', unit = '' , micro = '\xb5'):
def feng(x, format = '{0:15.3f}', unit = '' , micro = 'u'):    
    factor = 0.9

    if math.isnan(x) or math.isinf(x):  return "%s" % x
    elif math.isnan(x):                 return "N/A"
    if unit == None:                    return "%s" % (format.format(x))

    if (abs(x) >= 1e6 * factor):
        x = x / 1e6
        unit = ' M' + unit
    elif (abs(x) >= 1e3 * factor):
        x = x / 1e3
        unit = ' k' + unit
    elif (abs(x) >= 1e0 * factor):
        unit = '  ' + unit
    elif (abs(x) >= 1e-3 * factor):
        x = x / 1e-3
        unit = ' m' + unit
    elif (abs(x) >= 1e-6 * factor):
        x = x / 1e-6
        unit = ' ' + micro + unit
    elif (abs(x) >= 1e-9 * factor):
        x = x / 1e-9
        unit = ' n' + unit
    elif (abs(x) >= 1e-12 * factor):
        x = x / 1e-12
        unit = ' p' + unit
    else :
        unit = '  ' + unit

    return "%s%s" % (format.format(x), unit)


################################################################################
#
def scale(x, a0=0, a1=1, q= 32, signed=True):
    if  isinstance(x, float):
        floatVal = round(float(a0) + float(x) * float(a1))
        intVal = int(floatVal)
        if signed: 
            if intVal > 2 ** (q - 1) - 1:        dacVal = 2 ** (q - 1) - 1
            elif intVal < ~(2 ** (q - 1)) + 1:   dacVal = ~(2 ** (q - 1)) + 1
            else:  dacVal = intVal
        else:
            if intVal > 2 ** (q) - 1:        dacVal = 2 ** (q) - 1
            elif intVal < 0:   dacVal = 0
            else:  dacVal = intVal              
        return dacVal
    
    elif isinstance(x, int):
        if x & (1 << (q - 1)): x = ~(~x & ((1 << (q - 1)) - 1))
        floatVal = float(a0) + float(x) * float(a1)
        return floatVal
    else:
        print("scale instance error")
        return None;
