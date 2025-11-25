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

import sys, getopt, traceback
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
__logFile = "VerGenLog.txt"
__instrXML = ""

__instrumentName = ""
__barName = ""
__deviceName = ""
__moduleName = ""
__moduleFound = 0

_barRegField = {} # {barName:{regName:[listOfBitFields]},...)
__regField   = {} # {regName:[listOfBitFields],...) for each bar
__fieldList  = {} # field list for each register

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
    logFd.write("Error: ")
    logFd.write(reason + "\n")
    globals()["__isError"] = True    
    
def writeWarning(reason):

    logFd = open(__logFile, 'a')
    logFd.write("Warning: ")
    logFd.write(reason + "\n")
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
        VerGen [--help] [--version] --input <file> --output <file>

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
    except Exception as err:
        sys.stderr.write("""
        Input file "%s" has error:
        %s\n""" %(inputFile, str(err)))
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
        sys.stderr.write("VerGen log file open error.")
    
    # Process input and output files.
    try:
        processFiles(__instrXML, output)        
    except Exception as err:
        writeError("Script error during generation:\n%s" % (str(err))) 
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
        sys.stdout.write("\tDefinition file is not created.\n")
        sys.exit(1)
    else :
        if size > 0 :
           printlog()
        os.remove(__logFile)
        sys.stdout.write("\t%s file is created.\n" %outputFile)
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
    
    globals()["__instrumentName"]  = name
    
    globals()["__barRegField"] = {}
        
    barLst = elem.getElementsByTagName('bar')
    if len(barLst) == 0 :
        writeError('Tag "bar" is not found in "%s" file.' %__file)
        system.exit(1)
    
    for bar in barLst :
        processBar(bar, output, name)
        
    
def processBar(node, output, instrName):
    
    name = node.getAttribute("name")
    print ("Bar name = ", name)
    
    globals()["__barName"]  = name
    __moduleName = ""
        
    globals()["__regField"] = {}
    __regField = {}
    __barRegField[name] = __regField
    
    
        
    includeLst = node.getElementsByTagName('include')
    if len(includeLst) == 0 :
        writeError('\t\tTag "include" is not found for "%s" bar .' %name)
    else:    
        for include in includeLst :
            processInclude(include, output, instrName, name)
    
    
def processInclude(node, output, instrName, barName):
    
    file = node.getAttribute("file")
    if file == "":
        writeError('For instrument "%s" bar name="%s" "file" tag is  not specified.' %(instrName, barName) )   
        return
        
    module = node.getAttribute("module")
    
    suffix = node.getAttribute("suffix")
    offset = node.getAttribute("offset")
    if offset :
        try:
            offset = int(offset,0)
        except:
            writeWarning('bar "%s", file "%s", module "%s" - "%s" offset error.' \
                %(barName,file,module,offset))
    else:
        offset = 0
    
    if module == "" :
        writeError('For instrument "%s" bar name="%s" "module" tag is  not specified.' %(instrName, barName) )   
        return
        
    print ("\tInclude File = ", file, "\tModule = ", module)
    
    globals()["__moduleName"]  = module
    globals()["__suffix"] = suffix
    globals()["__offset"] = offset
        
    # use minidom to do xml parsing on the file from the command line
    if not file:
        writeError("For instrument %s bar name=%s file not specified.")        
    else:    
        try:
            xmlFile = minidom.parse(file)
        except IOError:
            writeError("File %s cannot be opened for reading." %file)    
        except Exception as err:
            sys.stderr.write("""
            Input file "%s" has error:
            %s\n""" %(file, err))
            sys.exit(1)

    globals()["__regField"] = {}
    globals()["__moduleFound"] = 0
    level = 1
    traverse(xmlFile, output, level)
    if __moduleFound == 0:
        str = 'Bar "%s" file "%s" - module "%s" is not found' %(barName, file, __moduleName)
        writeError(str)
    
    __barRegField[__barName] =  __regField
    
def traverse(node, output, level):
    """ Traverse the xml document tree looking for nodes named
    register and bit_field. When such nodes are found call the
    respective print routines. """
   
    moduleFound = 0   
    if(node != None):
        for cnode in  node.childNodes:
            str = cnode.nodeName
            if str.find("fpga") != -1:
                processFpga(cnode, output, level)
            if str.find("device") != -1:
                processFpga(cnode, output, level)
            if str.find("module") != -1 :
                if str.find("module_") == -1 :
                    modName = cnode.getAttribute("name")              
                    if __moduleName == modName :
                        globals()["__moduleFound"] = 1
                        str = "\n//--------------------------------------------------\n"    
                        str += "// " + __instrumentName + " / " + __barName + " / " + __moduleName
                        writeFile(0, output, str)
                        processModule(cnode, output, level, "no")
                        return
            traverse(cnode, output, level + 1)
    

def processFpga(mod_node, output, level):
    """ Process the fpga definition. """
    
    module = mod_node.childNodes[1].firstChild.nodeValue.strip()
    globals()["__deviceName"] = mod_node.getAttribute("name")
    
    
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
    indent = 0

    dupAddr = reg_node.getAttribute("dupaddr")
    
    if (dupAddr == "") :
        dupAddr = "no"
    
    if (dupAddr == "no") :
        addr = reg_node.childNodes[1].firstChild.nodeValue.strip()
        
        if addr.find("0x") != -1 :
            addr = addr[2:]
        addrOffset = int(addr ,16) + __offset
    
    
        name = reg_node.getAttribute("name") + __suffix
        alt_fpga = reg_node.getAttribute("altfpga")
        globals()["__registerName"] = name
    
        #str = __barName + "_" + __deviceName + "_" + name
        str = __barName + "_" + alt_fpga + "_" + name
        writeFile(indent, output, "\n// Register definition")
        writeFile(indent, output, "`define %s 13'h%x" % (str, addrOffset))
    
    globals()["__fieldList"] = {}
    
    return dupAddr
    

def getOptionalField(node):
    """ Find optional colums tag and return their values. """
    
    mandatFiled = ["controlbits","bit_mask","bit_access","field_description"]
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
                    optField[name] = val                        
        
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
    
    optField = {}
    optField = getOptionalField(field_node)
    
    name = field_node.getAttribute("name").strip(" ")
    
    bit_field = getBitMask(field_node)    
    
    if (dupAddr == "yes") :
        return
    
    indent = 0
    writeFile(indent, output, "// BitField definition")
    
    __fieldList[name] = bit_field
    __regField[__registerName] = __fieldList
    
    for key, regFldDic in __barRegField.items():
        if __barName == key :
            continue
        isFound = False
        if __registerName in regFldDic:
            fldLst = regFldDic[__registerName]
            for fld, fldBits in fldLst.items() :
                if name == fld :
                    if fldBits != bit_field :
                        str = '"%s" register "%s" field "%s" other BitField value than in "%s" device' %(__barName, __registerName, name, key) 
                        writeError(str)
                    isFound = True
                    break
            if not isFound :
                str = '"%s" register "%s" field "%s": is not found in "%s" device' %(__barName, __registerName, name, key) 
                writeError(str)
        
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
        writeFile(indent, output, "`define %s_%s %d" % (__registerName, name, low))
    else:
        writeFile(indent, output, "`define %s_%s_LO %d" % (__registerName,name, low))
        writeFile(indent, output, "`define %s_%s_HI %d" % (__registerName,name, high))
        writeFile(indent, output, "`define %s_%s_SZ %d" % (__registerName,name, length))
    
    for key, val in optField.items() :    
        tmp = ""        
        if key != "RESET" :
            continue
        if val != "-" :        
            try:
                tmp = "`define %s_%s_%s " % ( __registerName,name, "RST")
                str = tmp + "%d'h%X" % (length, int(val,16) )
                writeFile(indent, output, str)
            except:
                try:
                    tmp = "`define %s_%s_%s " % (__registerName,name, "RST")
                    str = tmp + "%e" % float(val)
                    writeFile(indent, output, str)
                except:
                    tmp = "`define %s_%s_%s " % (__registerName,name, "RST")
                    str = tmp + '"%s"' %  val 
                    writeFile(indent, output, str)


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
