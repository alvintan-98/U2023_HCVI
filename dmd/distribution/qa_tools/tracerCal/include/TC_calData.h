#ifndef TC_CALDATA_H_HEADER_INCLUDED_BFDED921
#define TC_CALDATA_H_HEADER_INCLUDED_BFDED921

//##ModelId=471737270708
class TC_calData
{
  public:
    //##ModelId=40212D92010A
    TC_calData();
    //##ModelId=40212D920132
    ~TC_calData();
    //##ModelId=47555A750708
    void setOffset( double offset );
    //##ModelId=4023F2FA02DE
    void setOff1( double offset );
    //##ModelId=327775770708
    void setOffsetVariance( double variance );
    //##ModelId=4023F2FA0310
    void setOffsetStdDev( double stdDev );
    //##ModelId=677757770708
    void setRate( double rate );
    //##ModelId=3724577B0708
    double getRate_d();
    //##ModelId=337257170708
    double getOffset_d();
    //##ModelId=4023F2FA036A
    double getOff1_d();
    //##ModelId=774711720708
    double getOffsetVariance_d();
    //##ModelId=4023F2FA0389
    double getOffsetStdDev_d();

  private:
    //##ModelId=574753F70708
    double m_offset;
    //##ModelId=637097B70708
    double m_rate;
    //##ModelId=767D64730708
    double m_offsetVariance;
    //##ModelId=4023F2FA027A
    double m_offsetStdDev;
    //##ModelId=4023F2FA0298
    double m_off1;
};



#endif /* TC_CALDATA_H_HEADER_INCLUDED_BFDED921 */
