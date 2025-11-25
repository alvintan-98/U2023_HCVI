#!/usr/bin/python3
import shlex
from   functools import partial

from libs.generic.peek import peek
from libs.gx.common.tbus import  *
from libs.gx.common.regfile import RegFile as regfile
from libs.generic.utils import *
from libs.generic.registry import registry

################################################################################
#
class TGFMT:
  
    @staticmethod
    def description():
        return ["%8s%8s%8s%3s%3s%2s%2s" % ("FIOE", "FDAT", "HOLD", "CH", "CL", "I", "D"),
                "%8s%8s%8s%3s%3s%2s%2s" % ("----", "----", "----", "--", "--", "-", "-")]

    @staticmethod
    def decode (value) :
        #-----------------------------------------------------------------------
        def FIOEtoStr (code) :
            name = { 0 : "Pattern", 1 : "Pattern", 2 : "Off", 3 : "On"}
            try :
                return name[code]
            except :
                return "Invalid"

        #-----------------------------------------------------------------------
        def FDATtoStr (code) :
            name = {0 : "Pattern", 1 : "Pattern", 2 : "Data 0", 3 : "Data 1" }
            try :
                return  name[code]
            except :
                return "Invalid"

            #-----------------------------------------------------------------------
        def HOLDtoStr (code) :
            name = { 0 : "TRUE"}
            try :
                return name[code]
            except :
                return "Pattern"

        #-----------------------------------------------------------------------
        FIOE = FIOEtoStr((value & SEG1.PE.TGFMT_FIOE) >> SEG1.PE.TGFMT_FIOE_OFFSET)
        FDAT = FDATtoStr((value & SEG1.PE.TGFMT_FDAT) >> SEG1.PE.TGFMT_FDAT_OFFSET)
        HOLD = HOLDtoStr((value & SEG1.PE.TGFMT_HOLD) >> SEG1.PE.TGFMT_CH_OFFSET)
        CH = (value & SEG1.PE.TGFMT_CH) >> SEG1.PE.TGFMT_CH_OFFSET
        CL = (value & SEG1.PE.TGFMT_CL) >> SEG1.PE.TGFMT_CL_OFFSET
        I = (value & SEG1.PE.TGFMT_I) >> SEG1.PE.TGFMT_I_OFFSET
        D = (value & SEG1.PE.TGFMT_D) >> SEG1.PE.TGFMT_D_OFFSET

        return ["%8s%8s%8s%3s%3s%2s%2s" % (FIOE, FDAT, HOLD, CH, CL, I, D)]


################################################################################
#
class TG_MODE_DRV:
   
    @staticmethod
    def description():
        return [ "%12s%12s%12s%24s%12s" % ("ENA","LJCDIV", "DRIVER_MODE","CLKMODE","TERM"), 
                 "%12s%12s%12s%24s%12s"  % ("---","------", "-----------","-------","----")]

    @staticmethod
    def decode(value) :
        def ENAtoStr (code) :
            name = {
            0 : "Low Pwr",
            1 : "Reduced Pwr",
            2 : "Normal",
            3 : "Normal"
            }
            try :
                return name[code]
            except :
                return "Invalid"
        
        # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
        def LJCDIVtoStr (code) :
            name = {
            0 : "Div 1",
            1 : "Div 2",
            2 : "Div 4",
            3 : "Div 8",
            4 : "Div 16",
            5 : "Div 32",
            6 : "Div 64",
            7 : "Reserved"
            }
            try :
                return name[code]
            except :
                return "Invalid"
        
        # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
        def DRIVER_MODEtoStr (code) :
            name = {
            0 : "Normal",
            1 : "LJC Mode",
            2 : "IO",
            3 : "Strobe",
            }
            try :
                return name[code]
            except :
                return "Invalid"
        
        # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
        def CLKMODEtoStr (code) :
            name = {
            0 : "Off @ TG_IOE",
            1 : "On @ TG_IOE",
            2 : "Low @ TG_IOE, High @ TG_DRV (RO)",
            3 : "High @ TG_IOE, Low @ TG_DRV (RZ)"
            }
            try :
                return name[code]
            except :
                return "Invalid"
        
        # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
        def TERMtoStr (term_rload_code, term_vtt_code) :
            name = {
            0 : "HiZ",
            1 : "VTT 50 Ohms",
            2 : "VTT RLOAD",
            3 : "Invalid"
            }
            if (term_rload_code == 0) :
                try :
                    return name[term_vtt_code]
                except :
                    return "Invalid"
            else :
                return "RLoad"

        LJCDIV = LJCDIVtoStr((value & SEG1.STG.TG_MODE_DRV_LJCDIV) >> SEG1.STG.TG_MODE_DRV_LJCDIV_OFFSET)
        DRIVER_MODE = DRIVER_MODEtoStr((value & SEG1.STG.TG_MODE_DRV_DRIVER_MODE) >> SEG1.STG.TG_MODE_DRV_DRIVER_MODE_OFFSET)
        CLKMODE = CLKMODEtoStr((value & SEG1.STG.TG_MODE_DRV_CLKMODE) >> SEG1.STG.TG_MODE_DRV_CLKMODE_OFFSET)
        TERM = TERMtoStr((value & SEG1.STG.TG_MODE_DRV_TERM_RLOAD) >> SEG1.STG.TG_MODE_DRV_TERM_RLOAD_OFFSET, (value & SEG1.STG.TG_MODE_DRV_TERM_VTT) >> SEG1.STG.TG_MODE_DRV_TERM_VTT_OFFSET)
        
        return [ "%12s%12s%12s%24s%12s" % ("",LJCDIV, DRIVER_MODE,CLKMODE,TERM)]
    

def dump(params):
    params.args = shlex.split('peek TG_FMT TG_MODE_DRV TG_MODE_STB TG_RTDFF')
    peek(params)

################################################################################
#
def __init__(): 
    registry['decoders']['custom']['TGFMT'] = TGFMT.description, TGFMT.decode
    registry['decoders']['custom']['TG_MODE_DRV'] = TG_MODE_DRV.description, TG_MODE_DRV.decode
    registry['dumpers']['lowspeed'] = dump, 'Displays registers'
    registry['help']['dumpers']['lowspeed'] = """
        Name          |  Function
        --------------+-------------------------------------
        TGFMT         | Drive and IO formatter control and configuration. This register is a shadow of the TGFMT register writeable bits in Spear
        TG_FMT        | Tgen channel Format
        TG_MODE_DRV   | Tgen Driver Mode of Opertation
        TG_MODE_STB   | Tgen Strobe Mode of Opertation
        TG_RTDFF      | Round Trip Delay
        
        Options:
            --radix  = 2..16. Displays raw data using specified radix.
    """
#if __name__ == '__package__':
__init__()    
