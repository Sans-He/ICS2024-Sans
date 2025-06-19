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
  int pos_fmt = 0;
  int pos_out = 0;
  for(pos_fmt=0; fmt[pos_fmt] != '\0'; pos_fmt++) {
    if(fmt[pos_fmt] == '%') {
      pos_fmt++; // Move to the format specifier
      switch(fmt[pos_fmt]) {
        case 'd': {
          int num = va_arg(args, int);
          char a[20];
          int count = 0;
          while(num!=0){
            a[count] = ((char)('0' + num%10));
            count++;
            num /= 10;
          }
          for(int j = count - 1; j >= 0; j--) {
            out[pos_out] = a[j];
            pos_out++;
          } 
          break;
        }
        case 's': {
          char *str = va_arg(args, char *);
          for(int j = 0; str[j] != '\0'; j++) {
            out[pos_out] = (str[j]);
            pos_out++;
          }
          break;
        }
        default:
          pos_fmt--; // If not recognized, stay at the current position
          out[pos_out] = (fmt[pos_fmt]); // Print the character as is
          pos_out++;
          break;
      }
    } else {
      out[pos_out] = (fmt[pos_fmt]);
      pos_out++;  
    }
  }
  out[pos_out] = '\0'; // Null-terminate the string
  va_end(args);
  return pos_out; // Return the number of characters written
}

int snprintf(char *out, size_t n, const char *fmt, ...) {
  panic("Not implemented");
}

int vsnprintf(char *out, size_t n, const char *fmt, va_list ap) {
  panic("Not implemented");
}

#endif
