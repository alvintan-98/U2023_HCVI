
//
// HsioBoardCalData.hxx
// Kurt R. Bunce
// November 23, 2009
// 
// The classes declared here provide access to the calibration data
// for one HSIO board through the Unison XML infrastructure
// 
#ifndef HSIO_BOARD_CAL_DATA_HXX
#define HSIO_BOARD_CAL_DATA_HXX

#include "corelib/caldata/CalData.h"
#include "Pgid.hxx"
// #include "Hsio/Hsio.h"

class HsioBoardCalData : public LTXC::Core::CalData
{
    int Index (int tcn);
    typedef double LvlArray[17];
    std::string FilePath (int tcn);
    void LoadFileTcn (int tcn);
    void start_hw_up (int &tcn);
    void shut_hw_down (int tcn);
    void inhibit (int tcn, int dat);
    bool checkCalBlockExist (std::string branch, int channel, std::string fullName, int subChannel = 0);
public:
    static bool HsioDcvPoll (reg_names reg, int tcn, int mask, int expect, double timeout, const char *msg);
	void loadFile (EV_Pgid pin);
	void saveFile (int tcn);
	void loadDefault (bool writeable);
	void setRegisters (int tcn);
    void defaultRegisters (int tcn);
    void markUnusedCalAsInvalid (void);
	typedef enum 
		{fmt001, fmt002, fmt004, fmt008, fmt016, fmt032} granularity;
	typedef LTXC::Core::CalData::Element elem;
	const elem &branch (granularity gran, int tcn);
	elem &wr_branch (granularity gran, int tcn);
    class Characterizer
    {
        std::string m_full_name;
        std::vector<const char *> m_name_vec;
        granularity m_gran;
        elem::ElemType m_etype;
        elem &grown_node 
            (elem &root, std::vector<const char *>::iterator it);
    protected:
        virtual void OnSetDefault (elem &root) = 0;
        virtual void OnGetXML (const elem &root) = 0;
        virtual void OnSetXML (elem &root) const = 0;
        void grow_tree (const char *name);
    public:
        Characterizer (const char *node, granularity gran, elem::ElemType etype);
        void SetDefault (elem &root);
        void GetXML (const elem &root);
        void SetXML (elem &root) const;
        granularity GetGran (void) const;
    };
    class Adjuster : public Characterizer
    {
    protected:
        virtual void OnSetHardware (int tcn) = 0;
    public:
        Adjuster (const char *node, granularity gran, elem::ElemType etype);
        void SetHardware (int tcn);
    };
    // void SetHardware (EV_Pgid pin, Adjuster &adj);
    void GetXML (int tcn, Characterizer &czr);
    void SetXML (int tcn, const Characterizer &czr);
    //
    // Transfer Calibration needs only one simple class
    // 
    class xferCal : public Characterizer
    {
    protected:
        virtual void OnSetDefault (elem &root);
        virtual void OnGetXML (const elem &root);
        virtual void OnSetXML (elem &root) const;
    public:
        xferCal (void);
        void store_tpa (int pin) const;
        double adc_gain, adc_offset, r32ma, r8ma, r2ma, r500ua;
    };
    //
    // Levels uses a hierarchy to minimize code duplication
    // 
    class levelBase : public Adjuster
    {
    public:
        typedef double LvlArray[17];
    protected:
        reg_names m_reg;
        void DfltArray (LvlArray &dat, double min, double max);
        void SetHw(LvlArray &dat, int tcn);
        void GetX(LvlArray &dat, const elem &root);
    public:
        levelBase(const char *name, reg_names reg, elem::ElemType etype);
        virtual ~levelBase(void){ };
    };
    class levelVih : public levelBase
    {
    protected:
        virtual void OnSetHardware(int tcn);
        virtual void OnSetDefault(elem &root);
        virtual void OnGetXML(const elem &root);
        virtual void OnSetXML(elem &root) const;
    public:
        levelVih(const char *name, double min, double max);
        LvlArray m_val[17];
        virtual ~levelVih(void){ };
    };
    class levelVihA : public levelVih
    {
    public:
        levelVihA(void);
        virtual ~levelVihA(void){ };
    };
    class levelVihB : public levelVih
    {
    public:
        levelVihB(void);
        virtual ~levelVihB(void){ };
    };
    class levelOneDim : public levelBase
    {
    protected:
        virtual void OnSetHardware(int tcn);
        virtual void OnSetDefault(elem &root);
        virtual void OnGetXML(const elem &root);
        virtual void OnSetXML(elem &root) const;
    public:
        LvlArray m_val;
        levelOneDim(const char *name, reg_names reg, double min, double max);
        virtual ~levelOneDim(void){ };
    };
    class levelVswing : public levelOneDim
    {
    public:
        levelVswing(void);
        virtual ~levelVswing(void){ };
    };
    class levelVoda : public levelOneDim
    {
    public:
        levelVoda(void);
        virtual ~levelVoda(void){ };
    };
    class levelVcTerm : public levelOneDim
    {
    public:
        levelVcTerm(void);
        virtual ~levelVcTerm(void){ };
    };
    class levelVshift : public levelOneDim
    {
    public:
        levelVshift(const char *name, reg_names reg);
        virtual ~levelVshift(void){ };
    };
    class levelVshiftp : public levelVshift
    {
    public:
        levelVshiftp(void);
        virtual ~levelVshiftp(void){ };
    };
    class levelVshiftn : public levelVshift
    {
    public:
        levelVshiftn(void);
        virtual ~levelVshiftn(void){ };
    };
    //
    // The pluto D/A is fairly simple.
    // the fields use a sign-magnitude format.  We provide a conversion function
    // 
    class plutoDAC : public Adjuster
    {
        int convert (int val, int bits);
    protected:
        virtual void OnSetHardware(int tcn);
        virtual void OnSetDefault(elem &root);
        virtual void OnGetXML(const elem &root);
        virtual void OnSetXML(elem &root) const;
    public:
        int m_val[5];
        plutoDAC (void);
        ~plutoDAC (void){};
    };
    class lapisLvds : public Adjuster
    {
    protected:
        virtual void OnSetHardware(int tcn);
        virtual void OnSetDefault(elem &root)  ;
        virtual void OnGetXML(const elem &root);
        virtual void OnSetXML(elem &root) const;
    public:
        int m_in, m_out, m_in64G, m_out64G;
        lapisLvds (void);
        ~lapisLvds (void) {};
    };
    //
    // The ppmu takes a several gain/offset pairs and in some cases needs
    // to handle current ranges.
    // 
    class ppmuBase : public Adjuster
    {
    protected:
//         virtual void OnSetHardware(EV_Pgid pin); // Not likely to stay here
    public:
        class gainOff
        {
        public:
            double m_gain, m_offset;
            gainOff(void);
            ~gainOff(void) {};
            void SetDef(elem &root);
            void GetX(const elem &root);
            void SetX(elem &root) const;
        };
//         class current
//         {
//         public:
//             gainOff m_8ma, m_32ma;
//             current (void);
//             ~current(void) {};
//             void SetDef(elem &root);
//             void GetX(const elem &root);
//             void SetX(elem &root) const;
//         };
        ppmuBase (const char *name);
        ~ppmuBase(void) {};
   };
    class ppmuFV : public ppmuBase
    {
    protected:
        virtual void OnSetHardware(int tcn);
        virtual void OnSetDefault(elem &root)  ;
        virtual void OnGetXML(const elem &root);
        virtual void OnSetXML(elem &root) const;
    public:
        gainOff m_go;
        ppmuFV (void);
        ~ppmuFV (void){};
    };
    class ppmuMV : public ppmuBase
    {
    protected:
        virtual void OnSetHardware(int tcn);
        virtual void OnSetDefault(elem &root)  ;
        virtual void OnGetXML(const elem &root);
        virtual void OnSetXML(elem &root) const;
    public:
        gainOff m_go;
        ppmuMV (void);
        ~ppmuMV (void){};
    };
    class ppmuFI : public ppmuBase
    {
    protected:
        virtual void OnSetHardware(int tcn);
        virtual void OnSetDefault(elem &root)  ;
        virtual void OnGetXML(const elem &root);
        virtual void OnSetXML(elem &root) const;
    public:
       struct range
       {
	  gainOff m_pos, m_neg;
       }  m_8ma, m_32ma;
       ppmuFI (void);
       ~ppmuFI (void){};
    };
    class ppmuMI : public ppmuBase
    {
    protected:
        virtual void OnSetHardware(int tcn);
        virtual void OnSetDefault(elem &root)  ;
        virtual void OnGetXML(const elem &root);
        virtual void OnSetXML(elem &root) const;
    public:
        struct range
        {
            gainOff m_pos, m_neg, m_cmrr;
        } m_8ua, m_8ma, m_32ma;
        ppmuMI (void);
        ~ppmuMI (void){};
    };
    class ppmuVclamp : public ppmuBase
    {
    protected:
        virtual void OnSetHardware(int tcn);
        virtual void OnSetDefault(elem &root)  ;
        virtual void OnGetXML(const elem &root);
        virtual void OnSetXML(elem &root) const;
    public:
        gainOff m_hi, m_lo;
        ppmuVclamp (void);
        ~ppmuVclamp (void){};
    };
    class ppmuIclamp : public ppmuBase
    {
    protected:
        virtual void OnSetHardware(int tcn);
        virtual void OnSetDefault(elem &root)  ;
        virtual void OnGetXML(const elem &root);
        virtual void OnSetXML(elem &root) const;
    public:
        struct range
        {
            gainOff m_hi, m_lo;
        } m_8ma, m_32ma;
        ppmuIclamp (void);
        ~ppmuIclamp (void){};
    };
private:
    int gran2step (granularity gran);
    class full_list
    {
        xferCal      m_xfer    ;
        levelVihA    m_VihA    ;
        levelVihB    m_VihB    ;
        levelVswing  m_Vswing  ;
        levelVcTerm  m_VcTerm  ;
        levelVoda    m_Voda    ;
        levelVshiftp m_Vshiftp ;
        levelVshiftn m_Vshiftn ;
        plutoDAC     m_plDA    ;
        lapisLvds    m_lapis   ;
        ppmuFV       m_ppFV    ;
        ppmuMV       m_ppMV    ;
        ppmuFI       m_ppFI    ;
        ppmuMI       m_ppMI    ;
        ppmuVclamp   m_ppVcl   ;
        ppmuIclamp   m_ppIcl   ;
        Characterizer *m_ch_list[20],  **m_ch_end;
        Adjuster      *m_adj_list[20], **m_adj_end;
    public:
        full_list (void);
        virtual ~full_list (void);
        Adjuster **adj_list(Adjuster **&ending);
        Characterizer **char_list (Characterizer **&ending);
    };
};
#endif  // HSIO_BOARD_CAL_DATA_HXX
