#include "hash.h"


void hashMD5(const char *filename, char* md5) {
    unsigned char c[SHA256_DIGEST_LENGTH];
    int i;
    FILE *file;
    SHA256_CTX mdContext;
    int bytes;
    unsigned char data[1024];

    // 打开文件
    file = fopen(filename, "rb");
    if (file == NULL) {
        printf("%s can't be opened.\n", filename);
        return;
    }

    // 初始化 MD5 上下文
    SHA256_Init(&mdContext);

    // 读取文件数据并更新 MD5 上下文
    while ((bytes = fread(data, 1, 1024, file)) != 0) 
    {
        SHA256_Update(&mdContext, data, bytes);
    }

    // 计算最终的 MD5 哈希值
    SHA256_Final(c, &mdContext);

    // 打印 MD5 哈希值
    printf("MD5 of %s: ", filename);
    char buf[SHA256_DIGEST_LENGTH] ={0};
    for (i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        //printf("%02x", c[i]);
        if(i==0){
            sprintf(buf,"%02x",c[i]);
            
           continue;
        }
        char buf2[SHA256_DIGEST_LENGTH]={0};
        sprintf(buf2,"%02x",c[i]);
        strcat(buf,buf2);
        
    }
    //printf("%x",c);
    strcpy(md5,buf);
    
    
    
    // 关闭文件
    fclose(file);
    
}



