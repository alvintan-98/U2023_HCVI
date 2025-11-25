#!/usr/bin/python3

""" Read register information from XML file and generate .v file."""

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

import sys, getopt, traceback,  string
import os, xml.dom
from xml.dom import minidom
from xml.dom import Node

# Private names.
__version = "1.0b"
__date = "$Date:$"
__file = ""
__line = 0

__registerName = ""
__bitfield = 0
#__traceFile = "PythonStackCallLog.txt"
__traceFile = "/dev/null"
__logFile = "CppGenLog.txt"
__instrXML = ""

__barDeviceLst = [] # [__deviceName,...]
__deviceName = ""
__moduleName = ""
__prefixName = ""
__moduleFound = 0

__offset = 0
__suffix = ""

__regTable  = {} # {regName:resources,...)
__regMemory  = {} # {regName:memory description,...)
__regBitCtrl  = {} # {regName:bit control,...)
__regTableBar = {} # {xmlFile:__regTable,...)

__isError = False
__isWarning = False


# Exception classes.
class InvalidValueError(ValueError):
    """Exception class for handling invalid values."""

    def __init__(self, reason):
        self.args = 'File "%s", line %d, %s' \
        %(__file, __line, reason)


def writelog(reason):

    logFd = open(__logFile, 'a')
    logFd.write(reason +"\n")
    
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

    globals()["__file"] = inputFile
    
    # Open input and output files.
    openFiles(inputFile, outputFile)

def printHelp():
    """Print help message."""

    sys.stderr.write(
        """
        CppGen [--help] [--version] --input <file> --output <file>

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
        __instrXML = minidom.parse(inputFile)        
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
    try:
        output = open(outputFile, "w")
    except IOError:
        sys.stderr.write("""
        Output file "%s" cannot be opened for writing.
        \n""" %outputFile)
        sys.exit(1)

    try:
        logFd = open(__logFile, 'w')
    except:
        sys.stderr.write("CppGen log file open error.")
    
    # Process input and output files.
    try:
        processFiles(__instrXML, output)
    except:
        writeError("Script error during generation.") 
        traceback.print_exc(file=open(__traceFile,"w"))
 
    # Close input and output files.
    try:
        closeFiles(__instrXML, output)
    except:
        sys.stderr.write("Close files I/O error.\n") 
    
    size = os.path.getsize(__logFile)    
    if __isError or __isWarning:
        printlog()
        os.remove(outputFile)
        sys.stdout.write("Header file is not created.\n")
        sys.exit(1)
    else :
        if size > 0 :
           printlog()
        os.remove(__logFile)
        sys.stdout.write("%s file is created.\n" %outputFile)
        sys.exit(0)
    

def closeFiles(input, output):
    """Close input and output files.

    Keyword arguments:
        input  -- Input file handle.
        output -- Output file handle.
    """

    input.unlink()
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
        writeError('Tag "instrument" is not found in "%s" file.' %__file)
        system.exit(1)


def processInstrument(elem, output):
    
    name = elem.getAttribute("name")
    print ("Instrument", name)
    


    str = '#if !defined(_%s_H_)' %name 
    indent = 0
    writeFile(indent, output, str)
    str = '#define _%s_H_\n' %name 
    writeFile(indent, output, str)
    
    str = """#include "testerbus/xdb/RegTypes.h"

namespace LTXC {"""
    writeFile(indent, output, str)
    
    str = "  namespace " + name + " {"
    #indent += 2
    writeFile(indent, output, str)
    
    barLst = elem.getElementsByTagName('bar')
    if len(barLst) == 0 :
        writeError('Tag "bar" is not found in "%s" file.' %__file)
        system.exit(1)
    
    for bar in barLst :
        processBar(bar, output, name)
                    
    
    str = "} // namespace " + name 
    indent = 2
    writeFile(indent, output, str)
    
    str = "} // namespace LTXC"
    indent = 0
    writeFile(indent, output, str)
    

    str = '\n#endif   // end of file'
    writeFile(indent, output, str)
    
def processBar(node, output, instrName):
    
    barName = node.getAttribute("name")
    print ("\tBar name = ", barName)
    
    globals()["__regTableBar"] = {}
    globals()["__regMemory"] = {}
    globals()["__regBitCtrl"] = {}
    globals()["__barDeviceLst"] = []
    
    includeLst = node.getElementsByTagName('include')
    if len(includeLst) == 0 :
        writeWarning('\t\tTag "include" is not found for "%s" bar .' %barName)
    else:
        str = "namespace " + barName + " {"
        indent = 4
        writeFile(indent, output, str)
        
        fileLst = []
        moduleLst = []
        suffixLst = []
        offsetLst = []
        for include in includeLst :
            file = include.getAttribute("file")
            fileLst.append(file)
            module = include.getAttribute("module")
            moduleLst.append(module)
            suffix = include.getAttribute("suffix")
            suffixLst.append(suffix)
            offset = include.getAttribute("offset")
            if offset :
                try:
                    offset = int(offset,0)
                except:
                    writeWarning('bar "%s", file "%s", module "%s" - "%s" offset error.' \
                        %(barName,file,module,offset))
            else:
                offset = 0
            offsetLst.append(offset)
        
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
        for file in fileLst:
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
                
            globals()["__offset"] = offsetLst[i]
            globals()["__suffix"] = suffixLst[i]
            processInclude(file, output, instrName, barName, module, isNested)
    
        installRegTableDevice(output, __barDeviceLst)
        
        str = "} // namespace " + barName
        writeFile(indent, output, str)
    
def processInclude(file, output, instrName, barName, module, isNested):
    
    str = '\t\tInclude file = %s \tInclude module = %s ' %(file,module)
    if __suffix :
        str += 'suffix = %s' %__suffix
    print (str)
    
    globals()["__moduleName"]  = module
        
    # use minidom to do xml parsing on the file from the command line
    if not file:
        writeWarning('For instrument "%s" bar name="%s" file not specified.' %(instrName, barName) )   
        return     
    else:    
        try:
            xmlFile = minidom.parse(file)
        except:
            str = 'XML parsing error for "%s" file.\n' %file
            writeWarning(str)    
            return                
    
    globals()["__regTable"] = {}
    
    globals()["__moduleFound"] = 0
    level = 1
    traverse(xmlFile, output, level, isNested)
    
    if __moduleFound == 1:
        if isNested == "L" or isNested == "N" :
            str = "// End Module " + module
            writeFile(8, output, str)
            installRegTable(output, module)
            globals()["__regTableBar"] = {}
            globals()["__regMemory"] = {}
            globals()["__regBitCtrl"] = {}
        else :
            str = "// End Module " + module
            indent = 6
            writeFile(indent, output, str)
    else :
        str = 'Bar "%s" file "%s" - module "%s" is not found' %(barName, file, __moduleName)
        writeError(str)


def installRegTableDevice(output, deviceNameLst) :
    
    str = """
#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {\n"""
    writeFile(0, output, str)
    
    for deviceName in deviceNameLst :
        str = deviceName + '::installRegTable(tbl);\n'
        writeFile(8, output, str)
    
    str = '      }\n#endif // INSTALL_REGTABLE'
    writeFile(0, output, str)
    

def installRegTable(output, module) :
    indent = 0
    
    str = '#ifdef INSTALL_REGTABLE'
    writeFile(indent, output, str )
    str = 'void installRegTable(XDB::RegisterTable *tbl) {'
    indent = 8
    writeFile(indent, output, str )
    
    str = 'XDB::RegisterTable &myRegs = tbl->addLevel("' + __deviceName + '");'
    indent += 4
    writeFile(indent, output, str )    
    
    for module, regTbl in __regTableBar.items() :
        str = '// Module %s' %module
        writeFile(indent, output, str)
        indent = 12
        regNameSortList = regTbl.keys()
        for reg in sorted(regNameSortList) :
            val = regTbl[reg]
            if reg.find("Install_Comment") != -1 :
                str = val
                writeFile(indent, output, str)
            else :
                mask = bitMaskNoR( __regBitCtrl[reg])
                str = 'myRegs.add(new XDB::RegisterInfo("%s", %s, %s, %#x)' %(reg,reg, val, mask)
                
                if reg in __regMemory :
                    str += ','					
                    str += memHydrant(indent+10,reg)
                
                bWE = bitControl( reg, __regBitCtrl[reg], indent + 15)
                if bWE != "" :
                    str += ",\n" + " "*(indent + 10) + ' new XDB::RWBitControl('                    
                    str += "\n" + bWE
                    
                str += ');'
                indent = 12
                writeFile(indent, output, str)
            
    indent = 0
    writeFile(indent, output, "        }")    
    str = '#endif // INSTALL_REGTABLE'
    writeFile(indent, output, str)
    
    str = "} // End " + __deviceName
    writeFile(6, output, str)          
    
def memHydrant(indent,reg) :

    memDesc = __regMemory[reg]
    tmp = '\n' + ' '*indent + ' new XDB::MemHydrant('
    tmp += memDesc["depth"] + ','
    tmp += memDesc["pointer"] + ','
    tmp += memDesc["pointer"] + '_' +  memDesc["field"] + ')'
    
    return tmp    
    

def bitMaskNoR(regBitCtrl) :
    
    # [bitAcc, mask, bitLst]
    
    mask = 0
    for bitField in regBitCtrl :
        for fieldName, field in bitField.items() :
            access = field[0]
            if checkAccess(access) or access == "RW" :
                mask += int(field[1],16)
            
    return  mask


def checkAccess(access) :

    ret = False
    checkRW = ("RC", "RS", "W", "WE")
    for rw in checkRW :
        if access == rw :
            ret = True
            break
    
    return ret


def bitControl(regName, regBitCtrl, indent) :

    bitLst = 0
    mask = 0
    delta =  " "*indent
    str = ""
    isWrite = False
    
    printLine = 0
    for bitField in regBitCtrl :
        for fieldName, field in bitField.items() :
            access = field[0]
            if checkAccess(access) :
                printLine += 1
                
    if printLine == 0 :
        return ""

    currLine = 0
    for bitField in regBitCtrl :
        for fieldName, field in bitField.items() :
            access = field[0]
            if checkAccess(access) :
                currLine += 1
                ctrlBits = field[2]
                str += delta + '"%s", static_cast<unsigned int>(%s_%s),' %(access, regName,fieldName)
                if access == "WE" :
                    if len(ctrlBits) > 0 :
                        mask = maskFromCol(ctrlBits)
                        str += ' static_cast<unsigned int>(%s)' %( mask)
                    else :
                        if (fieldName[-3:] == "_WE") :
                            str += ' static_cast<unsigned int>(%s_%s)' %(regName, fieldName[:-3])
                        else :
                            str += ' static_cast<unsigned int>(%s_%s)' %(regName, fieldName)
                else :
                    str += ' static_cast<unsigned int>(%s_%s)' %(regName, fieldName)
                if currLine != printLine:
                    str += ',\n' 
                else :
                    str += ', static_cast<const char*>(0))'
        
    return  str
    

def maskFromCol(str) :
    
    bitStr = "0"*32    
    bitLst = str.split(",")
    for lst in bitLst :
        posLst = lst.split(":")
        posLst[0] = posLst[0].strip(" ")
        if len(posLst) > 1 :
            posLst[1] = posLst[1].strip(" ")
            if posLst[1] > posLst[0] :
                low  = 31 - int(posLst[1])
                high = 31 - int(posLst[0]) + 1
            else :
                low  = 31 - int(posLst[0])
                high = 31 - int(posLst[1]) + 1
        else :
            low  = 31 - int(posLst[0])
            high = 31 - int(posLst[0]) + 1
        inStr = "1"*(high  - low)
        bitStr =  bitStr[:low] + inStr + bitStr[high:]

    return hex(int(bitStr,2))




def traverse(node, output, level, isNested):
    """ Traverse the xml document tree looking for nodes named
    register and bit_field. When such nodes are found call the
    respective print routines. """
   
    moduleFound = 0   
    if(node != None):
        for cnode in  node.childNodes:
            str = cnode.nodeName
            if str.find("module") != -1 :
                if str.find("module_") == -1 :                    
                    modName = cnode.getAttribute("name")
                    globals()["__prefixName"] = cnode.getAttribute("prefix")
                    if __moduleName == modName :
                        globals()["__moduleFound"] = 1
                        if isNested == "N" or isNested == "F":
                            str = "namespace " + __deviceName + " { "
                            str += "\n     // Begin Module " + __moduleName
                        else :
                            str = "// Begin Module " + __moduleName
                        writeFile(6, output, str)
                        processModule(cnode, output, level)
                        __regTableBar[__moduleName + __suffix] = __regTable
                        return
            if str.find("fpga") != -1 :
                globals()["__deviceName"] = cnode.getAttribute("name")
                globals()["__prefixeName"] = cnode.getAttribute("prefix")
                if __barDeviceLst.count(__deviceName) == 0 :
                    __barDeviceLst.append(__deviceName)
            traverse(cnode, output, level + 1, isNested)
    
    
def processModule(node, output, level):
    
    for cnode in  node.childNodes:
        str = cnode.nodeName
        if str.find("register") != -1 :
            dupAddr = cnode.getAttribute("dupaddr")
            if (dupAddr == "yes") :
                continue
            regName = cnode.getAttribute("name") + __suffix
            globals()["__registerName"] = regName
            getRegister(cnode, regName, output, level)
    
 
def getRegister(reg_node, regName,  output, level): 
    
    regField = []
    addr = ""
    optTags = {}
    isOk = True
    
    for cnode in  reg_node.childNodes:
        if cnode.nodeType == cnode.ELEMENT_NODE :
            str = cnode.nodeName
            if str.find("address") != -1:
                addr = getData(cnode.firstChild)
                addr = addr[2:]
            elif str.find("register_description") != -1:
                optTags = getRegResources(cnode)
                if isOk :
                  processRegister(regName, addr, optTags, output)
                  isOk = False
            elif str.find("memory") != -1 :
                getRegMemory(cnode)
            elif str.find("bit_field") != -1 :
                rwCntrl = getBitField(cnode, output)
                regField.append(rwCntrl)
            elif str.find("format") != -1 :
                pass
            else :
                writeError('Register wrong tag sequence - "%s"\n' %str)
                return
    __regBitCtrl[regName] = regField
    

def processRegister(regName, addr, optTags, output):
    """ Process the register definition. """
    
    indent = 8        
            
    str = "// Definitions for " + __moduleName
    if __prefixName :
        str +=  "_" +  __prefixName
    str += "::" + __registerName
    writeFile(indent, output,  str)
    addrOffset = int(addr ,16) + __offset
    str = "constexpr  XDB::REG_ADDR_TYPE " + __registerName + " = %#x;" %addrOffset
    writeFile(indent, output,  str)
    
    for attrName, val in optTags.items() :
        if attrName != "size" :
            str = "constexpr  " + __registerName + "_" + attrName + " = " + val
            tmp = ""            
            if val != "" :
                try:
                    d = int(val,16)
                    if not isDecStr(val) :
                        val = '0x0' + val
                    tmp = 'constexpr   int '
                    str = tmp + " %s_%s" % (__registerName, attrName.upper()) + ' = %s;' %val
                except:
                    try:
                        d = float(val)
                        tmp = 'constexpr   double '
                        str = tmp + " %s_%s" % (__registerName, attrName.upper()) + ' = %s;' %val
                    except:
                        #tmp = 'const char * '
                        tmp = 'XDB__REG_STRING_TYPE '
                        str = tmp + " %s_%s" % (__registerName, attrName.upper()) + ' = "%s";' %val
                
                writeFile(indent, output, str)
  
    
def getRegResources(node):
    
    optTags = {}
    resources = node.getAttribute("resources")
    if resources:
        __regTable[__registerName] = '"' + resources + '"'
    else:
        __regTable[__registerName] = 0
    optTags = node.attributes

    return optTags


def getRegMemory(node):
    """ Process the register memory. """
        
    memDesc = {}
    checkTags = ('depth', 'pointer', 'field')    
    for attr in checkTags :
        val = node.getAttribute(attr)
        if (attr == 'pointer'): val += __suffix
        memDesc[attr] = val
                
    __regMemory[__registerName] = memDesc
    

def getBitField(node,  output): 
    
    if node != None : 
        bitField = {}
        bitLst = ""
        optField = getOptionalField(node)
        name = node.getAttribute("name").strip(" ")
        for cnode in  node.childNodes:
            if cnode.nodeType == cnode.ELEMENT_NODE :
                str = cnode.nodeName
                if str.find("controlbits") != -1:
                    bitLst = getData(cnode.firstChild)
                elif str.find("bit_mask") != -1:
                    mask = getData(cnode.firstChild)[2:]
                elif str.find("bit_access") != -1 :
                    bitAcc = getData(cnode.firstChild)
                elif str.find("param") != -1 :
                    continue
                elif str.find("field_description") != -1 :
                    continue
                else :
                    writeError('BitFileld wrong tag sequence - "%s"\n' %str)
                    return       
              
        processBitField(name, mask, bitAcc, optField, output)   
        bitField[name] = [bitAcc, mask, bitLst]
        
        return bitField


def processBitField(name, mask, bitAcc, optField, output):
    """ Process the bit field definition. """
    indent = 8
    
    
    str = "constexpr   XDB::REG_MASK_TYPE %s_%s = 0x%x;" %(__registerName,name, int(mask,16))
    writeFile(indent, output,  str)

    state = 0
    low = 0
    high = 0
    position = 0
    # the next three line reverse the string so the "for" loop will
    # get the characters in the right order
    rchars = list(mask)
    rchars.reverse()
    rchars = ''.join(rchars)
    for c in rchars:
        n = int(c,16)
        for i in range(1,5):
            if ((n % 2) ^ state):
                if (not state):
                    low = position
                else:
                    high = position
                state = not state
            n = n >> 1
            position += 1
    if (high == 0):
        high = position
    
    high -= 1
    length = high - low + 1
    
    if (low == high):
        str = "`define %s %d" % (name,low)
        str = "constexpr   int %s_%s_OFFSET" % (__registerName, name) + " = %d;" %low
        writeFile(indent, output, str)
    else:
        str = "constexpr   int %s_%s_OFFSET" % (__registerName, name) + " = %d;" %low
        writeFile(indent, output, str)   

    for key, lst in optField.items() :    
        # output optional fields
        type = lst[0]
        val = lst[1]
        tmp = "%s_%s_%s" % (__registerName, name,key.upper())
        if type == "string" :
            if val != "" and val != "-" :
                str = 'XDB__REG_STRING_TYPE ' + tmp
                if key == "RANGE":
                    first = 1
                    str += '[] = {'
                    for lstVal in lst[1:]:
                        if first != 1:
                            str += ', '
                        first = 0
                        str += '"%s"' %lstVal
                    str += ', 0'
                    str += '};'
                else:
                    str += ' = "%s";' %val
                writeFile(indent, output, str)
        elif type == "int" :
            str = 'constexpr   int ' + tmp + ' = "%s";' %val
            writeFile(indent, output, str)       
        elif type == "hex" :
            str = 'constexpr   int ' + tmp + ' = %s;' %val
            writeFile(indent, output, str)       
        else :
            if val != "" and val != "-" :
                str = 'constexpr   double ' + tmp + ' = %s;' %val
                writeFile(indent, output, str)
            str = 'constexpr   double ' + tmp + '_arr'
            if len(lst) > 2:
                first = 1;
                str += '[] = {'
                for lstVal in lst[1:]:
                    if first != 1:
                        str += ', '
                    first = 0
                    str += lstVal
                str += '};'
                writeFile(indent, output, str)

def getOptionalField(node):
    """ Find optional colums tag and return their values. """
    
    mandatFiled = ["bit_mask","bit_access","field_description", "controlbits"]
    optField = {} # [fieldName:value,...]
    for child in node.childNodes:
        if child.nodeType == child.ELEMENT_NODE :
            tagName = child.tagName            
            found = 0
            for tmp in mandatFiled :
                if tmp == tagName :
                    found = 1
                    break
            if found == 0 :
                name = child.getAttribute("name")  
                rst = child.childNodes[0]
                if rst.nodeType == rst.TEXT_NODE :
                    val = rst.nodeValue.strip()
                    valSpl = val.splitlines()
                    typeVal = child.getAttribute("type").strip(" ")
                    for fieldVal in valSpl:
                        try:
                            optField[name].append(fieldVal.strip())
                        except:
                            optField[name] = [typeVal,fieldVal.strip()]
        
    return optField

def getData(node) :
          
    if node.nodeType == node.TEXT_NODE :
        str = node.data.strip()
        if str :
            return str
        else :
            return None
    else :
        return None
    

    
def isDecStr(str):
    
    if str == "" :
        return False
        
    for c in str :
        if c not in string.digits :
            return False
    
    return True
            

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


if __name__ == "__main__":
    """Main entry."""

    handleMain(sys.argv[1:])
