#include <iostream>
#include <vector>
#include <map>
#include "read_file/read_db.h"
#include "data_struct/Sequence.h"
#include "Uspan.h"
#include <chrono>
using namespace std;
int threshold=95;
vector<Sequence> db;
vector<int> seq_util;
unordered_map<int,int> ex_util_map;
void db_print(){
    for(auto it=db.begin();it!=db.end();++it){
        it->print_seq();
    }
    for(auto su:seq_util){
        cout<<su<<endl;
    }
    cout<<endl;
}
int main() {
    read_database("src/jzwpaper_db.txt",db,seq_util,item_pos_map);
    read_ex_util("src/jzwpaper_utb.txt",ex_util_map);
    //db_print();
    int total=0;    
    for(int times=0;times<100;times++){
        build_utility_mat(db,ex_util_map,seq_util);
        map<int,SequenceInfo> seqs_info=build_1seq_info(db,ex_util_map);
        auto start_time = std::chrono::high_resolution_clock::now();
        for(auto seq_info_pair:seqs_info){

            SequenceInfo* seq_info=&(seq_info_pair.second);
            seq_info->name=to_string(seq_info_pair.first);
            if(seq_info->utility>=threshold){
                //cout<<seq_info->name<<":"<<seq_info->utility<<endl;
                h++;
            }
            Uspan(seq_info,&db,&seq_util,threshold);
        }
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
        //std::cout << "演算法執行時間： " << duration.count() << " 微秒" << std::endl;
        total+=duration.count();
    }
    std::cout << "演算法執行時間： " << total/100 << " 微秒" << std::endl;
    /*cout<<"start"<<endl;

    for(string str:s){
        cout<<str<<endl;
    }*/
   //for(auto z:s)cout<<z<<endl;

}