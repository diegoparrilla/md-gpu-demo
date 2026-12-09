/**
 * File: fb_workers.c
 * Description: The framebuffer's Thumb assembly workers (fb_chunked_asm.S,
 *              fb_blit_asm.S) as the C they stand for, for EmuMD's host build
 *              of the firmware, which cannot assemble Thumb. Same names, same
 *              results.
 */
#include <stdint.h>
#include <string.h>

/* Pixels [src, src_end) to planar words at dst: per 16 pixels, one word per
 * plane (0..3), the leftmost pixel in bit 15. */
void fb_c2p_half(uint16_t *dst, const uint8_t *src, const uint8_t *src_end) {
  for (; src < src_end; src += 16, dst += 4) {
    uint16_t words[4] = {0, 0, 0, 0};
    for (int plane = 0; plane < 4; plane++) {
      for (int i = 0; i < 16; i++) {
        words[plane] |= (uint16_t)(((src[i] >> plane) & 1u) << (15 - i));
      }
    }
    for (int plane = 0; plane < 4; plane++) dst[plane] = words[plane];
  }
}

/* count 48-byte chunks to dst, forward, from src_last (the last chunk) back:
 * dst chunk k is src chunk count-1-k. */
void fb_chunk_reverse_copy48(uint8_t *dst, const uint8_t *src_last,
                             uint32_t count) {
  for (; count > 0; count--, dst += 48, src_last -= 48) {
    memcpy(dst, src_last, 48);
  }
}

/* cw pixels from src to dst, skipping the key colour. */
void fb_blit_key_row(uint8_t *dst, const uint8_t *src, uint32_t cw,
                     uint8_t key) {
  for (uint32_t i = 0; i < cw; i++) {
    if (src[i] != key) dst[i] = src[i];
  }
}
