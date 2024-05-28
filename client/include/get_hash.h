#ifndef __GET_HASH_H
#define __GET_HASH_H

#include <openssl/evp.h>

int getHashSHA256(const char *file_name, char *sha256);
int getHashMD5(const char *file_name, char *md5);

#endif