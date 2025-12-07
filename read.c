#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>

#include "common.h"



int read_from_file(struct student **data, const char *filename)
{
    int fd;
    int bytes_read = 1;
    int count = 0;
    struct student *tmp = NULL;
    
    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        printf("File open error: %i (%s)\n",
               errno, strerror(errno));
        return 0;
    }
    
    // Allocate initial memory for one student
    *data = (struct student *)malloc(sizeof(struct student));
    if (!(*data)) {
        printf("Memory allocation failed\n");
        close(fd);
        return 0;
    }
    
    while (bytes_read > 0) {
        bytes_read = read(fd, (*data) + count, sizeof(struct student));
        
        if (bytes_read == -1) {
            printf("File read error: %i (%s)\n",
                   errno, strerror(errno));
            close(fd);
            free(*data);
            *data = NULL;
            return 0;
        }
        
        if (bytes_read == 0) {
            break; // End of file
        }
        
        if (bytes_read < sizeof(struct student)) {
            printf("Error: incomplete record read\n");
            close(fd);
            free(*data);
            *data = NULL;
            return 0;
        }
        
        count++;
        tmp = (struct student *)realloc(*data, sizeof(struct student) * (count + 1));
        if (!tmp) {
            printf("Memory reallocation failed\n");
            close(fd);
            free(*data);
            *data = NULL;
            return count;
        }
        *data = tmp;
    }
    
    close(fd);
    
    // Resize to exact count
    if (count > 0) {
        tmp = (struct student *)realloc(*data, sizeof(struct student) * count);
        if (tmp) {
            *data = tmp;
        }
    }
    
    printf("Successfully read %d records from %s\n", count, filename);
    return count;
}

