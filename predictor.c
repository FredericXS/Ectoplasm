#include "predictor.h"

char used_bosses[32][64];
int used_boss_count = 0;

const char* get_card_type(int ante) {
    double total_rate = JOKER_RATE + TAROT_RATE + PLANET_RATE + PLAYING_CARD_RATE + SPECTRAL_RATE;
    
    char seed_key[64];
    snprintf(seed_key, sizeof(seed_key), "cdt%d", ante);
    double seed = pseudoseed_v2(seed_key);
    lua_math_randomseed(seed);
    double polled = lua_math_random(&g_prng) * total_rate;
    
    double check = 0.0;
    check += JOKER_RATE;
    if (polled > 0 && polled <= check) return "Joker";
    check += TAROT_RATE;
    if (polled > check - TAROT_RATE && polled <= check) return "Tarot";
    check += PLANET_RATE;
    if (polled > check - PLANET_RATE && polled <= check) return "Planet";
    check += PLAYING_CARD_RATE;
    if (polled > check - PLAYING_CARD_RATE && polled <= check) return "Base";
    check += SPECTRAL_RATE;
    if (polled > check - SPECTRAL_RATE && polled <= check) return "Spectral";
    
    return "Joker";
}

const char* get_joker_rarity_name(int rarity) {
    switch(rarity) {
        case 1: return "Common";
        case 2: return "Uncommon";
        case 3: return "Rare";
        case 4: return "Legendary";
        default: return "Unknown";
    }
}

void get_joker_for_shop(int ante, const char *append, char *result, int result_size) {
    char rarity_key[64];
    snprintf(rarity_key, sizeof(rarity_key), "rarity%d%s", ante, append ? append : "");
    double rarity_roll = pseudorandom_str(rarity_key);
    
    int rarity;
    if (rarity_roll > 0.95) rarity = 3;
    else if (rarity_roll > 0.7) rarity = 2;
    else rarity = 1;
    
    const JokerDef *pool = NULL;
    int pool_size = 0;
    char pool_key[64];
    
    switch(rarity) {
        case 1: pool = jokers_r1; pool_size = JOKERS_R1_COUNT; break;
        case 2: pool = jokers_r2; pool_size = JOKERS_R2_COUNT; break;
        case 3: pool = jokers_r3; pool_size = JOKERS_R3_COUNT; break;
        case 4: pool = jokers_r4; pool_size = JOKERS_R4_COUNT; break;
    }
    
    snprintf(pool_key, sizeof(pool_key), "Joker%d%s%d", rarity, (append && rarity != 4) ? append : "", ante);
    int idx = pseudorandom_element_idx(pool_size, pool_key);
    snprintf(result, result_size, "[%s] %s", get_joker_rarity_name(rarity), pool[idx].name);
}

const char* get_edition_name(int ante, const char *append) {
    char edi_key[64];
    snprintf(edi_key, sizeof(edi_key), "edi%s%d", append ? append : "", ante);
    double edi_seed = pseudoseed_v2(edi_key);
    lua_math_randomseed(edi_seed);
    double poll = lua_math_random(&g_prng);
    
    if (poll > 1.0 - 0.003) return "Negative";
    if (poll > 1.0 - 0.006) return "Polychrome";
    if (poll > 1.0 - 0.02)  return "Holographic";
    if (poll > 1.0 - 0.04)  return "Foil";
    return NULL;
}

void get_tarot_for_shop(int ante, const char *append, char *result, int result_size) {
    char pool_key[64];
    snprintf(pool_key, sizeof(pool_key), "Tarot%s%d", append ? append : "", ante);
    int idx = pseudorandom_element_idx(TAROTS_COUNT, pool_key);
    snprintf(result, result_size, "%s", tarots[idx].name);
}

void get_planet_for_shop(int ante, const char *append, char *result, int result_size) {
    char pool_key[64];
    snprintf(pool_key, sizeof(pool_key), "Planet%s%d", append ? append : "", ante);
    int idx = pseudorandom_element_idx(PLANETS_COUNT, pool_key);
    snprintf(result, result_size, "%s", planets[idx].name);
}

void get_spectral_for_shop(int ante, const char *append, char *result, int result_size) {
    char pool_key[64];
    snprintf(pool_key, sizeof(pool_key), "Spectral%s%d", append ? append : "", ante);
    int idx = pseudorandom_element_idx(SPECTRALS_COUNT, pool_key);
    snprintf(result, result_size, "%s", spectrals[idx].name);
}

void get_shop_card(int ante, int slot, char *type_out, char *item_out, int out_size) {
    (void)slot;
    const char *type = get_card_type(ante);
    strncpy(type_out, type, out_size - 1);
    type_out[out_size - 1] = '\0';
    
    char append[16];
    snprintf(append, sizeof(append), "sho");
    
    if (strcmp(type, "Joker") == 0) {
        get_joker_for_shop(ante, append, item_out, out_size);
    } else if (strcmp(type, "Tarot") == 0) {
        get_tarot_for_shop(ante, append, item_out, out_size);
    } else if (strcmp(type, "Planet") == 0) {
        get_planet_for_shop(ante, append, item_out, out_size);
    } else if (strcmp(type, "Spectral") == 0) {
        get_spectral_for_shop(ante, append, item_out, out_size);
    } else {
        snprintf(item_out, out_size, "Playing Card");
    }
}

int used_vouchers_array[32] = {0};

void get_voucher(int ante, char *result, int result_size) {
    char pool_key[64];
    snprintf(pool_key, sizeof(pool_key), "Voucher%d", ante);
    
    double seed = pseudoseed_v2(pool_key);
    lua_math_randomseed(seed);
    int pick = lua_math_random_int(&g_prng, (int)VOUCHERS_COUNT) - 1;
    
    int it = 1;
    while (1) {
        int available = 0;
        
        if (pick % 2 == 0) {
            if (!used_vouchers_array[pick]) available = 1;
        } else {
            // Tier 2 voucher: available if Tier 1 is redeemed AND Tier 2 is not redeemed
            if (used_vouchers_array[pick - 1] && !used_vouchers_array[pick]) available = 1;
        }
        
        if (available) break;
        
        it++;
        char resample_key[64];
        snprintf(resample_key, sizeof(resample_key), "Voucher%d_resample%d", ante, it);
        double resample_seed = pseudoseed_v2(resample_key);
        lua_math_randomseed(resample_seed);
        pick = lua_math_random_int(&g_prng, VOUCHERS_COUNT) - 1;
    }
    
    // Mark as redeemed, simulating that the player buys every voucher they see
    used_vouchers_array[pick] = 1;
    snprintf(result, result_size, "%s", vouchers[pick].name);
}

int get_booster_pack(int ante, int pack_num) {
    (void)pack_num;
    double total_weight = 0.0;
    for (int i = 0; i < (int)BOOSTERS_COUNT; i++) {
        total_weight += boosters[i].weight;
    }
    
    char pack_key[64];
    snprintf(pack_key, sizeof(pack_key), "shop_pack%d", ante);
    double seed = pseudoseed_v2(pack_key);
    lua_math_randomseed(seed);
    double poll = lua_math_random(&g_prng) * total_weight;
    
    double it = 0.0;
    for (int i = 0; i < (int)BOOSTERS_COUNT; i++) {
        it += boosters[i].weight;
        if (it >= poll && it - boosters[i].weight <= poll) {
            return i;
        }
    }
    return 0;
}

void get_booster_pack_contents(int ante, int pack_idx, char result_cards[][128]) {
    const char *kind = boosters[pack_idx].kind;
    int size = boosters[pack_idx].extra;
    
    for (int i = 0; i < size; i++) {
        if (strcmp(kind, "Arcana") == 0) {
            int is_spectral = 0;
            // Check if omen globe was used to enable Spectral cards on Arcana Packs
            if (used_vouchers_array[9]) {
                char omen_key[64];
                snprintf(omen_key, sizeof(omen_key), "omen_globe");
                double seed = pseudoseed_v2(omen_key);
                lua_math_randomseed(seed);
                if (lua_math_random(&g_prng) > 0.8) {
                    is_spectral = 1;
                }
            }
            if (is_spectral) {
                char pool_key[64];
                snprintf(pool_key, sizeof(pool_key), "Spectralar2%d", ante);
                int idx = pseudorandom_element_idx(SPECTRALS_COUNT, pool_key);
                snprintf(result_cards[i], 128, "[Spectral] %s", spectrals[idx].name);
            } else {
                char pool_key[64];
                snprintf(pool_key, sizeof(pool_key), "Tarotar1%d", ante);
                int idx = pseudorandom_element_idx(TAROTS_COUNT, pool_key);
                snprintf(result_cards[i], 128, "[Tarot] %s", tarots[idx].name);
            }
        } else if (strcmp(kind, "Celestial") == 0) {
            char pool_key[64];
            snprintf(pool_key, sizeof(pool_key), "Planetpl1%d", ante);
            int idx = pseudorandom_element_idx(PLANETS_COUNT, pool_key);
            snprintf(result_cards[i], 128, "[Planet] %s", planets[idx].name);
        } else if (strcmp(kind, "Spectral") == 0) {
            char pool_key[64];
            snprintf(pool_key, sizeof(pool_key), "Spectralspe%d", ante);
            int idx = pseudorandom_element_idx(SPECTRALS_COUNT, pool_key);
            snprintf(result_cards[i], 128, "[Spectral] %s", spectrals[idx].name);
        } else if (strcmp(kind, "Buffoon") == 0) {
            char rarity_key[64];
            snprintf(rarity_key, sizeof(rarity_key), "rarity%dbuf", ante);
            double r_seed = pseudoseed_v2(rarity_key);
            lua_math_randomseed(r_seed);
            double rarity_poll = lua_math_random(&g_prng);
            int rarity = (rarity_poll > 0.95) ? 3 : ((rarity_poll > 0.7) ? 2 : 1);
            
            char pool_key[64];
            snprintf(pool_key, sizeof(pool_key), "Joker%dbuf%d", rarity, ante);
            
            int idx;
            const char* name;
            if (rarity == 1) { idx = pseudorandom_element_idx(JOKERS_R1_COUNT, pool_key); name = jokers_r1[idx].name; }
            else if (rarity == 2) { idx = pseudorandom_element_idx(JOKERS_R2_COUNT, pool_key); name = jokers_r2[idx].name; }
            else { idx = pseudorandom_element_idx(JOKERS_R3_COUNT, pool_key); name = jokers_r3[idx].name; }
            
            char edition_key[64];
            snprintf(edition_key, sizeof(edition_key), "edibuf%d", ante);
            double edi_seed = pseudoseed_v2(edition_key);
            lua_math_randomseed(edi_seed);
            double edi_poll = lua_math_random(&g_prng);
            const char* edi = NULL;
            if (edi_poll > 1 - 0.003) edi = "Negative";
            else if (edi_poll > 1 - 0.006) edi = "Polychrome";
            else if (edi_poll > 1 - 0.02) edi = "Holographic";
            else if (edi_poll > 1 - 0.04) edi = "Foil";
            
            const char* rarity_str = (rarity == 3) ? "Rare" : (rarity == 2) ? "Uncommon" : "Common";
            if (edi) {
                snprintf(result_cards[i], 128, "[Joker] [%s] %s {%s}", rarity_str, name, edi);
            } else {
                snprintf(result_cards[i], 128, "[Joker] [%s] %s", rarity_str, name);
            }
        } else if (strcmp(kind, "Standard") == 0) {
            char set_key[64];
            snprintf(set_key, sizeof(set_key), "stdset%d", ante);
            double set_seed = pseudoseed_v2(set_key);
            lua_math_randomseed(set_seed);
            int is_enhanced = (lua_math_random(&g_prng) > 0.6);
            
            const char *enhancement = NULL;
            if (is_enhanced) {
                char pool_key[64];
                snprintf(pool_key, sizeof(pool_key), "Enhancedsta%d", ante);
                int idx = pseudorandom_element_idx(ENHANCEMENTS_COUNT, pool_key);
                enhancement = enhancements[idx].name;
            } else {
                char pool_key[64];
                snprintf(pool_key, sizeof(pool_key), "Basesta%d", ante);
                double b_seed = pseudoseed_v2(pool_key);
                lua_math_randomseed(b_seed);
                lua_math_random(&g_prng);
            }
            
            char front_key[64];
            snprintf(front_key, sizeof(front_key), "frontsta%d", ante);
            int front_idx = pseudorandom_element_idx(PLAYING_CARDS_COUNT, front_key);
            const char *card_name = playing_cards[front_idx].name;
            
            char edition_key[64];
            snprintf(edition_key, sizeof(edition_key), "standard_edition%d", ante);
            double edi_seed = pseudoseed_v2(edition_key);
            lua_math_randomseed(edi_seed);
            double edi_poll = lua_math_random(&g_prng);
            const char* edi = NULL;
            // Standard packs: _mod = 2, _no_neg = true, _guaranteed = false
            if (edi_poll > 1 - 0.006 * 2) edi = "Polychrome";
            else if (edi_poll > 1 - 0.02 * 2) edi = "Holographic";
            else if (edi_poll > 1 - 0.04 * 2) edi = "Foil";
            
            char seal_key[64];
            snprintf(seal_key, sizeof(seal_key), "stdseal%d", ante);
            double seal_seed = pseudoseed_v2(seal_key);
            lua_math_randomseed(seal_seed);
            double seal_poll = lua_math_random(&g_prng);
            const char *seal = NULL;
            if (seal_poll > 1 - 0.02 * 10) {
                char sealtype_key[64];
                snprintf(sealtype_key, sizeof(sealtype_key), "stdsealtype%d", ante);
                double st_seed = pseudoseed_v2(sealtype_key);
                lua_math_randomseed(st_seed);
                double st_poll = lua_math_random(&g_prng);
                if (st_poll > 0.75) seal = "Red Seal";
                else if (st_poll > 0.5) seal = "Blue Seal";
                else if (st_poll > 0.25) seal = "Gold Seal";
                else seal = "Purple Seal";
            }
            
            char buf[128] = "";
            if (edi) { strcat(buf, edi); strcat(buf, " "); }
            if (seal) { strcat(buf, seal); strcat(buf, " "); }
            if (enhancement) { strcat(buf, enhancement); strcat(buf, " "); }
            strcat(buf, card_name);
            snprintf(result_cards[i], 128, "[Playing Card] %s", buf);
        } else {
            snprintf(result_cards[i], 128, "Unknown");
        }
    }
}

int compare_boss_keys(const void *a, const void *b) {
    int ia = *(const int *)a;
    int ib = *(const int *)b;
    return strcmp(bosses[ia].key, bosses[ib].key);
}

int compare_tag_keys(const void *a, const void *b) {
    int ia = *(const int *)a;
    int ib = *(const int *)b;
    return strcmp(tags[ia].key, tags[ib].key);
}

void get_boss_blind(int ante, char *result, int result_size) {
    int valid_indices[BOSSES_COUNT];
    int valid_count = 0;
    int is_showdown = (ante % 8 == 0);

    for (size_t i = 0; i < BOSSES_COUNT; i++) {
        if (bosses[i].min_ante > ante) continue;
        if ( is_showdown && bosses[i].showdown == 0) continue;
        if (!is_showdown && bosses[i].showdown == 1) continue;

        int already_used = 0;
        for (int j = 0; j < used_boss_count; j++) {
            if (strcmp(used_bosses[j], bosses[i].key) == 0) {
                already_used = 1;
                break;
            }
        }
        if (already_used) continue;
        valid_indices[valid_count++] = i;
    }

    qsort(valid_indices, valid_count, sizeof(int), compare_boss_keys);

    if (valid_count == 0) {
        used_boss_count = 0;
        for (size_t i = 0; i < BOSSES_COUNT; i++) {
            if (bosses[i].min_ante > ante) continue;
            if ( is_showdown && bosses[i].showdown == 0) continue;
            if (!is_showdown && bosses[i].showdown == 1) continue;
            valid_indices[valid_count++] = i;
        }
        qsort(valid_indices, valid_count, sizeof(int), compare_boss_keys);
        if (valid_count == 0) { snprintf(result, result_size, "None"); return; }
    }

    double seed = pseudoseed_v2("boss");
    lua_math_randomseed(seed);
    int pick = lua_math_random_int(&g_prng, valid_count) - 1;

    if (used_boss_count < 32)
        strncpy(used_bosses[used_boss_count++], bosses[valid_indices[pick]].key, 63);

    snprintf(result, result_size, "%s", bosses[valid_indices[pick]].name);
}

void get_tag(int ante, char *result, int result_size) {
    /* Balatro's tag pool uses all 24 tags (including those with min_ante > ante).
    If an ineligible tag is selected, it resamples using the key "Tag%d_resample%d". */
    char tag_key[32];
    snprintf(tag_key, sizeof(tag_key), "Tag%d", ante);
    
    double seed = pseudoseed_v2(tag_key);
    lua_math_randomseed(seed);
    int pick = lua_math_random_int(&g_prng, TAGS_COUNT) - 1;
    
    int it = 1;
    while (tags[pick].min_ante > ante) {
        it++;
        char resample_key[64];
        snprintf(resample_key, sizeof(resample_key), "Tag%d_resample%d", ante, it);
        double resample_seed = pseudoseed_v2(resample_key);
        lua_math_randomseed(resample_seed);
        pick = lua_math_random_int(&g_prng, TAGS_COUNT) - 1;
    }
    
    snprintf(result, result_size, "%s", tags[pick].name);
}

void print_separator(void) {
    printf("════════════════════════════════════════════════════════════════\n");
}