#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "point_list.h"

void add_point(intrusive_list *list, int x, int y) {
    point *p = malloc(sizeof(point));
    if (!p) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    p->x = x;
    p->y = y;
    add_node(list, &p->node);
}

void remove_point(intrusive_list *list, int x, int y) {
    intrusive_node *current = list->head.next;
    while (current != &list->head) {
        point *p = container_of(current, point, node);
        intrusive_node *next = current->next;
        if (p->x == x && p->y == y) {
            remove_node(list, current);
            free(p);
        }
        current = next;
    }
}

void remove_all_points(intrusive_list *list) {
    intrusive_node *current = list->head.next;
    while (current != &list->head) {
        point *p = container_of(current, point, node);
        intrusive_node *next = current->next;
        remove_node(list, current);
        free(p);
        current = next;
    }
}

void load_text(intrusive_list *list, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        fprintf(stderr, "Cannot open file: %s\n", filename);
        return;
    }
    
    int x, y;
    while (fscanf(f, "%d %d", &x, &y) == 2) {
        add_point(list, x, y);
    }
    
    fclose(f);
}

void load_bin(intrusive_list *list, const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        fprintf(stderr, "Cannot open file: %s\n", filename);
        return;
    }
    
    unsigned char bytes[6];
    while (fread(bytes, 1, 6, f) == 6) {
        int x = bytes[0] | (bytes[1] << 8) | (bytes[2] << 16);
        if (bytes[2] & 0x80) {
            x |= 0xFF000000;
        }
        
        int y = bytes[3] | (bytes[4] << 8) | (bytes[5] << 16);
        if (bytes[5] & 0x80) {
            y |= 0xFF000000;
        }
        
        add_point(list, x, y);
    }
    
    fclose(f);
}

void save_text(intrusive_list *list, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        fprintf(stderr, "Cannot open file: %s\n", filename);
        return;
    }
    
    apply(list, save_point_text, f);
    fclose(f);
}

void save_bin(intrusive_list *list, const char *filename) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "Cannot open file: %s\n", filename);
        return;
    }
    
    apply(list, save_point_bin, f);
    fclose(f);
}

void print_point(intrusive_node *node, void *data) {
    point *p = container_of(node, point, node);
    char *fmt = (char *)data;
    printf(fmt, p->x, p->y);
}

void count_point(intrusive_node *node, void *data) {
    (void)node;
    int *count = (int *)data;
    (*count)++;
}

void save_point_text(intrusive_node *node, void *data) {
    point *p = container_of(node, point, node);
    FILE *f = (FILE *)data;
    fprintf(f, "%d %d\n", p->x, p->y);
}

void save_point_bin(intrusive_node *node, void *data) {
    point *p = container_of(node, point, node);
    FILE *f = (FILE *)data;
    
    int x = p->x;
    unsigned char x_bytes[3] = {
        (unsigned char)(x & 0xFF),
        (unsigned char)((x >> 8) & 0xFF),
        (unsigned char)((x >> 16) & 0xFF)
    };
    
    int y = p->y;
    unsigned char y_bytes[3] = {
        (unsigned char)(y & 0xFF),
        (unsigned char)((y >> 8) & 0xFF),
        (unsigned char)((y >> 16) & 0xFF)
    };
    
    fwrite(x_bytes, 1, 3, f);
    fwrite(y_bytes, 1, 3, f);
}
