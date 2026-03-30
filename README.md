# Ectoplasm

Seed predictor for **Balatro**, the poker-based roguelike deckbuilding game. This program simulates the game's PRNG (Pseudo-Random Number Generator) to predict all events of a complete run from a specific seed.

## Requirements

- GCC or another compatible C compiler
- Make (optional, but recommended)

## Compilation

```bash
make
```

Or manually:

```bash
gcc -Wall -Wextra -O2 -Iinclude main.c prng.c predictor.c -o ectoplasm -lm
```

## Usage

```bash
./ectoplasm <SEED>
```

### Example

```bash
./ectoplasm ABC1234
```

Output:
```
════════════════════════════════════════════════════════════════
  ECTOPLASM
  Seed: ABC1234
  Hashed seed: 0.0807017337999
════════════════════════════════════════════════════════════════

┌─ ANTE 1 ────────────────────────────────────────────────────┐
│
│  💀 BOSS BLIND:
│    The Psychic
│
│  🏷️  SKIP TAGS:
│    Small Blind Skip: Coupon Tag
│    Big Blind Skip:   Investment Tag
│
│  🎫 VOUCHER:
│    Magic Trick
│
│  ─── Small Blind Shop ───
│
│  🃏 SHOP CARDS (2 slots):
│    Slot 1: [Joker] [Common] Smiley Face
│    Slot 2: [Joker] [Common] Runner
│
│  📦 BOOSTER PACKS (2 packs):
│    Pack 1: Buffoon Pack
│      - [Joker] [Uncommon] Troubadour
│      - [Joker] [Common] Cavendish
│    Pack 2: Celestial Pack
│      - [Planet] Mercury
│      - [Planet] Pluto
│      - [Planet] Venus
│
...
```

## Project Structure

```
Ectoplasm/
├── main.c
├── prng.c
├── predictor.c
├── Makefile
├── include/
│   ├── common.h
│   ├── prng.h
│   ├── predictor.h
│   └── pools.h
├── LICENSE
└── README.md
```

## How It Works

The program replicates Balatro's RNG system:

1. **Seed Hashing**: The input seed is processed by a `pseudohash()` function that generates an initial value
2. **LuaJIT PRNG**: Implementation of the Tausworthe TW223 algorithm used by LuaJIT
3. **Pseudoseeds**: Each game event uses a unique key (e.g., `cdt1`, `rarity1sho`, `Voucher1`) to generate a derived seed
4. **Data Pools**: Arrays containing all Jokers, Tarots, Planets, Spectrals, Vouchers, Boosters, Tags, and Bosses in the game

## Limitations

- Assumes all Jokers are unlocked
- Uses default deck (Red Deck)
- Does not consider challenge modifiers

## TODO

- [ ] Add all deck options (Blue Deck, Yellow Deck, etc.)
- [ ] Add stake options
- [ ] Add locked/unlocked Joker options
- [ ] Make CLI based on pages (navigate between antes with keyboard input)

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.