#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>

#include "common.h"


void data_input(struct student *data, int num)
{
    int idx = 0;
    
    while(num-- > 0){
        printf("\nEnter data for student %d:\n", idx + 1);
        printf("First name: ");
        scanf("%19s", (data + idx)->name);
        printf("Last name: ");
        scanf("%19s", (data + idx)->lastname);
        printf("Course: ");
        scanf("%u", &(data + idx)->course);
        printf("Group: ");
        scanf("%9s", (data + idx)->group);
        idx++;
    }
    return;
}

