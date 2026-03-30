#ifndef PRNG_H
#define PRNG_H

#include "common.h"

typedef struct {
    uint64_t u[4];
} PRNGState;

typedef union {
    uint64_t u64;
    double d;
} U64double;

// LuaJIT Tausworthe TW223 PRNG
// https://github.com/LuaJIT/LuaJIT/blob/v2.1/src/lj_prng.c
#define TW223_GEN(rs, z, r, i, k, q, s) \
    z = (rs)->u[i]; \
    z = (((z<<(q))^z) >> ((k)-(s))) ^ ((z&((uint64_t)(int64_t)-1 << (64-(k))))<<(s)); \
    r ^= z; (rs)->u[i] = z;

#define TW223_STEP(rs, z, r) \
    TW223_GEN(rs, z, r, 0, 63, 31, 18) \
    TW223_GEN(rs, z, r, 1, 58, 19, 28) \
    TW223_GEN(rs, z, r, 2, 55, 24,  7) \
    TW223_GEN(rs, z, r, 3, 47, 21,  8)

uint64_t prng_u64(PRNGState *rs);
uint64_t prng_u64d(PRNGState *rs);
void random_seed(PRNGState *rs, double d);
double lua_math_random(PRNGState *rs);
int lua_math_random_int(PRNGState *rs, int n);

extern PRNGState g_prng;

void lua_math_randomseed(double seed);

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

double pseudohash(const char *str);

#define MAX_PRNG_KEYS 256
typedef struct {
    char key[64];
    double value;
    int initialized;
} PRNGKey;

extern PRNGKey prng_keys[MAX_PRNG_KEYS];
extern int prng_key_count;
extern char game_seed[64];
extern double hashed_seed;

void init_prng_state(const char *seed);
double* get_prng_key(const char *key);
int has_prng_key(const char *key);
double pseudoseed(const char *key);
double pseudoseed_v2(const char *key);
double pseudorandom_str(const char *seed_key);
int pseudorandom_int(const char *seed_key, int min, int max);
int pseudorandom_element_idx(int pool_size, const char *seed_key);

#endif // PRNG_H