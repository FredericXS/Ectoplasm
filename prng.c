#include "prng.h"

PRNGState g_prng;
PRNGKey prng_keys[MAX_PRNG_KEYS];
int prng_key_count = 0;
char game_seed[64] = "";
double hashed_seed = 0.0;

uint64_t prng_u64(PRNGState *rs) {
    uint64_t z, r = 0;
    TW223_STEP(rs, z, r)
    return r;
}

uint64_t prng_u64d(PRNGState *rs) {
    uint64_t z, r = 0;
    TW223_STEP(rs, z, r)
    return (r & 0x000fffffffffffffULL) | 0x3ff0000000000000ULL;
}

void random_seed(PRNGState *rs, double d) {
    uint32_t r = 0x11090601u;
    int i;
    for (i = 0; i < 4; i++) {
        U64double u;
        uint32_t m = 1u << (r & 255);
        r >>= 8;
        u.d = d = d * 3.14159265358979323846 + 2.7182818284590452354;
        if (u.u64 < m) u.u64 += m;
        rs->u[i] = u.u64;
    }
    for (i = 0; i < 10; i++)
        (void)prng_u64(rs);
}

double lua_math_random(PRNGState *rs) {
    U64double u;
    u.u64 = prng_u64d(rs);
    return u.d - 1.0;
}

int lua_math_random_int(PRNGState *rs, int n) {
    double d = lua_math_random(rs);
    return (int)floor(d * (double)n) + 1;
}

void lua_math_randomseed(double seed) {
    random_seed(&g_prng, seed);
}

double pseudohash(const char *str) {
    double num = 1.0;
    int len = (int)strlen(str);
    for (int i = len; i >= 1; i--) {
        unsigned char c = (unsigned char)str[i - 1];
        num = fmod((1.1239285023 / num) * (double)c * M_PI + M_PI * (double)i, 1.0);
    }
    return num;
}

void init_prng_state(const char *seed) {
    strncpy(game_seed, seed, sizeof(game_seed) - 1);
    game_seed[sizeof(game_seed) - 1] = '\0';
    hashed_seed = pseudohash(seed);
    prng_key_count = 0;
    memset(prng_keys, 0, sizeof(prng_keys));
}

double* get_prng_key(const char *key) {
    for (int i = 0; i < prng_key_count; i++) {
        if (strcmp(prng_keys[i].key, key) == 0) {
            return &prng_keys[i].value;
        }
    }
    if (prng_key_count >= MAX_PRNG_KEYS) {
        fprintf(stderr, "ERROR: Too many PRNG keys\n");
        exit(1);
    }
    PRNGKey *k = &prng_keys[prng_key_count++];
    strncpy(k->key, key, sizeof(k->key) - 1);
    k->key[sizeof(k->key) - 1] = '\0';
    k->initialized = 0;
    k->value = 0.0;
    return &k->value;
}

int has_prng_key(const char *key) {
    for (int i = 0; i < prng_key_count; i++) {
        if (strcmp(prng_keys[i].key, key) == 0) {
            return 1;
        }
    }
    return 0;
}

double pseudoseed(const char *key) {
    if (strcmp(key, "seed") == 0) {
        return lua_math_random(&g_prng);
    }

    double *state = get_prng_key(key);
    
    if (!has_prng_key(key) || *state == 0.0) {
        char combined[128];
        snprintf(combined, sizeof(combined), "%s%s", key, game_seed);
        *state = pseudohash(combined);
    }

    char buf[32];
    snprintf(buf, sizeof(buf), "%.13f", fmod(2.134453429141 + (*state) * 1.72431234, 1.0));
    *state = fabs(atof(buf));
    
    return (*state + hashed_seed) / 2.0;
}

double pseudoseed_v2(const char *key) {
    if (strcmp(key, "seed") == 0) {
        return lua_math_random(&g_prng);
    }

    int found = 0;
    double *state = NULL;
    for (int i = 0; i < prng_key_count; i++) {
        if (strcmp(prng_keys[i].key, key) == 0) {
            state = &prng_keys[i].value;
            found = prng_keys[i].initialized;
            break;
        }
    }
    
    if (!state) {
        if (prng_key_count >= MAX_PRNG_KEYS) {
            fprintf(stderr, "ERROR: Too many PRNG keys\n");
            exit(1);
        }
        PRNGKey *k = &prng_keys[prng_key_count++];
        strncpy(k->key, key, sizeof(k->key) - 1);
        k->key[sizeof(k->key) - 1] = '\0';
        k->initialized = 0;
        k->value = 0.0;
        state = &k->value;
    }

    if (!found) {
        char combined[128];
        snprintf(combined, sizeof(combined), "%s%s", key, game_seed);
        *state = pseudohash(combined);
        for (int i = 0; i < prng_key_count; i++) {
            if (strcmp(prng_keys[i].key, key) == 0) {
                prng_keys[i].initialized = 1;
                break;
            }
        }
    }

    double raw = fmod(2.134453429141 + (*state) * 1.72431234, 1.0);
    char buf[32];
    snprintf(buf, sizeof(buf), "%.13f", raw);
    *state = fabs(atof(buf));
    
    return (*state + hashed_seed) / 2.0;
}

double pseudorandom_str(const char *seed_key) {
    double seed = pseudoseed_v2(seed_key);
    lua_math_randomseed(seed);
    return lua_math_random(&g_prng);
}

int pseudorandom_int(const char *seed_key, int min, int max) {
    double seed = pseudoseed_v2(seed_key);
    lua_math_randomseed(seed);
    double d = lua_math_random(&g_prng);
    return (int)floor(d * (double)(max - min + 1)) + min;
}

int pseudorandom_element_idx(int pool_size, const char *seed_key) {
    double seed = pseudoseed_v2(seed_key);
    lua_math_randomseed(seed);
    return lua_math_random_int(&g_prng, pool_size) - 1;
}