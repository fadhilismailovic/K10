#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include "../src/model.hpp"
#include "../src/linked_list.hpp"
#include "../src/utils.hpp"
#include "../src/scoring.hpp"

static std::string esc(const std::string& s){
    std::string o; for(char c: s){ if(c=='\\') o+="\\\\"; else if(c=='"') o+="\\\""; else if(c=='\n') o+="\\n"; else o+=c; } return o;
}

int main(){
    Node* head=nullptr;
    LoadResult r = loadCSV("data/dataset_synthetic.csv", head);
    if(!r.ok){ std::cerr<<r.message<<"\n"; return 1; }
    hitungSemuaSkor(head);
    std::vector<Node*> ranking = collectValidNodes(head);
    selectionSortRanking(ranking);
    // build rank map by pointer/index
    // output JSON
    std::ofstream out("web/data.json");
    out<<std::fixed<<std::setprecision(6);
    out<<"{\n  \"meta\": {\"data_origin\":\"SYNTHETIC\",\"seed\":42,\"count\":"<<countNodes(head)<<",\"formula\":\"S = 0.50*M1 + 0.50*M2\"},\n";
    out<<"  \"records\": [\n";
    bool first=true;
    for(Node* cur=head; cur; cur=cur->next){
        const Candidate& c=cur->data;
        if(!first) out<<",\n";
        first=false;
        out<<"    {";
        out<<"\"id\":\""<<esc(c.id)<<"\",";
        out<<"\"nama\":\""<<esc(c.nama)<<"\",";
        out<<"\"stok\":"<<c.stok<<",";
        out<<"\"minimum\":"<<c.minimum<<",";
        out<<"\"sisa_hari\":"<<c.sisaHari<<",";
        out<<"\"kebutuhan\":"<<c.kebutuhan<<",";
        out<<"\"tersedia\":"<<c.tersedia<<",";
        out<<"\"penerima\":"<<c.penerima<<",";
        out<<"\"urgensi_level\":"<<c.urgensiLevel<<",";
        out<<"\"status\":\""<<esc(c.status)<<"\",";
        out<<"\"catatan\":\""<<esc(c.catatan)<<"\"";
        out<<"}";
    }
    out<<"\n  ]\n}\n";
    out.close();
    clearList(head);
    std::cout<<"web/data.json written\n";
    return 0;
}
