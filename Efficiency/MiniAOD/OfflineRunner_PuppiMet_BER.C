

#include<iostream>

#include<vector>

#include <bits/stdc++.h>

#include<fstream>

#include<string>

#include "TLorentzVector.h"

#include "TFile.h"

#include "TTree.h"

#include "TH1.h"

#include "TH2.h"

#include "TObject.h"

#include <iostream>

#include <cmath>

// Run the below command to prepare a executable
// g++ -g  -Wno-deprecated OfflineRunner_PuppiMet_BER.C -o ana_PuppiMet_BER.exe  -I$ROOTSYS/include -L$ROOTSYS/lib `root-config --cflags` `root-config --libs`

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
    cout << "Program started" << endl;
    char fOut[50], fout1[50], fout2[50];
    string inputFile = argv[3];
    string path = "sourceFiles/";

    // test
    if (inputFile == "samplefilelist/test.log") {
        sprintf(fOut, "test.root", argv[1], argv[2]);
    }

 // RUN3-2023-newdata
   
   
    //  if (inputFile == "FILELIST_2023/EGamma0_eraB_2023_ECal_modified.log") {
    //     sprintf(fOut, "HIST_2023_BER/EGamma0_2023Run3_B_%s_%s_BER_ECal_modified_PuppiMet.root", argv[1], argv[2]);
    // } else if (inputFile == "FILELIST_2023/EGamma1_eraB_2023_ECal_modified.log") {
    //     sprintf(fOut, "HIST_2023_BER/EGamma1_2023Run3_B_%s_%s_BER_ECal_modified_PuppiMet.root", argv[1], argv[2]);
    // }
    //   else if (inputFile == "FILELIST_2023/EGamma0_eraC_2023_ECal_modified.log") {
    //     sprintf(fOut, "HIST_2023_BER/EGamma0_2023Run3_C_%s_%s_BER_ECal_modified_PuppiMet.root", argv[1], argv[2]);
    // } else if (inputFile == "FILELIST_2023/EGamma1_eraC_2023_ECal_modified.log") {
    //     sprintf(fOut, "HIST_2023_BER/EGamma1_2023Run3_C_%s_%s_BER_ECal_modified_PuppiMet.root", argv[1], argv[2]);
    //    }
    //    else if (inputFile == "FILELIST_2023/EGamma0_eraD_2023_ECal_modified.log") {
    //     sprintf(fOut, "HIST_2023_BER/EGamma0_2023Run3_D_%s_%s_BER_ECal_modified_PuppiMet.root", argv[1], argv[2]);
    // } else if (inputFile == "FILELIST_2023/EGamma1_eraD_2023_ECal_modified.log") {
    //     sprintf(fOut, "HIST_2023_BER/EGamma1_2023Run3_D_%s_%s_BER_ECal_modified_PuppiMet.root", argv[1], argv[2]);
    // } 


     //######################
             //2023
     //######################
     // EraB
  //*******************
  //EGamma
  if(inputFile=="FILELIST_2023/EGamma0_eraB_2023.log"){
    sprintf(fOut,"HIST_2023_BER/EGamma0_EraB_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
	
  else if(inputFile=="FILELIST_2023/EGamma1_eraB_2023.log"){
    sprintf(fOut,"HIST_2023_BER/EGamma1_EraB_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
  //JetMet
  else if(inputFile=="FILELIST_2023/JetMET0_eraB_2023.log"){
    sprintf(fOut,"HIST_2023_BER/JetMET0_EraB_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
	      
  else if(inputFile=="FILELIST_2023/JetMET1_eraB_2023.log"){
    sprintf(fOut,"HIST_2023_BER/JetMET1_EraB_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
   //JetHT
  else if(inputFile=="FILELIST_2023/JetHT0_eraB_2023.log"){
    sprintf(fOut,"HIST_2023_BER/JetHT0_EraB_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
	      
  else if(inputFile=="FILELIST_2023/JetHT1_eraB_2023.log"){
    sprintf(fOut,"HIST_2023_BER/JetHT1_EraB_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
  
  //SingleMuon
  else if(inputFile=="FILELIST_2023/SingleMuon0_eraB_2023.log"){
    sprintf(fOut,"HIST_2023_BER/SingleMuon0_EraB_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
	      
  else if(inputFile=="FILELIST_2023/SingleMuon1_eraB_2023.log"){
    sprintf(fOut,"HIST_2023_BER/SingleMuon1_EraB_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
  //DoubleMuon
  else if(inputFile=="FILELIST_2023/DoubleMuon0_eraB_2023.log"){
    sprintf(fOut,"HIST_2023_BER/DoubleMuon0_EraB_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
	      
  else if(inputFile=="FILELIST_2023/DoubleMuon1_eraB_2023.log"){
    sprintf(fOut,"HIST_2023_BER/DoubleMuon1_EraB_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
	      
  //2023 era C
   //*******************
  //EGamma
  if(inputFile=="FILELIST_2023/EGamma0_eraC_2023.log"){
    sprintf(fOut,"HIST_2023_BER/EGamma0_EraC_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
	
  else if(inputFile=="FILELIST_2023/EGamma1_eraC_2023.log"){
    sprintf(fOut,"HIST_2023_BER/EGamma1_EraC_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
  //JetMET
  else if(inputFile=="FILELIST_2023/JetMET0_eraC_2023.log"){
    sprintf(fOut,"HIST_2023_BER/JetMET0_EraC_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
	      
  else if(inputFile=="FILELIST_2023/JetMET1_eraC_2023.log"){
    sprintf(fOut,"HIST_2023_BER/JetMET1_EraC_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
  //JetHT
  else if(inputFile=="FILELIST_2023/JetHT0_eraC_2023.log"){
    sprintf(fOut,"HIST_2023_BER/JetHT0_EraC_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
	      
  else if(inputFile=="FILELIST_2023/JetHT1_eraC_2023.log"){
    sprintf(fOut,"HIST_2023_BER/JetHT1_EraC_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
  //SingleMuon
  else if(inputFile=="FILELIST_2023/SingleMuon0_eraC_2023.log"){
    sprintf(fOut,"HIST_2023_BER/SingleMuon0_EraC_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
	      
  else if(inputFile=="FILELIST_2023/SingleMuon1_eraC_2023.log"){
    sprintf(fOut,"HIST_2023_BER/SingleMuon1_EraC_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
  //DoubleMuon
  else if(inputFile=="FILELIST_2023/DoubleMuon0_eraC_2023.log"){
    sprintf(fOut,"HIST_2023_BER/DoubleMuon0_EraC_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
	      
  else if(inputFile=="FILELIST_2023/DoubleMuon1_eraC_2023.log"){
    sprintf(fOut,"HIST_2023_BER/DoubleMuon1_EraC_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
  //2023 era D
   //*******************
  //EGamma
  if(inputFile=="FILELIST_2023/EGamma0_eraD_2023.log"){
    sprintf(fOut,"HIST_2023_BER/EGamma0_EraD_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
	
  else if(inputFile=="FILELIST_2023/EGamma1_eraD_2023.log"){
    sprintf(fOut,"HIST_2023_BER/EGamma1_EraD_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
  //JetMet
  else if(inputFile=="FILELIST_2023/JetMET0_eraD_2023.log"){
    sprintf(fOut,"HIST_2023_BER/JetMET0_EraD_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
	      
  else if(inputFile=="FILELIST_2023/JetMET1_eraD_2023.log"){
    sprintf(fOut,"HIST_2023_BER/JetMET1_EraD_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
  //JetMET
  else if(inputFile=="FILELIST_2023/JetHT0_eraD_2023.log"){
    sprintf(fOut,"HIST_2023_BER/JetHT0_EraD_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
	      
  else if(inputFile=="FILELIST_2023/JetHT1_eraD_2023.log"){
    sprintf(fOut,"HIST_2023_BER/JetHT1_EraD_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
  //SingleMuon
  else if(inputFile=="FILELIST_2023/SingleMuon0_eraD_2023.log"){
    sprintf(fOut,"HIST_2023_BER/SingleMuon0_EraD_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
	      
  else if(inputFile=="FILELIST_2023/SingleMuon1_eraD_2023.log"){
    sprintf(fOut,"HIST_2023_BER/SingleMuon1_EraD_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
  //DoubleMuon
  else if(inputFile=="FILELIST_2023/DoubleMuon0_eraD_2023.log"){
    sprintf(fOut,"HIST_2023_BER/DoubleMuon0_EraD_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }
	      
  else if(inputFile=="FILELIST_2023/DoubleMuon1_eraD_2023.log"){
    sprintf(fOut,"HIST_2023_BER/DoubleMuon1_EraD_2023_%s_%s_BER_PuppiMet.root",argv[1],argv[2]);
  }

    
    // // RUN3-2023
    // if (inputFile == "FILELIST/JetMet0_2023Run3_B.log") {
    //     sprintf(fOut, "HIST_2023/JetMet0_2023Run3_B_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    // } else if (inputFile == "FILELIST/JetMet1_2023Run3_B.log") {
    //     sprintf(fOut, "HIST_2023/JetMet1_2023Run3_B_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    // } else if (inputFile == "FILELIST/DoubleMuon0_2023Run3_B.log") {
    //     sprintf(fOut, "HIST_2023/DoubleMuon0_2023Run3_B_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    // } else if (inputFile == "FILELIST/DoubleMuon1_2023Run3_B.log") {
    //     sprintf(fOut, "HIST_2023/DoubleMuon1_2023Run3_B_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    // } else if (inputFile == "FILELIST/EGamma0_2023Run3_B.log") {
    //     sprintf(fOut, "HIST_2023/EGamma0_2023Run3_B_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    // } else if (inputFile == "FILELIST/EGamma1_2023Run3_B.log") {
    //     sprintf(fOut, "HIST_2023/EGamma1_2023Run3_B_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    // } else if (inputFile == "FILELIST/SingleMuon0_2023Run3_B.log") {
    //     sprintf(fOut, "HIST_2023/SingleMuon0_2023Run3_B_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    // } else if (inputFile == "FILELIST/SingleMuon1_2023Run3_B.log") {
    //     sprintf(fOut, "HIST_2023/SingleMuon1_2023Run3_B_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    // }




     //######################
             //2022
     //######################
    //==============================
      //Prompt reco
   //==============================
    // RUN3-2022 Era B-C
    if (inputFile == "FILELIST/JetHT_2022RUN3_B.log") {
        sprintf(fOut, "HIST/JetHT_2022RUN3_B_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST/JetHT_2022RUN3_C.log") {
        sprintf(fOut, "HIST/JetHT_2022RUN3_C_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST/DoubleMuon_2022RUN3_B.log") {
        sprintf(fOut, "HIST/DoubleMuon_2022RUN3_B_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST/DoubleMuon_2022RUN3_C.log") {
        sprintf(fOut, "HIST/DoubleMuon_2022RUN3_C_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST/EGamma_2022RUN3_B.log") {
        sprintf(fOut, "HIST/EGamma_2022RUN3_B_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST/EGamma_2022RUN3_C.log") {
        sprintf(fOut, "HIST/EGamma_2022RUN3_C_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST/SingleMuon_2022RUN3_B.log") {
        sprintf(fOut, "HIST/SingleMuon_2022RUN3_B_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST/SingleMuon_2022RUN3_C.log") {
        sprintf(fOut, "HIST/SingleMuon_2022RUN3_C_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    }
    // RUN3-2022 Era D-G
      else if (inputFile == "FILELIST/JetMET_2022RUN3_D.log") {
        sprintf(fOut, "HIST/JetMET_2022RUN3_D_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST/Muon_2022RUN3_D.log") {
        sprintf(fOut, "HIST/Muon_2022RUN3_D_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST/EGamma_2022RUN3_D.log") {
        sprintf(fOut, "HIST/EGamma_2022RUN3_D_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST/JetMET_2022RUN3_E.log") {
        sprintf(fOut, "HIST/JetMET_2022RUN3_E_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST/Muon_2022RUN3_E.log") {
        sprintf(fOut, "HIST/Muon_2022RUN3_E_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST/EGamma_2022RUN3_E.log") {
        sprintf(fOut, "HIST/EGamma_2022RUN3_E_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST/JetMET_2022RUN3_F.log") {
        sprintf(fOut, "HIST/JetMET_2022RUN3_F_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST/Muon_2022RUN3_F.log") {
        sprintf(fOut, "HIST/Muon_2022RUN3_F_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST/EGamma_2022RUN3_F.log") {
        sprintf(fOut, "HIST/EGamma_2022RUN3_F_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST/JetMET_2022RUN3_G.log") {
        sprintf(fOut, "HIST/JetMET_2022RUN3_G_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST/Muon_2022RUN3_G.log") {
        sprintf(fOut, "HIST/Muon_2022RUN3_G_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST/EGamma_2022RUN3_G.log") {
        sprintf(fOut, "HIST/EGamma_2022RUN3_G_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } 
    //+++++++++++++++
    // ReReco
    //++++++++++++++
   
  
    else if (inputFile == "FILELIST_2022/DoubleMuon_eraC_2022_rereco.log") {
        sprintf(fOut, "HIST_2022_BER/Muon_eraC_2022_rereco_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/DoubleMuon_eraD_2022_rereco.log") {
        sprintf(fOut, "HIST_2022_BER/Muon_eraD_2022_rereco_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/DoubleMuon_eraE_2022_rereco.log") {
        sprintf(fOut, "HIST_2022_BER/Muon_eraE_2022_rereco_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/EGamma_eraC_2022_rereco.log") {
        sprintf(fOut, "HIST_2022_BER/EGamma_eraC_2022_rereco_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/EGamma_eraD_2022_rereco.log") {
        sprintf(fOut, "HIST_2022_BER/EGamma_eraD_2022_rereco_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/EGamma_eraE_2022_rereco.log") {
        sprintf(fOut, "HIST_2022_BER/EGamma_eraE_2022_rereco_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
	}
     else if (inputFile == "FILELIST_2022/JetMET_eraC_2022_rereco.log") {
        sprintf(fOut, "HIST_2022_BER/JetMET_eraC_2022_rereco_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/JetMET_eraD_2022_rereco.log") {
        sprintf(fOut, "HIST_2022_BER/JetMET_eraD_2022_rereco_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
    } else if (inputFile == "FILELIST_2022/JetMET_eraE_2022_rereco.log") {
        sprintf(fOut, "HIST_2022_BER/JetMET_eraE_2022_rereco_%s_%s_BER_PuppiMet.root", argv[1], argv[2]);
	}
    TFile * fout = new TFile(fOut, "RECREATE");


    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    TH1F * h_BER_PuppiMet = new TH1F("h_BER_PuppiMet", "h_BER_PuppiMet", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended = new TH1F("h_BER_PuppiMet_Recommended", "h_BER_PuppiMet_Recommended", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_goodVertices = new TH1F("h_BER_PuppiMet_Recommended_Flag_goodVertices", "h_BER_PuppiMet_Recommended_Flag_goodVertices", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_goodVertices_pass = new TH1F("h_BER_PuppiMet_Recommended_Flag_goodVertices_pass", "h_BER_PuppiMet_Recommended_Flag_goodVertices_pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_globalTightHalo2016Filter = new TH1F("h_BER_PuppiMet_Recommended_Flag_globalTightHalo2016Filter", "h_BER_PuppiMet_Recommended_Flag_globalTightHalo2016Filter", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_globalTightHalo2016Filter_pass = new TH1F("h_BER_PuppiMet_Recommended_Flag_globalTightHalo2016Filter_pass", "h_BER_PuppiMet_Recommended_Flag_globalTightHalo2016Filter_pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter = new TH1F("h_BER_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter", "h_BER_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter_pass = new TH1F("h_BER_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter_pass", "h_BER_PuppiMet_Recommended_Flag_globalSuperTightHalo2016Filter_pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_HBHENoiseFilter = new TH1F("h_BER_PuppiMet_Recommended_Flag_HBHENoiseFilter", "h_BER_PuppiMet_Recommended_Flag_HBHENoiseFilter", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_HBHENoiseFilter_pass = new TH1F("h_BER_PuppiMet_Recommended_Flag_HBHENoiseFilter_pass", "h_BER_PuppiMet_Recommended_Flag_HBHENoiseFilter_pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter = new TH1F("h_BER_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter", "h_BER_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter_pass = new TH1F("h_BER_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter_pass", "h_BER_PuppiMet_Recommended_Flag_HBHENoiseIsoFilter_pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter = new TH1F("h_BER_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", "h_BER_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass = new TH1F("h_BER_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass", "h_BER_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_BadPFMuonFilter = new TH1F("h_BER_PuppiMet_Recommended_Flag_BadPFMuonFilter", "h_BER_PuppiMet_Recommended_Flag_BadPFMuonFilter", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_BadPFMuonFilter_pass = new TH1F("h_BER_PuppiMet_Recommended_Flag_BadPFMuonFilter_pass", "h_BER_PuppiMet_Recommended_Flag_BadPFMuonFilter_pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_BadChargedCandidateFilter = new TH1F("h_BER_PuppiMet_Recommended_Flag_BadChargedCandidateFilter", "h_BER_PuppiMet_Recommended_Flag_BadChargedCandidateFilter", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_BadChargedCandidateFilter_pass = new TH1F("h_BER_PuppiMet_Recommended_Flag_BadChargedCandidateFilter_pass", "h_BER_PuppiMet_Recommended_Flag_BadChargedCandidateFilter_pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_eeBadScFilter = new TH1F("h_BER_PuppiMet_Recommended_Flag_eeBadScFilter", "h_BER_PuppiMet_Recommended_Flag_eeBadScFilter", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_eeBadScFilter_pass = new TH1F("h_BER_PuppiMet_Recommended_Flag_eeBadScFilter_pass", "h_BER_PuppiMet_Recommended_Flag_eeBadScFilter_pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_ecalBadCalibFilter = new TH1F("h_BER_PuppiMet_Recommended_Flag_ecalBadCalibFilter", "h_BER_PuppiMet_Recommended_Flag_ecalBadCalibFilter", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_ecalBadCalibFilter_pass = new TH1F("h_BER_PuppiMet_Recommended_Flag_ecalBadCalibFilter_pass", "h_BER_PuppiMet_Recommended_Flag_ecalBadCalibFilter_pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_ecalLaserCorrFilter = new TH1F("h_BER_PuppiMet_Recommended_Flag_ecalLaserCorrFilter", "h_BER_PuppiMet_Recommended_Flag_ecalLaserCorrFilter", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_ecalLaserCorrFilter_pass = new TH1F("h_BER_PuppiMet_Recommended_Flag_ecalLaserCorrFilter_pass", "h_BER_PuppiMet_Recommended_Flag_ecalLaserCorrFilter_pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_hfNoisyHitsFilter = new TH1F("h_BER_PuppiMet_Recommended_Flag_hfNoisyHitsFilter", "h_BER_PuppiMet_Recommended_Flag_hfNoisyHitsFilter", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_hfNoisyHitsFilter_pass = new TH1F("h_BER_PuppiMet_Recommended_Flag_hfNoisyHitsFilter_pass", "h_BER_PuppiMet_Recommended_Flag_hfNoisyHitsFilter_pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter = new TH1F("h_BER_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", "h_BER_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass = new TH1F("h_BER_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass", "h_BER_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update = new TH1F("h_BER_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update", "h_BER_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update_pass = new TH1F("h_BER_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update_pass", "h_BER_PuppiMet_Recommended_PassBadPFMuonFilterDz_Update_pass", 300, 0., 3000);

    TH1F * h_BER_PuppiMet_GSTHF_All = new TH1F("h_BER_PuppiMet_GSTHF_All", "h_BER_PuppiMet_GSTHF_All", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Without1 = new TH1F("h_BER_PuppiMet_GSTHF_Without1", "h_BER_PuppiMet_GSTHF_Without1", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Without2 = new TH1F("h_BER_PuppiMet_GSTHF_Without2", "h_BER_PuppiMet_GSTHF_Without2", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Without3 = new TH1F("h_BER_PuppiMet_GSTHF_Without3", "h_BER_PuppiMet_GSTHF_Without3", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Without4 = new TH1F("h_BER_PuppiMet_GSTHF_Without4", "h_BER_PuppiMet_GSTHF_Without4", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Without5 = new TH1F("h_BER_PuppiMet_GSTHF_Without5", "h_BER_PuppiMet_GSTHF_Without5", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Just1 = new TH1F("h_BER_PuppiMet_GSTHF_Just1", "h_BER_PuppiMet_GSTHF_Just1", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Just2 = new TH1F("h_BER_PuppiMet_GSTHF_Just2", "h_BER_PuppiMet_GSTHF_Just2", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Just3 = new TH1F("h_BER_PuppiMet_GSTHF_Just3", "h_BER_PuppiMet_GSTHF_Just3", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Just4 = new TH1F("h_BER_PuppiMet_GSTHF_Just4", "h_BER_PuppiMet_GSTHF_Just4", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Just5 = new TH1F("h_BER_PuppiMet_GSTHF_Just5", "h_BER_PuppiMet_GSTHF_Just5", 300, 0., 3000);
    
    TH1F * h_BER_PuppiMet_BPFMF_All = new TH1F("h_BER_PuppiMet_BPFMF_All", "h_BER_PuppiMet_BPFMF_All", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMF_Without1 = new TH1F("h_BER_PuppiMet_BPFMF_Without1", "h_BER_PuppiMet_BPFMF_Without1", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMF_Without2 = new TH1F("h_BER_PuppiMet_BPFMF_Without2", "h_BER_PuppiMet_BPFMF_Without2", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMF_Without3 = new TH1F("h_BER_PuppiMet_BPFMF_Without3", "h_BER_PuppiMet_BPFMF_Without3", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMF_Without4 = new TH1F("h_BER_PuppiMet_BPFMF_Without4", "h_BER_PuppiMet_BPFMF_Without4", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMF_Just1 = new TH1F("h_BER_PuppiMet_BPFMF_Just1", "h_BER_PuppiMet_BPFMF_Just1", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMF_Just2 = new TH1F("h_BER_PuppiMet_BPFMF_Just2", "h_BER_PuppiMet_BPFMF_Just2", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMF_Just3 = new TH1F("h_BER_PuppiMet_BPFMF_Just3", "h_BER_PuppiMet_BPFMF_Just3", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMF_Just4 = new TH1F("h_BER_PuppiMet_BPFMF_Just4", "h_BER_PuppiMet_BPFMF_Just4", 300, 0., 3000);

    TH1F * h_BER_PuppiMet_BPFMFDz_All = new TH1F("h_BER_PuppiMet_BPFMFDz_All", "h_BER_PuppiMet_BPFMFDz_All", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMFDz_Without1 = new TH1F("h_BER_PuppiMet_BPFMFDz_Without1", "h_BER_PuppiMet_BPFMFDz_Without1", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMFDz_Without2 = new TH1F("h_BER_PuppiMet_BPFMFDz_Without2", "h_BER_PuppiMet_BPFMFDz_Without2", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMFDz_Without3 = new TH1F("h_BER_PuppiMet_BPFMFDz_Without3", "h_BER_PuppiMet_BPFMFDz_Without3", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMFDz_Without4 = new TH1F("h_BER_PuppiMet_BPFMFDz_Without4", "h_BER_PuppiMet_BPFMFDz_Without4", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMFDz_Just1 = new TH1F("h_BER_PuppiMet_BPFMFDz_Just1", "h_BER_PuppiMet_BPFMFDz_Just1", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMFDz_Just2 = new TH1F("h_BER_PuppiMet_BPFMFDz_Just2", "h_BER_PuppiMet_BPFMFDz_Just2", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMFDz_Just3 = new TH1F("h_BER_PuppiMet_BPFMFDz_Just3", "h_BER_PuppiMet_BPFMFDz_Just3", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMFDz_Just4 = new TH1F("h_BER_PuppiMet_BPFMFDz_Just4", "h_BER_PuppiMet_BPFMFDz_Just4", 300, 0., 3000);
    
    TH1F * h_BER_PuppiMet_BCCF_All = new TH1F("h_BER_PuppiMet_BCCF_All", "h_BER_PuppiMet_BCCF_All", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BCCF_Without1 = new TH1F("h_BER_PuppiMet_BCCF_Without1", "h_BER_PuppiMet_BCCF_Without1", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BCCF_Without2 = new TH1F("h_BER_PuppiMet_BCCF_Without2", "h_BER_PuppiMet_BCCF_Without2", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BCCF_Without3 = new TH1F("h_BER_PuppiMet_BCCF_Without3", "h_BER_PuppiMet_BCCF_Without3", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BCCF_Just1 = new TH1F("h_BER_PuppiMet_BCCF_Just1", "h_BER_PuppiMet_BCCF_Just1", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BCCF_Just2 = new TH1F("h_BER_PuppiMet_BCCF_Just2", "h_BER_PuppiMet_BCCF_Just2", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BCCF_Just3 = new TH1F("h_BER_PuppiMet_BCCF_Just3", "h_BER_PuppiMet_BCCF_Just3", 300, 0., 3000);
    
    TH1F * h_BER_PuppiMet_EBCF_All = new TH1F("h_BER_PuppiMet_EBCF_All", "h_BER_PuppiMet_EBCF_All", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Without1 = new TH1F("h_BER_PuppiMet_EBCF_Without1", "h_BER_PuppiMet_EBCF_Without1", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Without2 = new TH1F("h_BER_PuppiMet_EBCF_Without2", "h_BER_PuppiMet_EBCF_Without2", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Without3 = new TH1F("h_BER_PuppiMet_EBCF_Without3", "h_BER_PuppiMet_EBCF_Without3", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Without4 = new TH1F("h_BER_PuppiMet_EBCF_Without4", "h_BER_PuppiMet_EBCF_Without4", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Without5 = new TH1F("h_BER_PuppiMet_EBCF_Without5", "h_BER_PuppiMet_EBCF_Without5", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Just1 = new TH1F("h_BER_PuppiMet_EBCF_Just1", "h_BER_PuppiMet_EBCF_Just1", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Just2 = new TH1F("h_BER_PuppiMet_EBCF_Just2", "h_BER_PuppiMet_EBCF_Just2", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Just3 = new TH1F("h_BER_PuppiMet_EBCF_Just3", "h_BER_PuppiMet_EBCF_Just3", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Just4 = new TH1F("h_BER_PuppiMet_EBCF_Just4", "h_BER_PuppiMet_EBCF_Just4", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Just5 = new TH1F("h_BER_PuppiMet_EBCF_Just5", "h_BER_PuppiMet_EBCF_Just5", 300, 0., 3000);

    TH1F * h_BER_PuppiMet_HFNHF_All = new TH1F("h_BER_PuppiMet_HFNHF_All", "h_BER_PuppiMet_HFNHF_All", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_HFNHF_Without1 = new TH1F("h_BER_PuppiMet_HFNHF_Without1", "h_BER_PuppiMet_HFNHF_Without1", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_HFNHF_Without2 = new TH1F("h_BER_PuppiMet_HFNHF_Without2", "h_BER_PuppiMet_HFNHF_Without2", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_HFNHF_Just1 = new TH1F("h_BER_PuppiMet_HFNHF_Just1", "h_BER_PuppiMet_HFNHF_Just1", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_HFNHF_Just2 = new TH1F("h_BER_PuppiMet_HFNHF_Just2", "h_BER_PuppiMet_HFNHF_Just2", 300, 0., 3000);

    TH1F * h_BER_PuppiMet_GSTHF_All_Pass = new TH1F("h_BER_PuppiMet_GSTHF_All_Pass", "h_BER_PuppiMet_GSTHF_All_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Without1_Pass = new TH1F("h_BER_PuppiMet_GSTHF_Without1_Pass", "h_BER_PuppiMet_GSTHF_Without1_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Without2_Pass = new TH1F("h_BER_PuppiMet_GSTHF_Without2_Pass", "h_BER_PuppiMet_GSTHF_Without2_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Without3_Pass = new TH1F("h_BER_PuppiMet_GSTHF_Without3_Pass", "h_BER_PuppiMet_GSTHF_Without3_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Without4_Pass = new TH1F("h_BER_PuppiMet_GSTHF_Without4_Pass", "h_BER_PuppiMet_GSTHF_Without4_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Without5_Pass = new TH1F("h_BER_PuppiMet_GSTHF_Without5_Pass", "h_BER_PuppiMet_GSTHF_Without5_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Just1_Pass = new TH1F("h_BER_PuppiMet_GSTHF_Just1_Pass", "h_BER_PuppiMet_GSTHF_Just1_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Just2_Pass = new TH1F("h_BER_PuppiMet_GSTHF_Just2_Pass", "h_BER_PuppiMet_GSTHF_Just2_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Just3_Pass = new TH1F("h_BER_PuppiMet_GSTHF_Just3_Pass", "h_BER_PuppiMet_GSTHF_Just3_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Just4_Pass = new TH1F("h_BER_PuppiMet_GSTHF_Just4_Pass", "h_BER_PuppiMet_GSTHF_Just4_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_GSTHF_Just5_Pass = new TH1F("h_BER_PuppiMet_GSTHF_Just5_Pass", "h_BER_PuppiMet_GSTHF_Just5_Pass", 300, 0., 3000);

    TH1F * h_BER_PuppiMet_BPFMF_All_Pass = new TH1F("h_BER_PuppiMet_BPFMF_All_Pass", "h_BER_PuppiMet_BPFMF_All_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMF_Without1_Pass = new TH1F("h_BER_PuppiMet_BPFMF_Without1_Pass", "h_BER_PuppiMet_BPFMF_Without1_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMF_Without2_Pass = new TH1F("h_BER_PuppiMet_BPFMF_Without2_Pass", "h_BER_PuppiMet_BPFMF_Without2_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMF_Without3_Pass = new TH1F("h_BER_PuppiMet_BPFMF_Without3_Pass", "h_BER_PuppiMet_BPFMF_Without3_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMF_Without4_Pass = new TH1F("h_BER_PuppiMet_BPFMF_Without4_Pass", "h_BER_PuppiMet_BPFMF_Without4_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMF_Just1_Pass = new TH1F("h_BER_PuppiMet_BPFMF_Just1_Pass", "h_BER_PuppiMet_BPFMF_Just1_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMF_Just2_Pass = new TH1F("h_BER_PuppiMet_BPFMF_Just2_Pass", "h_BER_PuppiMet_BPFMF_Just2_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMF_Just3_Pass = new TH1F("h_BER_PuppiMet_BPFMF_Just3_Pass", "h_BER_PuppiMet_BPFMF_Just3_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMF_Just4_Pass = new TH1F("h_BER_PuppiMet_BPFMF_Just4_Pass", "h_BER_PuppiMet_BPFMF_Just4_Pass", 300, 0., 3000);

    TH1F * h_BER_PuppiMet_BPFMFDz_All_Pass = new TH1F("h_BER_PuppiMet_BPFMFDz_All_Pass", "h_BER_PuppiMet_BPFMFDz_All_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMFDz_Without1_Pass = new TH1F("h_BER_PuppiMet_BPFMFDz_Without1_Pass", "h_BER_PuppiMet_BPFMFDz_Without1_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMFDz_Without2_Pass = new TH1F("h_BER_PuppiMet_BPFMFDz_Without2_Pass", "h_BER_PuppiMet_BPFMFDz_Without2_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMFDz_Without3_Pass = new TH1F("h_BER_PuppiMet_BPFMFDz_Without3_Pass", "h_BER_PuppiMet_BPFMFDz_Without3_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMFDz_Without4_Pass = new TH1F("h_BER_PuppiMet_BPFMFDz_Without4_Pass", "h_BER_PuppiMet_BPFMFDz_Without4_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMFDz_Just1_Pass = new TH1F("h_BER_PuppiMet_BPFMFDz_Just1_Pass", "h_BER_PuppiMet_BPFMFDz_Just1_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMFDz_Just2_Pass = new TH1F("h_BER_PuppiMet_BPFMFDz_Just2_Pass", "h_BER_PuppiMet_BPFMFDz_Just2_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMFDz_Just3_Pass = new TH1F("h_BER_PuppiMet_BPFMFDz_Just3_Pass", "h_BER_PuppiMet_BPFMFDz_Just3_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BPFMFDz_Just4_Pass = new TH1F("h_BER_PuppiMet_BPFMFDz_Just4_Pass", "h_BER_PuppiMet_BPFMFDz_Just4_Pass", 300, 0., 3000);

    TH1F * h_BER_PuppiMet_BCCF_All_Pass = new TH1F("h_BER_PuppiMet_BCCF_All_Pass", "h_BER_PuppiMet_BCCF_All_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BCCF_Without1_Pass = new TH1F("h_BER_PuppiMet_BCCF_Without1_Pass", "h_BER_PuppiMet_BCCF_Without1_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BCCF_Without2_Pass = new TH1F("h_BER_PuppiMet_BCCF_Without2_Pass", "h_BER_PuppiMet_BCCF_Without2_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BCCF_Without3_Pass = new TH1F("h_BER_PuppiMet_BCCF_Without3_Pass", "h_BER_PuppiMet_BCCF_Without3_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BCCF_Just1_Pass = new TH1F("h_BER_PuppiMet_BCCF_Just1_Pass", "h_BER_PuppiMet_BCCF_Just1_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BCCF_Just2_Pass = new TH1F("h_BER_PuppiMet_BCCF_Just2_Pass", "h_BER_PuppiMet_BCCF_Just2_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_BCCF_Just3_Pass = new TH1F("h_BER_PuppiMet_BCCF_Just3_Pass", "h_BER_PuppiMet_BCCF_Just3_Pass", 300, 0., 3000);

    TH1F * h_BER_PuppiMet_EBCF_All_Pass = new TH1F("h_BER_PuppiMet_EBCF_All_Pass", "h_BER_PuppiMet_EBCF_All_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Without1_Pass = new TH1F("h_BER_PuppiMet_EBCF_Without1_Pass", "h_BER_PuppiMet_EBCF_Without1_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Without2_Pass = new TH1F("h_BER_PuppiMet_EBCF_Without2_Pass", "h_BER_PuppiMet_EBCF_Without2_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Without3_Pass = new TH1F("h_BER_PuppiMet_EBCF_Without3_Pass", "h_BER_PuppiMet_EBCF_Without3_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Without4_Pass = new TH1F("h_BER_PuppiMet_EBCF_Without4_Pass", "h_BER_PuppiMet_EBCF_Without4_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Without5_Pass = new TH1F("h_BER_PuppiMet_EBCF_Without5_Pass", "h_BER_PuppiMet_EBCF_Without5_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Just1_Pass = new TH1F("h_BER_PuppiMet_EBCF_Just1_Pass", "h_BER_PuppiMet_EBCF_Just1_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Just2_Pass = new TH1F("h_BER_PuppiMet_EBCF_Just2_Pass", "h_BER_PuppiMet_EBCF_Just2_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Just3_Pass = new TH1F("h_BER_PuppiMet_EBCF_Just3_Pass", "h_BER_PuppiMet_EBCF_Just3_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Just4_Pass = new TH1F("h_BER_PuppiMet_EBCF_Just4_Pass", "h_BER_PuppiMet_EBCF_Just4_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_EBCF_Just5_Pass = new TH1F("h_BER_PuppiMet_EBCF_Just5_Pass", "h_BER_PuppiMet_EBCF_Just5_Pass", 300, 0., 3000);

    TH1F * h_BER_PuppiMet_HFNHF_All_Pass = new TH1F("h_BER_PuppiMet_HFNHF_All_Pass", "h_BER_PuppiMet_HFNHF_All_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_HFNHF_Without1_Pass = new TH1F("h_BER_PuppiMet_HFNHF_Without1_Pass", "h_BER_PuppiMet_HFNHF_Without1_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_HFNHF_Without2_Pass = new TH1F("h_BER_PuppiMet_HFNHF_Without2_Pass", "h_BER_PuppiMet_HFNHF_Without2_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_HFNHF_Just1_Pass = new TH1F("h_BER_PuppiMet_HFNHF_Just1_Pass", "h_BER_PuppiMet_HFNHF_Just1_Pass", 300, 0., 3000);
    TH1F * h_BER_PuppiMet_HFNHF_Just2_Pass = new TH1F("h_BER_PuppiMet_HFNHF_Just2_Pass", "h_BER_PuppiMet_HFNHF_Just2_Pass", 300, 0., 3000);

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    TH1F * h_BER_Nvtx = new TH1F("h_BER_Nvtx", "h_BER_Nvtx", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended = new TH1F("h_BER_Nvtx_Recommended", "h_BER_Nvtx_Recommended", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_goodVertices = new TH1F("h_BER_Nvtx_Recommended_Flag_goodVertices", "h_BER_Nvtx_Recommended_Flag_goodVertices", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_goodVertices_pass = new TH1F("h_BER_Nvtx_Recommended_Flag_goodVertices_pass", "h_BER_Nvtx_Recommended_Flag_goodVertices_pass", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_globalTightHalo2016Filter = new TH1F("h_BER_Nvtx_Recommended_Flag_globalTightHalo2016Filter", "h_BER_Nvtx_Recommended_Flag_globalTightHalo2016Filter", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_globalTightHalo2016Filter_pass = new TH1F("h_BER_Nvtx_Recommended_Flag_globalTightHalo2016Filter_pass", "h_BER_Nvtx_Recommended_Flag_globalTightHalo2016Filter_pass", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_globalSuperTightHalo2016Filter = new TH1F("h_BER_Nvtx_Recommended_Flag_globalSuperTightHalo2016Filter", "h_BER_Nvtx_Recommended_Flag_globalSuperTightHalo2016Filter", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_globalSuperTightHalo2016Filter_pass = new TH1F("h_BER_Nvtx_Recommended_Flag_globalSuperTightHalo2016Filter_pass", "h_BER_Nvtx_Recommended_Flag_globalSuperTightHalo2016Filter_pass", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_HBHENoiseFilter = new TH1F("h_BER_Nvtx_Recommended_Flag_HBHENoiseFilter", "h_BER_Nvtx_Recommended_Flag_HBHENoiseFilter", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_HBHENoiseFilter_pass = new TH1F("h_BER_Nvtx_Recommended_Flag_HBHENoiseFilter_pass", "h_BER_Nvtx_Recommended_Flag_HBHENoiseFilter_pass", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_HBHENoiseIsoFilter = new TH1F("h_BER_Nvtx_Recommended_Flag_HBHENoiseIsoFilter", "h_BER_Nvtx_Recommended_Flag_HBHENoiseIsoFilter", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_HBHENoiseIsoFilter_pass = new TH1F("h_BER_Nvtx_Recommended_Flag_HBHENoiseIsoFilter_pass", "h_BER_Nvtx_Recommended_Flag_HBHENoiseIsoFilter_pass", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter = new TH1F("h_BER_Nvtx_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", "h_BER_Nvtx_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass = new TH1F("h_BER_Nvtx_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass", "h_BER_Nvtx_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_BadPFMuonFilter = new TH1F("h_BER_Nvtx_Recommended_Flag_BadPFMuonFilter", "h_BER_Nvtx_Recommended_Flag_BadPFMuonFilter", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_BadPFMuonFilter_pass = new TH1F("h_BER_Nvtx_Recommended_Flag_BadPFMuonFilter_pass", "h_BER_Nvtx_Recommended_Flag_BadPFMuonFilter_pass", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_BadChargedCandidateFilter = new TH1F("h_BER_Nvtx_Recommended_Flag_BadChargedCandidateFilter", "h_BER_Nvtx_Recommended_Flag_BadChargedCandidateFilter", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_BadChargedCandidateFilter_pass = new TH1F("h_BER_Nvtx_Recommended_Flag_BadChargedCandidateFilter_pass", "h_BER_Nvtx_Recommended_Flag_BadChargedCandidateFilter_pass", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_eeBadScFilter = new TH1F("h_BER_Nvtx_Recommended_Flag_eeBadScFilter", "h_BER_Nvtx_Recommended_Flag_eeBadScFilter", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_eeBadScFilter_pass = new TH1F("h_BER_Nvtx_Recommended_Flag_eeBadScFilter_pass", "h_BER_Nvtx_Recommended_Flag_eeBadScFilter_pass", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_ecalBadCalibFilter = new TH1F("h_BER_Nvtx_Recommended_Flag_ecalBadCalibFilter", "h_BER_Nvtx_Recommended_Flag_ecalBadCalibFilter", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_ecalBadCalibFilter_pass = new TH1F("h_BER_Nvtx_Recommended_Flag_ecalBadCalibFilter_pass", "h_BER_Nvtx_Recommended_Flag_ecalBadCalibFilter_pass", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_ecalLaserCorrFilter = new TH1F("h_BER_Nvtx_Recommended_Flag_ecalLaserCorrFilter", "h_BER_Nvtx_Recommended_Flag_ecalLaserCorrFilter", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_ecalLaserCorrFilter_pass = new TH1F("h_BER_Nvtx_Recommended_Flag_ecalLaserCorrFilter_pass", "h_BER_Nvtx_Recommended_Flag_ecalLaserCorrFilter_pass", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_hfNoisyHitsFilter = new TH1F("h_BER_Nvtx_Recommended_Flag_hfNoisyHitsFilter", "h_BER_Nvtx_Recommended_Flag_hfNoisyHitsFilter", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_hfNoisyHitsFilter_pass = new TH1F("h_BER_Nvtx_Recommended_Flag_hfNoisyHitsFilter_pass", "h_BER_Nvtx_Recommended_Flag_hfNoisyHitsFilter_pass", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter = new TH1F("h_BER_Nvtx_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", "h_BER_Nvtx_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass = new TH1F("h_BER_Nvtx_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass", "h_BER_Nvtx_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass", 100, 0, 100);

    TH1F * h_BER_Nvtx_Recommended_PassBadPFMuonFilterDz_Update = new TH1F("h_BER_Nvtx_Recommended_PassBadPFMuonFilterDz_Update", "h_BER_Nvtx_Recommended_PassBadPFMuonFilterDz_Update", 100, 0, 100);
    TH1F * h_BER_Nvtx_Recommended_PassBadPFMuonFilterDz_Update_pass = new TH1F("h_BER_Nvtx_Recommended_PassBadPFMuonFilterDz_Update_pass", "h_BER_Nvtx_Recommended_PassBadPFMuonFilterDz_Update_pass", 100, 0, 100);


    TH1F * h_BER_Nvtx_GSTHF_All = new TH1F("h_BER_Nvtx_GSTHF_All", "h_BER_Nvtx_GSTHF_All", 100, 0, 100);
    TH1F * h_BER_Nvtx_BPFMF_All = new TH1F("h_BER_Nvtx_BPFMF_All", "h_BER_Nvtx_BPFMF_All", 100, 0, 100);
    TH1F * h_BER_Nvtx_BPFMFDz_All = new TH1F("h_BER_Nvtx_BPFMFDz_All", "h_BER_Nvtx_BPFMFDz_All", 100, 0, 100);
    TH1F * h_BER_Nvtx_BCCF_All = new TH1F("h_BER_Nvtx_BCCF_All", "h_BER_Nvtx_BCCF_All", 100, 0, 100);
    TH1F * h_BER_Nvtx_EBCF_All = new TH1F("h_BER_Nvtx_EBCF_All", "h_BER_Nvtx_EBCF_All", 100, 0, 100);
    TH1F * h_BER_Nvtx_HFNHF_All = new TH1F("h_BER_Nvtx_HFNHF_All", "h_BER_Nvtx_HFNHF_All", 100, 0, 100);
    
    TH1F * h_BER_Nvtx_GSTHF_All_Pass = new TH1F("h_BER_Nvtx_GSTHF_All_Pass", "h_BER_Nvtx_GSTHF_All_Pass", 100, 0, 100);
    TH1F * h_BER_Nvtx_BPFMF_All_Pass = new TH1F("h_BER_Nvtx_BPFMF_All_Pass", "h_BER_Nvtx_BPFMF_All_Pass", 100, 0, 100);
    TH1F * h_BER_Nvtx_BPFMFDz_All_Pass = new TH1F("h_BER_Nvtx_BPFMFDz_All_Pass", "h_BER_Nvtx_BPFMFDz_All_Pass", 100, 0, 100);
    TH1F * h_BER_Nvtx_BCCF_All_Pass = new TH1F("h_BER_Nvtx_BCCF_All_Pass", "h_BER_Nvtx_BCCF_All_Pass", 100, 0, 100);
    TH1F * h_BER_Nvtx_EBCF_All_Pass = new TH1F("h_BER_Nvtx_EBCF_All_Pass", "h_BER_Nvtx_EBCF_All_Pass", 100, 0, 100);
    TH1F * h_BER_Nvtx_HFNHF_All_Pass = new TH1F("h_BER_Nvtx_HFNHF_All_Pass", "h_BER_Nvtx_HFNHF_All_Pass", 100, 0, 100);
    
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    TH1F * h_BER_LeadJetPt = new TH1F("h_BER_LeadJetPt", "h_BER_LeadJetPt", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended = new TH1F("h_BER_LeadJetPt_Recommended", "h_BER_LeadJetPt_Recommended", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_goodVertices = new TH1F("h_BER_LeadJetPt_Recommended_Flag_goodVertices", "h_BER_LeadJetPt_Recommended_Flag_goodVertices", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_goodVertices_pass = new TH1F("h_BER_LeadJetPt_Recommended_Flag_goodVertices_pass", "h_BER_LeadJetPt_Recommended_Flag_goodVertices_pass", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_globalTightHalo2016Filter = new TH1F("h_BER_LeadJetPt_Recommended_Flag_globalTightHalo2016Filter", "h_BER_LeadJetPt_Recommended_Flag_globalTightHalo2016Filter", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_globalTightHalo2016Filter_pass = new TH1F("h_BER_LeadJetPt_Recommended_Flag_globalTightHalo2016Filter_pass", "h_BER_LeadJetPt_Recommended_Flag_globalTightHalo2016Filter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_globalSuperTightHalo2016Filter = new TH1F("h_BER_LeadJetPt_Recommended_Flag_globalSuperTightHalo2016Filter", "h_BER_LeadJetPt_Recommended_Flag_globalSuperTightHalo2016Filter", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_globalSuperTightHalo2016Filter_pass = new TH1F("h_BER_LeadJetPt_Recommended_Flag_globalSuperTightHalo2016Filter_pass", "h_BER_LeadJetPt_Recommended_Flag_globalSuperTightHalo2016Filter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_HBHENoiseFilter = new TH1F("h_BER_LeadJetPt_Recommended_Flag_HBHENoiseFilter", "h_BER_LeadJetPt_Recommended_Flag_HBHENoiseFilter", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_HBHENoiseFilter_pass = new TH1F("h_BER_LeadJetPt_Recommended_Flag_HBHENoiseFilter_pass", "h_BER_LeadJetPt_Recommended_Flag_HBHENoiseFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_HBHENoiseIsoFilter = new TH1F("h_BER_LeadJetPt_Recommended_Flag_HBHENoiseIsoFilter", "h_BER_LeadJetPt_Recommended_Flag_HBHENoiseIsoFilter", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_HBHENoiseIsoFilter_pass = new TH1F("h_BER_LeadJetPt_Recommended_Flag_HBHENoiseIsoFilter_pass", "h_BER_LeadJetPt_Recommended_Flag_HBHENoiseIsoFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter = new TH1F("h_BER_LeadJetPt_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", "h_BER_LeadJetPt_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass = new TH1F("h_BER_LeadJetPt_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass", "h_BER_LeadJetPt_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_BadPFMuonFilter = new TH1F("h_BER_LeadJetPt_Recommended_Flag_BadPFMuonFilter", "h_BER_LeadJetPt_Recommended_Flag_BadPFMuonFilter", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_BadPFMuonFilter_pass = new TH1F("h_BER_LeadJetPt_Recommended_Flag_BadPFMuonFilter_pass", "h_BER_LeadJetPt_Recommended_Flag_BadPFMuonFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_BadChargedCandidateFilter = new TH1F("h_BER_LeadJetPt_Recommended_Flag_BadChargedCandidateFilter", "h_BER_LeadJetPt_Recommended_Flag_BadChargedCandidateFilter", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_BadChargedCandidateFilter_pass = new TH1F("h_BER_LeadJetPt_Recommended_Flag_BadChargedCandidateFilter_pass", "h_BER_LeadJetPt_Recommended_Flag_BadChargedCandidateFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_eeBadScFilter = new TH1F("h_BER_LeadJetPt_Recommended_Flag_eeBadScFilter", "h_BER_LeadJetPt_Recommended_Flag_eeBadScFilter", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_eeBadScFilter_pass = new TH1F("h_BER_LeadJetPt_Recommended_Flag_eeBadScFilter_pass", "h_BER_LeadJetPt_Recommended_Flag_eeBadScFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_ecalBadCalibFilter = new TH1F("h_BER_LeadJetPt_Recommended_Flag_ecalBadCalibFilter", "h_BER_LeadJetPt_Recommended_Flag_ecalBadCalibFilter", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_ecalBadCalibFilter_pass = new TH1F("h_BER_LeadJetPt_Recommended_Flag_ecalBadCalibFilter_pass", "h_BER_LeadJetPt_Recommended_Flag_ecalBadCalibFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_ecalLaserCorrFilter = new TH1F("h_BER_LeadJetPt_Recommended_Flag_ecalLaserCorrFilter", "h_BER_LeadJetPt_Recommended_Flag_ecalLaserCorrFilter", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_ecalLaserCorrFilter_pass = new TH1F("h_BER_LeadJetPt_Recommended_Flag_ecalLaserCorrFilter_pass", "h_BER_LeadJetPt_Recommended_Flag_ecalLaserCorrFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_hfNoisyHitsFilter = new TH1F("h_BER_LeadJetPt_Recommended_Flag_hfNoisyHitsFilter", "h_BER_LeadJetPt_Recommended_Flag_hfNoisyHitsFilter", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_hfNoisyHitsFilter_pass = new TH1F("h_BER_LeadJetPt_Recommended_Flag_hfNoisyHitsFilter_pass", "h_BER_LeadJetPt_Recommended_Flag_hfNoisyHitsFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter = new TH1F("h_BER_LeadJetPt_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", "h_BER_LeadJetPt_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass = new TH1F("h_BER_LeadJetPt_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass", "h_BER_LeadJetPt_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_PassBadPFMuonFilterDz_Update = new TH1F("h_BER_LeadJetPt_Recommended_PassBadPFMuonFilterDz_Update", "h_BER_LeadJetPt_Recommended_PassBadPFMuonFilterDz_Update", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_Recommended_PassBadPFMuonFilterDz_Update_pass = new TH1F("h_BER_LeadJetPt_Recommended_PassBadPFMuonFilterDz_Update_pass", "h_BER_LeadJetPt_Recommended_PassBadPFMuonFilterDz_Update_pass", 200, 0, 1000);

    TH1F * h_BER_LeadJetPt_GSTHF_All = new TH1F("h_BER_LeadJetPt_GSTHF_All", "h_BER_LeadJetPt_GSTHF_All", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_BPFMF_All = new TH1F("h_BER_LeadJetPt_BPFMF_All", "h_BER_LeadJetPt_BPFMF_All", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_BPFMFDz_All = new TH1F("h_BER_LeadJetPt_BPFMFDz_All", "h_BER_LeadJetPt_BPFMFDz_All", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_BCCF_All = new TH1F("h_BER_LeadJetPt_BCCF_All", "h_BER_LeadJetPt_BCCF_All", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_EBCF_All = new TH1F("h_BER_LeadJetPt_EBCF_All", "h_BER_LeadJetPt_EBCF_All", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_HFNHF_All = new TH1F("h_BER_LeadJetPt_HFNHF_All", "h_BER_LeadJetPt_HFNHF_All", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_GSTHF_All_Pass = new TH1F("h_BER_LeadJetPt_GSTHF_All_Pass", "h_BER_LeadJetPt_GSTHF_All_Pass", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_BPFMF_All_Pass = new TH1F("h_BER_LeadJetPt_BPFMF_All_Pass", "h_BER_LeadJetPt_BPFMF_All_Pass", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_BPFMFDz_All_Pass = new TH1F("h_BER_LeadJetPt_BPFMFDz_All_Pass", "h_BER_LeadJetPt_BPFMFDz_All_Pass", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_BCCF_All_Pass = new TH1F("h_BER_LeadJetPt_BCCF_All_Pass", "h_BER_LeadJetPt_BCCF_All_Pass", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_EBCF_All_Pass = new TH1F("h_BER_LeadJetPt_EBCF_All_Pass", "h_BER_LeadJetPt_EBCF_All_Pass", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_HFNHF_All_Pass = new TH1F("h_BER_LeadJetPt_HFNHF_All_Pass", "h_BER_LeadJetPt_HFNHF_All_Pass", 200, 0, 1000);
    
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    TH1F * h_BER_LeadJetPhi = new TH1F("h_BER_LeadJetPhi", "h_BER_LeadJetPhi", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended = new TH1F("h_BER_LeadJetPhi_Recommended", "h_BER_LeadJetPhi_Recommended", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_goodVertices = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_goodVertices", "h_BER_LeadJetPhi_Recommended_Flag_goodVertices", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_goodVertices_pass = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_goodVertices_pass", "h_BER_LeadJetPhi_Recommended_Flag_goodVertices_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_globalTightHalo2016Filter = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_globalTightHalo2016Filter", "h_BER_LeadJetPhi_Recommended_Flag_globalTightHalo2016Filter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_globalTightHalo2016Filter_pass = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_globalTightHalo2016Filter_pass", "h_BER_LeadJetPhi_Recommended_Flag_globalTightHalo2016Filter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_globalSuperTightHalo2016Filter = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_globalSuperTightHalo2016Filter", "h_BER_LeadJetPhi_Recommended_Flag_globalSuperTightHalo2016Filter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_globalSuperTightHalo2016Filter_pass = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_globalSuperTightHalo2016Filter_pass", "h_BER_LeadJetPhi_Recommended_Flag_globalSuperTightHalo2016Filter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_HBHENoiseFilter = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_HBHENoiseFilter", "h_BER_LeadJetPhi_Recommended_Flag_HBHENoiseFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_HBHENoiseFilter_pass = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_HBHENoiseFilter_pass", "h_BER_LeadJetPhi_Recommended_Flag_HBHENoiseFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_HBHENoiseIsoFilter = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_HBHENoiseIsoFilter", "h_BER_LeadJetPhi_Recommended_Flag_HBHENoiseIsoFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_HBHENoiseIsoFilter_pass = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_HBHENoiseIsoFilter_pass", "h_BER_LeadJetPhi_Recommended_Flag_HBHENoiseIsoFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", "h_BER_LeadJetPhi_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass", "h_BER_LeadJetPhi_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_BadPFMuonFilter = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_BadPFMuonFilter", "h_BER_LeadJetPhi_Recommended_Flag_BadPFMuonFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_BadPFMuonFilter_pass = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_BadPFMuonFilter_pass", "h_BER_LeadJetPhi_Recommended_Flag_BadPFMuonFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_BadChargedCandidateFilter = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_BadChargedCandidateFilter", "h_BER_LeadJetPhi_Recommended_Flag_BadChargedCandidateFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_BadChargedCandidateFilter_pass = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_BadChargedCandidateFilter_pass", "h_BER_LeadJetPhi_Recommended_Flag_BadChargedCandidateFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_eeBadScFilter = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_eeBadScFilter", "h_BER_LeadJetPhi_Recommended_Flag_eeBadScFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_eeBadScFilter_pass = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_eeBadScFilter_pass", "h_BER_LeadJetPhi_Recommended_Flag_eeBadScFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_ecalBadCalibFilter = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_ecalBadCalibFilter", "h_BER_LeadJetPhi_Recommended_Flag_ecalBadCalibFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_ecalBadCalibFilter_pass = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_ecalBadCalibFilter_pass", "h_BER_LeadJetPhi_Recommended_Flag_ecalBadCalibFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_ecalLaserCorrFilter = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_ecalLaserCorrFilter", "h_BER_LeadJetPhi_Recommended_Flag_ecalLaserCorrFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_ecalLaserCorrFilter_pass = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_ecalLaserCorrFilter_pass", "h_BER_LeadJetPhi_Recommended_Flag_ecalLaserCorrFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_hfNoisyHitsFilter = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_hfNoisyHitsFilter", "h_BER_LeadJetPhi_Recommended_Flag_hfNoisyHitsFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_hfNoisyHitsFilter_pass = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_hfNoisyHitsFilter_pass", "h_BER_LeadJetPhi_Recommended_Flag_hfNoisyHitsFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", "h_BER_LeadJetPhi_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass = new TH1F("h_BER_LeadJetPhi_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass", "h_BER_LeadJetPhi_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_PassBadPFMuonFilterDz_Update = new TH1F("h_BER_LeadJetPhi_Recommended_PassBadPFMuonFilterDz_Update", "h_BER_LeadJetPhi_Recommended_PassBadPFMuonFilterDz_Update", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_Recommended_PassBadPFMuonFilterDz_Update_pass = new TH1F("h_BER_LeadJetPhi_Recommended_PassBadPFMuonFilterDz_Update_pass", "h_BER_LeadJetPhi_Recommended_PassBadPFMuonFilterDz_Update_pass", 64, -3.2, 3.2);

    TH1F * h_BER_LeadJetPhi_GSTHF_All = new TH1F("h_BER_LeadJetPhi_GSTHF_All", "h_BER_LeadJetPhi_GSTHF_All", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_BPFMF_All = new TH1F("h_BER_LeadJetPhi_BPFMF_All", "h_BER_LeadJetPhi_BPFMF_All", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_BPFMFDz_All = new TH1F("h_BER_LeadJetPhi_BPFMFDz_All", "h_BER_LeadJetPhi_BPFMFDz_All", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_BCCF_All = new TH1F("h_BER_LeadJetPhi_BCCF_All", "h_BER_LeadJetPhi_BCCF_All", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_EBCF_All = new TH1F("h_BER_LeadJetPhi_EBCF_All", "h_BER_LeadJetPhi_EBCF_All", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_HFNHF_All = new TH1F("h_BER_LeadJetPhi_HFNHF_All", "h_BER_LeadJetPhi_HFNHF_All", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_GSTHF_All_Pass = new TH1F("h_BER_LeadJetPhi_GSTHF_All_Pass", "h_BER_LeadJetPhi_GSTHF_All_Pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_BPFMF_All_Pass = new TH1F("h_BER_LeadJetPhi_BPFMF_All_Pass", "h_BER_LeadJetPhi_BPFMF_All_Pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_BPFMFDz_All_Pass = new TH1F("h_BER_LeadJetPhi_BPFMFDz_All_Pass", "h_BER_LeadJetPhi_BPFMFDz_All_Pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_BCCF_All_Pass = new TH1F("h_BER_LeadJetPhi_BCCF_All_Pass", "h_BER_LeadJetPhi_BCCF_All_Pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_EBCF_All_Pass = new TH1F("h_BER_LeadJetPhi_EBCF_All_Pass", "h_BER_LeadJetPhi_EBCF_All_Pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_HFNHF_All_Pass = new TH1F("h_BER_LeadJetPhi_HFNHF_All_Pass", "h_BER_LeadJetPhi_HFNHF_All_Pass", 64, -3.2, 3.2);

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    TH2F * h_BER_LeadJetEtaPhi = new TH2F("h_BER_LeadJetEtaPhi", "h_BER_LeadJetEtaPhi", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_Recommended = new TH2F("h_BER_LeadJetEtaPhi_Recommended", "h_BER_LeadJetEtaPhi_Recommended", 64, -3.2, 3.2, 100, -5., 5.);

    TH2F * h_BER_LeadJetEtaPhi_GSTHF = new TH2F("h_BER_LeadJetEtaPhi_GSTHF", "h_BER_LeadJetEtaPhi_GSTHF", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_BPFMF = new TH2F("h_BER_LeadJetEtaPhi_BPFMF", "h_BER_LeadJetEtaPhi_BPFMF", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_BPFMFDz = new TH2F("h_BER_LeadJetEtaPhi_BPFMFDz", "h_BER_LeadJetEtaPhi_BPFMFDz", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_EBCF = new TH2F("h_BER_LeadJetEtaPhi_EBCF", "h_BER_LeadJetEtaPhi_EBCF", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_HFNHF = new TH2F("h_BER_LeadJetEtaPhi_HFNHF", "h_BER_LeadJetEtaPhi_HFNHF", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_GVF = new TH2F("h_BER_LeadJetEtaPhi_GVF", "h_BER_LeadJetEtaPhi_GVF", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_EDCTPF = new TH2F("h_BER_LeadJetEtaPhi_EDCTPF", "h_BER_LeadJetEtaPhi_EDCTPF", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_EBSNF = new TH2F("h_BER_LeadJetEtaPhi_EBSNF", "h_BER_LeadJetEtaPhi_EBSNF", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_EDCBEF = new TH2F("h_BER_LeadJetEtaPhi_EDCBEF", "h_BER_LeadJetEtaPhi_EDCBEF", 64, -3.2, 3.2, 100, -5., 5.);

    TH2F * h_BER_LeadJetEtaPhi_GSTHF_PassThisFilter = new TH2F("h_BER_LeadJetEtaPhi_GSTHF_PassThisFilter", "h_BER_LeadJetEtaPhi_GSTHF_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_BPFMF_PassThisFilter = new TH2F("h_BER_LeadJetEtaPhi_BPFMF_PassThisFilter", "h_BER_LeadJetEtaPhi_BPFMF_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_BPFMFDz_PassThisFilter = new TH2F("h_BER_LeadJetEtaPhi_BPFMFDz_PassThisFilter", "h_BER_LeadJetEtaPhi_BPFMFDz_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_EBCF_PassThisFilter = new TH2F("h_BER_LeadJetEtaPhi_EBCF_PassThisFilter", "h_BER_LeadJetEtaPhi_EBCF_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_HFNHF_PassThisFilter = new TH2F("h_BER_LeadJetEtaPhi_HFNHF_PassThisFilter", "h_BER_LeadJetEtaPhi_HFNHF_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_GVF_PassThisFilter = new TH2F("h_BER_LeadJetEtaPhi_GVF_PassThisFilter", "h_BER_LeadJetEtaPhi_GVF_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_EDCTPF_PassThisFilter = new TH2F("h_BER_LeadJetEtaPhi_EDCTPF_PassThisFilter", "h_BER_LeadJetEtaPhi_EDCTPF_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_EBSNF_PassThisFilter = new TH2F("h_BER_LeadJetEtaPhi_EBSNF_PassThisFilter", "h_BER_LeadJetEtaPhi_EBSNF_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_EDCBEF_PassThisFilter = new TH2F("h_BER_LeadJetEtaPhi_EDCBEF_PassThisFilter", "h_BER_LeadJetEtaPhi_EDCBEF_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);

    TH2F * h_BER_LeadJetEtaPhi_GSTHF_PassAllOtherFilters = new TH2F("h_BER_LeadJetEtaPhi_GSTHF_PassAllOtherFilters", "h_BER_LeadJetEtaPhi_GSTHF_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_BPFMF_PassAllOtherFilters = new TH2F("h_BER_LeadJetEtaPhi_BPFMF_PassAllOtherFilters", "h_BER_LeadJetEtaPhi_BPFMF_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_BPFMFDz_PassAllOtherFilters = new TH2F("h_BER_LeadJetEtaPhi_BPFMFDz_PassAllOtherFilters", "h_BER_LeadJetEtaPhi_BPFMFDz_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_EBCF_PassAllOtherFilters = new TH2F("h_BER_LeadJetEtaPhi_EBCF_PassAllOtherFilters", "h_BER_LeadJetEtaPhi_EBCF_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_HFNHF_PassAllOtherFilters = new TH2F("h_BER_LeadJetEtaPhi_HFNHF_PassAllOtherFilters", "h_BER_LeadJetEtaPhi_HFNHF_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_GVF_PassAllOtherFilters = new TH2F("h_BER_LeadJetEtaPhi_GVF_PassAllOtherFilters", "h_BER_LeadJetEtaPhi_GVF_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_EDCTPF_PassAllOtherFilters = new TH2F("h_BER_LeadJetEtaPhi_EDCTPF_PassAllOtherFilters", "h_BER_LeadJetEtaPhi_EDCTPF_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_EBSNF_PassAllOtherFilters = new TH2F("h_BER_LeadJetEtaPhi_EBSNF_PassAllOtherFilters", "h_BER_LeadJetEtaPhi_EBSNF_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_EDCBEF_PassAllOtherFilters = new TH2F("h_BER_LeadJetEtaPhi_EDCBEF_PassAllOtherFilters", "h_BER_LeadJetEtaPhi_EDCBEF_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);

    TH2F * h_BER_LeadJetEtaPhi_GSTHF_PassAllFilters = new TH2F("h_BER_LeadJetEtaPhi_GSTHF_PassAllFilters", "h_BER_LeadJetEtaPhi_GSTHF_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_BPFMF_PassAllFilters = new TH2F("h_BER_LeadJetEtaPhi_BPFMF_PassAllFilters", "h_BER_LeadJetEtaPhi_BPFMF_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_BPFMFDz_PassAllFilters = new TH2F("h_BER_LeadJetEtaPhi_BPFMFDz_PassAllFilters", "h_BER_LeadJetEtaPhi_BPFMFDz_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_EBCF_PassAllFilters = new TH2F("h_BER_LeadJetEtaPhi_EBCF_PassAllFilters", "h_BER_LeadJetEtaPhi_EBCF_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_HFNHF_PassAllFilters = new TH2F("h_BER_LeadJetEtaPhi_HFNHF_PassAllFilters", "h_BER_LeadJetEtaPhi_HFNHF_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_GVF_PassAllFilters = new TH2F("h_BER_LeadJetEtaPhi_GVF_PassAllFilters", "h_BER_LeadJetEtaPhi_GVF_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);

      TH2F * h_BER_LeadJetEtaPhi_PassAllFilters = new TH2F("h_BER_LeadJetEtaPhi_PassAllFilters", "h_BER_LeadJetEtaPhi_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_EDCTPF_PassAllFilters = new TH2F("h_BER_LeadJetEtaPhi_EDCTPF_PassAllFilters", "h_BER_LeadJetEtaPhi_EDCTPF_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_EBSNF_PassAllFilters = new TH2F("h_BER_LeadJetEtaPhi_EBSNF_PassAllFilters", "h_BER_LeadJetEtaPhi_EBSNF_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_EDCBEF_PassAllFilters = new TH2F("h_BER_LeadJetEtaPhi_EDCBEF_PassAllFilters", "h_BER_LeadJetEtaPhi_EDCBEF_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);
   
    TH2F * h_BER_HFJetEtaPhi_HFNHF = new TH2F("h_BER_HFJetEtaPhi_HFNHF", "h_BER_HFJetEtaPhi_HFNHF", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_HFJetEtaPhi_HFNHF_PassThisFilter = new TH2F("h_BER_HFJetEtaPhi_HFNHF_PassThisFilter", "h_BER_HFJetEtaPhi_HFNHF_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_HFJetEtaPhi_HFNHF_PassAllOtherFilters = new TH2F("h_BER_HFJetEtaPhi_HFNHF_PassAllOtherFilters", "h_BER_HFJetEtaPhi_HFNHF_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_HFJetEtaPhi_HFNHF_PassAllFilters = new TH2F("h_BER_HFJetEtaPhi_HFNHF_PassAllFilters", "h_BER_HFJetEtaPhi_HFNHF_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);
    

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    TH1F * h_BER_LeadMuonPt = new TH1F("h_BER_LeadMuonPt", "h_BER_LeadMuonPt", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended = new TH1F("h_BER_LeadMuonPt_Recommended", "h_BER_LeadMuonPt_Recommended", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_goodVertices = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_goodVertices", "h_BER_LeadMuonPt_Recommended_Flag_goodVertices", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_goodVertices_pass = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_goodVertices_pass", "h_BER_LeadMuonPt_Recommended_Flag_goodVertices_pass", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_globalTightHalo2016Filter = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_globalTightHalo2016Filter", "h_BER_LeadMuonPt_Recommended_Flag_globalTightHalo2016Filter", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_globalTightHalo2016Filter_pass = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_globalTightHalo2016Filter_pass", "h_BER_LeadMuonPt_Recommended_Flag_globalTightHalo2016Filter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_globalSuperTightHalo2016Filter = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_globalSuperTightHalo2016Filter", "h_BER_LeadMuonPt_Recommended_Flag_globalSuperTightHalo2016Filter", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_globalSuperTightHalo2016Filter_pass = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_globalSuperTightHalo2016Filter_pass", "h_BER_LeadMuonPt_Recommended_Flag_globalSuperTightHalo2016Filter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_HBHENoiseFilter = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_HBHENoiseFilter", "h_BER_LeadMuonPt_Recommended_Flag_HBHENoiseFilter", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_HBHENoiseFilter_pass = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_HBHENoiseFilter_pass", "h_BER_LeadMuonPt_Recommended_Flag_HBHENoiseFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_HBHENoiseIsoFilter = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_HBHENoiseIsoFilter", "h_BER_LeadMuonPt_Recommended_Flag_HBHENoiseIsoFilter", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_HBHENoiseIsoFilter_pass = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_HBHENoiseIsoFilter_pass", "h_BER_LeadMuonPt_Recommended_Flag_HBHENoiseIsoFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", "h_BER_LeadMuonPt_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass", "h_BER_LeadMuonPt_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_BadPFMuonFilter = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_BadPFMuonFilter", "h_BER_LeadMuonPt_Recommended_Flag_BadPFMuonFilter", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_BadPFMuonFilter_pass = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_BadPFMuonFilter_pass", "h_BER_LeadMuonPt_Recommended_Flag_BadPFMuonFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_BadChargedCandidateFilter = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_BadChargedCandidateFilter", "h_BER_LeadMuonPt_Recommended_Flag_BadChargedCandidateFilter", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_BadChargedCandidateFilter_pass = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_BadChargedCandidateFilter_pass", "h_BER_LeadMuonPt_Recommended_Flag_BadChargedCandidateFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_eeBadScFilter = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_eeBadScFilter", "h_BER_LeadMuonPt_Recommended_Flag_eeBadScFilter", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_eeBadScFilter_pass = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_eeBadScFilter_pass", "h_BER_LeadMuonPt_Recommended_Flag_eeBadScFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_ecalBadCalibFilter = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_ecalBadCalibFilter", "h_BER_LeadMuonPt_Recommended_Flag_ecalBadCalibFilter", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_ecalBadCalibFilter_pass = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_ecalBadCalibFilter_pass", "h_BER_LeadMuonPt_Recommended_Flag_ecalBadCalibFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_ecalLaserCorrFilter = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_ecalLaserCorrFilter", "h_BER_LeadMuonPt_Recommended_Flag_ecalLaserCorrFilter", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_ecalLaserCorrFilter_pass = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_ecalLaserCorrFilter_pass", "h_BER_LeadMuonPt_Recommended_Flag_ecalLaserCorrFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_hfNoisyHitsFilter = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_hfNoisyHitsFilter", "h_BER_LeadMuonPt_Recommended_Flag_hfNoisyHitsFilter", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_hfNoisyHitsFilter_pass = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_hfNoisyHitsFilter_pass", "h_BER_LeadMuonPt_Recommended_Flag_hfNoisyHitsFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", "h_BER_LeadMuonPt_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass = new TH1F("h_BER_LeadMuonPt_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass", "h_BER_LeadMuonPt_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_PassBadPFMuonFilterDz_Update = new TH1F("h_BER_LeadMuonPt_Recommended_PassBadPFMuonFilterDz_Update", "h_BER_LeadMuonPt_Recommended_PassBadPFMuonFilterDz_Update", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_Recommended_PassBadPFMuonFilterDz_Update_pass = new TH1F("h_BER_LeadMuonPt_Recommended_PassBadPFMuonFilterDz_Update_pass", "h_BER_LeadMuonPt_Recommended_PassBadPFMuonFilterDz_Update_pass", 200, 0, 1000);

    TH1F * h_BER_LeadMuonPt_GSTHF_All = new TH1F("h_BER_LeadMuonPt_GSTHF_All", "h_BER_LeadMuonPt_GSTHF_All", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_BPFMF_All = new TH1F("h_BER_LeadMuonPt_BPFMF_All", "h_BER_LeadMuonPt_BPFMF_All", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_BPFMFDz_All = new TH1F("h_BER_LeadMuonPt_BPFMFDz_All", "h_BER_LeadMuonPt_BPFMFDz_All", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_BCCF_All = new TH1F("h_BER_LeadMuonPt_BCCF_All", "h_BER_LeadMuonPt_BCCF_All", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_EBCF_All = new TH1F("h_BER_LeadMuonPt_EBCF_All", "h_BER_LeadMuonPt_EBCF_All", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_HFNHF_All = new TH1F("h_BER_LeadMuonPt_HFNHF_All", "h_BER_LeadMuonPt_HFNHF_All", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_GSTHF_All_Pass = new TH1F("h_BER_LeadMuonPt_GSTHF_All_Pass", "h_BER_LeadMuonPt_GSTHF_All_Pass", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_BPFMF_All_Pass = new TH1F("h_BER_LeadMuonPt_BPFMF_All_Pass", "h_BER_LeadMuonPt_BPFMF_All_Pass", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_BPFMFDz_All_Pass = new TH1F("h_BER_LeadMuonPt_BPFMFDz_All_Pass", "h_BER_LeadMuonPt_BPFMFDz_All_Pass", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_BCCF_All_Pass = new TH1F("h_BER_LeadMuonPt_BCCF_All_Pass", "h_BER_LeadMuonPt_BCCF_All_Pass", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_EBCF_All_Pass = new TH1F("h_BER_LeadMuonPt_EBCF_All_Pass", "h_BER_LeadMuonPt_EBCF_All_Pass", 200, 0, 1000);
    TH1F * h_BER_LeadMuonPt_HFNHF_All_Pass = new TH1F("h_BER_LeadMuonPt_HFNHF_All_Pass", "h_BER_LeadMuonPt_HFNHF_All_Pass", 200, 0, 1000);
    
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    TH1F * h_BER_LeadMuonPhi = new TH1F("h_BER_LeadMuonPhi", "h_BER_LeadMuonPhi", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuoneta = new TH1F("h_BER_LeadMuoneta", "h_BER_LeadMuoneta", 100, -5, 5);
    TH1F * h_BER_LeadMuonPhi_Recommended = new TH1F("h_BER_LeadMuonPhi_Recommended", "h_BER_LeadMuonPhi_Recommended", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_goodVertices = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_goodVertices", "h_BER_LeadMuonPhi_Recommended_Flag_goodVertices", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_goodVertices_pass = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_goodVertices_pass", "h_BER_LeadMuonPhi_Recommended_Flag_goodVertices_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_globalTightHalo2016Filter = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_globalTightHalo2016Filter", "h_BER_LeadMuonPhi_Recommended_Flag_globalTightHalo2016Filter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_globalTightHalo2016Filter_pass = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_globalTightHalo2016Filter_pass", "h_BER_LeadMuonPhi_Recommended_Flag_globalTightHalo2016Filter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_globalSuperTightHalo2016Filter = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_globalSuperTightHalo2016Filter", "h_BER_LeadMuonPhi_Recommended_Flag_globalSuperTightHalo2016Filter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_globalSuperTightHalo2016Filter_pass = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_globalSuperTightHalo2016Filter_pass", "h_BER_LeadMuonPhi_Recommended_Flag_globalSuperTightHalo2016Filter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_HBHENoiseFilter = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_HBHENoiseFilter", "h_BER_LeadMuonPhi_Recommended_Flag_HBHENoiseFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_HBHENoiseFilter_pass = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_HBHENoiseFilter_pass", "h_BER_LeadMuonPhi_Recommended_Flag_HBHENoiseFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_HBHENoiseIsoFilter = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_HBHENoiseIsoFilter", "h_BER_LeadMuonPhi_Recommended_Flag_HBHENoiseIsoFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_HBHENoiseIsoFilter_pass = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_HBHENoiseIsoFilter_pass", "h_BER_LeadMuonPhi_Recommended_Flag_HBHENoiseIsoFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", "h_BER_LeadMuonPhi_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass", "h_BER_LeadMuonPhi_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_BadPFMuonFilter = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_BadPFMuonFilter", "h_BER_LeadMuonPhi_Recommended_Flag_BadPFMuonFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_BadPFMuonFilter_pass = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_BadPFMuonFilter_pass", "h_BER_LeadMuonPhi_Recommended_Flag_BadPFMuonFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_BadChargedCandidateFilter = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_BadChargedCandidateFilter", "h_BER_LeadMuonPhi_Recommended_Flag_BadChargedCandidateFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_BadChargedCandidateFilter_pass = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_BadChargedCandidateFilter_pass", "h_BER_LeadMuonPhi_Recommended_Flag_BadChargedCandidateFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_eeBadScFilter = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_eeBadScFilter", "h_BER_LeadMuonPhi_Recommended_Flag_eeBadScFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_eeBadScFilter_pass = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_eeBadScFilter_pass", "h_BER_LeadMuonPhi_Recommended_Flag_eeBadScFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_ecalBadCalibFilter = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_ecalBadCalibFilter", "h_BER_LeadMuonPhi_Recommended_Flag_ecalBadCalibFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_ecalBadCalibFilter_pass = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_ecalBadCalibFilter_pass", "h_BER_LeadMuonPhi_Recommended_Flag_ecalBadCalibFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_ecalLaserCorrFilter = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_ecalLaserCorrFilter", "h_BER_LeadMuonPhi_Recommended_Flag_ecalLaserCorrFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_ecalLaserCorrFilter_pass = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_ecalLaserCorrFilter_pass", "h_BER_LeadMuonPhi_Recommended_Flag_ecalLaserCorrFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_hfNoisyHitsFilter = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_hfNoisyHitsFilter", "h_BER_LeadMuonPhi_Recommended_Flag_hfNoisyHitsFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_hfNoisyHitsFilter_pass = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_hfNoisyHitsFilter_pass", "h_BER_LeadMuonPhi_Recommended_Flag_hfNoisyHitsFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", "h_BER_LeadMuonPhi_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass = new TH1F("h_BER_LeadMuonPhi_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass", "h_BER_LeadMuonPhi_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_PassBadPFMuonFilterDz_Update = new TH1F("h_BER_LeadMuonPhi_Recommended_PassBadPFMuonFilterDz_Update", "h_BER_LeadMuonPhi_Recommended_PassBadPFMuonFilterDz_Update", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_Recommended_PassBadPFMuonFilterDz_Update_pass = new TH1F("h_BER_LeadMuonPhi_Recommended_PassBadPFMuonFilterDz_Update_pass", "h_BER_LeadMuonPhi_Recommended_PassBadPFMuonFilterDz_Update_pass", 64, -3.2, 3.2);

    TH1F * h_BER_LeadMuonPhi_GSTHF_All = new TH1F("h_BER_LeadMuonPhi_GSTHF_All", "h_BER_LeadMuonPhi_GSTHF_All", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_BPFMF_All = new TH1F("h_BER_LeadMuonPhi_BPFMF_All", "h_BER_LeadMuonPhi_BPFMF_All", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_BPFMFDz_All = new TH1F("h_BER_LeadMuonPhi_BPFMFDz_All", "h_BER_LeadMuonPhi_BPFMFDz_All", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_BCCF_All = new TH1F("h_BER_LeadMuonPhi_BCCF_All", "h_BER_LeadMuonPhi_BCCF_All", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_EBCF_All = new TH1F("h_BER_LeadMuonPhi_EBCF_All", "h_BER_LeadMuonPhi_EBCF_All", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_HFNHF_All = new TH1F("h_BER_LeadMuonPhi_HFNHF_All", "h_BER_LeadMuonPhi_HFNHF_All", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_GSTHF_All_Pass = new TH1F("h_BER_LeadMuonPhi_GSTHF_All_Pass", "h_BER_LeadMuonPhi_GSTHF_All_Pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_BPFMF_All_Pass = new TH1F("h_BER_LeadMuonPhi_BPFMF_All_Pass", "h_BER_LeadMuonPhi_BPFMF_All_Pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_BPFMFDz_All_Pass = new TH1F("h_BER_LeadMuonPhi_BPFMFDz_All_Pass", "h_BER_LeadMuonPhi_BPFMFDz_All_Pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_BCCF_All_Pass = new TH1F("h_BER_LeadMuonPhi_BCCF_All_Pass", "h_BER_LeadMuonPhi_BCCF_All_Pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_EBCF_All_Pass = new TH1F("h_BER_LeadMuonPhi_EBCF_All_Pass", "h_BER_LeadMuonPhi_EBCF_All_Pass", 64, -3.2, 3.2);
    TH1F * h_BER_LeadMuonPhi_HFNHF_All_Pass = new TH1F("h_BER_LeadMuonPhi_HFNHF_All_Pass", "h_BER_LeadMuonPhi_HFNHF_All_Pass", 64, -3.2, 3.2);
    
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


    TH2F * h_BER_LeadMuonEtaPhi = new TH2F("h_BER_LeadMuonEtaPhi", "h_BER_LeadMuonEtaPhi", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_Recommended = new TH2F("h_BER_LeadMuonEtaPhi_Recommended", "h_BER_LeadMuonEtaPhi_Recommended", 64, -3.2, 3.2, 100, -5., 5.);

    TH2F * h_BER_LeadMuonEtaPhi_GSTHF = new TH2F("h_BER_LeadMuonEtaPhi_GSTHF", "h_BER_LeadMuonEtaPhi_GSTHF", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_BPFMF = new TH2F("h_BER_LeadMuonEtaPhi_BPFMF", "h_BER_LeadMuonEtaPhi_BPFMF", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_BPFMFDz = new TH2F("h_BER_LeadMuonEtaPhi_BPFMFDz", "h_BER_LeadMuonEtaPhi_BPFMFDz", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_EBCF = new TH2F("h_BER_LeadMuonEtaPhi_EBCF", "h_BER_LeadMuonEtaPhi_EBCF", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_HFNHF = new TH2F("h_BER_LeadMuonEtaPhi_HFNHF", "h_BER_LeadMuonEtaPhi_HFNHF", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_GVF = new TH2F("h_BER_LeadMuonEtaPhi_GVF", "h_BER_LeadMuonEtaPhi_GVF", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_EDCTPF = new TH2F("h_BER_LeadMuonEtaPhi_EDCTPF", "h_BER_LeadMuonEtaPhi_EDCTPF", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_EBSNF = new TH2F("h_BER_LeadMuonEtaPhi_EBSNF", "h_BER_LeadMuonEtaPhi_EBSNF", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_EDCBEF = new TH2F("h_BER_LeadMuonEtaPhi_EDCBEF", "h_BER_LeadMuonEtaPhi_EDCBEF", 64, -3.2, 3.2, 100, -5., 5.);

    TH2F * h_BER_LeadMuonEtaPhi_GSTHF_PassThisFilter = new TH2F("h_BER_LeadMuonEtaPhi_GSTHF_PassThisFilter", "h_BER_LeadMuonEtaPhi_GSTHF_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_BPFMF_PassThisFilter = new TH2F("h_BER_LeadMuonEtaPhi_BPFMF_PassThisFilter", "h_BER_LeadMuonEtaPhi_BPFMF_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_BPFMFDz_PassThisFilter = new TH2F("h_BER_LeadMuonEtaPhi_BPFMFDz_PassThisFilter", "h_BER_LeadMuonEtaPhi_BPFMFDz_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_EBCF_PassThisFilter = new TH2F("h_BER_LeadMuonEtaPhi_EBCF_PassThisFilter", "h_BER_LeadMuonEtaPhi_EBCF_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_HFNHF_PassThisFilter = new TH2F("h_BER_LeadMuonEtaPhi_HFNHF_PassThisFilter", "h_BER_LeadMuonEtaPhi_HFNHF_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_GVF_PassThisFilter = new TH2F("h_BER_LeadMuonEtaPhi_GVF_PassThisFilter", "h_BER_LeadMuonEtaPhi_GVF_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_EDCTPF_PassThisFilter = new TH2F("h_BER_LeadMuonEtaPhi_EDCTPF_PassThisFilter", "h_BER_LeadMuonEtaPhi_EDCTPF_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_EBSNF_PassThisFilter = new TH2F("h_BER_LeadMuonEtaPhi_EBSNF_PassThisFilter", "h_BER_LeadMuonEtaPhi_EBSNF_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_EDCBEF_PassThisFilter = new TH2F("h_BER_LeadMuonEtaPhi_EDCBEF_PassThisFilter", "h_BER_LeadMuonEtaPhi_EDCBEF_PassThisFilter", 64, -3.2, 3.2, 100, -5., 5.);

    TH2F * h_BER_LeadMuonEtaPhi_GSTHF_PassAllOtherFilters = new TH2F("h_BER_LeadMuonEtaPhi_GSTHF_PassAllOtherFilters", "h_BER_LeadMuonEtaPhi_GSTHF_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_BPFMF_PassAllOtherFilters = new TH2F("h_BER_LeadMuonEtaPhi_BPFMF_PassAllOtherFilters", "h_BER_LeadMuonEtaPhi_BPFMF_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_BPFMFDz_PassAllOtherFilters = new TH2F("h_BER_LeadMuonEtaPhi_BPFMFDz_PassAllOtherFilters", "h_BER_LeadMuonEtaPhi_BPFMFDz_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_EBCF_PassAllOtherFilters = new TH2F("h_BER_LeadMuonEtaPhi_EBCF_PassAllOtherFilters", "h_BER_LeadMuonEtaPhi_EBCF_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_HFNHF_PassAllOtherFilters = new TH2F("h_BER_LeadMuonEtaPhi_HFNHF_PassAllOtherFilters", "h_BER_LeadMuonEtaPhi_HFNHF_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_GVF_PassAllOtherFilters = new TH2F("h_BER_LeadMuonEtaPhi_GVF_PassAllOtherFilters", "h_BER_LeadMuonEtaPhi_GVF_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_EDCTPF_PassAllOtherFilters = new TH2F("h_BER_LeadMuonEtaPhi_EDCTPF_PassAllOtherFilters", "h_BER_LeadMuonEtaPhi_EDCTPF_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_EBSNF_PassAllOtherFilters = new TH2F("h_BER_LeadMuonEtaPhi_EBSNF_PassAllOtherFilters", "h_BER_LeadMuonEtaPhi_EBSNF_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_EDCBEF_PassAllOtherFilters = new TH2F("h_BER_LeadMuonEtaPhi_EDCBEF_PassAllOtherFilters", "h_BER_LeadMuonEtaPhi_EDCBEF_PassAllOtherFilters", 64, -3.2, 3.2, 100, -5., 5.);

    TH2F * h_BER_LeadMuonEtaPhi_GSTHF_PassAllFilters = new TH2F("h_BER_LeadMuonEtaPhi_GSTHF_PassAllFilters", "h_BER_LeadMuonEtaPhi_GSTHF_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_BPFMF_PassAllFilters = new TH2F("h_BER_LeadMuonEtaPhi_BPFMF_PassAllFilters", "h_BER_LeadMuonEtaPhi_BPFMF_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_BPFMFDz_PassAllFilters = new TH2F("h_BER_LeadMuonEtaPhi_BPFMFDz_PassAllFilters", "h_BER_LeadMuonEtaPhi_BPFMFDz_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_EBCF_PassAllFilters = new TH2F("h_BER_LeadMuonEtaPhi_EBCF_PassAllFilters", "h_BER_LeadMuonEtaPhi_EBCF_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_HFNHF_PassAllFilters = new TH2F("h_BER_LeadMuonEtaPhi_HFNHF_PassAllFilters", "h_BER_LeadMuonEtaPhi_HFNHF_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_GVF_PassAllFilters = new TH2F("h_BER_LeadMuonEtaPhi_GVF_PassAllFilters", "h_BER_LeadMuonEtaPhi_GVF_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_EDCTPF_PassAllFilters = new TH2F("h_BER_LeadMuonEtaPhi_EDCTPF_PassAllFilters", "h_BER_LeadMuonEtaPhi_EDCTPF_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_EBSNF_PassAllFilters = new TH2F("h_BER_LeadMuonEtaPhi_EBSNF_PassAllFilters", "h_BER_LeadMuonEtaPhi_EBSNF_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadMuonEtaPhi_EDCBEF_PassAllFilters = new TH2F("h_BER_LeadMuonEtaPhi_EDCBEF_PassAllFilters", "h_BER_LeadMuonEtaPhi_EDCBEF_PassAllFilters", 64, -3.2, 3.2, 100, -5., 5.);

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    TH1F * h_BER_PuppiMet_DiJetEvents_NoFilter = new TH1F("h_BER_PuppiMet_DiJetEvents_NoFilter", "h_BER_PuppiMet_DiJetEvents_NoFilter", 400, 0., 4000);
    TH1F * h_BER_PuppiMet_DiJetEvents_AllFilter = new TH1F("h_BER_PuppiMet_DiJetEvents_AllFilter", "h_BER_PuppiMet_DiJetEvents_AllFilter", 400, 0., 4000);

    TH1F * h_BER_PuppiMet_MonoJetEvents_NoFilter = new TH1F("h_BER_PuppiMet_MonoJetEvents_NoFilter", "h_BER_PuppiMet_MonoJetEvents_NoFilter", 400, 0., 4000);
    TH1F * h_BER_PuppiMet_MonoJetEvents_AllFilter = new TH1F("h_BER_PuppiMet_MonoJetEvents_AllFilter", "h_BER_PuppiMet_MonoJetEvents_AllFilter", 400, 0., 4000);

    TH1F * h_BER_LeadJetPhi_DiJetEvents_NoFilter = new TH1F("h_BER_LeadJetPhi_DiJetEvents_NoFilter", "h_BER_LeadJetPhi_DiJetEvents_NoFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_DiJetEvents_AllFilter = new TH1F("h_BER_LeadJetPhi_DiJetEvents_AllFilter", "h_BER_LeadJetPhi_DiJetEvents_AllFilter", 64, -3.2, 3.2);

    TH1F * h_BER_LeadJetPhi_MonoJetEvents_NoFilter = new TH1F("h_BER_LeadJetPhi_MonoJetEvents_NoFilter", "h_BER_LeadJetPhi_MonoJetEvents_NoFilter", 64, -3.2, 3.2);
    TH1F * h_BER_LeadJetPhi_MonoJetEvents_AllFilter = new TH1F("h_BER_LeadJetPhi_MonoJetEvents_AllFilter", "h_BER_LeadJetPhi_MonoJetEvents_AllFilter", 64, -3.2, 3.2);

    TH1F * h_BER_LeadJetPt_DiJetEvents_NoFilter = new TH1F("h_BER_LeadJetPt_DiJetEvents_NoFilter", "h_BER_LeadJetPt_DiJetEvents_NoFilter", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_DiJetEvents_AllFilter = new TH1F("h_BER_LeadJetPt_DiJetEvents_AllFilter", "h_BER_LeadJetPt_DiJetEvents_AllFilter", 200, 0, 1000);

    TH1F * h_BER_LeadJetPt_MonoJetEvents_NoFilter = new TH1F("h_BER_LeadJetPt_MonoJetEvents_NoFilter", "h_BER_LeadJetPt_MonoJetEvents_NoFilter", 200, 0, 1000);
    TH1F * h_BER_LeadJetPt_MonoJetEvents_AllFilter = new TH1F("h_BER_LeadJetPt_MonoJetEvents_AllFilter", "h_BER_LeadJetPt_MonoJetEvents_AllFilter", 200, 0, 1000);

    TH2F * h_BER_LeadJetEtaPhi_DiJetEvents_NoFilter = new TH2F("h_BER_LeadJetEtaPhi_DiJetEvents_NoFilter", "h_BER_LeadJetEtaPhi_DiJetEvents_NoFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_DiJetEvents_AllFilter = new TH2F("h_BER_LeadJetEtaPhi_DiJetEvents_AllFilter", "h_BER_LeadJetEtaPhi_DiJetEvents_AllFilter", 64, -3.2, 3.2, 100, -5., 5.);

    TH2F * h_BER_LeadJetEtaPhi_MonoJetEvents_NoFilter = new TH2F("h_BER_LeadJetEtaPhi_MonoJetEvents_NoFilter", "h_BER_LeadJetEtaPhi_MonoJetEvents_NoFilter", 64, -3.2, 3.2, 100, -5., 5.);
    TH2F * h_BER_LeadJetEtaPhi_MonoJetEvents_AllFilter = new TH2F("h_BER_LeadJetEtaPhi_MonoJetEvents_AllFilter", "h_BER_LeadJetEtaPhi_MonoJetEvents_AllFilter", 64, -3.2, 3.2, 100, -5., 5.);

    int TotEvt = 0, count = 0;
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
        Double_t met, met_phi;

        Int_t nv;

        // Filters recommended for Run3
        // https://twiki.cern.ch/twiki/bin/viewauth/CMS/MissingETOptionalFiltersRun2
        Bool_t Flag_goodVertices;
        Bool_t Flag_globalSuperTightHalo2016Filter;
        Bool_t Flag_EcalDeadCellTriggerPrimitiveFilter;
        Bool_t Flag_BadPFMuonFilter;
        Bool_t PassBadPFMuonFilterDz_Update;
        Bool_t Flag_hfNoisyHitsFilter;
        Bool_t Flag_eeBadScFilter;
	// Bool_t Flag_ecalBadCalibFilter;
        Bool_t PassecalBadCalibFilter_Update;

        // Filters no longer needed
        Bool_t Flag_BadChargedCandidateFilter;
        Bool_t Flag_globalTightHalo2016Filter;
        Bool_t Flag_HBHENoiseFilter;
        Bool_t Flag_HBHENoiseIsoFilter;
        Bool_t Flag_ecalLaserCorrFilter;
        Bool_t Flag_EcalDeadCellBoundaryEnergyFilter;
        // Bool_t PassecalBadCalibFilter_Update;
        Bool_t PassecalLaserCorrFilter_Update;
        Bool_t PassEcalDeadCellBoundaryEnergyFilter_Update;
        Bool_t PassBadChargedCandidateFilter_Update;
        Bool_t PassBadPFMuonFilter_Update;

	

        // Event informations
        met_tree -> SetBranchAddress("_eventNb", & evn);
        met_tree -> SetBranchAddress("_runNb", & run);
        met_tree -> SetBranchAddress("_lumiBlock", & lumi);

       // MET Variables
        met_tree -> SetBranchAddress("_puppimet", & met);
        met_tree -> SetBranchAddress("_puppimet_phi", & met_phi);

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
	// met_tree -> SetBranchAddress("Flag_ecalBadCalibFilter", & Flag_ecalBadCalibFilter);
        met_tree -> SetBranchAddress("PassecalBadCalibFilter_Update", & PassecalBadCalibFilter_Update);
        // *** No longer needed
        met_tree -> SetBranchAddress("Flag_globalTightHalo2016Filter", & Flag_globalTightHalo2016Filter);
        met_tree -> SetBranchAddress("Flag_HBHENoiseFilter", & Flag_HBHENoiseFilter);
        met_tree -> SetBranchAddress("Flag_HBHENoiseIsoFilter", & Flag_HBHENoiseIsoFilter);
        met_tree -> SetBranchAddress("Flag_ecalLaserCorrFilter", & Flag_ecalLaserCorrFilter);
        met_tree -> SetBranchAddress("Flag_EcalDeadCellBoundaryEnergyFilter", & Flag_EcalDeadCellBoundaryEnergyFilter);
        // met_tree -> SetBranchAddress("PassecalBadCalibFilter_Update", & PassecalBadCalibFilter_Update);
        met_tree -> SetBranchAddress("PassecalLaserCorrFilter_Update", & PassecalLaserCorrFilter_Update);
        met_tree -> SetBranchAddress("PassEcalDeadCellBoundaryEnergyFilter_Update", & PassEcalDeadCellBoundaryEnergyFilter_Update);
        met_tree -> SetBranchAddress("PassBadChargedCandidateFilter_Update", & PassBadChargedCandidateFilter_Update);
        met_tree -> SetBranchAddress("PassBadPFMuonFilter_Update", & PassBadPFMuonFilter_Update);
        // --------------------------------------------------------------------------------------------------------------------

        // Jet Related variables
        std::vector < Double_t > * pt = 0, * eta = 0, * phi = 0, * chf = 0, * nhf = 0, * cef = 0, * nef = 0, * muf = 0;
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
        met_tree -> SetBranchAddress("_muonIsoSumDR04", &muonIsoSumDR04);

        // Electron related variables
        std::vector < Double_t > * ele_pt = 0, * ele_eta = 0, * ele_phi = 0, * ele_energy = 0;
        std::vector < Int_t > * ele_charge = 0, * ele_vetoId = 0, * ele_looseId = 0;
        met_tree -> SetBranchAddress("_elePt", & ele_pt);
        met_tree -> SetBranchAddress("_eleEta", & ele_eta);
        met_tree -> SetBranchAddress("_elePhi", & ele_phi);
        met_tree -> SetBranchAddress("_eleEnergy", & ele_energy);
        met_tree -> SetBranchAddress("_eleCharge", & ele_charge);
        met_tree -> SetBranchAddress("gsf_VID_cutBasedElectronID_Fall17_94X_V2_veto", & ele_vetoId);
        // met_tree -> SetBranchAddress("gsf_VID_cutBasedElectronID_Fall17_94X_V2_loose", & ele_looseId);

        // PF candidate variables
        // std::vector < Double_t > * PFcand_pt = 0, * PFcand_phi = 0;
        // std::vector < Int_t > * PFcand_pdgId = 0;
        // met_tree -> SetBranchAddress("_PFcand_pt", & PFcand_pt);
        // met_tree -> SetBranchAddress("_PFcand_phi", & PFcand_phi);
        // met_tree -> SetBranchAddress("_PFcand_pdgId", & PFcand_pdgId);

        // Intialization of trees
        int nEntries = met_tree -> GetEntries();
        cout << nEntries << endl;
        for (int iEntry = 0; iEntry < nEntries; ++iEntry) {
            
            met_tree -> GetEntry(iEntry);
            if (met > 3000) met = 2999; // Only for overflow bin

            bool isHFJet = false;
            int leadHFJetIndex = -1;
            double leadHFJetPt;
            double leadHFJetPhi;

            double hfJetHT = 0.;
            double jetHT = 0.;
            double centralJetHT = 0.;
              bool isEBCFilter = false;

            if (pt->size() > 0) {
                for (int ijet = 0; ijet < pt->size(); ijet++) {
                    jetHT += pt->at(ijet);
                    if (fabs(eta->at(ijet)) > 3 && fabs(eta->at(ijet)) < 5) {
                        isHFJet = true;
                        hfJetHT += pt->at(ijet);

                        if (leadHFJetIndex == -1) {
                            leadHFJetIndex = ijet;
                            leadHFJetPt = pt->at(ijet);
                            leadHFJetPhi = phi->at(ijet);
                        }
                    }
                    if (fabs(eta->at(ijet)) < 3) {
                        centralJetHT += pt->at(ijet);
                    }
                }
            }
	for(int i_jet = 0; i_jet < pt->size(); i_jet++){
	  double dphi_pumet = fabs(PhiInRange(phi->at(i_jet) - met_phi));
	  if( pt->at(i_jet) > 50 && -2.1 < phi->at(i_jet) &&  phi->at(i_jet) < -1.8 &&  -0.5 < eta->at(i_jet) && eta->at(i_jet) < -0.1 && (nef->at(i_jet) > 0.9 || cef->at(i_jet) > 0.9) && dphi_pumet > 2.9)
	  {
	    isEBCFilter = true;
	    break;
	  }
	}
	    
            bool allFilterPass = (
                Flag_goodVertices && 
                Flag_globalSuperTightHalo2016Filter && 
		        // Flag_ecalBadCalibFilter &&
                //PassecalBadCalibFilter_Update &&
		!isEBCFilter&&
                Flag_BadPFMuonFilter && 
                PassBadPFMuonFilterDz_Update &&		        
                Flag_hfNoisyHitsFilter && 
                Flag_EcalDeadCellTriggerPrimitiveFilter &&             
                Flag_eeBadScFilter                
            );
            bool exceptGVF = (
                Flag_globalSuperTightHalo2016Filter && 
		        //  Flag_ecalBadCalibFilter &&
		// PassecalBadCalibFilter_Update &&
		!isEBCFilter&&
                Flag_BadPFMuonFilter && 
                PassBadPFMuonFilterDz_Update && 
                Flag_hfNoisyHitsFilter && 
                Flag_EcalDeadCellTriggerPrimitiveFilter &&             
                Flag_eeBadScFilter
            );
            bool exceptGSTHF = (
                Flag_goodVertices && 
                // Flag_ecalBadCalibFilter &&
                //PassecalBadCalibFilter_Update &&
		!isEBCFilter&&
                Flag_BadPFMuonFilter && 
                PassBadPFMuonFilterDz_Update && 
                Flag_hfNoisyHitsFilter && 
                Flag_EcalDeadCellTriggerPrimitiveFilter &&             
                Flag_eeBadScFilter
            );
            bool exceptEBCF = (
                Flag_goodVertices && 
                Flag_globalSuperTightHalo2016Filter && 
                Flag_BadPFMuonFilter && 
                PassBadPFMuonFilterDz_Update && 
                Flag_hfNoisyHitsFilter && 
                Flag_EcalDeadCellTriggerPrimitiveFilter &&             
                Flag_eeBadScFilter
            );
            bool exceptBPFMF = (
                Flag_goodVertices && 
                Flag_globalSuperTightHalo2016Filter && 
                //  Flag_ecalBadCalibFilter &&
                //PassecalBadCalibFilter_Update &&
		!isEBCFilter&&
                PassBadPFMuonFilterDz_Update && 
                Flag_hfNoisyHitsFilter && 
                Flag_EcalDeadCellTriggerPrimitiveFilter &&             
                Flag_eeBadScFilter
            );
            bool exceptBPFMFDz = (
                Flag_goodVertices && 
                Flag_globalSuperTightHalo2016Filter && 
                //Flag_ecalBadCalibFilter &&
                //PassecalBadCalibFilter_Update &&
		!isEBCFilter&&
                Flag_BadPFMuonFilter && 
                Flag_hfNoisyHitsFilter && 
                Flag_EcalDeadCellTriggerPrimitiveFilter &&             
                Flag_eeBadScFilter
            );
            bool exceptHFNHF = (
                Flag_goodVertices && 
                Flag_globalSuperTightHalo2016Filter && 
                // Flag_ecalBadCalibFilter &&
                //PassecalBadCalibFilter_Update &&
			!isEBCFilter&&
                Flag_BadPFMuonFilter && 
                PassBadPFMuonFilterDz_Update && 
                Flag_EcalDeadCellTriggerPrimitiveFilter &&             
                Flag_eeBadScFilter
            );
            bool exceptEDCTPF = (
                Flag_goodVertices && 
                Flag_globalSuperTightHalo2016Filter && 
                // Flag_ecalBadCalibFilter &&
                //PassecalBadCalibFilter_Update &&
		!isEBCFilter&&
                Flag_BadPFMuonFilter && 
                PassBadPFMuonFilterDz_Update && 
                Flag_hfNoisyHitsFilter &&     
                Flag_eeBadScFilter
            );
            bool exceptEBSNF = (
                Flag_goodVertices && 
                Flag_globalSuperTightHalo2016Filter && 
                //Flag_ecalBadCalibFilter &&
                //PassecalBadCalibFilter_Update &&
		!isEBCFilter&&
                Flag_BadPFMuonFilter && 
                PassBadPFMuonFilterDz_Update && 
                Flag_hfNoisyHitsFilter && 
                Flag_EcalDeadCellTriggerPrimitiveFilter            
            );

            // double leadpf_pt = 0;
            // unsigned int leadpf_index = -1;
            // bool isPFCand = false;
            // if (PFcand_pt -> size() >= 1) {
            //     for (unsigned int ipf = 0; ipf < PFcand_pt -> size(); ipf++) {
            //         if (PFcand_pdgId -> at(ipf) != 211) continue;
            //         if (PFcand_pt -> at(ipf) > leadpf_pt) {
            //             leadpf_pt = PFcand_pt -> at(ipf);
            //             leadpf_index = ipf;
            //             isPFCand = true;
            //         }
            //     }
            // }

            // double subleadpf_pt = 0;
            // unsigned int subleadpf_index = -1;
            // bool isSubPFCand = false;
            // if (PFcand_pt -> size() >= 2 && isPFCand) {
            //     for (unsigned int ipf = 0; ipf < PFcand_pt -> size(); ipf++) {
            //         if (ipf == leadpf_index) continue;
            //         if (PFcand_pdgId -> at(ipf) != 211) continue;
            //         if (PFcand_pt -> at(ipf) > subleadpf_pt) {
            //             subleadpf_pt = PFcand_pt -> at(ipf);
            //             subleadpf_index = ipf;
            //             isSubPFCand = true;
            //         }
            //     }
            // }

            bool isGSTHF_all = false;
            bool isGSTHF_just1 = false;
            bool isGSTHF_just2 = false;
            bool isGSTHF_just3 = false;
            bool isGSTHF_just4 = false;
            bool isGSTHF_just5 = false;
            if (met > 200) {
                if ((pt->size() == 1 && pt->at(0) > 200) || (pt->size() >= 2 && pt->at(0) > 200 && pt->at(1) < 200)) {
                    isGSTHF_just1 = true;
                    h_BER_PuppiMet_GSTHF_Just1->Fill(met);
                    if (Flag_globalSuperTightHalo2016Filter) {
                        h_BER_PuppiMet_GSTHF_Just1_Pass->Fill(met);
                    }
                }
                if (pt->size() >= 1 && fabs(eta->at(0)) < 2.4) {
                    isGSTHF_just2 = true;
                    h_BER_PuppiMet_GSTHF_Just2->Fill(met);
                    if (Flag_globalSuperTightHalo2016Filter) {
                        h_BER_PuppiMet_GSTHF_Just2_Pass->Fill(met);
                    }
                }
                if (pt->size() >= 1 && chf->at(0) < 0.01) {
                    isGSTHF_just3 = true;
                    h_BER_PuppiMet_GSTHF_Just3->Fill(met);
                    if (Flag_globalSuperTightHalo2016Filter) {
                        h_BER_PuppiMet_GSTHF_Just3_Pass->Fill(met);
                    }
                }
                if (fabs(met_phi) < 0.2 || fabs(met_phi) > 2.9) {
                    isGSTHF_just4 = true;
                    h_BER_PuppiMet_GSTHF_Just4->Fill(met);
                    if (Flag_globalSuperTightHalo2016Filter) {
                        h_BER_PuppiMet_GSTHF_Just4_Pass->Fill(met);
                    }
                }
                if ((pt->size() == 1) || (pt->size() >= 2 && pt->at(1) < 25)) {
                    isGSTHF_just5 = true;
                    h_BER_PuppiMet_GSTHF_Just5->Fill(met);
                    if (Flag_globalSuperTightHalo2016Filter) {
                        h_BER_PuppiMet_GSTHF_Just5_Pass->Fill(met);
                    }
                }
                if (isGSTHF_just1 && isGSTHF_just2 && isGSTHF_just3 && isGSTHF_just4 && isGSTHF_just5) {
                    isGSTHF_all = true;
                    h_BER_PuppiMet_GSTHF_All->Fill(met);
                    h_BER_Nvtx_GSTHF_All->Fill(nv);
                    if (pt->size() > 0) {
                        h_BER_LeadJetPt_GSTHF_All->Fill(pt->at(0));
                        h_BER_LeadJetPhi_GSTHF_All->Fill(phi->at(0));
                        h_BER_LeadJetEtaPhi_GSTHF->Fill(phi->at(0), eta->at(0));
                    }
                    if (muon_pt->size() > 0 && muonIsoSumDR04->at(0) < 0.25 /*&& abs(muon_eta->at(0))<2.5*/) {
                        h_BER_LeadMuonPt_GSTHF_All->Fill(muon_pt->at(0));
                        h_BER_LeadMuonPhi_GSTHF_All->Fill(muon_phi->at(0));
                        h_BER_LeadMuonEtaPhi_GSTHF->Fill(muon_phi->at(0), muon_eta->at(0));
                    }                    
                    if (Flag_globalSuperTightHalo2016Filter) {
                        h_BER_PuppiMet_GSTHF_All_Pass->Fill(met);
                        h_BER_Nvtx_GSTHF_All_Pass->Fill(nv);
                        if (pt->size() > 0) {
                            h_BER_LeadJetPt_GSTHF_All_Pass->Fill(pt->at(0));
                            h_BER_LeadJetPhi_GSTHF_All_Pass->Fill(phi->at(0));
                            h_BER_LeadJetEtaPhi_GSTHF_PassThisFilter->Fill(phi->at(0), eta->at(0));
                        }
                        if (muon_pt->size() > 0 && muonIsoSumDR04->at(0) < 0.25 /*&&abs(muon_eta->at(0))<2.5*/ ) {
                            h_BER_LeadMuonPt_GSTHF_All_Pass->Fill(muon_pt->at(0));
                            h_BER_LeadMuonPhi_GSTHF_All_Pass->Fill(muon_phi->at(0));
                            h_BER_LeadMuonEtaPhi_GSTHF_PassThisFilter->Fill(muon_phi->at(0), muon_eta->at(0));
                        }  
                    }
                    if (exceptGSTHF) {
                        if (pt->size() > 0) {
                            h_BER_LeadJetEtaPhi_GSTHF_PassAllOtherFilters->Fill(phi->at(0), eta->at(0));
                        }
                        if (muon_pt->size() > 0 && muonIsoSumDR04->at(0) < 0.25 /*&& abs(muon_eta->at(0))<2.5*/) {
                            h_BER_LeadMuonEtaPhi_GSTHF_PassAllOtherFilters->Fill(muon_phi->at(0), muon_eta->at(0));
                        }  
                    }
                    if (allFilterPass) {
                        if (pt->size() > 0) {
                            h_BER_LeadJetEtaPhi_GSTHF_PassAllFilters->Fill(phi->at(0), eta->at(0));
                        }
                        if (muon_pt->size() > 0 && muonIsoSumDR04->at(0) < 0.25 /*&&abs(muon_eta->at(0))<2.5*/) {
                            h_BER_LeadMuonEtaPhi_GSTHF_PassAllFilters->Fill(muon_phi->at(0), muon_eta->at(0));
                        }  
                    }
                }
                if (isGSTHF_just2 && isGSTHF_just3 && isGSTHF_just4 && isGSTHF_just5) {
                    h_BER_PuppiMet_GSTHF_Without1->Fill(met);
                    if (Flag_globalSuperTightHalo2016Filter) {
                        h_BER_PuppiMet_GSTHF_Without1_Pass->Fill(met);
                    }
                }
                if (isGSTHF_just1 && isGSTHF_just3 && isGSTHF_just4 && isGSTHF_just5) {
                    h_BER_PuppiMet_GSTHF_Without2->Fill(met);
                    if (Flag_globalSuperTightHalo2016Filter) {
                        h_BER_PuppiMet_GSTHF_Without2_Pass->Fill(met);
                    }
                }
                if (isGSTHF_just1 && isGSTHF_just2 && isGSTHF_just4 && isGSTHF_just5) {
                    h_BER_PuppiMet_GSTHF_Without3->Fill(met);
                    if (Flag_globalSuperTightHalo2016Filter) {
                        h_BER_PuppiMet_GSTHF_Without3_Pass->Fill(met);
                    }
                }
                if (isGSTHF_just1 && isGSTHF_just2 && isGSTHF_just3 && isGSTHF_just5) {
                    h_BER_PuppiMet_GSTHF_Without4->Fill(met);
                    if (Flag_globalSuperTightHalo2016Filter) {
                        h_BER_PuppiMet_GSTHF_Without4_Pass->Fill(met);
                    }
                }
                if (isGSTHF_just1 && isGSTHF_just2 && isGSTHF_just3 && isGSTHF_just4) {
                    h_BER_PuppiMet_GSTHF_Without5->Fill(met);
                    if (Flag_globalSuperTightHalo2016Filter) {
                        h_BER_PuppiMet_GSTHF_Without5_Pass->Fill(met);
                    }
                }
            }


            bool isBPFMF_all = false;
            bool isBPFMF_just1 = false;
            bool isBPFMF_just2 = false;
            bool isBPFMF_just3 = false;
            bool isBPFMF_just4 = false;
            if (met > 200) {
                if ((muon_pt->size() == 1 && muon_pt->at(0) > 100 && muonIsoSumDR04->at(0) < 0.25 ) || (muon_pt->size() >= 2 && muon_pt->at(0) > 100 && muon_pt->at(1) < 100) && muonIsoSumDR04->at(0) < 0.25) {
                    isBPFMF_just1 = true; 
                    h_BER_PuppiMet_BPFMF_Just1->Fill(met);
                    h_BER_PuppiMet_BPFMFDz_Just1->Fill(met);
                    if (Flag_BadPFMuonFilter) {
                        h_BER_PuppiMet_BPFMF_Just1_Pass->Fill(met);
                    }
                    if (PassBadPFMuonFilterDz_Update) {
                        h_BER_PuppiMet_BPFMFDz_Just1_Pass->Fill(met);
                    }
                }
                if ((muon_pt->size() == 1) || (muon_pt->size() >= 2 && muon_pt->at(1) < 10)) {
                    isBPFMF_just2 = true;
                    h_BER_PuppiMet_BPFMF_Just2->Fill(met);
                    h_BER_PuppiMet_BPFMFDz_Just2->Fill(met);
                    if (Flag_BadPFMuonFilter) {
                        h_BER_PuppiMet_BPFMF_Just2_Pass->Fill(met);
                    }
                    if (PassBadPFMuonFilterDz_Update) {
                        h_BER_PuppiMet_BPFMFDz_Just2_Pass->Fill(met);
                    }
                }
                if (muon_pt->size() >= 1) {
                    double dphi_met_mu = fabs(PhiInRange(muon_phi->at(0) - met_phi));
                    if (dphi_met_mu > 3.0) {
                        isBPFMF_just3 = true;
                        h_BER_PuppiMet_BPFMF_Just3->Fill(met);
                        h_BER_PuppiMet_BPFMFDz_Just3->Fill(met);
                        if (Flag_BadPFMuonFilter) {
                            h_BER_PuppiMet_BPFMF_Just3_Pass->Fill(met);
                        }
                        if (PassBadPFMuonFilterDz_Update) {
                            h_BER_PuppiMet_BPFMFDz_Just3_Pass->Fill(met);
                        }
                    }                    
                }
                // if ((pt->size() == 0) || pt->size() >= 1 && pt->at(0) < 25) {
                //     isBPFMF_just4 = true;
                //     h_BER_PuppiMet_BPFMF_Just4->Fill(met);
                //     h_BER_PuppiMet_BPFMFDz_Just4->Fill(met);
                //     if (Flag_BadPFMuonFilter) {
                //         h_BER_PuppiMet_BPFMF_Just4_Pass->Fill(met);
                //     }
                //     if (PassBadPFMuonFilterDz_Update) {
                //         h_BER_PuppiMet_BPFMFDz_Just4_Pass->Fill(met);
                //     }
                // }
                isBPFMF_just4 = true; // Removing LeadJet pT < 25 Veto
                if (isBPFMF_just1 && isBPFMF_just2 && isBPFMF_just3 && isBPFMF_just4) {
                    isBPFMF_all = true;
                    h_BER_PuppiMet_BPFMF_All->Fill(met);
                    h_BER_Nvtx_BPFMF_All->Fill(nv);
                    h_BER_PuppiMet_BPFMFDz_All->Fill(met);
                    h_BER_Nvtx_BPFMFDz_All->Fill(nv);
                    if (pt->size() > 0) {
                        h_BER_LeadJetPt_BPFMF_All->Fill(pt->at(0));
                        h_BER_LeadJetPhi_BPFMF_All->Fill(phi->at(0));
                        h_BER_LeadJetEtaPhi_BPFMF->Fill(phi->at(0), eta->at(0));

                        h_BER_LeadJetPt_BPFMFDz_All->Fill(pt->at(0));
                        h_BER_LeadJetPhi_BPFMFDz_All->Fill(phi->at(0));
                        h_BER_LeadJetEtaPhi_BPFMFDz->Fill(phi->at(0), eta->at(0));
                    }
                    if (muon_pt->size() > 0&& muonIsoSumDR04->at(0) < 0.25 /*&& abs(muon_eta->at(0))<2.5*/) {
                        h_BER_LeadMuonPt_BPFMF_All->Fill(muon_pt->at(0));
                        h_BER_LeadMuonPhi_BPFMF_All->Fill(muon_phi->at(0));
                        h_BER_LeadMuonEtaPhi_BPFMF->Fill(muon_phi->at(0), muon_eta->at(0));

                        h_BER_LeadMuonPt_BPFMFDz_All->Fill(muon_pt->at(0));
                        h_BER_LeadMuonPhi_BPFMFDz_All->Fill(muon_phi->at(0));
                        h_BER_LeadMuonEtaPhi_BPFMFDz->Fill(muon_phi->at(0), muon_eta->at(0));
                    }  
                    if (Flag_BadPFMuonFilter) {
                        h_BER_PuppiMet_BPFMF_All_Pass->Fill(met);
                        h_BER_Nvtx_BPFMF_All_Pass->Fill(nv);
                        if (pt->size() > 0 && abs(muon_eta->at(0))<2.5) {
                            h_BER_LeadJetPt_BPFMF_All_Pass->Fill(pt->at(0));
                            h_BER_LeadJetPhi_BPFMF_All_Pass->Fill(phi->at(0));
                            h_BER_LeadJetEtaPhi_BPFMF_PassThisFilter->Fill(phi->at(0), eta->at(0));
                        }
                        if (muon_pt->size() > 0&& muonIsoSumDR04->at(0) < 0.25 /*&&abs(muon_eta->at(0))<2.5*/) {
                            h_BER_LeadMuonPt_BPFMF_All_Pass->Fill(muon_pt->at(0));
                            h_BER_LeadMuonPhi_BPFMF_All_Pass->Fill(muon_phi->at(0));
                            h_BER_LeadMuonEtaPhi_BPFMF_PassThisFilter->Fill(muon_phi->at(0), muon_eta->at(0));
                        } 
                    }
                    if (PassBadPFMuonFilterDz_Update) {
                        h_BER_PuppiMet_BPFMFDz_All_Pass->Fill(met);
                        h_BER_Nvtx_BPFMFDz_All_Pass->Fill(nv);
                        if (pt->size() > 0) {
                            h_BER_LeadJetPt_BPFMFDz_All_Pass->Fill(pt->at(0));
                            h_BER_LeadJetPhi_BPFMFDz_All_Pass->Fill(phi->at(0));
                            h_BER_LeadJetEtaPhi_BPFMFDz_PassThisFilter->Fill(phi->at(0), eta->at(0));
                        }
                        if (muon_pt->size() > 0 && muonIsoSumDR04->at(0) < 0.25/*&&abs(muon_eta->at(0))<2.5*/) {
                            h_BER_LeadMuonPt_BPFMFDz_All_Pass->Fill(muon_pt->at(0));
                            h_BER_LeadMuonPhi_BPFMFDz_All_Pass->Fill(muon_phi->at(0));
                            h_BER_LeadMuonEtaPhi_BPFMFDz_PassThisFilter->Fill(muon_phi->at(0), muon_eta->at(0));
                        } 
                    }
                    if (exceptBPFMF) {
                        if (pt->size() > 0) {
                            h_BER_LeadJetEtaPhi_BPFMF_PassAllOtherFilters->Fill(phi->at(0), eta->at(0));
                        }
                        if (muon_pt->size() > 0 && muonIsoSumDR04->at(0) < 0.25/*&&abs(muon_eta->at(0))<2.5*/) {
                            h_BER_LeadMuonEtaPhi_BPFMF_PassAllOtherFilters->Fill(muon_phi->at(0), muon_eta->at(0));
                        }  
                    }
                    if (exceptBPFMFDz) {
                        if (pt->size() > 0) {
                            h_BER_LeadJetEtaPhi_BPFMFDz_PassAllOtherFilters->Fill(phi->at(0), eta->at(0));
                        }
                        if (muon_pt->size() > 0 && muonIsoSumDR04->at(0) < 0.25/*&&abs(muon_eta->at(0))<2.5*/) {
                            h_BER_LeadMuonEtaPhi_BPFMFDz_PassAllOtherFilters->Fill(muon_phi->at(0), muon_eta->at(0));
                        }  
                    }
                    if (allFilterPass) {
                        if (pt->size() > 0) {
                            h_BER_LeadJetEtaPhi_BPFMF_PassAllFilters->Fill(phi->at(0), eta->at(0));
                            h_BER_LeadJetEtaPhi_BPFMFDz_PassAllFilters->Fill(phi->at(0), eta->at(0));
                        }
                        if (muon_pt->size() > 0 && muonIsoSumDR04->at(0) < 0.25 /*&&abs(muon_eta->at(0))<2.5*/) {
                            h_BER_LeadMuonEtaPhi_BPFMF_PassAllFilters->Fill(muon_phi->at(0), muon_eta->at(0));
                            h_BER_LeadMuonEtaPhi_BPFMFDz_PassAllFilters->Fill(muon_phi->at(0), muon_eta->at(0));
                        }  
                    }
                }
                if (isBPFMF_just2 && isBPFMF_just3 && isBPFMF_just4) {
                    h_BER_PuppiMet_BPFMF_Without1->Fill(met);
                    h_BER_PuppiMet_BPFMFDz_Without1->Fill(met);
                    if (Flag_BadPFMuonFilter) {
                        h_BER_PuppiMet_BPFMF_Without1_Pass->Fill(met);
                    }
                    if (PassBadPFMuonFilterDz_Update) {
                        h_BER_PuppiMet_BPFMFDz_Without1_Pass->Fill(met);
                    }
                }
                if (isBPFMF_just1 && isBPFMF_just3 && isBPFMF_just4) {
                    h_BER_PuppiMet_BPFMF_Without2->Fill(met);
                    h_BER_PuppiMet_BPFMFDz_Without2->Fill(met);
                    if (Flag_BadPFMuonFilter) {
                        h_BER_PuppiMet_BPFMF_Without2_Pass->Fill(met);
                    }
                    if (PassBadPFMuonFilterDz_Update) {
                        h_BER_PuppiMet_BPFMFDz_Without2_Pass->Fill(met);
                    }
                }
                if (isBPFMF_just1 && isBPFMF_just2 && isBPFMF_just4) {
                    h_BER_PuppiMet_BPFMF_Without3->Fill(met);
                    h_BER_PuppiMet_BPFMFDz_Without3->Fill(met);
                    if (Flag_BadPFMuonFilter) {
                        h_BER_PuppiMet_BPFMF_Without3_Pass->Fill(met);
                    }
                    if (PassBadPFMuonFilterDz_Update) {
                        h_BER_PuppiMet_BPFMFDz_Without3_Pass->Fill(met);
                    }
                }
                if (isBPFMF_just1 && isBPFMF_just2 && isBPFMF_just3) {
                    h_BER_PuppiMet_BPFMF_Without4->Fill(met);
                    h_BER_PuppiMet_BPFMFDz_Without4->Fill(met);
                    if (Flag_BadPFMuonFilter) {
                        h_BER_PuppiMet_BPFMF_Without4_Pass->Fill(met);
                    }
                    if (PassBadPFMuonFilterDz_Update) {
                        h_BER_PuppiMet_BPFMFDz_Without4_Pass->Fill(met);
                    }
                }
            }

            bool isEBCF_all = false;
            bool isEBCF_just1 = false;
            bool isEBCF_just2 = false;
            bool isEBCF_just3 = false;
            bool isEBCF_just4 = false;
            bool isEBCF_just5 = false;
            if (met > 200) {
                if ((pt->size() == 1 && pt->at(0) > 200) || (pt->size() >= 2 && pt->at(0) > 200 && pt->at(1) < 200)) {
		  
                    isEBCF_just1 = true;
                    h_BER_PuppiMet_EBCF_Just1->Fill(met);
                    // if (Flag_ecalBadCalibFilter) {
                    //if (PassecalBadCalibFilter_Update) {
		    if(!isEBCFilter){
                        h_BER_PuppiMet_EBCF_Just1_Pass->Fill(met);
                    }
                }
                 if (pt->size() >= 1 && fabs(eta->at(0)) > 2.5 && fabs(eta->at(0)) < 3.0) {
		// if (pt->size() >= 1 && eta->at(0) > -0.5 && eta->at(0) < -0.1 && phi->at(0) > -2.1 && phi->at(0) < -1.8) {

		// if( pt->size() >= 1 && -2.1 > phi->at(i_jet) &&  phi->at(i_jet) > -1.8 &&  -0.5 > eta->at(i_jet) && eta->at(i_jet) > -0.1 )
                    isEBCF_just2 = true;
                    h_BER_PuppiMet_EBCF_Just2->Fill(met);
                    //  if (Flag_ecalBadCalibFilter) {
		    // if (PassecalBadCalibFilter_Update) {
		    if(!isEBCFilter){
                        h_BER_PuppiMet_EBCF_Just2_Pass->Fill(met);
                    }
                }
                if (pt->size() >= 1 && nef->at(0) > 0.9) {
                    isEBCF_just3 = true;
                    h_BER_PuppiMet_EBCF_Just3->Fill(met);
                    //if (Flag_ecalBadCalibFilter) {
		    //  if (PassecalBadCalibFilter_Update) {
		    if(!isEBCFilter){
                        h_BER_PuppiMet_EBCF_Just3_Pass->Fill(met);
                    }
                }
                if (pt->size() >= 1) {
                    double dphi_met_jet = fabs(PhiInRange(phi->at(0) - met_phi));
                    if (dphi_met_jet > 3.0) {
                        isEBCF_just4 = true;
                        h_BER_PuppiMet_EBCF_Just4->Fill(met);
                        // if (Flag_ecalBadCalibFilter) {
			// if (PassecalBadCalibFilter_Update) {
			if(!isEBCFilter){
                            h_BER_PuppiMet_EBCF_Just4_Pass->Fill(met);
                        }
                    }                    
                }
                if ((pt->size() == 1) || (pt->size() >= 2 && pt->at(1) < 25)) {
                    isEBCF_just5 = true;
                    h_BER_PuppiMet_EBCF_Just5->Fill(met);
		    // if (Flag_ecalBadCalibFilter) {
		    	if(!isEBCFilter){
                        h_BER_PuppiMet_EBCF_Just5_Pass->Fill(met);
                    }
                }
                if (isEBCF_just1 && isEBCF_just2 && isEBCF_just3 && isEBCF_just4 && isEBCF_just5) {
                    isEBCF_all = true;
                    h_BER_PuppiMet_EBCF_All->Fill(met);
                    h_BER_Nvtx_EBCF_All->Fill(nv);
                    if (pt->size() > 0) {
                        h_BER_LeadJetPt_EBCF_All->Fill(pt->at(0));
                        h_BER_LeadJetPhi_EBCF_All->Fill(phi->at(0));
                        h_BER_LeadJetEtaPhi_EBCF->Fill(phi->at(0), eta->at(0));
                    }
                    if (muon_pt->size() > 0 && muonIsoSumDR04->at(0) < 0.25/*&& abs(muon_eta->at(0))<2.5*/) {
                        h_BER_LeadMuonPt_EBCF_All->Fill(muon_pt->at(0));
                        h_BER_LeadMuonPhi_EBCF_All->Fill(muon_phi->at(0));
                        h_BER_LeadMuonEtaPhi_EBCF->Fill(muon_phi->at(0), muon_eta->at(0));
                    }
                    //  if (Flag_ecalBadCalibFilter) {
		    // if (PassecalBadCalibFilter_Update) {
		    if(!isEBCFilter){
                        h_BER_PuppiMet_EBCF_All_Pass->Fill(met);
                        h_BER_Nvtx_EBCF_All_Pass->Fill(nv);
                        if (pt->size() > 0) {
                            h_BER_LeadJetPt_EBCF_All_Pass->Fill(pt->at(0));
                            h_BER_LeadJetPhi_EBCF_All_Pass->Fill(phi->at(0));
                            h_BER_LeadJetEtaPhi_EBCF_PassThisFilter->Fill(phi->at(0), eta->at(0));
                        }
                        if (muon_pt->size() > 0 && muonIsoSumDR04->at(0) < 0.25/*&& abs(muon_eta->at(0))<2.5*/) {
                            h_BER_LeadMuonPt_EBCF_All_Pass->Fill(muon_pt->at(0));
                            h_BER_LeadMuonPhi_EBCF_All_Pass->Fill(muon_phi->at(0));
                            h_BER_LeadMuonEtaPhi_EBCF_PassThisFilter->Fill(muon_phi->at(0), muon_eta->at(0));
                        }
                    }
                    if (exceptEBCF) {
                        if (pt->size() > 0) {
                            h_BER_LeadJetEtaPhi_EBCF_PassAllOtherFilters->Fill(phi->at(0), eta->at(0));
                        }
                        if (muon_pt->size() > 0 && muonIsoSumDR04->at(0) < 0.25/*&& abs(muon_eta->at(0))<2.5*/) {
                            h_BER_LeadMuonEtaPhi_EBCF_PassAllOtherFilters->Fill(muon_phi->at(0), muon_eta->at(0));
                        }  
                    }
                    if (allFilterPass) {
                        if (pt->size() > 0) {
                            h_BER_LeadJetEtaPhi_EBCF_PassAllFilters->Fill(phi->at(0), eta->at(0));
                        }
                        if (muon_pt->size() > 0 && muonIsoSumDR04->at(0) < 0.25/*&& abs(muon_eta->at(0))<2.5*/) {
                            h_BER_LeadMuonEtaPhi_EBCF_PassAllFilters->Fill(muon_phi->at(0), muon_eta->at(0));
                        }  
                    }
                }
                if (isEBCF_just2 && isEBCF_just3 && isEBCF_just4 && isEBCF_just5) {
                    h_BER_PuppiMet_EBCF_Without1->Fill(met);
                    // if (Flag_ecalBadCalibFilter) {
		    //  if (PassecalBadCalibFilter_Update) {
		      if(!isEBCFilter){
                        h_BER_PuppiMet_EBCF_Without1_Pass->Fill(met);
                    }
                }
                if (isEBCF_just1 && isEBCF_just3 && isEBCF_just4 && isEBCF_just5) {
                    h_BER_PuppiMet_EBCF_Without2->Fill(met);
                    // if (Flag_ecalBadCalibFilter) {
		    // if (PassecalBadCalibFilter_Update) {
		      if(!isEBCFilter){
                        h_BER_PuppiMet_EBCF_Without2_Pass->Fill(met);
                    }
                }
                if (isEBCF_just1 && isEBCF_just2 && isEBCF_just4 && isEBCF_just5) {
                    h_BER_PuppiMet_EBCF_Without3->Fill(met);
                    // if (Flag_ecalBadCalibFilter) {
		    // if (PassecalBadCalibFilter_Update) {
		      if(!isEBCFilter){
                        h_BER_PuppiMet_EBCF_Without3_Pass->Fill(met);
                    }
                }
                if (isEBCF_just1 && isEBCF_just2 && isEBCF_just3 && isEBCF_just5) {
                    h_BER_PuppiMet_EBCF_Without4->Fill(met);
                    // if (Flag_ecalBadCalibFilter) {
		    //  if (PassecalBadCalibFilter_Update) {
		      if(!isEBCFilter){
                        h_BER_PuppiMet_EBCF_Without4_Pass->Fill(met);
                    }
                }
                if (isEBCF_just1 && isEBCF_just2 && isEBCF_just3 && isEBCF_just4) {
                    h_BER_PuppiMet_EBCF_Without5->Fill(met);
                    // if (Flag_ecalBadCalibFilter) {
		    //  if (PassecalBadCalibFilter_Update) {
		      if(!isEBCFilter){
                        h_BER_PuppiMet_EBCF_Without5_Pass->Fill(met);
                    }
                }
            }


            bool isHFNHF_all = false;
            bool isHFNHF_just1 = false;
            bool isHFNHF_just2 = false;
            if (met > 200) {
                if (isHFJet && hfJetHT > 20) {
                    isHFNHF_just1 = true;
                    h_BER_PuppiMet_HFNHF_Just1->Fill(met);
                    if (Flag_hfNoisyHitsFilter) {
                        h_BER_PuppiMet_HFNHF_Just1_Pass->Fill(met);
                    }
                }
                if (
                    (isHFJet && (centralJetHT/hfJetHT) < 0.33) || 
                    (isHFJet && leadHFJetPt > 200 && fabs(PhiInRange(met_phi - leadHFJetPhi)) > 2.9)
                ) {
                    isHFNHF_just2 = true;
                    h_BER_PuppiMet_HFNHF_Just2->Fill(met);
                    if (Flag_hfNoisyHitsFilter) {
                        h_BER_PuppiMet_HFNHF_Just2_Pass->Fill(met);
                    }
                }
                if (isHFNHF_just1 && isHFNHF_just2) {
                    isHFNHF_all = true;
                    h_BER_PuppiMet_HFNHF_All->Fill(met);
                    h_BER_Nvtx_HFNHF_All->Fill(nv);

                    if (pt->size() > 0) {
                        for (int ijet = 0; ijet < pt->size(); ijet++) {
                            // Fill for HF jets
                            if (fabs(eta->at(ijet)) > 3 && fabs(eta->at(ijet)) < 5) {
                                h_BER_HFJetEtaPhi_HFNHF->Fill(phi->at(ijet), eta->at(ijet));
                                if (Flag_hfNoisyHitsFilter) h_BER_HFJetEtaPhi_HFNHF_PassThisFilter->Fill(phi->at(ijet), eta->at(ijet));
                                if (exceptHFNHF) h_BER_HFJetEtaPhi_HFNHF_PassAllOtherFilters->Fill(phi->at(ijet), eta->at(ijet));
                                if (allFilterPass) h_BER_HFJetEtaPhi_HFNHF_PassAllFilters->Fill(phi->at(ijet), eta->at(ijet));
                            }
                        }
                    }

                    if (pt->size() > 0) {
                        h_BER_LeadJetPt_HFNHF_All->Fill(pt->at(0));
                        h_BER_LeadJetPhi_HFNHF_All->Fill(phi->at(0));
                        h_BER_LeadJetEtaPhi_HFNHF->Fill(phi->at(0), eta->at(0));
                    }
                    if (muon_pt->size() > 0 && muonIsoSumDR04->at(0) < 0.25/*&& abs(muon_eta->at(0))<2.5*/) {
                        h_BER_LeadMuonPt_HFNHF_All->Fill(muon_pt->at(0));
                        h_BER_LeadMuonPhi_HFNHF_All->Fill(muon_phi->at(0));
                        h_BER_LeadMuonEtaPhi_HFNHF->Fill(muon_phi->at(0), muon_eta->at(0));
                    }
                    if (Flag_hfNoisyHitsFilter) {
                        h_BER_PuppiMet_HFNHF_All_Pass->Fill(met);
                        h_BER_Nvtx_HFNHF_All_Pass->Fill(nv);
                        if (pt->size() > 0) {
                            h_BER_LeadJetPt_HFNHF_All_Pass->Fill(pt->at(0));
                            h_BER_LeadJetPhi_HFNHF_All_Pass->Fill(phi->at(0));
                            h_BER_LeadJetEtaPhi_HFNHF_PassThisFilter->Fill(phi->at(0), eta->at(0));
                        }
                        if (muon_pt->size() > 0 && muonIsoSumDR04->at(0) < 0.25/*&& abs(muon_eta->at(0))<2.5*/) {
                            h_BER_LeadMuonPt_HFNHF_All_Pass->Fill(muon_pt->at(0));
                            h_BER_LeadMuonPhi_HFNHF_All_Pass->Fill(muon_phi->at(0));
                            h_BER_LeadMuonEtaPhi_HFNHF_PassThisFilter->Fill(muon_phi->at(0), muon_eta->at(0));
                        }
                    }
                    if (exceptHFNHF) {
                        if (pt->size() > 0) {
                            h_BER_LeadJetEtaPhi_HFNHF_PassAllOtherFilters->Fill(phi->at(0), eta->at(0));
                        }
                        if (muon_pt->size() > 0 && muonIsoSumDR04->at(0) < 0.25/*&& abs(muon_eta->at(0))<2.5*/) {
                            h_BER_LeadMuonEtaPhi_HFNHF_PassAllOtherFilters->Fill(muon_phi->at(0), muon_eta->at(0));
                        }  
                    }
                    if (allFilterPass) {
                        if (pt->size() > 0) {
                            h_BER_LeadJetEtaPhi_HFNHF_PassAllFilters->Fill(phi->at(0), eta->at(0));
                        }
                        if (muon_pt->size() > 0 && muonIsoSumDR04->at(0) < 0.25/*&& abs(muon_eta->at(0))<2.5*/) {
                            h_BER_LeadMuonEtaPhi_HFNHF_PassAllFilters->Fill(muon_phi->at(0), muon_eta->at(0));
                        }  
                    }
                }
                if (isHFNHF_just2) {
                    h_BER_PuppiMet_HFNHF_Without1->Fill(met);
                    if (Flag_hfNoisyHitsFilter) {
                        h_BER_PuppiMet_HFNHF_Without1_Pass->Fill(met);
                    }
                }
                if (isHFNHF_just1) {
                    h_BER_PuppiMet_HFNHF_Without2->Fill(met);
                    if (Flag_hfNoisyHitsFilter) {
                        h_BER_PuppiMet_HFNHF_Without2_Pass->Fill(met);
                    }
                }
            }


            if (met > 200) {

                // goodVertices
                h_BER_PuppiMet_Recommended_Flag_goodVertices -> Fill (met);
                h_BER_Nvtx_Recommended_Flag_goodVertices -> Fill (nv);
                if (pt->size() > 0) {
                    h_BER_LeadJetPt_Recommended_Flag_goodVertices->Fill(pt->at(0));
                    h_BER_LeadJetPhi_Recommended_Flag_goodVertices->Fill(phi->at(0));
                    h_BER_LeadJetEtaPhi_GVF->Fill(phi->at(0), eta->at(0));
                }
                if (muon_pt->size() > 0 && muonIsoSumDR04->at(0) < 0.25/*&&abs(muon_eta->at(0))<2.5*/) {
                    h_BER_LeadMuonPt_Recommended_Flag_goodVertices->Fill(muon_pt->at(0));
                    h_BER_LeadMuonPhi_Recommended_Flag_goodVertices->Fill(muon_phi->at(0));
                    h_BER_LeadMuonEtaPhi_GVF->Fill(muon_phi->at(0), muon_eta->at(0));
                }
                if (Flag_goodVertices) {
                    h_BER_PuppiMet_Recommended_Flag_goodVertices_pass -> Fill(met);
                    h_BER_Nvtx_Recommended_Flag_goodVertices_pass -> Fill (nv);
                    if (pt->size() > 0) {
                        h_BER_LeadJetPt_Recommended_Flag_goodVertices_pass->Fill(pt->at(0));
                        h_BER_LeadJetPhi_Recommended_Flag_goodVertices_pass->Fill(phi->at(0));
                        h_BER_LeadJetEtaPhi_GVF_PassThisFilter->Fill(phi->at(0), eta->at(0));
                    }
                    if (muon_pt->size() > 0&& muonIsoSumDR04->at(0) < 0.25/*&& abs(muon_eta->at(0))<2.5*/) {
                        h_BER_LeadMuonPt_Recommended_Flag_goodVertices_pass->Fill(muon_pt->at(0));
                        h_BER_LeadMuonPhi_Recommended_Flag_goodVertices_pass->Fill(muon_phi->at(0));
                        h_BER_LeadMuonEtaPhi_GVF_PassThisFilter->Fill(muon_phi->at(0), muon_eta->at(0));
                    }
                }
                if (exceptGVF) {
                    if (pt->size() > 0) {
                        h_BER_LeadJetEtaPhi_GVF_PassAllOtherFilters->Fill(phi->at(0), eta->at(0));
                    }
                    if (muon_pt->size() > 0&& muonIsoSumDR04->at(0) < 0.25/*&& abs(muon_eta->at(0))<2.5*/) {
                        h_BER_LeadMuonEtaPhi_GVF_PassAllOtherFilters->Fill(muon_phi->at(0), muon_eta->at(0));
                    }  
                }
                
                // EcalDeadCellTriggerPrimitiveFilter
                h_BER_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter -> Fill (met);
                h_BER_Nvtx_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter -> Fill (nv);
                if (pt->size() > 0) {
                    h_BER_LeadJetPt_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter->Fill(pt->at(0));
                    h_BER_LeadJetPhi_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter->Fill(phi->at(0));
                    h_BER_LeadJetEtaPhi_EDCTPF->Fill(phi->at(0), eta->at(0));
                }
                if (muon_pt->size() > 0 && muonIsoSumDR04->at(0) < 0.25/*&& abs(muon_eta->at(0))<2.5*/) {
                    h_BER_LeadMuonPt_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter->Fill(muon_pt->at(0));
                    h_BER_LeadMuonPhi_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter->Fill(muon_phi->at(0));
                    h_BER_LeadMuonEtaPhi_EDCTPF->Fill(muon_phi->at(0), muon_eta->at(0));
                }
                if (Flag_EcalDeadCellTriggerPrimitiveFilter) {
                    h_BER_PuppiMet_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass -> Fill(met);
                    h_BER_Nvtx_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass -> Fill (nv);
                    if (pt->size() > 0) {
                        h_BER_LeadJetPt_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass->Fill(pt->at(0));
                        h_BER_LeadJetPhi_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass->Fill(phi->at(0));
                        h_BER_LeadJetEtaPhi_EDCTPF_PassThisFilter->Fill(phi->at(0), eta->at(0));
                    }
                    if (muon_pt->size() > 0&& muonIsoSumDR04->at(0) < 0.25/*&& abs(muon_eta->at(0))<2.5*/) {
                        h_BER_LeadMuonPt_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass->Fill(muon_pt->at(0));
                        h_BER_LeadMuonPhi_Recommended_Flag_EcalDeadCellTriggerPrimitiveFilter_pass->Fill(muon_phi->at(0));
                        h_BER_LeadMuonEtaPhi_EDCTPF_PassThisFilter->Fill(muon_phi->at(0), muon_eta->at(0));
                    }
                }
                if (exceptEDCTPF) {
                    if (pt->size() > 0) {
                        h_BER_LeadJetEtaPhi_EDCTPF_PassAllOtherFilters->Fill(phi->at(0), eta->at(0));
                    }
                    if (muon_pt->size() > 0&& muonIsoSumDR04->at(0) < 0.25/*&& abs(muon_eta->at(0))<2.5*/) {
                        h_BER_LeadMuonEtaPhi_EDCTPF_PassAllOtherFilters->Fill(muon_phi->at(0), muon_eta->at(0));
                    }  
                }

                // eeBadScFilter
                h_BER_PuppiMet_Recommended_Flag_eeBadScFilter -> Fill (met);
                h_BER_Nvtx_Recommended_Flag_eeBadScFilter -> Fill (nv);
                if (pt->size() > 0) {
                    h_BER_LeadJetPt_Recommended_Flag_eeBadScFilter->Fill(pt->at(0));
                    h_BER_LeadJetPhi_Recommended_Flag_eeBadScFilter->Fill(phi->at(0));
                    h_BER_LeadJetEtaPhi_EBSNF->Fill(phi->at(0), eta->at(0));
                }
                if (muon_pt->size() > 0&& muonIsoSumDR04->at(0) < 0.25/*&&abs(muon_eta->at(0))<2.5*/) {
                    h_BER_LeadMuonPt_Recommended_Flag_eeBadScFilter->Fill(muon_pt->at(0));
                    h_BER_LeadMuonPhi_Recommended_Flag_eeBadScFilter->Fill(muon_phi->at(0));
                    h_BER_LeadMuonEtaPhi_EBSNF->Fill(muon_phi->at(0), muon_eta->at(0));
                }
                if (Flag_eeBadScFilter) {
                    h_BER_PuppiMet_Recommended_Flag_eeBadScFilter_pass -> Fill(met);
                    h_BER_Nvtx_Recommended_Flag_eeBadScFilter_pass -> Fill (nv);
                    if (pt->size() > 0) {
                        h_BER_LeadJetPt_Recommended_Flag_eeBadScFilter_pass->Fill(pt->at(0));
                        h_BER_LeadJetPhi_Recommended_Flag_eeBadScFilter_pass->Fill(phi->at(0));
                        h_BER_LeadJetEtaPhi_EBSNF_PassThisFilter->Fill(phi->at(0), eta->at(0));
                    }
                    if (muon_pt->size() > 0&& muonIsoSumDR04->at(0) < 0.25/*&& abs(muon_eta->at(0))<2.5*/) {
                        h_BER_LeadMuonPt_Recommended_Flag_eeBadScFilter_pass->Fill(muon_pt->at(0));
                        h_BER_LeadMuonPhi_Recommended_Flag_eeBadScFilter_pass->Fill(muon_phi->at(0));
                        h_BER_LeadMuonEtaPhi_EBSNF_PassThisFilter->Fill(muon_phi->at(0), muon_eta->at(0));
                    }
                }
                if (exceptEBSNF) {
                    if (pt->size() > 0) {
                        h_BER_LeadJetEtaPhi_EBSNF_PassAllOtherFilters->Fill(phi->at(0), eta->at(0));
                    }
                    if (muon_pt->size() > 0&& muonIsoSumDR04->at(0) < 0.25/*&& abs(muon_eta->at(0))<2.5*/) {
                        h_BER_LeadMuonEtaPhi_EBSNF_PassAllOtherFilters->Fill(muon_phi->at(0), muon_eta->at(0));
                    }  
                }

                // EcalDeadCellBoundaryEnergyFilter
                h_BER_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter -> Fill (met);
                h_BER_Nvtx_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter -> Fill (nv);
                if (pt->size() > 0) {
                    h_BER_LeadJetPt_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter->Fill(pt->at(0));
                    h_BER_LeadJetPhi_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter->Fill(phi->at(0));
                    h_BER_LeadJetEtaPhi_EDCBEF->Fill(phi->at(0), eta->at(0));
                }
                if (muon_pt->size() > 0&& muonIsoSumDR04->at(0) < 0.25/*&&abs(muon_eta->at(0)*/) {
                    h_BER_LeadMuonPt_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter->Fill(muon_pt->at(0));
                    h_BER_LeadMuonPhi_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter->Fill(muon_phi->at(0));
                    h_BER_LeadMuonEtaPhi_EDCBEF->Fill(muon_phi->at(0), muon_eta->at(0));
                }
                if (Flag_EcalDeadCellBoundaryEnergyFilter) {
                    h_BER_PuppiMet_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass -> Fill(met);
                    h_BER_Nvtx_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass -> Fill (nv);
                    if (pt->size() > 0) {
                        h_BER_LeadJetPt_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass->Fill(pt->at(0));
                        h_BER_LeadJetPhi_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass->Fill(phi->at(0));
                        h_BER_LeadJetEtaPhi_EDCBEF_PassThisFilter->Fill(phi->at(0), eta->at(0));
                    }
                    if (muon_pt->size() > 0&& muonIsoSumDR04->at(0) < 0.25/*&& abs(muon_eta->at(0)*/) {
                        h_BER_LeadMuonPt_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass->Fill(muon_pt->at(0));
                        h_BER_LeadMuonPhi_Recommended_Flag_EcalDeadCellBoundaryEnergyFilter_pass->Fill(muon_phi->at(0));
                        h_BER_LeadMuonEtaPhi_EDCBEF_PassThisFilter->Fill(muon_phi->at(0), muon_eta->at(0));
                    }
                }

                h_BER_PuppiMet -> Fill(met);
                h_BER_Nvtx -> Fill(nv);
                if(pt->size() > 0) {
                    h_BER_LeadJetPt -> Fill(pt->at(0));
                    h_BER_LeadJetPhi -> Fill(phi->at(0));
                    h_BER_LeadJetEtaPhi -> Fill(phi->at(0), eta->at(0));
                }
                if(muon_pt->size() > 0&& muonIsoSumDR04->at(0) < 0.25/*&& abs(muon_eta->at(0))<2.5*/) {
                    h_BER_LeadMuonPt -> Fill(muon_pt->at(0));
                    h_BER_LeadMuonPhi -> Fill(muon_phi->at(0));
		    h_BER_LeadMuoneta -> Fill(muon_eta->at(0));
                    h_BER_LeadMuonEtaPhi -> Fill(muon_phi->at(0), muon_eta->at(0));
                }
                
                if (allFilterPass) {

                    h_BER_PuppiMet_Recommended -> Fill(met);
                    h_BER_Nvtx_Recommended -> Fill(nv);
                    if(pt->size() > 0) {
                        h_BER_LeadJetPt_Recommended -> Fill(pt->at(0));
                        h_BER_LeadJetPhi_Recommended -> Fill(phi->at(0));
			if(met>300 && nef->at(0) > 0.8 ){
			h_BER_LeadJetEtaPhi_PassAllFilters->Fill(phi->at(0), eta->at(0));
			}
                        h_BER_LeadJetEtaPhi_GVF_PassAllFilters->Fill(phi->at(0), eta->at(0));
                        h_BER_LeadJetEtaPhi_EDCTPF_PassAllFilters->Fill(phi->at(0), eta->at(0));
                        h_BER_LeadJetEtaPhi_EBSNF_PassAllFilters->Fill(phi->at(0), eta->at(0));
                        h_BER_LeadJetEtaPhi_EDCBEF_PassAllFilters->Fill(phi->at(0), eta->at(0));
                    }
                    if(muon_pt->size() > 0&& muonIsoSumDR04->at(0) < 0.25/*&&abs(muon_eta->at(0))<2.5*/) {
                        h_BER_LeadMuonPt_Recommended -> Fill(muon_pt->at(0));
                        h_BER_LeadMuonPhi_Recommended -> Fill(muon_phi->at(0));
                        
                        h_BER_LeadMuonEtaPhi_GVF_PassAllFilters->Fill(muon_phi->at(0), muon_eta->at(0));
                        h_BER_LeadMuonEtaPhi_EDCTPF_PassAllFilters->Fill(muon_phi->at(0), muon_eta->at(0));
                        h_BER_LeadMuonEtaPhi_EBSNF_PassAllFilters->Fill(muon_phi->at(0), muon_eta->at(0));
                        h_BER_LeadMuonEtaPhi_EDCBEF_PassAllFilters->Fill(muon_phi->at(0), muon_eta->at(0));
                    }
                }
            }


            bool isDiJetEvent = false;
            if (pt->size() == 2 || (pt->size() > 2 && pt->at(2) < 25)) {
                if (pt->at(0) > 500 && pt->at(1) > 200) {
                    bool isLooseLepton = false;
                    if (muon_pt->size() >= 1 && muon_pt->at(0) > 10 && muon_looseId -> at(0) == 1) isLooseLepton = true;
                    if (ele_pt->size() >= 1 && ele_pt->at(0) > 10 && ele_vetoId -> at(0) == 1) isLooseLepton = true;

                    if (!isLooseLepton) isDiJetEvent = true;
                }
            }

            bool isMonoJetEvent = false;
            if (pt->size() == 1 || (pt->size() > 1 && pt->at(1) < 25)) {
                if (pt->at(0) > 100 && fabs(eta->at(0)) < 2.4) {
                    bool isLooseLepton = false;
                    if (muon_pt->size() >= 1 && muon_pt->at(0) > 10 && muon_looseId -> at(0) == 1) isLooseLepton = true;
                    if (ele_pt->size() >= 1 && ele_pt->at(0) > 10 && ele_vetoId -> at(0) == 1) isLooseLepton = true;

                    if (!isLooseLepton) isMonoJetEvent = true;
                }
            }

            if (isDiJetEvent && met > 250) {
                h_BER_PuppiMet_DiJetEvents_NoFilter->Fill(met);
                h_BER_LeadJetPt_DiJetEvents_NoFilter->Fill(pt->at(0));
                h_BER_LeadJetPhi_DiJetEvents_NoFilter->Fill(phi->at(0));
                h_BER_LeadJetEtaPhi_DiJetEvents_NoFilter->Fill(phi->at(0), eta->at(0));
                if (
                    Flag_goodVertices && 
                    PassBadPFMuonFilterDz_Update && 
                    Flag_globalSuperTightHalo2016Filter && 
                    Flag_EcalDeadCellTriggerPrimitiveFilter && 
                    Flag_BadPFMuonFilter && 
                    Flag_hfNoisyHitsFilter && 
                    Flag_eeBadScFilter && 
                    // Flag_ecalBadCalibFilter &&
		    // PassecalBadCalibFilter_Update
		    !isEBCFilter
                ) {

                    h_BER_PuppiMet_DiJetEvents_AllFilter->Fill(met);
                    h_BER_LeadJetPt_DiJetEvents_AllFilter->Fill(pt->at(0));
                    h_BER_LeadJetPhi_DiJetEvents_AllFilter->Fill(phi->at(0));
                    h_BER_LeadJetEtaPhi_DiJetEvents_AllFilter->Fill(phi->at(0), eta->at(0));
                }
            }

            if (isMonoJetEvent && met > 250) {
                h_BER_PuppiMet_MonoJetEvents_NoFilter->Fill(met);
                h_BER_LeadJetPt_MonoJetEvents_NoFilter->Fill(pt->at(0));
                h_BER_LeadJetPhi_MonoJetEvents_NoFilter->Fill(phi->at(0));
                h_BER_LeadJetEtaPhi_MonoJetEvents_NoFilter->Fill(phi->at(0), eta->at(0));
                if (
                    Flag_goodVertices && 
                    PassBadPFMuonFilterDz_Update && 
                    Flag_globalSuperTightHalo2016Filter && 
                    Flag_EcalDeadCellTriggerPrimitiveFilter && 
                    Flag_BadPFMuonFilter && 
                    Flag_hfNoisyHitsFilter && 
                    Flag_eeBadScFilter && 
                    //  Flag_ecalBadCalibFilter &&
                    //PassecalBadCalibFilter_Update
		      !isEBCFilter
                ) {

                    h_BER_PuppiMet_MonoJetEvents_AllFilter->Fill(met);
                    h_BER_LeadJetPt_MonoJetEvents_AllFilter->Fill(pt->at(0));
                    h_BER_LeadJetPhi_MonoJetEvents_AllFilter->Fill(phi->at(0));
                    h_BER_LeadJetEtaPhi_MonoJetEvents_AllFilter->Fill(phi->at(0), eta->at(0));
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
