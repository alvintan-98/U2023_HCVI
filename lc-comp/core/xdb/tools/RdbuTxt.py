#!/usr/bin/python3

"""Read register information from RDL file and generate text file.
in antiword MS Word -> ASCII text format
"""

#####################################################################
#
# RdbuTxt - Reads the register information in X-series RDBU files
#           and convert into the XDB text format (like antiword).
#
#####################################################################

# Import modules.
import sys, getopt, shutil, \
        os.path, subprocess, traceback, math, string, re, itertools, io
from itertools import zip_longest        

# Private names.

__version = "1.0"
__date = "March 9 2011"
__logFile = "RdbuTxtLog.txt"
#__traceFile = "PythonStackCallLog.txt"
__traceFile = "/dev/null"


__isError = False
__isWarning = False
__line = 0

cxxFiles = ['DNT/DNT_diagRegInfo.cxx',      \
            'FX1/FX1_diagRegInfo.cxx',  \
            'FX2/FX2_diagRegInfo.cxx']
            
datFiles = ['DNT_boards.dat',     \
            'FX1_boards.dat',     \
            'FX2_boards.dat']

class fpgaClass:

    def fpgaInit(self) :
        self.fpgaName = ''
        self.moduleLst = []
        self.moduleNameLst = []
        
    
    # set fpga name
    def setName(self, name):
        self.fpgaName = name

    def getName(self):
        return self.fpgaName

    # get module list
    def getLst(self):
        return self.moduleLst

    # get module name list
    def getNameLst(self):
        return self.moduleNameLst
        
   # set module name list
    def setNameLst(self, lst):
        self.moduleNameLst = lst
    
    # find module in list
    def findInLst(self, name):
        modNameLst  = self.getNameLst()
        if name in modNameLst :
            return True
        else :
            return False
    
    # add a module to the module list
    def addModule(self, module):
        self.moduleLst.append(module)
        self.moduleNameLst.append(module.getName())
        
    # add module list
    def addModuleLst(self, moduleLst):
        self.moduleLst = moduleLst
        nameLst = []
        for mod in moduleLst :
            nameLst.append(mod.getName())
        self.moduleNameLst = nameLst
    

# end fpga class definition


class moduleClass:
    
    # moduleClass initializtion
    def __init__(self):
        self.moduleName = ''
        self.registerLst = []
        self.registerNameLst = []
        self.table = {}
        self.moduleDescription = ''

    def setName(self, name):
        self.moduleName = name
        
    # get module name
    def getName(self):
        return self.moduleName
        
    
    def setTable(self, tbl):
        self.table = tbl
                
    def addTable(self, rName, tbl) :
        self.table[rName] = tbl
    
    # get module name
    def getTable(self):
        return self.table
        
    def getDescription(self):
        return self.moduleDescription
    
    def setDescription(self, dscrp):
        self.moduleDescription = dscrp
    
    def getMaxLen(self) :
        table = self.getTable()
        maxReg  = 0
        maxAddr = 10
        maxFnct = 0
        for reg, tbl in table.items() :
            size = len(reg)
            if size > maxReg :
                maxReg = size
            
            size = len(tbl[1])
            if size > maxFnct :
                maxFnct = size
        
        return maxAddr, maxReg + 1, maxFnct + 1, table
    
    # get register list 
    def getLst(self):
        return self.registerLst

    # get register name list
    def getNameLst(self):
        return self.registerNameLst 
    
    # find register in list
    def findInNameLst(self, name):
        regNameLst  = self.getNameLst()
        if name in regNameLst :
            return True
        else :
            return False
    
    def findInLst(self, name):
        regLst  = self.getLst()
        for reg in regLst :
            if name == reg.getName() :
                return reg
        return None
    
    # add a register to the register list
    def addRegister(self, reg):
        self.registerLst.append(reg)
        self.registerNameLst.append(reg.getName())
        

def dumpMod(mod):
    print (mod.getName())
    nameLst = mod.getNameLst()
    for key, val in mod.getTable().items() :
        print ('\t',key, '\t', val)

    
class registerClass:
    
    # register initializtion
    def __init__(self):
        self.registerSize = '32'
        self.registerName = ''
        self.moduleName = ''
        self.registerAddr = ''
        self.registerAccess = ''
        self.mask = ''
        self.maskHigh = 0
        self.maskLow = 0
        self.registerDescription = ''
        self.registerFunc = ''
        self.bitFieldLst = []
        self.bitFieldNameLst = []
        self.format = ''

    def getName(self):
        return self.registerName
        
    def setName(self, name):
        self.registerName = name
        
    def getModName(self):
        return self.moduleName
        
    def setModName(self, name):
        self.moduleName = name
    
    def getSize(self):
        return self.registerSize
        
    def setSize(self, size):
        self.registerSize = size
        
    def getAddr(self):
        return self.registerAddr
        
    def setAddr(self, addr):
        self.registerAddr = addr
            
    def getAccess(self):
        return self.registerAccess
        
    def setAccess(self, acc):
        self.registerAccess = acc
    
    def getDescription(self):
        return self.registerDescription
    
    def setDescription(self, dscrp):
        self.registerDescription = dscrp       
        
    def getFunc(self):
        return self.registerFunc
    
    def setFunc(self, func):
        self.registerFunc = func
        
    def getMask(self):
        return self.mask
        
    def setMask(self,mask):
        self.mask = mask
    
    def getMaskHigh(self):
        return self.maskHigh
        
    def setMaskHigh(self,maskHigh):
        self.maskHigh = maskHigh

    def getMaskLow(self):
        return self.maskLow
        
    def setMaskLow(self,maskLow):
        self.maskLow = maskLow
        
    def getFormat(self):
        return self.format
        
    def setFormat(self,format):
        self.format = format

    # get bit field list 
    def getLst(self):    
        return self.bitFieldLst

    # get bit field name list
    def getNameLst(self):
        return self.bitFieldNameLst
    
    # find bit field in list
    def findInLst(self, name):
        modNameLst  = self.getModuleNameLst()
        if name in modNameLst :
            return True
        else :
            return False
    
    
    # add a bit field to the register list
    def addBitField(self, bitField):
        self.bitFieldLst.append(bitField)
        self.bitFieldNameLst.append(bitField.getName())
        
                
# end register class definition

def dumpReg(reg):
    print ("\n=======REGISTER DUMP=====")
    name = reg.getName()
    modName = reg.getModName()
    size = reg.getSize()
    addr = reg.getAddr()
    func = reg.getFunc()
    mask = reg.getMask()
    dscrp = reg.getDescription()
    format = reg.getFormat()
    print ("Name - %s Mod - %s Size - %s Addr - %x Mask - %s Func - %s Format - %s" \
    %(name, modName, size, addr, mask, func, format))
    print ("DESCRIPTION:\n", dscrp)
    for bF in reg.bitFieldLst :
        dumpBitField(bF)

class bitFieldClass:
    
    # bitField initializtion
    def __init__(self):
        self.mask = ''
        self.maskHigh = 0
        self.maskLow = 0
        self.name = ''
        self.access = ''
        self.reset = ''
        self.description = ''

    def getName(self):
        return self.name
        
    def setName(self, name):
        self.name = name
        
    def getMask(self):
        return self.mask
        
    def setMask(self,mask):
        self.mask = mask
        
    def getMaskHigh(self):
        return self.maskHigh
        
    def setMaskHigh(self,maskHigh):
        self.maskHigh = maskHigh

    def getMaskLow(self):
        return self.maskLow
        
    def setMaskLow(self,maskLow):
        self.maskLow = maskLow
                
    def getDescription(self):    
        return self.description
        
    def setDescription(self, desc):    
        self.description = desc

    def getAccess(self):
        return self.access
    
    def setAccess(self, rw):
        self.access = rw        
        
        

# end bitField class definition

def dumpBitField(bF):
    print ("=======Bit Field DUMP")
    name  = bF.getName()
    mask  = bF.getMask()
    acc   = bF.getAccess()
    dscrp = bF.getDescription()
    print ("Name - %s Mask - %s Acc - %s Dscrp - %s" %(name, mask, acc, dscrp))



def handleOptions(argv):
    """Handle command line options.

    Keyword arguments:
        argv -- Array of command line options.
    """

    # Get command line options using 'getopt' object.
    try:
        opts, args = getopt.getopt(
            argv, "hvxfi:o:",
            ["help", "version", "instrall", "instrfpga", "input=", "output="])
    except getopt.GetoptError:
        printHelp();
        sys.exit(2);

    # If no command line options specified, print help message.
    if not opts:
        printHelp()
        sys.exit(0)

    # Process command line options.
    inputDir = ""
    outputDir = ""
    outputFile = ""
    instrXml = False
    instrFpgaXml = False
    for opt, arg in opts:
        if opt in ("-h", "--help"):
            printHelp()
            sys.exit(0)
        elif opt in ("-v", "--version"):
            printVersion()
            sys.exit(0)
        elif opt in ("-i", "--input"):
            inputDir = arg
        elif opt in ("-o", "--output"):
            outputDir = arg
        elif opt in ("-x", "--instrall"):
            instrXml = True
        elif opt in ("-f", "--instrfpga"):
            instrFpgaXml = True

    curDir = os.getcwd()
    if inputDir == '.'  or inputDir == "":
        inputDir = curDir
    try:
        os.access(inputDir, os.F_OK | os.R_OK)
    except:
        sys.stderr.write('Wrong directory %s' %inputDir )
        sys.exit(1)
    
    datDir = 'database'
    datDir = inputDir + "/" + datDir
    cxxDir = 'gened_c_files'
    cxxDir = inputDir + "/" + cxxDir
        
    if outputDir == '.' or outputDir == "":
        outputDir = curDir
    try:
        dirMode = os.access(outputDir, os.F_OK)
    except:
        sys.stderr.write('Access error for %s \n' %outputDir )
        sys.exit(1)
    
    if dirMode == 0 :
        os.mkdir(outputDir)
    else:
        dirMode = os.access(outputDir, os.W_OK)
        if dirMode == 0 :
            sys.stderr.write("Write protection for %s \n" %htmpath);
    
    fpgaLst = []
    for dat, cxx in zip_longest(datFiles, cxxFiles) :
        fpgaName = dat.split('_')[0]
        
        if (fpgaName.find("FX1") == -1) :
            continue
            
        outputFile = outputDir + '/' + fpgaName + '.txt'
        fpga = fpgaClass()
        fpga.fpgaInit()
        fpga.setName(fpgaName)

        modNameLst = readDat(datDir + '/' + dat)
        
        regLst = readCxx(cxxDir + '/' + cxx, modNameLst)

        fillModule(regLst, fpga)
        
        modLst = fpga.getLst()
        for mod in modLst :
            modName = mod.getName()
            readDatabase(mod, datDir)

        writeFPGA(outputDir, fpga)
        fpgaLst.append(fpga)
        
    # Create instrument file
    if instrXml :
        writeInstrFile(curDir, outputDir, fpgaLst)
    if instrFpgaXml :
        for fpga in fpgaLst :
            writeFpgaInstrFile(curDir, outputDir, fpga)
    
    sys.exit(0)
    

def readDatabase(mod, datDir) :
    
    dat = datDir + '/' + mod.getName()
    # Try to open dat file.
    try:
        input = open(dat, "r")
    except IOError:
        sys.stderr.write("""
        Input file "%s" cannot be opened for reading.
        \n""" %dat)
        sys.exit(2)
    
    
    while 1 :
        line = input.readline()
        if not line:
            return 
                            
        if len(line.rstrip().lstrip()) == 0 :
            continue    
        
        m = re.match(r'BOARD:', line)
        if m :
            str = readModuleDscription(input)
            mod.setDescription(str)
            
        readRegister(input, mod)
        
            

def readModuleDscription(input) :

    while 1 :
        line = input.readline()
        if not line:
            return None
        
        if line.find('NOTES:') != -1 :
            str = readModuleNotes(input)
            return replaceRDLTags(str)
        
            
def readModuleNotes(input) :

    dscr = ''
    oldOffset = input.tell()
    newOffset = oldOffset
    while 1 :
        line = input.readline()
        if not line:
            return dscr
        
        newOffset = input.tell()
        line = replaceRDLTags(line)
        tmp = line.upper()
        if tmp.find('HISTORY:') != -1 :
            return dscr
        
        
        if tmp.find('REG:') != -1 :
            input.seek(oldOffset)
            return dscr
                        
        dscr += line
        oldOffset = newOffset
    
    
def readRegister(input, mod) :

    for line in input :
        
        if not line:
            return 
        
        m = re.match(r'REG:', line)
        if m :
            lst = line.strip().split()
            name = lst[1]
            format = ""
            if (len(lst) > 2) :
                format = lst[2]
                
            regNameLst = mod.getNameLst()
            reg = mod.findInLst(name)
            if reg :
                readRegisterInfo(input, reg)
                reg.setFormat(format)
                if reg.getMask() == '' :
                    reg.setMask('[31:0]')
                    reg.setMaskHigh(31)
                    reg.setMaskLow(0)
                
                if len(reg.getLst()) == 0 :
                    bitField = bitFieldClass()
                    bitField.setName(reg.getName())
                    bitField.setDescription(reg.getFunc())
                    bitField.setMask('[31:0]')
                    bitField.setMaskHigh(31)
                    bitField.setMaskLow(0)
                    bitField.setAccess("RW")
                    reg.addBitField(bitField)
                

def readRegisterInfo(input, reg) :

    for line in input :
        if not line:
            return 
        
        m = re.match(r'NAME:', line)
        if m :            
            
            maskHigh = 31    
            maskLow  = 0
            mask = '[%d:%d]' %(maskHigh,maskLow)
            reg.setMask(mask)
            reg.setMaskHigh(maskHigh)
            reg.setMaskLow(maskLow)
            reg.setAccess("RW")
            
            """
            bitField = bitFieldClass()
            bitField.setName(reg.getName())
            bitField.setDescription(reg.getFunc())
            bitField.setMask(mask)
            bitField.setMaskHigh(maskHigh)
            bitField.setMaskLow(maskLow)
            bitField.setAccess("RW")
            reg.addBitField(bitField)
            """
            
            readRegisterName(input, reg)
            return
        else :
            if line.find("BUS:") != -1:
                readRegisterBus(line, reg)
            
            
def readRegisterName(input, reg) :

    for line in input :
        if not line:
            return 

        tmp = line.upper()
        if tmp.find("BUS:") != -1:
            readRegisterBus(line, reg)
        elif tmp.find("DATA:") != -1 and tmp.find("DUPDATA:"):
            lst = reg.getLst()
            if len(lst) > 1 :
                continue
            if readRegisterBitField(input, reg) :
                return
        elif line.find("NOTES") != -1:
            readRegisterNotes(input, reg)
            return
        else :
            pass
            
            
            
def readRegisterBus(line, reg) :                        

    tmp = line.upper()
    lst = line.strip().split()
    
    maskHigh = int(lst[1]) - 1
    if maskHigh > 31 :
        maskHigh = 31
    if maskHigh < 0 :
        maskHigh = 0
        
    maskLow  = int(lst[2]) - 1
    if maskLow > 31 :
        maskLow = 31
    if maskLow < 0 :
        maskLow = 0
        
    if maskHigh < maskLow :
        tmp = maskLow
        maskLow  = maskHigh
        maskHigh = tmp
    
    mask = '[%d:%d]' %(maskHigh,maskLow)
    reg.setMask(mask)
    reg.setMaskHigh(maskHigh)
    reg.setMaskLow(maskLow)
    reg.setAccess("RW")

                        
                        
def readRegisterNotes(input, reg) :

    dscrp = ''
    for line in input :
        if not line:
            print (dscrp)
            return 
        
        tmp = line.strip().upper()
        
        if tmp.find("HISTORY:") != -1 or tmp.find("ISTORY") != -1 or \
           tmp.find("POLLING") != -1 :
            reg.setDescription(replaceRDLTags(dscrp))
            return
        
        dscrp += line        



def readRegisterBitField(input, reg) :

    for line in input :
        if not line:
            return False
        
        tmp  = line.upper()
        m = re.match(r'CONTROL:|CATCH:|DATA:|EXCEPTION:|LSB:|MEMORY:|MSB:|RANGE:|SECURE:|SPECIFIC:|TWOSCOMP:|NOTES|NOTE:', tmp)
        if m :
            if line.find("NOTES:") != -1 :
                readRegisterNotes(input, reg) 
            return True
        else :
            if line[0] != '!' :
                readBitField(line, reg)
    
                
def readBitField(line, reg) :

    line = replaceRDLTags(line).strip()
    if line == "" :
        return
    
    if line.find('DATA:') != -1 :
        return
        
    # module PECFX:
    # register CAPMIFC :
    #          r usi  31 0   IFAIL_COUNT ignore FAIL COUNT.
    # register CAPMLPF: 
    #        rusi  23 0 LOOP_FLAG
    # register CAPRSYNC:
    #        usi  15 0 SYNC Sync Header
    line = line.replace('uc','').replace('usi','')
    
    lst = line.split()
    rwAcs = lst[0].lower()
    if len(lst[0]) > 1 :
        if not lst[0].isdigit() :
            rwAcs = 'r'
    indX = 1
    if rwAcs == 'w' :
        access = 'W'                
    elif rwAcs == 'r' :
        access = 'R'
    elif rwAcs == 'p' :
        access = 'WE'
    elif rwAcs == '-' :
        access = 'R'
    elif rwAcs == 'u' :
        access = 'RW'
    elif rwAcs == 'uc' :
        access = 'RW'
        indX = 2
    else :
        access = 'RW'
        indX = 0
    
    
    # only one number can be:
    # r 28 SE  Channel 14, SSL[0] or SSL[1]
    try :
        maskHigh = int(lst[indX])
    except:
        maskHigh = 31
    
    if maskHigh > 31 :
        maskHigh = 31
    if maskHigh < 0 :
        maskHigh = 0
        
    # only one number can be:
    # r 28 SE  Channel 14, SSL[0] or SSL[1]
    try:
        maskLow  = int(lst[indX + 1])
    except:
        maskLow = maskHigh
        
    if maskLow > 31 :
        maskLow = 31
    if maskLow < 0 :
        maskLow = 0
        
    if maskHigh < maskLow :
        tmp = maskLow
        maskLow  = maskHigh
        maskHigh = tmp
    
    mask = '[%d:%d]' %(maskHigh,maskLow)
    
    if len(lst) <= indX + 2 :
        name = 'WE' + '%d'%maskHigh
    else :
        name = lst[indX + 2]
    if name[0].isdigit() :
        name = 'K' + name
    if access == 'WE' :
        name = name + '%d'%maskHigh
    name = name.replace("[","_")
    name = name.replace("]","_")
    name = name.replace(":","_")
    name = name.replace(".","")
    name = name.replace("/","_")
    name = name.replace("-","_")

    dscrp  = ' '.join(lst[indX + 3 :])

    bfLst = reg.getNameLst()
    for bf in bfLst :
        if name.upper() == bf.upper() :
            name += '_1'        

    bitField = bitFieldClass()
    bitField.setName(name)
    bitField.setDescription(dscrp)
    bitField.setMask(mask)
    bitField.setMaskHigh(maskHigh)
    bitField.setMaskLow(maskLow)
    bitField.setAccess(access)
    
    reg.addBitField(bitField)


##############################################################

def readCxx(cxx, modNameLst) :

    """
        Find in *_diagRegInfo.cxx diagRegInfo[] structure
    """
    
    # Try to open cxx file.
    try:
        input = open(cxx, "r")
    except IOError:
        sys.stderr.write("""
        Input file "%s" cannot be opened for reading.
        \n""" %cxx)
        sys.exit(2)
    
    for line in input :
        if not line:
            return 
                            
        if len(line.rstrip().lstrip()) == 0 :
            continue    
            
        m = re.match(r'static const\s+DiagRegInfo\s+diagRegInfo\[\]\s+',line)
        if m :
            return readAddr(input, modNameLst)
        
    
def readAddr(input, modNameLst) :    

    """
        Extract register name, register address, 
        and correcponding module name from diagRegInfo[] structure.
    """
    
    c = 0
    regLst = []
    for line in input :
        if not line:
            return 
                            
        if len(line.rstrip().lstrip()) == 0 :
            continue    
            
        c += 1
        m = re.match(r'\s*}\s*;',line)
        if m :
            return regLst
            
        lst = line.split(',')
        regName = lst[0].replace('{','').replace('"','').strip()
        modName = lst[1].replace('"','').strip()
        regAddr = lst[2].replace('0x','').strip()
        regFunc = ''.join(lst[19:]).rstrip().replace('}','').replace('"','')
        
        
        if modName != '' :
            if modName in modNameLst :
                newReg = registerClass()
                newReg.setName(regName)
                newReg.setAddr(int(regAddr,16))
                newReg.setModName(modName)
                newReg.setFunc(replaceRDLTags(regFunc))
                regLst.append(newReg)
                
            
def readDat(dat) :

    """
        Scan *_board.dat and create module list for 
        current FPGA
    """
    
    # Try to open dat file.
    try:
        input = open(dat, "r")
    except IOError:
        sys.stderr.write("""
        Input file "%s" cannot be opened for reading.
        \n""" %dat)
        sys.exit(2)
    
    modLst = []
    for line in input :
        if not line:
            return 
                            
        if len(line.rstrip().lstrip()) == 0 :
            continue    
        
        if line[0] == "!" :
            continue
                
        lst = line.split()
        modLst.append(lst[2])
        #modDscr = ' '.join(lst[3:])
        
    return modLst        
            

def replaceRDLTags(line):

    # replacement of "&" -> "&amp;" is mandatory
    # "&" is a special simbol for XML and XML parser core dumps 
    # if "&" is in a processing XML file
    
    if line == None :
        return line
    
    # RDL file contain some XML tags
    # they should be ignored
    line = line.replace( "<PRE>",  "")
    line = line.replace( "</PRE>", "")
    line = line.replace( "<li>",   "")
    line = line.replace( "<br>",   "")
    line = line.replace( "<BR>",   "")
    line = line.replace( "<ol>",   "")
    line = line.replace( "</ol>",  "")
    line = line.replace( "<b>",    "")
    line = line.replace( "</b>",   "")
    
    # rdl symbol replacment
    line = line.replace("<", "&lt;")
    line = line.replace(">", "&gt;")
    line = line.replace( "|",  "!")
        
    line = line.expandtabs()
    try:
        line = bytes(line,"ASCII").decode("utf-8")
    except:
        line = line.encode("ASCII","replace").decode("utf-8")
        line = line.replace("?",'"')
    
    return line


def fillModule(regLst, fpgaInstn) :
    
    
    modNameLst = []
    modLst = {}
    mod = None
    for reg in regLst :
        rName = reg.getName()
        modName = reg.getModName()        
        if modName not in modLst.keys() :
            mod = moduleClass()
            mod.setName(modName)
            modLst[modName] = mod
        else :
            mod = modLst[modName]
            
        mod.addRegister(reg)
        
        mod.addTable(rName,[reg.getAddr(),reg.getFunc()])
    
    fpgaInstn.addModuleLst(modLst.values())
    

def writeInstrFile(curDir, outDir, fpgaLst) :
        
    # Try to open output file.    
    outputFile = curDir + '/' + "RDBU.xml"
        
    try:
        output = open(outputFile, "w")        
    except IOError:
        sys.stderr.write("""Output file "%s" cannot be opened for writing.\n""" %outputFile)
        sys.exit(1)
        
    indent = 0
    line = '<instrument name="X-Series">'
    writeFile(indent, output, line)
    
    indent += 2
    line = '<description>'
    writeFile(indent, output, line)
    
    indent += 2
    line = 'The instrument description'
    writeFile(indent, output, line)
    
    indent -= 2
    line = '</description>'
    writeFile(indent, output, line)
    line = ''
    writeFile(indent, output, line)
    
    for fpga in fpgaLst :
        
        fpgaName = fpga.getName()
        line = '<bar name="%s">' %fpgaName
        indent = 6
        writeFile(indent, output, line)
        
        indent += 2
        modLst = fpga.getLst()
        for mod in modLst :
            modName = mod.getName()
            line = '<include file="%s/%s.xml" module="%s" />' %(outDir,fpgaName, modName)
            writeFile(indent, output, line)
        
        line = '</bar>'
        indent -= 2
        writeFile(indent, output, line)
        
    indent = 2
    line = '<revision>'
    writeFile(indent, output, line)
    
    indent += 2
    line = '29/01/2010 - BAF : initial creation'
    writeFile(indent, output, line)
    
    indent -= 2
    line = '</revision>'
    writeFile(indent, output, line)
    
    indent -= 2
    line = '</instrument>'
    writeFile(indent, output, line)


def writeFpgaInstrFile(curDir, outDir, fpga) :
        
    # Try to open output file.   
    fpgaName = fpga.getName() 
    outputFile = curDir + '/instr' + fpgaName + ".xml"
        
    try:
        output = open(outputFile, "w")        
    except IOError:
        sys.stderr.write("""Output file "%s" cannot be opened for writing.\n""" %outputFile)
        sys.exit(1)
        
    indent = 0
    line = '<instrument name="X-Series%s">' %fpgaName
    writeFile(indent, output, line)
    
    indent += 2
    line = '<description>'
    writeFile(indent, output, line)
    
    indent += 2
    line = 'The instrument description'
    writeFile(indent, output, line)
    
    indent -= 2
    line = '</description>'
    writeFile(indent, output, line)
    line = ''
    writeFile(indent, output, line)
    
    line = '<bar name="%s">' %fpgaName
    indent = 6
    writeFile(indent, output, line)
    
    indent += 2
    modLst = fpga.getLst()
    for mod in modLst :
        modName = mod.getName()
        line = '<include file="%s/%s.xml" module="%s" />' %(outDir,fpgaName, modName)
        writeFile(indent, output, line)
    
    line = '</bar>'
    indent -= 2
    writeFile(indent, output, line)
        
    indent = 2
    line = '<revision>'
    writeFile(indent, output, line)
    
    indent += 2
    line = '29/01/2010 - BAF : initial creation'
    writeFile(indent, output, line)
    
    indent -= 2
    line = '</revision>'
    writeFile(indent, output, line)
    
    indent -= 2
    line = '</instrument>'
    writeFile(indent, output, line)



def writeFPGA(outDir,fpgaInstn):

    name  = fpgaInstn.getName()
    # Try to open output file.    
    outputFile = outDir + '/' + name + ".txt"
        
    try:
        output = open(outputFile, "w")        
    except IOError:
        sys.stderr.write("""Output file "%s" cannot be opened for writing.\n""" %outputFile)
        sys.exit(1)
        
        
    indent = 0
    line = '<Fpga name=' + name + '>'
    writeFile(indent, output, line)
    line = ''
    writeFile(indent, output, line)
    
    modLst = fpgaInstn.getLst()
    for mod in modLst :
        writeModule(mod, output)
    
    writeFile(indent, output, line)
    line = ''
    writeFile(indent, output, line)
    line = '</Fpga>'
    writeFile(indent, output, line)

# end write fpga

def writeModule(mod, output):

    modName = mod.getName().replace(' ','_')
    indent = 0
    line = ''
    writeFile(indent, output, line)
    line = '<Module name=' + modName + ', prefix=' + modName + ', kind=generic>'
    writeFile(indent, output, line)
    
    ######
    # output header
    line = 'Table: ' + modName + ' Control registers'
    writeFile(indent, output, line)
    
    line = ''
    writeFile(indent, output, line)
    
    #addrLen, nameLen, fnctLen, table = mod.getMaxLen()
    table = mod.getTable()
    lst = []
    for name,tbl in table.items() :
        regAddr = tbl[0]
        fun = tbl[1]
        lst.append([regAddr, name, fun])
    
    sortLst = sorted(lst, key = lambda l: l[0])
    addrLen, nameLen, fnctLen =  getMaxLenTable(sortLst)
    
    str = 'Address '
    line = '|' + str + ' '*(addrLen - len(str) - 1) + '|'
    str = 'Name'
    line += ( str + ' '*(nameLen - len(str)) + '|' )
    
    str = 'Function'
    size = len(str)
    if fnctLen < size :
        fnctLen = size + 1
    line += ( str + ' '*(fnctLen - size) + '|' )
        
    writeFile(indent, output, line)
    #######
    
    #######
    # output table content
    
    for tbl in sortLst :
        regAddr = tbl[0]
        name    = tbl[1]
        fun     = tbl[2]
        line = '|0x%X'%regAddr
        size = addrLen - len(line)
        line += (' '*size + '|')
        size = nameLen - len(name)
        line += (name + ' '*size +'|' )
        size = fnctLen - len(fun)
        line += (fun + ' '*size + '|')
        writeFile(indent, output, line)
    
    #######
    
    line = ''
    writeFile(indent, output, line)
    
    regLst = mod.getLst()
    regNum = 1
    for reg in regLst :
        if len(reg.getLst()) == 0 :
            continue
        writeRegister(reg, regNum, output)
        regNum += 1
    
    line = ''
    writeFile(indent, output, line)
    line = '</Module>'
    writeFile(indent, output, line)

# end write module

def getMaxLenTable(table) :
    maxReg  = 0
    maxAddr = 10
    maxFnct = 0
    for tbl in table :
        reg = tbl[1]
        size = len(reg)
        if size > maxReg :
            maxReg = size
        
        size = len(tbl[2])
        if size > maxFnct :
            maxFnct = size
    
    return maxAddr, maxReg + 1, maxFnct + 1


def writeRegister(reg, regNum, output):


    indent = 2
    line = '<Register size=' + reg.getSize() + '>'
    writeFile(indent, output, line)
        
    line = ''
    writeFile(indent, output, line)
    
    line = '%d: ' %regNum + ' ' + reg.getName()
    writeFile(indent, output, line)
        
    line = reg.getDescription()
    writeFile(indent, output, line)
    
    
    line = '<BitField>'
    writeFile(indent, output, line)
    
    line = '|BIT FIELD |R/W |RESET |DESCRIPTION |'
    writeFile(indent, output, line)
    
    access = reg.getAccess()
    if access == '' :
        access = "RW"

    for bF in reg.getLst() :
        writeBitField(bF, output)
        
    line = '</BitField>'
    writeFile(indent, output, line)
    line = ''
    writeFile(indent, output, line)
    format = reg.getFormat()
    if (format != "" ) :
        line = '<format name="' + reg.getFormat() + '">'
        writeFile(indent + 8, output, line)
        
        line = '</format>'
        writeFile(indent + 8, output, line)        
        
    line = '</Register>'
    writeFile(indent, output, line)
    line = ''
    writeFile(indent, output, line)
                        
# end write register
            
def writeBitField(bF,  output):
    
    indent = 4
    notes = bF.getDescription()
    access = bF.getAccess()
    reset = '0'
    line = '|' + bF.getMask() + '|' + access + '| ' + reset + ' |' 
    line += ( bF.getName() + ': ' )
    #line += ( bF.getName() + ': |' )
    #writeFile(indent, output, line)
   
    fN = io.StringIO(notes)
    for str in fN :
        if str :
            line += str.rstrip()
    line += " |"    
    writeFile(indent, output, line)
    
    
# end write bit field

def writeFile(indent, output, line):
    """Write one line to output file.

    Keyword arguments:
        indent -- Number of spaces to indent in output file.
        output -- Output file handle.
        line   -- Line to write to output file.
    """

    # Write one line to output file, but first indent by the
    # specified number of characters.
    output.write(" " * indent)
    output.write("%s\n" %line)


def closeFiles(input, output):
    """Close input and output files.

    Keyword arguments:
        input  -- Input file handle.
        output -- Output file handle.
    """

    input.close()
    output.close()

         
def isDecStr(str):
    if str == "" :
        return False
        
    for c in str :
        if c not in string.digits :
            return False
    return True


def isHexDecStr(str):    
    if str == "" :
        return False
        
    for c in str :
        if c not in string.hexdigits :
            return False
    return True


def valTypeDef(val):

    try:
        intVal = int(val)
        return "dec"
    except:
        try:
            intVal = int(val,16)
            return "hex"
        except:
            try:
                intVal = float(val)
                return "double"
            except:
                return "string"

# Exception classes.
class InvalidValueError(ValueError):
    """Exception class for handling invalid values."""

    def __init__(self, reason):
        self.message = "Fatal Error: File %s.txt, line %d: %s\n" \
        %(globals()["__file"], globals()["__line"], reason)
        
        printlog()
        sys.stderr.write(self.message);
        

def writeError(reason):

    message = "Error: File %s.txt, line %d: %s\n" \
    %(globals()["__file"], globals()["__line"], reason)

    logFd = open(__logFile, 'a')
    logFd.write(message)    
    globals()["__isError"] = True
    
def writeWarning(reason):

    message = "Warning: File %s.txt, line %d: %s\n" \
    %(globals()["__file"], globals()["__line"], reason)

    logFd = open(__logFile, 'a')
    logFd.write(message)
    globals()["__isWarning"] = True
        

def printlog():

    logFd = open(__logFile, 'r')
    #print (logFd.read())
    logFd.close()


def printHelp():
    """Print help message."""

    sys.stderr.write(
        """
        RdbuTxt converts X-series RDBU files into antiword MS Word -> ASCII text format.
        Created files can be used by RegGen for getting RDBU files in XML format.
        RdbuTxt [--help] [--version] [--instrall] [--instrfpga] --input <directory> [--output <directory>] 

        [ -h             | --help ]              - Prints this help message
        [ -v             | --version ]           - Prints the version number
        [ -x             | --instrall ]          - Create instrument XML file in current directory
        [ -f             | --instrfpga ]         - For every FPGA create separate instrument XML file in current directory
          -i <directory> | --input <directory>   - Specifies input directory
        [ -o <directory> | --output <directory> ]- Specifies input directory
        \n""")

def printVersion():
    """Print version information."""

    sys.stderr.write(
        """
        RdbuTxt version: %s date: %s
        \n""" %(__version, __date))

def handleMain(argv):
    """Handle main entry.

    Keyword arguments:
        argv -- Array of command line options.
    """

    # Handle command line options.
    handleOptions(argv)


#//////////////////////// main     
if __name__ == "__main__":
    """Main entry."""

    handleMain(sys.argv[1:])
