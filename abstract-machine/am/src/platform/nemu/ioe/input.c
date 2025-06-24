#include <am.h>
#include <nemu.h>
#include <stdio.h>

#define KEYDOWN_MASK 0x8000

void __am_input_keybrd(AM_INPUT_KEYBRD_T *kbd) {
  kbd->keydown = 0;
  kbd->keycode = AM_KEY_NONE;
  //uint32_t temp_data = inl(KBD_ADDR);
  kbd->keydown = inl(KBD_ADDR) >= KEYDOWN_MASK;
  kbd->keycode = inl(KBD_ADDR) & ~KEYDOWN_MASK;
}
