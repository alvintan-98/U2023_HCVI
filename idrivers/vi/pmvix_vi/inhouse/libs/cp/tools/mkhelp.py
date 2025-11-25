#!/usr/bin/python3
import os, sys, re
import lxml.etree as etree
import textwrap
import time

class RegHelp(dict):
    def __missing__(self, key):
        value = self[key] = type(self)()
        return value

def mkRegHelp(xmlFile):
#    print xmlFile
    regHelp = RegHelp()
    if 0:
        try:
            xml = etree.parse(xmlFile)
        except etree.ParseError:
           return None
        root = xml.getroot()

    else:
        with open(xmlFile) as f:
            text = f.read()
        text = text.replace("<N>","{N}")
        text = text.replace("<n>","{N}")
        text = text.replace(" & ","and")
        text = text.replace("&"," and ")
        text = text.replace("\t","    ")
        text = text.replace("<VOH"," less than VOH")
#        print text
        root = etree.fromstring(text)


    if root.find('register_description') == None:
        return None, 0 , "" ,""
    
    if 0:
        print((etree.tostring(root, pretty_print=True)))

    regHelp['name'] = root.attrib.get('name').rstrip('\n').strip()

            
    regHelp['address'] = None

    regHelp['resources'] = ""
    regHelp['description']['short'] = ""
    regHelp['description']['long'] = []
    regHelp['fields'] = []

    wrap = True
    wrap = False
    if 1:
        node = root.find('address')
        try:
            regHelp['address'] = int(node.text,16)
        except:
            regHelp['address'] = 0x218 ##qqq    
#
    if 1:
        node = root.find('register_description')
        text = [x.strip(' ') for x in node.text.split('\n')]
        
        for line in text:
            match = re.match('---', line)
            if match:
                wrap = False
                break
        
#        if len(text) > 10:
#            wrap = False

        text = [x for x in [x.strip(' ') for x in node.text.split('\n')] if not re.match(r'^\s*$', x)]

        regHelp['description']['short'] = text[0]
        if wrap == True:
            regHelp['description']['long'] = ' '.join(text[1:])
        else:    
            regHelp['description']['long'] = text[1:]

        for field in root.findall(".//bit_field"):
            name = field.get('name')
            if name == "": name = 'RESERVED'
            
            hi, lo = field.find("bitrange").text.strip().rstrip('\n').split(':')
            shift = 0 # qqq
            hi = int(hi) + shift
            lo = int(lo) + shift
            if lo == hi:
                bits = "%02d" % lo
            else:
                bits = "%02d:%02d" % (hi, lo)
                

            text = [x.strip() for x in field.find("field_description").text.split('\n')]
            description = [""]
            if "_WE" in name:
                for line in text:
                    match = re.match('Control bits.*- (.*)', line)
                    if match:
                        description = ['WE ['+ match.group(1) + ']']
                        pass
            else:
                description = [x.strip() for x in text]
                description = [x for x in description if not re.match(r'^\s*$', x)]
                description[0] = description[0][0].upper() + description[0][1:]

            regHelp['fields'].append({'name': name , 'bits': bits, 'description': description })

    text = []
    if 1:
        text.append("    %s - %s" % (regHelp['name'], regHelp['description']['short']))
        text.append("")
        wrapper = textwrap.TextWrapper()

        if 1:
            wrapper.initial_indent = "        "
            wrapper.subsequent_indent = "        "
            wrapper.width = 96
            wrapper.fix_sentence_endings = False
            if wrap:
                regHelp['description']['long'] = wrapper.wrap(regHelp['description']['long'])
            else:
                lines = regHelp['description']['long']
                regHelp['description']['long'] = []
                for line in lines:
                    regHelp['description']['long'].append('        '+line)   
                pass
            if len (regHelp['description']['long']) < 100:
                for line in regHelp['description']['long']:
                    text.append(line)


        maxDescriptionLen = 12
        maxNameLen = 5
        maxBitsLen = 5

        for item in regHelp['fields']:
            maxBitsLen = max(maxBitsLen, len (item['bits']))
            maxNameLen = max(maxNameLen, len (item['name']))
            for line in item['description']:
                maxDescriptionLen = max(maxDescriptionLen, len(line))
       
        maxDescriptionLen = maxDescriptionLen + 1

        text.append("")
        header = "        %*s | %-*s | %-*s" % (maxBitsLen, 'Bit', maxNameLen, 'Name', maxDescriptionLen, 'Description')
        spacer = "        %*s-+-%-*s-+-%-*s" % (maxBitsLen, '-' * maxBitsLen, maxNameLen, '-' * maxNameLen, maxDescriptionLen, '-' * maxDescriptionLen)


        text.append(spacer)
        text.append(header)
        text.append(spacer)

        if 1:
            # print regHelp['fields']
            for item in regHelp['fields']:
                text.append("        %*s | %-*s | %-*s" % (maxBitsLen, item['bits'], maxNameLen, item['name'], maxDescriptionLen, item['description'][0]))
                for line in item['description'][1:]:
                    text.append("        %*s | %-*s | %-*s" % (maxBitsLen, '', maxNameLen, '', maxDescriptionLen, line))
                text.append(spacer)

        #print regHelp['name'], regHelp['address'], regHelp['description']['short'], '\n'.join(text), regHelp['resources']
        return regHelp['name'], regHelp['address'], regHelp['description']['short'], '\n'.join(text)
#



import os

def makeHelp(path):
    sections = [
   ("SEG1", "CPI_SegIF_Page0",       "CPIN"),
   ("SEG1", "CPI_SegRemote_Page0",   "CPIN"),
   ("SEG1", "CPI_SegIF_Serial",      "CPIN"),
   ("SEG1", "DPS_FPGA_Common_Page1", "HAWK"),
   ("SEG1", "DDS",                   "HAWK"),
   ("SEG1", "DDR2_Memory_Page2",     "HAWK"),
   ("SEG1", "AD5560_REGS",           "HAWK"),
   ("SEG1", "ALARM_REGS",            "HAWK"),
   ("SEG1", "DPS_WAVE_REGS",         "HAWK"),
   ("SEG1", "GLOB_MEASURE",          "HAWK"),
   ("SEG1", "DAC_PCL_VALUES",        "HAWK"),
   ("SEG1", "DPS_MEASURE",           "HAWK"),
   ("SEG1", "PVM_MEASURE",           "HAWK"),
   ("SEG1", "PCL_MEASURE",           "HAWK"),
   ("SEG1", "PORT_EXP_REGS",         "HAWK"),
   ("SEG1", "LBW_TMU_REGS_Page8",    "HAWK"),
   ("SEG1", "OVERLOAD_PROT",         "HAWK"),
   ("SEG1", "CURRENT_CLAMPS",        "HAWK"),
   ("SEG1", "TRIGGER_STATUS",        "HAWK"),
]
    regHelp = RegHelp()

    for section in sections:
        for root, dirs, files in os.walk(path + '/' + section[0] +  '/' + section[1]):
            for file in files:
                if file.endswith(".xml"):
                   name, address, description, text = mkRegHelp(os.path.join(root, file))
                   if name != None:
                       regHelp[name].update({'address':address, 'description':description, 'text':text })

    keys = sorted(regHelp.keys())
    print("#!/usr/bin/python3")
    print("#", time.strftime("%c"))  
    print("from ..generic.registry import registry")
    print("from  ..generic.utils import nohup")
    if 1:
        for key in keys:
            print("")
            print("#################################################################################")
            print("registry['help']['reg']['%s']='''" % key)
            print() 
            print("    0x%04X:%s " % (regHelp[key]['address'], regHelp[key]['text']))
            print("'''")

    if 1:
        keyLen = 0
        descriptionLen = 0
        for key in keys:
            keyLen = max(keyLen, len(key))
            descriptionLen = max(descriptionLen, len(regHelp[key]['description']))

        print("#################################################################################")
        print("registry['help']['regs']='''")
        print("%-*s | %8s | %-*s" % (keyLen, 'Name', "Address", descriptionLen, 'Description'))
        print("%-*s-+%10s+-%-*s" % (keyLen, '-' * keyLen,"---------", descriptionLen, '-' * descriptionLen))
        for key in keys:
            print("%-*s |  0x%04x  | %-*s" % (keyLen, key, regHelp[key]['address'], descriptionLen, regHelp[key]['description']))
        print("'''")
    if 1:
        print()
        print("def reghelp(params):")        
        print('    nohup ("firefox file:///opt/ltx/releases/$TARGET_NAME/inhouse/XDB/html/PHX/PHX_VIS72/index.htm")')
        print()
        print("registry['commands']['regs'] = reghelp, 'HTML register help'")

      

################################################################################
# main
################################################################################
def main():
    target_name =  os.environ['TARGET_NAME']
    if len(sys.argv) == 2:
        target_name = sys.argv[1]
    path = '/opt/ltx/releases/'+target_name+'/inhouse/XDB/html/PHX/PHX_VIS72'
    makeHelp(path)
#    makeRegList(path)

if __name__ == "__main__":
    main()
    
