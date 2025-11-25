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

def makeDecoders(path):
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
    decoders = DecoderInfo()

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

    path = '/opt/ltx/releases/'+target_name+'/inhouse/XDB/html/PHX/DPIN96/'
    makeDecoders(path)

if __name__ == "__main__":
    main()
    

