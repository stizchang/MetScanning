#include<stdio.h>
#include <bits/stdc++.h>
using namespace std;

void jobfilemakerLXP_NFR_2022() {

 
  // TString Filenames[] = { "SingleMuon","DoubleMuon","EGamma","JetMet","JetHT"};
  TString Filenames[] = { "SingleMuon","EGamma","JetMET","DoubleMuon","JetHT"};
  TString Eras[] = {"C","D","E"};
    TString Dataset = "2022";
    TString MetString = "PuppiMet";// "PFMet";////

    int nfile = sizeof(Filenames)/sizeof(Filenames[0]);
    for (int ii=0; ii<nfile; ii++) {

        int nEra = sizeof(Eras)/sizeof(Eras[0]);
        for (int jj=0; jj<nEra; ++jj) {

            TString Era = Eras[jj];
            TString filenamestring = Filenames[ii]+"_era"+Era+"_"+Dataset;
            TString namestring = MetString + "_" + Filenames[ii] + "_" + Dataset + "_" + Era;

            ifstream input_file;
            input_file.open("FILELIST_2022/" + filenamestring + "_rereco.log");

            int count = 0;
            string line;
            while (getline(input_file, line))
                count++;
            std::cout << "files count: " << count <<'\t'<<filenamestring<< std::endl;

            fstream file3;
            char name_buffer3[512];
            file3.open("shscript/condor_" + namestring + ".sh", ios::out);

            int step = 10;
            for(int i=0; i<=count; i=i+step) {
                
                int j = i + step;

                fstream file;
                char name_buffer[512];
                sprintf(name_buffer, "execute/execute_" + namestring + "_%d_%d.sh", i, j);
                file.open(name_buffer, ios::out);
                if (!file) {
                    cout << "Error in creating file!!!" << endl;
                    return 0;
                }
                file << "#!/bin/bash\n"
                     << "source /cvmfs/cms.cern.ch/cmsset_default.sh\n"
                     << "export X509_USER_PROXY=/afs/cern.ch/work/s/stizchan/Run3_MET/CMSSW_10_6_20/src/x509up_u135743/\n"
                     << "cd /afs/cern.ch/work/s/stizchan/Run3_MET/CMSSW_10_6_20/src\n"
                     << "eval `scramv1 runtime -sh`\n"
		     << "./ana_" << MetString << "_NFR_" << Filenames[ii] << ".exe  " << i << " " << j <<" FILELIST_2022/"+Filenames[ii]+"_era"+Era+"_"+Dataset+"_rereco.log\n";
		
                cout << "execute created successfully." << endl;
                file.close();

                fstream file1;
                char name_buffer1[512];
                sprintf(name_buffer1, "submit/submit_" + namestring + "_%d_%d.sh", i, j);
                file1.open(name_buffer1, ios::out);
                if (!file1) {
                    cout << "Error in creating file!!!" << endl;
                    return 0;
                }
                file1 << "executable = execute/execute_" << namestring << "_" << i << "_" << j << ".sh\n"
                      << "log = log/" << namestring << "_" << i << "_" << j << ".log\n"
                      << "output = out/"<< namestring << "_" << i << "_" << j << ".out\n"
                      << "error = err/" << namestring << "_" << i << "_" << j <<".error\n"
                      << "+JobFlavour = \"longlunch\"\n"
                      << "queue";
                cout <<"sub created successfully." << endl;
                file1.close();

                file3 << "condor_submit " << name_buffer1 << endl;
            }

        }
           
    }
    return 0;
}

