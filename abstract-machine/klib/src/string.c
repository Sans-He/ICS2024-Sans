#include <klib.h>
#include <klib-macros.h>
#include <stdint.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

size_t strlen(const char *s) {
  for(size_t  i = 0; ; i++) {
    if (s[i] == '\0') {
      return i;
    }
  }
}

char *strcpy(char *dst, const char *src) {
  for(size_t i = 0; ; i++) {
    dst[i] = src[i];
    if (src[i] == '\0') {
      return dst;
    }
  }
}

char *strncpy(char *dst, const char *src, size_t n) {
  size_t i;
  for(i = 0; i < n && src[i] != '\0'; i++) {
    dst[i] = src[i];
  }
  for(; i < n; i++) {
    dst[i] = '\0'; // Fill the rest with null characters
  }
  return dst;
}

char *strcat(char *dst, const char *src) {
  size_t dst_len = strlen(dst);
  size_t i;
  for(i = 0; src[i] != '\0'; i++) {
    dst[dst_len + i] = src[i];
  }
  dst[dst_len + i] = '\0'; // Null-terminate the concatenated string
  return dst;
}

int strcmp(const char *s1, const char *s2) {
  size_t i = 0;
  while (s1[i] != '\0' && s2[i] != '\0') {
    if (s1[i] != s2[i]) {
      return (unsigned char)s1[i] - (unsigned char)s2[i];
    }
    i++;
  }
  return (unsigned char)s1[i] - (unsigned char)s2[i]; // Handle the case where one string is a prefix of the other
}

int strncmp(const char *s1, const char *s2, size_t n) {
  size_t i = 0;
  while (i < n && s1[i] != '\0' && s2[i] != '\0') {
    if (s1[i] != s2[i]) {
      return (unsigned char)s1[i] - (unsigned char)s2[i];
    }
    i++;
  }
  if (i < n) {
    return (unsigned char)s1[i] - (unsigned char)s2[i]; // Handle the case where one string is a prefix of the other
  }
  return 0; // If n characters are equal, return 0
}

void *memset(void *s, int c, size_t n) {
  unsigned char *ptr = s;
  for (size_t i = 0; i < n; i++) {
    ptr[i] = (unsigned char)c; // Set each byte to the specified value
  }
  return s; // Return the pointer to the memory area
}

void *memmove(void *dst, const void *src, size_t n) {
  unsigned char *d = dst;
  const unsigned char *s = src;

  if (d < s) {
    // Non-overlapping or dst is before src
    for (size_t i = 0; i < n; i++) {
      d[i] = s[i];
    }
  } else if (d > s) {
    // Overlapping, copy backwards
    for (size_t i = n; i > 0; i--) {
      d[i - 1] = s[i - 1];
    }
  }
  
  return dst; // Return the pointer to the destination memory area
}

void *memcpy(void *out, const void *in, size_t n) {
  unsigned char *d = out;
  const unsigned char *s = in;

  for (size_t i = 0; i < n; i++) {
    d[i] = s[i]; // Copy each byte from source to destination
  }

  return out; // Return the pointer to the destination memory area
}

int memcmp(const void *s1, const void *s2, size_t n) {
  const unsigned char *p1 = s1;
  const unsigned char *p2 = s2;

  for (size_t i = 0; i < n; i++) {
    if (p1[i] != p2[i]) {
      return (int)(p1[i] - p2[i]); // Return the difference if bytes are not equal
    }
  }
  return 0; // If all bytes are equal, return 0
}

#endif
