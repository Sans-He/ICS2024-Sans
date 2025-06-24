#include "/home/sans/code/ics2024/abstract-machine/am/include/am.h"
#include "/home/sans/code/ics2024/abstract-machine/am/src/platform/nemu/include/nemu.h"
#include "/home/sans/code/ics2024/abstract-machine/am/src/riscv/riscv.h"
#include<stdio.h>

void __am_timer_init() {
}

void __am_timer_uptime(AM_TIMER_UPTIME_T *uptime) {
  uptime->us = 10000;
  printf("is using %d\n",(uint32_t)uptime->us);
  uptime->us = inl(0xa0000048);
  uptime->us += ((uint64_t)(inl(0xa0000048+4)))<<32;
}

void __am_timer_rtc(AM_TIMER_RTC_T *rtc) {
  rtc->second = 0;
  rtc->minute = 0;
  rtc->hour   = 0;
  rtc->day    = 0;
  rtc->month  = 0;
  rtc->year   = 1900;
}
