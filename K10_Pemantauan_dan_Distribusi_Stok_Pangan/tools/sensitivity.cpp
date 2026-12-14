#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <cmath>
#include "../src/model.hpp"
#include "../src/linked_list.hpp"
#include "../src/utils.hpp"
#include "../src/scoring.hpp"

struct W { double wStok,wRasio,wSisa, wDef,wPen,wUrg; double wm1,wm2; std::string name; };

static void scoreWith(Node* head, const W& w){
    // recompute with custom weights but same min-max and same rules
    ScoreContext ctx; buildContext(head, ctx);
    for(Node* cur=head; cur; cur=cur->next){
        Candidate& c = cur->data;
        if(c.status!="VALID"){ c.scored=false; continue; }
        if(c.minimum>0) c.rasio=c.stok/c.minimum;
        c.defisit=c.kebutuhan-c.tersedia; if(c.defisit<0) c.defisit=0;
        c.skorStok=skorCost(c.stok,ctx.stok);
        c.skorRasio=skorCost(c.rasio,ctx.rasio);
        c.skorSisaHari=skorCost(c.sisaHari,ctx.sisaHari);
        c.skorDefisit=skorUrgency(c.defisit,ctx.defisit);
        c.skorPenerima=skorUrgency((double)c.penerima,ctx.penerima);
        c.skorUrgensi=skorOrdinalUrgensi(c.urgensiLevel);
        c.m1 = w.wStok*c.skorStok + w.wRasio*c.skorRasio + w.wSisa*c.skorSisaHari;
        c.m2 = w.wDef*c.skorDefisit + w.wPen*c.skorPenerima + w.wUrg*c.skorUrgensi;
        c.s = w.wm1*c.m1 + w.wm2*c.m2;
        c.kategori = kategoriDariS(c.s);
        c.scored=true;
    }
}

int main(){
    Node* head=nullptr;
    LoadResult r = loadCSV("data/dataset_synthetic.csv", head);
    if(!r.ok){ std::cerr<<"load fail\n"; return 1; }
    std::vector<W> scenarios = {
        {0.50,0.30,0.20, 0.50,0.30,0.20, 0.50,0.50, "BASELINE"},
        {0.40,0.30,0.30, 0.50,0.30,0.20, 0.50,0.50, "M1_sisa_lebih_berat"},
        {0.60,0.20,0.20, 0.50,0.30,0.20, 0.50,0.50, "M1_stok_lebih_berat"},
        {0.50,0.30,0.20, 0.60,0.20,0.20, 0.50,0.50, "M2_defisit_lebih_berat"},
        {0.50,0.30,0.20, 0.40,0.40,0.20, 0.50,0.50, "M2_penerima_lebih_berat"},
        {0.50,0.30,0.20, 0.50,0.30,0.20, 0.60,0.40, "Final_M1_lebih_berat"},
        {0.50,0.30,0.20, 0.50,0.30,0.20, 0.40,0.60, "Final_M2_lebih_berat"}
    };

    std::vector<std::vector<std::string>> tops;
    for(auto &w: scenarios){
        // need fresh scores on same nodes
        // clear scores
        for(Node* c=head;c;c=c->next){ c->data.scored=false; c->data.m1=c->data.m2=c->data.s=0; }
        scoreWith(head,w);
        std::vector<Node*> arr = collectValidNodes(head);
        selectionSortRanking(arr);
        std::vector<std::string> ids;
        for(size_t i=0;i<arr.size() && i<10;i++) ids.push_back(arr[i]->data.id);
        tops.push_back(ids);
        std::cout<<"SCENARIO="<<w.name<<"\n";
        for(size_t i=0;i<arr.size() && i<10;i++){
            auto &c=arr[i]->data;
            std::cout<<"  "<<(i+1)<<". "<<c.id<<" S="<<std::fixed<<std::setprecision(2)<<c.s<<" M1="<<c.m1<<" M2="<<c.m2<<" "<<c.kategori<<"\n";
        }
    }
    // compare to baseline
    std::cout<<"--- RANK CHANGES VS BASELINE (top10) ---\n";
    for(size_t s=1;s<scenarios.size();++s){
        int samePos=0; int inTop=0;
        for(size_t i=0;i<tops[0].size() && i<tops[s].size(); ++i){ if(tops[0][i]==tops[s][i]) samePos++; }
        for(auto &id: tops[s]){ if(std::find(tops[0].begin(), tops[0].end(), id)!=tops[0].end()) inTop++; }
        std::cout<<scenarios[s].name<<": same_position="<<samePos<<"/10, overlap_top10="<<inTop<<"/10\n";
    }
    clearList(head);
    return 0;
}
