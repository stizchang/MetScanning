
#include <iostream>

#include <vector>

#include <bits/stdc++.h>

#include <fstream>

#include <string>

#include "TLorentzVector.h"

#include "TFile.h"

#include "TTree.h"

#include "TH1.h"

#include "TH2.h"

#include "TObject.h"

#include <iostream>

#include <cmath>

// Run the below command to prepare a executable
// g++ -g  -Wno-deprecated OfflineRunner_PuppiMet_NFR.C -o ana_PuppiMet_NFR_<Dataset>.exe  -I$ROOTSYS/include -L$ROOTSYS/lib `root-config --cflags` `root-config --libs`

bool isCheckTight(double & eta, double & nhf, double & chf, double & nef, double & cef, double & muf, int & nnh, int & nch) {

    float Eta = eta;
    float NHF = nhf; // pfjet->neutralHadronEnergyFraction();
    float NEMF = nef; //pfjet->neutralEmEnergyFraction();
    float CHF = chf; // pfjet->chargedHadronEnergyFraction();
    float MUF = muf; //pfjet->muonEnergyFraction();
    float CEMF = cef; //pfjet->chargedEmEnergyFraction();
    int NumConst = nnh + nch; //pfjet->chargedMultiplicity()+pfjet->neutralMultiplicity();
    int NumNeutralParticles = nnh; // pfjet->neutralMultiplicity();
    int CHM = nch; //pfjet->chargedMultiplicity(); 

    bool isJetIDLoose = false;

    if (fabs(Eta) <= 2.6) {
        isJetIDLoose = (NHF < 0.90 && NEMF < 0.90 && NumConst > 1 && MUF < 0.80 && CHF > 0 && CHM > 0 && CEMF < 0.80);
    } else if (fabs(Eta) > 2.6 && fabs(Eta) <= 2.7) {
        isJetIDLoose = (NHF < 0.90 && NEMF < 0.99 && MUF < 0.80 && CHM > 0 && CEMF < 0.80);
    } else if (fabs(eta) > 2.7 && fabs(eta) <= 3.0) {
        isJetIDLoose = (NEMF > 0.01 && NEMF < 0.99 && NumNeutralParticles > 1);
    } else if (fabs(eta) > 3.0 && fabs(eta) <= 5.0) {
        isJetIDLoose = (NHF > 0.2 && NEMF < 0.90 && NumNeutralParticles > 10);
    }
    return isJetIDLoose;
}

double PhiInRange(const double & phi) {
    double phiout = phi;

    if (phiout > 2 * M_PI || phiout < -2 * M_PI) {
        phiout = fmod(phiout, 2 * M_PI);
    }
    if (phiout <= -M_PI) phiout += 2 * M_PI;
    else if (phiout > M_PI) phiout -= 2 * M_PI;

    return phiout;
}

using namespace std;
int main(int argc, char * argv[]) {

  //  TString dataset = "JetHT";
  // TString dataset = "SingleMuon";
  // TString dataset = "DoubleMuon";
   TString dataset = "EGamma";
    // TString dataset = "MET";

    cout << "Program started" << endl;
    char fOut[50], fout1[50], fout2[50];
    string inputFile = argv[3];




 // RUN3-2023-newdata
   
   
     if (inputFile == "FILELIST_2023/EGamma0_eraB_2023_ECal_modified.log") {
        sprintf(fOut, "HIST_2023/EGamma0_2023Run3_B_%s_%s_NFR_ECal_modified_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2023/EGamma1_eraB_2023_ECal_modified.log") {
        sprintf(fOut, "HIST_2023/EGamma1_2023Run3_B_%s_%s_NFR_ECal_modified_PuppiMet.root", argv[1], argv[2]);
    }
      else if (inputFile == "FILELIST_2023/EGamma0_eraC_2023_ECal_modified.log") {
        sprintf(fOut, "HIST_2023/EGamma0_2023Run3_C_%s_%s_NFR_ECal_modified_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2023/EGamma1_eraC_2023_ECal_modified.log") {
        sprintf(fOut, "HIST_2023/EGamma1_2023Run3_C_%s_%s_NFR_ECal_modified_PuppiMet.root", argv[1], argv[2]);
       }
       else if (inputFile == "FILELIST_2023/EGamma0_eraD_2023_ECal_modified.log") {
        sprintf(fOut, "HIST_2023/EGamma0_2023Run3_D_%s_%s_NFR_ECal_modified_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2023/EGamma1_eraD_2023_ECal_modified.log") {
        sprintf(fOut, "HIST_2023/EGamma1_2023Run3_D_%s_%s_NFR_ECal_modified_PuppiMet.root", argv[1], argv[2]);
    } 
    

    
     //EGamma
	      if(inputFile=="FILELIST_2023/EGamma0_eraB_2023.log"){
                sprintf(fOut,"HIST_2023/EGamma0_EraB_2023_%s_%s_NFR.root",argv[1],argv[2]);
        }
	
        else if(inputFile=="FILELIST_2023/EGamma1_eraB_2023.log"){
                sprintf(fOut,"HIST_2023/EGamma1_EraB_2023_%s_%s_NFR.root",argv[1],argv[2]);
        }
       	//JetMet
        else if(inputFile=="FILELIST_2023/JetMet0_eraB_2023.log"){
                sprintf(fOut,"HIST_2023/JetMET0_EraB_2023_%s_%s_NFR.root",argv[1],argv[2]);
        }
	      
        else if(inputFile=="FILELIST_2023/JetMet1_eraB_2023.log"){
                sprintf(fOut,"HIST_2023/JetMET1_EraB_2023_%s_%s_NFR.root",argv[1],argv[2]);
        }
        //SingleMuon
       	 else if(inputFile=="FILELIST_2023/SingleMuon0_eraB_2023.log"){
                sprintf(fOut,"HIST_2023/SingleMuon0_EraB_2023_%s_%s_NFR.root",argv[1],argv[2]);
       	 }
	      
       	 else if(inputFile=="FILELIST_2023/SingleMuon1_eraB_2023.log"){
                sprintf(fOut,"HIST_2023/SingleMuon1_EraB_2023_%s_%s_NFR.root",argv[1],argv[2]);
	 }
	 //DoubleMuon
	 else if(inputFile=="FILELIST_2023/DoubleMuon0_eraB_2023.log"){
                sprintf(fOut,"HIST_2023/DoubleMuon0_EraB_2023_%s_%s_NFR.root",argv[1],argv[2]);
       	 }
	      
       	 else if(inputFile=="FILELIST_2023/DoubleMuon1_eraB_2023.log"){
                sprintf(fOut,"HIST_2023/DoubleMuon1_EraB_2023_%s_%s_NFR.root",argv[1],argv[2]);
        }

	        //+++++++++++++++
    // ReReco
    //++++++++++++++
   
      else if (inputFile == "FILELIST_2022/SingleMuon_eraC_2022_rereco.log") {
        sprintf(fOut, "HIST_2022/SingleMuon_eraC_2022_rereco_%s_%s_NFR_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/SingleMuon_eraD_2022_rereco.log") {
        sprintf(fOut, "HIST_2022/SingleMuon_eraD_2022_rereco_%s_%s_NFR_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/SingleMuon_eraE_2022_rereco.log") {
        sprintf(fOut, "HIST_2022/SingleMuon_eraE_2022_rereco_%s_%s_NFR_PuppiMet.root", argv[1], argv[2]);
    }else if (inputFile == "FILELIST_2022/DoubleMuon_eraC_2022_rereco.log") {
         sprintf(fOut, "HIST_2022/DoubleMuon_eraC_2022_rereco_%s_%s_NFR_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/DoubleMuon_eraD_2022_rereco.log") {
        sprintf(fOut, "HIST_2022/DoubleMuon_eraD_2022_rereco_%s_%s_NFR_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/DoubleMuon_eraE_2022_rereco.log") {
        sprintf(fOut, "HIST_2022/DoubleMuon_eraE_2022_rereco_%s_%s_NFR_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/EGamma_eraC_2022_rereco.log") {
        sprintf(fOut, "HIST_2022/EGamma_eraC_2022_rereco_%s_%s_NFR_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/EGamma_eraD_2022_rereco.log") {
        sprintf(fOut, "HIST_2022/EGamma_eraD_2022_rereco_%s_%s_NFR_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/EGamma_eraE_2022_rereco.log") {
        sprintf(fOut, "HIST_2022/EGamma_eraE_2022_rereco_%s_%s_NFR_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/JetMET_eraC_2022_rereco.log") {
        sprintf(fOut, "HIST_2022/JetMET_eraC_2022_rereco_%s_%s_NFR_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/JetMET_eraD_2022_rereco.log") {
        sprintf(fOut, "HIST_2022/JetMET_eraD_2022_rereco_%s_%s_NFR_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/JetMET_eraE_2022_rereco.log") {
        sprintf(fOut, "HIST_2022/JetMET_eraE_2022_rereco_%s_%s_NFR_PuppiMet.root", argv[1], argv[2]);
    }else if (inputFile == "FILELIST_2022/JetHT_eraC_2022_rereco.log") {
        sprintf(fOut, "HIST_2022/JetHT_eraC_2022_rereco_%s_%s_NFR_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/JetHT_eraD_2022_rereco.log") {
        sprintf(fOut, "HIST_2022/JetHT_eraD_2022_rereco_%s_%s_NFR_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/JetHT_eraE_2022_rereco.log") {
        sprintf(fOut, "HIST_2022/JetHT_eraE_2022_rereco_%s_%s_NFR_PuppiMet.root", argv[1], argv[2]);
	}
       
    // Create output histograms
    TFile * fout = new TFile(fOut, "RECREATE");
    TH2F * h_met_corr = new TH2F("h_met_corr", "h_met_corr", 1000, 0.0, 1000.0, 1000, 0.0, 1000.0);
    TH2F * h_met_corr_nv = new TH2F("h_met_corr_nv", "h_met_corr_nv", 100, 0, 100, 1000, 0.0, 1000.0);

    TH1F * h_nvtx = new TH1F("h_nvtx", "h_nvtx", 100, 0, 100);
    TH1F * h_Inv_mumu = new TH1F("h_Inv_mumu", "h_Inv_mumu", 200, 81.0, 101.0);
    TH1F * h_Inv_ee = new TH1F("h_Inv_ee", "h_Inv_ee", 200, 81.0, 101.0);
    TH1F * h_Inv_Trmass = new TH1F("h_Inv_Trmass", "h_Inv_Trmass", 120.0, 0.0, 120.0);

    TH1F * h_NFR_PuppiMet = new TH1F("h_NFR_PuppiMet", "h_NFR_PuppiMet", 100, 0, 1000);
    TH1F * h_NFR_PuppiMet_Recommended = new TH1F("h_NFR_PuppiMet_Recommended", "h_NFR_PuppiMet_Recommended", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_nv_0_10 = new TH1F("h_NFR_PuppiMet_Recommended_nv_0_10", "h_NFR_PuppiMet_Recommended_nv_0_10", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_nv_10_30 = new TH1F("h_NFR_PuppiMet_Recommended_nv_10_30", "h_NFR_PuppiMet_Recommended_nv_10_30", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_nv_30_inf = new TH1F("h_NFR_PuppiMet_Recommended_nv_30_inf", "h_NFR_PuppiMet_Recommended_nv_30_inf", 100, 0., 1000);

    TH1F * h_NFR_leadjet = new TH1F("h_NFR_leadjet", "h_NFR_leadjet", 100, 0, 1000);
    TH1F * h_NFR_leadjet_Recommended = new TH1F("h_NFR_leadjet_Recommended", "h_NFR_leadjet_Recommended", 100, 0., 1000);
    TH1F * h_NFR_leadmuon = new TH1F("h_NFR_leadmuon", "h_NFR_leadmuon", 100, 0, 1000);
    TH1F * h_NFR_leadmuon_Recommended = new TH1F("h_NFR_leadmuon_Recommended", "h_NFR_leadmuon_Recommended", 100, 0., 1000);
    TH1F * h_NFR_nvtx = new TH1F("h_NFR_nvtx", "h_NFR_nvtx", 100, 0, 100);
    TH1F * h_NFR_nvtx_Recommended = new TH1F("h_NFR_nvtx_Recommended", "h_NFR_nvtx_Recommended", 100, 0., 100);

    TH1F * h_NFR_PuppiMet_Recommended_Flag_goodVertices = new TH1F("h_NFR_PuppiMet_Recommended_Flag_goodVertices", "h_NFR_PuppiMet_Recommended_Flag_goodVertices", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_goodVertices_nv_0_10 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_goodVertices_nv_0_10", "h_NFR_PuppiMet_Recommended_Flag_goodVertices_nv_0_10", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_goodVertices_nv_10_30 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_goodVertices_nv_10_30", "h_NFR_PuppiMet_Recommended_Flag_goodVertices_nv_10_30", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_goodVertices_nv_30_inf = new TH1F("h_NFR_PuppiMet_Recommended_Flag_goodVertices_nv_30_inf", "h_NFR_PuppiMet_Recommended_Flag_goodVertices_nv_30_inf", 100, 0., 1000);

    TH1F * h_NFR_PuppiMet_Recommended_Flag_globalTightHalo2016Filter = new TH1F("h_NFR_PuppiMet_Recommended_Flag_globalTightHalo2016Filter", "h_NFR_PuppiMet_Recommended_Flag_globalTightHalo2016Filter", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_globalTightHalo2016Filter_nv_0_10 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_globalTightHalo2016Filter_nv_0_10", "h_NFR_PuppiMet_Recommended_Flag_globalTightHalo2016Filter_nv_0_10", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_globalTightHalo2016Filter_nv_10_30 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_globalTightHalo2016Filter_nv_10_30", "h_NFR_PuppiMet_Recommended_Flag_globalTightHalo2016Filter_nv_10_30", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_globalTightHalo2016Filter_nv_30_inf = new TH1F("h_NFR_PuppiMet_Recommended_Flag_globalTightHalo2016Filter_nv_30_inf", "h_NFR_PuppiMet_Recommended_Flag_globalTightHalo2016Filter_nv_30_inf", 100, 0., 1000);

    TH1F * h_NFR_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter = new TH1F("h_NFR_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter", "h_NFR_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter_nv_0_10 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter_nv_0_10", "h_NFR_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter_nv_0_10", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter_nv_10_30 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter_nv_10_30", "h_NFR_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter_nv_10_30", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter_nv_30_inf = new TH1F("h_NFR_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter_nv_30_inf", "h_NFR_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter_nv_30_inf", 100, 0., 1000);

    TH1F * h_NFR_PuppiMet_Recommended_Flag_BadPFMuonFilter = new TH1F("h_NFR_PuppiMet_Recommended_Flag_BadPFMuonFilter", "h_NFR_PuppiMet_Recommended_Flag_BadPFMuonFilter", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_BadPFMuonFilter_nv_0_10 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_BadPFMuonFilter_nv_0_10", "h_NFR_PuppiMet_Recommended_Flag_BadPFMuonFilter_nv_0_10", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_BadPFMuonFilter_nv_10_30 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_BadPFMuonFilter_nv_10_30", "h_NFR_PuppiMet_Recommended_Flag_BadPFMuonFilter_nv_10_30", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_BadPFMuonFilter_nv_30_inf = new TH1F("h_NFR_PuppiMet_Recommended_Flag_BadPFMuonFilter_nv_30_inf", "h_NFR_PuppiMet_Recommended_Flag_BadPFMuonFilter_nv_30_inf", 100, 0., 1000);

    TH1F * h_NFR_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update = new TH1F("h_NFR_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update", "h_NFR_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update_nv_0_10 = new TH1F("h_NFR_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update_nv_0_10", "h_NFR_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update_nv_0_10", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update_nv_10_30 = new TH1F("h_NFR_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update_nv_10_30", "h_NFR_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update_nv_10_30", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update_nv_30_inf = new TH1F("h_NFR_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update_nv_30_inf", "h_NFR_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update_nv_30_inf", 100, 0., 1000);

    TH1F * h_NFR_PuppiMet_Recommended_Flag_BadChargedCandidateFilter = new TH1F("h_NFR_PuppiMet_Recommended_Flag_BadChargedCandidateFilter", "h_NFR_PuppiMet_Recommended_Flag_BadChargedCandidateFilter", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_BadChargedCandidateFilter_nv_0_10 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_BadChargedCandidateFilter_nv_0_10", "h_NFR_PuppiMet_Recommended_Flag_BadChargedCandidateFilter_nv_0_10", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_BadChargedCandidateFilter_nv_10_30 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_BadChargedCandidateFilter_nv_10_30", "h_NFR_PuppiMet_Recommended_Flag_BadChargedCandidateFilter_nv_10_30", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_BadChargedCandidateFilter_nv_30_inf = new TH1F("h_NFR_PuppiMet_Recommended_Flag_BadChargedCandidateFilter_nv_30_inf", "h_NFR_PuppiMet_Recommended_Flag_BadChargedCandidateFilter_nv_30_inf", 100, 0., 1000);

    TH1F * h_NFR_PuppiMet_Recommended_Flag_ecalBadCalibFilter = new TH1F("h_NFR_PuppiMet_Recommended_Flag_ecalBadCalibFilter", "h_NFR_PuppiMet_Recommended_Flag_ecalBadCalibFilter", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_ecalBadCalibFilter_nv_0_10 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_ecalBadCalibFilter_nv_0_10", "h_NFR_PuppiMet_Recommended_Flag_ecalBadCalibFilter_nv_0_10", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_ecalBadCalibFilter_nv_10_30 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_ecalBadCalibFilter_nv_10_30", "h_NFR_PuppiMet_Recommended_Flag_ecalBadCalibFilter_nv_10_30", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_ecalBadCalibFilter_nv_30_inf = new TH1F("h_NFR_PuppiMet_Recommended_Flag_ecalBadCalibFilter_nv_30_inf", "h_NFR_PuppiMet_Recommended_Flag_ecalBadCalibFilter_nv_30_inf", 100, 0., 1000);

     TH1F * h_NFR_PuppiMet_Recommended_PassecalBadCalibFilter_Update = new TH1F("h_NFR_PuppiMet_Recommended_PassecalBadCalibFilter_Update", "h_NFR_PuppiMet_Recommended_PassecalBadCalibFilter_Update", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_PassecalBadCalibFilter_Update_nv_0_10 = new TH1F("h_NFR_PuppiMet_Recommended_PassecalBadCalibFilter_Update_nv_0_10", "h_NFR_PuppiMet_Recommended_PassecalBadCalibFilter_Update_nv_0_10", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_PassecalBadCalibFilter_Update_nv_10_30 = new TH1F("h_NFR_PuppiMet_Recommended_PassecalBadCalibFilter_Update_nv_10_30", "h_NFR_PuppiMet_Recommended_PassecalBadCalibFilter_Update_nv_10_30", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_PassecalBadCalibFilter_Update_nv_30_inf = new TH1F("h_NFR_PuppiMet_Recommended_PassecalBadCalibFilter_Update_nv_30_inf", "h_NFR_PuppiMet_Recommended_PassecalBadCalibFilter_Update_nv_30_inf", 100, 0., 1000);


    TH1F * h_NFR_PuppiMet_Recommended_Flag_HBHENoiseFilter = new TH1F("h_NFR_PuppiMet_Recommended_Flag_HBHENoiseFilter", "h_NFR_PuppiMet_Recommended_Flag_HBHENoiseFilter", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_HBHENoiseFilter_nv_0_10 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_HBHENoiseFilter_nv_0_10", "h_NFR_PuppiMet_Recommended_Flag_HBHENoiseFilter_nv_0_10", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_HBHENoiseFilter_nv_10_30 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_HBHENoiseFilter_nv_10_30", "h_NFR_PuppiMet_Recommended_Flag_HBHENoiseFilter_nv_10_30", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_HBHENoiseFilter_nv_30_inf = new TH1F("h_NFR_PuppiMet_Recommended_Flag_HBHENoiseFilter_nv_30_inf", "h_NFR_PuppiMet_Recommended_Flag_HBHENoiseFilter_nv_30_inf", 100, 0., 1000);

    TH1F * h_NFR_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter = new TH1F("h_NFR_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter", "h_NFR_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter_nv_0_10 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter_nv_0_10", "h_NFR_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter_nv_0_10", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter_nv_10_30 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter_nv_10_30", "h_NFR_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter_nv_10_30", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter_nv_30_inf = new TH1F("h_NFR_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter_nv_30_inf", "h_NFR_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter_nv_30_inf", 100, 0., 1000);

    TH1F * h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter = new TH1F("h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", "h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_nv_0_10 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_nv_0_10", "h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_nv_0_10", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_nv_10_30 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_nv_10_30", "h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_nv_10_30", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_nv_30_inf = new TH1F("h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_nv_30_inf", "h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_nv_30_inf", 100, 0., 1000);

    TH1F * h_NFR_PuppiMet_Recommended_Flag_eeBadScFilter = new TH1F("h_NFR_PuppiMet_Recommended_Flag_eeBadScFilter", "h_NFR_PuppiMet_Recommended_Flag_eeBadScFilter", 100, 0., 1000);    
    TH1F * h_NFR_PuppiMet_Recommended_Flag_eeBadScFilter_nv_0_10 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_eeBadScFilter_nv_0_10", "h_NFR_PuppiMet_Recommended_Flag_eeBadScFilter_nv_0_10", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_eeBadScFilter_nv_10_30 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_eeBadScFilter_nv_10_30", "h_NFR_PuppiMet_Recommended_Flag_eeBadScFilter_nv_10_30", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_eeBadScFilter_nv_30_inf = new TH1F("h_NFR_PuppiMet_Recommended_Flag_eeBadScFilter_nv_30_inf", "h_NFR_PuppiMet_Recommended_Flag_eeBadScFilter_nv_30_inf", 100, 0., 1000);
   
    
    TH1F * h_NFR_PuppiMet_Recommended_Flag_hfNoisyHitsFilter = new TH1F("h_NFR_PuppiMet_Recommended_Flag_hfNoisyHitsFilter", "h_NFR_PuppiMet_Recommended_Flag_hfNoisyHitsFilter", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_hfNoisyHitsFilter_nv_0_10 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_hfNoisyHitsFilter_nv_0_10", "h_NFR_PuppiMet_Recommended_Flag_hfNoisyHitsFilter_nv_0_10", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_hfNoisyHitsFilter_nv_10_30 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_hfNoisyHitsFilter_nv_10_30", "h_NFR_PuppiMet_Recommended_Flag_hfNoisyHitsFilter_nv_10_30", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_hfNoisyHitsFilter_nv_30_inf = new TH1F("h_NFR_PuppiMet_Recommended_Flag_hfNoisyHitsFilter_nv_30_inf", "h_NFR_PuppiMet_Recommended_Flag_hfNoisyHitsFilter_nv_30_inf", 100, 0., 1000);

    TH1F * h_NFR_PuppiMet_Recommended_Flag_ecalLaserCorrFilter = new TH1F("h_NFR_PuppiMet_Recommended_Flag_ecalLaserCorrFilter", "h_NFR_PuppiMet_Recommended_Flag_ecalLaserCorrFilter", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_ecalLaserCorrFilter_nv_0_10 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_ecalLaserCorrFilter_nv_0_10", "h_NFR_PuppiMet_Recommended_Flag_ecalLaserCorrFilter_nv_0_10", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_ecalLaserCorrFilter_nv_10_30 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_ecalLaserCorrFilter_nv_10_30", "h_NFR_PuppiMet_Recommended_Flag_ecalLaserCorrFilter_nv_10_30", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_ecalLaserCorrFilter_nv_30_inf = new TH1F("h_NFR_PuppiMet_Recommended_Flag_ecalLaserCorrFilter_nv_30_inf", "h_NFR_PuppiMet_Recommended_Flag_ecalLaserCorrFilter_nv_30_inf", 100, 0., 1000);

    TH1F * h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter = new TH1F("h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", "h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_nv_0_10 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_nv_0_10", "h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_nv_0_10", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_nv_10_30 = new TH1F("h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_nv_10_30", "h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_nv_10_30", 100, 0., 1000);
    TH1F * h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_nv_30_inf = new TH1F("h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_nv_30_inf", "h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_nv_30_inf", 100, 0., 1000);

    TH1F * h_NFR_leadjet_Recommended_Flag_goodVertices = new TH1F("h_NFR_leadjet_Recommended_Flag_goodVertices", "h_NFR_leadjet_Recommended_Flag_goodVertices", 100, 0., 1000);
    TH1F * h_NFR_leadjet_Recommended_Flag_globalTightHalo2016Filter = new TH1F("h_NFR_leadjet_Recommended_Flag_globalTightHalo2016Filter", "h_NFR_leadjet_Recommended_Flag_globalTightHalo2016Filter", 100, 0., 1000);
    TH1F * h_NFR_leadjet_Recommended_Flag_globalSuperTightHalo2016Filter = new TH1F("h_NFR_leadjet_Recommended_Flag_globalSuperTightHalo2016Filter", "h_NFR_leadjet_Recommended_Flag_globalSuperTightHalo2016Filter", 100, 0., 1000);
    TH1F * h_NFR_leadjet_Recommended_Flag_HBHENoiseFilter = new TH1F("h_NFR_leadjet_Recommended_Flag_HBHENoiseFilter", "h_NFR_leadjet_Recommended_Flag_HBHENoiseFilter", 100, 0., 1000);
    TH1F * h_NFR_leadjet_Recommended_Flag_HBHENoiseIsoFilter = new TH1F("h_NFR_leadjet_Recommended_Flag_HBHENoiseIsoFilter", "h_NFR_leadjet_Recommended_Flag_HBHENoiseIsoFilter", 100, 0., 1000);
    TH1F * h_NFR_leadjet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter = new TH1F("h_NFR_leadjet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", "h_NFR_leadjet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", 100, 0., 1000);
    TH1F * h_NFR_leadjet_Recommended_Flag_BadPFMuonFilter = new TH1F("h_NFR_leadjet_Recommended_Flag_BadPFMuonFilter", "h_NFR_leadjet_Recommended_Flag_BadPFMuonFilter", 100, 0., 1000);
    TH1F * h_NFR_leadjet_Recommended_Flag_BadChargedCandidateFilter = new TH1F("h_NFR_leadjet_Recommended_Flag_BadChargedCandidateFilter", "h_NFR_leadjet_Recommended_Flag_BadChargedCandidateFilter", 100, 0., 1000);
    
    TH1F * h_NFR_leadjet_Recommended_Flag_eeBadScFilter = new TH1F("h_NFR_leadjet_Recommended_Flag_eeBadScFilter", "h_NFR_leadjet_Recommended_Flag_eeBadScFilter", 100, 0., 1000);
    TH1F * h_NFR_leadjet_Recommended_Flag_ecalBadCalibFilter = new TH1F("h_NFR_leadjet_Recommended_Flag_ecalBadCalibFilter", "h_NFR_leadjet_Recommended_Flag_ecalBadCalibFilter", 100, 0., 1000);
       
    
    TH1F * h_NFR_leadjet_Recommended_PassecalBadCalibFilter_Update = new TH1F("h_NFR_leadjet_Recommended_PassecalBadCalibFilter_Update", "h_NFR_leadjet_Recommended_PassecalBadCalibFilter_Update", 100, 0., 1000);
    
    TH1F * h_NFR_leadjet_Recommended_Flag_ecalLaserCorrFilter = new TH1F("h_NFR_leadjet_Recommended_Flag_ecalLaserCorrFilter", "h_NFR_leadjet_Recommended_Flag_ecalLaserCorrFilter", 100, 0., 1000);
    TH1F * h_NFR_leadjet_Recommended_Flag_hfNoisyHitsFilter = new TH1F("h_NFR_leadjet_Recommended_Flag_hfNoisyHitsFilter", "h_NFR_leadjet_Recommended_Flag_hfNoisyHitsFilter", 100, 0., 1000);
    TH1F * h_NFR_leadjet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter = new TH1F("h_NFR_leadjet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", "h_NFR_leadjet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", 100, 0., 1000);
    TH1F * h_NFR_leadjet_Recommended_PassBadPFMuonFilterDz_Update = new TH1F("h_NFR_leadjet_Recommended_PassBadPFMuonFilterDz_Update", "h_NFR_leadjet_Recommended_PassBadPFMuonFilterDz_Update", 100, 0., 1000);

    TH1F * h_NFR_leadmuon_Recommended_Flag_goodVertices = new TH1F("h_NFR_leadmuon_Recommended_Flag_goodVertices", "h_NFR_leadmuon_Recommended_Flag_goodVertices", 100, 0., 1000);
    TH1F * h_NFR_leadmuon_Recommended_Flag_globalTightHalo2016Filter = new TH1F("h_NFR_leadmuon_Recommended_Flag_globalTightHalo2016Filter", "h_NFR_leadmuon_Recommended_Flag_globalTightHalo2016Filter", 100, 0., 1000);
    TH1F * h_NFR_leadmuon_Recommended_Flag_globalSuperTightHalo2016Filter = new TH1F("h_NFR_leadmuon_Recommended_Flag_globalSuperTightHalo2016Filter", "h_NFR_leadmuon_Recommended_Flag_globalSuperTightHalo2016Filter", 100, 0., 1000);
    TH1F * h_NFR_leadmuon_Recommended_Flag_HBHENoiseFilter = new TH1F("h_NFR_leadmuon_Recommended_Flag_HBHENoiseFilter", "h_NFR_leadmuon_Recommended_Flag_HBHENoiseFilter", 100, 0., 1000);
    TH1F * h_NFR_leadmuon_Recommended_Flag_HBHENoiseIsoFilter = new TH1F("h_NFR_leadmuon_Recommended_Flag_HBHENoiseIsoFilter", "h_NFR_leadmuon_Recommended_Flag_HBHENoiseIsoFilter", 100, 0., 1000);
    TH1F * h_NFR_leadmuon_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter = new TH1F("h_NFR_leadmuon_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", "h_NFR_leadmuon_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", 100, 0., 1000);
    TH1F * h_NFR_leadmuon_Recommended_Flag_BadPFMuonFilter = new TH1F("h_NFR_leadmuon_Recommended_Flag_BadPFMuonFilter", "h_NFR_leadmuon_Recommended_Flag_BadPFMuonFilter", 100, 0., 1000);
    TH1F * h_NFR_leadmuon_Recommended_Flag_BadChargedCandidateFilter = new TH1F("h_NFR_leadmuon_Recommended_Flag_BadChargedCandidateFilter", "h_NFR_leadmuon_Recommended_Flag_BadChargedCandidateFilter", 100, 0., 1000);
    TH1F * h_NFR_leadmuon_Recommended_Flag_eeBadScFilter = new TH1F("h_NFR_leadmuon_Recommended_Flag_eeBadScFilter", "h_NFR_leadmuon_Recommended_Flag_eeBadScFilter", 100, 0., 1000);
    TH1F * h_NFR_leadmuon_Recommended_Flag_ecalBadCalibFilter = new TH1F("h_NFR_leadmuon_Recommended_Flag_ecalBadCalibFilter", "h_NFR_leadmuon_Recommended_Flag_ecalBadCalibFilter", 100, 0., 1000);
    
      TH1F * h_NFR_leadmuon_Recommended_PassecalBadCalibFilter_Update = new TH1F("h_NFR_leadmuon_Recommended_PassecalBadCalibFilter_Update", "h_NFR_leadmuon_Recommended_PassecalBadCalibFilter_Update", 100, 0., 1000);
      
    TH1F * h_NFR_leadmuon_Recommended_Flag_ecalLaserCorrFilter = new TH1F("h_NFR_leadmuon_Recommended_Flag_ecalLaserCorrFilter", "h_NFR_leadmuon_Recommended_Flag_ecalLaserCorrFilter", 100, 0., 1000);
    TH1F * h_NFR_leadmuon_Recommended_Flag_hfNoisyHitsFilter = new TH1F("h_NFR_leadmuon_Recommended_Flag_hfNoisyHitsFilter", "h_NFR_leadmuon_Recommended_Flag_hfNoisyHitsFilter", 100, 0., 1000);
    TH1F * h_NFR_leadmuon_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter = new TH1F("h_NFR_leadmuon_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", "h_NFR_leadmuon_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", 100, 0., 1000);
    TH1F * h_NFR_leadmuon_Recommended_PassBadPFMuonFilterDz_Update = new TH1F("h_NFR_leadmuon_Recommended_PassBadPFMuonFilterDz_Update", "h_NFR_leadmuon_Recommended_PassBadPFMuonFilterDz_Update", 100, 0., 1000);

    TH1F * h_NFR_nvtx_Recommended_Flag_goodVertices = new TH1F("h_NFR_nvtx_Recommended_Flag_goodVertices", "h_NFR_nvtx_Recommended_Flag_goodVertices", 100, 0., 100);
    TH1F * h_NFR_nvtx_Recommended_Flag_globalTightHalo2016Filter = new TH1F("h_NFR_nvtx_Recommended_Flag_globalTightHalo2016Filter", "h_NFR_nvtx_Recommended_Flag_globalTightHalo2016Filter", 100, 0., 100);
    TH1F * h_NFR_nvtx_Recommended_Flag_globalSuperTightHalo2016Filter = new TH1F("h_NFR_nvtx_Recommended_Flag_globalSuperTightHalo2016Filter", "h_NFR_nvtx_Recommended_Flag_globalSuperTightHalo2016Filter", 100, 0., 100);
    TH1F * h_NFR_nvtx_Recommended_Flag_HBHENoiseFilter = new TH1F("h_NFR_nvtx_Recommended_Flag_HBHENoiseFilter", "h_NFR_nvtx_Recommended_Flag_HBHENoiseFilter", 100, 0., 100);
    TH1F * h_NFR_nvtx_Recommended_Flag_HBHENoiseIsoFilter = new TH1F("h_NFR_nvtx_Recommended_Flag_HBHENoiseIsoFilter", "h_NFR_nvtx_Recommended_Flag_HBHENoiseIsoFilter", 100, 0., 100);
    TH1F * h_NFR_nvtx_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter = new TH1F("h_NFR_nvtx_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", "h_NFR_nvtx_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", 100, 0., 100);
    TH1F * h_NFR_nvtx_Recommended_Flag_BadPFMuonFilter = new TH1F("h_NFR_nvtx_Recommended_Flag_BadPFMuonFilter", "h_NFR_nvtx_Recommended_Flag_BadPFMuonFilter", 100, 0., 100);
    TH1F * h_NFR_nvtx_Recommended_Flag_BadChargedCandidateFilter = new TH1F("h_NFR_nvtx_Recommended_Flag_BadChargedCandidateFilter", "h_NFR_nvtx_Recommended_Flag_BadChargedCandidateFilter", 100, 0., 100);
    TH1F * h_NFR_nvtx_Recommended_Flag_eeBadScFilter = new TH1F("h_NFR_nvtx_Recommended_Flag_eeBadScFilter", "h_NFR_nvtx_Recommended_Flag_eeBadScFilter", 100, 0., 100);
    TH1F * h_NFR_nvtx_Recommended_Flag_ecalBadCalibFilter = new TH1F("h_NFR_nvtx_Recommended_Flag_ecalBadCalibFilter", "h_NFR_nvtx_Recommended_Flag_ecalBadCalibFilter", 100, 0., 100);
     TH1F * h_NFR_nvtx_Recommended_PassecalBadCalibFilter_Update = new TH1F("h_NFR_nvtx_Recommended_PassecalBadCalibFilter_Update", "h_NFR_nvtx_Recommended_PassecalBadCalibFilter_Update", 100, 0., 100);
    TH1F * h_NFR_nvtx_Recommended_Flag_ecalLaserCorrFilter = new TH1F("h_NFR_nvtx_Recommended_Flag_ecalLaserCorrFilter", "h_NFR_nvtx_Recommended_Flag_ecalLaserCorrFilter", 100, 0., 100);
    TH1F * h_NFR_nvtx_Recommended_Flag_hfNoisyHitsFilter = new TH1F("h_NFR_nvtx_Recommended_Flag_hfNoisyHitsFilter", "h_NFR_nvtx_Recommended_Flag_hfNoisyHitsFilter", 100, 0., 100);
    TH1F * h_NFR_nvtx_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter = new TH1F("h_NFR_nvtx_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", "h_NFR_nvtx_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", 100, 0., 100);
    TH1F * h_NFR_nvtx_Recommended_PassBadPFMuonFilterDz_Update = new TH1F("h_NFR_nvtx_Recommended_PassBadPFMuonFilterDz_Update", "h_NFR_nvtx_Recommended_PassBadPFMuonFilterDz_Update", 100, 0., 100);

    int TotEvt = 0;
    int count = 0;
    long int processedEvt = 0;
    double weight = 1;

    string fileName;
    ifstream infile;
    infile.open(argv[3]);
    while (!infile.eof()) {

        count = count + 1;
        getline(infile, fileName);

        int L_lim = stof(argv[1]);
        int H_lim = stof(argv[2]);
        if (count <= L_lim) continue;
        if (count > H_lim) continue;

        TFile * f = TFile::Open(fileName.data());
        if (f == 0) continue;
        cout << fileName << endl;

        TTree * met_tree;
        met_tree = (TTree *) f -> Get("ntuplemakerminiaod/tree");

        ULong64_t evn, run, lumi;
        Double_t pumet, pumet_phi;

        Int_t nv;

        // Filters recommended for Run3
        // https://twiki.cern.ch/twiki/bin/viewauth/CMS/MissingETOptionalFiltersRun2
        Bool_t Flag_goodVertices;
        Bool_t Flag_globalSuperTightHalo2016Filter;
        Bool_t Flag_EcalDeadCellTriggerPrimitiveFilter;
        Bool_t Flag_BadPFMuonFilter;
        Bool_t PassBadPFMuonFilterDz_Update;
        Bool_t Flag_hfNoisyHitsFilter;
        Bool_t Flag_BadChargedCandidateFilter;
        Bool_t Flag_eeBadScFilter;
        Bool_t Flag_ecalBadCalibFilter;

        // Filters no longer needed
        Bool_t Flag_globalTightHalo2016Filter;
        Bool_t Flag_HBHENoiseFilter;
        Bool_t Flag_HBHENoiseIsoFilter;
        Bool_t Flag_ecalLaserCorrFilter;
        Bool_t Flag_EcalDeadCellBoundaryEnergyFilter;
        Bool_t PassecalBadCalibFilter_Update;
        Bool_t PassecalLaserCorrFilter_Update;
        Bool_t PassEcalDeadCellBoundaryEnergyFilter_Update;
        Bool_t PassBadChargedCandidateFilter_Update;
        Bool_t PassBadPFMuonFilter_Update;


        // Event informations
        met_tree -> SetBranchAddress("_eventNb", & evn);
        met_tree -> SetBranchAddress("_runNb", & run);
        met_tree -> SetBranchAddress("_lumiBlock", & lumi);

        // MET Variables
        met_tree -> SetBranchAddress("_puppimet", & pumet);
        met_tree -> SetBranchAddress("_puppimet_phi", & pumet_phi);

        // Number of primary vertices
        met_tree -> SetBranchAddress("_n_PV", & nv);

        // Filters ----------------------------------------------------------------------------------------------------------
        // *** Recommended for Run3
        met_tree -> SetBranchAddress("Flag_goodVertices", & Flag_goodVertices);
        met_tree -> SetBranchAddress("Flag_globalSuperTightHalo2016Filter", & Flag_globalSuperTightHalo2016Filter);
        met_tree -> SetBranchAddress("Flag_EcalDeadCellTriggerPrimitiveFilter", & Flag_EcalDeadCellTriggerPrimitiveFilter);
        met_tree -> SetBranchAddress("Flag_BadPFMuonFilter", & Flag_BadPFMuonFilter);
        met_tree -> SetBranchAddress("PassBadPFMuonFilterDz_Update", & PassBadPFMuonFilterDz_Update);
        met_tree -> SetBranchAddress("Flag_hfNoisyHitsFilter", & Flag_hfNoisyHitsFilter);
        met_tree -> SetBranchAddress("Flag_BadChargedCandidateFilter", & Flag_BadChargedCandidateFilter);
        met_tree -> SetBranchAddress("Flag_eeBadScFilter", & Flag_eeBadScFilter);
        met_tree -> SetBranchAddress("Flag_ecalBadCalibFilter", & Flag_ecalBadCalibFilter);
        // *** No longer needed
        met_tree -> SetBranchAddress("Flag_globalTightHalo2016Filter", & Flag_globalTightHalo2016Filter);
        met_tree -> SetBranchAddress("Flag_HBHENoiseFilter", & Flag_HBHENoiseFilter);
        met_tree -> SetBranchAddress("Flag_HBHENoiseIsoFilter", & Flag_HBHENoiseIsoFilter);
        met_tree -> SetBranchAddress("Flag_ecalLaserCorrFilter", & Flag_ecalLaserCorrFilter);
        met_tree -> SetBranchAddress("Flag_EcalDeadCellBoundaryEnergyFilter", & Flag_EcalDeadCellBoundaryEnergyFilter);
        met_tree -> SetBranchAddress("PassecalBadCalibFilter_Update", & PassecalBadCalibFilter_Update);
        met_tree -> SetBranchAddress("PassecalLaserCorrFilter_Update", & PassecalLaserCorrFilter_Update);
        met_tree -> SetBranchAddress("PassEcalDeadCellBoundaryEnergyFilter_Update", & PassEcalDeadCellBoundaryEnergyFilter_Update);
        met_tree -> SetBranchAddress("PassBadChargedCandidateFilter_Update", & PassBadChargedCandidateFilter_Update);
        met_tree -> SetBranchAddress("PassBadPFMuonFilter_Update", & PassBadPFMuonFilter_Update);
        // --------------------------------------------------------------------------------------------------------------------

        // Jet Related variables
        std::vector < Double_t > * pt = 0, * eta = 0, * phi = 0;
        std::vector < Double_t > * chf = 0, * nhf = 0, * cef = 0, * nef = 0, * muf = 0;
        std::vector < Int_t > * nch = 0, * nnh = 0;
        met_tree -> SetBranchAddress("_jetPt", & pt);
        met_tree -> SetBranchAddress("_jetEta", & eta);
        met_tree -> SetBranchAddress("_jetPhi", & phi);
        met_tree -> SetBranchAddress("_jet_NHEF", & nhf);
        met_tree -> SetBranchAddress("_jet_NEEF", & nef);
        met_tree -> SetBranchAddress("_jet_CHEF", & chf);
        met_tree -> SetBranchAddress("_jet_MUEF", & muf);
        met_tree -> SetBranchAddress("_jet_CEEF", & cef);
        met_tree -> SetBranchAddress("_jet_CHM", & nch);
        met_tree -> SetBranchAddress("_jet_NM", & nnh);

        // Muon related variables
        std::vector < Double_t > * muon_pt = 0, * muon_eta = 0, * muon_phi = 0, * muon_energy = 0;
        std::vector < Int_t > * muon_charge = 0, * muon_looseId = 0, *muonIsoSumDR04 = 0;
        met_tree -> SetBranchAddress("_muonPt", & muon_pt);
        met_tree -> SetBranchAddress("_muonEta", & muon_eta);
        met_tree -> SetBranchAddress("_muonPhi", & muon_phi);
        met_tree -> SetBranchAddress("_muonEnergy", & muon_energy);
        met_tree -> SetBranchAddress("_muonCharge", & muon_charge);
        met_tree -> SetBranchAddress("_muonLoose", & muon_looseId);
	met_tree->SetBranchAddress("_muonIsoSumDR04", &muonIsoSumDR04);

        // Electron related variables
        std::vector < Double_t > * ele_pt = 0, * ele_eta = 0, * ele_phi = 0, * ele_energy = 0;
        std::vector < Int_t > * ele_charge = 0, * ele_vetoId = 0;
        met_tree -> SetBranchAddress("_elePt", & ele_pt);
        met_tree -> SetBranchAddress("_eleEta", & ele_eta);
        met_tree -> SetBranchAddress("_elePhi", & ele_phi);
        met_tree -> SetBranchAddress("_eleEnergy", & ele_energy);
        met_tree -> SetBranchAddress("_eleCharge", & ele_charge);
        met_tree -> SetBranchAddress("gsf_VID_cutBasedElectronID_Fall17_94X_V2_veto", & ele_vetoId);

        // PF candidate variables
        //std::vector<Double_t> *PFcand_pt=0, *PFcand_phi=0;
        //std::vector<Int_t> *PFcand_pdgId=0;
        //met_tree->SetBranchAddress("_PFcand_pt", &PFcand_pt);
        //met_tree->SetBranchAddress("_PFcand_phi", &PFcand_phi);
        //met_tree->SetBranchAddress("_PFcand_pdgId", &PFcand_pdgId);

        // Intialization of trees
        int nEntries = met_tree -> GetEntries();
        cout << nEntries << endl;
        for (int iEntry = 0; iEntry < nEntries; ++iEntry) {
            met_tree -> GetEntry(iEntry);
            if (pumet > 1000) pumet = 999;

            h_nvtx -> Fill(nv);
            h_met_corr_nv -> Fill(nv, pumet);

            // NFR region crtierion
            bool isJetHTDataset = false;
            bool isDoubleMuonDataset = false;
            bool isEGammaDataset = false;
            bool isSingleElectronDataset = false;
            bool isSingleMuonDataset = false;
            bool isMET = false;
            bool isMCDataset = false;
            bool isEBCFilter = false;


	    	for(int i_jet = 0; i_jet < pt->size(); i_jet++){
	  double dphi_pumet = fabs(PhiInRange(phi->at(i_jet) - pumet_phi));
	  if( pt->at(i_jet) > 50 && -2.1 < phi->at(i_jet) &&  phi->at(i_jet) < -1.8 &&  -0.5 < eta->at(i_jet) && eta->at(i_jet) < -0.1 && (nef->at(i_jet) > 0.9 || cef->at(i_jet) > 0.9) && dphi_pumet > 2.9)
	  {
	    isEBCFilter = true;
	    break;
	  }
	}
            if (pt -> size() >= 2) {
                double dphi = fabs(PhiInRange(phi -> at(0) - phi -> at(1)));
                double ptratio = pt -> at(0) / pt -> at(1);
                if (
                    pumet < 100 && pt -> at(1) > 200 && dphi > 2.9 &&
                    ptratio > 0.8 and ptratio < 1.2
                ) {
                    isJetHTDataset = true;
                }
            }
            double invmuon_mass = -999.9;
            if (muon_pt -> size() == 2 || (muon_pt -> size() > 2 && muon_pt -> at(2) < 10)) {
                TLorentzVector mu1, mu2;
                mu1.SetPtEtaPhiE(muon_pt -> at(0), muon_eta -> at(0), muon_phi -> at(0), muon_energy -> at(0));
                mu2.SetPtEtaPhiE(muon_pt -> at(1), muon_eta -> at(1), muon_phi -> at(1), muon_energy -> at(1));

                invmuon_mass = (mu1 + mu2).M();
                int dimuon_ch = muon_charge -> at(0) * muon_charge -> at(1);
                if (
                    pumet < 100 && invmuon_mass > 81 && invmuon_mass < 101 &&
                    muon_pt -> at(1) > 30 && dimuon_ch < 0 &&
                    muon_looseId -> at(0) == 1 && muon_looseId -> at(1) == 1  && muonIsoSumDR04->at(0) < 0.25 && muonIsoSumDR04->at(1) < 0.25
                ) {
                    isDoubleMuonDataset = true;
                }
            }
            double invele_mass = -999.9;
            if ((ele_pt -> size() == 2) || (ele_pt -> size() > 2 && ele_pt -> at(2) < 10)) {
                TLorentzVector ele1, ele2;
                ele1.SetPtEtaPhiE(ele_pt -> at(0), ele_eta -> at(0), ele_phi -> at(0), ele_energy -> at(0));
                ele2.SetPtEtaPhiE(ele_pt -> at(1), ele_eta -> at(1), ele_phi -> at(1), ele_energy -> at(1));

                invele_mass = (ele1 + ele2).M();
                int diele_ch = ele_charge -> at(0) * ele_charge -> at(1);
                if (
                    pumet < 100 && invele_mass > 81 && invele_mass < 101 &&
                    ele_pt -> at(1) > 30 && diele_ch < 0 &&
                    ele_vetoId -> at(0) == 1 && ele_vetoId -> at(1) == 1
                ) {
                    isEGammaDataset = true;
                    isSingleElectronDataset = true;
                }
            }
            double inv_transmass = -999.0;
            if (muon_pt -> size() == 1 || (muon_pt -> size() > 1 && muon_pt -> at(1) < 10)) {
                TLorentzVector mu1, pumet1;
                mu1.SetPtEtaPhiE(muon_pt -> at(0), muon_eta -> at(0), muon_phi -> at(0), muon_energy -> at(0));
                pumet1.SetPtEtaPhiE(pumet, 0, pumet_phi, pumet);
                inv_transmass = (mu1 + pumet1).Mt();
                if (
                    pumet < 100 && inv_transmass < 120 &&
                    muon_pt -> at(0) > 30 && muon_looseId -> at(0) == 1  && muonIsoSumDR04->at(0) < 0.25
                ) {
                    isSingleMuonDataset = true;
                }
            }
            if (pumet < 100) {
                isMCDataset = true;
            }
            if (pt -> size() == 1 || (pt -> size() > 1 && pt -> at(1) < 30)) {
                double dphi_pumet = fabs(PhiInRange(phi -> at(0) - pumet_phi));
                if (
                    pumet > 200 && pt -> at(0) > 200 && dphi_pumet > 2.9
                ) {
                    isMET = true;
                }
            }

            // Checks for NFR 
            if (
                (dataset == "JetHT" && isJetHTDataset) ||
                (dataset == "EGamma" && isEGammaDataset) ||
                (dataset == "SingleMuon" && isSingleMuonDataset) ||
                (dataset == "DoubleMuon" && isDoubleMuonDataset) ||
                (dataset == "MC" && isMCDataset) ||
                (dataset == "MET" && isMET)
            ) {

                h_Inv_mumu -> Fill(invmuon_mass);
                h_Inv_ee -> Fill(invele_mass);
                h_Inv_Trmass -> Fill(inv_transmass);

                h_NFR_PuppiMet_Recommended -> Fill(pumet);
                if (nv <= 10) h_NFR_PuppiMet_Recommended_nv_0_10 -> Fill(pumet);
                else if (nv > 10 && nv <= 30) h_NFR_PuppiMet_Recommended_nv_10_30 -> Fill(pumet);
                else if (nv > 30) h_NFR_PuppiMet_Recommended_nv_30_inf -> Fill(pumet);

                if (pt -> size() >= 1) h_NFR_leadjet_Recommended -> Fill(pt -> at(0));
                if (muon_pt -> size() >= 1) h_NFR_leadmuon_Recommended -> Fill(muon_pt -> at(0));
                h_NFR_nvtx_Recommended -> Fill(nv);

                if (Flag_goodVertices) {

                    h_NFR_PuppiMet_Recommended_Flag_goodVertices -> Fill(pumet);
                    if (nv <= 10) h_NFR_PuppiMet_Recommended_Flag_goodVertices_nv_0_10 -> Fill(pumet);
                    else if (nv > 10 && nv <= 30) h_NFR_PuppiMet_Recommended_Flag_goodVertices_nv_10_30 -> Fill(pumet);
                    else if (nv > 30) h_NFR_PuppiMet_Recommended_Flag_goodVertices_nv_30_inf -> Fill(pumet);

                    if (pt -> size() >= 1) h_NFR_leadjet_Recommended_Flag_goodVertices -> Fill(pt -> at(0));
                    if (muon_pt -> size() >= 1) h_NFR_leadmuon_Recommended_Flag_goodVertices -> Fill(muon_pt -> at(0));
                    h_NFR_nvtx_Recommended_Flag_goodVertices -> Fill(nv);
                }

                if (Flag_globalTightHalo2016Filter) {

                    h_NFR_PuppiMet_Recommended_Flag_globalTightHalo2016Filter -> Fill(pumet);
                    if (nv <= 10) h_NFR_PuppiMet_Recommended_Flag_globalTightHalo2016Filter_nv_0_10 -> Fill(pumet);
                    else if (nv > 10 && nv <= 30) h_NFR_PuppiMet_Recommended_Flag_globalTightHalo2016Filter_nv_10_30 -> Fill(pumet);
                    else if (nv > 30) h_NFR_PuppiMet_Recommended_Flag_globalTightHalo2016Filter_nv_30_inf -> Fill(pumet);

                    if (pt -> size() >= 1) h_NFR_leadjet_Recommended_Flag_globalTightHalo2016Filter -> Fill(pt -> at(0));
                    if (muon_pt -> size() >= 1) h_NFR_leadmuon_Recommended_Flag_globalTightHalo2016Filter -> Fill(muon_pt -> at(0));
                    h_NFR_nvtx_Recommended_Flag_globalTightHalo2016Filter -> Fill(nv);
                }

                if (Flag_globalSuperTightHalo2016Filter) {

                    h_NFR_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter -> Fill(pumet);
                    if (nv <= 10) h_NFR_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter_nv_0_10 -> Fill(pumet);
                    else if (nv > 10 && nv <= 30) h_NFR_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter_nv_10_30 -> Fill(pumet);
                    else if (nv > 30) h_NFR_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter_nv_30_inf -> Fill(pumet);

                    if (pt -> size() >= 1) h_NFR_leadjet_Recommended_Flag_globalSuperTightHalo2016Filter -> Fill(pt -> at(0));
                    if (muon_pt -> size() >= 1) h_NFR_leadmuon_Recommended_Flag_globalSuperTightHalo2016Filter -> Fill(muon_pt -> at(0));
                    h_NFR_nvtx_Recommended_Flag_globalSuperTightHalo2016Filter -> Fill(nv);
                }

                if (Flag_BadPFMuonFilter) {

                    h_NFR_PuppiMet_Recommended_Flag_BadPFMuonFilter -> Fill(pumet);
                    if (nv <= 10) h_NFR_PuppiMet_Recommended_Flag_BadPFMuonFilter_nv_0_10 -> Fill(pumet);
                    else if (nv > 10 && nv <= 30) h_NFR_PuppiMet_Recommended_Flag_BadPFMuonFilter_nv_10_30 -> Fill(pumet);
                    else if (nv > 30) h_NFR_PuppiMet_Recommended_Flag_BadPFMuonFilter_nv_30_inf -> Fill(pumet);

                    if (pt -> size() >= 1) h_NFR_leadjet_Recommended_Flag_BadPFMuonFilter -> Fill(pt -> at(0));
                    if (muon_pt -> size() >= 1) h_NFR_leadmuon_Recommended_Flag_BadPFMuonFilter -> Fill(muon_pt -> at(0));
                    h_NFR_nvtx_Recommended_Flag_BadPFMuonFilter -> Fill(nv);
                }

                if (PassBadPFMuonFilterDz_Update) {

                    h_NFR_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update -> Fill(pumet);
                    if (nv <= 10) h_NFR_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update_nv_0_10 -> Fill(pumet);
                    else if (nv > 10 && nv <= 30) h_NFR_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update_nv_10_30 -> Fill(pumet);
                    else if (nv > 30) h_NFR_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update_nv_30_inf -> Fill(pumet);

                    if (pt -> size() >= 1) h_NFR_leadjet_Recommended_PassBadPFMuonFilterDz_Update -> Fill(pt -> at(0));
                    if (muon_pt -> size() >= 1) h_NFR_leadmuon_Recommended_PassBadPFMuonFilterDz_Update -> Fill(muon_pt -> at(0));
                    h_NFR_nvtx_Recommended_PassBadPFMuonFilterDz_Update -> Fill(nv);
                }

                if (Flag_BadChargedCandidateFilter) {

                    h_NFR_PuppiMet_Recommended_Flag_BadChargedCandidateFilter -> Fill(pumet);
                    if (nv <= 10) h_NFR_PuppiMet_Recommended_Flag_BadChargedCandidateFilter_nv_0_10 -> Fill(pumet);
                    else if (nv > 10 && nv <= 30) h_NFR_PuppiMet_Recommended_Flag_BadChargedCandidateFilter_nv_10_30 -> Fill(pumet);
                    else if (nv > 30) h_NFR_PuppiMet_Recommended_Flag_BadChargedCandidateFilter_nv_30_inf -> Fill(pumet);

                    if (pt -> size() >= 1) h_NFR_leadjet_Recommended_Flag_BadChargedCandidateFilter -> Fill(pt -> at(0));
                    if (muon_pt -> size() >= 1) h_NFR_leadmuon_Recommended_Flag_BadChargedCandidateFilter -> Fill(muon_pt -> at(0));
                    h_NFR_nvtx_Recommended_Flag_BadChargedCandidateFilter -> Fill(nv);
                }

		// if (PassecalBadCalibFilter_Update) {
		  if(!isEBCFilter){

                    h_NFR_PuppiMet_Recommended_PassecalBadCalibFilter_Update -> Fill(pumet);
                    if (nv <= 10) h_NFR_PuppiMet_Recommended_PassecalBadCalibFilter_Update_nv_0_10 -> Fill(pumet);
                    else if (nv > 10 && nv <= 30) h_NFR_PuppiMet_Recommended_PassecalBadCalibFilter_Update_nv_10_30 -> Fill(pumet);
                    else if (nv > 30) h_NFR_PuppiMet_Recommended_PassecalBadCalibFilter_Update_nv_30_inf -> Fill(pumet);

                    if (pt -> size() >= 1) h_NFR_leadjet_Recommended_PassecalBadCalibFilter_Update -> Fill(pt -> at(0));
                    if (muon_pt -> size() >= 1) h_NFR_leadmuon_Recommended_PassecalBadCalibFilter_Update -> Fill(muon_pt -> at(0));
                    h_NFR_nvtx_Recommended_PassecalBadCalibFilter_Update-> Fill(nv);
                }

		  //  if (Flag_ecalBadCalibFilter) {
                        if(!isEBCFilter){
                    h_NFR_PuppiMet_Recommended_Flag_ecalBadCalibFilter -> Fill(pumet);
                    if (nv <= 10) h_NFR_PuppiMet_Recommended_Flag_ecalBadCalibFilter_nv_0_10 -> Fill(pumet);
                    else if (nv > 10 && nv <= 30) h_NFR_PuppiMet_Recommended_Flag_ecalBadCalibFilter_nv_10_30 -> Fill(pumet);
                    else if (nv > 30) h_NFR_PuppiMet_Recommended_Flag_ecalBadCalibFilter_nv_30_inf -> Fill(pumet);

                    if (pt -> size() >= 1) h_NFR_leadjet_Recommended_Flag_ecalBadCalibFilter -> Fill(pt -> at(0));
                    if (muon_pt -> size() >= 1) h_NFR_leadmuon_Recommended_Flag_ecalBadCalibFilter -> Fill(muon_pt -> at(0));
                    h_NFR_nvtx_Recommended_Flag_ecalBadCalibFilter -> Fill(nv);
                }

                if (Flag_HBHENoiseFilter) {

                    h_NFR_PuppiMet_Recommended_Flag_HBHENoiseFilter -> Fill(pumet);
                    if (nv <= 10) h_NFR_PuppiMet_Recommended_Flag_HBHENoiseFilter_nv_0_10 -> Fill(pumet);
                    else if (nv > 10 && nv <= 30) h_NFR_PuppiMet_Recommended_Flag_HBHENoiseFilter_nv_10_30 -> Fill(pumet);
                    else if (nv > 30) h_NFR_PuppiMet_Recommended_Flag_HBHENoiseFilter_nv_30_inf -> Fill(pumet);

                    if (pt -> size() >= 1) h_NFR_leadjet_Recommended_Flag_HBHENoiseFilter -> Fill(pt -> at(0));
                    if (muon_pt -> size() >= 1) h_NFR_leadmuon_Recommended_Flag_HBHENoiseFilter -> Fill(muon_pt -> at(0));
                    h_NFR_nvtx_Recommended_Flag_HBHENoiseFilter -> Fill(nv);
                }

                if (Flag_HBHENoiseIsoFilter) {

                    h_NFR_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter -> Fill(pumet);
                    if (nv <= 10) h_NFR_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter_nv_0_10 -> Fill(pumet);
                    else if (nv > 10 && nv <= 30) h_NFR_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter_nv_10_30 -> Fill(pumet);
                    else if (nv > 30) h_NFR_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter_nv_30_inf -> Fill(pumet);

                    if (pt -> size() >= 1) h_NFR_leadjet_Recommended_Flag_HBHENoiseIsoFilter -> Fill(pt -> at(0));
                    if (muon_pt -> size() >= 1) h_NFR_leadmuon_Recommended_Flag_HBHENoiseIsoFilter -> Fill(muon_pt -> at(0));
                    h_NFR_nvtx_Recommended_Flag_HBHENoiseIsoFilter -> Fill(nv);
                }

                if (Flag_EcalDeadCellTriggerPrimitiveFilter) {

                    h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter -> Fill(pumet);
                    if (nv <= 10) h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_nv_0_10 -> Fill(pumet);
                    else if (nv > 10 && nv <= 30) h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_nv_10_30 -> Fill(pumet);
                    else if (nv > 30) h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_nv_30_inf -> Fill(pumet);

                    if (pt -> size() >= 1) h_NFR_leadjet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter -> Fill(pt -> at(0));
                    if (muon_pt -> size() >= 1) h_NFR_leadmuon_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter -> Fill(muon_pt -> at(0));
                    h_NFR_nvtx_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter -> Fill(nv);
                }

                if (Flag_eeBadScFilter) {

                    h_NFR_PuppiMet_Recommended_Flag_eeBadScFilter -> Fill(pumet);
                    if (nv <= 10) h_NFR_PuppiMet_Recommended_Flag_eeBadScFilter_nv_0_10 -> Fill(pumet);
                    else if (nv > 10 && nv <= 30) h_NFR_PuppiMet_Recommended_Flag_eeBadScFilter_nv_10_30 -> Fill(pumet);
                    else if (nv > 30) h_NFR_PuppiMet_Recommended_Flag_eeBadScFilter_nv_30_inf -> Fill(pumet);

                    if (pt -> size() >= 1) h_NFR_leadjet_Recommended_Flag_eeBadScFilter -> Fill(pt -> at(0));
                    if (muon_pt -> size() >= 1) h_NFR_leadmuon_Recommended_Flag_eeBadScFilter -> Fill(muon_pt -> at(0));
                    h_NFR_nvtx_Recommended_Flag_eeBadScFilter -> Fill(nv);
                }

                if (Flag_hfNoisyHitsFilter) {

                    h_NFR_PuppiMet_Recommended_Flag_hfNoisyHitsFilter -> Fill(pumet);
                    if (nv <= 10) h_NFR_PuppiMet_Recommended_Flag_hfNoisyHitsFilter_nv_0_10 -> Fill(pumet);
                    else if (nv > 10 && nv <= 30) h_NFR_PuppiMet_Recommended_Flag_hfNoisyHitsFilter_nv_10_30 -> Fill(pumet);
                    else if (nv > 30) h_NFR_PuppiMet_Recommended_Flag_hfNoisyHitsFilter_nv_30_inf -> Fill(pumet);

                    if (pt -> size() >= 1) h_NFR_leadjet_Recommended_Flag_hfNoisyHitsFilter -> Fill(pt -> at(0));
                    if (muon_pt -> size() >= 1) h_NFR_leadmuon_Recommended_Flag_hfNoisyHitsFilter -> Fill(muon_pt -> at(0));
                    h_NFR_nvtx_Recommended_Flag_hfNoisyHitsFilter -> Fill(nv);
                }

                if (Flag_ecalLaserCorrFilter) {

                    h_NFR_PuppiMet_Recommended_Flag_ecalLaserCorrFilter -> Fill(pumet);
                    if (nv <= 10) h_NFR_PuppiMet_Recommended_Flag_ecalLaserCorrFilter_nv_0_10 -> Fill(pumet);
                    else if (nv > 10 && nv <= 30) h_NFR_PuppiMet_Recommended_Flag_ecalLaserCorrFilter_nv_10_30 -> Fill(pumet);
                    else if (nv > 30) h_NFR_PuppiMet_Recommended_Flag_ecalLaserCorrFilter_nv_30_inf -> Fill(pumet);

                    if (pt -> size() >= 1) h_NFR_leadjet_Recommended_Flag_ecalLaserCorrFilter -> Fill(pt -> at(0));
                    if (muon_pt -> size() >= 1) h_NFR_leadmuon_Recommended_Flag_ecalLaserCorrFilter -> Fill(muon_pt -> at(0));
                    h_NFR_nvtx_Recommended_Flag_ecalLaserCorrFilter -> Fill(nv);
                }

                // This filter is not recommended for Run2
                if (Flag_EcalDeadCellBoundaryEnergyFilter) {

                    h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter -> Fill(pumet);
                    if (nv <= 10) h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_nv_0_10 -> Fill(pumet);
                    else if (nv > 10 && nv <= 30) h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_nv_10_30 -> Fill(pumet);
                    else if (nv > 30) h_NFR_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_nv_30_inf -> Fill(pumet);

                    if (pt -> size() >= 1) h_NFR_leadjet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter -> Fill(pt -> at(0));
                    if (muon_pt -> size() >= 1) h_NFR_leadmuon_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter -> Fill(muon_pt -> at(0));
                    h_NFR_nvtx_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter -> Fill(nv);
                }

            }
        }
        f -> Close();
    }
    infile.close();
    fout -> cd();
    fout -> Write();
    fout -> Close();
}
