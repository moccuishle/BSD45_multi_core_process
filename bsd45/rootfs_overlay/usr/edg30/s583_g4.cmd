set confirm off
set height 0
set width 240
file /mnt/tmp/runtime_wks
run /mnt/tmp/s583test.exe
echo ===CRASH===\n
info registers
echo ===GLOBALS===\n
x/8wx 0x88fe0a0
echo ===GHEAP===\n
set $gh = *(unsigned int*)0x88fee7c
p/x $gh
x/10wx $gh+0x450
echo ===GHEAPSTR===\n
x/s *(unsigned int*)($gh+0x468)
echo ===LHEAP===\n
set $lh = *(unsigned int*)0x88fee74
p/x $lh
x/8wx $lh
quit
