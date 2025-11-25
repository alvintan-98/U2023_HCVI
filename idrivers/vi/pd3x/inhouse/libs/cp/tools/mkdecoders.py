#!/usr/bin/python3
import os, sys, re
import lxml.etree as etree
import pprint
import time

debug = 0

class DecoderInfo(dict):
    def __missing__(self, key):
        value = self[key] = type(self)()
        return value


def bitMask(hi, lo):
  mask1 = ~0 << hi
  mask2 = ~(~0 << lo)
  mask3 = ~(1 << hi)
  
  mask1 = mask1 & mask3
  return ~(mask1 | mask2)


def mkDecoder(xmlFile, section):
    fieldPrefix = "FIELD_"
    decoderInfo = DecoderInfo()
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
        text = text.replace("...","    ")
        text = text.replace("<0>","{0}")
        text = text.replace("<1>","{1}")
        text = text.replace("<2>","{2}")
        text = text.replace("<3>","{3}")
        text = text.replace("<4>","{4}")
#        print text
        root = etree.fromstring(text)

    if root.find('register_description') == None:
        return None
    
    if debug:
        print((etree.tostring(root, pretty_print=True)))

    decoderInfo['name'] = root.attrib.get('name').rstrip('\n').strip()
    decoderInfo['fields'] = []

    page = root.find("page").text
    
    if 1:
        for field in root.findall(".//bit_field"):
            name = field.get('name')
            if name == "": name = 'RESERVED' 
            hi, lo = field.find("bitrange").text.strip().rstrip('\n').split(':')
            
            shift = 0 # qqq
            hi = int(hi) + shift
            lo = int(lo) + shift
            
            if '_WE' in name:
                continue
            
            bits = hi - lo + 1
            nibbles = (bits + 3) / 4
            nameLen = max(4, len(name) + 1)
            nameLen = max(nibbles+1, nameLen)

            decoderInfo['fields'].append({'name': name , 'len':nameLen, 'nibbles':nibbles, 'hi': hi, 'lo': lo})

    text = []
    text.append('################################################################################')
    text.append('#')
    text.append('class %s:' % decoderInfo['name'])
    text.append('')
    text.append('    @staticmethod')
    text.append('    def description():')
    
    #section  = "SEG1." + decoderInfo['name'][0:2]

    fmt = []
    fields = []
    dashes = []
    for field in decoderInfo['fields']:
        fmt.append('%' + '%d' % (field['len']) + 's')
        fields.append(field['name'])
        dashes.append('-' * (field['len'] - 1))

    fields = tuple(fields)
    dashes = tuple(dashes)

    fmt = ''.join(fmt)

    text.append("        return ['%s' %s %s,'%s' %s %s]" % (fmt, '%', fields, fmt, '%', dashes))

    text.append('')
    text.append('    @staticmethod')
    text.append('    def decode(%s):' % decoderInfo['name'])
    text.append('')
    if 1:
        for field in decoderInfo['fields']:
            mask = section + '.' + decoderInfo['name'] + '_' + field['name']
            offset = mask + '_' + 'OFFSET'
            text.append('        %s = (%s & %s) >> %s' % (fieldPrefix+field['name'], decoderInfo['name'], mask, offset))
    else:
        for field in decoderInfo['fields']:
            mask = hex(bitMask(field['hi'],field['lo']))
            offset = field['lo'] 
            text.append('        %s = (%s & %s) >> %s' % (fieldPrefix+field['name'], decoderInfo['name'], mask, offset))

    args = []
    for field in decoderInfo['fields']:
        args.append('ltoa(%s)[-%s:]' % (fieldPrefix+field['name'], field['nibbles']))

    fields = ','.join(args)
    text.append('')
    text.append("        return ['%s' %s (%s)]" % (fmt, '%', fields))
    
    decoderInfo['decoder']= text
    
    return decoderInfo


import os

def makeDecoders(paths):
 
    decoders = DecoderInfo()
    
    for path in paths:
        sections = paths[path] 
        for section in sections:
            for root, dirs, files in os.walk(path + '/' + section[0] +  '/' + section[1]):
    #            print root,dirs,files
                for file in files:
                    if file.endswith(".xml"):
                       decoder = mkDecoder(os.path.join(root, file), section[2])
                       if decoder != None:
                           decoders[decoder['name']] = decoder['decoder']

    keys = sorted(decoders.keys())
    
    keyLen = 0
    for key in keys:
        keyLen = max(keyLen, len(key))
    
    
    print("#!/usr/bin/python3")
    print("#", time.strftime("%c"))
    print("from .tbus import *")
    print("from ..generic.registry import registry")
    print("from ..generic.utils import ltoa")
    
    if 1:
        for key in keys:
            print('\n'.join(decoders[key]))
            print()
    if 1:
        print("#################################################################################")
        for key in keys:
            print("registry['decoders']['generic']['%s'] %*s %s, %s" % ( key,keyLen-len(key)+1,'=', key+'.description', key+'.decode')) 



################################################################################
# main
################################################################################
def main():
    target_name =  os.environ['TARGET_NAME']
    if len(sys.argv) == 2:
        target_name = sys.argv[1]
    
    paths = {
        
     '/opt/ltx/releases/'+target_name+'/inhouse/XDB/html/PHX/PHX_PD3x' :   [
                                                                         
    ("SEG0","CPI_Seg0_Page01","CPIN"),
    ("SEG0", "CPI_Itr_Control_S0"            ,"CPIN"),
    ("SEG0", "CPI_Seg0_Event"                ,"CPIN"),
    ("SEG0", "CPI_Seg0_Debug"                ,"CPIN"),
    ("SEG0", "CPI_Seg0_Pg48_to_SegIF_pg0_S1" ,"CPIN"),
    ("SEG0", "CPI_Seg0_Serial_S1"            ,"CPIN"),
    ("SEG0", "CPI_Itr_Control_S1"            ,"CPIN"),
    ("SEG0", "CPI_Dbg_Segment_S1"            ,"CPIN"),

    
    ("SEG1","CPI_SegIF_Pg0","SEG"),
    ("SEG1","GLOBAL", "SEG"),
    ("SEG1","MEAS", "SEG"), 
    ("SEG1","FORCE", "SEG"),
    ("SEG1","CONN", "SEG"),
    ("SEG1","CHAN", "SEG"),
    ("SEG1","COMPARE", "SEG"),
    ("SEG1","PMU", "SEG"),
    ("SEG1","LBILA", "SEG"),
    
   ] 

    }

    makeDecoders(paths = paths)

if __name__ == "__main__":
    main()
    

