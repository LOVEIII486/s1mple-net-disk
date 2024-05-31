#include "cli_auth.h"
#include "cli_network.h"
#include "cli_handler.h"

int login(Command_t *command, UserInfo_t *user, int socket_fd)
{
    sendAll(socket_fd, command, sizeof(Command_t), 0); // 先发送命令结构体

    user->if_login = true;
    printf("请输入用户名：\n");
    scanf("%50s", user->name);
    char pass[51] = {0};
    printf("请输入密码： \n");
    scanf("%50s", pass);
    strcpy(user->password, pass);
    char c;
    while ((c = getchar()) != '\n')
        ;

    sendAll(socket_fd, user, sizeof(UserInfo_t), 0);

    Response_t resp;
    memset(&resp, 0, sizeof(Response_t));

    if (recvAll(socket_fd, &resp, sizeof(resp) - sizeof(char *), 0) == 0)
    {
        PRINT_ERROR("Server closed connection while receiving response");
        return -1;
    }
    // 接收可变大小的 resp 部分
    if (resp.resp_len > 0)
    {
        resp.resp = (char *)malloc(resp.resp_len + 1);
        if (resp.resp == NULL)
        {
            PRINT_ERROR("failed to malloc resp.resp");
            return -1;
        }

        if (recvAll(socket_fd, resp.resp, resp.resp_len, 0) == 0)
        {
            PRINT_ERROR("Server closed connection while receiving response");
            free(resp.resp);
            return -1;
        }
        resp.resp[resp.resp_len] = '\0'; // 确保字符串以 '\0' 结尾
    }
    else
    {
        resp.resp = NULL;
    }

    if (!resp.if_success)
    {
        PRINT_INFO("Login failed!");
        if (resp.resp != NULL)
        {
            puts(resp.resp);
            free(resp.resp);
        }
        return -1;
    }

    recvAll(socket_fd, user, sizeof(UserInfo_t), 0);

    // PRINT_DEBUG("user->jwt_token: %s", user->jwt_token);

    printf("Login success!\n");
    return 0;
}

int signUp(Command_t *command, UserInfo_t *user, int socket_fd)
{
    sendAll(socket_fd, command, sizeof(Command_t), 0); // 先发送命令结构体

    user->if_login = false;
    while (1)
    {
        printf("请输入用户名：\n");
        scanf("%50s", user->name);
        char pass1[51] = {0};
        printf("请输入密码： \n");
        scanf("%50s", pass1);
        char pass2[51] = {0};
        printf("请再次输入密码：\n");
        scanf("%50s", pass2);
        if (strcmp(pass1, pass2) == 0)
        {
            strcpy(user->password, pass1);
            char c;
            while ((c = getchar()) != '\n')
                ;
            break;
        }
        else
        {
            printf("两次输入的密码不一致，请重新注册！\n");
        }
    }

    sendAll(socket_fd, user, sizeof(UserInfo_t), 0);

    Response_t resp;
    memset(&resp, 0, sizeof(Response_t));

    if (recvAll(socket_fd, &resp, sizeof(resp) - sizeof(char *), 0) == 0)
    {
        PRINT_ERROR("Server closed connection while receiving response");
        return -1;
    }
    // 接收可变大小的 resp 部分
    if (resp.resp_len > 0)
    {
        resp.resp = (char *)malloc(resp.resp_len + 1);
        if (resp.resp == NULL)
        {
            PRINT_ERROR("failed to malloc resp.resp");
            return -1;
        }

        if (recvAll(socket_fd, resp.resp, resp.resp_len, 0) == 0)
        {
            PRINT_ERROR("Server closed connection while receiving response");
            free(resp.resp);
            return -1;
        }
        resp.resp[resp.resp_len] = '\0'; // 确保字符串以 '\0' 结尾
    }
    else
    {
        resp.resp = NULL;
    }

    if (!resp.if_success)
    {
        PRINT_INFO("Sign up failed!");
        if (resp.resp != NULL)
        {
            puts(resp.resp);
            free(resp.resp);
        }
        return -1;
    }

    printf("Sign up success!\n");
    return 0;
}