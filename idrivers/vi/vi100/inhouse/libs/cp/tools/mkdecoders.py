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
        text = text.replace("&gt;",">")
        text = text.replace("&lt;","less than")
        text = text.replace("<N>","{N}")
        text = text.replace("<n>","{N}")
        text = text.replace(" & ","and")
        text = text.replace("&amp;","&")
        text = text.replace("&","and")
        text = text.replace("\t","    ")
#        print text
        root = etree.fromstring(text)

    if root.find('register_description') == None:
        return None
    
    if debug:
        print(etree.tostring(root, pretty_print=True))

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
            nibbles = (bits + 3) // 4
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
    text.append('')
    
    decoderInfo['decoder']= text
    
    return decoderInfo


import os

def makeDecoders(path):
    sections = [
        ("SEG0",   "CPI_Seg0_Page01",      "SEG0.CPIN"),
        ("SEG1",   "CPI_SegIF_Page0",      "SEG1.CPIN"),
        ("SEG1",   "CPI_SegIF_Serial",     "SEG1.CPIN"),

        ("SEG1",   "AWG",                  "SEG1.VIC" ),
        ("SEG1",   "CPI_SegIF_Pg0",        "SEG1.VIC" ),
        ("SEG1",   "CPI_SegRemote_Page31", "SEG1.VIC" ),
        ("SEG1",   "GLOBAL",               "SEG1.VIC" ),
        ("SEG1",   "FCM",                  "SEG1.VIC" ),
        ("SEG1",   "RAIL",                 "SEG1.VIC" ),
        ("SEG1",   "CONNECT",              "SEG1.VIC" ),
        ("SEG1",   "CNV_CTL",              "SEG1.VIC" ),
        ("SEG1",   "TMU",                  "SEG1.VIC" ),
        ("SEG1",   "CAL",                  "SEG1.VIC" ),
        ("SEG1",   "XADC",                 "SEG1.VIC" ),
        ("SEG1",   "DDRMEM",               "SEG1.VIC" ),
        ("SEG1",   "LBILA",                "SEG1.VIC" ),
        ("SEG1",   "RSC_CTRL",             "SEG1.RSC" ),

        # using the same register definitions in SEG1
        #("SEG2",   "CPI_SegIF_Page0",      "SEG2.CPIN"),
        #("SEG2",   "CPI_SegIF_Serial",     "SEG2.CPIN"),
        #("SEG2",   "CPI_SegRemote_Page31", "SEG2.VIC" ),
        #("SEG2",   "GLOBAL",               "SEG2.VIC" ),
        #("SEG2",   "FCM",                  "SEG2.VIC" ),
        #("SEG2",   "RAIL",                 "SEG2.VIC" ),
        #("SEG2",   "CONNECT",              "SEG2.VIC" ),
        #("SEG2",   "CNV_CTL",              "SEG2.VIC" ),
        #("SEG2",   "TMU",                  "SEG2.VIC" ),
        #("SEG2",   "CAL",                  "SEG2.VIC" ),
        #("SEG2",   "XADC",                 "SEG2.VIC" ),
        #("SEG2",   "DDRMEM",               "SEG2.VIC" ),
        #("SEG2",   "LBILA",                "SEG2.VIC" ),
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
    
    
    print ("#!/usr/bin/python3")
    print ("#%s" % (time.strftime("%c")))
    print ("from .tbus import *")
    print ("from ..generic.registry import registry")
    print ("from ..generic.utils import ltoa")
    
    if 1:
        for key in keys:
            print ('\n'.join(decoders[key]))
            print
    if 1:
        print ("#################################################################################")
        for key in keys:
            print ("registry['decoders']['generic']['%s'] %*s %s, %s" % ( key,keyLen-len(key)+1,'=', key+'.description', key+'.decode'))



################################################################################
# main
################################################################################
def main():
    target_name =  os.environ['TARGET_NAME']
    if len(sys.argv) == 2:
        target_name = sys.argv[1]

    path = '/opt/ltx/releases/'+target_name+'/inhouse/XDB/html/PHX/PHX_VI100'
    makeDecoders(path)

if __name__ == "__main__":
    main()
    

