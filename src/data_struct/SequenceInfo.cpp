/* --- SequenceInfo.cpp --- */

/* ------------------------------------------
author: LoveNyabi
date: 2025/9/15
------------------------------------------ */

#include "SequenceInfo.h"

SequenceInfo::SequenceInfo() {
    // Constructor
}

SequenceInfo::~SequenceInfo() {
    // Destructor
}
void SequenceInfo::add_instance(int _utility,ItemPosInfo item_pos_info){
    int u=max_utility_in_sequences[item_pos_info.sequence_id];
    if(_utility>u){
        int old_utility=max_utility_in_sequences[item_pos_info.sequence_id];
        max_utility_in_sequences[item_pos_info.sequence_id]=_utility;
        utility+=_utility-old_utility;
    }
        
    instances[item_pos_info.sequence_id].push_back(std::pair(_utility,item_pos_info));
}