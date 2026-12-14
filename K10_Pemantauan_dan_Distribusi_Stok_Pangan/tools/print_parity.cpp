#include <iostream>
#include <iomanip>
#include <vector>
#include "../src/model.hpp"
#include "../src/linked_list.hpp"
#include "../src/utils.hpp"
#include "../src/scoring.hpp"

static Candidate mk(const std::string& id,double stok,double minimum,double sisa,double kebutuhan,double tersedia,int penerima,int urg){
    Candidate c; c.id=id; c.nama=id; c.stok=stok; c.minimum=minimum; c.sisaHari=sisa; c.kebutuhan=kebutuhan; c.tersedia=tersedia; c.penerima=penerima; c.urgensiLevel=urg; c.dataOrigin="SYNTHETIC"; c.seed=42;
    computeDerived(c); std::string r; c.status=validateCandidate(c,r); c.catatan=r; return c;
}
int main(){
    Node* head=nullptr;
    insertBack(head, mk("V1",100,100,10,100,100,100,2));
    insertBack(head, mk("V2",50,100,5,200,50,200,4));
    insertBack(head, mk("V3",200,100,20,50,50,50,0));
    insertBack(head, mk("V4",0,100,1,100,0,150,3));
    insertBack(head, mk("V5",100,100,10,100,100,100,2));
    hitungSemuaSkor(head);
    std::vector<Node*> ranking = collectValidNodes(head);
    selectionSortRanking(ranking);
    std::cout<<std::fixed<<std::setprecision(6);
    for(Node* cur=head; cur; cur=cur->next){
        const Candidate& c=cur->data;
        std::cout<<c.id<<"|"<<c.status<<"|"<<c.skorStok<<"|"<<c.skorRasio<<"|"<<c.skorSisaHari<<"|"<<c.skorDefisit<<"|"<<c.skorPenerima<<"|"<<c.skorUrgensi<<"|"<<c.m1<<"|"<<c.m2<<"|"<<c.s<<"|"<<c.kategori<<"\n";
    }
    std::cout<<"RANKING:";
    for(size_t i=0;i<ranking.size();++i){ std::cout<<(i?" > ":" ")<<ranking[i]->data.id; }
    std::cout<<"\n";
    clearList(head);
    return 0;
}
