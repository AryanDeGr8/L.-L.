#include "sliders.h"

u64 bishop_attack_table[32768];

u64 rook_attack_table[262144];

int bishop_relevant_bits[] = {
    6,
    5,
    5,
    5,
    5,
    5,
    5,
    6,
    5,
    5,
    5,
    5,
    5,
    5,
    5,
    5,
    5,
    5,
    7,
    7,
    7,
    7,
    5,
    5,
    5,
    5,
    7,
    9,
    9,
    7,
    5,
    5,
    5,
    5,
    7,
    9,
    9,
    7,
    5,
    5,
    5,
    5,
    7,
    7,
    7,
    7,
    5,
    5,
    5,
    5,
    5,
    5,
    5,
    5,
    5,
    5,
    6,
    5,
    5,
    5,
    5,
    5,
    5,
    6,
};

int rook_relevant_bits[] = {
    12,
    11,
    11,
    11,
    11,
    11,
    11,
    12,
    11,
    10,
    10,
    10,
    10,
    10,
    10,
    11,
    11,
    10,
    10,
    10,
    10,
    10,
    10,
    11,
    11,
    10,
    10,
    10,
    10,
    10,
    10,
    11,
    11,
    10,
    10,
    10,
    10,
    10,
    10,
    11,
    11,
    10,
    10,
    10,
    10,
    10,
    10,
    11,
    11,
    10,
    10,
    10,
    10,
    10,
    10,
    11,
    12,
    11,
    11,
    11,
    11,
    11,
    11,
    12,
};

u64 rook_masks_array[] = {
    0x101010101017eULL,
    0x202020202027cULL,
    0x404040404047aULL,
    0x8080808080876ULL,
    0x1010101010106eULL,
    0x2020202020205eULL,
    0x4040404040403eULL,
    0x8080808080807eULL,
    0x1010101017e00ULL,
    0x2020202027c00ULL,
    0x4040404047a00ULL,
    0x8080808087600ULL,
    0x10101010106e00ULL,
    0x20202020205e00ULL,
    0x40404040403e00ULL,
    0x80808080807e00ULL,
    0x10101017e0100ULL,
    0x20202027c0200ULL,
    0x40404047a0400ULL,
    0x8080808760800ULL,
    0x101010106e1000ULL,
    0x202020205e2000ULL,
    0x404040403e4000ULL,
    0x808080807e8000ULL,
    0x101017e010100ULL,
    0x202027c020200ULL,
    0x404047a040400ULL,
    0x8080876080800ULL,
    0x1010106e101000ULL,
    0x2020205e202000ULL,
    0x4040403e404000ULL,
    0x8080807e808000ULL,
    0x1017e01010100ULL,
    0x2027c02020200ULL,
    0x4047a04040400ULL,
    0x8087608080800ULL,
    0x10106e10101000ULL,
    0x20205e20202000ULL,
    0x40403e40404000ULL,
    0x80807e80808000ULL,
    0x17e0101010100ULL,
    0x27c0202020200ULL,
    0x47a0404040400ULL,
    0x8760808080800ULL,
    0x106e1010101000ULL,
    0x205e2020202000ULL,
    0x403e4040404000ULL,
    0x807e8080808000ULL,
    0x7e010101010100ULL,
    0x7c020202020200ULL,
    0x7a040404040400ULL,
    0x76080808080800ULL,
    0x6e101010101000ULL,
    0x5e202020202000ULL,
    0x3e404040404000ULL,
    0x7e808080808000ULL,
    0x7e01010101010100ULL,
    0x7c02020202020200ULL,
    0x7a04040404040400ULL,
    0x7608080808080800ULL,
    0x6e10101010101000ULL,
    0x5e20202020202000ULL,
    0x3e40404040404000ULL,
    0x7e80808080808000ULL,
};

u64 bishop_masks_array[] = {
    0x40201008040200ULL,
    0x402010080400ULL,
    0x4020100a00ULL,
    0x40221400ULL,
    0x2442800ULL,
    0x204085000ULL,
    0x20408102000ULL,
    0x2040810204000ULL,
    0x20100804020000ULL,
    0x40201008040000ULL,
    0x4020100a0000ULL,
    0x4022140000ULL,
    0x244280000ULL,
    0x20408500000ULL,
    0x2040810200000ULL,
    0x4081020400000ULL,
    0x10080402000200ULL,
    0x20100804000400ULL,
    0x4020100a000a00ULL,
    0x402214001400ULL,
    0x24428002800ULL,
    0x2040850005000ULL,
    0x4081020002000ULL,
    0x8102040004000ULL,
    0x8040200020400ULL,
    0x10080400040800ULL,
    0x20100a000a1000ULL,
    0x40221400142200ULL,
    0x2442800284400ULL,
    0x4085000500800ULL,
    0x8102000201000ULL,
    0x10204000402000ULL,
    0x4020002040800ULL,
    0x8040004081000ULL,
    0x100a000a102000ULL,
    0x22140014224000ULL,
    0x44280028440200ULL,
    0x8500050080400ULL,
    0x10200020100800ULL,
    0x20400040201000ULL,
    0x2000204081000ULL,
    0x4000408102000ULL,
    0xa000a10204000ULL,
    0x14001422400000ULL,
    0x28002844020000ULL,
    0x50005008040200ULL,
    0x20002010080400ULL,
    0x40004020100800ULL,
    0x20408102000ULL,
    0x40810204000ULL,
    0xa1020400000ULL,
    0x142240000000ULL,
    0x284402000000ULL,
    0x500804020000ULL,
    0x201008040200ULL,
    0x402010080400ULL,
    0x2040810204000ULL,
    0x4081020400000ULL,
    0xa102040000000ULL,
    0x14224000000000ULL,
    0x28440200000000ULL,
    0x50080402000000ULL,
    0x20100804020000ULL,
    0x40201008040200ULL,
};

u64 rook_magics_array[] = {
    0x1e80008166514000ULL,
    0x3a4001700049e000ULL,
    0x3500087341022000ULL,
    0x930008e1003d1000ULL,
    0xb80121800040080ULL,
    0x4a0001681c060010ULL,
    0x6002f88140a0013ULL,
    0x410009e644890002ULL,
    0xc020020448a0100ULL,
    0x355d002240048100ULL,
    0x4c2a002111460083ULL,
    0x5170801002080080ULL,
    0x5706001020060008ULL,
    0x42da003c302a0008ULL,
    0x98a001f2c720008ULL,
    0x1ac30004529f0002ULL,
    0x641422800b854000ULL,
    0x1a50124003412000ULL,
    0x6c53110044200100ULL,
    0xe610010009002010ULL,
    0x851606002a2e0020ULL,
    0x2004e8014020100cULL,
    0x56662c0036981013ULL,
    0x3009520003690084ULL,
    0x9286468200210201ULL,
    0x3e5004c3c00a6000ULL,
    0x4860048480201000ULL,
    0x6500e23900100100ULL,
    0x2435015100040800ULL,
    0x6113008b00080c00ULL,
    0x155807d4000a1008ULL,
    0x2c15244a00250084ULL,
    0x6768a84009800180ULL,
    0x141e010452002080ULL,
    0x760d451105002000ULL,
    0x31ee220142001008ULL,
    0x16c101dc11000800ULL,
    0xb0e7008863000400ULL,
    0x170171c002802ULL,
    0xa4bd650c96000444ULL,
    0x5d40052049838000ULL,
    0x21500120114a4000ULL,
    0x31e0010065710040ULL,
    0x2445220178c20010ULL,
    0x33a9c50028010010ULL,
    0x281e002814d20010ULL,
    0x1830053e18140010ULL,
    0x402443806c120001ULL,
    0xc01b0242618a0600ULL,
    0xd899c004876b0900ULL,
    0xa64613a244820200ULL,
    0x39b4610b00900100ULL,
    0x81500a411680100ULL,
    0x36aa005018350200ULL,
    0x28a43043180e8400ULL,
    0x394d145f068c0200ULL,
    0x6e17008741220012ULL,
    0x406303332182c001ULL,
    0x631783101600043ULL,
    0x7025844a0700101ULL,
    0x21456d002f280083ULL,
    0x5945001208740001ULL,
    0x846f238e21300804ULL,
    0x444a0749230c0082ULL,
};

u64 bishop_magics_array[] = {
    0x8c305015d10042ULL,
    0xa04829cc3c620040ULL,
    0x3030089a0b4e0006ULL,
    0x53344042871e0101ULL,
    0xb02c0ca103b50080ULL,
    0xb1be0232e0920808ULL,
    0x81840a1110a90400ULL,
    0xb5c50c0061431000ULL,
    0x2c0204970210041ULL,
    0x4a27a0638020080ULL,
    0x48b2040112160800ULL,
    0x40512c1422820020ULL,
    0x67072c0d04284008ULL,
    0x25d5530318424580ULL,
    0x731c1205c1854088ULL,
    0x572a903eda382000ULL,
    0x497562b030100300ULL,
    0x1a8c712091560200ULL,
    0x552013020860009ULL,
    0x14e0210202034008ULL,
    0x47e6001016100410ULL,
    0xa31e0129014f0400ULL,
    0x3dc7318400921004ULL,
    0xac950bb02c861000ULL,
    0x4784408135480860ULL,
    0x7406704a28990800ULL,
    0xe94402087c080891ULL,
    0x502c08e048020040ULL,
    0x3a6c024014010082ULL,
    0x3651021078080400ULL,
    0x4a8841c967040220ULL,
    0xc06a02080bcd098aULL,
    0x194402c159681044ULL,
    0x8a88241232940804ULL,
    0x4e6a140200440800ULL,
    0x14cf600801a50104ULL,
    0x2551b0400060020ULL,
    0x77d22f9a00350046ULL,
    0x71a6680551b20600ULL,
    0x6172189500012c04ULL,
    0x78191402e059c018ULL,
    0x824f4b4420491000ULL,
    0xd047004c22001000ULL,
    0x51f42ae058021100ULL,
    0x444f602009046080ULL,
    0x28c9300925400200ULL,
    0x7620150e22a54202ULL,
    0x7dec580a43400300ULL,
    0x383b011050544020ULL,
    0x4529050509200008ULL,
    0x44ce5a422180000ULL,
    0x3082165446080020ULL,
    0x15170ca244240204ULL,
    0x258e14fc684e0008ULL,
    0x2945c0808450042ULL,
    0x20840834870a0004ULL,
    0xc814a40208190810ULL,
    0x2ff526f169501800ULL,
    0x486745ca025e0815ULL,
    0x1c3604244a460808ULL,
    0x1ad3c24495f0400ULL,
    0x726b420a10bd0200ULL,
    0x20ea287010560048ULL,
    0xfc0470114d0100ULL,
};

u64 generate_bishop_masks(Square square)
{

    u64 bitboard = set_bit(0x0ULL, square);
    u64 mask = 0x0ULL;

    u64 temp = bitboard;
    while (temp & ~A_FILE)
    {
        mask |= temp << 9;
        temp <<= 9;
    }

    temp = bitboard;

    while (temp & ~H_FILE)
    {
        mask |= temp >> 9;
        temp >>= 9;
    }

    temp = bitboard;

    while (temp & ~A_FILE)
    {
        mask |= temp >> 7;
        temp >>= 7;
    }

    temp = bitboard;

    while (temp & ~H_FILE)
    {
        mask |= temp << 7;
        temp <<= 7;
    }

    if (bitboard & ~FIRST_RANK)
    {
        mask &= ~FIRST_RANK;
    }

    if (bitboard & ~EIGHTH_RANK)
    {
        mask &= ~EIGHTH_RANK;
    }

    if (bitboard & ~A_FILE)
    {
        mask &= ~A_FILE;
    }

    if (bitboard & ~H_FILE)
    {
        mask &= ~H_FILE;
    }
    return mask;
}

u64 generate_rook_masks(Square square)
{
    u64 bitboard = set_bit(0x0ULL, square);
    u64 mask = 0x0ULL;

    u64 temp = bitboard;
    while (temp & ~A_FILE)
    {
        mask |= temp << 1;
        temp <<= 1;
    }

    temp = bitboard;

    while (temp & ~H_FILE)
    {
        mask |= temp >> 1;
        temp >>= 1;
    }

    temp = bitboard;

    while (temp)
    {
        mask |= temp >> 8;
        temp >>= 8;
    }

    temp = bitboard;

    while (temp)
    {
        mask |= temp << 8;
        temp <<= 8;
    }

    if (bitboard & ~FIRST_RANK)
    {
        mask &= ~FIRST_RANK;
    }

    if (bitboard & ~EIGHTH_RANK)
    {
        mask &= ~EIGHTH_RANK;
    }

    if (bitboard & ~A_FILE)
    {
        mask &= ~A_FILE;
    }

    if (bitboard & ~H_FILE)
    {
        mask &= ~H_FILE;
    }
    return mask;
}

u64 generate_rook_attacks(Square square, u64 occupancy)
{
    u64 bitboard = set_bit(0x0ULL, square);
    u64 attacks = 0x0ULL;
    u64 relevant_occupancy = rook_masks_array[square] & occupancy;

    u64 temp = bitboard;
    while (temp & ~A_FILE & ~relevant_occupancy)
    {
        attacks |= temp << 1;
        temp <<= 1;
    }

    temp = bitboard;

    while (temp & ~H_FILE & ~relevant_occupancy)
    {
        attacks |= temp >> 1;
        temp >>= 1;
    }

    temp = bitboard;

    while (temp & ~relevant_occupancy)
    {
        attacks |= temp >> 8;
        temp >>= 8;
    }

    temp = bitboard;

    while (temp & ~relevant_occupancy)
    {
        attacks |= temp << 8;
        temp <<= 8;
    }

    return attacks;
}

u64 generate_bishop_attacks(Square square, u64 occupancy)
{
    u64 bitboard = set_bit(0x0ULL, square);
    u64 attacks = 0x0ULL;
    u64 relevant_occupancy = bishop_masks_array[square] & occupancy;

    u64 temp = bitboard;
    while (temp & ~A_FILE & ~relevant_occupancy)
    {
        attacks |= temp << 9;
        temp <<= 9;
    }

    temp = bitboard;

    while (temp & ~H_FILE & ~relevant_occupancy)
    {
        attacks |= temp >> 9;
        temp >>= 9;
    }

    temp = bitboard;

    while (temp & ~A_FILE & ~relevant_occupancy)
    {
        attacks |= temp >> 7;
        temp >>= 7;
    }

    temp = bitboard;

    while (temp & ~H_FILE & ~relevant_occupancy)
    {
        attacks |= temp << 7;
        temp <<= 7;
    }

    return attacks;
}

u64 generate_rook_relevant_occupancies(Square square, int index)
{
    int relevant_bits = rook_relevant_bits[square];
    u64 mask = rook_masks_array[square];
    u64 occupancy = EMPTY_BITBOARD;
    while (relevant_bits)
    {
        int bit = index & 1;
        if (bit)
        {
            occupancy = set_bit(occupancy, get_lsb_index(mask));
        }

        mask = pop_bit(mask, get_lsb_index(mask));
        index >>= 1;
        relevant_bits--;
    }

    return occupancy;
}

u64 generate_bishop_relevant_occupancies(Square square, int index)
{

    int relevant_bits = bishop_relevant_bits[square];
    u64 mask = bishop_masks_array[square];
    u64 occupancy = EMPTY_BITBOARD;
    while (relevant_bits)
    {
        int bit = index & 1;
        if (bit)
        {
            occupancy = set_bit(occupancy, get_lsb_index(mask));
        }

        mask = pop_bit(mask, get_lsb_index(mask));
        index >>= 1;
        relevant_bits--;
    }

    return occupancy;
}

u64 generate_random_u64_number()
{
    u64 u1 = (u64)rand();
    u64 u2 = (u64)rand();
    u64 u3 = (u64)rand();
    u64 u4 = (u64)rand();

    return (u1 << 48) | (u2 << 32) | (u3 << 16) | (u4);
}

u64 generate_magic_candidate()
{
    return generate_random_u64_number() & generate_random_u64_number() & generate_random_u64_number();
}

u64 generate_rook_magic(Square square)
{
    const int relevant_bits = rook_relevant_bits[square];

    u64 occupancies[1 << relevant_bits];
    u64 attack_table[1 << relevant_bits];
    u64 used_attacks[1 << relevant_bits];
    u64 mask = rook_masks_array[square];

    for (int i = 0; i < (1 << relevant_bits); i++)
    {
        occupancies[i] = generate_rook_relevant_occupancies(square, i);
        attack_table[i] = generate_rook_attacks(square, occupancies[i]);
    }

    for (int i = 0; i < 100000000; i++)
    {
        // cryptic way to set memory to 0
        // memset(used_attacks, 0, (1 << relevant_bits) * sizeof(u64));

        // prefer this
        for (int bruh = 0; bruh < (1 << relevant_bits); bruh++)
        {
            used_attacks[bruh] = 0;
        }

        u64 magic_candidate = generate_magic_candidate();

        if (count_bits((mask * magic_candidate) & 0xFF00000000000000ULL) < 6)
        {
            i--;
            continue;
        }

        int success = 1;
        for (int j = 0; success && (j < (1 << relevant_bits)); j++)
        {

            int magic_index = (occupancies[j] * magic_candidate) >> (64 - relevant_bits);

            if (used_attacks[magic_index])
            {
                if (used_attacks[magic_index] != attack_table[j])
                {
                    success = 0;
                }
            }
            else
            {
                used_attacks[magic_index] = attack_table[j];
            }
        }
        if (success)
        {
            return magic_candidate;
        }
    }

    printf("Magic generation failed for rook!");
    return EMPTY_BITBOARD;
}

u64 generate_bishop_magic(Square square)
{
    const int relevant_bits = bishop_relevant_bits[square];

    u64 occupancies[1 << relevant_bits];
    u64 attack_table[1 << relevant_bits];
    u64 used_attacks[1 << relevant_bits];
    u64 mask = bishop_masks_array[square];

    for (int i = 0; i < (1 << relevant_bits); i++)
    {
        occupancies[i] = generate_bishop_relevant_occupancies(square, i);
        attack_table[i] = generate_bishop_attacks(square, occupancies[i]);
    }

    for (int i = 0; i < 100000000; i++)
    {
        // cryptic way to set memory to 0
        // memset(used_attacks, 0, (1 << relevant_bits) * sizeof(u64));

        // prefer this
        for (int bruh = 0; bruh < (1 << relevant_bits); bruh++)
        {
            used_attacks[bruh] = 0;
        }

        u64 magic_candidate = generate_magic_candidate();

        if (count_bits((mask * magic_candidate) & 0xFF00000000000000ULL) < 6)
        {
            i--;
            continue;
        }

        int success = 1;
        for (int j = 0; success && (j < (1 << relevant_bits)); j++)
        {

            int magic_index = (occupancies[j] * magic_candidate) >> (64 - relevant_bits);

            if (used_attacks[magic_index])
            {
                if (used_attacks[magic_index] != attack_table[j])
                {
                    success = 0;
                }
            }
            else
            {
                used_attacks[magic_index] = attack_table[j];
            }
        }
        if (success)
        {
            return magic_candidate;
        }
    }

    printf("Magic generation failed for bishop!");
    return EMPTY_BITBOARD;
}

void initialise_bishop_attacks(u64 table[])
{
    const int offset = 512;
    for (Square square = h1; square < NO_SQUARE; square++)
    {
        int relevant_bits = bishop_relevant_bits[square];
        u64 occupancies[1 << relevant_bits];
        u64 attack_table[1 << relevant_bits];

        for (int i = 0; i < (1 << relevant_bits); i++)
        {
            occupancies[i] = generate_bishop_relevant_occupancies(square, i);
            attack_table[i] = generate_bishop_attacks(square, occupancies[i]);
        }

        for (int i = 0; i < (1 << relevant_bits); i++)
        {
            int magic_index = ((occupancies[i] * bishop_magics_array[square]) >> (64 - bishop_relevant_bits[square]));
            table[magic_index + (square * offset)] = attack_table[i];
        }
    }
}

void initialise_rook_attacks(u64 table[])
{
    const int offset = 4096;

    for (Square square = h1; square < NO_SQUARE; square++)
    {
        int relevant_bits = rook_relevant_bits[square];
        u64 occupancies[1 << relevant_bits];
        u64 attack_table[1 << relevant_bits];

        for (int i = 0; i < (1 << relevant_bits); i++)
        {
            occupancies[i] = generate_rook_relevant_occupancies(square, i);
            attack_table[i] = generate_rook_attacks(square, occupancies[i]);
        }

        for (int i = 0; i < (1 << relevant_bits); i++)
        {
            int magic_index = ((occupancies[i] * rook_magics_array[square]) >> (64 - rook_relevant_bits[square]));
            table[magic_index + (square * offset)] = attack_table[i];
        }
    }
}

void initialise_slider_attacks()
{
    initialise_bishop_attacks(bishop_attack_table);
    initialise_rook_attacks(rook_attack_table);
}

u64 get_bishop_attacks(Square square, u64 occupancy)
{
    return bishop_attack_table[(((occupancy & bishop_masks_array[square]) * bishop_magics_array[square]) >> (64 - bishop_relevant_bits[square])) + (square * 512)];
}

u64 get_rook_attacks(Square square, u64 occupancy)
{
    return rook_attack_table[(((occupancy & rook_masks_array[square]) * rook_magics_array[square]) >> (64 - rook_relevant_bits[square])) + (square * 4096)];
}

u64 get_queen_attacks(Square square, u64 occupancy)
{
    return get_bishop_attacks(square, occupancy) | get_rook_attacks(square, occupancy);
}