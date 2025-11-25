#!/usr/bin/python3
import pprint
import random
from itertools import combinations
import pprint

################################################################################
#
class rdict(dict):
    """recursive dictionary"""
    def __missing__(self, key):
        value = self[key] = type(self)()
        return value

    def dump(self):
        pprint.pprint(self)

def print_header():         
    print('Unison:SyntaxRevision7.000000;')

    print("""
    __PinType NullPinType {
        __Type = NullPin;
    }
    __PinType DigitalPinType {
        __Type = DigitalPin;
    }
    """)
    
def print_pingroups(pins):
    print("""
__PinGroup AllPins {
    __Group = __Expression { __String = "%s"; }
}
""" % '+'.join(['P'+'{0:02d}'.format(pin) for pin in  pins]))

    print("""
__PinGroup MeasPins {
    __Group = __Expression { __String = "%s"; }
}
""" % '+'.join(['P'+'{0:02d}'.format(pin) for pin in  pins]))
    
    print("""
__PinGroup RefPins {
    __Group = __Expression { __String = "%s"; }
}
""" % '+'.join(['P'+'{0:02d}'.format(len(pins)-pin-1) for pin in  pins]))  
        
#-------------------------------------------------------------------------------
def print_adapter_board(name="AdapterBoard", instruments = "GX1",  valid_pins=list(range(0,32,1)) , null_pins=list(range(32, 64,1)), nsites=6, slots=[{'slot':0, 'segments':[1, 2, 3]}], auto_config=True, odrer = "Site Per Slot"):

    tab = '%4s' % ''

    print('')
    print('__AdapterBoard ' + name + ' {')

    channels = []
    
    for slot  in slots:
        for segment in slot['segments']:
            for channel in range((segment - 1) * 96, (segment) * 96):
                channels.append('Slot' + str(slot['slot']) + '.DP_' + str(channel))
    
    site2rsrc = rdict()
 
    site = 0
    for slot  in slots:
        for segment in slot['segments']:
            site2rsrc[site] = []
            for channel in range((segment - 1) * 96, (segment) * 96):
                site2rsrc[site].append('Slot' + str(slot['slot']) + '.DP_' + str(channel))
            site += 1    
#      
#     x.dump()

    if odrer == "Shuffle Per Site":
        for site  in site2rsrc:
            random.shuffle(site2rsrc[site])
    
    sites = list(range(nsites))
    pins= set(valid_pins+null_pins)
    
#     site2rsrc.dump()
    
    for pin in pins:
        if pin in  null_pins:
            print(tab, '__Pin { __Name = P' + '{0:02d}'.format(pin) + '; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; ')
        else:
            print(tab, '__Pin { __Name = P' + '{0:02d}'.format(pin) + '; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = DigitalPinType; ')
            print(tab * 2, '__Connection[0] { __Instrument { "' + instruments + '" }; ', end=' ')
            for site in sites:
#                print  '%-34s' % ('__SlotChannel[' + str(site + 1) + '] = ' + {True:'@', False:''} [auto_config] + channels[site * len(valid_pins) + pin] + ';'),
                print('%-34s' % ('__SlotChannel[' + str(site + 1) + '] = ' + {True:'@', False:''} [auto_config] + site2rsrc[site][pin] + ';'), end=' ')
#                print  '%-34s' % ('__SlotChannel[' + str(site + 1) + '] = ' + {True:'@', False:''} [auto_config] + random.choice(site2rsrc[site]) + ';'),
            print('%2s' % '}')
        print(tab, '}')

    print(tab, "__MaxSite = %d;" % nsites)
    print(tab, "__SyncToConfig = __True;")
    print('}')
    
 

################################################################################
# main
################################################################################
def main():
    instruments = "DPIN96"
    numSlots = 16
    maxSites = numSlots
    slots = []
    maxPins = 96
    minPins = 8
    for slot in range (numSlots):
        slots.append({'slot':slot, 'segments':[1]})
    print_header()    
    print_adapter_board(name="Ordered%s" % maxPins, instruments=instruments, valid_pins=list(range(maxPins)) , null_pins=[], nsites=maxSites, slots=slots, auto_config=True, odrer="Site Per Slot")
#    print_adapter_board(name="Ordered%s" % minPins, instruments=instruments, valid_pins=range(maxPins) , null_pins=range(minPins, maxPins), nsites=maxSites, slots=slots, auto_config=True, odrer="Site Per Slot")
    print_adapter_board(name="Shuffled%s" % maxPins, instruments=instruments, valid_pins=list(range(maxPins)) , null_pins=[], nsites=maxSites, slots=slots, auto_config=True, odrer="Shuffle Per Site")
#    print_adapter_board(name="Shuffled%s" % minPins, instruments=instruments, valid_pins=range(maxPins) , null_pins=range(minPins, maxPins), nsites=maxSites, slots=slots, auto_config=True, odrer="Shuffle Per Site")
    print_pingroups(list(range(maxPins)))



# def mkPattern():
#     z = 12
#     for i in range(4, 2**z+4):
#         x = ""
#         j = i
#         for k in range(z):
#             x=x+["0","1"][(j>>k) & 1]
#         print '  *'+ x*(96/z) + '*; // %d' % i      
#  
#     pass


if __name__ == '__main__':
    main()
    
    
