#ifndef USPAN_H
#define USPAN_H
#include<unordered_map>
#include<vector>
#include "data_struct/Sequence.h"
#include "data_struct/SequenceInfo.h"
#include<iostream>
#include<unordered_set>
#include<map>
#include<set>
// 函式宣告
unordered_map<int,map<int,unordered_map<int,pair<int,int>>>> utility_mat;
unordered_map<int,unordered_map<int,unordered_map<int,ItemPosInfo>>> item_pos_map;
void set_item_pos_map(unordered_map<int,unordered_map<int,unordered_map<int,ItemPosInfo>>> _item_pos_map){
    item_pos_map=_item_pos_map;
}
void build_utility_mat(vector<Sequence> db,unordered_map<int,int> ex_util_map,vector<int> seq_util){
    int seq_id=1;
    for(Sequence seq:db){
        map<int,unordered_map<int,pair<int,int>>> matrix;
        int itemset_id=1;
        for(Itemset itemset:seq.itemsets){
            std::unordered_set<int> s;
            
            vector<int> total_vec;
            for(auto item:itemset.item){
                matrix[item.first][itemset_id]=pair(item.second*ex_util_map[item.first],0);
            }
            itemset_id++;
            
            int total_util=seq_util[seq_id-1];
            for(int i=1;i<itemset_id;i++){
                for(auto p:matrix){
                    total_util-=matrix[p.first][i].first;
                    matrix[p.first][i].second=total_util;
                }
            }
            utility_mat[seq_id]=matrix;
        }
        seq_id++;
    }
}
map<int,SequenceInfo> build_1seq_info(vector<Sequence> db,unordered_map<int,int> ex_util_map){
    map<int,SequenceInfo> seqs_info;
    for(int sid=0;sid<db.size();sid++){
        Sequence *seq = &db[sid];
        vector<Itemset>* itemsets = &seq->itemsets;
        for(int tid=0;tid<itemsets->size();tid++){
            Itemset* itemset = &itemsets->at(tid);
            for(int item_index=0;item_index<itemset->item.size();item_index++){
               auto *item = &itemset->item[item_index];
               int item_name=item->first;
               int num = item->second;
               int utility = num*ex_util_map[item_name];
               seqs_info[item_name].add_instance(utility,ItemPosInfo(sid+1,tid+1,item_index+1));
            }
        }
    }
    return seqs_info;
}
void remove_umpromising_items(map<int,vector<ItemPosInfo>>* list,vector<int>* seq_util,int threshold){
    set<int> removed;
    for(auto p:*list){
        int item=p.first;
        vector<ItemPosInfo>* instances_position=&(p.second);
        unordered_set<int> appear_in_seq;
        for(auto pos:*instances_position){
            appear_in_seq.insert(pos.sequence_id);
        }
        int SWU=0;
        for(auto seq_id:appear_in_seq){
            SWU+=seq_util->at(seq_id-1);
        }
        if(SWU<threshold)removed.insert(p.first);
    }
    for(auto item:removed)list->erase(item);
}
pair<unordered_map<int,int>,SequenceInfo> I_concatenate(SequenceInfo* seq_info,int new_item, vector<ItemPosInfo> items_pos_info){
    SequenceInfo new_seq_info;
    new_seq_info.name=seq_info->name+to_string(new_item);
    unordered_map<int,int> depth_pruning_max;
    for(auto instances:seq_info->instances){
        int seq_id=instances.first;
        for(auto instance:instances.second){
            int seq_u=instance.first;
            ItemPosInfo* pos_info = &instance.second;
            map<int,unordered_map<int,pair<int,int>>>* matrix = &utility_mat[seq_id];
            if(matrix->find(new_item)!=matrix->end()){
                pair<int,int> data= matrix->at(new_item).at(pos_info->itemset_id);
                int item_u=data.first;
                int rem=data.second;
                if(item_u!=0){
                    new_seq_info.add_instance(seq_u+item_u,item_pos_map[new_item][seq_id][pos_info->itemset_id]);
                    if(depth_pruning_max[seq_id]<rem+seq_u+item_u)depth_pruning_max[seq_id]=rem+seq_u+item_u;
                    //item_pos_map[new_item][seq_id][pos_info->itemset_id].print();
                }
            }
        }
    }
    return pair(depth_pruning_max,new_seq_info);
}
int call=0;
pair<unordered_map<int,int>,SequenceInfo> S_concatenate(SequenceInfo* seq_info,int new_item, vector<ItemPosInfo> items_pos_info){
    call++;
    SequenceInfo new_seq_info;
    new_seq_info.name=seq_info->name+"|"+to_string(new_item);
    unordered_map<int,int> depth_pruning_max;
    for(auto instances:seq_info->instances){
        int seq_id=instances.first;
        for(auto instance:instances.second){
            int seq_u=instance.first;
            ItemPosInfo* pos_info = &instance.second;
            map<int,unordered_map<int,pair<int,int>>>* matrix = &utility_mat[seq_id];
            if(matrix->find(new_item)!=matrix->end()){
                //pos_info->print();
                for(int tid=pos_info->itemset_id+1;tid<=utility_mat[seq_id][new_item].size();tid++){
                    
                    pair<int,int> data= matrix->at(new_item).at(tid);
                    int item_u=data.first;
                    int rem=data.second;
                    if(item_u!=0){
                        new_seq_info.add_instance(seq_u+item_u,item_pos_map[new_item][seq_id][tid]);
                        if(depth_pruning_max[seq_id]<rem+seq_u+item_u)depth_pruning_max[seq_id]=rem+seq_u+item_u;
                    }
                }

            }
        }
    }
    return pair(depth_pruning_max,new_seq_info);
}
int t=0;
int h=0;
void Uspan(SequenceInfo *seq_info,vector<Sequence>* db,vector<int>* seq_util,int threshold){
    t++;
    map<int,vector<ItemPosInfo>> ilist;
    //put I-Concatenation items into ilist
    for(auto pos:seq_info->instances){
        int seq_id=pos.first;
        for(auto p:pos.second){
            int utility = p.first;
            ItemPosInfo ipi = p.second;
            vector<Itemset>* itemsets = &db->at(ipi.sequence_id-1).itemsets;
            for(int item_index=ipi.index;item_index<itemsets->at(ipi.itemset_id-1).item.size();item_index++){
                ilist[itemsets->at(ipi.itemset_id-1).item[item_index].first].push_back(ipi);
            }
        }
    }
    //--------------------------------------

    //remove unpromising items in ilist
    remove_umpromising_items(&ilist,seq_util,threshold);
    //

    //put S-Concatenation items into slist
    map<int,vector<ItemPosInfo>> slist;
    for(auto pos:seq_info->instances){
        int seq_id=pos.first;
        for(auto p:pos.second){
            int utility = p.first;
            ItemPosInfo ipi = p.second;
            vector<Itemset>* itemsets = &db->at(ipi.sequence_id-1).itemsets;
            for(int tid=ipi.itemset_id;tid<itemsets->size();tid++){
                for(int index=0;index<itemsets->at(tid).item.size();index++){
                    slist[itemsets->at(tid).item[index].first].push_back(ipi);
                }
            }
        }
    }
    //---------------------------------

    //remove unpromising items in slist
    remove_umpromising_items(&slist,seq_util,threshold);
    //


    for(auto il:ilist){
        auto new_seq_info=I_concatenate(seq_info,il.first,il.second);
        if(new_seq_info.second.utility>=threshold){
            //cout<<new_seq_info.second.name<<":"<<new_seq_info.second.utility<<endl;
            h++;
        }
        int depth_pruning=0;
        for(auto map:new_seq_info.first){
            depth_pruning+=map.second;
        }
        if(depth_pruning>=threshold)
            Uspan(&new_seq_info.second,db,seq_util,threshold);
    }


    for(auto il:slist){
        auto new_seq_info=S_concatenate(seq_info,il.first,il.second);
        if(new_seq_info.second.utility>=threshold){
            //cout<<new_seq_info.second.name<<":"<<new_seq_info.second.utility<<endl;
            h++;
        }
        int depth_pruning=0;
        for(auto map:new_seq_info.first){
            depth_pruning+=map.second;
        }
        if(depth_pruning>=threshold)
            Uspan(&new_seq_info.second,db,seq_util,threshold);
    }
}

#endif // USPAN_H