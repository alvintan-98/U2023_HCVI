#!/usr/bin/python3

""" Read register information from XML file and generate .xml and .htm files."""

#####################################################################
#
# defGen - Reads the register information found in the XML
#          register definition file and generate a verilog
#          defines file. This is expected to be used in
#          conjunction with RegGen.py so that the spec
#          which is written in .doc format can be the source
#          of both the XML file and the xx_defines.v file
#          used for simulation and synthesis
#
#
#####################################################################

# Import modules.

import sys, getopt, traceback, shutil
import os, stat, xml.dom
from xml.dom import minidom
from xml.dom import Node

# Private names.
__version = "1.0b"
__date = "$Date:$"
__inputFile = ""
__line = 0


__registerName = ""
__bitfield = 0
__traceFile = "PythonStackCallLog.txt"
#__traceFile = "/dev/null"

__logFile = "HtmGenLog.txt"

__instrumentName = ""
__barDeviceLst = [] # [__deviceName,...]
__deviceName = ""
__moduleName      = "" # current module name
__prefixName = ""
__moduleFound = 0


__startBar = 0
__modOutput = None

__barDir = {} # {barName:__barFiles,...}
__barName = ""
__barFiles = []

__isError = False
__isWarning = False

###############################################
__fileRegByName = {} # {regName:addr,...}
__fileRegByAddr = {} # {addr:regName,...}
__barRegByName =  {} # {regName:addr,...}
__barRegByAddr =  {} # {addr:regName,...}
__instRegByName = {} # {regName:addr,...}
__instRegByAddr = {} # {addr:regName,...}

__htmpath     = ""
__htmDir      = ""

__moduleLst   = [] # device module list

__moduleDesc        = "" # current module desription
__modAllReg         = {} # {__moduleName:__regList,...}
__instAllRegByName  = {} # {__moduleName: {regName:addr},...}
__instAllRegByAddr  = {} # {__moduleName: {addr:[regName],...},...}
__regList           = [] # register list in module

__regInfo     = {} # {optional_column_header:listOfOptionalColumns,...}
                   # { 1:[], 2:["Reset"], 3:["Reset","LSB"] }


# Exception classes.
class InvalidValueError(ValueError):
    """Exception class for handling invalid values."""

    def __init__(self, reason):
        self.args = 'File "%s", line %d, %s' \
        %(__inputFile, __line, reason)

def writelog(reason):

    logFd = open(__logFile, 'a')
    logFd.write(reason + "\n")
    
def writeError(reason):

    logFd = open(__logFile, 'a')
    logFd.write('Error: ' + reason + "\n")
    globals()["__isError"] = True

def writeWarning(reason):

    logFd = open(__logFile, 'a')
    logFd.write('Warning: ' + reason + "\n")
    globals()["__isWarning"] = True    

def printlog():

    logFd = open(__logFile, 'r')
    print (logFd.read())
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
            argv, "hvri:o:",
            ["help", "version", "reset", "input=", "output="])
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
        HtmGen [--help] [--version] --input <file> --output <file>

        [ -h | --help ]                  - Prints this help message
        [ -v | --version ]               - Prints the version number
        [ -i <file> | --input <file> ]   - Specifies input filename
        [ -o <file> | --output <file> ]  - Specifies output filename
""")

def printVersion():
    """Print version information."""

    sys.stderr.write(
        """
        regGen version: %s date: %s
        """ %(__version, __date))

def openFiles(inputFile, outputFile):
    """Open input and output files.

    Keyword arguments:
        inputFile  -- Name of input file.
        outputFile -- Name of output file.
    """

    # use minidom to do xml parsing on the file from the command line
    if not inputFile:
        sys.stderr.write("""
        Input file not specified.
        \n""")
        sys.exit(1);
    try:
        globals()["__inputFile"] = inputFile
        globals()["__xslOutFile"]  = inputFile + ".xsl"
        try:
            input = minidom.parse(inputFile)
        except:
            sys.stderr.write('\t"%s" is wrong XML file.\n' %inputFile)
            sys.exit(1)
            
    except IOError:
        sys.stderr.write("""
        Input file "%s" cannot be opened for reading.
        \n""" %inputFile)
        sys.exit(1)

    # Try to open output file.
    if not outputFile:
        sys.stderr.write("""
        Output file not specified.
        \n""")
        sys.exit(1);
        
    output = open("/dev/null", "w")  
        
    try:
        globals()["__htmpath"] = outputFile
        try:
            dirMode = os.access(__htmpath, os.F_OK)
        except:
            sys.stderr.write("Access error for %s \n" %__htmpath);
            
        if dirMode == False :
            os.mkdir(__htmpath)
        else:
            dirMode = os.access(__htmpath, os.W_OK)
            if dirMode == 0 :
                sys.stderr.write("Write protection for %s \n" %htmpath);
    except IOError:
        sys.stderr.write("""
        Output file "%s" cannot be opened for writing.
        \n""" %outputFile)
        sys.exit(1)

    try:
        logFd = open(__logFile, 'w')
    except:
        sys.stderr.write("HtmGen log file open error.")
    
    # Process input and output files.
    try:        
        processFiles(input, output)        
    except:
        writeError("Script error during generation.") 
        traceback.print_exc(file=open(__traceFile,"w"))

    # Close input and output files.
    try:
        closeFiles(input, output)
    except:
        sys.stderr.write("Close files I/O error.\n") 
        
    size = os.path.getsize(__logFile)    
    if __isError or __isWarning:
        printlog()
        fileLst =  os.listdir(__htmpath)
        #for tmp in fileLst :
        #    os.remove(outputFile + "/" + tmp)
        #os.rmdir(outputFile)
        sys.stdout.write("HTM files are not created.\n")
        sys.exit(1)
    else :
        if size > 0 :
           printlog()
        os.remove(__logFile)
        sys.stdout.write('HTM files "%s" directory is created.\n' %outputFile)
        sys.exit(0)
    

def closeFiles(input, output):
    """Close input and output files.

    Keyword arguments:
        input  -- Input file handle.
        output -- Output file handle.
    """

    output.close()


def processFiles(input, output):
    """Process input and output files.

    Keyword arguments:
        input  -- Input file handle.
        output -- Output file handle.
    """

    instrLst = input.getElementsByTagName('instrument')
        
    if len(instrLst) > 0 :
        for instr in instrLst :    
            processInstrument(instr, output)
    else:
        writeError('Tag "instrument" is not found in "%s" file.' %__inputFile)
        sys.exit(1)
        

def processInstrument(elem, output):
    
    instrName = elem.getAttribute("name")
    
    barLst = elem.getElementsByTagName('bar')
    if len(barLst) == 0 :
        writeError('Tag "bar" is not found in "%s" file.' %__inputFile)
        sys.exit(1)
    
    globals()["__instrumentName"]    = instrName
    globals()["__instRegByName"]     = {}
    globals()["__instRegByAddr"]     = {}
    globals()["__instAllRegByName"]  = {} 
    globals()["__instAllRegByAddr"]  = {} 

        
    contentFile = __htmpath + "/" +"Content.htm"
    try:
        outputContent = open(contentFile, "w")         
    except:
        sys.stderr.write("I/O error %s.\n" %contentFile);
    
    htmContentHeader(outputContent)
    for bar in barLst :
        barName = bar.getAttribute("name")
        print ("Bar name = ", barName)
        
        sysCom = "rm -rf  " + os.getcwd() + "/" + __htmpath + "/" + barName
        os.system(sysCom)

        processBar(bar, output, instrName, barName)
        
        #htmContent(__modAllReg, outputContent, "./" + barName + "/", barName)
        htmContent(__modAllReg, outputContent,  barName + "/", barName)
    
    htmContentFooter( outputContent)
    ####################################
    
    ltxcrdbCopy(__htmpath)
    writeDummy(__htmpath)    
    
    indexFile = __htmpath + "/" +"index.htm"
    try:
        outputIndex = open(indexFile, "w")         
    except:
        sys.stderr.write("I/O error %s.\n" %indexFile);
    writeHtmIndex(outputIndex, "")
    ####################################
                
                
def processBar(node, output, instrName, barName):
        
    globals()["__barName"] = barName
    globals()["__barDeviceLst"] = []
    globals()["__modAllReg"] = {}
    globals()["__barRegByName"] =  {}
    globals()["__barRegByAddr"] =  {}
    
    globals()["__regList"] = []
    globals()["__fileRegByName"] = {}
    globals()["__fileRegByAddr"] = {}
        
    includeLst = node.getElementsByTagName('include')
    
    if len(includeLst) == 0 :
        writeWarning('\tTag "include" is not found for "%s" bar .' %name)
    else:    
        fileLst = []
        moduleLst = []
        module_file = {} # {module:[file,...],...}
        for include in includeLst :
            file = include.getAttribute("file")
            module = include.getAttribute("module")
            try :
                lst = module_file[module]
                if ( lst.count(file) > 0) :
                    #str = 'For file "%s" module "%s" has been processed.' %(file, module) 
                    #writeWarning( str )   
                    continue      
                else :
                   lst.append(file)
            except :
                lst = [file]
                module_file[module] = lst
            
            fileLst.append(file)
            moduleLst.append(module)

        size = len(fileLst)
        fileReverse = []
        for i in range(size) :
             fileReverse.append(fileLst[size - i - 1])
        
        for file in fileLst :
            fNum = fileLst.count(file)
            if fNum > 1 :
                minPos = fileLst.index(file)
                maxPos = size - fileReverse.index(file) - 1
                for i in range(maxPos - minPos + 1) :
                    if file != fileLst[i + minPos] :
                        str = 'File "%s" is included in the middle of "%s" includes' %( fileLst[i + minPos], file)
                        writeError(str)
                        sys.exit(1)
                        
        i = -1
        size = len(fileLst) - 1
        oldFile = ""
        for file in fileLst :
            i += 1
            if file == "":
                str = 'For instrument "%s" bar name="%s" "file" tag is  not specified.' %(instrName, barName)
                writeWarning(str)   
                continue
            
            module = moduleLst[i]
            if module == "" :
                str = 'For instrument "%s" bar name="%s" file "%s" "module" tag is  not specified.' %(instrName, barName, file) 
                writeWarning( str )   
                continue
            isNested = "N"
            if file != oldFile :
                oldFile = file 
                if i < size :
                    if file == fileLst[i + 1] :
                        isNested = "F" # first file
                    else:
                        isNested = "N" # unique file
                else :                                
                    isNested = "N" # unique file 
            else :
                if i < size :
                    if file == fileLst[i + 1] :
                        isNested = "M" # middle file
                    else:
                        isNested = "L" # last file
                else :
                    isNested = "L"     # last file
            
            processInclude(file, output, instrName, barName, module, isNested)
    
        #########################

        barPath = __htmpath + "/" + barName + "/"
        newModLst = []
        for module in moduleLst :
            if (module != "" and (newModLst.count(module) == 0) ):
                newModLst.append(module)
        
        for module in newModLst :
            if module != "" :
                modF = open(barPath + module + "/" + module + ".xml", "a")
                str = '</module_description>'
                writeFile(6, modF, str)
                str = '</module>'
                writeFile(4, modF, str)
                modF.close()
                    
        
def processInclude(file, output, instrName, barName, module, isNested):
    
    print ("\tInclude file = ", file, "\tInclude module = ", module)
    
    globals()["__moduleName"]  = module
    globals()["__regList"] = []
            
    # use minidom to do xml parsing on the file from the command line
    if not file:
        writeWarning("For instrument %s bar name=%s file not specified.")
        return
    else:    
        try:
            xmlFile = minidom.parse(file)
        except:
            str = ' I/O error for "%s" file.\n' %file
            writeWarning(str)    
            return 
                
    globals()["__moduleFound"] = 0
    level = 1
    __htmDir = __htmpath + "/" + barName
    
    try:
        dirMode = os.access(__htmDir, os.F_OK)
    except:
        sys.stderr.write("Access error for %s \n" %__htmDir);
        sys.exit(1)
        
    if dirMode == False :
        os.mkdir(__htmDir)
    else:
        dirMode = os.access(__htmDir, os.W_OK)
        if dirMode == 0 :
            sys.stderr.write("Write protection for %s \n" %htmDir);
            
    __htmDir = __htmpath + "/" + barName + "/" + module
    try:
        dirMode = os.access(__htmDir, os.F_OK)
    except:
        sys.stderr.write("Access error for %s \n" %__htmDir);
        sys.exit(1)
        
    if dirMode == False :
        os.mkdir(__htmDir)
    else:
        dirMode = os.access(__htmDir, os.W_OK)
        if dirMode == 0 :
            sys.stderr.write("Write protection for %s \n" %htmDir);
    
    globals()["__htmDir"] = __htmDir
    traverse(xmlFile, output, level, isNested)
    if __moduleFound == 0:
        str = 'Bar "%s" file "%s" - module "%s" is not found' %(barName, file, __moduleName)
        writeError(str)    
        

def traverse(node, output, level, isNested):
    """ Traverse the xml document tree looking for nodes named
    register and bit_field. When such nodes are found call the
    respective print routines. """
    
    if(node != None):
         for cnode in  node.childNodes:
             str = cnode.nodeName  
             if str.find("fpga") != -1:
                 processFpga(cnode, output)
             if str.find("device") != -1:
                 processFpga(cnode, output)
             if str.find("module") != -1 :
                 modName = cnode.getAttribute("name")
                 globals()["__prefixName"] = cnode.getAttribute("prefix")
                 if __moduleName == modName :   
                     globals()["__moduleFound"] = 1 
                     modFile = __htmDir + "/%s.xml" %modName    
                     
                     try:
                        isExist =  os.access(modFile,os.F_OK)
                        modOutput = open(modFile, "a")
                        globals()["__modOutput"] = modOutput
                     except:
                         writeError("I/O error %s.\n" %modFile)
                         return
                     if (isExist == False) :
                        modSetup(cnode,modOutput, modName)
                     processModule(cnode, modOutput, modName)
                     modOutput.close()
                    
             traverse(cnode, output, level+1, isNested)


def processFpga(mod_node, output):
    """ Process the fpga definition. """
    
    globals()["__deviceName"] = mod_node.getAttribute("name")
    
    globals()["__moduleLst"] = []
    
    if __barDeviceLst.count(__deviceName) == 0 :
        __barDeviceLst.append(__deviceName)
    
    #str = 'Device "%s" processing:' %__deviceName
             
                
def modSetup(node,modOutput, modName):

    __moduleLst.append(modName)
    globals()["__moduleName"] = modName
    __modAllReg[modName] = []
    __instAllRegByName[__moduleName] = {} 
    __instAllRegByAddr[__moduleName] = {} 
    
            
    str = """<?xml version="1.0"?>
<?xml-stylesheet href="LTXCRDB.xsl" type="text/xsl"?>"""
    writeFile(0, modOutput, str)
    
    str = '<module name="%s">' %modName
    writeFile(4, modOutput, str)
        
    str = '<module_description>'
    writeFile(6, modOutput, str)

    #####################################################
    
                
def processModule(node, modOutput, modName):
    if node != None :
        for cnode in  node.childNodes:
            str = getTag(cnode)
            if str :
                if str.find("module_description") != -1 :
                    moduleDescription(cnode, modOutput)
                elif str.find("register") != -1 and str.find("register_") == -1:
                    processRegister(cnode)
                else :
                    writeError("Wrong tag sequence\n")
                    return
        
        
    regLstFile = __htmDir + "/RegisterList.xsl"
    try:
        outputRegLst = open(regLstFile, "w")         
    except:
        sys.stderr.write("I/O error %s.\n" %regLstFile);

    RegListXsl(outputRegLst, "")
    outputRegLst.close()
    
    regLstFile = __htmDir + "/RegListByName.xml"
    try:
        outputRegLst = open(regLstFile, "w")         
    except:
        sys.stderr.write("I/O error %s.\n" %regLstFile);

    
    
    #writeRegByNameFile(outputRegLst, __fileRegByName)
    writeRegByNameFile(outputRegLst, __instAllRegByName[modName])
    
    outputRegLst.close()
            
    regLstFile = __htmDir + "/RegListByAddr.xml"
    try:
        outputRegLst = open(regLstFile, "w")         
    except:
        sys.stderr.write("I/O error %s.\n" %regLstFile);
    
    writeRegByAddrFile(outputRegLst,__instAllRegByAddr[modName])
    #writeRegByAddrFile(outputRegLst, __fileRegByAddr)
    
    outputRegLst.close()
    
    ltxcrdbCopy(__htmDir)
    
    writeDummy(__htmDir)
    

def moduleDescription(node, modOutput):
    """ Process the module description. """
    
    intend = 4
        
    str =  getData(node.firstChild)
    str = str.replace("&", "&amp;")
    str = str.replace("<", "&lt;")
    str = str.replace(">", "&gt;")
    
    intend += 2
    writeFile(intend, modOutput, str)
    

def processRegister(reg_node):
    """ Process the register definition. """
    
    
    regName = reg_node.getAttribute("name")
    
    if (regName == "TEST") :
        print (__moduleName, regName)
    cnt = __regList.count(regName)
    if cnt > 0 :
        if (regName == "TEST") :
            print (regName, cnt)
        return
    
    
    globals()["__registerName"] = regName
    __regList.append(regName)
    
    dupAddr = reg_node.getAttribute("dupaddr")
    if (dupAddr == "") :
        dupAddr = "no"
    
    regFile = __htmDir + "/%s.xml" %regName
    try:
        regOutput = open(regFile, "w")         
    except:
        writeError("I/O error %s.\n" %regFile)
        return
    
    ###### header ######
    str = """<?xml version="1.0"?>
<?xml-stylesheet href="LTXCRDB.xsl" type="text/xsl"?>"""
    writeFile(0, regOutput, str)
    
    str = '<register name="%s">' %regName
    writeFile(2, regOutput, str)
    ###### header ######
        
    if reg_node != None :
        outSegPage(regOutput)
        for cnode in  reg_node.childNodes:
            str = getTag(cnode)
            if str :                
                if str.find("register_description") != -1 :
                    regsize = getRegDesc(cnode, regOutput)
                elif str.find("address") != -1 :
                    getRegAddr(cnode.firstChild, regOutput, regName, dupAddr)
                elif str.find("memory") != -1 :
                    getRegMemory(cnode,regOutput)
                elif str.find("bit_field") != -1 :
                    processBitField(cnode, regOutput, regsize)
                elif str.find("format") != -1 :
                    processFormat(cnode, regOutput)
                else :
                    writeError("Wrong tag sequence\n")
                    return
 
    str = '</register>'
    writeFile(2, regOutput, str)
    
    regOutput.close()
    
    
def outSegPage(regOutput) :
    str = '<segment>'
    intend = 4
    writeFile(intend, regOutput, str)
    
    str = __barName
    intend += 2
    writeFile(intend, regOutput, str)
    
    str = '</segment>'
    intend -= 2
    writeFile(intend, regOutput, str)
    
    str = '<page>'
    intend = 4
    writeFile(intend, regOutput, str)
    
    str = __moduleName
    intend += 2
    writeFile(intend, regOutput, str)
    
    str = '</page>'
    intend -= 2
    writeFile(intend, regOutput, str)
    
    
def getRegDesc(node,regOutput):

    resVal = node.getAttribute("resources")
    if resVal :
        intend = 4
        writeFile(4, regOutput, '<resource_mask>')
        writeFile(6, regOutput,  resVal)
        writeFile(4, regOutput, '</resource_mask>')
        
    sizeVal = node.getAttribute("size")
    if sizeVal == "" :
        sizeVal = "32"
    writeFile(4, regOutput, '<size>')
    writeFile(6, regOutput,  sizeVal)
    writeFile(4, regOutput, '</size>')
    sizeInt = int(sizeVal)
        
    writeFile(4, regOutput, '<register_description>')
    
    str =  getData(node.firstChild)
    if str:
        str = str.replace("&", "&amp;")
        str = str.replace("<", "&lt;")
        str = str.replace(">", "&gt;")
    
    writeFile(6, regOutput, str)
    writeFile(4, regOutput, '</register_description>')
    return sizeInt-1

def getRegMemory(node,regOutput):

    str = '<memory '
    checkTags = ('depth', 'pointer', 'field')    
    for attr in checkTags :
        val = node.getAttribute(attr)
        str += '%s="%s" ' %(attr, val)
    str += '>'
        
    intend = 4
    writeFile(intend, regOutput, str)
    writeFile(intend, regOutput, "</memory>")


def getRegAddr(node, regOutput, regName, dupAddr):

    reg_addr = getData(node)
    #reg_addr = hex(int(reg_addr,16))
    reg_addr = int(reg_addr,16)
    str = '<address>'
    
    intend = 4
    writeFile(intend, regOutput, str)
    intend += 2
    str = '0x%X' %reg_addr
    if (dupAddr == "yes") :
        str += '  Register address duplicates some other address. See register table.'
    writeFile(intend, regOutput, str )
    
    str = '</address>'
    intend -= 2
    writeFile(intend, regOutput, str)
    
    __fileRegByName[regName]  = reg_addr
    __barRegByName[regName]   = reg_addr
    __instRegByName[regName]  = reg_addr
    __fileRegByAddr[reg_addr] = regName
    __barRegByAddr[reg_addr]  = regName
    __instRegByAddr[reg_addr] = regName
    
    lst = []
    regDic = __instAllRegByName[__moduleName] # {regName:[reg_addr,...],...}
    try :
        lst = regDic[regName]
        lst.append(reg_addr)
    except:
        lst.append(reg_addr)
    
    regDic[regName] = lst
    __instAllRegByName[__moduleName] = regDic
    
    lst = []
    regDic = __instAllRegByAddr[__moduleName]  # {reg_addr:[regName,...],...}
    try :
        lst = regDic[reg_addr]
        lst.append(regName) 
    except:
        lst.append(regName)
        
    regDic[reg_addr] = lst
    __instAllRegByAddr[__moduleName] = regDic
 

def processFormat(field_node, regOutput):
    
    name = field_node.getAttribute("name").strip(" ")
    if (name != "") :
        str = '<format name="%s">' %(name)
        intend = 4
        writeFile(intend, regOutput, str)
        
        str = '</format>'
        intend = 4
        writeFile(intend, regOutput, str)

     
def processBitField(field_node, regOutput, regsize):
    
    name = field_node.getAttribute("name").strip(" ")
    
    colVal = field_node.getAttribute("column").strip(" ")
    
    str = '<bit_field name="%s" column="%s">' %(name,colVal)
    intend = 4
    writeFile(intend, regOutput, str)
    
    if field_node != None :
        for cnode in  field_node.childNodes:
            str = getTag(cnode)
            if str :
                if str.find("controlbits") != -1 :
                    continue
                elif str.find("bit_mask") != -1 :
                    getBitMask(cnode.firstChild, regOutput, regsize)
                elif str.find("bitrange") != -1 :
                    getBitRange(cnode.firstChild, regOutput)
                elif str.find("bit_access") != -1 :
                    getBitAccess(cnode.firstChild, regOutput)
                elif str.find("param") != -1 :
                    getParam(cnode, regOutput)
                elif str.find("field_description") != -1 :
                    fieldDesc(cnode, regOutput)
                else :
                    writeError("Wrong tag sequence\n")
                    return
    
    str = '</bit_field>'
    intend = 4
    writeFile(intend, regOutput, str)
    
def getBitMask(node,regOutput,regsize) :    

    str = '<bit_mask>'
    intend = 6
    writeFile(intend, regOutput, str)
    
    str = getData(node)
    intend += 2
    writeFile(intend, regOutput, str)
    
    mask = str[2:]
    
    str = '</bit_mask>'
    intend = 6
    writeFile(intend, regOutput, str)
    
    ######## bit range calculation ########
    
    maskLen = len(mask)
    
    intBit = int(mask,16)
    hexBit = hex(intBit)
    binBit = bin(intBit)[2:]    
    binLen = len(binBit)
    
    lStrip = mask.lstrip("0")
    lLen = len(lStrip)
    posF = (maskLen - lLen)*4
    
    rStrip = mask.rstrip("0")
    rLen = len(rStrip)
    posL = rLen*4
    
    remF = binLen % 4
    if remF != 0 :
        remF = 4 - remF
    posF += remF     
    
    bStrip = binBit.rstrip("0")
    brLen = len(bStrip)
    posL = posF + brLen - 1
    
    posF = regsize - posF
    posL = regsize - posL
    
    str = '<bitrange>'
    intend = 6
    writeFile(intend, regOutput, str)
    
    str = '%s:%s' %(posF,posL)
    intend += 2
    writeFile(intend, regOutput, str)
    
    str = '</bitrange>'
    intend = 6
    writeFile(intend, regOutput, str)


def getBitRange(node,regOutput):

    str = '<bitrange>'
    intend = 6
    writeFile(intend, regOutput, str)
    
    str = getData(node).strip("[], ")
    intend += 2
    writeFile(intend, regOutput, str)
    
    str = '</bitrange>'
    intend = 6
    writeFile(intend, regOutput, str)


def getBitAccess(node,regOutput) :    

    str = '<bit_access>'
    intend = 6
    writeFile(intend, regOutput, str)
    
    str = getData(node)
    intend += 2
    writeFile(intend, regOutput, str)
    
    str = '</bit_access>'
    intend -= 2
    writeFile(intend, regOutput, str)          


def getParam(node,regOutput) :    

    str = '<param '
    
    nameVal = node.getAttribute("name")
    str += 'name="%s">' %nameVal
    intend = 6
    writeFile(intend, regOutput, str)

    str = getData(node.firstChild)
    intend += 2
    writeFile(intend, regOutput, str)
    
    str = '</param>' 
    intend -= 2
    writeFile(intend, regOutput, str)

def fieldDesc(node,regOutput):

    str = '<field_description>'
    intend = 6
    writeFile(intend, regOutput, str)
    
    str =  getData(node.firstChild)    
    if str != None :
        str = str.replace("&", "&amp;")
        str = str.replace("<", "&lt;")
        str = str.replace(">", "&gt;")
    intend += 2
    writeFile(intend, regOutput, str)
    str = '</field_description>'
    intend -= 2
    writeFile(intend, regOutput, str)


def ltxcrdbCopy(htmDir):    

    inpath = os.getcwd() + "/LTXCRDB.xsl"
    outpath = htmDir + "/LTXCRDB.xsl"
    try:
        shutil.copy(inpath , outpath)
        try:
            ## SPR 137045 need user+group write
            os.chmod(outpath, 0o664)
        except:
            sys.stderr.write("Error in chmod 664 %s.\n" %outpath);
            sys.exit(6)
    except:
        sys.stderr.write("Error copying LTXCRDB.xsl into %s.\n" %htmDir);
        sys.exit(1)


def writeDummy(htmDir):    

    output = open(htmDir + "/dummy.htm", "w")
    str = "<!-- Do not remove this file -->"
    writeFile(0, output, str)
    output.close()        
            
def writeContent(modAllReg, outputContent, name):

    htmContentHeader(outputContent)    
    htmContent(modAllReg, outputContent, "", name)
    htmContentFooter( outputContent)

                
def writeRegByNameFile(outputRegByName, regByName):

    xmlAllRegListHeader(outputRegByName)
    xmlAllRegListByName(outputRegByName, regByName)
    xmlAllRegListFooter(outputRegByName)


def writeRegByAddrFile(outputRegByAddr, regByAddr):

    xmlAllRegListHeader(outputRegByAddr)
    xmlAllRegListByAddr(outputRegByAddr, regByAddr)
    xmlAllRegListFooter(outputRegByAddr)     


def writeHtmIndex(output, barName):
    
    str = """<html>
  <FRAMESET cols="25%, 75%">    
    <FRAMESET rows="50%, 50%">"""
    writeFile(0, output, str)
    
    str = '<FRAME src="' + barName +'Content.htm" name="HIERARCHICAL" >'
    writeFile(6, output, str)
    
    str = '<FRAME src="" name="INDEX" >'
    writeFile(6, output, str)
    
    str = """    </FRAMESET>
    <FRAME src="" name="MAIN">
  </FRAMESET>

</html>
"""
    
    writeFile(0, output, str)
    output.close()
    

def htmContentHeader(output):
        
    str = """<style type="text/css">
  .treeview { padding: 0; clear: both; font-family: Arial, sans-serif; width: 100%; }
  .treeview * { font-size: 100.1%; }
  .treeview ul
  {
      overflow: visible; 
      //width: 100%; 
      margin: 0; padding: 0 0 1.5em 0;
      list-style-type: none;
  }
  .treeview ul ul { overflow: visible; width: auto; margin: 0 0 0 0; padding: 0 0 0 0.75em; }
  .treeview ul.l { border-left: 1px solid; margin-left: -1px; }
  .treeview li.hidden ul { display: none; }
  .treeview li { margin: 0; padding: 0; }
  .treeview li li { margin: 0 0 0 0.5em; 
      border-left: 1px dotted; 
      padding: 0; }
  .treeview li div { position: relative; height: 1.5em; min-height: 16px; //height: 1.3em; }
  .treeview li li div { 
      border-bottom: 
      1px dotted; }
  .treeview li p
  {
      position: absolute; z-index: 1; top: 0.8em; //top: 0.65em; left: 1.75em;
      width: 100%; margin: 0; 
      //border-bottom: 1px dashed; padding: 0;
  }
  .treeview a { padding: 0.1em 0.2em; white-space: nowrap; //height: 1px; }
  
  .treeview a.instLevel
  {
      position: absolute; top: 0.06em;
      margin-left: -1em; padding: 0; text-decoration: none;
  }
  .treeview a.segLevel
  {
      position: absolute; top: 0.06em;
      margin-left: -1em; padding: 0; text-decoration: none;
  }

  /* colors */
  .treeview li p,
  
  .treeview .instLevel
  { background: #ffffff; } <!-- items background  white    -->
  .treeview .segLevel
  { background: #ffffff; } <!-- items background  white    -->
  .treeview ul.l,
  .treeview li p,
  .treeview img.i
  { border-color: #ffffff; } <!-- underlines  white    -->
  .treeview ul li li,
  .treeview ul li li div
  { border-color: #000000; } <!-- tree lines items black    -->
  .treeview a,
  .treeview a.instLevel,
  .treeview a.instLevel:hover
  { color: #0000ff; } <!-- items blue    -->
  .treeview a:hover
  { color: #ff0000; } <!-- selected item red, 000000 - black-->
</style>
<script type="text/javascript">
  function UnHide( eThis ){
    if( eThis.innerHTML.charCodeAt(0) == 43 ){
      eThis.innerHTML = '&#45&#45;'
      eThis.parentNode.parentNode.parentNode.className = '';
    }else{
      eThis.innerHTML = '&#43;'
      eThis.parentNode.parentNode.parentNode.className = 'hidden';
    }
    return false;
  }
</script>
<div class="treeview">
  <font color=gray><h1 align=CENTER> HIERARCHICAL</h1></font>
<!--START COPY-->
  <ul>
    <li class="hidden">
      <div><p><a href="#" class="instLevel" onclick="UnHide(this)">&#43;</a>"""
    indent = 0
    writeFile(indent, output, str)
    
    #str = '<a href="#"'    
    #indent = 8
    #writeFile(indent, output, str)
    
    str = '<a href="#" onclick="parent.frames.INDEX.document.location=' + "'./dummy.htm';"
    str += "parent.frames.MAIN.document.location='./dummy.htm'" + '"'
    indent = 12
    writeFile(indent, output, str)
    
    str = ">" + __instrumentName + '</a></p></div>'
    indent = 10
    writeFile(indent, output, str)
    
    indent -=4
    str = '<ul>'
    writeFile(indent, output, str)
    
   
def htmContent( modAllReg, output, barName, devName):
    
    str = '<li class="hidden">'
    indent = 8
    writeFile(indent, output, str)
    
    str = '<div><p><a href="#" class="segLevel" onclick="UnHide(this)">&#43;</a>'
    indent += 2
    writeFile(indent, output, str)
    
    #str = '<a href="#" ' 
    indent += 2
    #writeFile(indent, output, str)
    
    str = '<a href="#" onclick="parent.frames.INDEX.document.location=' + "'./dummy.htm';" 
    str += "parent.frames.MAIN.document.location='./dummy.htm'" + '"'
    writeFile(indent, output, str)
    
    str = ">" + devName.upper() + '</a></p></div>'
    writeFile(indent, output, str)
    
    str = '<ul>'
    indent -= 2
    writeFile(indent, output, str)
        
    indent = 12
    oldindent = indent
    
    modNameSortList = sorted(modAllReg.keys())
    
    #for mod, regList in modAllReg.items() :
    ## output list by registe name sorting
    for mod  in modNameSortList :
        regList = modAllReg[mod]
        indent = oldindent
        
        #### Start module#########################
        str = '<li class="hidden">'        
        writeFile(indent, output, str)
        
        indent += 2
        writeFile(indent, output, '<div><p>')
        
        
        indent += 2
        # 43 --> '+'
        # 45 --> '-'
        src = '<a href="#" class="segLevel" onclick="UnHide(this)">&#43;</a>'
        writeFile(indent, output,src)
        
        barPlusMod = barName + mod
        str = '<a href="' + barPlusMod + '/' + mod + '.xml" target="MAIN" ' 
        #writeFile(indent, output,str)
        str += 'onclick="parent.frames.INDEX.document.location=' + "'" + barPlusMod + "/RegListByName.xml'" + '">' + mod + '</a>'
        writeFile(indent, output,str)
        
        indent -= 2
        writeFile(indent, output,'</p></div>')
        
        indentUl = indent
        writeFile(indent, output,'<ul>')        
        ### Start register##############
        for reg in regList :
            indent = indentUl
            indent += 2
            src = '<div><p>' + '<a href="' + barPlusMod + "/" + reg +'.xml" target="MAIN">' + reg +'</a></p></div>'
            writeFile(indent, output,src)
        #### End register ###############            
            
        indent = indentUl
        writeFile(indent, output, '</ul>')
        
        indent -= 2
        writeFile(indent, output,'</li>')   
        
    indent -= 2
    writeFile(indent, output, '</ul>')
    
    #### End module #################

def htmContentFooter( output):
    
    indent = 10
    #writeFile(indent, output, '</ul>')
    
    indent -= 2
    writeFile(indent, output, '</li>')
    
    indent = 6
    writeFile(indent, output, '</ul>')
        
    indent -= 2
    writeFile(indent, output,'</li>')   
    
    indent -= 2
    writeFile(indent, output,'</ul>')   
    
    str = '<!--END COPY-->'
    writeFile(0, output,str)   
    
    indent -= 2
    writeFile(indent, output,'</div>')   
        


def RegListXsl(output, barName):
    
    ####### main.htm file ########################            
    indent = 0
    str = """<?xml version="1.0"?>
<xsl:stylesheet version = '1.0'
     xmlns:xsl="http://www.w3.org/1999/XSL/Transform" >

<xsl:variable name="reg">
  <tr>
    <td>"""
    writeFile(indent, output, str)     
    
    indent = 6
    str = '<a href="' + barName + 'RegListByName.xml" target="INDEX">'
    writeFile(indent, output, str)
    
    indent += 2    
    str = '<b>REGISTER</b>'
    writeFile(indent, output, str)
    
    indent -= 2
    writeFile(indent, output, '</a>')
    
    indent -= 2
    writeFile(indent, output, '</td>')
  
    indent = 4
    writeFile(indent, output, '<td>')     
    
    indent += 2
    str = '<a href="' + barName + 'RegListByAddr.xml" target="INDEX">'
    writeFile(indent, output, str)
        
    indent += 2
    str = '<b>ADDRESS</b>'
    writeFile(indent, output, str)
    
    indent -= 2
    writeFile(indent, output, '</a>')
    
    indent -= 2
    writeFile(indent, output, '</td>')
  
    indent -= 2   
    str = '</tr>\n</xsl:variable>\n'
    writeFile(indent, output, str)

    str = """<xsl:template match="registerList">
<html>
  <body>
    <font color="gray"><h3 align="CENTER"> INDEX</h3></font>
    <table>
      <xsl:copy-of select="$reg" />
      <xsl:for-each select="register">
        <tr>
          <td>
            <a href="{@name}.xml" target="MAIN">
              <xsl:value-of select="@name"/>
            </a>
          </td>
          <td><xsl:value-of select="address" /></td>
       </tr>
      </xsl:for-each>
    </table>
  </body>
</html>
</xsl:template>

</xsl:stylesheet>"""

    writeFile(0, output, str)
    output.close()


def xmlAllRegListHeader(output):
                
    indent = 0
    str = '<?xml version="1.0"?>'
    writeFile(indent, output, str)
    
    str = '<?xml-stylesheet href="./' + 'RegisterList.xsl' + '" type="text/xsl"?>'
    writeFile(indent, output, str)
    
    indent = 2
    str = '<registerList>'
    writeFile(indent, output, str)


def xmlAllRegListFooter(output):
    indent = 2
    str = '</registerList>'
    writeFile(indent, output, str)


def xmlAllRegListByName(output,fileRegByName):    
                    
    regNameSortList = sorted(fileRegByName.keys())
            
    ## output list by registe name sorting
    for regName  in regNameSortList :
        regAddrLst = fileRegByName[regName]
        for regAddr in regAddrLst :    
            indent = 4
            str = '<register name="' + regName + '">'
            writeFile(indent, output, str)
            
            indent += 2
            str = '<address>'
            writeFile(indent, output, str)
            
            indent += 2
            writeFile(indent, output, hex(regAddr))
            
            indent -= 2
            str = '</address>'
            writeFile(indent, output, str)
            
            indent -= 2
            str = '</register>'
            writeFile(indent, output, str)



def xmlAllRegListByAddr(output, fileRegByAddr):
    
    ## fileRegByAddr is a {address:regName}
    
    regAddrSortList = sorted(fileRegByAddr.keys())
        
    ## output list by registe address sorting
    for regAddr  in regAddrSortList :
        regNameLst = fileRegByAddr[regAddr]
        for regName in regNameLst :
            indent = 4
            str = '<register name="' + regName + '">'
            writeFile(indent, output, str)
            
            indent += 2
            str = '<address>'
            writeFile(indent, output, str)
            
            str = hex(regAddr)
            indent += 2
            writeFile(indent, output, str)
            
            indent -= 2
            str = '</address>'
            writeFile(indent, output, str)
            
            indent -= 2
            str = '</register>'
            writeFile(indent, output, str)


#################################################

def prtNode(node,txt) :
          
    print (txt)
    str = node.nodeName
    if node.nodeType == node.ELEMENT_NODE :
        print ("\tTag:",  str)
    elif node.nodeType == node.TEXT_NODE :
        str = node.data.strip()
        if str :
            print ("\tData:|", str, "|")
        else :
            print ("\tData:||")
    else :
        print ("\tType:",  node.nodeType)


def getTag(node) :
          
    if node.nodeType == node.ELEMENT_NODE :
        return node.nodeName
    else :
        return None


def getData(node) :
          
    if node.nodeType == node.TEXT_NODE :
        str = node.data.strip()
        if str :
            return str
        else :
            return None
    else :
        return None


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

#################################################

if __name__ == "__main__":
    """Main entry."""

    handleMain(sys.argv[1:])
