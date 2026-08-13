#include "ADTSet.h"
#include <stddef.h>

int compare(Pointer a, Pointer b){
    return *(int*)a - *(int*)b;
}


Pointer set_find_eq_or_greater(Set set, Pointer value){
    if(set_size(set) == 0)
        return NULL;

    Pointer val = set_find(set, value);
    if(val != NULL){
        return val;
    }else{

        set_insert(set, value);
        Set new_set = set_create(compare, NULL);
        for(SetNode node = set_first(set); node != SET_EOF; node = set_next(set, node)){
            set_insert(new_set, set_node_value(set, node));
        }
        SetNode node = set_find_node(new_set, value);
        if(set_next(new_set, node) != SET_EOF){

            Pointer next_val = set_node_value(new_set, set_next(new_set, node));
            set_remove(set, value);
            set_destroy(new_set);
            return next_val;
            
        }else{
            set_remove(set, value);
            set_destroy(new_set);
            return NULL;
        }
    }
}

Pointer set_find_eq_or_smaller(Set set, Pointer value){
    if(set_size(set) == 0)
        return NULL;

    Pointer val = set_find(set, value);
    if(val != NULL){
        return val;
    }else{

        set_insert(set, value);
        Set new_set = set_create(compare, NULL);
        for(SetNode node = set_first(set); node != SET_EOF; node = set_next(set, node)){
            set_insert(new_set, set_node_value(set, node));
        }
        SetNode node = set_find_node(new_set, value);
        if(set_previous(new_set, node) != SET_BOF){

            Pointer next_val = set_node_value(new_set, set_previous(new_set, node));
            set_remove(set, value);
            set_destroy(new_set);
            return next_val;
            
        }else{
            set_remove(set, value);
            set_destroy(new_set);
            return NULL;
        }
    }
}
