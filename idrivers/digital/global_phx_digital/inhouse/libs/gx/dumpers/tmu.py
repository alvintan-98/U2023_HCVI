#!/usr/bin/python3
import shlex


from   functools import partial

from libs.generic import parser
from libs.generic.decorators import  memoized
from libs.generic.utils import ltoa
from libs.generic.pins import Pin,Pins
from libs.generic.params import Params
from libs.generic.registry import registry

from libs.gx.common.regfile import RegFile
from libs.gx.common.tbus import *
from libs.gx.common.mem  import mem32
from libs.gx.common.regfile import regfile

################################################################################
#
class TM_FREQ_CSR:

    @staticmethod
    def description():
        return ["%4s%5s%4s" % ("EN", "ARMD", "BSY"), "%4s%5s%4s" % ("--", "----", "---")]

    @staticmethod
    def decode( TM_FREQ_CSR):
        EN = (TM_FREQ_CSR & STG.TM_FREQ_CSR_EN) >> STG.TM_FREQ_CSR_EN_OFFSET
        ARMD = (TM_FREQ_CSR & STG.TM_FREQ_CSR_ARMD) >> STG.TM_FREQ_CSR_ARMD_OFFSET
        BSY = (TM_FREQ_CSR & STG.TM_FREQ_CSR_BSY) >> STG.TM_FREQ_CSR_BSY_OFFSET

        return [ "%4s%5s%4s" % ({0: "0", 1: "1", 2: "2", 3: "3"} [EN], {0: "N", 1: "Y"} [ARMD], {0: "N", 1: "Y"}[BSY]) ]


################################################################################
#
class TM_FREQ_GATE:

    @staticmethod
    def description():
        return [ "%18s%12s" % ("GATE * 5.e-9", "GATE"), "%18s%12s" % ("------------", "----")]

    @staticmethod
    def decode( TM_FREQ_GATE):
        TIME = ((TM_FREQ_GATE & STG.TM_FREQ_GATE_GATE) >> STG.TM_FREQ_GATE_GATE_OFFSET);
        return ["%18s%12s" % (float(TIME * 5e-9), str(TIME))];


################################################################################
#
class TM_FREQ_CTR:

    @staticmethod
    def description():
        return ["%12s%12s%12s%12s" % ("EN", "CMP", "OVF", "CTR"), "%12s%12s%12s%12s" % ("--", "---", "---", "---")];

    @staticmethod
    def decode( TM_FREQ_CTR):

        EN = (TM_FREQ_CTR & STG.TM_FREQ_CTR_EN) >> STG.TM_FREQ_CTR_EN_OFFSET
        CMP = (TM_FREQ_CTR & STG.TM_FREQ_CTR_CMP) >> STG.TM_FREQ_CTR_CMP_OFFSET
        OVF = (TM_FREQ_CTR & STG.TM_FREQ_CTR_OVF) >> STG.TM_FREQ_CTR_OVF_OFFSET
        CTR = (TM_FREQ_CTR & STG.TM_FREQ_CTR_CTR) >> STG.TM_FREQ_CTR_CTR_OFFSET
        return ["%12s%12s%12s%12s" % ({0: "N (0)", 1: "Y (1)"} [EN], {0: "CLO (0)", 1: "CHI (1)"}[CMP], {0: "N (0)", 1: "Y (1)"}[OVF], str(CTR))]


################################################################################
#
class TM_GATE_DLY:

    @staticmethod
    def description():
        return ["%12s" % ("DLY"), "%12s" % ("---")]

    @staticmethod
    def decode( TM_GATE_DLY):
        DLY = (TM_GATE_DLY & STG.TM_GATE_DLY_DLY) >> STG.TM_GATE_DLY_DLY_OFFSET
        return ["%12g" % (DLY * 5.0e-9)]


################################################################################
#
class TM_TSU_CSR:

    @staticmethod
    def description():
        return ["%12s%12s%12s%12s%12s" % ("IN_MUX", "TRG", "EN", "WT", "BSY"), "%12s%12s%12s%12s%12s" % ("------", "---", "--", "--", "---")]

    @staticmethod
    def decode( TM_TSU_CSR):

        IN_MUX = (TM_TSU_CSR & STG.TM_TSU_CSR_IN_MUX) >> STG.TM_TSU_CSR_IN_MUX_OFFSET
        TRG = (TM_TSU_CSR & STG.TM_TSU_CSR_TRG) >> STG.TM_TSU_CSR_TRG_OFFSET
        EN = (TM_TSU_CSR & STG.TM_TSU_CSR_EN) >> STG.TM_TSU_CSR_EN_OFFSET
        WT = (TM_TSU_CSR & STG.TM_TSU_CSR_WT) >> STG.TM_TSU_CSR_WT_OFFSET
        BSY = (TM_TSU_CSR & STG.TM_TSU_CSR_BSY) >> STG.TM_TSU_CSR_BSY_OFFSET

        return ["%12s%12s%12s%12s%12s" % (str(IN_MUX), str(TRG), str(EN), str(WT), str(BSY))]


################################################################################
#
class TM_TSU_STMP:

    @staticmethod
    def description():
        return ["%18s%12s" % ("DAT * 5.0e-9", "DAT"), "%18s%12s" % ("------------", "---")]

    @staticmethod
    def decode( TM_TSU_STMP):
        DAT = (TM_TSU_STMP & STG.TM_TSU_STMP_DAT) >> STG.TM_TSU_STMP_DAT_OFFSET

        return  ["%18s%12s" % (float(DAT * 5.0e-9) , DAT)]


################################################################################
#
class TM_TSU_MODE:

    @staticmethod
    def description():
        return ["%12s%12s%12s%12s%12s%12s%12s%12s%12s" % ("CHR", "CHF", "CLR", "CLF", "REC", "BUSY", "REQS", "MAX", "ADDR"),
                "%12s%12s%12s%12s%12s%12s%12s%12s%12s" % ("---", "---", "---", "---", "---", "----", "----", "---", "----")]

    @staticmethod
    def decode( TM_TSU_MODE):
        CHR = (TM_TSU_MODE & STG.TM_TSU_MODE_CHR) >> STG.TM_TSU_MODE_CHR_OFFSET
        CHF = (TM_TSU_MODE & STG.TM_TSU_MODE_CHF) >> STG.TM_TSU_MODE_CHF_OFFSET
        CLR = (TM_TSU_MODE & STG.TM_TSU_MODE_CLR) >> STG.TM_TSU_MODE_CLR_OFFSET
        CLF = (TM_TSU_MODE & STG.TM_TSU_MODE_CLF) >> STG.TM_TSU_MODE_CLF_OFFSET
        REC = (TM_TSU_MODE & STG.TM_TSU_MODE_REC) >> STG.TM_TSU_MODE_REC_OFFSET
        BUSY = (TM_TSU_MODE & STG.TM_TSU_MODE_BUSY) >> STG.TM_TSU_MODE_BUSY_OFFSET
        REQS = (TM_TSU_MODE & STG.TM_TSU_MODE_REQS) >> STG.TM_TSU_MODE_REQS_OFFSET
        MAX = (TM_TSU_MODE & STG.TM_TSU_MODE_MAX) >> STG.TM_TSU_MODE_MAX_OFFSET
        ADR = (TM_TSU_MODE & STG.TM_TSU_MODE_ADR) >> STG.TM_TSU_MODE_ADR_OFFSET
        return ["%12s%12s%12s%12s%12s%12s%12s%12s%12s" % (["-", "Y"][CHR], ["-", "Y"][CHF], ["-", "Y"][CLR], ["-", "Y"][CLF], str(REC), ["-", "Y"][BUSY], str(REQS), ["-", "Y"][MAX], str(ADR))]

################################################################################
#
class TM_SAMPL_CSR:

    @staticmethod
    def description():
        return ["%12s%12s" % ("PER", "DLY"),
                "%12s%12s" % ("---", "---")]

    @staticmethod
    def decode( TM_SAMPL_CSR):
        PER = (TM_SAMPL_CSR & STG.TM_SAMPL_CSR_PER) >> STG.TM_SAMPL_CSR_PER_OFFSET
        DLY = (TM_SAMPL_CSR & STG.TM_SAMPL_CSR_DLY) >> STG.TM_SAMPL_CSR_DLY_OFFSET

        return  ["%12s%12s" % (str(PER), str(DLY))]

################################################################################
#
class TsuMem(mem32):
    def __init__(self, slot, seg, pin):
        super(TsuMem, self).__init__()
        self.slot = slot
        self.seg = seg
        self.pin = pin

    def read(self, addr = 0, num = 128):
        """ Reads data from TM_TSU_MEM"""
        reg = regfile(slot = self.slot, seg = self.seg, pin = self.pin)
        RAW = reg.peek(STG.TM_TSU_MODE);
        save = (RAW & STG.TM_TSU_MODE_ADR) >> STG.TM_TSU_MODE_ADR_OFFSET
        reg.poke(STG.TM_TSU_MODE, STG.TM_TSU_MODE_ADR_WE | (addr << STG.TM_TSU_MODE_ADR_OFFSET))
        data = reg.read(STG.TM_TSU_MEM, num);
        reg.poke(STG.TM_TSU_MODE, STG.TM_TSU_MODE_ADR_WE | (save << STG.TM_TSU_MODE_ADR_OFFSET))
        return data

    def write(self, addr = 0, data = []):
        """ Writes Data into TM_TSU_MEM"""
        reg = regfile(slot = self.slot, seg = self.seg, pin = self.pin)
        RAW = reg.peek(STG.TM_TSU_MODE);
        save = (RAW & STG.TM_TSU_MODE_ADR) >> STG.TM_TSU_MODE_ADR_OFFSET
        reg.poke(STG.TM_TSU_MODE, STG.TM_TSU_MODE_ADR_WE | (addr << STG.TM_TSU_MODE_ADR_OFFSET))
        reg.write(STG.TM_TSU_MEM, data)
        reg.poke(STG.TM_TSU_MODE, STG.TM_TSU_MODE_ADR_WE | (save << STG.TM_TSU_MODE_ADR_OFFSET))

# ------------------------------------------------------------------------------
class TM_TSU_MEM:

    @staticmethod
    def description():
        print(("%12s%12s%12s%12s%12s%12s%12s%18s%12s%12s" % ("N", "CHR", "CHF", "CLR", "CLF", "DAT * 5e-9", "DAT", "RAW")));
        print(("%12s%12s%12s%12s%12s%12s%12s%18s%12s%12s" % ("-------", "---", "---", "---", "---", "----------", "---", "---")));

    @staticmethod
    def dump(params):
        sites = params['sites']
        slots = params['slots']
        segs = params['segs']
        pins = params['pins']
        num = params['num']
        radix = params['radix']
        
        for pin in pins:
            reg = regfile(slot = pin.slot, seg = pin.seg, pin = pin.pin);

            RAW = reg.peek(STG.TM_TSU_MODE);
            REQS = (RAW & STG.TM_TSU_MODE_REQS) >> STG.TM_TSU_MODE_REQS_OFFSET
            ADR = (RAW & STG.TM_TSU_MODE_ADR) >> STG.TM_TSU_MODE_ADR_OFFSET
            
            
            REQS = min(REQS, ADR)
            
            if 'force' in params:
                REQS = min(num, 128)

            if REQS:
                nameLen = -min(pins.nameLen[0]+ 1, 5)
                tab = " "*4

                print() 
                print(("%s%*s%5s%6s%4s%4s%7s%12s%12s%12s%12s%18s%12s%12s" % (tab, nameLen, "Name", "Site", "Slot", "Seg", "Pin", "Sample", "CHR", "CHF", "CLR", "CLF", "DAT * 5e-9", "DAT", "RAW")));
            
                reg.poke(STG.TM_TSU_MODE, STG.TM_TSU_MODE_ADR_WE | (0 << STG.TM_TSU_MODE_ADR_OFFSET))
                DATA = reg.read(STG.TM_TSU_MEM, REQS);
                reg.poke(STG.TM_TSU_MODE, STG.TM_TSU_MODE_ADR_WE | (ADR << STG.TM_TSU_MODE_ADR_OFFSET))  # restore addr

                n = 0

                print(("%s%*s%5s%6s%4s%4s%7s%12s%12s%12s%12s%18s%12s%12s" % (tab, nameLen, "----", "----" , "----", "---", "---", "------", "---", "---", "---", "---", "----------", "---", "---")));
                PREV = 0

                PREV_CHR = 0
                PREV_CHF = 0
                PREV_CLR = 0
                PREV_CLF = 0

                for  RAW in DATA:
                    CHR = (RAW & STG.TM_TSU_MEM_CHR) >> STG.TM_TSU_MEM_CHR_OFFSET
                    CHF = (RAW & STG.TM_TSU_MEM_CHF) >> STG.TM_TSU_MEM_CHF_OFFSET
                    CLR = (RAW & STG.TM_TSU_MEM_CLR) >> STG.TM_TSU_MEM_CLR_OFFSET
                    CLF = (RAW & STG.TM_TSU_MEM_CLF) >> STG.TM_TSU_MEM_CLF_OFFSET
                    DAT = (RAW & STG.TM_TSU_MEM_DAT) >> STG.TM_TSU_MEM_DAT_OFFSET

                    T_CHR = "%12.6f" % (DAT * 5e-9 - PREV_CHR)
                    T_CHF = "%12.6f" % (DAT * 5e-9 - PREV_CHF)
                    T_CLR = "%12.6f" % (DAT * 5e-9 - PREV_CLR)
                    T_CLF = "%12.6f" % (DAT * 5e-9 - PREV_CLF)

                    D_CHR = {0:'-', 1: "%12.9f" % (DAT * 5e-9 - PREV_CHR) }
                    D_CHF = {0:'-', 1: "%12.9f" % (DAT * 5e-9 - PREV_CHF) }
                    D_CLR = {0:'-', 1: "%12.9f" % (DAT * 5e-9 - PREV_CLR) }
                    D_CLF = {0:'-', 1: "%12.9f" % (DAT * 5e-9 - PREV_CLF) }

                    if CHR: PREV_CHR = DAT * 5e-9
                    if CHF: PREV_CHF = DAT * 5e-9
                    if CLR: PREV_CLR = DAT * 5e-9
                    if CLF: PREV_CLF = DAT * 5e-9


                    print(("%s%*s%5s%6s%4s%4s%7s%12s%12s%12s%12s%18.9f%12s%12s" % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, str(n), D_CHR[CHR], D_CHF[CHF], D_CHR[CLR], D_CLF[CLF], ((DAT - PREV) * 5e-9) * 1000, str(DAT), ltoa(RAW, radix))))
                    n = n + 1
                    PREV = DAT
                    

#----------------------------------------------------------------------------
def infoDump(params):
    cmd = 'peek TM_FREQ_CSR TM_FREQ_GATE TM_FREQ_CTR TM_GATE_DLY TM_TSU_CSR TM_SAMPL_CSR TM_TSU_STMP TM_TSU_MODE'
    if 'help' in params.args:
       cmd = cmd + ' ' + 'help'
    params.args = shlex.split(cmd)
    parser.dispatch(params)

################################################################################
#
def __init__():
    
    registry['decoders']['custom']['TM_FREQ_CSR'] = TM_FREQ_CSR.description, TM_FREQ_CSR.decode
    registry['decoders']['custom']['TM_FREQ_GATE'] = TM_FREQ_GATE.description, TM_FREQ_GATE.decode
    registry['decoders']['custom']['TM_FREQ_CTR'] = TM_FREQ_CTR.description, TM_FREQ_CTR.decode
    registry['decoders']['custom']['TM_GATE_DLY'] = TM_GATE_DLY.description, TM_GATE_DLY.decode
    registry['decoders']['custom']['TM_TSU_CSR'] = TM_TSU_CSR.description, TM_TSU_CSR.decode
    registry['decoders']['custom']['TM_TSU_STMP'] = TM_TSU_STMP.description, TM_TSU_STMP.decode
    registry['decoders']['custom']['TM_TSU_MODE'] = TM_TSU_MODE.description, TM_TSU_MODE.decode
    registry['decoders']['custom']['TM_SAMPL_CSR'] = TM_SAMPL_CSR.description, TM_SAMPL_CSR.decode
    registry['dumpers'] ['tmu'] =  TM_TSU_MEM.dump, 'Displays memory containing TSU samples'
    registry['dumpers'] ['tmu.info'] =  infoDump, 'Displays TMU and TSU registers'
    

    ################################################################################
    #

    registry['help']['dumpers']['tmu.info'] = """
        Name          |  Function
        --------------+-------------------------------------
        TM_FREQ_CSR   | Frequency measurement control
        TM_FREQ_GATE  | Frequency measurement gate
        TM_FREQ_CTR   | Frequency counter channel result
        TM_GATE_DLY   | Gate Delay to Channel
        TM_TSU_CSR    | Time Stamp control
        TM_TSU_STMP   | Time Stamp counter
        TM_TSU_MEM    | Time stamp results memory
        TM_TSU_MODE   | Time stamp channel mode
        TM_SAMPL_CSR  | Sample clock control
        
        Options:
            --radix  = 2..16. Displays raw data using specified radix.
    """    
    
__init__()
