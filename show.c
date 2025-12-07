#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>

#include "common.h"



void data_show(struct student *data, int num)
{
    int idx = 0;
    
    printf("\nName                | LastName            | Course | Group\n");
    printf("--------------------|---------------------|--------|----------\n");
    while(num-- > 0){
        printf("%-20s| %-20s| %-7u| %-10s\n", 
               (data + idx)->name,
               (data + idx)->lastname,
               (data + idx)->course,
               (data + idx)->group);
        idx++;
    }
    printf("Total students: %d\n", idx);
}

