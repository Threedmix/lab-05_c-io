#include "clist.h"

void init_list(intrusive_list *list) {
    list->head.next = &(list->head);
    list->head.prev = &(list->head);
}

void add_node(intrusive_list *list, intrusive_node *node) {
    intrusive_node *last = list->head.prev;
    
    node->next = &list->head;
    node->prev = last;
    last->next = node;
    list->head.prev = node;
}

void remove_node(intrusive_list *list, intrusive_node *node) {
    (void)list; 
    node->prev->next = node->next;
    node->next->prev = node->prev;
}

void apply(intrusive_list *list, void (*op)(intrusive_node *node, void *data), void *data) {
    intrusive_node *current = list->head.next;
    
    while (current != &(list->head)) {
        intrusive_node *next = current->next;
        op(current, data);
        current = next;
    }
}

int get_length(intrusive_list *list) {
    int count = 0;
    intrusive_node *current = list->head.next;
    while (current != &(list->head)) {
        count++;
        current = current->next;
    }
    return count;
}
