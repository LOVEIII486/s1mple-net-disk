#include "cli_auth.h"
#include "cli_network.h"
#include "cli_handler.h"

int signup(UserInfo_t *new_user)
{
    new_user->if_login = false;
    while (1)
    {
        printf("请输入用户名：\n");
        scanf("%50s", new_user->name);
        char pass1[51] = {0};
        printf("请输入密码： \n");
        scanf("%50s", pass1);
        char pass2[51] = {0};
        printf("请再次输入密码：\n");
        scanf("%50s", pass2);
        if (strcmp(pass1, pass2) == 0)
        {
            strcpy(new_user->password, pass1);
            printf("正在验证身份请稍后...\n");
            char c;
            while ((c = getchar()) != '\n')
                ;
            return 0;
        }
        else
        {
            printf("两次输入的密码不一致，请重新注册！\n");
        }
    }
}

int login(UserInfo_t *user)
{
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
    return 0;
}

int authMenu(int socket_fd, UserInfo_t *user)
{
    while (1)
    {
        printf("请输入(1或者2) 1.登录 , 2.注册\n");
        int choice;
        scanf("%d", &choice);
        if (choice == 1)
        {
            login(user);

            sendAll(socket_fd, user, sizeof(UserInfo_t), 0);
            Response_t resp;
            recvAll(socket_fd, &resp, sizeof(Response_t) - sizeof(char *), 0);
            if (resp.if_success)
            {
                printf("登录成功！\n");
                break;
            }
            else
            {
                printf("登录失败！\n");
                return -1;
            }
        }
        else if (choice == 2)
        {
            signup(user);

            sendAll(socket_fd, user, sizeof(UserInfo_t), 0);
            Response_t resp;
            recvAll(socket_fd, &resp, sizeof(Response_t) - sizeof(char *), 0);
            if (resp.if_success)
            {
                printf("注册成功！\n");
                break;
            }
            else
            {
                printf("注册失败！\n");
                return -2;
            }
        }
        else
        {
            printf("输入错误，请重新输入\n");
            char c;
            while ((c = getchar()) != '\n')
                ;
            continue;
        }
    }
    return 0;
}
