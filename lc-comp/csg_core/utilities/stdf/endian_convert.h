// endian_convert.h // Converter for checking file types.
#ifndef _ENDIAN_CONVERT_HEADER_INCLUDED_

#include <string.h>

class CendianConvert {
private:
    bool m_convert;
    bool m_littleEndian;

    //32_to_64 porting
    union uConvTable {
        unsigned char uc[16];
        char c[8];
        unsigned short us[4];
        short s[4];
        unsigned int  ui[2];
        int  i[2];
        unsigned long ul[2];
        long l[2];
        float   f[2];
        double  d;
    } m_e;


public:
    CendianConvert() : m_convert(false) {
        memset(m_e.c, 0, sizeof(m_e.c));
        m_e.i[0] = 1;
        m_littleEndian = (m_e.c[0] ? true : false);
    }

    bool setConvert(unsigned char cpuType) {
        switch (cpuType) {
        case 0: // Dec, PDP-11, VAX: F & D floating point formats used, G & H not used
            // Not supported, so set convert to 0;
            m_convert = false;
            break;
        case 1: // Sun 1, 2, 3 & 4 processors
            if (m_littleEndian) m_convert = true;
            else m_convert = false;
            break;
        case 2: // Sun 386i and Intel
            if (m_littleEndian) m_convert = false;
            else m_convert = true;
            break;
        default: // Set to no convert and hope for the best.
            m_convert = false;
        }

        return m_convert;
    }

    bool set_endian_convert(bool convert) { // just set it
        m_convert = convert;
        return m_convert;
    }

    unsigned short eConv(unsigned short &v) {
        if (!m_convert) return v;
    
        m_e.us[0] = v;
        m_e.uc[2] = m_e.uc[0];
    
		memcpy(&v, &m_e.uc[1], sizeof(unsigned short));
        return v;
    }

    unsigned int eConv(unsigned int &v)
    {
        if (!m_convert) return v;
    
        m_e.ui[0] = v;
    
        m_e.uc[4] = m_e.uc[3];
        m_e.uc[5] = m_e.uc[2];
        m_e.uc[6] = m_e.uc[1];
        m_e.uc[7] = m_e.uc[0];
    
		memcpy(&v, &m_e.ui[1], sizeof(unsigned int));
        return v;
    }

    int eConv(int &v)
    {
        if (!m_convert) return v;
    
        m_e.i[0] = v;
    
        m_e.uc[4] = m_e.uc[3];
        m_e.uc[5] = m_e.uc[2];
        m_e.uc[6] = m_e.uc[1];
        m_e.uc[7] = m_e.uc[0];
    
		memcpy(&v, &m_e.i[1], sizeof(int));
        return v;
    }

    unsigned long eConv(unsigned long &v)
    {
        if (!m_convert) return v;
        m_e.ul[0] = v;

        int size = sizeof(long) >> 2;
        int n = size;
        for(int i = 0; i < n; i++)
        {
            n--;
            m_e.uc[size + i] = m_e.uc[n];
        }

        memcpy(&v, &m_e.ul[1], sizeof(long));
        return v;
    }

    short eConv(short &v)
    {
        if (!m_convert) return v;

        m_e.s[0] = v;
        m_e.uc[2] = m_e.uc[0];
    
		memcpy(&v, &m_e.uc[1], sizeof(short));
        return v;
    }

    long eConv(long &v)
    {
        if (!m_convert) return v;
        m_e.l[0] = v;

        int size = sizeof(long) >> 2;
        int n = size;
        for(int i = 0; i < n; i++)
        {
            n--;
            m_e.uc[size + i] = m_e.uc[n];
        }

        memcpy(&v, &m_e.l[1], sizeof(long));
        return v;
    }
    

    
    float eConv(float &v)
    {
        if (!m_convert) return v;
    
        m_e.f[0] = v;

        m_e.uc[4] = m_e.uc[3];
        m_e.uc[5] = m_e.uc[2];
        m_e.uc[6] = m_e.uc[1];
        m_e.uc[7] = m_e.uc[0];
    
		memcpy(&v, &m_e.f[1], sizeof(float));
        return v;
    }


	double eConv(double &v)
    {
        if (!m_convert) return v;
    
		m_e.d = v;

        return (v = *(double *)(&m_e.uc[1]));
    }

};

#define _ENDIAN_CONVERT_HEADER_INCLUDED_
#endif // _ENDIAN_CONVERT_HEADER_INCLUDED_
