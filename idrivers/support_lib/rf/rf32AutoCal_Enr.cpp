//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "rf32AutoCal_Enr.h" // First include to assure can compile standalone.

using RFS::RF32AutoCal_ENR;

//-----------------------------------------------------------------
RF32AutoCal_ENR::RF32AutoCal_ENR()
{
}

RF32AutoCal_ENR::~RF32AutoCal_ENR()
{
}

bool RF32AutoCal_ENR::Load(const std::string& path)
{
    _SN = "";

    std::string filename = path + "NoiseDiode.cal.txt";
    FILE* f = fopen(filename.c_str(), "r");
    if (!f) {
        std::cout << "RF Calibration Fixture: ERROR: Failed to open noise source cal file." << std::endl;
        return false;
    }

    char buf[128];
    double freq, enr;
    while (fgets(buf, sizeof(buf), f)) {
        // Check for a serial number if we have none so far
        if (_SN.empty()) {
            char* pstr = strstr(buf, "SN:");
            if (pstr) {
                pstr = strtok(pstr+3, " \t\n\r");
                if (pstr) _SN = pstr;  
                continue;  
            }
        }
        if (sscanf(buf, "%lf %lf", &freq, &enr) == 2)
            _table.push_back(FreqEnr(freq, enr));
    }
    fclose(f);
    std::cout << "RF Calibration Fixture: Noise source S/N " << _SN << " ENR factors loaded." << std::endl;
    return true;
}

double RF32AutoCal_ENR::GetENR(double freq) const
{
    if (_table.empty())
        return 0;
      
    unsigned a = 0;
    unsigned b = _table.size()-1; // Check for a frequency outside of the data range,
    if      (_table[a].first >= freq) b = a;
    else if (_table[b].first <= freq) a = b;
    else
        while (b - a > 1) { // otherwise do a binary search
            unsigned c = (a+b)/2;
            if      (_table[c].first > freq) b = c;
            else if (_table[c].first < freq) a = c;
            else {
                a = b = c;
                break;
            }
        }

    double enr = 0;
    if (a == b)
        enr = _table[a].second;
    else {
        // Interpolate between two frequencies
        double f1   = _table[a].first;
        double enr1 = _table[a].second;
        double f2   = _table[b].first;
        double enr2 = _table[b].second;
        enr = enr1 + (freq - f1) * (enr2 - enr1) / (f2 - f1);
    }

    enr = pow(10.0, enr * 0.1); // Convert from dB to ratio
    return enr;
}
