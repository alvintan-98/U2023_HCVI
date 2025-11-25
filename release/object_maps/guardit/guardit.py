#!/vobs/source/third_party/python/venv/bin/python3

import platform
from io import BytesIO
import xml.etree.ElementTree as ET
from xml.dom import minidom
import subprocess
import re
import pathlib

root = ET.Element("guardSpec")
root.attrib["xmlns:xsi"] = "http://www.w3.org/2001/XMLSchema-instance"
root.attrib["xsi:noNamespaceSchemaLocation"] = "file:///vobs/release/object_maps/guardit/guardit.xsd"
configCmd = ET.SubElement(root, "config_cmd")
configFile = ET.SubElement(configCmd, "file")
configFile.text = "/vobs/release/object_maps/guardit/workspace/unison/guardit_project_config.xml"


def getArch():
    uname = platform.uname()
    kernel = uname.release.split("-")[0]
    system = uname.system.lower()
    return uname.machine + "_" + system + "_" + kernel

archName = getArch()
releasePath = f"/vobs/release/{archName}"
objMapPath = f"/vobs/release/object_maps/{archName}"

outputPath = f"/vobs/release/guarded/{archName}"


doNotAnalyzeExceptions = dict()
objectsExceptions = doNotAnalyzeExceptions["lib64/libobjects.so"] = dict()
objectsExceptions["exact"] = ["_ZN10QArrayData4dataEv", "_ZNK7QStringeqEPKc", "_ZNK7QStringneEPKc", "_ZN5boost9container8flat_mapISsjSt4lessISsENS0_13new_allocatorISt4pairISsjEEEE14priv_subscriptERKSs", "_ZN5boost9container16container_detail9flat_treeINS1_4pairIiiEENS1_9select1stIiEESt4lessIiENS0_13new_allocatorIS4_EEE13insert_uniqueENS1_12vec_iteratorIPS4_Lb1EEEOS4_"]

ltxcstdfExceptions = doNotAnalyzeExceptions["lib64/libltxcstdf.so"] = dict()
ltxcstdfExceptions["regex"] = ["_ZN5boost9iostreams\\S+St13_Ios_Openmode", "_ZN5boost9iostreams\\S+E8overflowEi"]


libvarsExceptions = doNotAnalyzeExceptions["lib64/libvars.so"] = dict()
libvarsExceptions["exact"] = ["_ZN10utl_SInHdrILN3UTL7SV_TYPEE8EE6SetExtIN4LTXC12ExtendedDataILS1_8EEEEEvRKT_", "_ZN4LTXC16BaseExtendedData4FindILN3UTL7SV_TYPEE8EEEN5boost10shared_ptrINS_12ExtendedDataIXT_EEEEERKS7_", "_ZN10utl_BasicMILN3UTL7SV_TYPEE8EE14UpdateSitesExtEv"]
libvarsExceptions["regex"] = ["_ZN5boost9container16container_detail9flat_tree\\S+vec_iterator\\S+"]


def makeCheckMain(root, imageName, label):
    guardCmd = ET.SubElement(root, "guard_cmd")
    guardCmd.attrib["name"] = f"Checksum_{imageName}"
    checksum = ET.SubElement(guardCmd, "checksum")
    ET.SubElement(ET.SubElement(checksum, "tamper_action"), "fail")
    ET.SubElement(ET.SubElement(checksum, "nontamper_action"), "do_nothing")
    ET.SubElement(ET.SubElement(checksum, "algorithm"), "use").text = "fast"
    ET.SubElement(ET.SubElement(checksum, "protected_types"), "default")
    ET.SubElement(checksum, "instances").text = "0"
    ET.SubElement(checksum, "debug").text = "false"
    ET.SubElement(checksum, "disable").text = "false"

    protectedRange = ET.SubElement(checksum, "protected_range")
    ET.SubElement(ET.SubElement(ET.SubElement(protectedRange, "include"), "range"), "image_name").text = imageName

    protectedExcludeRange = ET.SubElement(ET.SubElement(protectedRange, "exclude"), "range")
    ET.SubElement(protectedExcludeRange, "image_name").text = imageName
    protectedImageExclude = ET.SubElement(protectedExcludeRange, "range_name")
    protectedImageExclude.text = "all_guards"

    invocation = ET.SubElement(checksum, "invocation")
    invocationLocation = ET.SubElement(ET.SubElement(ET.SubElement(invocation, "locationSet"), "include"), "location")
    ET.SubElement(invocationLocation, "image_name").text = imageName
    invocationLocationLabel = ET.SubElement(invocationLocation, "label")
    invocationLocationLabel.text = label
    invocationLocationLabel.attrib["matching"] = "exact"

    # <guard_cmd name="Checksum_WholeImage">
    #     <checksum>
    #         <tamper_action>
    #             <fail>
    #             </fail>
    #         </tamper_action>
    #         <nontamper_action>
    #             <do_nothing>
    #             </do_nothing>
    #         </nontamper_action>
    #         <protected_range>
    #             <include>
    #                 <range>
    #                     <image_name>bin/utlrt</image_name>
    #                 </range>
    #             </include>
    #             <exclude>
    #                 <range>
    #                     <image_name>bin/utlrt</image_name>
    #                     <range_name>all_guards</range_name>
    #                 </range>
    #             </exclude>
    #         </protected_range>
    #         <invocation>
    #             <locationSet>
    #                 <include>
    #                     <location>
    #                         <image_name>bin/utlrt</image_name>
    #                         <label matching="exact">main</label>
    #                     </location>
    #                 </include>
    #             </locationSet>
    #         </invocation>
    #         <algorithm>
    #             <use>fast</use>
    #         </algorithm>
    #         <instances>0</instances>
    #         <protected_types>
    #             <default>
    #             </default>
    #         </protected_types>
    #         <debug>false</debug>
    #         <disable>false</disable>
    #     </checksum>
    # </guard_cmd>

def makeLibraryAuth(root, imageName, label, libImageName):
    guardCmd = ET.SubElement(root, "guard_cmd")
    guardCmd.attrib["name"] = f"AuthenticateLib_{libImageName}"
    authentication = ET.SubElement(guardCmd, "authentication")
    ET.SubElement(ET.SubElement(authentication, "tamper_action"), "fail")
    ET.SubElement(ET.SubElement(authentication, "nontamper_action"), "do_nothing")
    ET.SubElement(ET.SubElement(authentication, "algorithm"), "use").text = "fast"
    ET.SubElement(authentication, "instances").text = "0"
    ET.SubElement(authentication, "debug").text = "false"
    ET.SubElement(authentication, "disable").text = "false"

    protectedRange = ET.SubElement(authentication, "protected_range")
    protectedImageName = ET.SubElement(ET.SubElement(ET.SubElement(protectedRange, "include"), "range"), "image_name")
    protectedImageName.text = libImageName

    invocation = ET.SubElement(authentication, "invocation")
    invocationLocation = ET.SubElement(ET.SubElement(ET.SubElement(invocation, "locationSet"), "include"), "location")
    ET.SubElement(invocationLocation, "image_name").text = imageName
    invocationLocationLabel = ET.SubElement(invocationLocation, "label")
    invocationLocationLabel.text = label
    invocationLocationLabel.attrib["matching"] = "exact"

    # <authentication>
    #     <tamper_action>
    #         <fail>
    #         </fail>
    #     </tamper_action>
    #     <nontamper_action>
    #         <do_nothing>
    #         </do_nothing>
    #     </nontamper_action>
    #     <protected_range>
    #         <include>
    #             <range>
    #                 <image_name>lib64/libexec.so</image_name>
    #             </range>
    #         </include>
    #     </protected_range>
    #     <invocation>
    #         <locationSet>
    #             <include>
    #                 <location>
    #                     <image_name>bin/utlrt</image_name>
    #                     <label matching="exact">main</label>
    #                 </location>
    #             </include>
    #         </locationSet>
    #     </invocation>
    #     <algorithm>
    #         <use>fast</use>
    #     </algorithm>
    #     <instances>0</instances>
    #     <debug>false</debug>
    #     <disable>false</disable>
    # </authentication>

def makeImageElements(root, inputFile, mapFile, outputFile):
    imageElements = ET.SubElement(root, "image_elements")
    ET.SubElement(imageElements, "input_file").text = inputFile
    ET.SubElement(imageElements, "guard_obfuscation").text = "2"
    ET.SubElement(imageElements, "debug_info").text = "zero"
    ET.SubElement(imageElements, "symbol_info").text = "preserve"
    ET.SubElement(imageElements, "map_file").text = mapFile
    ET.SubElement(imageElements, "output_file").text = outputFile
    ET.SubElement(imageElements, "garbage_code").text = "true"
    ET.SubElement(imageElements, "debug").text = "false"

def makeImageConfig(root, libPath):
    if libPath not in doNotAnalyzeExceptions:
        return
    imageConfig = ET.SubElement(root, "image_config_cmd")
    doNotAnalyze = ET.SubElement(imageConfig, "do_not_analyze")
    exclude = ET.SubElement(doNotAnalyze, "exclude")
    for key,value in doNotAnalyzeExceptions[libPath].items():
        for entry in value:
            addressCodeRange = ET.SubElement(exclude, "address_code_range")
            code = ET.SubElement(addressCodeRange, "code")
            code.attrib["matching"] = key
            code.text = entry

def makeImage(root, file, skip = None):
    imageCmd = ET.SubElement(root, "image_cmd")
    imageCmd.attrib["name"] = file
    makeImageElements(imageCmd, f"{releasePath}/{file}", f"{objMapPath}/{file}.map", f"{outputPath}/{file}")
    makeCheckMain(imageCmd, file, "main")

    ldd = subprocess.run(["/usr/bin/ldd", f"/vobs/release/{archName}/{file}"], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    for line in ldd.stdout.splitlines():
        name, *rest = line.strip().decode("utf-8").split(" => ")
        
        if skip and skip.match(name):
            continue

        if len(rest) == 0 or not rest[0].startswith("/vobs"):
            continue
        libPath = rest[0].split("../")[1].split(" ")[0].strip()

        mapFile = f"{objMapPath}/{libPath}.map"
        if not pathlib.Path(mapFile).is_file():
            print(f"could not find map: {mapFile}")
            continue

        libImageCmd = ET.SubElement(root, "image_cmd")
        libImageCmd.attrib["name"] = libPath

        makeImageElements(libImageCmd, f"{releasePath}/{libPath}", mapFile, f"{outputPath}/{libPath}")
        makeImageConfig(libImageCmd, libPath)
        
        makeLibraryAuth(imageCmd, file, "main", libPath)

        # print(f"{name}: {libPath}")


#skip = re.compile(".*\.so\..*|(?:libvars|libobjects|libltxcstdf)\.so")
skip = re.compile(".*\.so\..*")
makeImage(root, "bin/utlrtmain", skip)


et = ET.ElementTree(root)
etStr = BytesIO()
et.write(etStr, encoding="utf-8", xml_declaration=True)
xmlstr = minidom.parseString(etStr.getvalue()).toprettyxml(indent="   ")
with open("unison.gsml", "w") as f:
    f.write(xmlstr)