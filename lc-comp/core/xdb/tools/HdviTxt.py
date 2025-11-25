#!/usr/bin/python3

"""Read register information from DigHsbRegisterMap.h file and generate text file.
in antiword MS Word -> ASCII text format
"""

#####################################################################
#
# HdviTxt - Reads the register information 
#           /vobs/dmd/system/include/services/CSCHDVIRegDef.h 
#           and convert into the XDB text format (like antiword).
#
#####################################################################

# Import modules.
import sys, getopt, shutil, \
        os.path, subprocess, traceback, math, string, re, itertools, io
        

# Private names.

__version = "1.0"
__date = "August 16 2011"
__logFile = "HdviTxtLog.txt"
__traceFile = "PythonStackCallLog.txt"
#__traceFile = "/dev/null"


__isError = False
__isWarning = False
__line = 0

hFiles = ['CSCHDVIRegDef.h']
            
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
    print ("Name - %s Mod - %s Size - %s Addr - %x Mask - %s Func - %s" %(name, modName, size, addr, mask, func))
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
    
    hDir = inputDir + "/"
        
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
    for hF in hFiles :
        fpgaName = 'HDVI'
            
        outputFile = outputDir + '/' + fpgaName + '.txt'
        fpga = fpgaClass()
        fpga.fpgaInit()
        fpga.setName(fpgaName)

        modName = 'Hdvi'
        
        regLst = readHeaderFile(hDir + hF, modName)
        
        
        #for reg in regLst:
        #    dumpReg(reg)

        
        fillModule(regLst, fpga)
        
        modLst = fpga.getLst()
        
        #for mod in modLst :
        #    dumpMod(mod)

        writeFPGA(outputDir, fpga)
        fpgaLst.append(fpga)
        
        
    # Create instrument file
    
    if instrXml :
        writeInstrFile(curDir, outputDir, fpgaLst)
    if instrFpgaXml :
        for fpga in fpgaLst :
            writeFpgaInstrFile(curDir, outputDir, fpga)
    
    sys.exit(0)
    
def readHeaderFile(hFile, modName) :
    
    regLst = []
    
    # Try to open dat file.
    try:
        input = open(hFile, "r")
    except IOError:
        sys.stderr.write("""
        Input file "%s" cannot be opened for reading.
        \n""" %hFile)
        sys.exit(2)
    
    addrSpace = {}
    while 1 :
        line = input.readline()
        if not line:
            return regLst
                
        if (line.find("namespace REGDEF") != -1 ) :
            addrSpace = readAddrSpace(input)
            #for key,val in addrSpace.items() :
            #    print (key, "%x" %val)
            regLst = readRegister(input, modName, addrSpace)

    
def readAddrSpace(input) :    
    
    addrSpace = {}
    for line in input :
        if not line:
            return  addrSpace
    
        if (line.find("Register definitions") != -1 ):
            return  addrSpace
            
        m = re.match(r'\s*#define', line)
        if m :
            lineLst = line.strip().split()
            addrName = lineLst[1]
            addrVal = lineLst[2]
            addrSpace[addrName] = int(addrVal,16)
    
    
def readRegister(input, modName, addrSpace) :

    regLst = []
    for line in input :
        if not line:
            return  regLst
           
        #print (line)
        regFunc = ""
        m = re.match(r'\s*const unsigned long', line)
        if m :
            if (line.find("_OFFSET") != -1) :
                continue
                
            lineLst = line.strip().replace('const unsigned long', '').split('=')
            regName = lineLst[0]
            regAddrLst = lineLst[1].split("|")
            if (len(regAddrLst) == 1) :
                val = regAddrLst[0].strip(" ;()")
                try :
                    regAddr = int(val,16)
                except :
                    try :
                        regAddr = addrSpace[baseName]
                    except :
                        print ("Address error ", regName)
                        continue 
                
                #print (regName, "%x" %regAddr)
            else :
                baseName = regAddrLst[0].strip()
                shftStr = regAddrLst[1].strip(" ;()")
                try :
                    shft = int(shftStr,16)
                    regAddr = addrSpace[baseName] | shft
                    #print (regName, regAddr)
                except :
                    shftLst = shftStr.split("<<")
                    val = int(shftLst[0].strip(),16)
                    shft = val << int(shftLst[1].strip(),16)
                    regAddr = addrSpace[baseName] | shft
                    #print (regName, "%x" %regAddr)
            
            
            newReg = registerClass()
            newReg.setName(regName)
            newReg.setAddr(regAddr)
            newReg.setModName(modName)
            str = replaceRDLTags(regFunc)
            newReg.setFunc(str)
            newReg.setDescription(str)
            bitField(newReg)
            regLst.append(newReg)
            
    return  regLst        

def bitField(reg) :

    bitField = bitFieldClass()
    
    name = 'BitField'
    dscrp = ''
    maskHigh = 31
    maskLow = 0
    mask = '[%d:%d]' %(maskHigh,maskLow)
    access = 'RW'
    
    bitField.setName(name)
    bitField.setDescription(dscrp)
    bitField.setMask(mask)
    bitField.setMaskHigh(maskHigh)
    bitField.setMaskLow(maskLow)
    bitField.setAccess(access)
    
    reg.addBitField(bitField)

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
    outputFile = curDir + '/' + "HDVIinstr.xml"
        
    try:
        output = open(outputFile, "w")        
    except IOError:
        sys.stderr.write("""Output file "%s" cannot be opened for writing.\n""" %outputFile)
        sys.exit(1)
        
    indent = 0
    line = '<instrument name="Hdvi">'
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
    line = '<instrument name="%sinstr">' %fpgaName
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
    maxAddr = 11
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
    line += ( bF.getName() + ': |' )
    writeFile(indent, output, line)
   
    fN = io.StringIO(notes)
    for str in fN :
        if str :
            line = '| | | | ' + str.rstrip() + ' |'
            writeFile(indent, output, line)

# end write bit field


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
        AwgTxt converts DigHsbRegisterMap.h into antiword MS Word -> ASCII text format.
        Created files can be used by RegGen for getting DigHsb file in XML format.
        HsbTxt [--help] [--version] [--instrall] [--instrfpga] --input <directory> [--output <directory>] 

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
        HsbTxt version: %s date: %s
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
