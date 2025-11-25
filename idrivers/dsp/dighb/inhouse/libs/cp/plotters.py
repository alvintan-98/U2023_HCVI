import pprint
import warnings
import numpy as np
import matplotlib.pyplot as plt
from  .params import Params
from  ..generic.utils import  rdict

################################################################################
#
def scaleAndLabel(x, quantity, unit):

    factor = 0.9
    result = (1,'')
    
    if (abs(x) >= 1e+6 * factor):     scale, prefix = '1e+6', 'M' 
    elif (abs(x) >= 1e+3 * factor):   scale, prefix = '1e+3', 'K'
    elif (abs(x) >= 1e+0 * factor):   scale, prefix = '1e+0', '' 
    elif (abs(x) >= 1e-3 * factor):   scale, prefix = '1e-3', 'm'
    elif (abs(x) >= 1e-6 * factor):   scale, prefix = '1e-6', 'u'
    elif (abs(x) >= 1e-9 * factor):   scale, prefix = '1e-9', 'n'
    elif (abs(x) >= 1e-12 * factor):  scale, prefix = '1e-12', 'p'
    else                          :   scale, prefix = '1e-0',  '' 
    
    if unit: return 1./float(scale), quantity + ' (%s%s)' % (prefix, unit)
    elif float(scale) != 1: return 1./float(scale), quantity + ' ( p.d.u * %s )' % scale
    else: return 1./float(scale), quantity + ' (p.d.u)'
 
################################################################################
#   
def clamp(items, min, max):
    return [item for item in items if item < max and item >= min]

################################################################################
#
def plotSamples(x, y, params, options = rdict()):
    
    defaults = Params();
    defaults.update('no', None);
    defaults.update(params)
    no = defaults['no']

    xQuantity, xUnit, xArray = x;
    yQuantity, yUnit, yArray = y;
    
    if no == None: no = np.array(range(len(xArray)))
    no = clamp(no,0,len(xArray))
     
    if isinstance (xArray, (np.ndarray, np.generic)):   xArray = xArray[no]
    elif isinstance (xArray, list):  xArray = np.array([xArray[index] for index in no])
    else:                            xArray = np.array([xArray * index for index in no])
             
        
    if isinstance (yArray, (np.ndarray, np.generic)): yArray = yArray[no]   
    elif isinstance (yArray, list): np.array(yArray=[yArray[index] for index in no])
    else:                           np.array(yArray=[yArray * index for index in no])
    
    xmin = min(abs(xArray))
    xmax = max(abs(xArray))
    
    ymin = min(abs(yArray))
    ymax = max(abs(yArray))
        
        
    xScale, xLabel = scaleAndLabel(xmax,xQuantity, xUnit)
    xArray = xArray * xScale
    
    yScale, yLabel  = scaleAndLabel(ymax,yQuantity, yUnit)
    yArray = yArray * yScale
    
    iteractive = 1
    warnings.filterwarnings("ignore", category=DeprecationWarning)

    if iteractive: plt.ion()

    fig = plt.figure()
    fig.suptitle(options['plot']['title'], fontsize=12, fontweight='bold')

    sub1 = fig.add_subplot(111)
    fig.subplots_adjust(top=0.90, bottom=0.10)
    sub1.set_title(options['plot']['decription'], fontsize=10)

    sub1.set_xlabel(xLabel)
    sub1.set_ylabel(yLabel)

    sub1.get_xaxis().set_major_formatter(plt.FormatStrFormatter('%g'))
    
    if options['plot']['type'] == 'plot':       sub1.plot(xArray, yArray, 'k', linewidth=1.5)
    elif options['plot']['type'] == 'step':     sub1.step(xArray, yArray, 'k', linewidth=1.5)
    elif options['plot']['type'] == 'vlines':   sub1.vlines(xArray, 0, yArray, 'k', linewidth=1.5)
        
    sub1.grid()        

    if iteractive: raw_input("Press [enter] to continue.")
    else: plt.show()
