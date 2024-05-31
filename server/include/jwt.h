#ifndef __JWT_H
#define __JWT_H

#include <l8w8jwt/encode.h>
#include <l8w8jwt/decode.h>
#include <l8w8jwt/algs.h>

char *encodeJWT(char *aud);
int decodeJWT(const char *jwt, char *aud);

#endif /* __JWT_H */