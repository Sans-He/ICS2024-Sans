#include <am.h>
#include <klib.h>
#include <klib-macros.h>
#include <stdarg.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

int printf(const char *fmt, ...) {
  panic("Not implemented");
  // va_list args;
  // va_start(args, fmt);
  // for(int i=0; fmt[i] != '\0'; i++) {
  //   if(fmt[i] == '%') {
  //     i++;
  //     switch(fmt[i]) {
  //       case 'd': {
  //         int num = va_arg(args, int);
  //         putch((char)('0' + num)); // Simplified, only works for single digit
  //         break;
  //       }
  //       case 's': {
  //         char *str = va_arg(args, char *);
  //         for(int j = 0; str[j] != '\0'; j++) {
  //           putch(str[j]);
  //         }
  //         break;
  //       }
  //       default:
  //         putch(fmt[i]); // Print the character as is if not recognized
  //     }
  //   } else {
  //     putch(fmt[i]);
  //   }
  // }
}

int vsprintf(char *out, const char *fmt, va_list ap) {
  panic("Not implemented");
}

int sprintf(char *out, const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  int i = 0;
  for(i=0; fmt[i] != '\0'; i++) {
    if(fmt[i] == '%') {
      i++;
      switch(fmt[i]) {
        case 'd': {
          int num = va_arg(args, int);
          out[i] = ((char)('0' + num)); // Simplified, only works for single digit
          break;
        }
        case 's': {
          char *str = va_arg(args, char *);
          for(int j = 0; str[j] != '\0'; j++) {
            out[i] = (str[j]);
            i++;
          }
          i--; // Adjust index after copying string
          break;
        }
        default:
          out[i-1] = '%';
          out[i] = (fmt[i]); // Print the character as is if not recognized
      }
    } else {
      out[i] = (fmt[i]);
    }
  }
  out[i] = '\0'; // Null-terminate the string
  va_end(args);
  return i; // Return the number of characters written
}

int snprintf(char *out, size_t n, const char *fmt, ...) {
  panic("Not implemented");
}

int vsnprintf(char *out, size_t n, const char *fmt, va_list ap) {
  panic("Not implemented");
}

#endif
