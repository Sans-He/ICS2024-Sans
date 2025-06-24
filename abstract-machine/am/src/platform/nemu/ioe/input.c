#include <am.h>
#include <nemu.h>
#include <stdio.h>

#define KEYDOWN_MASK 0x8000

void __am_input_keybrd(AM_INPUT_KEYBRD_T *kbd) {
  kbd->keydown = 0;
  kbd->keycode = AM_KEY_NONE;
  kbd->keydown = inl(0xa0000060)>KEYDOWN_MASK? 1:0;
  kbd->keycode = inl(0xa0000060)&~KEYDOWN_MASK;
  if(kbd->keydown != 0){
    printf("keycode: %d,keydown: %d",kbd->keycode,kbd->keydown);
  }
}
