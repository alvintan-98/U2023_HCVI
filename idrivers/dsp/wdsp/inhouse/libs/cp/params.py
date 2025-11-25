#!/usr/bin/python3

import os, sys, re
import random
import operator
import datetime
import collections
import textwrap

from   ..generic.decorators import delegate
from   ..generic.registry import registry
from   .pins import Pin,Pins


#-------------------------------------------------------------------------------
@delegate('__len__', '_params')
@delegate('__iter__', '_params')
class Params(object):
    def __init__(self):
        self._params = {}
        self.update('radix', 16)
        self.update('format', 'default')
        self.update('abc', '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ')
        self.update('verbose', 0)
        self.update('offset', 0)
        self.update('debug', [])
#        self.update('opts', [])

    def __getitem__(self, key):
        if key not in list(self.params.keys()):
            return None
        else:
            return self.params[key]

    def __call__(self, key, value = None):
        if value != None:
            self.update(key, value)
        else:
            if key not in list(self.params.keys()):
                return None
            else:
                return self.params[key]

    def update(self, key, value = None):
        if isinstance(key, dict):
            self.params.update(key)
        elif isinstance(key, Params):
            self._params = dict(list(self.params.items()) + list(key.params.items()))
        else:
            self._params[key] = value

    def keys(self):
        return list(self.params.keys())

    @property
    def params(self):
        return self._params

    @property
    def verbose(self):
        return self('verbose')

    @property
    def radix(self):
        return self('radix')

    @property
    def abc(self):
        return self('abc')

    @property
    def debug(self):
        return self('debug')

    @property
    def opts(self):
        return self('opts')

    @debug.setter
    def debug(self, value):
        self.update('debug', value)

    @property
    def args(self):
        return self('args')

    @args.setter
    def args(self, value):
        self.update('args', value)

    @property
    def sites(self):
        return self('sites')

    @sites.setter
    def sites(self, value):
        self.update('sites', value)

    @property
    def slots(self):
        return self('slots')

    @slots.setter
    def slots(self, value):
        self.update('slots', value)

    @property
    def segs(self):
        return self('segs')

    @segs.setter
    def segs(self, value):
        self.update('segs', value)

    @property
    def pins(self):
        return self('pins')

    @pins.setter
    def pins(self, value):
        self.update('pins', value)

    def dump(self, indent = 0):
        tab = ' ' * indent
        keys = sorted(self.params)
        for key in keys:
            if key != 'pins':
                items = self.params[key]
                if isinstance(items , list) and items!=[]:
                    wrapper = textwrap.TextWrapper()
                    wrapper.initial_indent = "           "
                    wrapper.subsequent_indent = "           "
                    wrapper.width = 96
                    if type(items[0]) is int:
                        values = []
                        for item in items: values.append(str(item))
                        text = ', '.join(values)
                    else:
                        text = ', '.join(items)
                    text = wrapper.wrap(text)
                    text[0] = text[0].lstrip()
                    print(("%s%8s =" % (tab, key)), end=' ')
                    print(("%s" %('\n'.join(text))))
                else:
                    print(("%s%8s = %s" % (tab, key, self.params[key])))
            else:
                if isinstance(self.params[key] , Pins):# and 'pins' in self['debug']:
                    wrapper = textwrap.TextWrapper()
                    wrapper.initial_indent = "           "
                    wrapper.subsequent_indent = "           "
                    wrapper.width = 96

                    pins = self.params[key]
                    text = ', '.join(pins.names)
                    text = wrapper.wrap(text)
                    if text:
                        text[0] = text[0].lstrip()
                        print(("%s%8s =" % (tab, key)), end=' ')
                        print(("%s" %('\n'.join(text))))
                    if self['debug']=='pins':
                        pins.dump(indent = 0, debug=self['debug'])
                    #self.params[key].dump(4)
        print()
