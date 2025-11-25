#!/usr/bin/python3
import os, sys
import PHX_CHEZ

#-----------------------------------------------------------------------------------
class RegisterBus(object):
    
    def name2int(self,addr):
        if isinstance(addr,str):
            try:
                return PHX_CHEZ.SEG1.CHEZ.__dict__[addr]
            except:
                return 0
                
        return addr
    
    def __init__(self, size=8192):
        self.data = [0] * size
    
    def read(self, addr=0):
        addr = self.name2int(addr)
        return self.data[addr]

    def write(self, addr=0, data=0):
        addr = self.name2int(addr)
        self.data[addr]=data

    def dmaRead(self, addr=0, num=256):
        addr = self.name2int(addr)
        return self.data[addr:addr + num]

    def dmaWrite(self, addr=0, data=[]):
        addr = self.name2int(addr)
        self.data[addr:addr + len(data)] = data;

#-----------------------------------------------------------------------------------
class Instrument(object):
    
    def __init__(self, name):
        self.registerBuses = {}
        self.name = name
    
    def getRegisterBus(self, name):
        if name not in self.registerBuses:
           self.registerBuses[name] = RegisterBus()
        return self.registerBuses[name]
      
#-----------------------------------------------------------------------------------      
class Register(object):

    def __init__(self):
        self.registerBus = RegisterBus();

    def setRegisterBus(self, registerBus):
        self.registerBus = registerBus;
        
    def setResource(self, resource):
        self.registerBus = resource.getInstrument().getRegisterBus(resource);    
        
    def read(self, addr):
        return self.registerBus.read(addr)     
        
    def write(self, addr, val):    
        self.registerBus.write(addr, val)
        
    def dmaRead(self, addr, num):
        return self.registerBus.dmaRead(addr, num)     
        
    def dmaWrite(self, addr, val):    
        self.registerBus.dmaWrite(addr, val)    
        
#-----------------------------------------------------------------------------------
class Resource(object):
    
    def __init__(self, instrument):
         self.instrument = instrument
   
    def  getInstrument(self):
        return self.instrument

#-----------------------------------------------------------------------------------
class TesterBus(object):
    
    register = Register()
    resources = {}
    
    def __init__(self):
        pass
    
    @classmethod
    def isSimMode(self):
        return 1
    
    @classmethod      
    def Register(self):
        return TesterBus.register
    
    @classmethod
    def Resource(self, name):
        if name not in TesterBus.resources:
           TesterBus.resources[name] = Resource(Instrument("CHEZ"))
        return TesterBus.resources[name]
#-----------------------------------------------------------------------------------
