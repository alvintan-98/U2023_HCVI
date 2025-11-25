//
// kuDecode.cpp : The routine to decode the ku command, split into seperate file
//                as uf_tel_tosh.cpp now uses this function also.
//

#ifndef __kuDecode_header_included__

#include <string>
#include <map>

#include <exception>

using std::exception;


class CkuDecode {
private:
    Str2Str m_kuDataMap;
public:

    CkuDecode() {}
    ~CkuDecode() { if (m_kuDataMap.size()) { try { m_kuDataMap.clear(); } catch (...) {} } }

bool scanKuData(curi::plugins::equipment_controller& ctrl, const std::string& kuString, const std::string& mChipCode = "", const std::string& runtimeLookup = "ku")
{
	if (m_kuDataMap.size()) { try { m_kuDataMap.clear(); } catch (...) {} }
	//if (kuString.length() < 2) return false;

	std::string::size_type startPos = 0;
	std::string::size_type kuFieldLen = 0;

	try{
		if ((kuString.length() == 196) || (kuString.length() == 197))
		{
			//printf("Normal mode: %d \n", 196);	
				
			m_kuDataMap["waferName"]            = kuString.substr(startPos, (kuFieldLen = 12)); startPos += kuFieldLen;
			m_kuDataMap["waferSize"]            = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["orFlatAngle"]          = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["xAxis"]                = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;
			m_kuDataMap["yAxis"]                = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;
			m_kuDataMap["xTheta"]               = kuString.substr(startPos, (kuFieldLen = 4));  startPos += kuFieldLen;
			m_kuDataMap["yTheta"]               = kuString.substr(startPos, (kuFieldLen = 4));  startPos += kuFieldLen;
			m_kuDataMap["xStart"]               = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;
			m_kuDataMap["yStart"]               = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;
			m_kuDataMap["alignAxis"]            = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["chipSizeCheck"]        = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["xAlignSize"]           = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["yAlignSize"]           = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["probeSize"]            = kuString.substr(startPos, (kuFieldLen = 4));  startPos += kuFieldLen;
			m_kuDataMap["TargetSense"]          = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["TargetPosX1"]          = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;//fix
			m_kuDataMap["TargetPosY1"]          = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;//fix
			m_kuDataMap["TargetPosX2"]          = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;//fix
			m_kuDataMap["TargetPosY2"]          = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;//fix
			m_kuDataMap["standardChipX"]        = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["standardChipY"]        = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["TargetPatternCheck"]   = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["RefChipX"]             = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["RefChipY"]             = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["orFlatSelect"]         = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["numFlat"]              = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["orFlatPos"]            = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["probeAreaSel"]         = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["edgeCorrect"]          = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["sampleProbe"]          = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["sampleStep1X"]         = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["sampleStep1Y"]         = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["sampleStep2X"]         = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["sampleStep2Y"]         = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["sampleStep3X"]         = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["sampleStep3Y"]         = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["sampleStep4X"]         = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["sampleStep4Y"]         = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["sampleStep5X"]         = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["sampleStep5Y"]         = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["sampleStep6X"]         = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["sampleStep6Y"]         = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["sampleStep7X"]         = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["sampleStep7Y"]         = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["sampleStep8X"]         = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["sampleStep8Y"]         = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["passNet"]              = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;
			m_kuDataMap["illumMode"]            = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["startPosi"]            = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["microPosi"]            = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["alighAxis"]            = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["autoFocus"]            = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["xDieGroupSize"]        = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["yDieGroupSize"]        = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["monitorChipX"]         = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["monitorChipY"]         = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["monitorSizeChipX"]     = kuString.substr(startPos, (kuFieldLen = 4));  startPos += kuFieldLen;
			m_kuDataMap["monitorSizeChipY"]     = kuString.substr(startPos, (kuFieldLen = 4));  startPos += kuFieldLen;
			m_kuDataMap["multiChip"]            = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["multiLocation"]        = kuString.substr(startPos, (kuFieldLen = 2));  startPos += kuFieldLen;
			m_kuDataMap["unloadStop"]           = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["stopCounter"]          = kuString.substr(startPos, (kuFieldLen = 2));  startPos += kuFieldLen;
			m_kuDataMap["testRejectCassette"]   = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["alignRejectCassette"]  = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["continProcess"]        = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
	
			if (kuString.length() == 197) {		 	
			    m_kuDataMap["continProcess2"]   = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			}

			m_kuDataMap["continPreset"]         = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["skipChipRow"]          = kuString.substr(startPos, (kuFieldLen = 2));  startPos += kuFieldLen;
			m_kuDataMap["checkBackCount"]       = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["rejectWaferCount"]     = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["polishAfterCheckBack"] = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["polish"]               = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["zCount"]               = kuString.substr(startPos, (kuFieldLen = 2));  startPos += kuFieldLen;
			m_kuDataMap["chipCount"]            = kuString.substr(startPos, (kuFieldLen = 4));  startPos += kuFieldLen;
			m_kuDataMap["waferCount"]           = kuString.substr(startPos, (kuFieldLen = 2));  startPos += kuFieldLen;
			m_kuDataMap["overDrive"]            = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["totalCount"]           = kuString.substr(startPos, (kuFieldLen = 4));  startPos += kuFieldLen;
			m_kuDataMap["hotChuck"]             = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["presetX"]              = kuString.substr(startPos, (kuFieldLen = 2));  startPos += kuFieldLen;
			m_kuDataMap["presetY"]              = kuString.substr(startPos, (kuFieldLen = 2));  startPos += kuFieldLen;

		}

		else if ((kuString.length() == 234) || (kuString.length() == 235))
		{
			//printf("4-charaters mode: %d\n ", 252);		

			m_kuDataMap["waferName"]            = kuString.substr(startPos, (kuFieldLen = 12)); startPos += kuFieldLen;
			m_kuDataMap["waferSize"]            = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["orFlatAngle"]          = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["xAxis"]                = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;
			m_kuDataMap["yAxis"]                = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;
			m_kuDataMap["xTheta"]               = kuString.substr(startPos, (kuFieldLen = 4));  startPos += kuFieldLen;
			m_kuDataMap["yTheta"]               = kuString.substr(startPos, (kuFieldLen = 4));  startPos += kuFieldLen;
			m_kuDataMap["xStart"]               = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;
			m_kuDataMap["yStart"]               = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;
			m_kuDataMap["alignAxis"]            = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["chipSizeCheck"]        = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["xAlignSize"]           = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["yAlignSize"]           = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["probeSize"]            = kuString.substr(startPos, (kuFieldLen = 4));  startPos += kuFieldLen;
			m_kuDataMap["TargetSense"]          = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["TargetPosX1"]          = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;//fix
			m_kuDataMap["TargetPosY1"]          = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;//fix
			m_kuDataMap["TargetPosX2"]          = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;//fix
			m_kuDataMap["TargetPosY2"]          = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;//fix
			m_kuDataMap["standardChipX"]        = kuString.substr(startPos, (kuFieldLen = 4));  startPos += kuFieldLen;//ex_ku
			m_kuDataMap["standardChipY"]        = kuString.substr(startPos, (kuFieldLen = 4));  startPos += kuFieldLen;//ex_ku
			m_kuDataMap["TargetPatternCheck"]   = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["RefChipX"]             = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["RefChipY"]             = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["orFlatSelect"]         = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["numFlat"]              = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["orFlatPos"]            = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["probeAreaSel"]         = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["edgeCorrect"]          = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["sampleProbe"]          = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["sampleStep1X"]         = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;//ex_ku
			m_kuDataMap["sampleStep1Y"]         = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;//ex_ku
			m_kuDataMap["sampleStep2X"]         = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;//ex_ku
			m_kuDataMap["sampleStep2Y"]         = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;//ex_ku
			m_kuDataMap["sampleStep3X"]         = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;//ex_ku
			m_kuDataMap["sampleStep3Y"]         = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;//ex_ku
			m_kuDataMap["sampleStep4X"]         = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;//ex_ku
			m_kuDataMap["sampleStep4Y"]         = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;//ex_ku
			m_kuDataMap["sampleStep5X"]         = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;//ex_ku
			m_kuDataMap["sampleStep5Y"]         = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;//ex_ku
			m_kuDataMap["sampleStep6X"]         = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;//ex_ku
			m_kuDataMap["sampleStep6Y"]         = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;//ex_ku
			m_kuDataMap["sampleStep7X"]         = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;//ex_ku
			m_kuDataMap["sampleStep7Y"]         = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;//ex_ku
			m_kuDataMap["sampleStep8X"]         = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;//ex_ku
			m_kuDataMap["sampleStep8Y"]         = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;//ex_ku
			m_kuDataMap["passNet"]              = kuString.substr(startPos, (kuFieldLen = 5));  startPos += kuFieldLen;
			m_kuDataMap["illumMode"]            = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["startPosi"]            = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["microPosi"]            = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["alighAxis"]            = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["autoFocus"]            = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["xDieGroupSize"]        = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["yDieGroupSize"]        = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["monitorChipX"]         = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["monitorChipY"]         = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["monitorSizeChipX"]     = kuString.substr(startPos, (kuFieldLen = 4));  startPos += kuFieldLen;
			m_kuDataMap["monitorSizeChipY"]     = kuString.substr(startPos, (kuFieldLen = 4));  startPos += kuFieldLen;
			m_kuDataMap["multiChip"]            = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["multiLocation"]        = kuString.substr(startPos, (kuFieldLen = 2));  startPos += kuFieldLen;
			m_kuDataMap["unloadStop"]           = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["stopCounter"]          = kuString.substr(startPos, (kuFieldLen = 2));  startPos += kuFieldLen;
			m_kuDataMap["testRejectCassette"]   = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["alignRejectCassette"]  = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["continProcess"]        = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
	
			if (kuString.length() == 235) {
			    m_kuDataMap["continProcess2"]   = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			}

			m_kuDataMap["continPreset"]         = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["skipChipRow"]          = kuString.substr(startPos, (kuFieldLen = 2));  startPos += kuFieldLen;
			m_kuDataMap["checkBackCount"]       = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["rejectWaferCount"]     = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["polishAfterCheckBack"] = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["polish"]               = kuString.substr(startPos, (kuFieldLen = 1));  startPos += kuFieldLen;
			m_kuDataMap["zCount"]               = kuString.substr(startPos, (kuFieldLen = 2));  startPos += kuFieldLen;
			m_kuDataMap["chipCount"]            = kuString.substr(startPos, (kuFieldLen = 4));  startPos += kuFieldLen;
			m_kuDataMap["waferCount"]           = kuString.substr(startPos, (kuFieldLen = 2));  startPos += kuFieldLen;
			m_kuDataMap["overDrive"]            = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["totalCount"]           = kuString.substr(startPos, (kuFieldLen = 4));  startPos += kuFieldLen;
			m_kuDataMap["hotChuck"]             = kuString.substr(startPos, (kuFieldLen = 3));  startPos += kuFieldLen;
			m_kuDataMap["presetX"]              = kuString.substr(startPos, (kuFieldLen = 4));  startPos += kuFieldLen; //ex_ku
			m_kuDataMap["presetY"]              = kuString.substr(startPos, (kuFieldLen = 4));  startPos += kuFieldLen; //ex_ku		
		}
			
		else
		{
			
			throw std::out_of_range("Out of Range Exception\n");		
		}

	}

	catch(exception &kuexception){

		fprintf(stderr,"%s\n", kuexception.what());			
		
	}







	// Test our sizes 3 ways:

	std::string::size_type mapSum = 2; // To allow for starting "ku" that is not stored in map.

	Str2Str::iterator iter;
	for (iter = m_kuDataMap.begin(); iter != m_kuDataMap.end(); iter++) {
		mapSum += iter->second.length();
		ctrl.setS(runtimeLookup + std::string(":") + iter->first, iter->second); // Add as variables so user has access.
	}

	// bool ok = ((kuString.length() == startPos) && (kuString.length() == mapSum)); 
	bool ok = (kuString.length() == startPos);


        if (ok) {
                std::string value("");
                // Set the default to flat, bottom.
                ctrl.setS("WAFER_FLAT_LOC", getKuValue("orFlatAngle", value, "180"));

                int l_probeFlat = 180;
                sscanf(value.c_str(), "%d", &l_probeFlat);


                int32_t xfTrans = 1, yfTrans = 1;
                switch (l_probeFlat) { // This is a different co-ord system to STDF, so things get moved around.
                        case 0:
                                xfTrans = 1;
                                yfTrans = 1;
                                ctrl.mapFlatPosition(180.0);
                                break;
                        case 90:
                                xfTrans = 1;
                                yfTrans = -1;
                                ctrl.mapFlatPosition(270.0);
                                break;
                        case 270:
                                xfTrans = -1;
                                yfTrans = 1;
                                ctrl.mapFlatPosition(90.0);
                                break;
                        case 180:
                        default:
                                xfTrans = -1;
                                yfTrans = -1;
                                ctrl.mapFlatPosition(0.0);
                                break;
                }

                double l_wafSize = 8;
                getKuValue("waferSize", value, "8");
                switch(value.at(0)) {
                        case '4':
                                l_wafSize = 4;
                                break;
                        case '5':
                                l_wafSize = 5;
                                break;
                        case '6':
                                l_wafSize = 6;
                                break;
                        case '8':
                                l_wafSize = 8;
                                break;
                        case '9':
                                l_wafSize = 4.5;
                                break;
                        case 'C':
                                l_wafSize = 12;
                                break;
                        default:
                                l_wafSize = 8;
                                break;
                }
                ctrl.setMapSize_uM((l_wafSize) * (2.54 * 1e4));

                int32_t xDieSize = 0, yDieSize = 0;

                sscanf(getKuValue("xAxis", value, "0").c_str(), "%d", &xDieSize); // X index in um
                sscanf(getKuValue("yAxis", value, "0").c_str(), "%d", &yDieSize); // Y index in um

                ctrl.mapDieSize(xDieSize, yDieSize);

                bool bVal = false;
                ctrl.getB("Prober Sets Origin Translation", bVal);

                if (bVal) {
                    ctrl.mapSiteOffsetTranslation(xfTrans, yfTrans, 1);
                }

                ctrl.setS("Equipment Temperature", getKuValue("hotChuck", value));

                ctrl.setS("Preset X", getKuValue("presetX", value));
                ctrl.setS("Preset Y", getKuValue("presetY", value));
    int32_t presetX = atoi(getKuValue("presetX", value).c_str());
    int32_t presetY = atoi(getKuValue("presetY", value).c_str());
    ctrl.mapXYPreset( presetX,  presetY );
 
                std::string l_mChipLoc("1");

                if (getKuValue("multiChip", value, "1").compare("1") == 0) ctrl.sitesSupported(1);
                else {
                    if (mChipCode.length() < 2) {
                        getKuValue("multiLocation", l_mChipLoc, "1");
                    }
                    else l_mChipLoc = mChipCode.substr(1);

                    ctrl.setS("LOC_CODE", l_mChipLoc);

                    ctrl.useXmlLocationCode(l_mChipLoc);

                    if (bVal) {
                        ctrl.mapSiteOffsetTranslation(xfTrans, yfTrans, 1);
                    }
                }
        }
        return ok;
};

	const std::string& getKuValue(const std::string& token, std::string& value, const std::string& defaultValue = "") {
		Str2Str::iterator findMe = m_kuDataMap.find(token);
		if (m_kuDataMap.end() == findMe) value = defaultValue;
		else value = findMe->second;
		return value;
	}
};

#define __kuDecode_header_included__
#endif // __kuDecode_header_included__
