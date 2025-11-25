import sys
sys.path.append('/vobs/idrivers/XDB/Phoenix/derived/python')

import PHX_DADAPTER

class SegLogReg1:        
        # Definitions for CPI_Dbg_Segment::SLG_MEM
        sh = PHX_DADAPTER.SEG0.CPID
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
        SST_MAXIO_INFCNT =                                sh.SST_MAXIO_S1_INFCNT
        SST_MAXIO_INFCNT_OFFSET =                         sh.SST_MAXIO_S1_INFCNT_OFFSET
        SST_MAXIO_INFCNT_RESET =                          sh.SST_MAXIO_S1_INFCNT_RESET
        # Definitions for CPI_Dbg_Segment::SST_MAX
        SST_MAXQ =                                        sh.SST_MAXQ_S1
        SST_MAXQ_XCNT =                                   sh.SST_MAXQ_S1_XCNT
        SST_MAXQ_XCNT_OFFSET =                            sh.SST_MAXQ_S1_XCNT_OFFSET
        SST_MAXQ_XCNT_RESET =                             sh.SST_MAXQ_S1_XCNT_RESET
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

class ExtSegLogReg1:        
        # Definitions for CPI_Dbg_Segment::SLGE_MEM
        sh = PHX_DADAPTER.SEG0.CPID
        SLG_MEM =                                         sh.SLGE_MEM_S1
        SLG_MEM_DATA =                                    sh.SLGE_MEM_S1_DATA
        SLG_MEM_DATA_OFFSET =                             sh.SLGE_MEM_S1_DATA_OFFSET
        SLG_MEM_DATA_RESET =                              sh.SLGE_MEM_S1_DATA_RESET
        # Definitions for CPI_Dbg_Segment::SLGE_MEM
        SLG_MEM_P =                                       sh.SLGE_MEM_P_S1
        SLG_MEM_P_WADR_WE =                               sh.SLGE_MEM_P_S1_WADR_WE
        SLG_MEM_P_WADR_WE_OFFSET =                        sh.SLGE_MEM_P_S1_WADR_WE_OFFSET
        SLG_MEM_P_WADR_WE_RESET =                         sh.SLGE_MEM_P_S1_WADR_WE_RESET
        SLG_MEM_P_WADR =                                  sh.SLGE_MEM_P_S1_WADR
        SLG_MEM_P_WADR_OFFSET =                           sh.SLGE_MEM_P_S1_WADR_OFFSET
        SLG_MEM_P_WADR_RESET =                            sh.SLGE_MEM_P_S1_WADR_RESET
        SLG_MEM_P_RADR_WE =                               sh.SLGE_MEM_P_S1_RADR_WE
        SLG_MEM_P_RADR_WE_OFFSET =                        sh.SLGE_MEM_P_S1_RADR_WE_OFFSET
        SLG_MEM_P_RADR_WE_RESET =                         sh.SLGE_MEM_P_S1_RADR_WE_RESET
        SLG_MEM_P_RADR =                                  sh.SLGE_MEM_P_S1_RADR
        SLG_MEM_P_RADR_OFFSET =                           sh.SLGE_MEM_P_S1_RADR_OFFSET
        SLG_MEM_P_RADR_RESET =                            sh.SLGE_MEM_P_S1_RADR_RESET
        # Definitions for CPI_Dbg_Segment::SLGE_CSR
        SLG_CSR =                                         sh.SLGE_CSR_S1
        SLG_CSR_TRG =                                     sh.SLGE_CSR_S1_TRG
        SLG_CSR_TRG_OFFSET =                              sh.SLGE_CSR_S1_TRG_OFFSET
        SLG_CSR_TRG_RESET =                               sh.SLGE_CSR_S1_TRG_RESET
        SLG_CSR_TRGAD =                                   sh.SLGE_CSR_S1_TRGAD
        SLG_CSR_TRGAD_OFFSET =                            sh.SLGE_CSR_S1_TRGAD_OFFSET
        SLG_CSR_TRGAD_RESET =                             sh.SLGE_CSR_S1_TRGAD_RESET
        SLG_CSR_TRGRD =                                   sh.SLGE_CSR_S1_TRGRD
        SLG_CSR_TRGRD_OFFSET =                            sh.SLGE_CSR_S1_TRGRD_OFFSET
        SLG_CSR_TRGRD_RESET =                             sh.SLGE_CSR_S1_TRGRD_RESET
        SLG_CSR_TRGWR =                                   sh.SLGE_CSR_S1_TRGWR
        SLG_CSR_TRGWR_OFFSET =                            sh.SLGE_CSR_S1_TRGWR_OFFSET
        SLG_CSR_TRGWR_RESET =                             sh.SLGE_CSR_S1_TRGWR_RESET
        SLG_CSR_TRG_EN_WE =                               sh.SLGE_CSR_S1_TRG_EN_WE
        SLG_CSR_TRG_EN_WE_OFFSET =                        sh.SLGE_CSR_S1_TRG_EN_WE_OFFSET
        SLG_CSR_TRG_EN_WE_RESET =                         sh.SLGE_CSR_S1_TRG_EN_WE_RESET
        SLG_CSR_RDT_EN =                                  sh.SLGE_CSR_S1_RDT_EN
        SLG_CSR_RDT_EN_OFFSET =                           sh.SLGE_CSR_S1_RDT_EN_OFFSET
        SLG_CSR_RDT_EN_RESET =                            sh.SLGE_CSR_S1_RDT_EN_RESET
        SLG_CSR_WRT_EN =                                  sh.SLGE_CSR_S1_WRT_EN
        SLG_CSR_WRT_EN_OFFSET =                           sh.SLGE_CSR_S1_WRT_EN_OFFSET
        SLG_CSR_WRT_EN_RESET =                            sh.SLGE_CSR_S1_WRT_EN_RESET
        SLG_CSR_HDRFLT_WE =                               sh.SLGE_CSR_S1_HDRFLT_WE
        SLG_CSR_HDRFLT_WE_OFFSET =                        sh.SLGE_CSR_S1_HDRFLT_WE_OFFSET
        SLG_CSR_HDRFLT_WE_RESET =                         sh.SLGE_CSR_S1_HDRFLT_WE_RESET
        SLG_CSR_HDRFLT =                                  sh.SLGE_CSR_S1_HDRFLT
        SLG_CSR_HDRFLT_OFFSET =                           sh.SLGE_CSR_S1_HDRFLT_OFFSET
        SLG_CSR_HDRFLT_RESET =                            sh.SLGE_CSR_S1_HDRFLT_RESET
        SLG_CSR_CP_SZ_WE =                                sh.SLGE_CSR_S1_CP_SZ_WE
        SLG_CSR_CP_SZ_WE_OFFSET =                         sh.SLGE_CSR_S1_CP_SZ_WE_OFFSET
        SLG_CSR_CP_SZ_WE_RESET =                          sh.SLGE_CSR_S1_CP_SZ_WE_RESET
        SLG_CSR_CP_SZ =                                   sh.SLGE_CSR_S1_CP_SZ
        SLG_CSR_CP_SZ_OFFSET =                            sh.SLGE_CSR_S1_CP_SZ_OFFSET
        SLG_CSR_CP_SZ_RESET =                             sh.SLGE_CSR_S1_CP_SZ_RESET
        SLG_CSR_TRIG_WE =                                 sh.SLGE_CSR_S1_TRIG_WE
        SLG_CSR_TRIG_WE_OFFSET =                          sh.SLGE_CSR_S1_TRIG_WE_OFFSET
        SLG_CSR_TRIG_WE_RESET =                           sh.SLGE_CSR_S1_TRIG_WE_RESET
        SLG_CSR_GBL =                                     sh.SLGE_CSR_S1_GBL
        SLG_CSR_GBL_OFFSET =                              sh.SLGE_CSR_S1_GBL_OFFSET
        SLG_CSR_GBL_RESET =                               sh.SLGE_CSR_S1_GBL_RESET
        SLG_CSR_SEL =                                     sh.SLGE_CSR_S1_SEL
        SLG_CSR_SEL_OFFSET =                              sh.SLGE_CSR_S1_SEL_OFFSET
        SLG_CSR_SEL_RESET =                               sh.SLGE_CSR_S1_SEL_RESET
        SLG_CSR_EN_WE =                                   sh.SLGE_CSR_S1_EN_WE
        SLG_CSR_EN_WE_OFFSET =                            sh.SLGE_CSR_S1_EN_WE_OFFSET
        SLG_CSR_EN_WE_RESET =                             sh.SLGE_CSR_S1_EN_WE_RESET
        SLG_CSR_EN =                                      sh.SLGE_CSR_S1_EN
        SLG_CSR_EN_OFFSET =                               sh.SLGE_CSR_S1_EN_OFFSET
        SLG_CSR_EN_RESET =                                sh.SLGE_CSR_S1_EN_RESET
        # Definitions for CPI_Dbg_Segment::SLGE_HLD
        SLG_HLDOFF =                                      sh.SLGE_HLDOFF_S1
        SLG_HLDOFF_TCNT =                                 sh.SLGE_HLDOFF_S1_TCNT
        SLG_HLDOFF_TCNT_OFFSET =                          sh.SLGE_HLDOFF_S1_TCNT_OFFSET
        SLG_HLDOFF_TCNT_RESET =                           sh.SLGE_HLDOFF_S1_TCNT_RESET
        SLG_HLDOFF_TVAL =                                 sh.SLGE_HLDOFF_S1_TVAL
        SLG_HLDOFF_TVAL_OFFSET =                          sh.SLGE_HLDOFF_S1_TVAL_OFFSET
        SLG_HLDOFF_TVAL_RESET =                           sh.SLGE_HLDOFF_S1_TVAL_RESET
        # Definitions for CPI_Dbg_Segment::SLGE_TAD
        SLG_TADR =                                        sh.SLGE_TADR_S1
        SLG_TADR_RSRC =                                   sh.SLGE_TADR_S1_RSRC
        SLG_TADR_RSRC_OFFSET =                            sh.SLGE_TADR_S1_RSRC_OFFSET
        SLG_TADR_RSRC_RESET =                             sh.SLGE_TADR_S1_RSRC_RESET
        SLG_TADR_FUNC =                                   sh.SLGE_TADR_S1_FUNC
        SLG_TADR_FUNC_OFFSET =                            sh.SLGE_TADR_S1_FUNC_OFFSET
        SLG_TADR_FUNC_RESET =                             sh.SLGE_TADR_S1_FUNC_RESET
        # Definitions for CPI_Dbg_Segment::SLGE_AMS
        SLG_AMSK =                                        sh.SLGE_AMSK_S1
        SLG_AMSK_RSRC =                                   sh.SLGE_AMSK_S1_RSRC
        SLG_AMSK_RSRC_OFFSET =                            sh.SLGE_AMSK_S1_RSRC_OFFSET
        SLG_AMSK_RSRC_RESET =                             sh.SLGE_AMSK_S1_RSRC_RESET
        SLG_AMSK_FUNC =                                   sh.SLGE_AMSK_S1_FUNC
        SLG_AMSK_FUNC_OFFSET =                            sh.SLGE_AMSK_S1_FUNC_OFFSET
        SLG_AMSK_FUNC_RESET =                             sh.SLGE_AMSK_S1_FUNC_RESET
        # Definitions for CPI_Dbg_Segment::SLGE_DTR
        SLG_DTRG =                                        sh.SLGE_DTRG_S1
        SLG_DTRG_DATA =                                   sh.SLGE_DTRG_S1_DATA
        SLG_DTRG_DATA_OFFSET =                            sh.SLGE_DTRG_S1_DATA_OFFSET
        SLG_DTRG_DATA_RESET =                             sh.SLGE_DTRG_S1_DATA_RESET
        # Definitions for CPI_Dbg_Segment::SLGE_DMS
        SLG_DMSK =                                        sh.SLGE_DMSK_S1
        SLG_DMSK_MASK =                                   sh.SLGE_DMSK_S1_MASK
        SLG_DMSK_MASK_OFFSET =                            sh.SLGE_DMSK_S1_MASK_OFFSET
        SLG_DMSK_MASK_RESET =                             sh.SLGE_DMSK_S1_MASK_RESET
        # Definitions for CPI_Dbg_Segment::SST_MAX
        SST_MAXIO =                                       sh.SST_MAXIO_S1
        SST_MAXIO_RST =                                   sh.SST_MAXIO_S1_RST
        SST_MAXIO_RST_OFFSET =                            sh.SST_MAXIO_S1_RST_OFFSET
        SST_MAXIO_RST_RESET =                             sh.SST_MAXIO_S1_RST_RESET
        SST_MAXIO_INFCNT =                                sh.SST_MAXIO_S1_INFCNT
        SST_MAXIO_INFCNT_OFFSET =                         sh.SST_MAXIO_S1_INFCNT_OFFSET
        SST_MAXIO_INFCNT_RESET =                          sh.SST_MAXIO_S1_INFCNT_RESET
        # Definitions for CPI_Dbg_Segment::SST_MAX
        SST_MAXQ =                                        sh.SST_MAXQ_S1
        SST_MAXQ_XCNT =                                   sh.SST_MAXQ_S1_XCNT
        SST_MAXQ_XCNT_OFFSET =                            sh.SST_MAXQ_S1_XCNT_OFFSET
        SST_MAXQ_XCNT_RESET =                             sh.SST_MAXQ_S1_XCNT_RESET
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
