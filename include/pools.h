typedef struct {
    const char *key;
    const char *name;
    int order;
    int rarity;     // 1 = Common, 2 = Uncommon, 3 = Rare, 4 = Legendary
    int unlocked;   // 1 = unlocked by default
} JokerDef;

typedef struct {
    const char *key;
    const char *name;
    int order;
} CardDef;

typedef struct {
    const char *key;
    const char *name;
    int min_ante;
    int showdown;
} BossDef;

typedef struct {
    const char *key;
    const char *name;
    int order;
    int min_ante;
} TagDef;

typedef struct {
    const char *key;
    const char *name;
} PlayingCardDef;

static const PlayingCardDef playing_cards[] = {
        // alphabetical order
        {"C_2", "2 of Clubs"},
        {"C_3", "3 of Clubs"},
        {"C_4", "4 of Clubs"},
        {"C_5", "5 of Clubs"},
        {"C_6", "6 of Clubs"},
        {"C_7", "7 of Clubs"},
        {"C_8", "8 of Clubs"},
        {"C_9", "9 of Clubs"},
        {"C_A", "Ace of Clubs"},
        {"C_J", "Jack of Clubs"},
        {"C_K", "King of Clubs"},
        {"C_Q", "Queen of Clubs"},
        {"C_T", "10 of Clubs"},
        {"D_2", "2 of Diamonds"},
        {"D_3", "3 of Diamonds"},
        {"D_4", "4 of Diamonds"},
        {"D_5", "5 of Diamonds"},
        {"D_6", "6 of Diamonds"},
        {"D_7", "7 of Diamonds"},
        {"D_8", "8 of Diamonds"},
        {"D_9", "9 of Diamonds"},
        {"D_A", "Ace of Diamonds"},
        {"D_J", "Jack of Diamonds"},
        {"D_K", "King of Diamonds"},
        {"D_Q", "Queen of Diamonds"},
        {"D_T", "10 of Diamonds"},
        {"H_2", "2 of Hearts"},
        {"H_3", "3 of Hearts"},
        {"H_4", "4 of Hearts"},
        {"H_5", "5 of Hearts"},
        {"H_6", "6 of Hearts"},
        {"H_7", "7 of Hearts"},
        {"H_8", "8 of Hearts"},
        {"H_9", "9 of Hearts"},
        {"H_A", "Ace of Hearts"},
        {"H_J", "Jack of Hearts"},
        {"H_K", "King of Hearts"},
        {"H_Q", "Queen of Hearts"},
        {"H_T", "10 of Hearts"},
        {"S_2", "2 of Spades"},
        {"S_3", "3 of Spades"},
        {"S_4", "4 of Spades"},
        {"S_5", "5 of Spades"},
        {"S_6", "6 of Spades"},
        {"S_7", "7 of Spades"},
        {"S_8", "8 of Spades"},
        {"S_9", "9 of Spades"},
        {"S_A", "Ace of Spades"},
        {"S_J", "Jack of Spades"}, 
        {"S_K", "King of Spades"},
        {"S_Q", "Queen of Spades"},
        {"S_T", "10 of Spades"},
};
#define PLAYING_CARDS_COUNT (sizeof(playing_cards)/sizeof(playing_cards[0]))

typedef struct {
    const char *key;
    const char *name;
    int order;
} EnhancedDef;

static const EnhancedDef enhancements[] = {
        {"m_bonus", "Bonus", 2},
        {"m_mult", "Mult", 3},
        {"m_wild", "Wild Card", 4},
        {"m_glass", "Glass Card", 5},
        {"m_steel", "Steel Card", 6},
        {"m_stone", "Stone Card", 7},
        {"m_gold", "Gold Card", 8},
        {"m_lucky", "Lucky Card", 9},
};
#define ENHANCEMENTS_COUNT (sizeof(enhancements)/sizeof(enhancements[0]))

static const JokerDef jokers_r1[] = {
        {"j_joker", "Joker", 1, 1, 1},
        {"j_greedy_joker", "Greedy Joker", 2, 1, 1},
        {"j_lusty_joker", "Lusty Joker", 3, 1, 1},
        {"j_wrathful_joker", "Wrathful Joker", 4, 1, 1},
        {"j_gluttenous_joker", "Gluttonous Joker", 5, 1, 1},
        {"j_jolly", "Jolly Joker", 6, 1, 1},
        {"j_zany", "Zany Joker", 7, 1, 1},
        {"j_mad", "Mad Joker", 8, 1, 1},
        {"j_crazy", "Crazy Joker", 9, 1, 1},
        {"j_droll", "Droll Joker", 10, 1, 1},
        {"j_sly", "Sly Joker", 11, 1, 1},
        {"j_wily", "Wily Joker", 12, 1, 1},
        {"j_clever", "Clever Joker", 13, 1, 1},
        {"j_devious", "Devious Joker", 14, 1, 1},
        {"j_crafty", "Crafty Joker", 15, 1, 1},
        {"j_half", "Half Joker", 16, 1, 1},
        {"j_credit_card", "Credit Card", 20, 1, 1},
        {"j_banner", "Banner", 22, 1, 1},
        {"j_mystic_summit", "Mystic Summit", 23, 1, 1},
        {"j_8_ball", "8 Ball", 26, 1, 1},
        {"j_misprint", "Misprint", 27, 1, 1},
        {"j_raised_fist", "Raised Fist", 29, 1, 1},
        {"j_chaos", "Chaos the Clown", 30, 1, 1},
        {"j_scary_face", "Scary Face", 33, 1, 1},
        {"j_abstract", "Abstract Joker", 34, 1, 1},
        {"j_delayed_grat", "Delayed Gratification", 35, 1, 1},
        {"j_gros_michel", "Gros Michel", 38, 1, 1},
        {"j_even_steven", "Even Steven", 39, 1, 1},
        {"j_odd_todd", "Odd Todd", 40, 1, 1},
        {"j_scholar", "Scholar", 41, 1, 1},
        {"j_business", "Business Card", 42, 1, 1},
        {"j_supernova", "Supernova", 43, 1, 1},
        {"j_ride_the_bus", "Ride the Bus", 44, 1, 1},
        {"j_egg", "Egg", 46, 1, 1},
        {"j_runner", "Runner", 49, 1, 1},
        {"j_ice_cream", "Ice Cream", 50, 1, 1},
        {"j_splash", "Splash", 52, 1, 1},
        {"j_blue_joker", "Blue Joker", 53, 1, 1},
        {"j_faceless", "Faceless Joker", 57, 1, 1},
        {"j_green_joker", "Green Joker", 58, 1, 1},
        {"j_superposition", "Superposition", 59, 1, 1},
        {"j_todo_list", "To Do List", 60, 1, 1},
        {"j_cavendish", "Cavendish", 61, 1, 1},
        {"j_red_card", "Red Card", 63, 1, 1},
        {"j_square", "Square Joker", 65, 1, 1},
        {"j_riff_raff", "Riff-raff", 67, 1, 1},
        {"j_photograph", "Photograph", 78, 1, 1},
        {"j_reserved_parking", "Reserved Parking", 82, 1, 1},
        {"j_mail", "Mail-In Rebate", 83, 1, 1},
        {"j_hallucination", "Hallucination", 85, 1, 1},
        {"j_fortune_teller", "Fortune Teller", 86, 1, 1},
        {"j_juggler", "Juggler", 87, 1, 1},
        {"j_drunkard", "Drunkard", 88, 1, 1},
        {"j_golden", "Golden Joker", 90, 1, 1},
        {"j_popcorn", "Popcorn", 97, 1, 1},
        {"j_walkie_talkie", "Walkie Talkie", 101, 1, 1},
        {"j_smiley", "Smiley Face", 104, 1, 1},
        {"j_ticket", "Golden Ticket", 106, 1, 1},
        {"j_swashbuckler", "Swashbuckler", 110, 1, 1},
        {"j_hanging_chad", "Hanging Chad", 115, 1, 1},
        {"j_shoot_the_moon", "Shoot the Moon", 140, 1, 1},
};
#define JOKERS_R1_COUNT (sizeof(jokers_r1)/sizeof(jokers_r1[0]))

static const JokerDef jokers_r2[] = {
        {"j_stencil", "Joker Stencil", 17, 2, 1},
        {"j_four_fingers", "Four Fingers", 18, 2, 1},
        {"j_mime", "Mime", 19, 2, 1},
        {"j_ceremonial", "Ceremonial Dagger", 21, 2, 1},
        {"j_marble", "Marble Joker", 24, 2, 1},
        {"j_loyalty_card", "Loyalty Card", 25, 2, 1},
        {"j_dusk", "Dusk", 28, 2, 1},
        {"j_fibonacci", "Fibonacci", 31, 2, 1},
        {"j_steel_joker", "Steel Joker", 32, 2, 1},
        {"j_hack", "Hack", 36, 2, 1},
        {"j_pareidolia", "Pareidolia", 37, 2, 1},
        {"j_space", "Space Joker", 45, 2, 1},
        {"j_burglar", "Burglar", 47, 2, 1},
        {"j_blackboard", "Blackboard", 48, 2, 1},
        {"j_sixth_sense", "Sixth Sense", 54, 2, 1},
        {"j_constellation", "Constellation", 55, 2, 1},
        {"j_hiker", "Hiker", 56, 2, 1},
        {"j_card_sharp", "Card Sharp", 62, 2, 1},
        {"j_madness", "Madness", 64, 2, 1},
        {"j_seance", "Seance", 66, 2, 1},
        {"j_vampire", "Vampire", 68, 2, 1},
        {"j_shortcut", "Shortcut", 69, 2, 1},
        {"j_hologram", "Hologram", 70, 2, 1},
        {"j_cloud_9", "Cloud 9", 73, 2, 1},
        {"j_rocket", "Rocket", 74, 2, 1},
        {"j_midas_mask", "Midas Mask", 76, 2, 1},
        {"j_luchador", "Luchador", 77, 2, 1},
        {"j_gift", "Gift Card", 79, 2, 1},
        {"j_turtle_bean", "Turtle Bean", 80, 2, 1},
        {"j_erosion", "Erosion", 81, 2, 1},
        {"j_to_the_moon", "To the Moon", 84, 2, 1},
        {"j_stone", "Stone Joker", 89, 2, 1},
        {"j_lucky_cat", "Lucky Cat", 91, 2, 1},
        {"j_bull", "Bull", 93, 2, 1},
        {"j_diet_cola", "Diet Cola", 94, 2, 1},
        {"j_trading", "Trading Card", 95, 2, 1},
        {"j_flash", "Flash Card", 96, 2, 1},
        {"j_trousers", "Spare Trousers", 98, 2, 1},
        {"j_ramen", "Ramen", 100, 2, 1},
        {"j_selzer", "Seltzer", 102, 2, 1},
        {"j_castle", "Castle", 103, 2, 1},
        {"j_mr_bones", "Mr. Bones", 107, 2, 1},
        {"j_acrobat", "Acrobat", 108, 2, 1},
        {"j_sock_and_buskin", "Sock and Buskin", 109, 2, 1},
        {"j_troubadour", "Troubadour", 111, 2, 1},
        {"j_certificate", "Certificate", 112, 2, 1},
        {"j_smeared", "Smeared Joker", 113, 2, 1},
        {"j_throwback", "Throwback", 114, 2, 1},
        {"j_rough_gem", "Rough Gem", 116, 2, 1},
        {"j_bloodstone", "Bloodstone", 117, 2, 1},
        {"j_arrowhead", "Arrowhead", 118, 2, 1},
        {"j_onyx_agate", "Onyx Agate", 119, 2, 1},
        {"j_glass", "Glass Joker", 120, 2, 1},
        {"j_ring_master", "Showman", 121, 2, 1},
        {"j_flower_pot", "Flower Pot", 122, 2, 1},
        {"j_merry_andy", "Merry Andy", 125, 2, 1},
        {"j_oops", "Oops! All 6s", 126, 2, 1},
        {"j_idol", "The Idol", 127, 2, 1},
        {"j_seeing_double", "Seeing Double", 128, 2, 1},
        {"j_matador", "Matador", 129, 2, 1},
        {"j_satellite", "Satellite", 139, 2, 1},
        {"j_cartomancer", "Cartomancer", 142, 2, 1},
        {"j_astronomer", "Astronomer", 143, 2, 1},
        {"j_bootstraps", "Bootstraps", 145, 2, 1},
};
#define JOKERS_R2_COUNT (sizeof(jokers_r2)/sizeof(jokers_r2[0]))

static const JokerDef jokers_r3[] = {
        {"j_dna", "DNA", 51, 3, 1},
        {"j_vagabond", "Vagabond", 71, 3, 1},
        {"j_baron", "Baron", 72, 3, 1},
        {"j_obelisk", "Obelisk", 75, 3, 1},
        {"j_baseball", "Baseball Card", 92, 3, 1},
        {"j_ancient", "Ancient Joker", 99, 3, 1},
        {"j_campfire", "Campfire", 105, 3, 1},
        {"j_blueprint", "Blueprint", 123, 3, 1},
        {"j_wee", "Wee Joker", 124, 3, 1},
        {"j_hit_the_road", "Hit the Road", 130, 3, 1},
        {"j_duo", "The Duo", 131, 3, 1},
        {"j_trio", "The Trio", 132, 3, 1},
        {"j_family", "The Family", 133, 3, 1},
        {"j_order", "The Order", 134, 3, 1},
        {"j_tribe", "The Tribe", 135, 3, 1},
        {"j_stuntman", "Stuntman", 136, 3, 1},
        {"j_invisible", "Invisible Joker", 137, 3, 1},
        {"j_brainstorm", "Brainstorm", 138, 3, 1},
        {"j_drivers_license", "Driver's License", 141, 3, 1},
        {"j_burnt", "Burnt Joker", 144, 3, 1},
};
#define JOKERS_R3_COUNT (sizeof(jokers_r3)/sizeof(jokers_r3[0]))

static const JokerDef jokers_r4[] = {
        {"j_caino", "Caino", 146, 4, 1},
        {"j_triboulet", "Triboulet", 147, 4, 1},
        {"j_yorick", "Yorick", 148, 4, 1},
        {"j_chicot", "Chicot", 149, 4, 1},
        {"j_perkeo", "Perkeo", 150, 4, 1},
};
#define JOKERS_R4_COUNT (sizeof(jokers_r4)/sizeof(jokers_r4[0]))

static const CardDef tarots[] = {
        {"c_fool", "The Fool", 1},
        {"c_magician", "The Magician", 2},
        {"c_high_priestess", "The High Priestess", 3},
        {"c_empress", "The Empress", 4},
        {"c_emperor", "The Emperor", 5},
        {"c_heirophant", "The Hierophant", 6},
        {"c_lovers", "The Lovers", 7},
        {"c_chariot", "The Chariot", 8},
        {"c_justice", "Justice", 9},
        {"c_hermit", "The Hermit", 10},
        {"c_wheel_of_fortune", "The Wheel of Fortune", 11},
        {"c_strength", "Strength", 12},
        {"c_hanged_man", "The Hanged Man", 13},
        {"c_death", "Death", 14},
        {"c_temperance", "Temperance", 15},
        {"c_devil", "The Devil", 16},
        {"c_tower", "The Tower", 17},
        {"c_star", "The Star", 18},
        {"c_moon", "The Moon", 19},
        {"c_sun", "The Sun", 20},
        {"c_judgement", "Judgement", 21},
        {"c_world", "The World", 22},
};
#define TAROTS_COUNT (sizeof(tarots)/sizeof(tarots[0]))

static const CardDef planets[] = {
        {"c_mercury", "Mercury", 1},
        {"c_venus", "Venus", 2},
        {"c_earth", "Earth", 3},
        {"c_mars", "Mars", 4},
        {"c_jupiter", "Jupiter", 5},
        {"c_saturn", "Saturn", 6},
        {"c_uranus", "Uranus", 7},
        {"c_neptune", "Neptune", 8},
        {"c_pluto", "Pluto", 9},
        {"c_planet_x", "Planet X", 10},
        {"c_ceres", "Ceres", 11},
        {"c_eris", "Eris", 12},
};
#define PLANETS_COUNT (sizeof(planets)/sizeof(planets[0]))

static const CardDef spectrals[] = {
        {"c_familiar", "Familiar", 1},
        {"c_grim", "Grim", 2},
        {"c_incantation", "Incantation", 3},
        {"c_talisman", "Talisman", 4},
        {"c_aura", "Aura", 5},
        {"c_wraith", "Wraith", 6},
        {"c_sigil", "Sigil", 7},
        {"c_ouija", "Ouija", 8},
        {"c_ectoplasm", "Ectoplasm", 9},
        {"c_immolate", "Immolate", 10},
        {"c_ankh", "Ankh", 11},
        {"c_deja_vu", "Deja Vu", 12},
        {"c_hex", "Hex", 13},
        {"c_trance", "Trance", 14},
        {"c_medium", "Medium", 15},
        {"c_cryptid", "Cryptid", 16},
};
#define SPECTRALS_COUNT (sizeof(spectrals)/sizeof(spectrals[0]))

static const CardDef vouchers[] = {
        {"v_overstock_norm", "Overstock", 1},
        {"v_overstock_plus", "Overstock Plus", 2},
        {"v_clearance_sale", "Clearance Sale", 3},
        {"v_liquidation", "Liquidation", 4},
        {"v_hone", "Hone", 5},
        {"v_glow_up", "Glow Up", 6},
        {"v_reroll_surplus", "Reroll Surplus", 7},
        {"v_reroll_glut", "Reroll Glut", 8},
        {"v_crystal_ball", "Crystal Ball", 9},
        {"v_omen_globe", "Omen Globe", 10},
        {"v_telescope", "Telescope", 11},
        {"v_observatory", "Observatory", 12},
        {"v_grabber", "Grabber", 13},
        {"v_nacho_tong", "Nacho Tong", 14},
        {"v_wasteful", "Wasteful", 15},
        {"v_recyclomancy", "Recyclomancy", 16},
        {"v_tarot_merchant", "Tarot Merchant", 17},
        {"v_tarot_tycoon", "Tarot Tycoon", 18},
        {"v_planet_merchant", "Planet Merchant", 19},
        {"v_planet_tycoon", "Planet Tycoon", 20},
        {"v_seed_money", "Seed Money", 21},
        {"v_money_tree", "Money Tree", 22},
        {"v_blank", "Blank", 23},
        {"v_antimatter", "Antimatter", 24},
        {"v_magic_trick", "Magic Trick", 25},
        {"v_illusion", "Illusion", 26},
        {"v_hieroglyph", "Hieroglyph", 27},
        {"v_petroglyph", "Petroglyph", 28},
        {"v_directors_cut", "Director's Cut", 29},
        {"v_retcon", "Retcon", 30},
        {"v_paint_brush", "Paint Brush", 31},
        {"v_palette", "Palette", 32},
};
#define VOUCHERS_COUNT (sizeof(vouchers)/sizeof(vouchers[0]))
typedef struct {
    const char *key;
    const char *name;
    int order;
    double weight;
    const char *kind;
    int extra;
} BoosterDef;

static const BoosterDef boosters[] = {
        {"p_arcana_normal_1", "Arcana Pack", 1, 1.000000, "Arcana", 3},
        {"p_arcana_normal_2", "Arcana Pack", 2, 1.000000, "Arcana", 3},
        {"p_arcana_normal_3", "Arcana Pack", 3, 1.000000, "Arcana", 3},
        {"p_arcana_normal_4", "Arcana Pack", 4, 1.000000, "Arcana", 3},
        {"p_arcana_jumbo_1", "Jumbo Arcana Pack", 5, 1.000000, "Arcana", 5},
        {"p_arcana_jumbo_2", "Jumbo Arcana Pack", 6, 1.000000, "Arcana", 5},
        {"p_arcana_mega_1", "Mega Arcana Pack", 7, 0.250000, "Arcana", 5},
        {"p_arcana_mega_2", "Mega Arcana Pack", 8, 0.250000, "Arcana", 5},
        {"p_celestial_normal_1", "Celestial Pack", 9, 1.000000, "Celestial", 3},
        {"p_celestial_normal_2", "Celestial Pack", 10, 1.000000, "Celestial", 3},
        {"p_celestial_normal_3", "Celestial Pack", 11, 1.000000, "Celestial", 3},
        {"p_celestial_normal_4", "Celestial Pack", 12, 1.000000, "Celestial", 3},
        {"p_celestial_jumbo_1", "Jumbo Celestial Pack", 13, 1.000000, "Celestial", 5},
        {"p_celestial_jumbo_2", "Jumbo Celestial Pack", 14, 1.000000, "Celestial", 5},
        {"p_celestial_mega_1", "Mega Celestial Pack", 15, 0.250000, "Celestial", 5},
        {"p_celestial_mega_2", "Mega Celestial Pack", 16, 0.250000, "Celestial", 5},
        {"p_standard_normal_1", "Standard Pack", 17, 1.000000, "Standard", 3},
        {"p_standard_normal_2", "Standard Pack", 18, 1.000000, "Standard", 3},
        {"p_standard_normal_3", "Standard Pack", 19, 1.000000, "Standard", 3},
        {"p_standard_normal_4", "Standard Pack", 20, 1.000000, "Standard", 3},
        {"p_standard_jumbo_1", "Jumbo Standard Pack", 21, 1.000000, "Standard", 5},
        {"p_standard_jumbo_2", "Jumbo Standard Pack", 22, 1.000000, "Standard", 5},
        {"p_standard_mega_1", "Mega Standard Pack", 23, 0.250000, "Standard", 5},
        {"p_standard_mega_2", "Mega Standard Pack", 24, 0.250000, "Standard", 5},
        {"p_buffoon_normal_1", "Buffoon Pack", 25, 0.600000, "Buffoon", 2},
        {"p_buffoon_normal_2", "Buffoon Pack", 26, 0.600000, "Buffoon", 2},
        {"p_buffoon_jumbo_1", "Jumbo Buffoon Pack", 27, 0.600000, "Buffoon", 4},
        {"p_buffoon_mega_1", "Mega Buffoon Pack", 28, 0.150000, "Buffoon", 4},
        {"p_spectral_normal_1", "Spectral Pack", 29, 0.300000, "Spectral", 2},
        {"p_spectral_normal_2", "Spectral Pack", 30, 0.300000, "Spectral", 2},
        {"p_spectral_jumbo_1", "Jumbo Spectral Pack", 31, 0.300000, "Spectral", 4},
        {"p_spectral_mega_1", "Mega Spectral Pack", 32, 0.070000, "Spectral", 4},
};
#define BOOSTERS_COUNT (sizeof(boosters)/sizeof(boosters[0]))

static const TagDef tags[] = {
        {"tag_uncommon", "Uncommon Tag", 1, 1},
        {"tag_rare", "Rare Tag", 2, 1},
        {"tag_negative", "Negative Tag", 3, 2},
        {"tag_foil", "Foil Tag", 4, 1},
        {"tag_holo", "Holographic Tag", 5, 1},
        {"tag_polychrome", "Polychrome Tag", 6, 1},
        {"tag_investment", "Investment Tag", 7, 1},
        {"tag_voucher", "Voucher Tag", 8, 1},
        {"tag_boss", "Boss Tag", 9, 1},
        {"tag_standard", "Standard Tag", 10, 2},
        {"tag_charm", "Charm Tag", 11, 1},
        {"tag_meteor", "Meteor Tag", 12, 2},
        {"tag_buffoon", "Buffoon Tag", 13, 2},
        {"tag_handy", "Handy Tag", 14, 2},
        {"tag_garbage", "Garbage Tag", 15, 2},
        {"tag_ethereal", "Ethereal Tag", 16, 2},
        {"tag_coupon", "Coupon Tag", 17, 1},
        {"tag_double", "Double Tag", 18, 1},
        {"tag_juggle", "Juggle Tag", 19, 1},
        {"tag_d_six", "D6 Tag", 20, 1},
        {"tag_top_up", "Top-up Tag", 21, 2},
        {"tag_skip", "Speed Tag", 22, 1},
        {"tag_orbital", "Orbital Tag", 23, 2},
        {"tag_economy", "Economy Tag", 24, 1},
};
#define TAGS_COUNT (sizeof(tags)/sizeof(tags[0]))

static const BossDef bosses[] = {
        {"bl_hook", "The Hook", 1, 0},
        {"bl_ox", "The Ox", 6, 0},
        {"bl_house", "The House", 2, 0},
        {"bl_wall", "The Wall", 2, 0},
        {"bl_wheel", "The Wheel", 2, 0},
        {"bl_arm", "The Arm", 2, 0},
        {"bl_club", "The Club", 1, 0},
        {"bl_fish", "The Fish", 2, 0},
        {"bl_psychic", "The Psychic", 1, 0},
        {"bl_goad", "The Goad", 1, 0},
        {"bl_water", "The Water", 2, 0},
        {"bl_window", "The Window", 1, 0},
        {"bl_manacle", "The Manacle", 1, 0},
        {"bl_eye", "The Eye", 3, 0},
        {"bl_mouth", "The Mouth", 2, 0},
        {"bl_plant", "The Plant", 4, 0},
        {"bl_serpent", "The Serpent", 5, 0},
        {"bl_pillar", "The Pillar", 1, 0},
        {"bl_needle", "The Needle", 2, 0},
        {"bl_head", "The Head", 1, 0},
        {"bl_tooth", "The Tooth", 3, 0},
        {"bl_flint", "The Flint", 2, 0},
        {"bl_mark", "The Mark", 2, 0},
        {"bl_final_acorn", "Amber Acorn", 8, 1},
        {"bl_final_leaf", "Verdant Leaf", 8, 1},
        {"bl_final_vessel", "Violet Vessel", 8, 1},
        {"bl_final_heart", "Crimson Heart", 8, 1},
        {"bl_final_bell", "Cerulean Bell", 8, 1},
};
#define BOSSES_COUNT (sizeof(bosses)/sizeof(bosses[0]))

