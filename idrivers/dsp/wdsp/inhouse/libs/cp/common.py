#!/usr/bin/python3
from .regfile import getRegister, getKayak, getRegisterBus, getDigAdcChan, getDigHmc, getDigAdc, getCpin
from ..recipes.dig_reset import setRegisterBus

class WdspCommon:
	@staticmethod
	def _getKayak(slot = 13):
		_regKayak = getRegister()
		_regKayak.setRegisterBus(getKayak(slot))    #getKayak(slot) defined in regfile.py
		return _regKayak

	@staticmethod
	def _getSailboat(slot = 13, seg = 1):
		_regSailboat = getRegister()
		_regSailboat.setResource(getRegisterBus(slot, seg).getBusResourceGroup())
		return _regSailboat

	@staticmethod
	def _getDigHmc(slot = 13):
		_regDigHmc = getRegister()
		_regDigHmc.setRegisterBus(getDigHmc(slot))
		return _regDigHmc
	
	@staticmethod
	def _getDigAdc(slot = 13, seg = 1):
		_regDigAdc = getRegister()
		_regDigAdc.setRegisterBus(getDigAdc(slot,seg))
		return _regDigAdc
	
	@staticmethod
	def _getDigAdcChan(slot = 13, chan = 1):
		_regDigAdc = getRegister()
		_regDigAdc.setResource(getDigAdcChan(slot,chan))
		return _regDigAdc

	@staticmethod
	def _getCpin(slot = 13):
		_regCpin = getRegister()
		_regCpin.setRegisterBus(getCpin(slot))    #getCpin(slot) defined in regfile.py
		return _regCpin
