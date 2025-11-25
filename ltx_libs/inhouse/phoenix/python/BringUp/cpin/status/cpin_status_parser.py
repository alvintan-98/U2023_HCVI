#!/usr/bin/python3
import cpin_status


#global GUImode, ErrCurrent, VIdesc, VIcommand, VIvalue, VIerr, VIsel

# To control are we running from GUI
GUImode = True

# To get access to errors
ErrCurrent = None

VIdesc = cpin_status.VIdesc
VIcommand = cpin_status.VIcommand
VIvalue = cpin_status.VIvalue
VIerr = cpin_status.VIerr
VIsel = cpin_status.selectedInstrumentInfo

# This block contains global variables

# This block contains definitions of command functions
# and validation functions


#-------------JTAG functions------------------
def jtag(arg):
    if(not jtag_val(arg)):
        return False

    values = getRawValues(arg)

    val = toInt(values[0])

    seg1 = False
    seg2 = False

    if(len(values) == 2):
        seg = values[1]
        if(seg.lower() == "all" or seg == "12" or seg == "21"):
            seg1 = True
            seg2 = True
        elif(toInt(seg) == 1):
            seg1 = True
        elif(toInt(seg) == 2):
            seg2 = True
    if(len(values) == 3):
        seg1 = True
        seg2 = True

    return cpin_status.setJtag(val,seg1,seg2)



def jtag_val(values_string):
    values = getRawValues(values_string)
    if(len(values) <= 1):
        globals()["ErrCurrent"] = "JTAG ERROR: Too few arguments"
        if not GUImode:
            print(ErrCurrent)
        return False
    elif(len(values) == 2):
        val = toInt(values[0])
        seg = values[1]

        if(val < 0 or val > 100):
            globals()["ErrCurrent"] = "JTAG ERROR: Value out of range"
            if not GUImode:
                print(ErrCurrent)
            return False

        if(not (toInt(seg) == 1 or toInt(seg) == 2 or seg.lower() == "all" or seg == "12" or seg == "21")):
            globals()["ErrCurrent"] = "JTAG ERROR: Wrong value for segment block"
            if not GUImode:
                print(ErrCurrent)
            return False

    elif(len(values) == 3):
        val = toInt(values[0])
        seg1 = toInt(values[1])
        seg2 = toInt(values[2])

        if(val < 0 or val > 100):
            globals()["ErrCurrent"] =  "JTAG ERROR: Value out of range"
            if not GUImode:
                print(ErrCurrent)
            return False

        if(not ((seg1 == 1 and seg2 == 2) or (seg1 ==2 and seg2 == 1)) ):
            globals()["ErrCurrent"] = "JTAG ERROR: Wrong value for segment block"
            if not GUImode:
                print(ErrCurrent)
            return False
    else:
        globals()["ErrCurrent"] =  "JTAG ERROR: Too many arguments"
        if not GUImode:
            print(ErrCurrent)
        return False

    return True
#-------------End-----------------------------

#-------------I2C functions------------------
def i2c(arg):
    if(not i2c_val(arg)):
        return False

    values = getValues(arg)

    if(len(values) != 1):
        globals()["ErrCurrent"] = "I2C ERROR: Too many arguments"
        if not GUImode:
            print(ErrCurrent)
        return False

    return cpin_status.setI2c(values[0])

def i2c_val(values_string):
    values = getValues(values_string)


    for arg in values:
        if(arg < 0 or arg > 1000):
            globals()["ErrCurrent"] = "I2C ERROR: Value out of range"
            if not GUImode:
                print(ErrCurrent)
            return False

    return True
#-------------End-----------------------------

#-------------SPI functions------------------
def spi(arg):
    if(not spi_val(arg)):
        return False

    values = getValues(arg)

    if(len(values) != 1):
        globals()["ErrCurrent"] = "SPI ERROR: Too many arguments"
        if not GUImode:
            print(ErrCurrent)
        return False

    return cpin_status.setSpi(values[0])

def spi_val(values_string):
    values = getValues(values_string)


    for arg in values:
        if(arg < 0 or arg > 100):
            globals()["ErrCurrent"] = "SPI ERROR: Value out of range"
            if not GUImode:
                print(ErrCurrent)
            return False

    return True
#-------------End-----------------------------

#-----------Standard Functions----------------

def help(arg):
    if not GUImode:
        print("Slot <value>        Sets the slot to view the CPIn. Legal <value> are")
        print("                0-19    Normal system slots")
        print("                20        THCTL")
        print("                THCTL    Set to slot 20")
        print("            Set this to slot 20 as the default when the tool comes up")
        print("")
        print("JTAG <value><segment>    Sets the JTAG speed. Legal <value> is 0 10 100")
        print("            if <value> is")
        print("                0 to <20:    Set to 10.42 MHz")
        print("               20 to <30:    Set to 20.83 MHz")
        print("               30 to <40:    Set to 31.25 MHz")
        print("               40 to 100:    Set to 62.5  MHz")
        print("")
        print("            <segment> accept the following inputs:")
        print("             1: Segment 1")
        print("             2: Segment 2")
        print("             1 2: Both segments 1 & 2")
        print("             All: Both segments 1 & 2")
        print("")
        print("SPI <value>        Sets the SPI speed. Legal <value> is 0 to 100")
        print("")
        print("            If <value> is")
        print("                   0 to <20: Set to 10.42  kHz")
        print("               20 to <30: Set to 20.83  kHz")
        print("               30 to <60: Set to 31.25  kHz")
        print("               60 to >60: Set to 62.5   kHz")
        print("")
        print("I2C <value>        Sets the I2C speed. Legal <value> is 0 to 1000")
        print("")
        print("            If <value> is")
        print("                   0 to <200: Set to 100  kHz")
        print("              200 to <500: Set to 400  kHz")
        print("              500 to 1000: Set to 1000 kHz")

    return True


def refresh():
    return cpin_status.refresh()

def block(arg):
    return True

#-------------End-----------------------------
# This block contains connections between
# command promt functions and real functions
command = {
        "jtag" : "jtag",
        "spi"  : "spi",
        "i2c"  : "i2c",
        # Standard functions
        "?"    : "help",
        "help" : "help",
        "ref"  : "refresh",
        "block": "block",
        }

#------------------------------Parser Block----------------------------------------
import re

# Utility functions
def toInt(arg):
    if(re.match("^0x[0-9a-f]+$",arg) != None):
        return int(arg,16)
    elif(re.match("^b[0-1]+$",arg) != None):
        bin_arg = arg.replace("b","")
        return int(bin_arg,2)
    elif(re.match("^[\-0-9]+$",arg)):
        return int(arg,10)
    elif(re.match("^[a-zA-Z]{1,1}$",arg)):
        return ord(arg)
    else:
        return -1

def getValues(values):
    dash_w_space = " *-{1,} *"
    dash_wo_space = "-"

    values_1 = re.sub(dash_w_space,dash_wo_space,values)

    to_w_space = " *to *"
    to_wo_space = "-"

    values_2 = re.sub(to_w_space,to_wo_space,values_1)

    comma_w_space = " *\.\. *"
    comma_wo_space = "-"

    values_0 = re.sub(comma_w_space, comma_wo_space, values_2).split()
    # TODO : Find and replace names with values

    values_arr = []

    for val in values_0:
        # No slashes detected
        if(val.find("-") == -1 or val.startswith("-")):
            values_arr.append(toInt(val))
        # Working with range
        else:
            val_arr = val.split("-")
            val_int_arr = []
            [val_int_arr.append(toInt(x)) for x in val_arr]

            max_val = max(val_int_arr)
            min_val = min(val_int_arr)
            val_range = list(range(min_val,max_val+1))

            values_arr.extend(val_range)

    unique_list = list(set(values_arr))
    return unique_list

def getRawValues(values):
    dash_w_space = " *-{1,} *"
    dash_wo_space = "-"

    values_arr = re.sub(dash_w_space,dash_wo_space,values).split()

    return values_arr

# This block contains definition of parser function
# which looks for command name in command[] array
# and calls function bounded to it
def parse(line):

    # Resetting CurrentError stack
    globals()["ErrCurrent"] = None

    # If line is empty it's mean enter pressed on empty cmd line
    if(len(line) < 1):
        return False

    cmd_arr = line.lower().split(' ')


    # Finding all commands in parse line
    index_arr = []
    for ind, cmd in enumerate(cmd_arr):
        if(cmd in command):
            index_arr.append(ind)

    if(len(index_arr) < 1):
        globals()["ErrCurrent"] = "ERROR: No legal commands found"
        if not GUImode:
            print(ErrCurrent)
        return False

    if(not(0 in index_arr)):
        globals()["ErrCurrent"] =  "ERROR: Command chain must start with command"
        if not GUImode:
            print(ErrCurrent)
        return False

    # Preaparing command and value dictionary
    cmd_temp = dict()
    start_interval = 0
    end_interval = 0

    exec_cmd = []
    exec_arg = []

    for index,val in enumerate(index_arr):
        start_interval = index_arr[index] + 1

        if(index != len(index_arr)-1):
            end_interval = index_arr[index+1]
        else:
            end_interval = len(cmd_arr)

        cmd_temp[cmd_arr[val]] = "".join([" %s" % cm
            for cm in cmd_arr[start_interval:end_interval]])

        exec_cmd.append(command[cmd_arr[val]])
        exec_arg.append(cmd_temp[cmd_arr[val]])

        #(command[cmd_arr[val]])(cmd_temp[cmd_arr[val]])

    for index,curr_cmd in enumerate(exec_cmd):
        validator = exec_cmd[index]+"_val"
        if(validator in globals()):
            if(not (globals()[validator])(exec_arg[index])):
                globals()["ErrCurrent"] = "ERROR: Wrong syntax"
                if not GUImode:
                    print(ErrCurrent)
                return False

    for index,curr_cmd in enumerate(exec_cmd):
        if(not (globals()[exec_cmd[index]])(exec_arg[index])):
            globals()["ErrCurrent"] = "ERROR: Some commands are not executed"
            if not GUImode:
                print(ErrCurrent)
            return False

    return True


#Sample call of parser function

def startLoop():
    cpin_status.refresh()

    prompt = "Enter command : "
    command = ""

    while(True):
        command = input(prompt)
        if(
                command == "e" or
                command == "E" or
                command == "exit"
                ):

            return

        parse(command)

if __name__ == "__main__":
    startLoop()
