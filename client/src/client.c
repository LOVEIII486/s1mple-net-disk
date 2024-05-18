#include <my_header.h>
#include "command.h"
#define BUFFER_SIZE 1024
int downloadFile(int netFd)
{

    // 读取文件长度
    off_t file_size = 0;
    recv(netFd, &file_size, sizeof(off_t), MSG_WAITALL);
    printf("file_size : %ld \n", file_size);

    int file_name_len;
    recv(netFd, &file_name_len, sizeof(int), MSG_WAITALL);
    char buf_name[60] = {0};
    recv(netFd, buf_name, file_name_len, MSG_WAITALL);

    int file_fd = open(buf_name, O_RDWR | O_CREAT, 0666);

    // 数据传输标记:记录接收数据量
    off_t cursize = 0;          // 当前接收
    off_t last_update_size = 0; // 每更新一次百分比增加

    while (1)
    {
        char buf[1000] = {0};
        ssize_t res = recv(netFd, buf, sizeof(buf), MSG_DONTWAIT);
 
        if (res == -1)
        {
            printf("file over \n");
            break;
        }
        write(file_fd, buf, res);

        // 记录当前接收的文件大小
        cursize += res;
        // 计算相比上一次打印, 增加的百分比
        double num = (double)cursize * 100 / file_size - (double)last_update_size * 100 / file_size;
        if (num > 1)
        {
            // 进度增加了百分之一
            last_update_size = cursize;
            // 打印进度条
            printf("now: %.2f \n", (double)last_update_size * 100 / file_size);
        }
    }
    return 0;
}



int main(int argc, char *argv[])
{
    char *ip = "127.0.0.1";
    char *port = "8080";

    int socketfd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(ip);
    addr.sin_port = htons(atoi(port));

    connect(socketfd, (struct sockaddr *)&addr, sizeof(addr));

    char buffer[BUFFER_SIZE];
    while (1)
    {
        printf("Enter command: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = '\0'; // 移除输入字符串中的换行符
        char *command_head = strtok(buffer, " ");//取命令头部
        switch(command_recognition(command_head)){
                case DOWNLOAD:
                    if (send(socketfd, buffer, strlen(buffer), 0) < 0)
                    {
                        perror("Error in send");
                        exit(EXIT_FAILURE);
                    }
                    downloadFile(socketfd);
                    break;    
                case CD:
                case LS:
                case PUTS:
                case GETS:
                case REMOVE:
                case PWD:
                case MKDIR:
                case ILLEGAL:
                    if (send(socketfd, buffer, strlen(buffer), 0) < 0)
                    {
                        perror("Error in send");
                        exit(EXIT_FAILURE);
                    }
                    recv(socketfd, buffer, BUFFER_SIZE, 0);
                    printf("recv = %s\n", buffer);
                    break;  
            }
    }
    close(socketfd);
    return 0;
}