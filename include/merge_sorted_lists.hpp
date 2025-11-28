#pragma once
#include "forward_list.hpp"

template <class T>
ForwardList<T> merge_sorted_lists(ForwardList<T>& list1, ForwardList<T>& list2) {
    ForwardList<T> result;
    
    if (list1.empty()) return list2;
    if (list2.empty()) return list1;
    
    auto it1 = list1.begin();
    auto it2 = list2.begin();
    
    if (*it1 <= *it2) {
        result.push_front(*it1);
        ++it1;
    } else {
        result.push_front(*it2);
        ++it2;
    }
    
    auto result_it = result.begin();
    
    while (it1 != list1.end() && it2 != list2.end()) {
        if (*it1 <= *it2) {
            result.insert_after(result_it, *it1);
            ++it1;
        } else {
            result.insert_after(result_it, *it2);
            ++it2;
        }
        ++result_it;
    }
    
    while (it1 != list1.end()) {
        result.insert_after(result_it, *it1);
        ++it1;
        ++result_it;
    }
    
    while (it2 != list2.end()) {
        result.insert_after(result_it, *it2);
        ++it2;
        ++result_it;
    }
    
    return result;
}