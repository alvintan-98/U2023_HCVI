#!/usr/bin/python3

"""Read register information from TXT file and generate XML file."""

#####################################################################
#
# regGen - Reads the register information found in the hardware
#          specifications, written in Microsoft DOC format, but
#          converted to TXT format using Antiword, and generates
#          an XML file which is then used to generate the header
#          files used by the software engineers to develop instrument
#          drivers.
#
#####################################################################

# Import modules.
import sys, getopt, shutil, \
        os.path, subprocess, traceback, math, string, re
        

# Private names.
__version = "5.0a"
__date = "$Date:$"
__file = ""
__outputFile = ""
__line = 0

__fpga     = 0
__module   = 0
__register = 0
__memory   = 0
__bitfield = 0
__pass     = 0
__sim      = 0

__fpgaName = ""
__moduleName = ""
__registerName = ""
__addr_dict       = {}  ## {reg_name:[address,description],...}
__nameByAddr_dict = {}  ## {address:name,...}

__regNameSkipAlt = {} ## {reg_name:[skip test,alt Fpga],...}

__regtableheader = ('ADDRESS', 'NAME', 'FUNCTION', 'DO NOT TEST', 'ALT FPGA NAME')
#__regtableheader = ('ADDRESS', 'NAME', 'FUNCTION')

__bitfieldheader = ('BIT FIELD', 'R/W', 'RESET', 'DESCRIPTION')
__rwaccess = ('RW', 'RC', 'RS', 'W', 'WE', 'R')

__logFile = "RegGenLog.txt"
__traceFile = "PythonStackCallLog.txt"
#__traceFile = "/dev/null"

__xslOutFile = ""   # module and register template 

__regInfo     = {} # {optional_column_header:listOfOptionalColumns,...}
                   # { 1:[], 2:["Reset"], 3:["Reset","LSB"], 4:["Reset","RANGE","LSB"] }

__regMod      = {} # {__moduleName:[list_of_column_headers,...}

__modAllReg   = {} # {__moduleName:[list_of_registers,...}

__htmpath = ""
__docxInput = False

__isError = False
__isWarning = False

__dmdRdl = False
__bigBus = False

# Exception classes.
class InvalidValueError(ValueError):
    """Exception class for handling invalid values."""

    def __init__(self, reason):
        self.message = "Fatal Error: File %s, line %d: %s\n" \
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
            argv, "hvsdbi:o:t:x",
            ["help", "version", "sim", "reset", "input=", "output=", "htm=", "docx", "dmd", "big"])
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
    htmFile    = ""
    for opt, arg in opts:
        if opt in ("-h", "--help"):
            printHelp()
            sys.exit(0)
        elif opt in ("-v", "--version"):
            printVersion()
            sys.exit(0)
        elif opt in ("-s", "--sim"):
            globals()["__sim"] = 1                    
        elif opt in ("-i", "--input"):
            inputFile = arg
        elif opt in ("-o", "--output"):
            outputFile = arg
        elif opt in ("-t", "--htm"):
            htmFile = arg
        elif opt in ("-x", "--docx"):
            globals()["__docxInput"] = True
        elif opt in ("-d", "--dmd"):
            globals()["__dmdRdl"] = True
        elif opt in ("-b", "--big"):
            globals()["__bigBus"] = True

    # Open input and output files.
    openFiles(inputFile, outputFile, htmFile)

def printHelp():
    """Print help message."""

    sys.stderr.write(
        """
        regGen [--help] [--version] [--reset] [--docx] --input <file> [--output <file>] [--htm <directory>]

        [ -h | --help ]                   - Prints this help message
        [ -v | --version ]                - Prints the version number
        [ -r | --reset ]                  - Generate optional  bit field
        [ -i <file> | --input <file> ]    - Specifies input filename
        [ -o <file> | --output <file> ]   - Specifies output XML filename
        [ -t <dir>  | --htm <directory> ] - Specifies output HTM directory
        [ -x | --docx ]                   - Use docx.txt input file instead of antiword .doc
        [ -d | --dmd ]                    - Diamond RDL file conversion.
        [ -b | --big ]                    - Process BigBus reg def'ns (inc by 1)
        \n""")

def printVersion():
    """Print version information."""

    sys.stderr.write(
        """
        regGen version: %s date: %s
        \n""" %(__version, __date))

def openFiles(inputFile, outputFile, htmFile):
    """Open input and output files.

    Keyword arguments:
        inputFile  -- Name of input MS-Doc file.
        outputFile -- Name of output XML file.
        htmFile    -- Name of output HTM file.
    """

    # Try to open input file.
    if not inputFile:
        sys.stderr.write("""
        Input file not specified.
        \n""")
        sys.exit(1);
    
    if not (__dmdRdl or __docxInput):
        # call anti-word for converting MS-Word file into txt file
        retcode = antiwordCall(inputFile)
        if ( retcode != 0):
            sys.stderr.write("Program terminated. Anti-word call error.\n")
            sys.exit();

    #__xslOutFile = inputFile + ".xsl"
    globals()["__xslOutFile"]  = inputFile + ".xsl"
    
    if __dmdRdl or __docxInput:
        txtFile = inputFile
    else :
        txtFile = inputFile + ".txt"
    
    try:
        input = open(txtFile, "r", -1, "latin-1")
        globals()["__file"] = inputFile    
    except IOError:
        sys.stderr.write("""
        Input file "%s" cannot be opened for reading.
        \n""" %inputFile)
        sys.exit(2)

    # Try to open output file.    
    if not outputFile and not htmFile:
        sys.stderr.write('Neither XML nor HTM output files are specified.\n')
        sys.stderr.write('No file generation.\n')
        sys.exit(1);
    
    if not outputFile :
        outputFile = "/dev/null"
        
    try:
        output = open(outputFile, "w")        
    except IOError:
        sys.stderr.write("""Output file "%s" cannot be opened for writing.\n""" %outputFile)
        sys.exit(1)
    
    globals()["__outputFile"] = outputFile
    
    if not htmFile :
        htmFile = "/dev/null"
    htmpath = htmFile
    globals()["__htmpath"] = htmpath
    try:
        dirMode = os.access(__htmpath, os.F_OK)
    except:
        sys.stderr.write("Access error for %s \n" %htmpath);
        
    if dirMode == 0 :
        os.mkdir(__htmpath)
    else:
        dirMode = os.access(__htmpath, os.W_OK)
        if dirMode == 0 :
            sys.stderr.write("Write protection for %s \n" %htmpath);
    
    # Process input and output files.
    try:
        processFiles(input, output)
    except:
        traceback.print_exc(file=open(__traceFile,"w"))    

    # Close input and output files.
    closeFiles(input, output)

def antiwordErrorOut(errorFile):
    try:
        errFd = open(errorFile, 'r')
    except IOError:
        sys.stderr.write("I/O error opening %s file\n" %errorFile)
        sys.exit()
        
    try:
        lineList = errFd.readlines()
        sys.stderr.write("anti-word ERROR:\n")
        for line in lineList:
            sys.stderr.write("\t%s" %line)
    except IOError:
        sys.stderr.write("I/O error reading %s file\n" %errorFile)
    
    errFd.close()


def antiwordCall(docFileName):

    try:
        path = os.environ['ANTIWORDHOME']
        if (path == ""):
            sys.stderr.write("$ANTIWORDHOME is empty. Current directory is used.\n");
            arg0 = "./antiword"
        else:
            arg0 = path + "/antiword"
    except:
        sys.stderr.write("$ANTIWORDHOME is not set. Current directory is used.\n");
        arg0 = "./antiword"
    
    arg1 = "-w190"
    arg2 = "-m"
    arg3 = "8859-1.txt"
    args = [arg0, arg1, arg2, arg3, docFileName]
    
    retcode = 0
    antiWordTxtFile = docFileName + ".txt"
    antiWordErrFile = docFileName + ".err"
    try:
        txtFd = os.open(antiWordTxtFile,os.O_WRONLY + os.O_CREAT + os.O_TRUNC)
        errFd = os.open(antiWordErrFile, os.O_WRONLY + os.O_CREAT + os.O_TRUNC)
    except:
        sys.stderr.write("anti-word output files I/O error.\n")
    else:
        try:
            retcode = subprocess.call(args, 0, None, None, txtFd, errFd) 
        except:
            sys.stderr.write("Error: anti-word is not called. Check path %s\n" %(arg0))
            retcode = -1
        else:  
            os.close(txtFd)
            size = os.path.getsize(antiWordErrFile)
            os.close(errFd)      
            if (retcode != 0 and size > 0):
                antiwordErrorOut(antiWordErrFile)
    
    return retcode

def closeFiles(input, output):
    """Close input and output files.

    Keyword arguments:
        input  -- Input file handle.
        output -- Output file handle.
    """

    input.close()
    output.close()


def processFiles(input, output):
    """Process input and output files.

    Keyword arguments:
        input  -- Input file handle.
        output -- Output file handle.
    """


    # Write <?xml> tag to output file.
    indent = 0
    writeFile(indent, output, "<?xml version=\"1.0\"?>")
    writeFile(indent, output,  '<?xml-stylesheet href=\"LTXCRDB.xsl" type=\"text/xsl\"?>' )


    # Write our disclaimer to output file.
    indent += 2
    writeFile(indent, output, "<!-- PLEASE DO NOT EDIT THIS FILE -->")
    writeFile(indent, output, "<!-- -->")
    writeFile(indent, output, "<!-- This file was generated by " + \
              "'regGen' from '%s' -->" %input.name)
    writeFile(indent, output, "<!-- which is the hardware " + \
              "specification document that contains -->")
    writeFile(indent, output, "<!-- the register definitions, " + \
              "descriptions, address offsets, and -->")
    writeFile(indent, output, "<!-- bit fields used.  If there " + \
              "is a problem it should be fixed -->")
    writeFile(indent, output, "<!-- by changing the hardware " + \
              "specification document. -->")
    writeFile(indent, output, "<!-- -->")
    writeFile(indent, output, "<!-- Copyright (c) Xcerra " + \
              "Corporation, 2018. -->")
    indent -= 2

    try:
        logFd = open(__logFile, 'w')
        #globals()["__logFile"] = __logFile
    except:
        sys.stderr.write("RegGen log file open error.")

    # Read input file searching for <Fpga> tag.
    while 1:
        line = readFile(input, True, "")
        if line.find("<fpga") != -1:
            processFpgaTag(line, input, output, indent)


def processFpgaTag(line, input, output, indent):
    """Process <Fpga> tag.

    Keyword arguments:
        line   -- Line from input file.
        input  -- Input file handle.
        output -- Output file handle.
        indent -- Number of spaces to indent in output file.
    """
    # Read name from input line.
    words = line.split(' ')

    # Make sure there are no surprizes on the Module line
    checkInvalidWordCount(len(words), 2, __line)

    name = words[1].split('=')[1]
    name = name.strip(">")

    # Write <fpga> tag to output file.
    indent += 2
    writeFile(indent, output,
        '<fpga name="%s">'
        %(name))

    # Save away the module name for other functions to use.
    globals()["__fpgaName"] = name
    
    # Read input file searching for <Module> tag.
    # Terminate when </fpga> tag is found.
    while 1:
        line = readFile(input, True, "")
        if line.find("<module") != -1:
            processModuleTag(line, input, output, indent)
        elif line.find("</fpga") != -1:
            break
        else:
            writeFile(indent, output, line);

    writeFile(indent, output, "</fpga>");

def processPassTag(input):
    """Process <pass> tag.

    Keyword arguments:
        input  -- Input file handle.
    """
    
    # Read the Address table into a dictionary for later use.
    while 1:
        line = input.readline()
        globals()["__line"] += 1
        if not line:
            return
        if line.find("</pass") != -1:
            globals()["__pass"] = 0  
            return
        


def processModuleTag(line, input, output, indent):
    """Process <Module> tag.

    Keyword arguments:
        line   -- Line from input file.
        input  -- Input file handle.
        output -- Output file handle.
        indent -- Number of spaces to indent in output file.
    """
    
    # parseStr contains all attribures of <module
    parseStr = parseAttr(line)        
    words = line.split(' ')
    
    if "name" in parseStr :
        currenModuleName  = parseStr["name"]
    else:
        writeError("Module should have a name." )
        return

    # Save away the module name for other functions to use.
    globals()["__moduleName"] = currenModuleName
    
    # in __htmpath subdirectory 
    modXml = "/dev/null"
    if __htmpath != "/dev/null" :
        modXml = __htmpath + "/" + currenModuleName + ".xml"     
    
    modFd = open(modXml, 'w')
    
    moduleInfo = []    # [Module description keys]
                       # ["name", "prefix", "kind"]
                       # it is for XSL file
    
    strModule = "<module " 
    #indent += 2
    for key,val in parseStr.items() :
        strModule += key + '="' + val + '" '
    
    strModule += ">"

    # Write <module> tag to output file.
    indent += 2
    writeFile(indent, output,"%s" %strModule)
    writeFile(0, modFd,'<?xml version="1.0"?>')
    
    strStyle = '<?xml-stylesheet href="LTXCRDB.xsl" type="text/xsl"?>'
    writeFile(0, modFd, strStyle)
    writeFile(indent, modFd,"%s" %strModule)
    
    
    __regMod[__moduleName] = []
    __modAllReg[__moduleName] = []
    
    addrName = {} # only for current module table key - address, value - register name
    nameAddr = {} # only for current module table key - register name, value - address
    
    # Write <module_description> tag to output file.
    indent += 2
    writeFile(indent, output, "<module_description>")
    writeFile(indent,modFd, "<module_description>")
    indent += 2

    # Read the Address table into a dictionary for later use.
    # Read input file searching for <Register> tag and
    # continue to write the description to the output file.
    # Terminate when </Module> tag is found.
    isFirst = True
    while 1:
        line = readFile(input, True, "") 
        
        ## start of register address table processing
        if line[0] == "|" :            
            
            addr = False
            headerLst = line.split("|")        
            addrCol = str(headerLst[1].strip(" "))
            nameCol = headerLst[2].upper().strip(" ")
            funcCol = headerLst[3].upper().strip(" ")
            emptyLine = 0
            emptyLine += len(addrCol)
            emptyLine += len(nameCol)
            emptyLine += len(funcCol)
            if emptyLine == 0 :
                # empty line is ignored
                continue
            if len(addrCol) != 0 and len(nameCol) == 0 :
                strMod = 'Module "%s": no register name for address "%s".' %(__moduleName, addrCol ) 
                strMod += ' Address and name must be on the same line.'
                writeWarning(strMod)  
               
            if len(addrCol) == 0 and len(nameCol) != 0 :
                strMod = 'Module "%s": no address for register "%s".' %(__moduleName, nameCol ) 
                strMod += ' Address and name must be on the same line.'
                writeWarning(strMod )  
                    
            addrBase = True
            if isFirst :                
                headerCol = headerLst[1:-1]
                headerName = []
                for tmp in headerCol[:]:
                    headerName.append( tmp.strip() )    
                isSkip, isAlt = checkAddrTableHeader(headerName, __regtableheader)                            
                isFirst = False
                globals()["__regNameSkipAlt"] = {}
            else:
                if addrCol.find("0X") != -1 or addrCol.find("0x") != -1 :
                    addrCol  = addrCol.replace("0x", "").strip(" ")                
                    addrCol  = addrCol.replace("0X", "")
                    addr = isHexDecStr(addrCol)
                    reg_addr = "0x" + addrCol
                    try:
                        int(reg_addr,16)
                    except:
                        addr = False
                        strMod = 'Module "%s" address table - hexadecimal address must be an integer' %__moduleName
                        strMod += '. Found "%s"' %addrCol
                        writeError(strMod)
                        addrBase = False
                elif addrCol != "" :
                    addr = isHexDecStr(addrCol)
                    reg_addr = addrCol
                    try:
                        val = int(reg_addr)
                        reg_addr = hex(val)
                    except:
                        addr = False
                        strMod = 'Module "%s" address table - decimal address must be an integer' %__moduleName
                        strMod += ', found "%s"' %addrCol
                        writeError(strMod)
                        addrBase = False
                if addr :
                    reg_name = headerLst[2].upper().strip(" ")
                    
                    if (reg_name.find(' ') != -1) :
                        strMod = 'Module "%s" register name "%s" contains a space' %(__moduleName, reg_name)
                        writeError(strMod)
                    
                    if (reg_name.find('-') != -1) :
                        strMod = 'Module "%s" register name "%s" contains "-"' %(__moduleName, reg_name)
                        writeError(strMod)
                    
                    if addrBase :
                        if (not __dmdRdl) and (not __bigBus) :
                            checkAddrBase(reg_addr, reg_name)
                    reg_func = headerLst[3]
                    reg_alt = ''
                    reg_skip = ''
                    if isSkip :
                        reg_skip = headerLst[4].upper().strip(" ")                         
                        if isAlt :
                            reg_alt = headerLst[5].upper().strip(" ")
                    else :
                        if isAlt :
                            reg_alt = headerLst[4].upper().strip(" ")
                            
                    dupAddr = 'no'
                    if reg_name != "" and reg_addr != "":
                        if reg_name in nameAddr :
                            strMod = 'Module "%s" address table - duplicate register name "%s". Address "%s"' %(__moduleName, reg_name, reg_addr)
                            writeError(strMod)                            
                        elif reg_addr in addrName :
                            strMod = 'Module "%s" address table - Register "%s", duplicate address "%s" of "%s".' \
                                %(__moduleName, reg_name, reg_addr, __nameByAddr_dict[reg_addr] )
                            #if not __dmdRdl :
                            #writeError(strMod)
                            dupAddr = 'yes'
                        else :
                            addrName[reg_addr] = reg_name
                            nameAddr[reg_name] = reg_addr
                        if (dupAddr == 'yes') :
                            pName = __nameByAddr_dict[reg_addr]
                            if ( len(pName) >= len(reg_name) ) :
                                __addr_dict[reg_name] = [reg_addr, reg_func, dupAddr]
                            else :
                                __addr_dict[reg_name] = [reg_addr, reg_func, 'no']
                                ra, rf, rd = __addr_dict[pName]
                                __addr_dict[pName] = [ra, rf, dupAddr]
                        
                        else :
                            __addr_dict[reg_name] = [reg_addr, reg_func, dupAddr]
                            
                        __nameByAddr_dict[reg_addr] = reg_name
                        
                        __regNameSkipAlt[reg_name] = [reg_skip, reg_alt ]
                    
                
        ## end of register address table line processing
        
        if line.find("<register") != -1 or \
           line.find("<simRegister") != -1:
            # Terminate the module description and start
            # processing the Register tag.
            indent -= 2
            writeFile(indent, output, "</module_description>")
            writeFile(indent, modFd,  "</module_description>")
            break
        
        if line.find("</module") != -1:
            # Terminate the module description
            indent -= 2
            writeFile(indent, output, "</module_description>")
            # Terminate the module tag.
            indent -= 2
            writeFile(indent, output, "</module>");
            return
                    

        # "<" and ">" are allowed in a field description
        # they are XML special symbols and are replaced 
        # by corresponding strings that are known for XML parser
        line = line.replace("<", "&lt;")
        line = line.replace(">", "&gt;")
        writeFile(indent, output, line)
        writeFile(indent, modFd,  line)
        

    # We now need to start the Register tag
    __modAllReg[__moduleName] = []
    processRegisterTag(line, input, output, indent)

    # Read input file searching for <Register> tag.
    # Terminate when </Module> tag is found.
    while 1:
        line = readFile(input, True, "[]")
        if line.find("<register") != -1 or \
           line.find("<simRegister") != -1:
            processRegisterTag(line, input, output, indent)
        elif line.find("</module") != -1:
            break
        else:
            writeFile(indent, output, line);  
            writeFile(indent,modFd, line)

    indent -= 2
    writeFile(indent, output, "</module>" );    
    
    writeFile(indent, modFd, "</module>" )
            

def processRegisterTag(line, input, output, indent):
    """Process <Register> tag.

    Keyword arguments:
        line   -- Line from input file.
        input  -- Input file handle.
        output -- Output file handle.
        indent -- Number of spaces to indent in output file.
    """

    if line.find("<SimRegister") != -1:
        if __sim == 0:
            # This register is not to be included in the output.
            #   Read the input file and terminate when the
            #   </Register tag is found
            # print " ***** Don't include this register (__sim -> %x *****" %__sim
            while 1:
                line = readFile(input, True, "")
                if line.find("</register") != -1:
                    break
            return
            
    parseStr = parseAttr(line)            

    # Read register name and address from input file.
    line = readFile(input, True, "<>[]")    
    #line = line.replace("(", "").replace(")", "")
    words = line.split(':')
    if (len(words) == 1) :
        words = line.split()
    
    # words can be either 1 word "REGNAME" or 2 words "1:" and "REGNAME"
    # words[0] - 1: Optional Microsoft-generated number - ignored if present
    # words[1] - register name

    # Make sure there are no spaces in the name or the address.
    if len(words) == 1 :
        name = words[0].upper().strip(' ')
    elif len(words) == 2 :
        name = words[1].upper().strip(' ')
    else:
        checkInvalidWordCount(len(words), 1, __line)
    if name in __addr_dict:  # check for register in the table before fetch
        address, desc, dupAddr = __addr_dict[name]
        __registerName = name
        globals()["__registerName"] = name
    else:
        #writeError('"%s" not found in the registers table.' %name)
        strReg = '"%s" not found in the registers table.' %name
        if (name.find(' ') != -1) :
            strReg += ' Register name contains a space.'
        if (name.find('-') != -1) :
            strReg += ' Register name contains "-".'
        writeError(strReg)
        return

    if "size" not in parseStr.keys() :
        strReg = 'Module "%s" register "%s" - size is not defined.' %(__moduleName,__registerName)
        writeError(strReg)
        # Fictitious seting. It is only for catching other this register errors.
        size = 128
    else :
        size = parseStr["size"]    
    checkRegSize(size, name)    
    
    tmp = []
    for key, val in __modAllReg.items() :
        if key != __moduleName :
             pass
        else:
             try:
                 idx = val.index(retStr)
             except:
                 try:
                     idx = val.index(__registerName)
                     strReg = 'Module "%s" - duplicate register "%s".' %(__moduleName,__registerName)
                     writeWarning(strReg)
                 except:
                     tmp = val
                     tmp.append(__registerName)
                     __modAllReg[__moduleName] = tmp
    
    regXmlOut= []
    # [0]    - indent
    # [1]    - name
    # [2]    - address
    # [3]    - tag "<register_description> size = 32 ..."
    # [4]    - address table function
    # [5]    - <register_description tag
    # [6:]   - register description if no <memory tag
    # [6:-1] - register description if <memory tag
    # [-1]   - memory depth, if <memory
    
    regXmlOut.append(indent)  # [0] - indent
    regXmlOut.append(name)    # [1] - name
    
    regXml = "/dev/null"
    if __htmpath != "/dev/null" :
        regXml = __htmpath + "/" + __registerName + ".xml"
    regFd = open(regXml, 'w')

    regXmlOut.append(address) # [4] - address table function

    # Write <register_description> tag to output file.
    strReg = "<register_description "
    for key,val in parseStr.items() :
        strReg += key + '="' + val + '" '
    
    strReg += ">"
    regXmlOut.append(strReg)     # [5] - <register_description
    
    regXmlOut.append(desc)    # [6] - register description
    
    reg_des_open = True

    # Read input file searching for <BitField> tag and
    # continue to write the description to the output file.
    # Terminate when </Register> tag is found.
    weTable = {} # {fieldName:access} access - WE
    rwTable = {} # {fieldName:access} access - RW
    retStr = ""
    while 1:
        line = readFile(input, True, "")
        if line.find("<memory") != -1:
            reg_des_open = False
            retStr = processMemoryTag(line, indent + 2)
            regXmlOut.append(retStr)
        elif line.find("<bitfield") != -1:
            # Terminate the register description and start
            # processing the Bit Field.
            indent -= 2
            reg_des_open = False
            allNameLst, optionalTags,weTable, rwTable = processBitFieldTag(line, input, output, indent, size, regXmlOut,regFd)
        elif line.find("</register") != -1:
            if reg_des_open:
                # Terminate the register description.
                indent -= 2
                reg_des_open = False
            break
        else:
            if not reg_des_open:
                writeFile(indent, output, line)
                writeFile(indent, regFd, line)
        
        if reg_des_open:
            # "<" and ">" are allowed in a field description
            # they are XML special symbols and are replaced 
            # by corresponding strings that are known for XML parser
            line = line.replace("<", "&lt;")
            line = line.replace(">", "&gt;")
            # Write description to output file
            if not __dmdRdl :
                writeFile(indent, output, line)
            #writeFile(indent, regFd, line)
            regXmlOut.append(line)

    indent += 2
    writeFile(indent, output, '</register>' )
    
    writeFile(indent, regFd, '</register>' )
            
    ##############
    # next checking avoids a conglict for GppGen.py and PytGen.py
    # Example,
    # There are CLK10_DET, CLK10_DET_RESET,CLK10_DET_OFFSET and CLK10_DET_LSB 
    # fields in register CLK10_CSR and optional column header "LSB". 
    # CppGen.py will generate
    # const int                CLK10_CSR_CLK10_DET_RESET - for CLK10_DET
    # const XDB::REG_MASK_TYPE CLK10_CSR_CLK10_DET_RESET - for CLK10_DET_RESET
    #
    # const int                CLK10_CSR_CLK10_DET_OFFSET - for CLK10_DET      
    # const XDB::REG_MASK_TYPE CLK10_CSR_CLK10_DET_OFFSET - for CLK10_DET_OFFSET
    #
    # const double             CLK10_CSR_CLK10_DET_LSB - for CLK10_DET      
    # const XDB::REG_MASK_TYPE CLK10_CSR_CLK10_DET_LSB - for CLK10_DET_LSB
    optionalHeaders = []
    for tag in optionalTags:
        optionalHeaders.append("_" + tag.upper())
    
    CppExtraSuf = ("_RESET","_OFFSET")
    for suf in CppExtraSuf :
        if suf not in optionalHeaders :
            optionalHeaders.append(suf)
        
    for header in optionalHeaders :
        for name in allNameLst :
            if name.endswith(header) :
                size = len(header)
                tmp = name[:-size]
                if tmp in allNameLst:
                    strMod = 'Module "%s" register "%s" - ' %(__moduleName, __registerName)
                    strMod += 'conflict in bit field names "%s" and "%s"' %(tmp,name )
                    writeError(strMod)
    ##############
    
    if not __dmdRdl :
        for weName, access in weTable.items() :
            rwName = weName[:-3]
            if rwName not in rwTable :
                strMod = 'Module "%s" register "%s" - ' %(__moduleName, __registerName)
                strMod += 'no corresponding field for "%s" control bit field.' %weName
                writeError(strMod)

    """   
    for rwName, access in rwTable.items() :
        weName = rwName + "_WE"
        if weName not in weTable :
            strMod = 'Module "%s" register "%s" - ' %(__moduleName, __registerName)
            strMod += 'no control bit field for "%s".' %rwName
            writeError(strMod)            
    """        
    
    return


def processMemoryTag(line, indent):
    """Process <Memory> tag.

    Keyword arguments:
        line   -- Line from input file.
        input  -- Input file handle.
        output -- Output file handle.
        indent -- Number of spaces to indent in output file.
        size   -- Number of bits in register.
    """
    
    retStr = ""
    if line[-2] != "/" :
        strReg = 'Module "%s" register "%s" - "<Memory>" tag is not closed, "/" is missed.' \
        %(__moduleName, __registerName)
        writeError(strReg)
    
    memTags = parseAttr(line[:-2])
    
    checkTags = ('depth', 'pointer', 'field')
    retStr = '<memory '
    for tag in checkTags :
        if tag  in memTags :
            retStr += tag + '="%s' %memTags[tag] + '" '
        else :
            strReg = 'Module "%s" register "%s" - attribute "%s" is not found in "<Memory>" tag.' \
            %(__moduleName, __registerName, tag)
            retStr = ""
            writeError(strReg)            
                
    return  retStr


def outRegDesc(output,regXmlOut,regStr,regFd):
              
    indent = regXmlOut[0]
    name = regXmlOut[1]
    # Write <register> tag to output file.
    strReg =  '<register name="%s" ' %name
    # new columns - skip test and alt fpga
    reg_skip = __regNameSkipAlt[name][0]
    if reg_skip == 'SKIP' :
        strReg += 'testable="no" '
    else :
        strReg += 'testable="yes" '
        
    reg_alt = __regNameSkipAlt[name][1]
    if reg_alt != '' :
        strReg += 'altfpga="%s"' %reg_alt
    else :
        strReg += 'altfpga="%s"' %__fpgaName
    
    address, desc, dupAddr = __addr_dict[name]
    strReg += ' dupaddr="%s"' %dupAddr
    strReg += '>'
    
    writeFile(indent, output, strReg) 
    
    writeFile(0, regFd,'<?xml version="1.0"?>')
    strReg = '<?xml-stylesheet href="LTXCRDB.xsl" type="text/xsl"?>'
    writeFile(0, regFd,strReg)
    writeFile(indent, regFd, '<register name="%s">' %name )

    # Write <address> tag to output file.
    indent += 2

    #address = regXmlOut[2]
    writeFile(indent, output, "<address>")
    writeFile(indent, regFd, "<address>" )
    
    indent += 2
    writeFile(indent, output, address)
    writeFile(indent, regFd, address )
    
    indent -= 2
    writeFile(indent, output, "</address>")
    writeFile(indent, regFd, "</address>")
                            
    # Write <register_description> tag to output file.
    strReg = regXmlOut[3]
    writeFile(indent, output, strReg)
    writeFile(indent, regFd, strReg)
    
    desc = regXmlOut[4]    
    # "<" and ">" are allowed in a field description
    # they are XML special symbols and are replaced 
    # by corresponding strings that are known for XML parser
    desc = desc.replace("<", "&lt;")
    desc = desc.replace(">", "&gt;")
    indent += 2
    writeFile(indent, output, desc)
    writeFile(indent, regFd, desc)
    
    if regXmlOut[-1].find('<memory') == -1 :
        for tmp in regXmlOut[5:] :
            writeFile(indent, output, tmp)
            writeFile(indent, regFd, tmp)
        indent -= 2
        writeFile(indent, output, "</register_description>")
        writeFile(indent, regFd, "</register_description>")
    else :
        for tmp in regXmlOut[5:-1] :
            writeFile(indent, output, tmp)
            writeFile(indent, regFd, tmp)
        indent -= 2
        writeFile(indent, output, "</register_description>")
        writeFile(indent, regFd, "</register_description>")
        
        writeFile(indent, output, regXmlOut[-1] + ">")
        writeFile(indent, output, "</memory>")

def processBitFieldTag(line, input, output, indent, size, regXmlOut,regFd):
    """Process <BitField> tag.

    Keyword arguments:
        line   -- Line from input file.
        input  -- Input file handle.
        output -- Output file handle.
        indent -- Number of spaces to indent in output file.
        size   -- Number of bits in register.
    """
    
    # Skip the first table header line in input file.  Ignore blank
    # lines
    line = readFile(input, True, "<>[]")
    
    
    retStr = ""
    resetIdx = -1
    lsbIdx = -1
    rangeIdx = -1
    if line[0] == "|" :
        headerTmp = line.split('|')
        headerCol = headerTmp[1:-1]
        headerName = []
        for tmp in headerCol[:]:
            headerName.append( tmp.strip() )

        #print headerName
        resetIdx = checkHeaderBitField(headerName, __bitfieldheader)
        lsbIdx = findInList(headerName, 'LSB')
        rangeIdx = findInList(headerName, 'RANGE')
        #resetTags contains optional column headers
        resetTags = []
        if resetIdx != -1 :            
            for tmp in headerName[2:-1]:
                strReset = tmp.lower()
                resetTags.append(delSpace(strReset))
                
        if len(resetTags) == 0 :
            tmp = ["base"]
            retStr = "base"
            __regInfo[retStr] = tmp
        else:
            retStr = "".join(resetTags)
            __regInfo[retStr] = resetTags
        tmp = []
        for key, val in __regMod.items() :
            if key != __moduleName :
                pass
            else:
                try:
                    idx = val.index(retStr)
                except:
                    tmp = val
                    tmp.append(retStr)
                    __regMod[__moduleName] = tmp                
        
    outRegDesc(output,regXmlOut,retStr,regFd)
    
    # Read bit field line from input file.
    
    #line = readFile(input, False, "<>")
    # "<" and ">" are allowed in a field description
    # they are XML special symbols and are replaced 
    # by corresponding strings that are known for XML parser
    line = readFile(input, False, "").replace("<", "&lt;")
    line = line.replace(">", "&gt;")
    
    # The next line could be the start of the bit table.  However,
    # there may be another table header row to get rid of.
    if line.find("[") == -1:
        # Discard this line also
        line = readFile(input, False, "<>")

    # Read input file and terminate when </BitField> tag is
    # found.
    weName = {} # it is a table of pairs field name : WE access
    rwName = {} # it is a table of pairs field name : RW access
    bitRangeList = []
    bitFieldNameLst = []
    indent += 4
    while 1:
        if line.find("</bitfield") != -1:
            # This is the end of the Bit Field table
            return bitFieldNameLst, resetTags, weName, rwName

        splitLine = line.split('|')    
        if splitLine[1].find("[") != -1:

            # This line is the start of the definition of the bit
            # field.  Separate the words.  The words will come in
            # this order and with spaces:
            #   0       - blank
            #   1       - bit field
            #   2       - access
            #   3 + i   - optional field. They are processed in case of -r key
            #   last -1 - name: description
            #   last    - blank            
           
            #checkInvalidWordCount(len(splitLine) - 2, 4, __line)
            
            bits = splitLine[1]
            access = splitLine[2].strip(' ')
            
            resetVal = []
            if resetIdx != -1 :
                for tmp in splitLine[3:-2]:
                    resetVal.append(tmp.strip(' ') )                        
            
            # The bit field name has to have a colon following the name.
            bitDescription = splitLine[-2].strip()
            posFirst = bitDescription.find("[")
            posLast = bitDescription.find("]")
            writeEnable = ""
            if posFirst != -1 and posLast != -1 :
                writeEnable = bitDescription[posFirst + 1:posLast]
                bitDescription = bitDescription[:posFirst ] + bitDescription[posLast + 1:]            
            
            words = bitDescription.split(':', 1)
            name = words[0].upper().rstrip(" ").lstrip(" ")

            if name.find(" ") != -1 :
                writeError('Module %s Register %s error - bit field "%s" ' %(__moduleName,__registerName, name) + 
                'contains a space')       
                
            if name.find("-") != -1 :
                writeError('Module %s Register %s error - bit field "%s" ' %(__moduleName,__registerName, name) + 
                'contains "-"')       
            
            try:
                bitFieldNameLst.index(name)
                if name != "RESERVED" :
                    writeError('Module "%s" register "%s" - duplicate bit field name "%s".'\
                        %(__moduleName, __registerName, name))
            except ValueError:
                bitFieldNameLst.append(name)
                if access == "WE" and writeEnable == "":
                    weName[name] = access
                if access != "WE":
                    rwName[name] = access

            # Convert bit range to mask value.
            mask = bitsToMask(bits.strip('[] '), size)
            if mask == -1 :
                return bitFieldNameLst, resetTags, weName, rwName
            
            #bitsTmp = bits[1:-1]
            bitsTmp = bits.strip('[] ')
            
            bitsRange = bitsTmp.split(':')
            if len(bitsRange) == 1 :
                bitsRange.append(bitsRange[0])
            bitRangeList.append(bitsRange)
            if not __dmdRdl :
                checkBitRangeOverLap(bitRangeList, name)
                        
            oldIndent = indent
            # Skip bit fields named "RESERVED".
            if name != "RESERVED":
                checkRWAccess(access, name)
                indent = oldIndent
                # Write <bit_field> tag to output file.
                strAcc = '<bit_field name="%s" column="%s">' %(name, len(resetTags))
                
                writeFile(indent, output, strAcc)                
                writeFile(indent, regFd, strAcc)
                
                indent += 2
                if writeEnable != "" :
                    
                    writeFile(indent, output, "<controlbits>")
                    writeFile(indent, regFd, "<controlbits>")
                    
                    indent += 2
                    writeFile(indent, output, writeEnable)
                    writeFile(indent, regFd, writeEnable)
                    
                    indent -= 2
                    writeFile(indent, output, "</controlbits>")
                    writeFile(indent, regFd, "</controlbits>")

                # Write <bit_mask> tag to output file.
                writeFile(indent, output, "<bit_mask>")
                writeFile(indent, regFd, "<bit_mask>")
                
                indent += 2
                strAcc = '0x' + mask
                writeFile(indent, output, strAcc)
                writeFile(indent, regFd, mask)
                
                indent -= 2
                
                writeFile(indent, output, "</bit_mask>")
                writeFile(indent, regFd, "</bit_mask>")
                                
                # Write <bit_access> tag to output file.
                writeFile(indent, output, "<bit_access>")
                writeFile(indent, regFd, "<bit_access>")
                
                indent += 2
                writeFile(indent, output, access)
                writeFile(indent, regFd, access)
                
                indent -= 2
                writeFile(indent, output, "</bit_access>")
                writeFile(indent, regFd, "</bit_access>")

                i = 0
                lsbVals = []
                rangeVals = []
                for tmp in resetTags:
                    #Write the <field_reset_value> tag to the output file.                                            
                    resetStr = resetVal[i].strip(" ")
                    if len(resetVal[i]) == 0 :
                        resetVal[i] = "-"
                        
                    valType = valTypeDef(resetVal[i])
                    
                    if tmp == "reset" :                        
                        intVal = hex(0)
                        if resetVal[i] !=  "-"  :
                            strParam = '<param name="%s" type="hex">' %tmp.upper()
                            writeFile(indent, output, strParam )                    
                            writeFile(indent, regFd, strParam)
                            if valType == "dec" :
                                intVal = hex(int(resetVal[i]))                            
                            elif valType == "hex" :
                                intVal = hex(int(resetVal[i],16))
                            else:
                                strParam = 'Module "%s" register "%s"' %(__moduleName,__registerName)
                                strParam += ' bit field "%s" error:\n\t' %name
                                strParam += 'field value must be an integer'
                                writeError(strParam)                                                                
                            writeFile(indent+2, output, intVal)
                            writeFile(indent+2, regFd, resetVal[i])
                            writeFile(indent, output, "</param>")
                            writeFile(indent, regFd, "</param>")
                        else :
                            strParam = '<param name="%s" type="string">' %tmp.upper()
                            writeFile(indent, output, strParam )                    
                            writeFile(indent, regFd, strParam)
                            writeFile(indent+2, output, "-")
                            writeFile(indent+2, regFd, resetVal[i])
                            writeFile(indent, output, "</param>")
                            writeFile(indent, regFd, "</param>")
                    elif tmp == "lsb":
#                        if len(resetVal[i]) > 0 and resetVal[i] != '-':
                        lsbVals.append(resetVal[i])
                    elif tmp == "range":
#                        if len(resetVal[i]) > 0 and resetVal[i] != '-':
                        rangeVals.append(resetVal[i])
                    else :
                        if valType == "hex" :
                            if resetVal[i][:2] != "0x" and resetVal[i][:2] != "0X" :
                                valType = "string"     
                        strParam = '<param name="%s" type="%s">' %(tmp.upper(), valType)
                        writeFile(indent, output, strParam )                    
                        writeFile(indent, regFd, strParam)
                        writeFile(indent+2, output, resetVal[i])                                                
                        writeFile(indent+2, regFd, resetVal[i])
                        writeFile(indent, output, "</param>")
                        writeFile(indent, regFd, "</param>")
                        
                    i += 1

                # Write <field_description> tag to output file.
                writeFile(indent, output, "<field_description>")
                writeFile(indent, regFd, "<field_description>")
                indent += 2

                description = ""
                if len(words) > 1:
                    description = words[1].strip()
                    # "<" and ">" are allowed in a field description
                    # they are XML special symbols and are replaced 
                    # by corresponding strings that are known for XML parser
                    description = description.replace("<", "&lt;")
                    description = description.replace(">", "&gt;")
                    if len(description) > 1:
                        # "<" and ">" are allowed in a field description
                        # they are XML special symbols and are replaced 
                        # by corresponding strings that are known for XML parser
                        description = description.replace("<", "&lt;")
                        description = description.replace(">", "&gt;")
                        if writeEnable != "" :
                            description += '\n' + ' '*indent + 'Control bits - ' + writeEnable
                        writeFile(indent, output, description)
                        writeFile(indent, regFd, description)

            # Read input file until "[" or "</BitField" and if
            # neither, write as a description to output file.
            while 1:
                line = readFile(input, True, "")
                splitLine = line.split('|')
                try:
                    if splitLine[1].find("[") != -1:
                        break
                except IndexError:
                    pass
                if line.find("</bitfield") != -1:
                    break
                if rangeIdx != -1:
                    rangeParam = splitLine[rangeIdx].strip(' ')
                    if len(rangeParam) > 0:
                        rangeVals.append(rangeParam)
                if lsbIdx != -1:
                    lsbParam = splitLine[lsbIdx].strip(' ')
                    if len(lsbParam) > 0:
                        lsbVals.append(lsbParam)
                # Write description to output file.
                # Do not allow characters to be written to
                # the output file that could mess up an XML
                # parser.
                description = splitLine[-2].strip(' ')
                # "<" and ">" are allowed in a field description
                # they are XML special symbols and are replaced 
                # by corresponding strings that are known for XML parser
                description = description.replace("<", "&lt;")
                description = description.replace(">", "&gt;")

                if len(description) > 1:
                    writeFile(indent, output, description)

            # Skip bit fields named "RESERVED".
            if name != "RESERVED":
                indent -= 2
                writeFile(indent, output, "</field_description>")
                writeFile(indent, regFd, "</field_description>")
                if len(rangeVals) > 0:
                    strReg = '<param name="RANGE" type="string">'
                    writeFile(indent, output, strReg)
                    writeFile(indent, regFd, strReg)
                    for rangetmp in rangeVals:
                        writeFile(indent+2, output, rangetmp)
                        writeFile(indent+2, regFd, rangetmp)
                    writeFile(indent, output, '</param>')
                    writeFile(indent, regFd, '</param>')
                if len(lsbVals) > 0:
                    strReg = '<param name="LSB" type="double">'
                    writeFile(indent, output, strReg)
                    writeFile(indent, regFd, strReg)
                    for tmp in lsbVals:
                        lsbType =  valTypeDef(tmp)
                        if tmp != '-' and lsbType != "double":
                            writeError("LSB values can only be type 'double'. Found type " + lsbType)
                        writeFile(indent+2, output, tmp)
                        writeFile(indent+2, regFd, tmp)
                    writeFile(indent, output, '</param>')
                    writeFile(indent, regFd, '</param>')

                indent -= 2
                writeFile(indent, output, "</bit_field>")
                
                writeFile(indent, regFd, "</bit_field>")

    return bitFieldNameLst, resetTags, weName, rwName
    
def findInList(header, element):
    idx = 0
    for tmp in header:
        idx+=1
        if tmp == element:
            return idx
    return -1

def readFile(input, blank, invalid):
    """Read one line from input file.

    Keyword arguments:
        input   -- Input file handle.
        blank   -- Whether to skip blank lines.
        invalid -- Check if line contains invalid characters.
        line    -- Returned line from input file.
    """

    # Read one line from input file and check for validity.
    while 1:
        
        linePars = input.readline()        
        globals()["__line"] += 1
        
        if linePars.find("<pass") != -1:
            globals()["__pass"] = 1
            processPassTag(input)
            continue
            
        # replacement of "&" -> "&amp;" is mandatory
        # "&" is a special simbol for XML and XML parser core dumps 
        # if "&" is in a processing XML file
        linePars = linePars.replace("&", "&amp;")                
        
        # [pic] - antiword outputs a line "[pic]" when find a picture in a doc file
        # this line is ignored and is not written into out files
        if linePars.find("[pic]") != -1 :
            continue
                 
        line = parseTagsInLine(linePars)        
        if not line:
            checkInvalidTags()
            size = os.path.getsize(__logFile)
            
            if __isError or __isWarning:
                printlog()
                if __outputFile != "/dev/null" :
                    os.remove(__outputFile)
                if __htmpath  != "/dev/null" :
                    fileLst =  os.listdir(__htmpath)
                    for tmp in fileLst :
                        os.remove(__htmpath + "/" + tmp)
                    os.rmdir(__htmpath)
                sys.stdout.write("XML file is not created.\n")
                sys.exit(1)
            else :
                if size > 0 :
                   printlog()
                os.remove(__logFile)
                if __outputFile != "/dev/null" :
                    sys.stdout.write("%s file is created.\n" %__outputFile)
                    #sys.stdout.write("Open %s using web-browser.\n" %__outputFile)
                
                if __htmpath  != "/dev/null" :
                    try:
                        extraXmlHtmXsl(__xslOutFile, __regInfo,__modAllReg)
                        sys.stdout.write("HTM files are created:\n")
                        strReg = "Open index.htm in %s directory" % __htmpath
                        strReg += " using web-browser.\n"
                        sys.stdout.write(strReg)
                    except:
                        sys.stdout.write("HTM files are not created.\n")                    
                sys.exit(0)
        

        line = line.rstrip()

        if line.find("<fpga") != -1:
            globals()["__fpga"] += 1
            line = line.strip()
            checkInvalidFpgaTag(line)
        elif line.find("</fpga") != -1:
            globals()["__fpga"] -= 1
            line = line.strip()
            checkInvalidFpgaTag(line)
        elif line.find("<module") != -1:
            globals()["__module"] += 1
            line = line.strip()
            checkInvalidModuleTag(line)
        elif line.find("</module") != -1:
            globals()["__module"] -= 1
            line = line.strip()
            checkInvalidModuleTag(line)
        elif line.find("<register") != -1:
            globals()["__register"] += 1
            line = line.strip()
            checkInvalidRegisterTag(line)
        elif line.find("<simregister") != -1:
            globals()["__register"] += 1
            line = line.strip()
            checkInvalidRegisterTag(line)
        elif line.find("</register") != -1:
            globals()["__register"] -= 1
            line = line.strip()
            checkInvalidRegisterTag(line)
        elif line.find("<memory") != -1:
            globals()["__memory"] += 1
            line = line.strip()
            checkInvalidMemoryTag(line)
        elif line.find("<bitfield") != -1:
            globals()["__bitfield"] += 1
            line = line.strip()
            checkInvalidBitFieldTag(line)
        elif line.find("</bitfield") != -1:
            globals()["__bitfield"] -= 1
            line = line.strip()
            checkInvalidBitFieldTag(line)        
        
        if line or not blank:
            checkInvalidBlankLine(line)
            checkInvalidCharacters(line, invalid)
            return line

def parseTagsInLine(line):
    
    line = line.lstrip(" ")
    retStr = line
        
    m = re.match(r'\s*<.*?>', line)
    
    if not(m): 
        return retStr        
    
    tagString = line[m.start():m.end()]
    
    tagList = ('fpga', '/fpga', 'module', '/module', 'register', '/register', 'memory', 'bitfield', '/bitfield')
    s = line[1 : m.end()-1].lstrip(" ").rstrip(" ")
    toc = s.split(" ")  
    tag = toc[0].lower()
    for t in tagList :
        if tag == t :
            toc[0] = tag
            break

    retStr = '<' + " ".join(toc) + '>'
    ltLst = retStr.split("<")
    lt = ltLst[1].lstrip(" ")

    return retStr
        

def parseAttr(strAttr):
    
    parseStr = {}
    strAttr = strAttr.strip("<>")
    strAttr = strAttr.lstrip(" ")
    strAttr = strAttr.rstrip(" ")        
            
    strAttr = strAttr.lstrip("module")
    strAttr = strAttr.lstrip("register")
    strAttr = strAttr.lstrip("memory")
    strAttr = strAttr.lstrip(" ")
    strAttr = strAttr.rstrip(" ")
    commaLst = strAttr.split(",")
    size = len(commaLst)
    eqCnt = 0
    for tmp in commaLst :
        if tmp.find("=") != -1 :
            eqCnt += 1
    
    if eqCnt != size :
        for i in range(size - eqCnt ) :            
            commaLst[eqCnt - 1] += "," +  commaLst[eqCnt + i]
        del commaLst[eqCnt:]                
    
    for tmp in commaLst :
        tmp = tmp.strip(" ")
        equalPair = tmp.split("=")
        parseStr[equalPair[0].strip(" ")] = equalPair[1].strip(" ")

    return parseStr        
        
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

def bitsToMask(originBits, size):
    """Convert a range of bits to a mask value.

    Keyword arguments:
        bits -- Range of bits in register.
        size -- Number of bits in register.
        mask -- Mask mask value in hex.

    Example:
        Bits    Size    Mask
        15      16      8000
        11:8    32      00000F00
    """

    # Convert the range of bits to a mask value.  For more
    # than one bit, a ':' separates the low and high bits.
    mask = 0
    bits = originBits.split(':')
    if len(bits) > 2:
        strMod = 'Module "%s" register "%s" ' %(__moduleName, __registerName)
        strMod += 'incorrect fileld bit assignement "%s"' %originBits
        writeError(strMod)
        return -1
            
    isError = False
    if len(bits) > 1:
        try :
            low = int(bits[1])
        except :
            isError = True
    else:
        try:
            low = int(bits[0])
        except:
            isError = True
    if isError :
        strMod = 'Module "%s" register "%s" ' %(__moduleName, __registerName)
        strMod += 'incorrect fileld bit assignement "%s"' %originBits
        writeError(strMod)
        return -1
            
    high = int(bits[0])
    
    retVal = checkInvalidBitRange(size, low, high)
    if retVal == -1 :
        return ""

    while low <= high:
        mask |= (1 << low)
        low += 1

    # Convert the mask value to a string for the specified
    # register size.
    data = ""
    mask = "%X" %mask
    low = len(mask)
    high = int(size) / 4
    while low < high:
        data += '0'
        low += 1

    return data + mask

def checkInvalidTags():
    """Raise exception if end of file reached before tags found."""

    if __bitfield != 0:
        writeError("End of file reached before </BitField> tag found.")
    if __register != 0:
        writeError("End of file reached before </Register> tag found.")
    if __module != 0:
        writeError("End of file reached before </Module> tag found.")
    if __fpga != 0:
        writeError("End of file reached before </Fpga> tag found.")
    if __pass != 0:
        writeError("End of file reached before </pass> tag found.")
        

def checkInvalidFpgaTag(line):
    """Raise exception if malformed/unbalanced <Fpga> tags.
    Check nested tags/

    Keyword arguments:
        line -- Line to check.
    """
    if line[0] != '<' or line[-1] != '>' or \
       line[1:].find('<') != -1 or line[:-2].rfind('>') != -1:
        writeError("found malformed <Fpga>/</Fpga> tag.")
    
    if int(__fpga) == 0:
        checkFpgaNestedTags()
        
    if int(__fpga) > 1:
        writeError("found <Fpga> tag before </Fpga> tag.")
    elif int(__fpga) < 0:
        writeError("found </Fpga> tag before <Fpga> tag.")
            
def checkFpgaNestedTags():
    """Raise exception if malformed/unbalanced nested <Module> tags.
    """
    
    if int(__module) != 0 :
        writeError("found </Fpga> tag before </Module> tag.")
            
def checkInvalidModuleTag(line):
    """Raise exception if malformed/unbalanced <Module> tags.

    Keyword arguments:
        line -- Line to check.
    """

    if line[0] != '<' or line[-1] != '>' or \
       line[1:].find('<') != -1 or line[:-2].rfind('>') != -1:
        writeError("found malformed <Module>/</Module> tag.")
    
    if int(__module) == 0:
        checkModuleNestedTags()
        
    if int(__module) < 0 or int(__module) > 1:
        writeError("found <Module> tag before </Module> tag.")
    elif int(__module) < 0:
        writeError("found </Module> tag before <Module> tag.")

def checkModuleNestedTags():
    """Raise exception if malformed/unbalanced nested <Register> tags.
    """
    
    if int(__register) != 0 :
        writeError("found </Module> tag before </Register> tag.")


def checkInvalidRegisterTag(line):
    """Raise exception if malformed/unbalanced <Register> tags.

    Keyword arguments:
        line -- Line to check.
    """

    if line[0] != '<' or line[-1] != '>' or \
       line[1:].find('<') != -1 or line[:-2].rfind('>') != -1:
        writeError("found malformed <Register>/</Register> tag.")
    
    if int(__register) == 0:
        checkRegisterNestedTags()
    
    #if int(__register) == 1:
    #    checkRegisterSize(line)
        
    strReg = "found <Register> tag before "
    if int(__register) < 0:
        strReg = "found </Register> tag before "
        
    if int(__module) == 0:
        writeError(strReg + "<Module> tag." )
    elif int(__register) > 1:
        writeError( strReg + "</Register> tag." )
    elif int(__register) < 0:
        writeError( strReg + "<Register> tag.")

def checkRegisterSize(line):
    """Raise exception if register size is not 32 or 64.
    """

    idxS = 1 + line.find('=')
    idxF = line.find(',')
    if idxF != -1 :
        strReg = line[int(idxS): int(idxF)]
    else:
        strReg = line[int(idxS): -1]
    
    try:
        num = int(strReg)
        if (int(num) != 16) and (int(num) != 32) and (int(num) != 64):
            writeError('Module "%s":\n\t' %(__moduleName) +
            "Register size error, size is %d. Should be 16, 32, or 64." %(num))
    except:
        writeError('Module "%s":\n\t' %(__moduleName) +
        "Register size %s is not set correctly." %(strReg) )
        
    
    
def checkRegisterNestedTags():
    """Raise exception if malformed/unbalanced nested <BitFiel> tags.
    """
    
    strReg = "found </Register> tag before "
    if int(__module) == 0 :
        writeError( strReg + "</Module> tag.")
    if int(__bitfield) > 0 :
        writeError( strReg + "</BitFiled> tag.")


def checkRegSize(strReg, regName):

    try:
        num = int(strReg)
        if (int(num) != 16) and (int(num) != 32) and (int(num) != 64):
            writeError('Module "%s" register "%s" ' %(__moduleName, regName) +
            "Register size error, size is %d. Should be 16, 32, or 64." %(num))
    except:
        writeError('Module "%s" register "%s" ' %(__moduleName, regName) +
        "Register size %s is not set correctly." %(strReg) )
        

def checkInvalidMemoryTag(line):
    """Raise exception if malformed/unbalanced <Memory> tags.

    Keyword arguments:
        line -- Line to check.
    """

    strReg = 'Module "%s" register "%s" - ' %(__moduleName, __registerName)
    if line[0] != '<' or line[-1] != '>' or \
       line[1:].find('<') != -1 or line[:-2].rfind('>') != -1:
        writeError(strReg + "found malformed <Memory> tag.")
    
    if int(__module) == 0:
        writeError(strReg + 'found <Memory> tag before <Module> tag.')
    elif int(__register) == 0:
        writeError(strReg + 'found <Memory> tag before <Register> tag.')




def checkInvalidBitFieldTag(line):
    """Raise exception if malformed/unbalanced <BitField> tags.

    Keyword arguments:
        line -- Line to check.
    """

    if line[0] != '<' or line[-1] != '>' or \
       line[1:].find('<') != -1 or line[:-2].rfind('>') != -1:
        writeError("found malformed <BitField>/</BitField> tag.")
    
    strBit = "found <BitField> tag before "
    if int(__bitfield) < 0:
        strBit = "found </BitField> tag before "
    
    if int(__module) == 0:
        writeError(strBit + "<Module> tag.")
    elif int(__register) == 0:
        writeError(strBit + "<Register> tag.")
    elif int(__bitfield) > 1:
        writeError(strBit + "</BitField> tag.")
    elif int(__bitfield) < 0:
        writeError(strBit + "<BitField> tag.")

def checkInvalidBitRange(size, low, high):
    """Raise exception if a bit value is not in range.

    Keyword arguments:
        size -- Number of bits in register.
        low  -- Low bit value in range.
        high -- High bit value in range.
    """
    
    retVal = 0
    low = int(low)
    high = int(high)
    try:
        size = int(size)
    except:
        writeError('Module "%s" register "%s":\n\t' %(__moduleName,__registerName) +
        'Register size is not set correctly - "%s".' %(size) )
        retVal = -1
        return retVal
    
    if low < 0:
        writeError('Module "%s" register "%s":\n\t' %(__moduleName,__registerName) +           
            "expected bit value between 0 to %d.  Found %d"
            %(size - 1, low))

    if high > size - 1:
        writeError('Module "%s" register "%s":\n\t' %(__moduleName,__registerName) +
            "expected bit value between 0 to %d.  Found %d"
            %(size - 1, high))
    
    if high < low:
        writeError('Module "%s" register "%s":\n\t' %(__moduleName,__registerName) +
        "high bit %d is less then low bit %d." %(high, low))
            
    return retVal

def checkInvalidBlankLine(line):
    """Raise exception if found unexpected blank line.

    Keyword arguments:
        line -- Line to check.
    """

    if not line:
        raise InvalidValueError("found unexpected blank line.")

def checkInvalidCharacters(line, invalid):
    """Raise exception if invalid character found in line.

    Keyword arguments:
        line    -- Line to check.
        invalid -- Invalid characters to check.
    """
    for char in line:
        if char in invalid:
            writeError('Module "%s" register "%s":\n\t' %(__moduleName,__registerName) + 
                'found invalid character "%c".' %char)


def checkInvalidWordCount(size, exp, line):
    """Raise exception if number of words in line is not correct.

    Keyword arguments:
        size -- Number of words.
        exp  -- Expected number of words.
        line -- Line number in error
    """

    line = int(line)
    exp  = int(exp)
    size = int(size)
    if size != exp:
        raise InvalidValueError(
            "found malformed line at %d.  Invalid word count, expected %d, found %d."
            %(line, exp , size ))
            

def checkAddrBase(regAddr, name):
    """Raise exception if register address is not Mod 4 based.

    Keyword arguments:
        regAddr -- Register address.
    """
    
    try:
        num = int(regAddr,0)
        #if num == 0 :
        #    writeWarning('Module "%s": Register "%s" address is set "0".' 
        #%(__moduleName, name ) )  
    except:
        writeError('Module "%s": Register "%s" address is not set correctly.' 
        %(__moduleName, name ) )  
        
        
    if math.fmod( num, 4) != 0:
            writeError("Module %s address table: address %x is not Mod 4 based." 
            %(__moduleName, num) )

def checkBitRangeOverLap(bitRangeList, name):
    """Raise exception if bit fileds overlap each other.

    Keyword arguments:
        bitRangeList -- List of bit field ranges.
    """
    size = len(bitRangeList)

    if size > 1:
        lastRange = bitRangeList[-1]
        noLastRange = bitRangeList[:-1]
        for range in noLastRange:
            if int(lastRange[0]) >= int(range[1]):
                if int(lastRange[1]) <= int(range[0]):
                    strMod = 'Module "%s" register "%s":\n\t' %(__moduleName,__registerName)
                    strMod += "BitField overlapping"
                    if range[0] == range[1]:
                        rangeStr = " [%s] " %range[0]
                    else :
                        rangeStr = " %s " %range
                    if lastRange[0] == lastRange[1]:
                        lastRangeStr = "[%s]" %lastRange[0]
                    else :
                        lastRangeStr = "%s" %lastRange
                    strMod += rangeStr + lastRangeStr + ' (last field is "%s").' %name
                    writeError(strMod)
 
def checkRWAccess(access, name):       
    """Raise exception if access filed is not 'RW', 'RC','W', or 'R'.

    Keyword arguments:
        access -- Bit access.
        name   -- bit field name
    """

    rw = access.upper()
    for tmp in __rwaccess:
        if tmp == rw:
            break
    else:
        writeError('Module "%s" register "%s" - BitField access "%s" is wrong.\nMust be one of %s.' 
                %(__moduleName,__registerName, access, __rwaccess ) )
    
    if not __dmdRdl :
        if access == "WE" :
            if name[-3:] != "_WE" :
                writeError('Module "%s" register "%s" - wrong bit field name "%s" for "WE" access' 
                    %(__moduleName,__registerName, name ) )

def checkAddrTableHeader(header, headerTuple):
    
    i = 0
    for tmp in header[:3] :
        strTable = tmp.upper() 
        #print strTable
        if strTable != headerTuple[i] : 
            strTable = '\n\tRegister address table in module "%s" - ' %__moduleName             
            strTable += 'header of column #%d must be "%s". Found "%s"' %(i + 1, headerTuple[i], tmp )
            raise InvalidValueError(strTable)
        i += 1
        
    isSkip = False
    isAlt = False
    size = len(header)
    lastTuple = headerTuple[3:]
    i = 0
    if size > 3 :
        lastHeader = header[3:]
        for lst in lastHeader :
            tmp = lst.upper() 
            if tmp not in lastTuple :
                strTable = '\n\tRegister address table in module "%s" - ' %__moduleName             
                strTable += 'column #%d header name "%s" is wrong.' %(i + 4, lst)
                raise InvalidValueError(strTable)
            if tmp == lastTuple[0] :
                isSkip = True
            elif tmp == lastTuple[1] :
                isAlt = True
            i += 1            
    
    return isSkip, isAlt
    
def checkHeaderBitField(header, headerTuple):
    i = 0
    headerSize = len(header)
    tupleSize = len(headerTuple)
    if headerSize < 3 :
        raise InvalidValueError('Module "%s" register "%s": Number of BitField columns must be at least 3 - ' + \
         "BIT FIELD, R/W, DESCRIPTION. Found - %d"
            %(__moduleName, __registerName,headerSize) )
    
    # check last column header
    tmp = header[-1]
    if tmp != headerTuple[-1]:
        writeError('Module "%s" register "%s": Last BitField column header must be DESCRIPTION.' + \
        ' Found - "%s"' %(__moduleName, __registerName, tmp) )
    
    # check first two column headers
    for tmp in header[0:2]:
        strHdr =  tmp.upper() 
        if strHdr != headerTuple[i]:
            strHdr = '\n\tModule "%s" register "%s" - ' %(__moduleName, __registerName)
            strHdr += 'header of column #%d must be "%s". Found "%s"' %(i + 1, headerTuple[i], tmp )
            writeError(strHdr)
        i += 1
        
    resetIdx = -1
    if headerSize > 3:
        #i = 0
        #for tmp in header[2:-1]:
        #    strHdr =  tmp.upper() 
        #    i += 1
        #    if tmp == headerTuple[2]:
        #        resetIdx = i + 1
        #        break
        resetIdx = 1
        
    return resetIdx

def delSpace(strSpc):

    splitTmp = strSpc.split(" ");
    returnStr = "".join(splitTmp)
    return returnStr
     
def isDecStr(strDec):
    if strDec == "" :
        return False
        
    for c in strDec :
        if c not in string.digits :
            return False
    return True

def isHexDecStr(strHex):    
    if strHex == "" :
        return False
    for c in strHex :
        if int(c,16) > len(string.ascii_uppercase):
            return False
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
            if val[0:2].upper() == '0X':
                return "hex"
            else:
                return "string"
        except:
            try:
                intVal = float(val)
                return "double"
            except:
                return "string"

def extraXmlHtmXsl(outFile,regInfo,modAllReg):
    """extraXmlHtmXsl function calls appropriate functions 
       for extra XML, XSL, and HTM file
    
    1. in ./__file.docHtm directory:

           __file.docMain.htm:
               htmContent(modAllReg)

           __file.docConetent.htm
               htmContent(modAllReg)

           RegisterList.xsl
               this file is not depended of __file content
               only __file name is used
               RegListXsl()
           
           __file.docRegListByName.xml
               register list is sorted by name
               xmlAllRegListByName() takes data from __addr_dict 
               
           __file.docRegListByAddr.xml
               register list is sorted by address
               xmlAllRegListByAddr() takes data from __addr_dict 
                                    

           Xml file for ech module in __file.doc
               processModuleTag(line, input, output, indent) 
               write into modFd
               Xml file for ech register in module
                   processRegisterTag(line, input, output, indent) 


    Keyword arguments:
        outFile   - __xslOutFile 
        regInfo   - __regInfo
        modAllReg - __modAllReg
    
    """   
   ##### code              
    try:
        htmContent(modAllReg)
    except:
        sys.stdout.write("\thtmContent aborted.\n")
        
    try:
        RegListXsl()
    except:
        sys.stdout.write("\tRegListXsl aborted.\n")
        
    try:
       xmlAllRegListByName()
    except:
        sys.stdout.write("\txmlAllRegListByName aborted.\n")
        
    try:
       xmlAllRegListByAddr()
    except:
        sys.stdout.write("\txmlAllRegListByAddr aborted.\n")
     

        
def xslOneRegister(output, key, lst):

    # key - <registerkey
    # lst  - list of headers
          
    strReg = '\n<xsl:template match="register%s">' %key
    indent = 0
    writeFile(indent, output, strReg)        
    indent += 2
    strReg = '<h3>'
    writeFile(indent, output, strReg)
    indent += 2
    strReg = '<center>'
    writeFile(indent, output, strReg)
    indent += 2
    #strReg = '<xsl:value-of select="name"/>'
    #writeFile(indent, output, strReg)
    strReg = '<xsl:text> Register: </xsl:text>'
    writeFile(indent, output, strReg)
    strReg = '<a name="{@name}">'
    writeFile(indent, output, strReg)
    indent += 2
    strReg = '<xsl:value-of select="@name"/>'
    writeFile(indent, output, strReg)
    indent -= 2
    writeFile(indent, output, '</a>')
    indent -= 2
    writeFile(indent, output, '</center>')
    indent -= 2
    writeFile(indent, output, '</h3>')
    
    #strReg = '<xsl:apply-templates select="common"/>'
    strReg = """<xsl:apply-templates select="address"/>
  <xsl:apply-templates select="resource_mask"/>
  <xsl:apply-templates select="safe_bits"/>
  <xsl:apply-templates select="register_description"/>"""        
    writeFile(indent, output, strReg)
    
    strReg = '<table border="1">'
    writeFile(indent, output, strReg)
    indent += 2
    strReg = '<tr bgcolor="lightblue">'
    writeFile(indent, output, strReg)
    indent += 2
    strReg = '<th>Bit Field</th>'
    writeFile(indent, output, strReg)
    strReg = '<th>Bit Mask</th>'
    writeFile(indent, output, strReg)
    strReg = '<th>Bit Access</th>'
    writeFile(indent, output, strReg)
    
    size = len(lst)
    for j in range(size) :
        if lst[j] != "base" :
            strReg = '<th>%s</th>' %lst[j].upper()
            writeFile(indent, output, strReg)
    
    strReg = '<th>Description</th>'
    writeFile(indent, output, strReg)
    
    indent -= 2
    writeFile(indent, output, '</tr>')
    strReg = '<xsl:for-each select="bit_field">'
    writeFile(indent, output, strReg)
    indent += 2
    writeFile(indent, output, '<tr>')
    indent += 2
    strReg = '<td><xsl:value-of select="@name"/>     </td>'
    writeFile(indent, output, strReg)
    strReg = '<td><xsl:value-of select="bit_mask"/>  </td>'
    writeFile(indent, output, strReg)
    strReg = '<td><xsl:value-of select="bit_access"/></td>'
    writeFile(indent, output, strReg)
    
    for j in range(size) :
        if lst[j] != "base" :
            strReg = '<td><xsl:value-of select="%s"/></td>' %lst[j]
            writeFile(indent, output, strReg)
    
    strReg = '<td><pre><xsl:value-of select="field_description"/></pre></td>'
    writeFile(indent, output, strReg)
    indent -= 2
    writeFile(indent, output, '</tr>')
    indent -= 2
    writeFile(indent, output, '</xsl:for-each>')
    indent -= 2
    writeFile(indent, output, '</table>')
    strReg = '<br clear="all"/><p/><hr/>'
    writeFile(indent, output, strReg)        
    indent -= 2
    writeFile(indent, output, '</xsl:template>')
        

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


############ html files creation

def htmContent( modAllReg):
    
    ####### main.htm file ########################
    htmFile = __htmpath + "/index.htm"
    try:
        output = open(htmFile, "w")         
    except:
        sys.stderr.write("I/O error %s.\n" %htmFile);
    
    ltxcrdbCopy(__htmpath)    
    
    strReg = """<html>
  <FRAMESET cols="25%, 75%">    
    <FRAMESET rows="50%, 50%">"""
    writeFile(0, output, strReg)
    
    strReg = '<FRAME src="' + __file +'Content.htm" name="moduleList">'
    writeFile(2, output, strReg)
    
    xmlFile = __file +"RegListByName.xml"
    strReg = '<FRAME src="' + xmlFile + '" name="registerList">'
    writeFile(2, output, strReg)
    
    strReg = """    </FRAMESET>
    <FRAME src="" name="registers">
  </FRAMESET>

</html>
"""
    
    writeFile(0, output, strReg)
    output.close()
    #############################################
    
    ####### Content.htm file######################

    htmFile = __htmpath + "/" + __file +"Content.htm"
    try:
        output = open(htmFile, "w")         
    except:
        sys.stderr.write("I/O error %s.\n" %htmFile);

    strReg = """<style type="text/css">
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
  .treeview li.cl ul { display: none; }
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
  .treeview img.i
  {
      border-right: 2px solid; border-bottom: 0.5em solid;
      margin-bottom: -0.5em; vertical-align: middle;
  }
  .treeview a.sc
  {
      position: absolute; top: 0.06em;
      margin-left: -1em; padding: 0; text-decoration: none;
  }

  /* colors */
  .treeview li p,
  .treeview img.i,
  .treeview .sc
  { background: #ffffff; } <!-- items background  white    -->
  .treeview ul.l,
  .treeview li p,
  .treeview img.i
  { border-color: #ffffff; } <!-- underlines  white    -->
  .treeview ul li li,
  .treeview ul li li div
  { border-color: #000000; } <!-- tree lines items black    -->
  .treeview a,
  .treeview a.sc,
  .treeview a.sc:hover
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
      eThis.parentNode.parentNode.parentNode.className = 'cl';
    }
    return false;
  }
</script>
<div class="treeview">
  <ul>
    <li>
      <div><p><a href="#" class="sc" onclick="return UnHide(this)">&#45&#45;</a>
        <a href="#">MODULES</a></p></div>
      <ul>"""        
    
    indent = 0
    writeFile(indent, output, strReg)
    
    indent = 8
    oldindent = indent
    for mod, regList in modAllReg.items() :
        indent = oldindent
        
        #### Start module#########################
        strReg = '<li class="cl">'        
        writeFile(indent, output, strReg)
        
        indent += 2
        writeFile(indent, output, '<div>')
        
        indent += 2
        writeFile(indent, output, '<p>')
        
        indent += 2
        # 43 --> '+'
        # 45 --> '-'
        src = '<a href="#" class="sc" onclick="return UnHide(this)">&#43;</a>'
        writeFile(indent, output,src)
        
        src = '<a href="' + mod + '.xml" target="registers">' + mod + '</a>'
        writeFile(indent, output,src)
        
        indent -= 2
        writeFile(indent, output,'</p>')
        
        indent -= 2
        writeFile(indent, output,'</div>')                        
        
        indentUl = indent
        writeFile(indent, output,'<ul>')        
        ### Start register##############
        for reg in regList :
            indent = indentUl
            indent += 2
            writeFile(indent, output,'<li>')
        
            indent += 2
            writeFile(indent, output,'<div>')
            
            indent += 2
            writeFile(indent, output,'<p>')
            
            src = '<a href="' + reg +'.xml" target="registers">' + reg +'</a>'
            indent += 2
            writeFile(indent, output,src)
            
            indent -= 2
            writeFile(indent, output,'</p>')
            
            indent -= 2
            writeFile(indent, output,'</div>')
            
            indent -= 2
            writeFile(indent, output,'</li>')                                    
        #### End register ###############
            
        indent = indentUl
        writeFile(indent, output, '</ul>')
        
        indent -= 2
        writeFile(indent, output,'</li>')   
        #### End module #################
        
    
    indent = 6
    writeFile(indent, output, '</ul>')
    
    indent -= 2
    writeFile(indent, output,'</li>')   
    
    indent -= 2
    writeFile(indent, output,'</ul>')   
    
    indent -= 2
    writeFile(indent, output,'</div>')   
        



def RegListXsl():
    ####### main.htm file ########################
    htmFile = __htmpath + "/RegisterList.xsl"
    try:
        output = open(htmFile, "w")         
    except:
        sys.stderr.write("I/O error %s.\n" %htmFile);
        
    
    indent = 0
    strReg = """<?xml version="1.0"?>
<xsl:stylesheet version = '1.0'
     xmlns:xsl="http://www.w3.org/1999/XSL/Transform" >

<xsl:variable name="reg">
  <tr>
    <td>"""
    writeFile(indent, output, strReg)     
    
    indent = 6
    strReg = '<a href="' + __file + 'RegListByName.xml" target="registerList">'
    writeFile(indent, output, strReg)
    
    indent += 2    
    strReg = '<b>REGISTER</b>'
    writeFile(indent, output, strReg)
    
    indent -= 2
    writeFile(indent, output, '</a>')
    
    indent -= 2
    writeFile(indent, output, '</td>')
  
    indent = 4
    writeFile(indent, output, '<td>')     
    
    indent += 2
    strReg = '<a href="' + __file + 'RegListByAddr.xml" target="registerList">'
    writeFile(indent, output, strReg)
        
    indent += 2
    strReg = '<b>ADDRESS</b>'
    writeFile(indent, output, strReg)
    
    indent -= 2
    writeFile(indent, output, '</a>')
    
    indent -= 2
    writeFile(indent, output, '</td>')
  
    indent -= 2   
    strReg = '</tr>\n</xsl:variable>\n'
    writeFile(indent, output, strReg)

    strReg = """<xsl:template match="registerList">
<html>
  <body>
    <table>
      <xsl:copy-of select="$reg" />
      <xsl:for-each select="register">
        <tr>
          <td>
            <a href="{@name}.xml" target="registers">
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

    writeFile(0, output, strReg)
    output.close()


def xmlAllRegListByName():

    htmFile = __htmpath + "/" + __file +"RegListByName.xml"
    try:
        output = open(htmFile, "w")         
    except:
        sys.stderr.write("I/O error %s.\n" %htmFile);
            
    indent = 0
    strReg = '<?xml version="1.0"?>'
    writeFile(indent, output, strReg)
    
    strReg = '<?xml-stylesheet href="./' + 'RegisterList.xsl' + '" type="text/xsl"?>'
    writeFile(indent, output, strReg)
    
    indent = 2
    strReg = '<registerList>'
    writeFile(indent, output, strReg)
    
    ## __addr_dict is a {reg_name:[address,description]}
    regNameSortList = sorted(__addr_dict.keys())
    
    ## output list by registe name sorting
    for regName  in regNameSortList :
        regAddrDesc = __addr_dict[regName]
    
        indent = 4
        strReg = '<register name="' + regName + '">'
        writeFile(indent, output, strReg)
        
        indent += 2
        strReg = '<address>'
        writeFile(indent, output, strReg)
        
        strReg = regAddrDesc[0]
        indent += 2
        writeFile(indent, output, strReg)
        
        indent -= 2
        strReg = '</address>'
        writeFile(indent, output, strReg)
        
        indent -= 2
        strReg = '</register>'
        writeFile(indent, output, strReg)

    indent = 2
    strReg = '</registerList>'
    writeFile(indent, output, strReg)


def xmlAllRegListByAddr():

    htmFile = __htmpath + "/" + __file +"RegListByAddr.xml"
    try:
        output = open(htmFile, "w")         
    except:
        sys.stderr.write("I/O error %s.\n" %htmFile);
            
    indent = 0
    strReg = '<?xml version="1.0"?>'
    writeFile(indent, output, strReg)
    
    strReg = '<?xml-stylesheet href="./' + 'RegisterList.xsl' + '" type="text/xsl"?>'
    writeFile(indent, output, strReg)
    
    indent = 2
    strReg = '<registerList>'
    writeFile(indent, output, strReg)
    
    ## __nameByAddr_dict is a {address:regName}
    regAddrSortList = sorted(__nameByAddr_dict.keys())
    
    ## output list by registe name sorting
    for regAddr  in regAddrSortList :
        regName = __nameByAddr_dict[regAddr]
    
        indent = 4
        strReg = '<register name="' + regName + '">'
        writeFile(indent, output, strReg)
        
        indent += 2
        strReg = '<address>'
        writeFile(indent, output, strReg)
        
        strReg = regAddr
        indent += 2
        writeFile(indent, output, strReg)
        
        indent -= 2
        strReg = '</address>'
        writeFile(indent, output, strReg)
        
        indent -= 2
        strReg = '</register>'
        writeFile(indent, output, strReg)

    indent = 2
    strReg = '</registerList>'
    writeFile(indent, output, strReg)


#//////////////////////// main     
if __name__ == "__main__":
    """Main entry."""

    handleMain(sys.argv[1:])
