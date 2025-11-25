#!/usr/bin/python3
# from   helpers import ltoa
import inspect
import os, sys, re
import collections


# sys.path.append(os.path.abspath(os.path.dirname(__file__) + '/..'))

from   ..generic.decorators import memoized, delegate

################################################################################
#
class Pin(object):
    pass

class Pins(object):
    pass

class PinGroup(object):
    pass

################################################################################
#
class Pin(object):

    def __init__(self, name = None, site = None, slot = None, seg = None, channel = None):

        pinName, resourceName = name

        match = re.search("Slot\d+\.(.*)", resourceName)      
        
        if match:
            channelName =  match.group(1)
        
        self._pin = {"name": (pinName, resourceName, channelName), "site":site, "slot": slot, "seg": seg, "channel": channel};
    def __cmp__(self, other):
        return cmp(self.name, other.name)

    @property
    def pinName(self):
        return self._pin["name"][0]

    @property
    def resourceName(self):
        return self._pin["name"][1]

    @property
    def channelName(self):
        return self._pin["name"][2]

    @property
    def name(self):
        return self.pinName

    @property
    def names(self):
        return self._pin["name"]

    @property
    def site(self):
        return self._pin["site"]

    @property
    def slot(self):
        return self._pin["slot"]

    @property
    def seg(self):
        return self._pin["seg"]

    @property
    def pin(self):
        return self.channel

    @property
    def channel(self):
        return self._pin["channel"]

    @property
    def resource(self):
        return  (self.seg - 1) * 16 + self.channel

#    def dump(self, indent = 0):
#        print ("%*s%8s '%s': site = %2s, slot = %2s, segment = %2s, channel = %2s" % (indent,'', "Pin = ", self.name, self.site, self.slot, self.seg, self.pin))

    def dump(self, indent=0):
        print(("%*s%8s '%s': site = %2s, resource = %s, slot = %s, seg = %s, channel = %s" % (indent, '', "Pin = ", self.name, self.site, self.resourceName, self.slot, self.seg, self.channel)))
        

################################################################################
#
@delegate('__len__', '_pins')
# @delegate('__getitem__', '_pins')
@delegate('__iter__', '_pins')
class Pins(object):

    def __init__(self, pins = None):
        self._pinNames = []
        self._resourceNames = []
        self._channelNames = []
        self._sites = []
        self._slots = []
        self._segs = []
        self._units = []
        self._channels = []
        self._pins = []
        self._nameLen = [0] * 3
        self.append(pins)

#    def __iter__(self):
#        return iter(self.pins)

    def __getitem__(self, key):
#        print "---",key,'---'

        if isinstance(key, list):
            pins = Pins()
            for i in key:
                pins.append(self.pins[i])
            return pins

        elif isinstance(key, slice):
            start = 0 if key.start == None else key.start
            step = 1 if key.step == None else key.step
            stop = len(self.pins) if key.stop == None else min(len(self.pins), key.stop)
            return [self.pins[i] for i in range(start, stop, step)]
        else:
            return self.pins[key]

    def __add__(self, x):
         pins = self
         pins.append(x)
         return pins


    @classmethod
    def generate(cls, slots, segs = None, channels = list(range(16))):

#        curframe = inspect.currentframe()
#        calframe = inspect.getouterframes(curframe, 2)
#        print 'caller name:', calframe[1][3]

        if channels == None: channels = 0
        if isinstance(slots, int): slots = [slots]
        if isinstance(segs, int):  segs = [segs]
        if isinstance(channels, int):  channels = [channels]

        list = Pins()
        
        for slot in slots:
            if segs == None:
                for channel in channels:
                    seg, chan = channel / 16 + 1, channel % 16 + 1
                    list.append(Pin(name =("%02d" % channel,"Slot%s.AT_%d" % (slot, (seg - 1) * 16 + chan)), site = 1, slot = slot, seg = seg, channel = chan))
            else:
                for seg in segs:
                    for channel in channels:
                        seg, chan = channel / 16 + 1, channel % 16 + 1
                        list.append(Pin(name = ("%02d" % channel,"Slot%s.AT_%d" % (slot, (seg - 1) * 16 + chan)), site = seg, slot = slot, seg = seg, channel = chan))

        return list

    def append(self, pins):
        if isinstance(pins, list) or isinstance(pins, Pins):
            for pin in pins:
                self.append(pin)

        if isinstance(pins, Pin):
            pin = pins
            if pin.pinName not in self._pinNames: self._pinNames.append(pin.pinName)
            if pin.resourceName not in self._resourceNames: self._resourceNames.append(pin.resourceName)
            if pin.channelName not in self._channelNames: self._channelNames.append(pin.channelName)
            if pin.site not in self._sites: self._sites.append(pin.site)
            if pin.slot not in self._slots: self._slots.append(pin.slot)
            if pin.seg  not in self._segs : self._segs.append(pin.seg)
            if (pin.slot, pin.seg) not in self._units: self._units.append((pin.slot, pin.seg))
            if pin.channel not in self._channels: self._channels.append(pin.channel)

            self._nameLen[0] = max(self._nameLen[0], len(pin.pinName))
            self._nameLen[1] = max(self._nameLen[1], len(pin.resourceName))
            self._nameLen[2] = max(self._nameLen[2], len(pin.channelName))
            self._pins.append(pin)

    @property
    def empty(self):
        return len(self.pins) == 0

    @property
    def nameLen(self):
        return self._nameLen

    @property
    def names(self):
        return self.pinNames

    @property
    def pinNames(self):
        return self._pinNames

    @property
    def resourceNames(self):
        return self._resourceNames

    @property
    def channelNames(self):
        return self._channelNames

    @property
    def sites(self):
        return self._sites
    @property
    def slots(self):
        return self._slots

    @property
    def segs(self):
        return self._segs

    @property
    def channels(self):
        return self._channels

    @property
    def units(self):  # (slot,seg)
        return self._units

    @property
    def pins(self):
        return self._pins

    @classmethod
    def getKey(self, item):
        return (item.site, item.slot, item.seg, item.channel, item.name)

    def sort(self):
        self.names.sort()
        self.sites.sort()
        self.slots.sort()
        self.segs.sort()
        self.channels.sort()
        self.pins.sort(key = self.getKey)

    def filter(self, names = None, sites = None, slots = None, segs = None, channels = None, step = 1):

        filtered = []

        if isinstance(self, Pins):

            if names == None: names = self.names
            if sites == None: sites = self.sites
            if slots == None:  slots = self.slots
            if segs == None:  segs = self.segs
            if channels == None:  channels = self.channels

            if isinstance(names, str): names = [names]
            if isinstance(sites, int): sites = [sites]
            if isinstance(slots, int): slots = [slots]
            if isinstance(segs, int):  segs = [segs]
            if isinstance(channels, int):  channels = [channels]

            if not isinstance(names, set): names = set(names)
            if not isinstance(sites, set): sites = set(sites)
            if not isinstance(slots, set): slots = set(slots)
            if not isinstance(segs, set): segs = set(segs)
            if not isinstance(channels, set): channels = set(channels)

            for pin in self.pins:
                if pin.name in names and pin.site in sites and pin.slot in slots and pin.seg in segs and ((pin.channel >= min(channels)) and (pin.channel < max(channels)+step)):
                    filtered.append(pin)

        return Pins(filtered)

    def header(self, columns = [], display = []):

        align = 'top'
        if 'bottom' in display:  align = 'bottom'


        nameType = 0
        if 'resources' in display:  nameType = 1
        if 'channels' in display:   nameType = 2

        # pins
        maxLen = self.nameLen[nameType]

        lines = []

        for index in range(maxLen):
            line = ""
            column = 0

            for pin in self.pins:
                if column in columns:
                    line = line + ' '
                name = pin.names[nameType]
                nameLen = len(name)

                if align == 'bottom':
                    pos = index - (maxLen - nameLen)
                    if pos < 0:
                        line = line + ' '
                    else:
                        line = line + name[pos]

                if align == 'top':
                    pos = index
                    if pos >= len(name):
                        line = line + ' '
                    else:
                        line = line + name[pos]

                column = column + 1;

            lines.append(line)

        lineLenMax = 0
        lineMax = 0

        for line in lines:
            lineLenMax = max(lineLenMax, len(line))
            if len(line) == lineLenMax:
                lineMax = line;

        dashes = ""
        for character in lineMax:
            if character != ' ':
                dashes = dashes + '-'
            else:
                dashes = dashes + ' '

        lines.append(dashes)

        return lines


    def dump(self, indent = 0, debug = []):
        tab = ' ' * indent
##        print "%spins = %s " % (tab, self.names)
##        print "%s  names = %s" % (tab, self.names)
##        print "%s  sites = %s" % (tab, self.sites)
##        print "%s  slots = %s" % (tab, self.slots)
##        print "%s  segs  = %s" % (tab, self.segs)
        if 'pins' in debug:
            for pin in self.pins:
                pin.dump(indent + 9)


################################################################################
#
@delegate('__len__', '_groups')
# @delegate('__getitem__', '_groups')
# @delegate('__iter__', '_groups')
class PinGroup(object):
    slots=[]
    sites=[]
    segs =[]
    def __init__(self):
        self._groups = {}

    def __iter__(self):
        return iter(self._groups)

    def __getitem__(self, key):
#        print "---",key,'---'
        if isinstance(key, str):
            return self._groups[key]

        if isinstance(key, tuple) or isinstance(key, list):
            keys = key
            pins = Pins()
            for key in keys:
                pins.append(self._groups[key])
            return pins

    def add(self, param1, param2 = None):

        if isinstance(param1, Pins):
           for name in param1.names:
               if name not in list(self._groups.keys()):
                   self._groups[name] = Pins()
               pins = param1.filter(names = name)
               self._groups[name].append(pins)

        elif isinstance(param1, str) and isinstance(param2, Pins):
            if param1 not in list(self._groups.keys()):
               self._groups[param1] = Pins()
            self._groups[param1].append(param2.pins)

    def keys(self):
        return list(self._groups.keys())

    def dump(self, indent = 0):
        tab = ' ' * indent
        for key in list(self._groups.keys()):
            print("%sGroup '%s'" % (tab, key))
            self._groups[key].dump(indent + 4)
        print((self.slots,self.sites,self.segs))    

################################################################################
#
def test():

    groups = PinGroup()

    #---------------------------------
    print("= 1 =======================")
    pins = Pins()
    pins.append(Pin("P0", 1, 1, 1, 1))
    pins.append(Pin("P0", 2, 1, 1, 2))
    pins.append(Pin("P0", 3, 1, 1, 3))
    pins.append(Pin("P0", 4, 2, 1, 1))
    pins.append(Pin("P0", 5, 2, 2, 1))
    pins.append(Pin("P0", 5, 2, 3, 1))
    pins.append(Pin("P1", 6, 2, 3, 1))
    pins.append(Pin("P2", 7, 2, 3, 1))
    pins.append(Pin("P12", 3, 2, 3, 1))

    pins.dump()
    #---------------------------------
    print("= 2 =======================")
    groups.add(pins)
    groups.dump()

    #---------------------------------
    print("= 3 =======================")
    pins = Pins()
    pins.append(Pin("P3", 2, 2, 1, 1))
    pins.append(Pin("P0", 2, 2, 1, 1))
    pins.append(Pin("P5", 2, 2, 1, 2))
    groups.add(pins)
    groups.dump()

    #---------------------------------
    print("= 4 =======================")
    pins = groups['P0', 'P1']
    pins.dump()

    #---------------------------------
    print("= 5 =======================")
    groups.add("MyGroup", pins)
    groups.dump()


    print("= 6 =======================")
    pins = groups['P0', 'P1', 'P2']
    groups.add("seg1", pins.filter(segs = 1))
    groups.dump()


    print("= 7 =======================")
    pins = groups['P1', 'P2', 'P3', 'P12']
    header = pins.header()
    for line in header:
        print(line)

    print("= 8 =======================")
    pins = Pins.generate(list(range(1, 5)), list(range(1, 3)), list(range(1, 4)))
    for pin in pins:
        pin.dump()

    print("= 9 =======================")
    pins = Pins.generate(1, 1, list(range(64)))
    header = pins.header(columns = list(range(0, 64, 8)))
    for line in header:
        print(line)


if __name__ == '__main__':
    test()
