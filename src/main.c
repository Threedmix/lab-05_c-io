#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "point_list.h"

int main(int argc, char *argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s (loadtext|loadbin) <infile> <action...>\n", argv[0]);
        return 1;
    }
    
    intrusive_list list;
    init_list(&list);
    
    if (strcmp(argv[1], "loadtext") == 0) {
        load_text(&list, argv[2]);
    } else if (strcmp(argv[1], "loadbin") == 0) {
        load_bin(&list, argv[2]);
    } else {
        fprintf(stderr, "Unknown load type: %s\n", argv[1]);
        remove_all_points(&list);
        return 1;
    }
    
    int i = 3;
    while (i < argc) {
        if (strcmp(argv[i], "savetext") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Missing filename for savetext\n");
                break;
            }
            save_text(&list, argv[i + 1]);
            i += 2;
        } else if (strcmp(argv[i], "savebin") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Missing filename for savebin\n");
                break;
            }
            save_bin(&list, argv[i + 1]);
            i += 2;
        } else if (strcmp(argv[i], "print") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Missing format for print\n");
                break;
            }
            apply(&list, print_point, argv[i + 1]);
            printf("\n");
            i += 2;
        } else if (strcmp(argv[i], "count") == 0) {
            int count = 0;
            apply(&list, count_point, &count);
            printf("%d\n", count);
            i += 1;
        } else {
            fprintf(stderr, "Unknown action: %s\n", argv[i]);
            i += 1;
        }
    }
    
    remove_all_points(&list);
    return 0;
}
