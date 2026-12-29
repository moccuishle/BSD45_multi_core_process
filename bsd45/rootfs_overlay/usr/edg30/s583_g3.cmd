set confirm off
set height 0
set width 1000
file /mnt/tmp/runtime_wks
break *0x8821b38
info breakpoints
run /mnt/tmp/diag2.exe
echo HITADD\n
x/543wx 0x5ba091d0
echo DUMPED\n
quit
