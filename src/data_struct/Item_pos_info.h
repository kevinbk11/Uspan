#ifndef ITEM_POS_INFO_H
#define ITEM_POS_INFO_H

// 函式宣告
struct ItemPosInfo {
    int sequence_id;
    int itemset_id;
    int index;
    ItemPosInfo() : sequence_id(0), itemset_id(0), index(0) {}
    ItemPosInfo(int _seq_id,int _itemset_id,int _index){
        sequence_id=_seq_id;
        itemset_id=_itemset_id;
        index=_index;
    }
    void print(){
        printf("seq_id:%d,tid:%d,index:%d\n",sequence_id,itemset_id,index);
    }
};

#endif // ITEM_POS_INFO_H