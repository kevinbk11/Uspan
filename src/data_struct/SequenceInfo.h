/* --- SequenceInfo.h --- */

/* ------------------------------------------
Author: LoveNyabi
Date: 2025/9/15
------------------------------------------ */

#ifndef SEQUENCEINFO_H
#define SEQUENCEINFO_H
#include<string>
#include<map>
#include<unordered_map>
#include<vector>
#include "data_struct/Item_pos_info.h"
class SequenceInfo {
public:
    SequenceInfo();
    ~SequenceInfo();
    std::string name="";
    int utility=0;
    void add_instance(int _utility,ItemPosInfo);
    std::map<int,std::vector<std::pair<int,ItemPosInfo>>> instances;
    std::unordered_map<int,int> max_utility_in_sequences;
private:

};

#endif // SEQUENCEINFO_H
