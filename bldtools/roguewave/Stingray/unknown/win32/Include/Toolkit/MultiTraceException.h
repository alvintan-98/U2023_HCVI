//these need to be inserted into the implementation source stream for
//exception support in the logger.
CMTProvideDetail g_MTdetails;
CRgMTException::IErrorProvider* CRgMTException::m_pDetail = &g_MTdetails;
