#!/usr/bin/python3

"""Read register information from RDL file and generate text file.
in antiword MS Word -> ASCII text format
"""

#####################################################################
#
# DmdTxt - Reads the register information in Diamond RDL files
#          and convert into the XDB text format (like antiword).
#
#####################################################################

# Import modules.
import sys, getopt, shutil, \
        os.path, subprocess, traceback, math, string, re, itertools, io
        

# Private names.

__version = "2.0"
__date = "Feb 27 2011"
__logFile = "DmdTxtLog.txt"
__traceFile = "PythonStackCallLog.txt"
#__traceFile = "/dev/null"


__isError = False
__isWarning = False
__line = 0


class fpgaClass:

    ######################################################
    # Start of sigleton interface

    # The following class iplements singleton interface.
    # It allows to have only one instance.
    class __impl:
        """
            Implementation of the singleton interface
        """

        def getId(self):
            """
                Test method, return singleton id
            """
            return id(self)

    # storage for the instance reference
    __instance = None

    def __init__(self):
        """
            Create singleton instance
        """
        # Check whether we already have an instance
        if fpgaClass.__instance is None:
            # Create and remember instance
            fpgaClass.__instance = fpgaClass.__impl()
            fpgaClass.fpgaInit(self)
            
                
        # Store instance reference as the only member in the handle
        self.__dict__['_fpgaClass__instance'] = fpgaClass.__instance

    def __getattr__(self, attr):
        """
            Delegate access to implementation
        """
        return getattr(self.__instance, attr)

    def __setattr__(self, attr, value):
        """
            Delegate access to implementation
        """
        return setattr(self.__instance, attr, value)

    # End of singleton iplementation
    ######################################################
    
    def resetInstance(self):
        fpgaClass.__instance = None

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
    def findInLst(self, name):
        regNameLst  = self.getNameLst()
        if name in regNameLst :
            return True
        else :
            return False
    
    # add a register to the register list
    def addRegister(self, reg):
        self.registerLst.append(reg)
        self.registerNameLst.append(reg.getName())
        

def dumpMod(mod):
    print (mod.getName())
    nameLst = mod.getNameLst()
    for name in nameLst:
        print ('\t', name)
        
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
        self.function = ''
        self.bitFieldLst = []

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
        return self.function
    
    def setFunc(self, fnct):
        self.function = fnct
    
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
        modName = []
        modLst = self.moduleLst 
        for mod in modLst :
            modName.append(mod.getName())
        
        return modName
    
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
        
        
    # set bit field list
    def addBitFieldLst(self, lst):
        self.bitFieldLst = lst
        
# end register class definition

def dumpReg(reg):
    print ("=======REGISTER DUMP")
    name = reg.getName()
    modName = reg.getModName()
    size = reg.getSize()
    addr = reg.getAddr()
    dscrp = reg.getDescription()
    print ("Name - %s Mod - %s Size - %s Addr - %s Dscrp - %s" %(name, modName, size, addr, dscrp))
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

def handleMain(argv):
    """Handle main entry.

    Keyword arguments:
        argv -- Array of command line options.
    """

    # Handle command line options.
    handleOptions(argv)

def handleOptions(argv):
    """Handle command line options.

    Keyword arguments:
        argv -- Array of command line options.
    """

    # Get command line options using 'getopt' object.
    try:
        opts, args = getopt.getopt(
            argv, "hvi:o:",
            ["help", "version", "input=", "output="])
    except getopt.GetoptError:
        printHelp();
        sys.exit(2);

    # If no command line options specified, print help message.
    if not opts:
        printHelp()
        sys.exit(0)

    # Process command line options.
    inputFile = ""
    outputFile = ""
    for opt, arg in opts:
        if opt in ("-h", "--help"):
            printHelp()
            sys.exit(0)
        elif opt in ("-v", "--version"):
            printVersion()
            sys.exit(0)
        elif opt in ("-i", "--input"):
            inputFile = arg
        elif opt in ("-o", "--output"):
            outputFile = arg

    # Open input and output files.
    openFiles(inputFile, outputFile)

def printHelp():
    """Print help message."""

    sys.stderr.write(
        """
        DmdTxt converts Diamond RDL files into antiword MS Word -> ASCII text format.
        Created files can be used by RegGen for getting RDL files in XML format.
        DmdTxt [--help] [--version] --input <file> [--output <file>] 

        [ -h | --help ]                   - Prints this help message
        [ -v | --version ]                - Prints the version number
        [ -i <file> | --input <file> ]    - Specifies input  filename
        [ -o <file> | --output <file> ]   - Specifies output filename
        \n""")

def printVersion():
    """Print version information."""

    sys.stderr.write(
        """
        DmdTxt version: %s date: %s
        VIS16 and MultiWave registers bit field generation.
        \n""" %(__version, __date))

def openFiles(inputFile, outputFile):
    """Open input and output files.

    Keyword arguments:
        inputFile  -- Name of input RDL file.
        outputFile -- Name of output TXT file.
    """

    # Try to open input file.
    try:
        input = open(inputFile, "r", -1, "latin-1")
        globals()["__file"] = inputFile    
    except IOError:
        sys.stderr.write("""
        Input file "%s" cannot be opened for reading.
        \n""" %inputFile)
        sys.exit(2)

    # Try to open output file.    
    if not outputFile :
        writeWarning('Output file is not specified.')
        outputFile = inputFile + ".txt"
        writeWarning('Default value is assigned %s .' %outputFile )
        
    try:
        output = open(outputFile, "w")        
    except IOError:
        sys.stderr.write("""Output file "%s" cannot be opened for writing.\n""" %outputFile)
        sys.exit(1)
    
    globals()["__outputFile"] = outputFile
    FPGAName = inputFile.split('.')[0].upper().split("/")[-1]
    
    # FPGA instance
    fpgaInstn = fpgaClass()
    fpgaInstn.setName(FPGAName)
    
        
    # Process input and output files.
    try:
        processFiles(input, output)
    except:
        traceback.print_exc(file=open(__traceFile,"w"))



def processFiles(input, output):
    """Process input and output files.

    Keyword arguments:
        input  -- Input file handle.
        output -- Output file handle.
    """
    
    
    try:
        logFd = open(__logFile, 'w')
    except:
        sys.stderr.write("RegGen log file open error.")
    
    regLst = readFile(input)
    
    fillModule(regLst)
    
    writeFPGA(output)
    
    size = os.path.getsize(__logFile)
            
    if __isError:
        printlog()
        sys.stdout.write("DmdTxt file is not created.\n")
        sys.exit(1)
    else :
        if size > 0 :
           printlog()
        os.remove(__logFile)
        if __outputFile != "/dev/null" :
            sys.stdout.write("%s file is created.\n" %__outputFile)
            
    # Close input and output files.
    closeFiles(input, output)
    
    sys.exit(0)
        
    
def readFile(input):
    """Read one line from input file.

    Keyword arguments:
        input   -- Input file handle.
    """

    newReg = None
    regLst = []
    
    newBitField = None
    bitFieldLst = []
    
    # Read one line from input file and call line parser.
    for line in input :
        
        if not line:
            return regLst
                    
        globals()["__line"] += 1
        
        if len(line.rstrip().lstrip()) == 0 :
            continue    
            
        m = re.match(r'\[.*\]', line)
        if m :
            fullPath = line[m.start()+1 : m.end()-1]
            lst = fullPath.split("/")
            lstSize = len(lst)
            regName = lst[0]
            
            fieldName = ''
            newBitField = bitFieldClass()
            if lstSize > 1 :
                newBitField = bitFieldClass()
                fieldName = lst[1]
                # bit field processing
                newBitField.setName(fieldName)
                nestedLine(input, newReg, newBitField)
                bitFieldLst.append(newBitField)
                newReg.addBitField(newBitField)
            else :
                newReg = registerClass()
                newReg.setName(regName)
                newBitField.setName(regName)
        else :
        # this block is only for pure register. not for bit field
            cl = re.match(r'Class|Address|Size|Title|Access|Mask|mask|notes|Notes+\s*=', line)    
            if cl : 
                spl = line.split('=')
                val = spl[1].rstrip().lstrip()
                line = spl[0]
                if line.find('Class')   != -1 :
                    regModName = classLine(val)
                    newReg.setModName(regModName)
                    addr = newReg.getAddr()
                    if addr != '' :
                        modifyModName(newReg, addr)
                    
                
                elif line.find('Address') != -1 :
                    addr = addrLine(val)
                    newReg.setAddr(addr)
                    modifyModName(newReg, addr)
                
                elif line.find('Size')    != -1 :
                    size = sizeLine(val)
                    #newReg.setSize(size)
                
                elif line.find('Title')   != -1 :
                    title = titleLine(val)
                    newReg.setFunc(title)
                
                elif line.find('Access') != -1 :
                    access = accessLine(val)
                    newReg.setAccess(access)
                
                elif line.find('Mask') != -1  or line.find('mask') != -1:
                    mask, maskHigh, maskLow = maskLine(val)
                    newReg.setMask(mask)
                    newReg.setMaskHigh(maskHigh)
                    newReg.setMaskLow(maskLow)
                    newBitField.setMask(mask)
                    newBitField.setMaskHigh(maskHigh)
                    newBitField.setMaskLow(maskLow)
                
                elif line.find('notes') != -1 or line.find('Notes') != -1 :
                    notes = notesLine(input, newReg)
                    newBitField.setDescription(notes)
                    bitFieldLst.append(newBitField)
                    newReg.setDescription(notes)
                    newReg.addBitField(newBitField)
                    regLst.append(newReg)
    
    #### end read file ######################
    
    return regLst
    
def nestedLine(input, newReg, newBitField) :
    
    notes = '     '
    for line in input :        
        if not line:
            return 
        globals()["__line"] += 1
        if len(line.rstrip().lstrip()) == 0 :
            continue    

        cl = re.match(r'Mask|mask|Value\s*=|notes|Notes+\s*=', line)    
        if cl : 
            val = line.split('=')[1].rstrip().lstrip()
            if line.find('Mask') != -1 or line.find('mask') != -1:
                mask, maskHigh, maskLow = maskLine(val)
                newBitField.setMask(mask)
                newBitField.setMaskHigh(maskHigh)
                newBitField.setMaskLow(maskLow)
            
            elif line.find('Value')    != -1 :
                notes += replaceRDLTags(line.replace('Title =',''))
            
            elif line.find('notes') != -1 or line.find('Notes') != -1 :
                notes += notesLine(input, newReg)
                newBitField.setDescription(notes)
                return
    

def classLine(val) :
    
    module = val.split('/')
    if len(module) > 1 :
        moduleName = module[1]
    else :
        moduleName = module[0]
    
    if len(module) > 2 :
        suff = module[2]
        if suff.find("64") != -1 :
            suff = "_64Meg" 
            moduleName += suff

    #print (moduleName)
    return moduleName
    
     

def addrLine(val) :

    addrLst = val.split('\'')
    regSize = addrLst[0]
    binHex = addrLst[1][0]
    addrVal = addrLst[1][1:].replace('_','').strip()
    if binHex == 'b' :
        addrVal = int(addrVal,2)
    else :
        addrVal = int(addrVal,16)
    
    addrVal = addrVal & 0x7fffff

    return addrVal


def modifyModName(reg, addrVal) :

    fpgaInstn = fpgaClass()
    fpgaName = fpgaInstn.getName()
    
    #print (fpgaName, reg.getName(), addrVal)
    
    if fpgaName.find("DPIN96_BI")     != -1 :
        modifyBIName(reg, addrVal)
    elif fpgaName.find("DPIN96_VMC")  != -1 :
        modifyVMCName(fpgaName,reg, addrVal)
    elif fpgaName.find("DPIN96_OMNI") != -1 :
        modifyOMNIName(reg, addrVal)
    elif fpgaName.find("DPIN96_IC")   != -1 :
        modifyICName(fpgaName, reg, addrVal)
    #else :
    #    print ("FPGA did not find:", fpgaName)
        
def modifyBIName(reg, addrVal) :
    
    if ( addrVal > 0x1fff) :
        print ("BI address range violation:", reg.getName())
    else :
        reg.setModName("BI")

def modifyVMCName(fpgaName, reg, addrVal) :

    suf = ""
    if fpgaName.find("32") != -1 :
        suf = "_32meg" 

    if ( addrVal > 0x7fff) :
        print ("VMC address range violation:", reg.getName())
    else :
        reg.setModName("VMC" + suf)
        

def modifyOMNIName(reg, addrVal) :
    
    if ( addrVal <= 0x08ffff) :
        reg.setModName("OMNIL")
    elif ( addrVal >= 0x400000 and addrVal <= 0x480000) :
        reg.setModName("OMNIH")
    else :
        print ("OMNI address range violation:", reg.getName())
        

def modifyICName(fpgaName, reg, addrVal) :
        
    suf = ""
    name = reg.getModName()
    
    if fpgaName.find("32") != -1 :
        suf = "_32meg" 
        
    if ( addrVal <= 0x0500) :
        name = "ICSys"
    elif ( addrVal >= 0x20000  and addrVal <= 0x3fffc) :
        name = "ICVPM"
    elif ( addrVal >= 0x200000 and addrVal <= 0x200fff) :
        name = "ICHA"
    elif ( addrVal >= 0x300000 and addrVal <= 0x30ffff) :
        name = "ICEPP"
    elif ( addrVal >= 0x400000 and addrVal <= 0x400fff) :
        name = "ICHB"
    elif ( addrVal >= 0x500000 and addrVal <= 0x500fff) :
        name = "ICHC"
    else :
        print ("IC address range violation:", reg.getName())
    
    reg.setModName(name + suf)
        
        
def sizeLine(val) :

    regSize = val
    return regSize
    

def titleLine(val) :

    regDesription = val
    return val
    
def accessLine(val) :

    return val

def maskLine(val) :

    retStr = ''
    retHigh = 0
    retLow = 0
    if val.find('0x') != -1 :
        new = val.replace("_", "")
        new = new.replace("0x", "")
        new = new.split("/")[0]
        str = bin( int(new,16)).replace("0b","")
        retStr = '[%d' %(len(str) - 1) + ':0]'
        retHigh = len(str) - 1
    elif val.find('\'h') != -1 :
        retHigh = int(val.replace("\'h",""),16)
        str = bin(int(val.replace("\'h",""),16)).replace("0b","")
        retStr = '[%d' %(len(str) - 1) + ':0]'
        retHigh = len(str) - 1
    else :
        val = val.replace("[","")
        val = val.replace("]","")
        lst = val.split(":")
        high = int(lst[0])
        if high > 31 :
            high = 31
        highStr = "%d" %high
        retHigh = high
        if len(lst) > 1 :
            low =  int(lst[1])
            if low > 31 :
                low = 31
            lowStr = ':' + "%d" %low
            retLow = low
        else :
            lowStr = ''
        retStr = '[' + highStr + lowStr + ']'
    return retStr, retHigh, retLow
    
def notesLine(input, reg) :

    notes = ''
    for line in input :
        fin = line.strip()
        if fin == 'end' or fin == 'End' :
            break

        notes += replaceRDLTags(line).replace("|","")
        cl = re.match(r'Bit\s+HW-Name\s+', line)    
        if cl :
            mask = reg.getMask()
            maskH = reg.getMaskHigh()
            maskL = reg.getMaskLow()
            bitFieldLine(input, reg)
   
    return notes
    
    
def bitFieldLine(input, reg) :

    cycleCount = reg.getMaskHigh() - reg.getMaskLow() + 1
    currCycle = 0
    newBitField = None
    for line in input :
        fin = line.strip()
        if fin == ''  :
            break
        
        if line[0].isdigit() or line[1].isdigit() : 
            line = line.expandtabs(1)
            lst = line.lstrip().rstrip().split()
        else :
            if newBitField != None :
                dscrpt = newBitField.getDescription()
                newBitField.setDescription(dscrpt + replaceRDLTags(line))
            continue

        mask = lst[0].split('..')
        if len(lst) == 1 :
            fieldName = 'NoName'
        else :
            fieldName = lst[1]
        fieldDscrptn = ' '.join(lst[2:])
        if len(mask) == 1 :
            maskHigh = int(mask[0])
            maskLow = maskHigh
            mask = '[%d:%d]' %(maskHigh,maskLow)
        else :
            maskHigh = int(mask[0])
            maskLow = int(mask[1])
            mask = '[%d:%d]' %(maskHigh,maskLow)
        
        if mask == reg.getMask() :
            continue
        newBitField = bitFieldClass()
        newBitField.setName(fieldName)
        newBitField.setDescription(replaceRDLTags(line))
        newBitField.setMask(mask)
        newBitField.setMaskHigh(maskHigh)
        newBitField.setMaskLow(maskLow)
        
        reg.addBitField(newBitField)
        
        currCycle += 1
        if currCycle == cycleCount :
            break


def replaceRDLTags(line):

    # replacement of "&" -> "&amp;" is mandatory
    # "&" is a special simbol for XML and XML parser core dumps 
    # if "&" is in a processing XML file
    line = line.replace("&", "&amp;")
    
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
    try:
        line = bytes(line,"ASCII").decode("utf-8")
    except:
        line = line.encode("ASCII","replace").decode("utf-8")
        line = line.replace("?",'"')
    
    return line

def fillModule(regLst) :
    
    fpgaInstn = fpgaClass()
    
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
    
        

def writeFPGA(output):

    fpgaInstn = fpgaClass()
    name  = fpgaInstn.getName()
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
    print (line)
    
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
       
    str = 'Address'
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
    
    regName = reg.getName()
    line = '%d: ' %regNum + ' ' + regName
    writeFile(indent, output, line)
    print (line)
    
    line = reg.getDescription()
    writeFile(indent, output, line)
        
    line = '<BitField>'
    writeFile(indent, output, line)
    
    line = '|BIT FIELD |R/W |RESET |DESCRIPTION |'
    writeFile(indent, output, line)
    
    access = reg.getAccess()
    if access == '' :
        access = "RW"

    lst = reg.getLst()
    for bF in lst :
        # do not output bit field if it describe whole register
        # and there are other bit fields
        bfName = bF.getName()
        bfMask = bF.getMask()
        if regName == bfName and len(lst) > 1:
            continue
        
        writeBitField(bF, access, output)
                
    line = '</BitField>'
    writeFile(indent, output, line)
    line = ''
    writeFile(indent, output, line)
    line = '</Register>'
    writeFile(indent, output, line)
    line = ''
    writeFile(indent, output, line)
                        
# end write register
            
def writeBitField(bF, access, output):
    
    indent = 4
    notes = bF.getDescription()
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


#//////////////////////// main     
if __name__ == "__main__":
    """Main entry."""

    handleMain(sys.argv[1:])
