import sys
sys.path.append('/vobs/idrivers/XDB/Phoenix/derived/python')

import CPIQ_ONLY

class SegLogReg1:        
        # Definitions for CPI_Dbg_Segment::SLG_MEM
        sh = CPIQ_ONLY.SEG0.CPIN
        SLG_MEM =                                         sh.SLG_MEM_S1
        SLG_MEM_DATA =                                    sh.SLG_MEM_S1_DATA
        SLG_MEM_DATA_OFFSET =                             sh.SLG_MEM_S1_DATA_OFFSET
        SLG_MEM_DATA_RESET =                              sh.SLG_MEM_S1_DATA_RESET
        # Definitions for CPI_Dbg_Segment::SLG_MEM
        SLG_MEM_P =                                       sh.SLG_MEM_P_S1
        SLG_MEM_P_WADR_WE =                               sh.SLG_MEM_P_S1_WADR_WE
        SLG_MEM_P_WADR_WE_OFFSET =                        sh.SLG_MEM_P_S1_WADR_WE_OFFSET
        SLG_MEM_P_WADR_WE_RESET =                         sh.SLG_MEM_P_S1_WADR_WE_RESET
        SLG_MEM_P_WADR =                                  sh.SLG_MEM_P_S1_WADR
        SLG_MEM_P_WADR_OFFSET =                           sh.SLG_MEM_P_S1_WADR_OFFSET
        SLG_MEM_P_WADR_RESET =                            sh.SLG_MEM_P_S1_WADR_RESET
        SLG_MEM_P_RADR_WE =                               sh.SLG_MEM_P_S1_RADR_WE
        SLG_MEM_P_RADR_WE_OFFSET =                        sh.SLG_MEM_P_S1_RADR_WE_OFFSET
        SLG_MEM_P_RADR_WE_RESET =                         sh.SLG_MEM_P_S1_RADR_WE_RESET
        SLG_MEM_P_RADR =                                  sh.SLG_MEM_P_S1_RADR
        SLG_MEM_P_RADR_OFFSET =                           sh.SLG_MEM_P_S1_RADR_OFFSET
        SLG_MEM_P_RADR_RESET =                            sh.SLG_MEM_P_S1_RADR_RESET
        # Definitions for CPI_Dbg_Segment::SLG_CSR
        SLG_CSR =                                         sh.SLG_CSR_S1
        SLG_CSR_TRG =                                     sh.SLG_CSR_S1_TRG
        SLG_CSR_TRG_OFFSET =                              sh.SLG_CSR_S1_TRG_OFFSET
        SLG_CSR_TRG_RESET =                               sh.SLG_CSR_S1_TRG_RESET
        SLG_CSR_TRGAD =                                   sh.SLG_CSR_S1_TRGAD
        SLG_CSR_TRGAD_OFFSET =                            sh.SLG_CSR_S1_TRGAD_OFFSET
        SLG_CSR_TRGAD_RESET =                             sh.SLG_CSR_S1_TRGAD_RESET
        SLG_CSR_TRGRD =                                   sh.SLG_CSR_S1_TRGRD
        SLG_CSR_TRGRD_OFFSET =                            sh.SLG_CSR_S1_TRGRD_OFFSET
        SLG_CSR_TRGRD_RESET =                             sh.SLG_CSR_S1_TRGRD_RESET
        SLG_CSR_TRGWR =                                   sh.SLG_CSR_S1_TRGWR
        SLG_CSR_TRGWR_OFFSET =                            sh.SLG_CSR_S1_TRGWR_OFFSET
        SLG_CSR_TRGWR_RESET =                             sh.SLG_CSR_S1_TRGWR_RESET
        SLG_CSR_TRG_EN_WE =                               sh.SLG_CSR_S1_TRG_EN_WE
        SLG_CSR_TRG_EN_WE_OFFSET =                        sh.SLG_CSR_S1_TRG_EN_WE_OFFSET
        SLG_CSR_TRG_EN_WE_RESET =                         sh.SLG_CSR_S1_TRG_EN_WE_RESET
        SLG_CSR_RDT_EN =                                  sh.SLG_CSR_S1_RDT_EN
        SLG_CSR_RDT_EN_OFFSET =                           sh.SLG_CSR_S1_RDT_EN_OFFSET
        SLG_CSR_RDT_EN_RESET =                            sh.SLG_CSR_S1_RDT_EN_RESET
        SLG_CSR_WRT_EN =                                  sh.SLG_CSR_S1_WRT_EN
        SLG_CSR_WRT_EN_OFFSET =                           sh.SLG_CSR_S1_WRT_EN_OFFSET
        SLG_CSR_WRT_EN_RESET =                            sh.SLG_CSR_S1_WRT_EN_RESET
        SLG_CSR_HDRFLT_WE =                               sh.SLG_CSR_S1_HDRFLT_WE
        SLG_CSR_HDRFLT_WE_OFFSET =                        sh.SLG_CSR_S1_HDRFLT_WE_OFFSET
        SLG_CSR_HDRFLT_WE_RESET =                         sh.SLG_CSR_S1_HDRFLT_WE_RESET
        SLG_CSR_HDRFLT =                                  sh.SLG_CSR_S1_HDRFLT
        SLG_CSR_HDRFLT_OFFSET =                           sh.SLG_CSR_S1_HDRFLT_OFFSET
        SLG_CSR_HDRFLT_RESET =                            sh.SLG_CSR_S1_HDRFLT_RESET
        SLG_CSR_CP_SZ_WE =                                sh.SLG_CSR_S1_CP_SZ_WE
        SLG_CSR_CP_SZ_WE_OFFSET =                         sh.SLG_CSR_S1_CP_SZ_WE_OFFSET
        SLG_CSR_CP_SZ_WE_RESET =                          sh.SLG_CSR_S1_CP_SZ_WE_RESET
        SLG_CSR_CP_SZ =                                   sh.SLG_CSR_S1_CP_SZ
        SLG_CSR_CP_SZ_OFFSET =                            sh.SLG_CSR_S1_CP_SZ_OFFSET
        SLG_CSR_CP_SZ_RESET =                             sh.SLG_CSR_S1_CP_SZ_RESET
        SLG_CSR_TRIG_WE =                                 sh.SLG_CSR_S1_TRIG_WE
        SLG_CSR_TRIG_WE_OFFSET =                          sh.SLG_CSR_S1_TRIG_WE_OFFSET
        SLG_CSR_TRIG_WE_RESET =                           sh.SLG_CSR_S1_TRIG_WE_RESET
        SLG_CSR_GBL =                                     sh.SLG_CSR_S1_GBL
        SLG_CSR_GBL_OFFSET =                              sh.SLG_CSR_S1_GBL_OFFSET
        SLG_CSR_GBL_RESET =                               sh.SLG_CSR_S1_GBL_RESET
        SLG_CSR_SEL =                                     sh.SLG_CSR_S1_SEL
        SLG_CSR_SEL_OFFSET =                              sh.SLG_CSR_S1_SEL_OFFSET
        SLG_CSR_SEL_RESET =                               sh.SLG_CSR_S1_SEL_RESET
        SLG_CSR_EN_WE =                                   sh.SLG_CSR_S1_EN_WE
        SLG_CSR_EN_WE_OFFSET =                            sh.SLG_CSR_S1_EN_WE_OFFSET
        SLG_CSR_EN_WE_RESET =                             sh.SLG_CSR_S1_EN_WE_RESET
        SLG_CSR_EN =                                      sh.SLG_CSR_S1_EN
        SLG_CSR_EN_OFFSET =                               sh.SLG_CSR_S1_EN_OFFSET
        SLG_CSR_EN_RESET =                                sh.SLG_CSR_S1_EN_RESET
        # Definitions for CPI_Dbg_Segment::SLG_HLD
        SLG_HLDOFF =                                      sh.SLG_HLDOFF_S1
        SLG_HLDOFF_TCNT =                                 sh.SLG_HLDOFF_S1_TCNT
        SLG_HLDOFF_TCNT_OFFSET =                          sh.SLG_HLDOFF_S1_TCNT_OFFSET
        SLG_HLDOFF_TCNT_RESET =                           sh.SLG_HLDOFF_S1_TCNT_RESET
        SLG_HLDOFF_TVAL =                                 sh.SLG_HLDOFF_S1_TVAL
        SLG_HLDOFF_TVAL_OFFSET =                          sh.SLG_HLDOFF_S1_TVAL_OFFSET
        SLG_HLDOFF_TVAL_RESET =                           sh.SLG_HLDOFF_S1_TVAL_RESET
        # Definitions for CPI_Dbg_Segment::SLG_TAD
        SLG_TADR =                                        sh.SLG_TADR_S1
        SLG_TADR_RSRC =                                   sh.SLG_TADR_S1_RSRC
        SLG_TADR_RSRC_OFFSET =                            sh.SLG_TADR_S1_RSRC_OFFSET
        SLG_TADR_RSRC_RESET =                             sh.SLG_TADR_S1_RSRC_RESET
        SLG_TADR_FUNC =                                   sh.SLG_TADR_S1_FUNC
        SLG_TADR_FUNC_OFFSET =                            sh.SLG_TADR_S1_FUNC_OFFSET
        SLG_TADR_FUNC_RESET =                             sh.SLG_TADR_S1_FUNC_RESET
        # Definitions for CPI_Dbg_Segment::SLG_AMS
        SLG_AMSK =                                        sh.SLG_AMSK_S1
        SLG_AMSK_RSRC =                                   sh.SLG_AMSK_S1_RSRC
        SLG_AMSK_RSRC_OFFSET =                            sh.SLG_AMSK_S1_RSRC_OFFSET
        SLG_AMSK_RSRC_RESET =                             sh.SLG_AMSK_S1_RSRC_RESET
        SLG_AMSK_FUNC =                                   sh.SLG_AMSK_S1_FUNC
        SLG_AMSK_FUNC_OFFSET =                            sh.SLG_AMSK_S1_FUNC_OFFSET
        SLG_AMSK_FUNC_RESET =                             sh.SLG_AMSK_S1_FUNC_RESET
        # Definitions for CPI_Dbg_Segment::SLG_DTR
        SLG_DTRG =                                        sh.SLG_DTRG_S1
        SLG_DTRG_DATA =                                   sh.SLG_DTRG_S1_DATA
        SLG_DTRG_DATA_OFFSET =                            sh.SLG_DTRG_S1_DATA_OFFSET
        SLG_DTRG_DATA_RESET =                             sh.SLG_DTRG_S1_DATA_RESET
        # Definitions for CPI_Dbg_Segment::SLG_DMS
        SLG_DMSK =                                        sh.SLG_DMSK_S1
        SLG_DMSK_MASK =                                   sh.SLG_DMSK_S1_MASK
        SLG_DMSK_MASK_OFFSET =                            sh.SLG_DMSK_S1_MASK_OFFSET
        SLG_DMSK_MASK_RESET =                             sh.SLG_DMSK_S1_MASK_RESET
        # Definitions for CPI_Dbg_Segment::SST_MAX
        SST_MAXIO =                                       sh.SST_MAXIO_S1
        SST_MAXIO_RST =                                   sh.SST_MAXIO_S1_RST
        SST_MAXIO_RST_OFFSET =                            sh.SST_MAXIO_S1_RST_OFFSET
        SST_MAXIO_RST_RESET =                             sh.SST_MAXIO_S1_RST_RESET
        SST_MAXIO_RDACNT =                                sh.SST_MAXIO_S1_RDACNT
        SST_MAXIO_RDACNT_OFFSET =                         sh.SST_MAXIO_S1_RDACNT_OFFSET
        SST_MAXIO_RDACNT_RESET =                          sh.SST_MAXIO_S1_RDACNT_RESET
        SST_MAXIO_INFCNT =                                sh.SST_MAXIO_S1_INFCNT
        SST_MAXIO_INFCNT_OFFSET =                         sh.SST_MAXIO_S1_INFCNT_OFFSET
        SST_MAXIO_INFCNT_RESET =                          sh.SST_MAXIO_S1_INFCNT_RESET
        # Definitions for CPI_Dbg_Segment::SST_MAX
        SST_MAXQ =                                        sh.SST_MAXQ_S1
        SST_MAXQ_HTIM =                                   sh.SST_MAXQ_S1_HTIM
        SST_MAXQ_HTIM_OFFSET =                            sh.SST_MAXQ_S1_HTIM_OFFSET
        SST_MAXQ_HTIM_RESET =                             sh.SST_MAXQ_S1_HTIM_RESET
        SST_MAXQ_WCNT =                                   sh.SST_MAXQ_S1_WCNT
        SST_MAXQ_WCNT_OFFSET =                            sh.SST_MAXQ_S1_WCNT_OFFSET
        SST_MAXQ_WCNT_RESET =                             sh.SST_MAXQ_S1_WCNT_RESET
        # Definitions for CPI_Dbg_Segment::SST_QCP
        SST_QCPU =                                        sh.SST_QCPU_S1
        SST_QCPU_OVF =                                    sh.SST_QCPU_S1_OVF
        SST_QCPU_OVF_OFFSET =                             sh.SST_QCPU_S1_OVF_OFFSET
        SST_QCPU_OVF_RESET =                              sh.SST_QCPU_S1_OVF_RESET
        SST_QCPU_CTR =                                    sh.SST_QCPU_S1_CTR
        SST_QCPU_CTR_OFFSET =                             sh.SST_QCPU_S1_CTR_OFFSET
        SST_QCPU_CTR_RESET =                              sh.SST_QCPU_S1_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_QDS
        SST_QDSQ =                                        sh.SST_QDSQ_S1
        SST_QDSQ_OVF =                                    sh.SST_QDSQ_S1_OVF
        SST_QDSQ_OVF_OFFSET =                             sh.SST_QDSQ_S1_OVF_OFFSET
        SST_QDSQ_OVF_RESET =                              sh.SST_QDSQ_S1_OVF_RESET
        SST_QDSQ_CTR =                                    sh.SST_QDSQ_S1_CTR
        SST_QDSQ_CTR_OFFSET =                             sh.SST_QDSQ_S1_CTR_OFFSET
        SST_QDSQ_CTR_RESET =                              sh.SST_QDSQ_S1_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_QST
        SST_QSTP =                                        sh.SST_QSTP_S1
        SST_QSTP_OVF =                                    sh.SST_QSTP_S1_OVF
        SST_QSTP_OVF_OFFSET =                             sh.SST_QSTP_S1_OVF_OFFSET
        SST_QSTP_OVF_RESET =                              sh.SST_QSTP_S1_OVF_RESET
        SST_QSTP_CTR =                                    sh.SST_QSTP_S1_CTR
        SST_QSTP_CTR_OFFSET =                             sh.SST_QSTP_S1_CTR_OFFSET
        SST_QSTP_CTR_RESET =                              sh.SST_QSTP_S1_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_QDM
        SST_QDMA =                                        sh.SST_QDMA_S1
        SST_QDMA_OVF =                                    sh.SST_QDMA_S1_OVF
        SST_QDMA_OVF_OFFSET =                             sh.SST_QDMA_S1_OVF_OFFSET
        SST_QDMA_OVF_RESET =                              sh.SST_QDMA_S1_OVF_RESET
        SST_QDMA_CTR =                                    sh.SST_QDMA_S1_CTR
        SST_QDMA_CTR_OFFSET =                             sh.SST_QDMA_S1_CTR_OFFSET
        SST_QDMA_CTR_RESET =                              sh.SST_QDMA_S1_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_DCP
        SST_DCPU =                                        sh.SST_DCPU_S1
        SST_DCPU_OVF =                                    sh.SST_DCPU_S1_OVF
        SST_DCPU_OVF_OFFSET =                             sh.SST_DCPU_S1_OVF_OFFSET
        SST_DCPU_OVF_RESET =                              sh.SST_DCPU_S1_OVF_RESET
        SST_DCPU_CTR =                                    sh.SST_DCPU_S1_CTR
        SST_DCPU_CTR_OFFSET =                             sh.SST_DCPU_S1_CTR_OFFSET
        SST_DCPU_CTR_RESET =                              sh.SST_DCPU_S1_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_DDS
        SST_DDSQ =                                        sh.SST_DDSQ_S1
        SST_DDSQ_OVF =                                    sh.SST_DDSQ_S1_OVF
        SST_DDSQ_OVF_OFFSET =                             sh.SST_DDSQ_S1_OVF_OFFSET
        SST_DDSQ_OVF_RESET =                              sh.SST_DDSQ_S1_OVF_RESET
        SST_DDSQ_CTR =                                    sh.SST_DDSQ_S1_CTR
        SST_DDSQ_CTR_OFFSET =                             sh.SST_DDSQ_S1_CTR_OFFSET
        SST_DDSQ_CTR_RESET =                              sh.SST_DDSQ_S1_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_DDM
        SST_DDMA =                                        sh.SST_DDMA_S1
        SST_DDMA_OVF =                                    sh.SST_DDMA_S1_OVF
        SST_DDMA_OVF_OFFSET =                             sh.SST_DDMA_S1_OVF_OFFSET
        SST_DDMA_OVF_RESET =                              sh.SST_DDMA_S1_OVF_RESET
        SST_DDMA_QCTR =                                   sh.SST_DDMA_S1_QCTR
        SST_DDMA_QCTR_OFFSET =                            sh.SST_DDMA_S1_QCTR_OFFSET
        SST_DDMA_QCTR_RESET =                             sh.SST_DDMA_S1_QCTR_RESET

class SegLogReg2:        
        # Definitions for CPI_Dbg_Segment::SLG_MEM
        sh = CPIQ_ONLY.SEG0.CPIN
        SLG_MEM =                                         sh.SLG_MEM_S2
        SLG_MEM_DATA =                                    sh.SLG_MEM_S2_DATA
        SLG_MEM_DATA_OFFSET =                             sh.SLG_MEM_S2_DATA_OFFSET
        SLG_MEM_DATA_RESET =                              sh.SLG_MEM_S2_DATA_RESET
        # Definitions for CPI_Dbg_Segment::SLG_MEM
        SLG_MEM_P =                                       sh.SLG_MEM_P_S2
        SLG_MEM_P_WADR_WE =                               sh.SLG_MEM_P_S2_WADR_WE
        SLG_MEM_P_WADR_WE_OFFSET =                        sh.SLG_MEM_P_S2_WADR_WE_OFFSET
        SLG_MEM_P_WADR_WE_RESET =                         sh.SLG_MEM_P_S2_WADR_WE_RESET
        SLG_MEM_P_WADR =                                  sh.SLG_MEM_P_S2_WADR
        SLG_MEM_P_WADR_OFFSET =                           sh.SLG_MEM_P_S2_WADR_OFFSET
        SLG_MEM_P_WADR_RESET =                            sh.SLG_MEM_P_S2_WADR_RESET
        SLG_MEM_P_RADR_WE =                               sh.SLG_MEM_P_S2_RADR_WE
        SLG_MEM_P_RADR_WE_OFFSET =                        sh.SLG_MEM_P_S2_RADR_WE_OFFSET
        SLG_MEM_P_RADR_WE_RESET =                         sh.SLG_MEM_P_S2_RADR_WE_RESET
        SLG_MEM_P_RADR =                                  sh.SLG_MEM_P_S2_RADR
        SLG_MEM_P_RADR_OFFSET =                           sh.SLG_MEM_P_S2_RADR_OFFSET
        SLG_MEM_P_RADR_RESET =                            sh.SLG_MEM_P_S2_RADR_RESET
        # Definitions for CPI_Dbg_Segment::SLG_CSR
        SLG_CSR =                                         sh.SLG_CSR_S2
        SLG_CSR_TRG =                                     sh.SLG_CSR_S2_TRG
        SLG_CSR_TRG_OFFSET =                              sh.SLG_CSR_S2_TRG_OFFSET
        SLG_CSR_TRG_RESET =                               sh.SLG_CSR_S2_TRG_RESET
        SLG_CSR_TRGAD =                                   sh.SLG_CSR_S2_TRGAD
        SLG_CSR_TRGAD_OFFSET =                            sh.SLG_CSR_S2_TRGAD_OFFSET
        SLG_CSR_TRGAD_RESET =                             sh.SLG_CSR_S2_TRGAD_RESET
        SLG_CSR_TRGRD =                                   sh.SLG_CSR_S2_TRGRD
        SLG_CSR_TRGRD_OFFSET =                            sh.SLG_CSR_S2_TRGRD_OFFSET
        SLG_CSR_TRGRD_RESET =                             sh.SLG_CSR_S2_TRGRD_RESET
        SLG_CSR_TRGWR =                                   sh.SLG_CSR_S2_TRGWR
        SLG_CSR_TRGWR_OFFSET =                            sh.SLG_CSR_S2_TRGWR_OFFSET
        SLG_CSR_TRGWR_RESET =                             sh.SLG_CSR_S2_TRGWR_RESET
        SLG_CSR_TRG_EN_WE =                               sh.SLG_CSR_S2_TRG_EN_WE
        SLG_CSR_TRG_EN_WE_OFFSET =                        sh.SLG_CSR_S2_TRG_EN_WE_OFFSET
        SLG_CSR_TRG_EN_WE_RESET =                         sh.SLG_CSR_S2_TRG_EN_WE_RESET
        SLG_CSR_RDT_EN =                                  sh.SLG_CSR_S2_RDT_EN
        SLG_CSR_RDT_EN_OFFSET =                           sh.SLG_CSR_S2_RDT_EN_OFFSET
        SLG_CSR_RDT_EN_RESET =                            sh.SLG_CSR_S2_RDT_EN_RESET
        SLG_CSR_WRT_EN =                                  sh.SLG_CSR_S2_WRT_EN
        SLG_CSR_WRT_EN_OFFSET =                           sh.SLG_CSR_S2_WRT_EN_OFFSET
        SLG_CSR_WRT_EN_RESET =                            sh.SLG_CSR_S2_WRT_EN_RESET
        SLG_CSR_HDRFLT_WE =                               sh.SLG_CSR_S2_HDRFLT_WE
        SLG_CSR_HDRFLT_WE_OFFSET =                        sh.SLG_CSR_S2_HDRFLT_WE_OFFSET
        SLG_CSR_HDRFLT_WE_RESET =                         sh.SLG_CSR_S2_HDRFLT_WE_RESET
        SLG_CSR_HDRFLT =                                  sh.SLG_CSR_S2_HDRFLT
        SLG_CSR_HDRFLT_OFFSET =                           sh.SLG_CSR_S2_HDRFLT_OFFSET
        SLG_CSR_HDRFLT_RESET =                            sh.SLG_CSR_S2_HDRFLT_RESET
        SLG_CSR_CP_SZ_WE =                                sh.SLG_CSR_S2_CP_SZ_WE
        SLG_CSR_CP_SZ_WE_OFFSET =                         sh.SLG_CSR_S2_CP_SZ_WE_OFFSET
        SLG_CSR_CP_SZ_WE_RESET =                          sh.SLG_CSR_S2_CP_SZ_WE_RESET
        SLG_CSR_CP_SZ =                                   sh.SLG_CSR_S2_CP_SZ
        SLG_CSR_CP_SZ_OFFSET =                            sh.SLG_CSR_S2_CP_SZ_OFFSET
        SLG_CSR_CP_SZ_RESET =                             sh.SLG_CSR_S2_CP_SZ_RESET
        SLG_CSR_TRIG_WE =                                 sh.SLG_CSR_S2_TRIG_WE
        SLG_CSR_TRIG_WE_OFFSET =                          sh.SLG_CSR_S2_TRIG_WE_OFFSET
        SLG_CSR_TRIG_WE_RESET =                           sh.SLG_CSR_S2_TRIG_WE_RESET
        SLG_CSR_GBL =                                     sh.SLG_CSR_S2_GBL
        SLG_CSR_GBL_OFFSET =                              sh.SLG_CSR_S2_GBL_OFFSET
        SLG_CSR_GBL_RESET =                               sh.SLG_CSR_S2_GBL_RESET
        SLG_CSR_SEL =                                     sh.SLG_CSR_S2_SEL
        SLG_CSR_SEL_OFFSET =                              sh.SLG_CSR_S2_SEL_OFFSET
        SLG_CSR_SEL_RESET =                               sh.SLG_CSR_S2_SEL_RESET
        SLG_CSR_EN_WE =                                   sh.SLG_CSR_S2_EN_WE
        SLG_CSR_EN_WE_OFFSET =                            sh.SLG_CSR_S2_EN_WE_OFFSET
        SLG_CSR_EN_WE_RESET =                             sh.SLG_CSR_S2_EN_WE_RESET
        SLG_CSR_EN =                                      sh.SLG_CSR_S2_EN
        SLG_CSR_EN_OFFSET =                               sh.SLG_CSR_S2_EN_OFFSET
        SLG_CSR_EN_RESET =                                sh.SLG_CSR_S2_EN_RESET
        # Definitions for CPI_Dbg_Segment::SLG_HLD
        SLG_HLDOFF =                                      sh.SLG_HLDOFF_S2
        SLG_HLDOFF_TCNT =                                 sh.SLG_HLDOFF_S2_TCNT
        SLG_HLDOFF_TCNT_OFFSET =                          sh.SLG_HLDOFF_S2_TCNT_OFFSET
        SLG_HLDOFF_TCNT_RESET =                           sh.SLG_HLDOFF_S2_TCNT_RESET
        SLG_HLDOFF_TVAL =                                 sh.SLG_HLDOFF_S2_TVAL
        SLG_HLDOFF_TVAL_OFFSET =                          sh.SLG_HLDOFF_S2_TVAL_OFFSET
        SLG_HLDOFF_TVAL_RESET =                           sh.SLG_HLDOFF_S2_TVAL_RESET
        # Definitions for CPI_Dbg_Segment::SLG_TAD
        SLG_TADR =                                        sh.SLG_TADR_S2
        SLG_TADR_RSRC =                                   sh.SLG_TADR_S2_RSRC
        SLG_TADR_RSRC_OFFSET =                            sh.SLG_TADR_S2_RSRC_OFFSET
        SLG_TADR_RSRC_RESET =                             sh.SLG_TADR_S2_RSRC_RESET
        SLG_TADR_FUNC =                                   sh.SLG_TADR_S2_FUNC
        SLG_TADR_FUNC_OFFSET =                            sh.SLG_TADR_S2_FUNC_OFFSET
        SLG_TADR_FUNC_RESET =                             sh.SLG_TADR_S2_FUNC_RESET
        # Definitions for CPI_Dbg_Segment::SLG_AMS
        SLG_AMSK =                                        sh.SLG_AMSK_S2
        SLG_AMSK_RSRC =                                   sh.SLG_AMSK_S2_RSRC
        SLG_AMSK_RSRC_OFFSET =                            sh.SLG_AMSK_S2_RSRC_OFFSET
        SLG_AMSK_RSRC_RESET =                             sh.SLG_AMSK_S2_RSRC_RESET
        SLG_AMSK_FUNC =                                   sh.SLG_AMSK_S2_FUNC
        SLG_AMSK_FUNC_OFFSET =                            sh.SLG_AMSK_S2_FUNC_OFFSET
        SLG_AMSK_FUNC_RESET =                             sh.SLG_AMSK_S2_FUNC_RESET
        # Definitions for CPI_Dbg_Segment::SLG_DTR
        SLG_DTRG =                                        sh.SLG_DTRG_S2
        SLG_DTRG_DATA =                                   sh.SLG_DTRG_S2_DATA
        SLG_DTRG_DATA_OFFSET =                            sh.SLG_DTRG_S2_DATA_OFFSET
        SLG_DTRG_DATA_RESET =                             sh.SLG_DTRG_S2_DATA_RESET
        # Definitions for CPI_Dbg_Segment::SLG_DMS
        SLG_DMSK =                                        sh.SLG_DMSK_S2
        SLG_DMSK_MASK =                                   sh.SLG_DMSK_S2_MASK
        SLG_DMSK_MASK_OFFSET =                            sh.SLG_DMSK_S2_MASK_OFFSET
        SLG_DMSK_MASK_RESET =                             sh.SLG_DMSK_S2_MASK_RESET
        # Definitions for CPI_Dbg_Segment::SST_MAX
        SST_MAXIO =                                       sh.SST_MAXIO_S2
        SST_MAXIO_RST =                                   sh.SST_MAXIO_S2_RST
        SST_MAXIO_RST_OFFSET =                            sh.SST_MAXIO_S2_RST_OFFSET
        SST_MAXIO_RST_RESET =                             sh.SST_MAXIO_S2_RST_RESET
        SST_MAXIO_RDACNT =                                sh.SST_MAXIO_S2_RDACNT
        SST_MAXIO_RDACNT_OFFSET =                         sh.SST_MAXIO_S2_RDACNT_OFFSET
        SST_MAXIO_RDACNT_RESET =                          sh.SST_MAXIO_S2_RDACNT_RESET
        SST_MAXIO_INFCNT =                                sh.SST_MAXIO_S2_INFCNT
        SST_MAXIO_INFCNT_OFFSET =                         sh.SST_MAXIO_S2_INFCNT_OFFSET
        SST_MAXIO_INFCNT_RESET =                          sh.SST_MAXIO_S2_INFCNT_RESET
        # Definitions for CPI_Dbg_Segment::SST_MAX
        SST_MAXQ =                                        sh.SST_MAXQ_S2
        SST_MAXQ_HTIM =                                   sh.SST_MAXQ_S2_HTIM
        SST_MAXQ_HTIM_OFFSET =                            sh.SST_MAXQ_S2_HTIM_OFFSET
        SST_MAXQ_HTIM_RESET =                             sh.SST_MAXQ_S2_HTIM_RESET
        SST_MAXQ_WCNT =                                   sh.SST_MAXQ_S2_WCNT
        SST_MAXQ_WCNT_OFFSET =                            sh.SST_MAXQ_S2_WCNT_OFFSET
        SST_MAXQ_WCNT_RESET =                             sh.SST_MAXQ_S2_WCNT_RESET
        # Definitions for CPI_Dbg_Segment::SST_QCP
        SST_QCPU =                                        sh.SST_QCPU_S2
        SST_QCPU_OVF =                                    sh.SST_QCPU_S2_OVF
        SST_QCPU_OVF_OFFSET =                             sh.SST_QCPU_S2_OVF_OFFSET
        SST_QCPU_OVF_RESET =                              sh.SST_QCPU_S2_OVF_RESET
        SST_QCPU_CTR =                                    sh.SST_QCPU_S2_CTR
        SST_QCPU_CTR_OFFSET =                             sh.SST_QCPU_S2_CTR_OFFSET
        SST_QCPU_CTR_RESET =                              sh.SST_QCPU_S2_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_QDS
        SST_QDSQ =                                        sh.SST_QDSQ_S2
        SST_QDSQ_OVF =                                    sh.SST_QDSQ_S2_OVF
        SST_QDSQ_OVF_OFFSET =                             sh.SST_QDSQ_S2_OVF_OFFSET
        SST_QDSQ_OVF_RESET =                              sh.SST_QDSQ_S2_OVF_RESET
        SST_QDSQ_CTR =                                    sh.SST_QDSQ_S2_CTR
        SST_QDSQ_CTR_OFFSET =                             sh.SST_QDSQ_S2_CTR_OFFSET
        SST_QDSQ_CTR_RESET =                              sh.SST_QDSQ_S2_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_QST
        SST_QSTP =                                        sh.SST_QSTP_S2
        SST_QSTP_OVF =                                    sh.SST_QSTP_S2_OVF
        SST_QSTP_OVF_OFFSET =                             sh.SST_QSTP_S2_OVF_OFFSET
        SST_QSTP_OVF_RESET =                              sh.SST_QSTP_S2_OVF_RESET
        SST_QSTP_CTR =                                    sh.SST_QSTP_S2_CTR
        SST_QSTP_CTR_OFFSET =                             sh.SST_QSTP_S2_CTR_OFFSET
        SST_QSTP_CTR_RESET =                              sh.SST_QSTP_S2_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_QDM
        SST_QDMA =                                        sh.SST_QDMA_S2
        SST_QDMA_OVF =                                    sh.SST_QDMA_S2_OVF
        SST_QDMA_OVF_OFFSET =                             sh.SST_QDMA_S2_OVF_OFFSET
        SST_QDMA_OVF_RESET =                              sh.SST_QDMA_S2_OVF_RESET
        SST_QDMA_CTR =                                    sh.SST_QDMA_S2_CTR
        SST_QDMA_CTR_OFFSET =                             sh.SST_QDMA_S2_CTR_OFFSET
        SST_QDMA_CTR_RESET =                              sh.SST_QDMA_S2_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_DCP
        SST_DCPU =                                        sh.SST_DCPU_S2
        SST_DCPU_OVF =                                    sh.SST_DCPU_S2_OVF
        SST_DCPU_OVF_OFFSET =                             sh.SST_DCPU_S2_OVF_OFFSET
        SST_DCPU_OVF_RESET =                              sh.SST_DCPU_S2_OVF_RESET
        SST_DCPU_CTR =                                    sh.SST_DCPU_S2_CTR
        SST_DCPU_CTR_OFFSET =                             sh.SST_DCPU_S2_CTR_OFFSET
        SST_DCPU_CTR_RESET =                              sh.SST_DCPU_S2_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_DDS
        SST_DDSQ =                                        sh.SST_DDSQ_S2
        SST_DDSQ_OVF =                                    sh.SST_DDSQ_S2_OVF
        SST_DDSQ_OVF_OFFSET =                             sh.SST_DDSQ_S2_OVF_OFFSET
        SST_DDSQ_OVF_RESET =                              sh.SST_DDSQ_S2_OVF_RESET
        SST_DDSQ_CTR =                                    sh.SST_DDSQ_S2_CTR
        SST_DDSQ_CTR_OFFSET =                             sh.SST_DDSQ_S2_CTR_OFFSET
        SST_DDSQ_CTR_RESET =                              sh.SST_DDSQ_S2_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_DDM
        SST_DDMA =                                        sh.SST_DDMA_S2
        SST_DDMA_OVF =                                    sh.SST_DDMA_S2_OVF
        SST_DDMA_OVF_OFFSET =                             sh.SST_DDMA_S2_OVF_OFFSET
        SST_DDMA_OVF_RESET =                              sh.SST_DDMA_S2_OVF_RESET
        SST_DDMA_QCTR =                                   sh.SST_DDMA_S2_QCTR
        SST_DDMA_QCTR_OFFSET =                            sh.SST_DDMA_S2_QCTR_OFFSET
        SST_DDMA_QCTR_RESET =                             sh.SST_DDMA_S2_QCTR_RESET

class SegLogReg3:        
        # Definitions for CPI_Dbg_Segment::SLG_MEM
        sh = CPIQ_ONLY.SEG0.CPIN
        SLG_MEM =                                         sh.SLG_MEM_S3
        SLG_MEM_DATA =                                    sh.SLG_MEM_S3_DATA
        SLG_MEM_DATA_OFFSET =                             sh.SLG_MEM_S3_DATA_OFFSET
        SLG_MEM_DATA_RESET =                              sh.SLG_MEM_S3_DATA_RESET
        # Definitions for CPI_Dbg_Segment::SLG_MEM
        SLG_MEM_P =                                       sh.SLG_MEM_P_S3
        SLG_MEM_P_WADR_WE =                               sh.SLG_MEM_P_S3_WADR_WE
        SLG_MEM_P_WADR_WE_OFFSET =                        sh.SLG_MEM_P_S3_WADR_WE_OFFSET
        SLG_MEM_P_WADR_WE_RESET =                         sh.SLG_MEM_P_S3_WADR_WE_RESET
        SLG_MEM_P_WADR =                                  sh.SLG_MEM_P_S3_WADR
        SLG_MEM_P_WADR_OFFSET =                           sh.SLG_MEM_P_S3_WADR_OFFSET
        SLG_MEM_P_WADR_RESET =                            sh.SLG_MEM_P_S3_WADR_RESET
        SLG_MEM_P_RADR_WE =                               sh.SLG_MEM_P_S3_RADR_WE
        SLG_MEM_P_RADR_WE_OFFSET =                        sh.SLG_MEM_P_S3_RADR_WE_OFFSET
        SLG_MEM_P_RADR_WE_RESET =                         sh.SLG_MEM_P_S3_RADR_WE_RESET
        SLG_MEM_P_RADR =                                  sh.SLG_MEM_P_S3_RADR
        SLG_MEM_P_RADR_OFFSET =                           sh.SLG_MEM_P_S3_RADR_OFFSET
        SLG_MEM_P_RADR_RESET =                            sh.SLG_MEM_P_S3_RADR_RESET
        # Definitions for CPI_Dbg_Segment::SLG_CSR
        SLG_CSR =                                         sh.SLG_CSR_S3
        SLG_CSR_TRG =                                     sh.SLG_CSR_S3_TRG
        SLG_CSR_TRG_OFFSET =                              sh.SLG_CSR_S3_TRG_OFFSET
        SLG_CSR_TRG_RESET =                               sh.SLG_CSR_S3_TRG_RESET
        SLG_CSR_TRGAD =                                   sh.SLG_CSR_S3_TRGAD
        SLG_CSR_TRGAD_OFFSET =                            sh.SLG_CSR_S3_TRGAD_OFFSET
        SLG_CSR_TRGAD_RESET =                             sh.SLG_CSR_S3_TRGAD_RESET
        SLG_CSR_TRGRD =                                   sh.SLG_CSR_S3_TRGRD
        SLG_CSR_TRGRD_OFFSET =                            sh.SLG_CSR_S3_TRGRD_OFFSET
        SLG_CSR_TRGRD_RESET =                             sh.SLG_CSR_S3_TRGRD_RESET
        SLG_CSR_TRGWR =                                   sh.SLG_CSR_S3_TRGWR
        SLG_CSR_TRGWR_OFFSET =                            sh.SLG_CSR_S3_TRGWR_OFFSET
        SLG_CSR_TRGWR_RESET =                             sh.SLG_CSR_S3_TRGWR_RESET
        SLG_CSR_TRG_EN_WE =                               sh.SLG_CSR_S3_TRG_EN_WE
        SLG_CSR_TRG_EN_WE_OFFSET =                        sh.SLG_CSR_S3_TRG_EN_WE_OFFSET
        SLG_CSR_TRG_EN_WE_RESET =                         sh.SLG_CSR_S3_TRG_EN_WE_RESET
        SLG_CSR_RDT_EN =                                  sh.SLG_CSR_S3_RDT_EN
        SLG_CSR_RDT_EN_OFFSET =                           sh.SLG_CSR_S3_RDT_EN_OFFSET
        SLG_CSR_RDT_EN_RESET =                            sh.SLG_CSR_S3_RDT_EN_RESET
        SLG_CSR_WRT_EN =                                  sh.SLG_CSR_S3_WRT_EN
        SLG_CSR_WRT_EN_OFFSET =                           sh.SLG_CSR_S3_WRT_EN_OFFSET
        SLG_CSR_WRT_EN_RESET =                            sh.SLG_CSR_S3_WRT_EN_RESET
        SLG_CSR_HDRFLT_WE =                               sh.SLG_CSR_S3_HDRFLT_WE
        SLG_CSR_HDRFLT_WE_OFFSET =                        sh.SLG_CSR_S3_HDRFLT_WE_OFFSET
        SLG_CSR_HDRFLT_WE_RESET =                         sh.SLG_CSR_S3_HDRFLT_WE_RESET
        SLG_CSR_HDRFLT =                                  sh.SLG_CSR_S3_HDRFLT
        SLG_CSR_HDRFLT_OFFSET =                           sh.SLG_CSR_S3_HDRFLT_OFFSET
        SLG_CSR_HDRFLT_RESET =                            sh.SLG_CSR_S3_HDRFLT_RESET
        SLG_CSR_CP_SZ_WE =                                sh.SLG_CSR_S3_CP_SZ_WE
        SLG_CSR_CP_SZ_WE_OFFSET =                         sh.SLG_CSR_S3_CP_SZ_WE_OFFSET
        SLG_CSR_CP_SZ_WE_RESET =                          sh.SLG_CSR_S3_CP_SZ_WE_RESET
        SLG_CSR_CP_SZ =                                   sh.SLG_CSR_S3_CP_SZ
        SLG_CSR_CP_SZ_OFFSET =                            sh.SLG_CSR_S3_CP_SZ_OFFSET
        SLG_CSR_CP_SZ_RESET =                             sh.SLG_CSR_S3_CP_SZ_RESET
        SLG_CSR_TRIG_WE =                                 sh.SLG_CSR_S3_TRIG_WE
        SLG_CSR_TRIG_WE_OFFSET =                          sh.SLG_CSR_S3_TRIG_WE_OFFSET
        SLG_CSR_TRIG_WE_RESET =                           sh.SLG_CSR_S3_TRIG_WE_RESET
        SLG_CSR_GBL =                                     sh.SLG_CSR_S3_GBL
        SLG_CSR_GBL_OFFSET =                              sh.SLG_CSR_S3_GBL_OFFSET
        SLG_CSR_GBL_RESET =                               sh.SLG_CSR_S3_GBL_RESET
        SLG_CSR_SEL =                                     sh.SLG_CSR_S3_SEL
        SLG_CSR_SEL_OFFSET =                              sh.SLG_CSR_S3_SEL_OFFSET
        SLG_CSR_SEL_RESET =                               sh.SLG_CSR_S3_SEL_RESET
        SLG_CSR_EN_WE =                                   sh.SLG_CSR_S3_EN_WE
        SLG_CSR_EN_WE_OFFSET =                            sh.SLG_CSR_S3_EN_WE_OFFSET
        SLG_CSR_EN_WE_RESET =                             sh.SLG_CSR_S3_EN_WE_RESET
        SLG_CSR_EN =                                      sh.SLG_CSR_S3_EN
        SLG_CSR_EN_OFFSET =                               sh.SLG_CSR_S3_EN_OFFSET
        SLG_CSR_EN_RESET =                                sh.SLG_CSR_S3_EN_RESET
        # Definitions for CPI_Dbg_Segment::SLG_HLD
        SLG_HLDOFF =                                      sh.SLG_HLDOFF_S3
        SLG_HLDOFF_TCNT =                                 sh.SLG_HLDOFF_S3_TCNT
        SLG_HLDOFF_TCNT_OFFSET =                          sh.SLG_HLDOFF_S3_TCNT_OFFSET
        SLG_HLDOFF_TCNT_RESET =                           sh.SLG_HLDOFF_S3_TCNT_RESET
        SLG_HLDOFF_TVAL =                                 sh.SLG_HLDOFF_S3_TVAL
        SLG_HLDOFF_TVAL_OFFSET =                          sh.SLG_HLDOFF_S3_TVAL_OFFSET
        SLG_HLDOFF_TVAL_RESET =                           sh.SLG_HLDOFF_S3_TVAL_RESET
        # Definitions for CPI_Dbg_Segment::SLG_TAD
        SLG_TADR =                                        sh.SLG_TADR_S3
        SLG_TADR_RSRC =                                   sh.SLG_TADR_S3_RSRC
        SLG_TADR_RSRC_OFFSET =                            sh.SLG_TADR_S3_RSRC_OFFSET
        SLG_TADR_RSRC_RESET =                             sh.SLG_TADR_S3_RSRC_RESET
        SLG_TADR_FUNC =                                   sh.SLG_TADR_S3_FUNC
        SLG_TADR_FUNC_OFFSET =                            sh.SLG_TADR_S3_FUNC_OFFSET
        SLG_TADR_FUNC_RESET =                             sh.SLG_TADR_S3_FUNC_RESET
        # Definitions for CPI_Dbg_Segment::SLG_AMS
        SLG_AMSK =                                        sh.SLG_AMSK_S3
        SLG_AMSK_RSRC =                                   sh.SLG_AMSK_S3_RSRC
        SLG_AMSK_RSRC_OFFSET =                            sh.SLG_AMSK_S3_RSRC_OFFSET
        SLG_AMSK_RSRC_RESET =                             sh.SLG_AMSK_S3_RSRC_RESET
        SLG_AMSK_FUNC =                                   sh.SLG_AMSK_S3_FUNC
        SLG_AMSK_FUNC_OFFSET =                            sh.SLG_AMSK_S3_FUNC_OFFSET
        SLG_AMSK_FUNC_RESET =                             sh.SLG_AMSK_S3_FUNC_RESET
        # Definitions for CPI_Dbg_Segment::SLG_DTR
        SLG_DTRG =                                        sh.SLG_DTRG_S3
        SLG_DTRG_DATA =                                   sh.SLG_DTRG_S3_DATA
        SLG_DTRG_DATA_OFFSET =                            sh.SLG_DTRG_S3_DATA_OFFSET
        SLG_DTRG_DATA_RESET =                             sh.SLG_DTRG_S3_DATA_RESET
        # Definitions for CPI_Dbg_Segment::SLG_DMS
        SLG_DMSK =                                        sh.SLG_DMSK_S3
        SLG_DMSK_MASK =                                   sh.SLG_DMSK_S3_MASK
        SLG_DMSK_MASK_OFFSET =                            sh.SLG_DMSK_S3_MASK_OFFSET
        SLG_DMSK_MASK_RESET =                             sh.SLG_DMSK_S3_MASK_RESET
        # Definitions for CPI_Dbg_Segment::SST_MAX
        SST_MAXIO =                                       sh.SST_MAXIO_S3
        SST_MAXIO_RST =                                   sh.SST_MAXIO_S3_RST
        SST_MAXIO_RST_OFFSET =                            sh.SST_MAXIO_S3_RST_OFFSET
        SST_MAXIO_RST_RESET =                             sh.SST_MAXIO_S3_RST_RESET
        SST_MAXIO_RDACNT =                                sh.SST_MAXIO_S3_RDACNT
        SST_MAXIO_RDACNT_OFFSET =                         sh.SST_MAXIO_S3_RDACNT_OFFSET
        SST_MAXIO_RDACNT_RESET =                          sh.SST_MAXIO_S3_RDACNT_RESET
        SST_MAXIO_INFCNT =                                sh.SST_MAXIO_S3_INFCNT
        SST_MAXIO_INFCNT_OFFSET =                         sh.SST_MAXIO_S3_INFCNT_OFFSET
        SST_MAXIO_INFCNT_RESET =                          sh.SST_MAXIO_S3_INFCNT_RESET
        # Definitions for CPI_Dbg_Segment::SST_MAX
        SST_MAXQ =                                        sh.SST_MAXQ_S3
        SST_MAXQ_HTIM =                                   sh.SST_MAXQ_S3_HTIM
        SST_MAXQ_HTIM_OFFSET =                            sh.SST_MAXQ_S3_HTIM_OFFSET
        SST_MAXQ_HTIM_RESET =                             sh.SST_MAXQ_S3_HTIM_RESET
        SST_MAXQ_WCNT =                                   sh.SST_MAXQ_S3_WCNT
        SST_MAXQ_WCNT_OFFSET =                            sh.SST_MAXQ_S3_WCNT_OFFSET
        SST_MAXQ_WCNT_RESET =                             sh.SST_MAXQ_S3_WCNT_RESET
        # Definitions for CPI_Dbg_Segment::SST_QCP
        SST_QCPU =                                        sh.SST_QCPU_S3
        SST_QCPU_OVF =                                    sh.SST_QCPU_S3_OVF
        SST_QCPU_OVF_OFFSET =                             sh.SST_QCPU_S3_OVF_OFFSET
        SST_QCPU_OVF_RESET =                              sh.SST_QCPU_S3_OVF_RESET
        SST_QCPU_CTR =                                    sh.SST_QCPU_S3_CTR
        SST_QCPU_CTR_OFFSET =                             sh.SST_QCPU_S3_CTR_OFFSET
        SST_QCPU_CTR_RESET =                              sh.SST_QCPU_S3_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_QDS
        SST_QDSQ =                                        sh.SST_QDSQ_S3
        SST_QDSQ_OVF =                                    sh.SST_QDSQ_S3_OVF
        SST_QDSQ_OVF_OFFSET =                             sh.SST_QDSQ_S3_OVF_OFFSET
        SST_QDSQ_OVF_RESET =                              sh.SST_QDSQ_S3_OVF_RESET
        SST_QDSQ_CTR =                                    sh.SST_QDSQ_S3_CTR
        SST_QDSQ_CTR_OFFSET =                             sh.SST_QDSQ_S3_CTR_OFFSET
        SST_QDSQ_CTR_RESET =                              sh.SST_QDSQ_S3_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_QST
        SST_QSTP =                                        sh.SST_QSTP_S3
        SST_QSTP_OVF =                                    sh.SST_QSTP_S3_OVF
        SST_QSTP_OVF_OFFSET =                             sh.SST_QSTP_S3_OVF_OFFSET
        SST_QSTP_OVF_RESET =                              sh.SST_QSTP_S3_OVF_RESET
        SST_QSTP_CTR =                                    sh.SST_QSTP_S3_CTR
        SST_QSTP_CTR_OFFSET =                             sh.SST_QSTP_S3_CTR_OFFSET
        SST_QSTP_CTR_RESET =                              sh.SST_QSTP_S3_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_QDM
        SST_QDMA =                                        sh.SST_QDMA_S3
        SST_QDMA_OVF =                                    sh.SST_QDMA_S3_OVF
        SST_QDMA_OVF_OFFSET =                             sh.SST_QDMA_S3_OVF_OFFSET
        SST_QDMA_OVF_RESET =                              sh.SST_QDMA_S3_OVF_RESET
        SST_QDMA_CTR =                                    sh.SST_QDMA_S3_CTR
        SST_QDMA_CTR_OFFSET =                             sh.SST_QDMA_S3_CTR_OFFSET
        SST_QDMA_CTR_RESET =                              sh.SST_QDMA_S3_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_DCP
        SST_DCPU =                                        sh.SST_DCPU_S3
        SST_DCPU_OVF =                                    sh.SST_DCPU_S3_OVF
        SST_DCPU_OVF_OFFSET =                             sh.SST_DCPU_S3_OVF_OFFSET
        SST_DCPU_OVF_RESET =                              sh.SST_DCPU_S3_OVF_RESET
        SST_DCPU_CTR =                                    sh.SST_DCPU_S3_CTR
        SST_DCPU_CTR_OFFSET =                             sh.SST_DCPU_S3_CTR_OFFSET
        SST_DCPU_CTR_RESET =                              sh.SST_DCPU_S3_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_DDS
        SST_DDSQ =                                        sh.SST_DDSQ_S3
        SST_DDSQ_OVF =                                    sh.SST_DDSQ_S3_OVF
        SST_DDSQ_OVF_OFFSET =                             sh.SST_DDSQ_S3_OVF_OFFSET
        SST_DDSQ_OVF_RESET =                              sh.SST_DDSQ_S3_OVF_RESET
        SST_DDSQ_CTR =                                    sh.SST_DDSQ_S3_CTR
        SST_DDSQ_CTR_OFFSET =                             sh.SST_DDSQ_S3_CTR_OFFSET
        SST_DDSQ_CTR_RESET =                              sh.SST_DDSQ_S3_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_DDM
        SST_DDMA =                                        sh.SST_DDMA_S3
        SST_DDMA_OVF =                                    sh.SST_DDMA_S3_OVF
        SST_DDMA_OVF_OFFSET =                             sh.SST_DDMA_S3_OVF_OFFSET
        SST_DDMA_OVF_RESET =                              sh.SST_DDMA_S3_OVF_RESET
        SST_DDMA_QCTR =                                   sh.SST_DDMA_S3_QCTR
        SST_DDMA_QCTR_OFFSET =                            sh.SST_DDMA_S3_QCTR_OFFSET
        SST_DDMA_QCTR_RESET =                             sh.SST_DDMA_S3_QCTR_RESET

class SegLogReg4:        
        # Definitions for CPI_Dbg_Segment::SLG_MEM
        sh = CPIQ_ONLY.SEG0.CPIN
        SLG_MEM =                                         sh.SLG_MEM_S4
        SLG_MEM_DATA =                                    sh.SLG_MEM_S4_DATA
        SLG_MEM_DATA_OFFSET =                             sh.SLG_MEM_S4_DATA_OFFSET
        SLG_MEM_DATA_RESET =                              sh.SLG_MEM_S4_DATA_RESET
        # Definitions for CPI_Dbg_Segment::SLG_MEM
        SLG_MEM_P =                                       sh.SLG_MEM_P_S4
        SLG_MEM_P_WADR_WE =                               sh.SLG_MEM_P_S4_WADR_WE
        SLG_MEM_P_WADR_WE_OFFSET =                        sh.SLG_MEM_P_S4_WADR_WE_OFFSET
        SLG_MEM_P_WADR_WE_RESET =                         sh.SLG_MEM_P_S4_WADR_WE_RESET
        SLG_MEM_P_WADR =                                  sh.SLG_MEM_P_S4_WADR
        SLG_MEM_P_WADR_OFFSET =                           sh.SLG_MEM_P_S4_WADR_OFFSET
        SLG_MEM_P_WADR_RESET =                            sh.SLG_MEM_P_S4_WADR_RESET
        SLG_MEM_P_RADR_WE =                               sh.SLG_MEM_P_S4_RADR_WE
        SLG_MEM_P_RADR_WE_OFFSET =                        sh.SLG_MEM_P_S4_RADR_WE_OFFSET
        SLG_MEM_P_RADR_WE_RESET =                         sh.SLG_MEM_P_S4_RADR_WE_RESET
        SLG_MEM_P_RADR =                                  sh.SLG_MEM_P_S4_RADR
        SLG_MEM_P_RADR_OFFSET =                           sh.SLG_MEM_P_S4_RADR_OFFSET
        SLG_MEM_P_RADR_RESET =                            sh.SLG_MEM_P_S4_RADR_RESET
        # Definitions for CPI_Dbg_Segment::SLG_CSR
        SLG_CSR =                                         sh.SLG_CSR_S4
        SLG_CSR_TRG =                                     sh.SLG_CSR_S4_TRG
        SLG_CSR_TRG_OFFSET =                              sh.SLG_CSR_S4_TRG_OFFSET
        SLG_CSR_TRG_RESET =                               sh.SLG_CSR_S4_TRG_RESET
        SLG_CSR_TRGAD =                                   sh.SLG_CSR_S4_TRGAD
        SLG_CSR_TRGAD_OFFSET =                            sh.SLG_CSR_S4_TRGAD_OFFSET
        SLG_CSR_TRGAD_RESET =                             sh.SLG_CSR_S4_TRGAD_RESET
        SLG_CSR_TRGRD =                                   sh.SLG_CSR_S4_TRGRD
        SLG_CSR_TRGRD_OFFSET =                            sh.SLG_CSR_S4_TRGRD_OFFSET
        SLG_CSR_TRGRD_RESET =                             sh.SLG_CSR_S4_TRGRD_RESET
        SLG_CSR_TRGWR =                                   sh.SLG_CSR_S4_TRGWR
        SLG_CSR_TRGWR_OFFSET =                            sh.SLG_CSR_S4_TRGWR_OFFSET
        SLG_CSR_TRGWR_RESET =                             sh.SLG_CSR_S4_TRGWR_RESET
        SLG_CSR_TRG_EN_WE =                               sh.SLG_CSR_S4_TRG_EN_WE
        SLG_CSR_TRG_EN_WE_OFFSET =                        sh.SLG_CSR_S4_TRG_EN_WE_OFFSET
        SLG_CSR_TRG_EN_WE_RESET =                         sh.SLG_CSR_S4_TRG_EN_WE_RESET
        SLG_CSR_RDT_EN =                                  sh.SLG_CSR_S4_RDT_EN
        SLG_CSR_RDT_EN_OFFSET =                           sh.SLG_CSR_S4_RDT_EN_OFFSET
        SLG_CSR_RDT_EN_RESET =                            sh.SLG_CSR_S4_RDT_EN_RESET
        SLG_CSR_WRT_EN =                                  sh.SLG_CSR_S4_WRT_EN
        SLG_CSR_WRT_EN_OFFSET =                           sh.SLG_CSR_S4_WRT_EN_OFFSET
        SLG_CSR_WRT_EN_RESET =                            sh.SLG_CSR_S4_WRT_EN_RESET
        SLG_CSR_HDRFLT_WE =                               sh.SLG_CSR_S4_HDRFLT_WE
        SLG_CSR_HDRFLT_WE_OFFSET =                        sh.SLG_CSR_S4_HDRFLT_WE_OFFSET
        SLG_CSR_HDRFLT_WE_RESET =                         sh.SLG_CSR_S4_HDRFLT_WE_RESET
        SLG_CSR_HDRFLT =                                  sh.SLG_CSR_S4_HDRFLT
        SLG_CSR_HDRFLT_OFFSET =                           sh.SLG_CSR_S4_HDRFLT_OFFSET
        SLG_CSR_HDRFLT_RESET =                            sh.SLG_CSR_S4_HDRFLT_RESET
        SLG_CSR_CP_SZ_WE =                                sh.SLG_CSR_S4_CP_SZ_WE
        SLG_CSR_CP_SZ_WE_OFFSET =                         sh.SLG_CSR_S4_CP_SZ_WE_OFFSET
        SLG_CSR_CP_SZ_WE_RESET =                          sh.SLG_CSR_S4_CP_SZ_WE_RESET
        SLG_CSR_CP_SZ =                                   sh.SLG_CSR_S4_CP_SZ
        SLG_CSR_CP_SZ_OFFSET =                            sh.SLG_CSR_S4_CP_SZ_OFFSET
        SLG_CSR_CP_SZ_RESET =                             sh.SLG_CSR_S4_CP_SZ_RESET
        SLG_CSR_TRIG_WE =                                 sh.SLG_CSR_S4_TRIG_WE
        SLG_CSR_TRIG_WE_OFFSET =                          sh.SLG_CSR_S4_TRIG_WE_OFFSET
        SLG_CSR_TRIG_WE_RESET =                           sh.SLG_CSR_S4_TRIG_WE_RESET
        SLG_CSR_GBL =                                     sh.SLG_CSR_S4_GBL
        SLG_CSR_GBL_OFFSET =                              sh.SLG_CSR_S4_GBL_OFFSET
        SLG_CSR_GBL_RESET =                               sh.SLG_CSR_S4_GBL_RESET
        SLG_CSR_SEL =                                     sh.SLG_CSR_S4_SEL
        SLG_CSR_SEL_OFFSET =                              sh.SLG_CSR_S4_SEL_OFFSET
        SLG_CSR_SEL_RESET =                               sh.SLG_CSR_S4_SEL_RESET
        SLG_CSR_EN_WE =                                   sh.SLG_CSR_S4_EN_WE
        SLG_CSR_EN_WE_OFFSET =                            sh.SLG_CSR_S4_EN_WE_OFFSET
        SLG_CSR_EN_WE_RESET =                             sh.SLG_CSR_S4_EN_WE_RESET
        SLG_CSR_EN =                                      sh.SLG_CSR_S4_EN
        SLG_CSR_EN_OFFSET =                               sh.SLG_CSR_S4_EN_OFFSET
        SLG_CSR_EN_RESET =                                sh.SLG_CSR_S4_EN_RESET
        # Definitions for CPI_Dbg_Segment::SLG_HLD
        SLG_HLDOFF =                                      sh.SLG_HLDOFF_S4
        SLG_HLDOFF_TCNT =                                 sh.SLG_HLDOFF_S4_TCNT
        SLG_HLDOFF_TCNT_OFFSET =                          sh.SLG_HLDOFF_S4_TCNT_OFFSET
        SLG_HLDOFF_TCNT_RESET =                           sh.SLG_HLDOFF_S4_TCNT_RESET
        SLG_HLDOFF_TVAL =                                 sh.SLG_HLDOFF_S4_TVAL
        SLG_HLDOFF_TVAL_OFFSET =                          sh.SLG_HLDOFF_S4_TVAL_OFFSET
        SLG_HLDOFF_TVAL_RESET =                           sh.SLG_HLDOFF_S4_TVAL_RESET
        # Definitions for CPI_Dbg_Segment::SLG_TAD
        SLG_TADR =                                        sh.SLG_TADR_S4
        SLG_TADR_RSRC =                                   sh.SLG_TADR_S4_RSRC
        SLG_TADR_RSRC_OFFSET =                            sh.SLG_TADR_S4_RSRC_OFFSET
        SLG_TADR_RSRC_RESET =                             sh.SLG_TADR_S4_RSRC_RESET
        SLG_TADR_FUNC =                                   sh.SLG_TADR_S4_FUNC
        SLG_TADR_FUNC_OFFSET =                            sh.SLG_TADR_S4_FUNC_OFFSET
        SLG_TADR_FUNC_RESET =                             sh.SLG_TADR_S4_FUNC_RESET
        # Definitions for CPI_Dbg_Segment::SLG_AMS
        SLG_AMSK =                                        sh.SLG_AMSK_S4
        SLG_AMSK_RSRC =                                   sh.SLG_AMSK_S4_RSRC
        SLG_AMSK_RSRC_OFFSET =                            sh.SLG_AMSK_S4_RSRC_OFFSET
        SLG_AMSK_RSRC_RESET =                             sh.SLG_AMSK_S4_RSRC_RESET
        SLG_AMSK_FUNC =                                   sh.SLG_AMSK_S4_FUNC
        SLG_AMSK_FUNC_OFFSET =                            sh.SLG_AMSK_S4_FUNC_OFFSET
        SLG_AMSK_FUNC_RESET =                             sh.SLG_AMSK_S4_FUNC_RESET
        # Definitions for CPI_Dbg_Segment::SLG_DTR
        SLG_DTRG =                                        sh.SLG_DTRG_S4
        SLG_DTRG_DATA =                                   sh.SLG_DTRG_S4_DATA
        SLG_DTRG_DATA_OFFSET =                            sh.SLG_DTRG_S4_DATA_OFFSET
        SLG_DTRG_DATA_RESET =                             sh.SLG_DTRG_S4_DATA_RESET
        # Definitions for CPI_Dbg_Segment::SLG_DMS
        SLG_DMSK =                                        sh.SLG_DMSK_S4
        SLG_DMSK_MASK =                                   sh.SLG_DMSK_S4_MASK
        SLG_DMSK_MASK_OFFSET =                            sh.SLG_DMSK_S4_MASK_OFFSET
        SLG_DMSK_MASK_RESET =                             sh.SLG_DMSK_S4_MASK_RESET
        # Definitions for CPI_Dbg_Segment::SST_MAX
        SST_MAXIO =                                       sh.SST_MAXIO_S4
        SST_MAXIO_RST =                                   sh.SST_MAXIO_S4_RST
        SST_MAXIO_RST_OFFSET =                            sh.SST_MAXIO_S4_RST_OFFSET
        SST_MAXIO_RST_RESET =                             sh.SST_MAXIO_S4_RST_RESET
        SST_MAXIO_RDACNT =                                sh.SST_MAXIO_S4_RDACNT
        SST_MAXIO_RDACNT_OFFSET =                         sh.SST_MAXIO_S4_RDACNT_OFFSET
        SST_MAXIO_RDACNT_RESET =                          sh.SST_MAXIO_S4_RDACNT_RESET
        SST_MAXIO_INFCNT =                                sh.SST_MAXIO_S4_INFCNT
        SST_MAXIO_INFCNT_OFFSET =                         sh.SST_MAXIO_S4_INFCNT_OFFSET
        SST_MAXIO_INFCNT_RESET =                          sh.SST_MAXIO_S4_INFCNT_RESET
        # Definitions for CPI_Dbg_Segment::SST_MAX
        SST_MAXQ =                                        sh.SST_MAXQ_S4
        SST_MAXQ_HTIM =                                   sh.SST_MAXQ_S4_HTIM
        SST_MAXQ_HTIM_OFFSET =                            sh.SST_MAXQ_S4_HTIM_OFFSET
        SST_MAXQ_HTIM_RESET =                             sh.SST_MAXQ_S4_HTIM_RESET
        SST_MAXQ_WCNT =                                   sh.SST_MAXQ_S4_WCNT
        SST_MAXQ_WCNT_OFFSET =                            sh.SST_MAXQ_S4_WCNT_OFFSET
        SST_MAXQ_WCNT_RESET =                             sh.SST_MAXQ_S4_WCNT_RESET
        # Definitions for CPI_Dbg_Segment::SST_QCP
        SST_QCPU =                                        sh.SST_QCPU_S4
        SST_QCPU_OVF =                                    sh.SST_QCPU_S4_OVF
        SST_QCPU_OVF_OFFSET =                             sh.SST_QCPU_S4_OVF_OFFSET
        SST_QCPU_OVF_RESET =                              sh.SST_QCPU_S4_OVF_RESET
        SST_QCPU_CTR =                                    sh.SST_QCPU_S4_CTR
        SST_QCPU_CTR_OFFSET =                             sh.SST_QCPU_S4_CTR_OFFSET
        SST_QCPU_CTR_RESET =                              sh.SST_QCPU_S4_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_QDS
        SST_QDSQ =                                        sh.SST_QDSQ_S4
        SST_QDSQ_OVF =                                    sh.SST_QDSQ_S4_OVF
        SST_QDSQ_OVF_OFFSET =                             sh.SST_QDSQ_S4_OVF_OFFSET
        SST_QDSQ_OVF_RESET =                              sh.SST_QDSQ_S4_OVF_RESET
        SST_QDSQ_CTR =                                    sh.SST_QDSQ_S4_CTR
        SST_QDSQ_CTR_OFFSET =                             sh.SST_QDSQ_S4_CTR_OFFSET
        SST_QDSQ_CTR_RESET =                              sh.SST_QDSQ_S4_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_QST
        SST_QSTP =                                        sh.SST_QSTP_S4
        SST_QSTP_OVF =                                    sh.SST_QSTP_S4_OVF
        SST_QSTP_OVF_OFFSET =                             sh.SST_QSTP_S4_OVF_OFFSET
        SST_QSTP_OVF_RESET =                              sh.SST_QSTP_S4_OVF_RESET
        SST_QSTP_CTR =                                    sh.SST_QSTP_S4_CTR
        SST_QSTP_CTR_OFFSET =                             sh.SST_QSTP_S4_CTR_OFFSET
        SST_QSTP_CTR_RESET =                              sh.SST_QSTP_S4_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_QDM
        SST_QDMA =                                        sh.SST_QDMA_S4
        SST_QDMA_OVF =                                    sh.SST_QDMA_S4_OVF
        SST_QDMA_OVF_OFFSET =                             sh.SST_QDMA_S4_OVF_OFFSET
        SST_QDMA_OVF_RESET =                              sh.SST_QDMA_S4_OVF_RESET
        SST_QDMA_CTR =                                    sh.SST_QDMA_S4_CTR
        SST_QDMA_CTR_OFFSET =                             sh.SST_QDMA_S4_CTR_OFFSET
        SST_QDMA_CTR_RESET =                              sh.SST_QDMA_S4_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_DCP
        SST_DCPU =                                        sh.SST_DCPU_S4
        SST_DCPU_OVF =                                    sh.SST_DCPU_S4_OVF
        SST_DCPU_OVF_OFFSET =                             sh.SST_DCPU_S4_OVF_OFFSET
        SST_DCPU_OVF_RESET =                              sh.SST_DCPU_S4_OVF_RESET
        SST_DCPU_CTR =                                    sh.SST_DCPU_S4_CTR
        SST_DCPU_CTR_OFFSET =                             sh.SST_DCPU_S4_CTR_OFFSET
        SST_DCPU_CTR_RESET =                              sh.SST_DCPU_S4_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_DDS
        SST_DDSQ =                                        sh.SST_DDSQ_S4
        SST_DDSQ_OVF =                                    sh.SST_DDSQ_S4_OVF
        SST_DDSQ_OVF_OFFSET =                             sh.SST_DDSQ_S4_OVF_OFFSET
        SST_DDSQ_OVF_RESET =                              sh.SST_DDSQ_S4_OVF_RESET
        SST_DDSQ_CTR =                                    sh.SST_DDSQ_S4_CTR
        SST_DDSQ_CTR_OFFSET =                             sh.SST_DDSQ_S4_CTR_OFFSET
        SST_DDSQ_CTR_RESET =                              sh.SST_DDSQ_S4_CTR_RESET
        # Definitions for CPI_Dbg_Segment::SST_DDM
        SST_DDMA =                                        sh.SST_DDMA_S4
        SST_DDMA_OVF =                                    sh.SST_DDMA_S4_OVF
        SST_DDMA_OVF_OFFSET =                             sh.SST_DDMA_S4_OVF_OFFSET
        SST_DDMA_OVF_RESET =                              sh.SST_DDMA_S4_OVF_RESET
        SST_DDMA_QCTR =                                   sh.SST_DDMA_S4_QCTR
        SST_DDMA_QCTR_OFFSET =                            sh.SST_DDMA_S4_QCTR_OFFSET
        SST_DDMA_QCTR_RESET =                             sh.SST_DDMA_S4_QCTR_RESET
