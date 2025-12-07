#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>

#include "common.h"



void append_to_file(struct student *data, int num, const char *filename)
{
    int fd;
    int total_bytes = 0;
    int bytes_written = 0;
    
    fd = open(filename, O_CREAT | O_APPEND | O_WRONLY, 0644);
    if (fd == -1) {
        printf("File open error: %i (%s)\n",
               errno, strerror(errno));
        return;
    }
    
    for (int i = 0; i < num; i++) {
        bytes_written = write(fd, data + i, sizeof(struct student));
        if (bytes_written == -1) {
            printf("File write error: %i (%s)\n",
                   errno, strerror(errno));
            close(fd);
            return;
        }
        total_bytes += bytes_written;
    }
    
    close(fd);
    printf("Successfully appended %d students to %s (%i bytes)\n",
           num, filename, total_bytes);
}
