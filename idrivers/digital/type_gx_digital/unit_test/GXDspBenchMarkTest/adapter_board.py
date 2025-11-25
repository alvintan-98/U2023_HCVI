#!/usr/bin/python3
import random

#-------------------------------------------------------------------------------
def print_adapter_board(name="AdapterBoard", instruments = "GX1",  valid_pins=list(range(0,32,1)) , null_pins=list(range(32, 64,1)), nsites=6, slots=[{'slot':0, 'segments':[1, 2, 3]}], auto_config=True):

    tab = '%4s' % ''
#    print 'Unison:U1.0c:S5.3;'
    print('')
    print('__AdapterBoard ' + name + ' {')

    channels = []
    
    for slot  in slots:
        for segment in slot['segments']:
            for channel in range((segment - 1) * 64, (segment) * 64):
                channels.append('Slot' + str(slot['slot']) + '.DP_' + str(channel))
    
    sites = list(range(nsites))
    pins= valid_pins+null_pins
    for pin in pins:
        if pin in  null_pins:
            print(tab, '__Pin { __Name = P' + '{0:03d}'.format(pin) + '; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = null_pt; ')
        else:
            print(tab, '__Pin { __Name = P' + '{0:03d}'.format(pin) + '; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; ')
            print(tab * 2, '__Connection[0] { __Instrument { "' + instruments + '" }; ', end=' ')
            for site in sites:
                print('%-34s' % ('__SlotChannel[' + str(site + 1) + '] = ' + {True:'@', False:''} [auto_config] + channels[site * len(valid_pins) + pin] + ';'), end=' ')
            print('%2s' % '}')
        print(tab, '}')

    print(tab, "__MaxSite = %d;" % nsites)
    print(tab, "__SyncToConfig = __True;")
    print('}')


################################################################################
# main
################################################################################

if __name__ == '__main__':
    instruments="GX1"
    print_adapter_board(name="AutoNull", instruments=instruments, valid_pins=[] , null_pins=list(range(64)), nsites=1, slots=[{'slot':0, 'segments':[1, 2, 3]}, {'slot':1, 'segments':[1, 2, 3]}], auto_config=True)
    print_adapter_board(name="Auto1x192", instruments=instruments, valid_pins=list(range(1)) , null_pins=list(range(1, 64)), nsites=192 / 1, slots=[{'slot':0, 'segments':[1, 2, 3]}, {'slot':1, 'segments':[1, 2, 3]}], auto_config=True)
    print_adapter_board(name="Auto2x96", instruments=instruments, valid_pins=list(range(2)) , null_pins=list(range(2, 64)), nsites=96, slots=[{'slot':0, 'segments':[1, 2, 3]}, {'slot':1, 'segments':[1, 2, 3]}], auto_config=True)
    print_adapter_board(name="Auto4x48", instruments=instruments, valid_pins=list(range(4)) , null_pins=list(range(5, 64)), nsites=48, slots=[{'slot':0, 'segments':[1, 2, 3]}, {'slot':1, 'segments':[1, 2, 3]}], auto_config=True)
    print_adapter_board(name="Auto8x24", instruments=instruments, valid_pins=list(range(8)) , null_pins=list(range(8, 64)), nsites=24, slots=[{'slot':0, 'segments':[1, 2, 3]}, {'slot':1, 'segments':[1, 2, 3]}], auto_config=True)
    print_adapter_board(name="Auto16x12", instruments=instruments, valid_pins=list(range(16)) , null_pins=list(range(16, 64)), nsites=12, slots=[{'slot':0, 'segments':[1, 2, 3]}, {'slot':1, 'segments':[1, 2, 3]}], auto_config=True)
    print_adapter_board(name="Auto32x6", instruments=instruments, valid_pins=list(range(32)) , null_pins=list(range(32, 64)), nsites=6, slots=[{'slot':0, 'segments':[1, 2, 3]}, {'slot':1, 'segments':[1, 2, 3]}], auto_config=True)
    print_adapter_board(name="Auto32x1", instruments=instruments, valid_pins=list(range(32)) , null_pins=list(range(32, 64)), nsites=1, slots=[{'slot':0, 'segments':[1, 2, 3]}, {'slot':1, 'segments':[1, 2, 3]}], auto_config=True)
    print_adapter_board(name="Auto64x3", instruments=instruments, valid_pins=list(range(64)) , null_pins=[], nsites=3, slots=[{'slot':0, 'segments':[1, 2, 3]}, {'slot':1, 'segments':[1, 2, 3]}], auto_config=True)
    
