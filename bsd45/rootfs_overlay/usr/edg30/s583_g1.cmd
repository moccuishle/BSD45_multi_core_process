set confirm off
set height 0
set width 240
file /mnt/tmp/runtime_wks
break *0x8821b38
commands
silent
printf "ADD "
x/5wx $esp
continue
end
break *0x88225e8
commands
silent
printf "CEQ "
x/5wx $esp
continue
end
run /mnt/tmp/diag2.exe
echo G1_END\n
