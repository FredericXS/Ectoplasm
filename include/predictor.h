#ifndef PREDICTOR_H
#define PREDICTOR_H

// NOTE: Assumes all jokers unlocked, default deck (Red), no challenge modifiers.
#include "common.h"
#include "pools.h"
#include "prng.h"

#define JOKER_RATE        20.0
#define TAROT_RATE         4.0
#define PLANET_RATE        4.0
#define PLAYING_CARD_RATE  0.0
#define SPECTRAL_RATE      0.0

const char* get_card_type(int ante);
const char* get_joker_rarity_name(int rarity);
void get_joker_for_shop(int ante, const char *append, char *result, int result_size);
const char* get_edition_name(int ante, const char *append);
void get_tarot_for_shop(int ante, const char *append, char *result, int result_size);
void get_planet_for_shop(int ante, const char *append, char *result, int result_size);
void get_spectral_for_shop(int ante, const char *append, char *result, int result_size);
void get_shop_card(int ante, int slot, char *type_out, char *item_out, int out_size);
void get_voucher(int ante, char *result, int result_size);
int get_booster_pack(int ante, int pack_num);
void get_booster_pack_contents(int ante, int pack_idx, char result_cards[][128]);

extern char used_bosses[32][64];
extern int used_boss_count;

extern int used_vouchers_array[32];

int compare_boss_keys(const void *a, const void *b);
int compare_tag_keys(const void *a, const void *b);
void get_boss_blind(int ante, char *result, int result_size);
void get_tag(int ante, char *result, int result_size);
void print_separator(void);

#endif // PREDICTOR_H