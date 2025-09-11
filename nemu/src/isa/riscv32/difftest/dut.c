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
#include <cpu/difftest.h>
#include "../local-include/reg.h"

bool isa_difftest_checkregs(CPU_state *ref_r, vaddr_t pc) {
  for(int i = 0; i < 32; i ++) {
    if(cpu.gpr[i] != ref_r->gpr[i]) {
      printf("GPR %s is different, dut: 0x%08x, ref: 0x%08x\n", reg_name(i), cpu.gpr[i], ref_r->gpr[i]);
      return false;
    }
  }
  if(cpu.pc != pc) {
    printf("PC is different, dut: 0x%08x, ref: 0x%08x\n", cpu.pc, pc);
    return false;
  }
  if(cpu.csr[MEPC] != ref_r->csr[MEPC]) {
    printf("CSR mepc is different, dut: 0x%08x, ref: 0x%08x\n", cpu.csr[MEPC], ref_r->csr[MEPC]);
    return false;
  }
  if(cpu.csr[MCAUSE] != ref_r->csr[MCAUSE]) {
    printf("CSR mcause is different, dut: 0x%08x, ref: 0x%08x\n", cpu.csr[MCAUSE], ref_r->csr[MCAUSE]);
    return false;
  }
  if(cpu.csr[MSTATUS] != ref_r->csr[MSTATUS]) {
    printf("CSR mstatus is different, dut: 0x%08x, ref: 0x%08x\n", cpu.csr[MSTATUS], ref_r->csr[MSTATUS]);
    return false;
  }
  if(cpu.csr[MTVEC] != ref_r->csr[MTVEC]) {
    printf("CSR mtvec is different, dut: 0x%08x, ref: 0x%08x\n", cpu.csr[MTVEC], ref_r->csr[MTVEC]);
    return false;
  }
  return true;
}

void isa_difftest_attach() {
}
