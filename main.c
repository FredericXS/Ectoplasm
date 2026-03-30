#include "predictor.h"
#include <stdbool.h>
#include <ctype.h>

static const char *shop_names[] = {
    "Small Blind Shop",
    "Big Blind Shop",
    "Boss Blind Shop"
};

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <SEED>\n", argv[0]);
        return 1;
    }

    char seed[9];
    snprintf(seed, sizeof(seed), "%s", argv[1]);

    for (int i = 0; seed[i]; i++) {
        seed[i] = toupper((unsigned char)seed[i]);
    }

    printf("\n");
    print_separator();
    printf("  ECTOPLASM\n");
    printf("  Seed: %s\n", seed);
    printf("  Hashed seed: %.13f\n", pseudohash(seed));
    print_separator();
    printf("\n");

    init_prng_state(seed);
    used_boss_count = 0;
    for (int i = 0; i < 32; i++) {
        used_vouchers_array[i] = 0;
    }

    for (int ante = 1; ante <= 8; ante++) {
        printf("┌─ ANTE %d ", ante);
        for (int i = 0; i < 52; i++) printf("─");
        printf("┐\n");

        char boss_name[128], small_tag[128], big_tag[128];
        get_boss_blind(ante, boss_name, sizeof(boss_name));
        get_tag(ante, small_tag, sizeof(small_tag));
        get_tag(ante, big_tag, sizeof(big_tag));

        printf("│\n");
        printf("│  💀 BOSS BLIND:\n");
        printf("│    %s\n", boss_name);
        printf("│\n");
        printf("│  🏷️  SKIP TAGS:\n");
        printf("│    Small Blind Skip: %s\n", small_tag);
        printf("│    Big Blind Skip:   %s\n", big_tag);

        char voucher_name[128];
        get_voucher(ante, voucher_name, sizeof(voucher_name));

        printf("│\n");
        printf("│  🎫 VOUCHER:\n");
        printf("│    %s\n", voucher_name);

        /* There are 3 blind shops per ante (Small, Big, Boss).
        PRNG state advances naturally across all 3.
        The same pseudoseed keys (cdt<ante>, rarity<ante>sho, etc.) advance
        their per-key state on every call, producing different items each time. */
        for (int shop = 0; shop < 3; shop++) {
            printf("│\n");
            printf("│  ─── %s ───\n", shop_names[shop]);

            printf("│\n");
            printf("│  🃏 SHOP CARDS (2 slots):\n");

            for (int slot = 0; slot < 2; slot++) {
                char type[32], item[128];
                get_shop_card(ante, slot, type, item, sizeof(item));

                const char *edition = NULL;
                if (strcmp(type, "Joker") == 0) {
                    edition = get_edition_name(ante, "sho");
                }

                printf("│    Slot %d: [%s] %s", slot + 1, type, item);
                if (edition) printf(" {%s}", edition);
                printf("\n");
            }

            printf("│\n");
            printf("│  📦 BOOSTER PACKS (2 packs):\n");

            int idx1, idx2;
            if (ante == 1 && shop == 0) {
                // First shop always has a Buffoon Pack
                idx1 = 24;
            } else {
                idx1 = get_booster_pack(ante, 1);
            }
            idx2 = get_booster_pack(ante, 2);

            printf("│    Pack 1: %s\n", boosters[idx1].name);
            char contents1[5][128];
            get_booster_pack_contents(ante, idx1, contents1);
            for (int i = 0; i < boosters[idx1].extra; i++) {
                printf("│      - %s\n", contents1[i]);
            }

            printf("│    Pack 2: %s\n", boosters[idx2].name);
            char contents2[5][128];
            get_booster_pack_contents(ante, idx2, contents2);
            for (int i = 0; i < boosters[idx2].extra; i++) {
                printf("│      - %s\n", contents2[i]);
            }
        }

        printf("│\n");
        printf("└");
        for (int i = 0; i < 63; i++) printf("─");
        printf("┘\n\n");
    }

    return 0;
}