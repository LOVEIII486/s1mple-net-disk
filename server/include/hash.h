#ifndef __HASH_H
#define __HASH_H

#include <openssl/evp.h>

int hashSHA256(const char *file_name, char *sha256);
int hashMD5(const char *file_name, char *md5);

#endif