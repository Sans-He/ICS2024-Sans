/***************************************************************************************
* Copyright (c) 2014-2024 Zihao Yu, Nanjing University
*
* NEMU is licensed under Mulan PSL v2.
* You can use this software according to the terms and conditions of the Mulan PSL v2.
* You may obtain a copy of Mulan PSL v2 at:
*          http://license.coscl.org.cn/MulanPSL2
*
* THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
* EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
* MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
*
* See the Mulan PSL v2 for more details.
***************************************************************************************/

#include <isa.h>
#include <cpu/cpu.h>
#include <readline/readline.h>
#include <readline/history.h>
#include "sdb.h"
#include <elf.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

#ifndef FTRACE
#define FTRACE 1
  struct ftrace_node{
    char name[100];
    vaddr_t addr;
    int size;
  };
#endif

struct ftrace_node f_node[10000];
int sym_num;
int ftrace_layer = 0;

void ftrace_call_i(word_t src1, word_t imm, int rd, word_t pc) {
  word_t func = pc + imm;
  FILE *file = fopen("/home/sans/code/ics2024/nemu/build/ftrace.log", "a");
  //printf("ftrace: call %08x\n", func);
  for(int i=0 ; i<sym_num; i++){
    if(func == f_node[i].addr){
      fprintf(file,"ftrace: call %s(%d) at " FMT_WORD "\n", f_node[i].name, f_node[i].size, func);
      ftrace_layer++;
      break;
    }
  }
  fclose(file);
}

void ftrace_ret_i(word_t src1, word_t imm, int rd, word_t pc) {
  //printf("ftrace: ret %08x\n", pc);
  FILE *file = fopen("/home/sans/code/ics2024/nemu/build/ftrace.log", "a");
  word_t func = pc;
  for(int i=0 ; i<sym_num; i++){
    if(pc > f_node[i].addr && pc < f_node[i].addr + f_node[i].size) {
      fprintf(file,"ftrace: return from %s(%d) at " FMT_WORD "\n", f_node[i].name, f_node[i].size, func);
      ftrace_layer--;
      if(ftrace_layer < 0) {
        ftrace_layer = 0;
      }
      break;
    }
  }
  fclose(file);
}

static int is_batch_mode = false;
int is_ftrace_mode = false;

void init_regex();
void init_wp_pool();


/* We use the `readline' library to provide more flexibility to read from stdin. */
static char* rl_gets() {
  static char *line_read = NULL;

  if (line_read) {
    free(line_read);
    line_read = NULL;
  }

  line_read = readline("(nemu) ");

  if (line_read && *line_read) {
    add_history(line_read);
  }

  return line_read;
}

static int cmd_c(char *args) {
  cpu_exec(-1);
  return 0;
}


static int cmd_q(char *args) {
  /* Set the NEMU state to NEMU_QUIT, which will cause the engine to exit. */
  set_nemu_state(NEMU_QUIT, cpu.pc, 0);
  return -1;
}

static int cmd_cal(char *args) {
  bool success = true;
  word_t result = expr(args, &success);
  if (success) {
    printf("Result: %u\n", result);
  }
  else {
    printf("Error in expression evaluation.\n");
  }
  return 0; 
}

static int cmd_help(char *args);

static struct {
  const char *name;
  const char *description;
  int (*handler) (char *);
} cmd_table [] = {
  { "help", "Display information about all supported commands", cmd_help },
  { "c", "Continue the execution of the program", cmd_c },
  { "q", "Exit NEMU", cmd_q },
  { "\"","calculate the expression", cmd_cal },
  /* TODO: Add more commands */

};

#define NR_CMD ARRLEN(cmd_table)

static int cmd_help(char *args) {
  /* extract the first argument */
  char *arg = strtok(NULL, " ");
  int i;

  if (arg == NULL) {
    /* no argument given */
    for (i = 0; i < NR_CMD; i ++) {
      printf("%s - %s\n", cmd_table[i].name, cmd_table[i].description);
    }
  }
  else {
    for (i = 0; i < NR_CMD; i ++) {
      if (strcmp(arg, cmd_table[i].name) == 0) {
        printf("%s - %s\n", cmd_table[i].name, cmd_table[i].description);
        return 0;
      }
    }
    printf("Unknown command '%s'\n", arg);
  }
  return 0;
}

void ftrace(char *file_name) {
  FILE *file = fopen("/home/sans/code/ics2024/nemu/build/ftrace.log", "w");
  fclose(file);
  is_ftrace_mode = true;
  Elf32_Ehdr ehdr;
  printf("ftrace: file_name=%s\n", file_name);
  int fd = open(file_name, O_RDONLY);
  if(fd < 0) {
    perror("Failed to open ELF file");
    return;
  }
  int ret = pread(fd, &ehdr, sizeof(ehdr),0);
  if (ret != sizeof(ehdr)) {
    perror("Failed to read ELF header");
    close(fd);
    return;
  }
  printf("ELF_sh_num:shnum=%d\n", ehdr.e_shnum);
  fflush(stdout);
//找到段头表
  Elf32_Shdr Shdr[10000];
  ret = pread(fd, &Shdr , ehdr.e_shentsize * ehdr.e_shnum, ehdr.e_shoff); 
  if (ret != ehdr.e_shentsize* ehdr.e_shnum) {
    perror("Failed to read ELF header");
    close(fd);
    return;
  }
  Elf32_Shdr *shstrtab = &Shdr[ehdr.e_shstrndx];
  char shstrtab_name[shstrtab->sh_size];
  ret = pread(fd, shstrtab_name , shstrtab->sh_size, shstrtab->sh_offset);
  //printf("shstrtab_name=%s\n", shstrtab_name + Shdr[1].sh_name);
//找到符号表
  int symtab_index = -1;
  for (int i = 0; i < ehdr.e_shnum; i++) {
    if (Shdr[i].sh_type == SHT_SYMTAB) {
      symtab_index = i;
      break;
    }
  }
  printf("symtab_index=%d\n", symtab_index);
  Elf32_Sym symtab[10000];
  ret = pread(fd, &symtab , Shdr[symtab_index].sh_size, Shdr[symtab_index].sh_offset);
  sym_num = Shdr[symtab_index].sh_size / sizeof(Elf32_Sym);
//找到字符串表
  int strtab_index = -1;
  for (int i = 0; i < ehdr.e_shnum; i++){
    if( strcmp(shstrtab_name + Shdr[i].sh_name, ".strtab") == 0) {
      strtab_index = i;
      break;
    }
  }
  printf("strtab_index=%d\n", strtab_index);
  char strtab_name[Shdr[strtab_index].sh_size];
  ret = pread(fd, strtab_name , Shdr[strtab_index].sh_size, Shdr[strtab_index].sh_offset);
  for(int i = 0; i < sym_num;i++){
    int type = ELF32_ST_TYPE(symtab[i].st_info);
    if(type == STT_FUNC && symtab[i].st_value != 0) {
      strcpy(f_node[i].name, strtab_name + symtab[i].st_name);
      f_node[i].addr = symtab[i].st_value;
      f_node[i].size = symtab[i].st_size;
      printf("f_node[%d]: name=%s, addr=0x%x, size=%d\n", i, f_node[i].name, f_node[i].addr, f_node[i].size);
    }
  }
  return;
}


void sdb_set_batch_mode() {
  is_batch_mode = true;
}

void sdb_mainloop() {
  if (is_batch_mode) {
    cmd_c(NULL);
    return;
  }

  for (char *str; (str = rl_gets()) != NULL; ) {
    char *str_end = str + strlen(str);
    /* extract the first token as the command */

    char *cmd = strtok(str, " ");
    if (cmd == NULL) { continue; }
    if(cmd[0] == '"'){
      cmd_cal(cmd);
      continue;
    }
    /* treat the remaining string as the arguments,
     * which may need further parsing
     */
    char *args = cmd + strlen(cmd) + 1;
    if (args >= str_end) {
      args = NULL;
    }

#ifdef CONFIG_DEVICE
    extern void sdl_clear_event_queue();
    sdl_clear_event_queue();
#endif

    int i;
    for (i = 0; i < NR_CMD; i ++) {
      if (strcmp(cmd, cmd_table[i].name) == 0) {
        if (cmd_table[i].handler(args) < 0) { return; }
        break;
      }
    }

    if (i == NR_CMD) { printf("Unknown command '%s'\n", cmd); }
  }
}


void init_sdb() {
  /* Compile the regular expressions. */
  init_regex();

  /* Initialize the watchpoint pool. */
  init_wp_pool();
}
