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

#        print regHelp['name'], regHelp['address'], regHelp['description']['short'], '\n'.join(text)
        return regHelp['name'], regHelp['address'], regHelp['description']['short'], '\n'.join(text)
#

# CPI_SegIF_Page0      CPI_SegRemote_Page31  LBILA                  MPAT_PIN_CFG_Pg15                 MPAT_VEC_LOAD_Pg14  XPAT_CAPTURE_CFG_Pg7  XPAT_LVL_PgB
# CPI_SegIF_Serial     DG                    MPAT_CAPTURE_CFG_Pg17  MPAT_SEQ_CFG_Pg16                 WG                  XPAT_CTL_Pg1_Pg3      XPAT_PE_CEN_Pg8
# CPI_SegRemote_Page0  GLOBAL                MPAT_CTL_Pg11_Pg13     MPAT_SegIF_Pg10_to_CPI_SegIF_Pg0  XPAT_ADC_PgA        XPAT_DECOMP_PgC       XPAT_PE_CH_Pg9


import os

def makeHelp(path):
    sections = [
        ("DMD", "ICSys"      , "DMD.DPIN96_IC"),
        ("DMD", "ICVPM"      , "DMD.DPIN96_IC"),
        ("DMD", "ICEPP"      , "DMD.DPIN96_IC"),
        ("DMD", "ICHA"       , "DMD.DPIN96_IC"),
        ("DMD", "ICHB"       , "DMD.DPIN96_IC"),
         ("DMD", "ICHC"       , "DMD.DPIN96_IC"),
        ("DMD", "ICHA_32meg" , "DMD.DPIN96_IC_32MEG"),
        
        ("DMD", "ICSys_32meg", "DMD.DPIN96_IC_32MEG"),
       
        ("DMD", "VMC"       , "DMD.DPIN96_VMC"),
        ("DMD", "VMC_32meg" , "DMD.DPIN96_VMC_32MEG"),

         
        ("DMD", "OMNIL"     , "DMD.DPIN96_OMNI"),
        ("DMD", "OMNIH"     , "DMD.DPIN96_OMNI"),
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



def makeRegList(path):
    sections = [
        ("DMD", "ICSys"      , "DMD.DPIN96_IC"),
        ("DMD", "ICVPM"      , "DMD.DPIN96_IC"),
        ("DMD", "ICEPP"      , "DMD.DPIN96_IC"),
        ("DMD", "ICHA"       , "DMD.DPIN96_IC"),
        ("DMD", "ICHB"       , "DMD.DPIN96_IC"),
         ("DMD", "ICHC"       , "DMD.DPIN96_IC"),
        ("DMD", "ICHA_32meg" , "DMD.DPIN96_IC_32MEG"),
        
        ("DMD", "ICSys_32meg", "DMD.DPIN96_IC_32MEG"),
       
        ("DMD", "VMC"       , "DMD.DPIN96_VMC"),
        ("DMD", "VMC_32meg" , "DMD.DPIN96_VMC_32MEG"),

         
        ("DMD", "OMNIL"     , "DMD.DPIN96_OMNI"),
        ("DMD", "OMNIH"     , "DMD.DPIN96_OMNI"),
]
    regHelp = RegHelp()

    for section in sections:
        for root, dirs, files in os.walk(path + '/' + section[0] +  '/' + section[1]):
            for file in files:
                if file.endswith(".xml"):
                   name, description, text = mkRegHelp(os.path.join(root, file))
                   if name != None:
                       regHelp[name].update({'description':description, 'text':text })

        keys = sorted(regHelp.keys())
        for key in keys:
            print("peek --raw %-12s" % key)

    

################################################################################
# main
################################################################################
def main():
    target_name =  os.environ['TARGET_NAME']
    if len(sys.argv) == 2:
        target_name = sys.argv[1]

    path = '/opt/ltx/releases/'+target_name+'/inhouse/XDB/html/PHX/DPIN96/'
    makeHelp(path)
#    makeRegList(path)

if __name__ == "__main__":
    main()
    