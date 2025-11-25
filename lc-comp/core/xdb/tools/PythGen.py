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

import sys, getopt, traceback, string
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
__logFile = "PythGenLog.txt"
__instrXML = ""

__barDeviceLst = [] # [__deviceName,...]
__deviceName = ""
__moduleName = ""
__prefixName = ""
__moduleFound = 0

__barFiles = []

__isError = False
__isWarning = False

__offset = 0
__suffix = ""

# Exception classes.
class InvalidValueError(ValueError):
    """Exception class for handling invalid values."""

    def __init__(self, reason):
        self.args = 'File "%s", line %d, %s' \
        %(__file, __line, reason)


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

    globals()["__file"] = inputFile
    
    # Open input and output files.
    openFiles(inputFile, outputFile)

def printHelp():
    """Print help message."""

    sys.stderr.write(
        """
        PythGen [--help] [--version] --input <file> --output <file>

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
        sys.stderr.write("PythGen log file open error.")
    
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
        sys.stdout.write("Python file is not created.\n")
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
        sys.exit(1)
        

def processInstrument(elem, output):
    
    name = elem.getAttribute("name")
    
    barLst = elem.getElementsByTagName('bar')
    if len(barLst) == 0 :
        writeError('Tag "bar" is not found in "%s" file.' %__file)
        sys.exit(1)
    
    for bar in barLst :
        processBar(bar, output, name)
                        
    
def processBar(node, output, instrName):
    
    barName = node.getAttribute("name")
    print ("Bar name = ", barName)
    
    globals()["__barDeviceLst"] = []
    
    includeLst = node.getElementsByTagName('include')
    if len(includeLst) == 0 :
        writeWarning('\tTag "include" is not found for "%s" bar .' %name)
    else:
        str = "class " + barName + " :" 
        indent = 0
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
            
            globals()["__offset"] = offsetLst[i]
            globals()["__suffix"] = suffixLst[i]
            processInclude(file, output, instrName, barName, module, isNested)
    
    
    
def processInclude(file, output, instrName, barName, module, isNested):
    
    print ("\tInclude file = ", file, "\tInclude module = ", module)
    
    globals()["__moduleName"]  = module
    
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
    traverse(xmlFile, output, level, isNested)
    if __moduleFound == 0:
        str = 'Bar "%s" file "%s" - module "%s" is not found' %(barName, file, __moduleName)
        writeError(str)
        
    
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
                            str = "class " + __deviceName
                            str += " : #" + __moduleName
                            writeFile(4, output, str)
                        else :
                            writeFile(0, output, " ")
                            str = "#class " + __deviceName + " : #" + __moduleName
                            writeFile(8, output, str)
                        processModule(cnode, output, level, "no")
                        return
            if str.find("fpga") != -1 :
                globals()["__deviceName"] = cnode.getAttribute("name")                
                if __barDeviceLst.count(__deviceName) == 0 :
                    __barDeviceLst.append(__deviceName)
            traverse(cnode, output, level + 1, isNested)
    
        
def processModule(node, output, level, dupAddr):
    
    if node != None :
        for cnode in  node.childNodes:
            str = cnode.nodeName
            if str.find("register") != -1 and str.find("register_") == -1:
                dupAddr = processRegister(cnode, output, level)
            elif(cnode.nodeName == "bit_field"):
                processBitField(cnode, output, level, dupAddr)
            processModule(cnode, output, level+1, dupAddr)
    
        
        
def processRegister(reg_node, output, level):
    """ Process the register definition. """
    indent = 8

    dupAddr = reg_node.getAttribute("dupaddr")
    
    if (dupAddr == "") :
        dupAddr = "no"
    
    addr = reg_node.childNodes[1].firstChild.nodeValue.strip()
    regName = reg_node.getAttribute("name") + __suffix    
        
    globals()["__registerName"] = regName

    if (dupAddr == "no") :
        str = "# Definitions for " + __moduleName
        if __prefixName :
            str +=  "_" +  __prefixName
        str += "::" + __registerName
        writeFile(indent, output,  str)
    
        addrOffset = int(addr ,16) + __offset
        str = __registerName + " = %#x" %addrOffset
        writeFile(indent, output,  str)
    
    optTags = getRegResources(reg_node)

    if (dupAddr == "yes") :
        return dupAddr
    
    for attrName, val in optTags.items() :
        if attrName != "size" :
            str = "%s_%s" % (__registerName, attrName.upper()) + ' = '
            if val != "" :
                try:
                    d = int(val,16)
                    if not isDecStr(val) :
                        val = '0x0' + val
                    str +=  val
                except:
                    try:
                        d = float(val)
                        str +=  val
                    except:
                        str += '"%s"' %val
                
                writeFile(indent, output, str)

    return dupAddr
    
        
def getRegResources(node):
    
    optTags = {}
    for child in node.childNodes:
        if child.nodeType == child.ELEMENT_NODE :
            tagName = child.tagName   
            if tagName == "register_description":
                optTags = child.attributes 
    return optTags    
    
    
def getOptionalField(node):
    """ Find optional colums tag and return their values. """
    
    mandatFiled = ["controlbits","bit_mask","bit_access","field_description"]
    optField = {} # [fieldName:[type,value],...]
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


def getBitMask(node):
    
    retStr = "   "
    for child in node.childNodes:
        if child.nodeType == child.ELEMENT_NODE :
            if child.nodeName == "bit_mask" :
                str = child.nodeValue
                mask = child.childNodes[0]
                if mask.nodeType == mask.TEXT_NODE :
                    retStr = mask.nodeValue.strip()
                            
    return retStr[2:]
    
def processBitField(field_node, output, level, dupAddr):
    """ Process the bit field definition. """
    
    indent = 8
    optField = {}
    optField = getOptionalField(field_node)
    
    name = field_node.getAttribute("name").strip(" ")
    
    bit_field = getBitMask(field_node)
    
    if (dupAddr == "yes") :
        return
    
    str = "%s_%s = %s" %(__registerName,name, hex(int(bit_field,16)).strip("L") )
    writeFile(indent, output,  str)
    
    state = 0
    low = 0
    high = 0
    position = 0
    # the next three line reverse the string so the "for" loop will
    # get the characters in the right order
    rchars = list(bit_field)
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
        str = "%s_%s_OFFSET" % (__registerName, name) + " = %d" %low
        writeFile(indent, output, str)
    else:
        str = "%s_%s_OFFSET" % (__registerName, name) + " = %d" %low
        writeFile(indent, output, str)        
    

    for key, lst in optField.items() :    
        # output optional fields
        type = lst[0]
        val = lst[1]
        tmp = "%s_%s_%s" % (__registerName, name,key.upper())
        if type == "string" :
            if val != "" and val != "-" :
                if key == "RANGE":
                    str = tmp
                    first = 1
                    str += ' = ('
                    for lstVal in lst[1:]:
                        if first != 1:
                            str += ', '
                        first = 0
                        str += '"%s"' %lstVal
                    str += ')'
                else:
                    str =  tmp + ' = "%s"' %val
                writeFile(indent, output, str)       
        else :
            if val != "" and val != "-" :
                str = tmp + " = %s" %val        
                writeFile(indent, output, str)
            if key == "LSB" and len(lst) > 2:
                str = tmp + "_arr = "
                first = 1
                str += '('
                for lstVal in lst[1:]:
                    if first != 1:
                        str += ', '
                    first = 0
                    str += '%s' %lstVal
                str += ')'
                writeFile(indent, output, str)
                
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
