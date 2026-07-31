#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, char *argv[]){
    char *src = argv[1];
    char *dst = argv[2];

    int srcfd = open(src, O_RDONLY);
    if(srcfd == -1){
        perror("open source");
        return 1;
    }

    int dstfd = open(dst, O_WRONLY | O_CREAT | O_EXCL, 0644);
    if(dstfd == -1){
        perror("open destination");
        close(srcfd);
        return 1;
    }

    // buffer
    char buffer[4096];
    ssize_t bytesRead;

    while((bytesRead = read(srcfd, buffer, sizeof(buffer))) > 0){
        
        ssize_t totalWritten = 0;
        
        while(totalWritten < bytesRead){
            
            ssize_t bytesWritten = write(dstfd, buffer + totalWritten, 
                bytesRead - totalWritten);
            
            if(bytesWritten == -1){
                perror("write");
                close(srcfd);
                close(dstfd);
                return 1;
            }
            
            totalWritten += bytesWritten;
        }
    }

    if(bytesRead == -1){
        perror("read");
        return 1;
    }

    close(srcfd);
    close(dstfd);

    return 0;
}