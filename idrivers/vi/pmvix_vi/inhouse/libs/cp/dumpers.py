import time as date
import numpy as np
from  .params import Params
from  ..generic.utils import mem32, clamp, dump, nohup, feng, ltoa, rdict, scale

################################################################################
#   
def clamp(items, min, max):
    return [item for item in items if item < max and item >= min]

################################################################################
#
def dumpSamples(x, y, params):
    
    defaults = Params();
    defaults.update('columns', 10);
    defaults.update('no', None);
    defaults.update(params)
    
    no = defaults['no']
    abc = defaults['abc']
    radix = defaults['radix']
    columns = defaults['columns']

        
    xQuantity, xUnit, xArray = x;
    yQuantity, yUnit, yArray = y;
    
    
    if no == None: no = np.array(range(len(xArray)))
    no = clamp(no,0,len(xArray))
    
    if isinstance (xArray, (np.ndarray, np.generic)): xArray = xArray[no]
    elif isinstance (xArray, list): xArray = np.array([xArray[index] for index in no])
    else:                            xArray = np.array([xArray * index for index in no])
            
       
    if isinstance (yArray, (np.ndarray, np.generic)): yArray = yArray[no]   
    elif isinstance (yArray, list): np.array(yArray=[yArray[index] for index in no])
    else:                           np.array(yArray=[yArray * index for index in no])
    
    
    xmin = min(abs(xArray))
    xmax = max(abs(xArray))
    
    ymin = min(abs(yArray))
    ymax = max(abs(yArray))
    
    rate = xArray[1] - xArray[0]
    
    
    if 'awav' == defaults['format']:
        print  '/* AWAV File */'
        print
        print  'version awav 0 2 0;'
        print  'date %s;' % date.strftime("%d %m %Y")
        print  'time %s;' % date.strftime("%H %M %S")
        print  'name = "%s";' % ""
        print  'type = rrect;'
        print  'size = %d;' % len(no)
        print  'sample_interval = %20.15e;' % rate
        print  'offset = %e;' % xmin
        print  'x_units = "%s ";' % xUnit
        print  'y_units = "%s ";' % yUnit
        print  'pattern;'
        print  '!Value'

        for n, y in zip(no, yArray):
            print ('{0:+%d.%de};' % (0, 12)).format(y), "\t!%d" % n
        print ('pattern_end;')
    
    else:    

        format = "%7s%*s %s"
        xLen = max(len(xQuantity), 14)
        xUnitLen = len(xUnit) + 2
        tUnitLen = len(yUnit) + 2
    
        separator = ' '
        if '--comma' in params['options']:
            format = "s,".join(format.split("s"))
            separator = ', '
    
        if 'engineering' == defaults['format'] or 'default' == defaults['format']: 
            print (format % ("No", xLen+xUnitLen, xQuantity, separator.join(feng(rate * col, format='{0:%df}' % (17-xUnitLen), unit=xUnit) for col in range(columns))))
            print (format % ("--", xLen+xUnitLen, "-"*(xLen), separator.join(" ----------------" for col in range(columns))))
        elif 'general' == defaults['format']: 
            print (format % ("No", xLen, xQuantity, separator.join((('{0:%d.%df}') % (14, 9)).format(rate * col) for col in range(columns))))
            print (format % ("--", xLen, "-"*(xLen - 2), separator.join(" "+"-"*13 for col in range(columns))))
        elif 'scientific' == defaults['format']:
            print (format % ("No", xLen, xQuantity, separator.join((('{0:%d.%de}') % (14, 5)).format(rate * col) for col in range(columns))))
            print (format % ("--", xLen, "-"*(xLen - 2), separator.join("-"*14 for col in range(columns))))
        elif 'hex' == defaults['format'] or 'hexadecimal' == defaults['format']:
            print (format % ("No", xLen, xQuantity, separator.join(('{0:+%dx}' % (13)).format(1 * col) for col in range(columns))))
            print (format % ("--", xLen, "-"*(xLen - 2), separator.join("-"*13 for col in range(columns))))    
        elif 'raw' == defaults['format'] or 'decimal' == defaults['format']:
            print (format % ("No", xLen, xQuantity, separator.join(('{0:+%dx}' % (13)).format(1 * col) for col in range(columns))))
            print (format % ("--", xLen, "-"*(xLen - 2), separator.join("-"*13 for col in range(columns))))    
    
        format = "%6s %s %s"
        separator = ' '
        if '--comma' in params['options']:
            format = "s,".join(format.split("s"))
            separator = ', '
    
        addr = 0
        data = yArray;
    
        while len(data):
            line = data[:columns]
            data = data[columns:]
            
            if 'engineering' == defaults['format'] or 'default' == defaults['format']:
                print (format % (no[addr], feng(xArray[addr], format='{0:%d.%df}' % (14, 4), unit=xUnit), separator.join(feng(y, format='{0:%d.%df}' % (14, 6), unit=yUnit) for y in line)))
            elif 'general' == defaults['format']:
                print (format % (no[addr], ('{0:%d.%df}' % (14, 9)).format(xArray[addr]), separator.join(('{0:%d.%dg}' % (14, 9)).format(y) for y in line)))
            elif 'scientific' == defaults['format']:
                print (format % (no[addr], ('{0:%d.%de}' % (14, 3)).format(xArray[addr]), separator.join(('{0:%d.%de}' % (14, 6)).format(y) for y in line)))
            elif 'hex' == defaults['format'] or 'hexadecimal' == defaults['format']:
                print (format % (no[addr], ('{0:%d.%de}' % (14, 3)).format(xArray[addr]), separator.join(('   0x%08x' % y) for y in line)))    
            elif 'raw' == defaults['format'] or 'decimal' == defaults['format']:
                print (format % (no[addr], ('{0:%d.%de}' % (14, 3)).format(xArray[addr]), separator.join(('   %10d' % y) for y in line)))    
            addr += columns
    
        print

