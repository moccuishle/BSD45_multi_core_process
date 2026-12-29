#!/bin/sh
export PATH=/usr/bin:/bin:$PATH
export TMPDIR=/mnt/tmp
export PAL_DISABLE_ASSERTS=1
cd /mnt/tmp
echo STRESS_START
for g in 1 2 3 4 5 6 7 8 9 10
do
  for i in 0 1 2 3 4 5 6 7 8 9
  do
    rm -rf /tmp/.rotor-pal-*
    /mnt/tmp/runtime_wks /mnt/tmp/hello.exe > /mnt/tmp/st_hello.txt 2>/dev/null
    a=$?
    grep "Hello from BSD45 C#" /mnt/tmp/st_hello.txt > /dev/null
    ha=$?
    rm -rf /tmp/.rotor-pal-*
    /mnt/tmp/runtime_wks /mnt/tmp/bcltest.exe > /mnt/tmp/st_bcl.txt 2>/dev/null
    b=$?
    grep "BCLTEST done fc=3" /mnt/tmp/st_bcl.txt > /dev/null
    hb=$?
    c=0
    hc=0
    tag=smoke
    if [ $i -eq 0 ]; then
      rm -rf /tmp/.rotor-pal-*
      /mnt/tmp/runtime_wks /mnt/tmp/s583test.exe > /mnt/tmp/st_s583.txt 2>/dev/null
      c=$?
      grep "S583TEST done pass=91 fail=0" /mnt/tmp/st_s583.txt > /dev/null
      hc=$?
      tag=full
    fi
    ok=NO
    if [ $a -eq 0 ]; then
      if [ $b -eq 0 ]; then
        if [ $c -eq 0 ]; then
          if [ $ha -eq 0 ]; then
            if [ $hb -eq 0 ]; then
              if [ $hc -eq 0 ]; then
                ok=YES
              fi
            fi
          fi
        fi
      fi
    fi
    echo "ITER $g-$i tag=$tag ok=$ok rc=$a/$b/$c hg=$ha/$hb/$hc"
  done
done
echo STRESS_SUMMARY_DONE
echo STRESS_DONE
