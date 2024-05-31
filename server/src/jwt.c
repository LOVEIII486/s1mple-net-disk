#include "jwt.h"
#include "utils.h"

int encodeJWT(const char *secret, char *token, size_t token_size)
{
    struct l8w8jwt_encoding_params params;
    l8w8jwt_encoding_params_init(&params);

    params.alg = L8W8JWT_ALG_HS256;

    params.sub = "S1imple-NetDisk";
    params.sub_length = strlen("S1imple-NetDisk");

    params.iss = "Setekh";
    params.iss_length = strlen("Setekh");

    params.aud = "User";
    params.aud_length = strlen("User");

    params.iat = l8w8jwt_time(NULL);
    params.exp = l8w8jwt_time(NULL) + 600; // Set to expire after 10 minutes (600 seconds).

    params.secret_key = secret;
    params.secret_key_length = strlen(secret);

    params.out =(unsigned char *) token;
    params.out_length = &token_size;

    return l8w8jwt_encode(&params);
}

int decodeJWT(const char *jwt, const char *secret, char *payload)
{
    return 0;
}