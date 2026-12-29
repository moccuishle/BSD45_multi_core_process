set confirm off
set height 0
set width 240
file /mnt/tmp/runtime_wks
break *0x8821b38
run /mnt/tmp/diag2.exe
echo HITADD\n
dump memory /mnt/tmp/main_jit.bin 0x5ba091d0 0x5ba09a4a
echo DUMPED\n
quit
