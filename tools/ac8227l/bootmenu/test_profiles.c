/* QEMU user-mode test. Use the same ARM syscalls on a temporary ramdisk tree.
 * No mounts, device access, exec or reboot. */
#define PROFILE_TEST
#define _start unused_start
#include "bootmenu.c"
#undef _start

void profile_main(sl *sp){
 char **argv=(char **)(sp+1);
 if(sp[0]!=2)sys(SYS_exit,2,0,0,0);
 enum profile result=select_profile(vendor_profile(),argv[1]);
 int r=restore_profile(result);
 sys(SYS_exit,r<0?1:0,0,0,0);
}
__attribute__((naked)) void _start(void){asm volatile("mov r0, sp\n bl profile_main\n mov r7,#1\n svc 0");}
