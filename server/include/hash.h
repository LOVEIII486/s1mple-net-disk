#ifndef __HASH_H
#define __HASH_H

#include <stdlib.h>
#include <openssl/sha.h>
#include <stdio.h>
#include <string.h>

void hashMD5(const char *file_name, char *md5);

#endif