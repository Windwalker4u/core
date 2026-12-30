/* Blood slices cross the ABI as (pointer, length). Check every length
 * before calling the fixed-size API, including calls from other packages. */
#define MLK_CONFIG_PARAMETER_SET 768
#define MLK_CONFIG_NO_RANDOMIZED_API
#include "mlkem_native.c"

int bc_mlkem768_generate(uint8_t *pk, size_t p, uint8_t *sk, size_t s,
                         const uint8_t *coins, size_t n) {
    if (p != 1184 || s != 2400 || n != 64) return -1;
    return PQCP_MLKEM_NATIVE_MLKEM768_keypair_derand(pk, sk, coins);
}

int bc_mlkem768_encap(uint8_t *ct, size_t c, uint8_t *ss, size_t l,
                      const uint8_t *pk, size_t p, const uint8_t *coins, size_t n) {
    if (c != 1088 || l != 32 || p != 1184 || n != 32) return -1;
    return PQCP_MLKEM_NATIVE_MLKEM768_enc_derand(ct, ss, pk, coins);
}

int bc_mlkem768_decap(uint8_t *ss, size_t l, const uint8_t *ct, size_t c,
                      const uint8_t *sk, size_t s) {
    if (l != 32 || c != 1088 || s != 2400) return -1;
    return PQCP_MLKEM_NATIVE_MLKEM768_dec(ss, ct, sk);
}
