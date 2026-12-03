#!/usr/bin/env bash
# soak_p1.sh - 8-core mixed-load soak for RESUME-TASK §7.1 (P1).
#
#   bash tools/soak_p1.sh [loops] [smp] [mem] [smpuser] [smpbal]
#
#     loops    mixed-load iterations              (default 300)
#     smp      vCPUs                              (default 8)
#     mem      guest RAM in MB                    (default 3072)
#     smpuser  1 = send `smpuser` after smpon     (default 1)
#              0 = leave the AP-dispatch default alone.  Since S432 that
#              default is ON, so 0 is the "default boot path" run §7.1
#              step 3 asks for; 1 is still useful to exercise the toggle.
#     smpbal   1 = send `smpbal` after smpon (S437: load balancing on).
#
# Why it is built this way (see §7.1 "3 小时" and qdrive.py --sync):
#   * ONE QEMU for the whole run.  A boot costs minutes under TCG, so paying
#     it once is the only way to get hundreds of loops done.
#   * Every command waits for the shell prompt instead of a fixed --gap.  The
#     old soak spent ~55% of its wall clock sleeping (6 x 1.5 s per loop) and
#     could not tell "slow" from "wedged".
#   * A loop keeps the exec count low but the load high: pthread (4000 sync
#     ops + join + detach) and aiotest (the S432 aio handshake) do the real
#     work; ls/ps/date keep the BKL-free path walk and fd table exercised.
#     rdstress (fork + concurrent read) every 10 loops, pthpre/pthmain every
#     25.
#   * --abort-after stops the run when the guest stops answering, instead of
#     burning the whole --timeout on a wedged machine.
set -u
LOOPS=${1:-300}
SMP=${2:-8}
MEM=${3:-3072}
SMPUSER=${4:-1}
SMPBAL=${5:-0}

HERE=$(cd "$(dirname "$0")" && pwd)
cd "$HERE/.." || exit 1
export PATH=/c/msys64/ucrt64/bin:$PATH
export MSYS_NO_PATHCONV=1

mkdir -p /c/tmp
CMDFILE=/c/tmp/soak_p1.cmds
LOG=/c/tmp/soak_p1.log
VLOG=/c/tmp/soak_p1.verbose
GAPLOG=/c/tmp/soak_p1.gaps
rm -f "$CMDFILE" "$LOG" "$VLOG" "$GAPLOG"

{
	echo smpon
	# S7.8.5.5: pass the value explicitly.  `smpuser` used to be a bare
	# toggle whose default is already 1, so "smpuser" turned AP dispatch
	# *off* and every soak silently ran on the BSP alone.
	# 显式传值：`smpuser` 原是无参取反，而默认值已是 1，于是"smpuser"
	# 反而把 AP 投放关掉，所有 soak 都悄悄只在 BSP 上跑。
	if [ "$SMPUSER" != "0" ]; then
		echo "smpuser 1"
	else
		echo "smpuser 0"
	fi
	if [ "$SMPBAL" != "0" ]; then
		echo smpbal
	fi
	echo shell
	for ((i = 1; i <= LOOPS; i++)); do
		echo "/bin/pthread"
		echo "/bin/aiotest"
		echo "ls /bin"
		echo "ps"
		echo "date"
		if ((i % 10 == 0)); then
			echo "/bin/rdstress"
		fi
		if ((i % 25 == 0)); then
			echo "/bin/pthpre"
			echo "/bin/pthmain"
		fi
	done
	# +5: the shell dies and never prints a prompt again, so do not make the
	# sync wait burn --max-wait on the last command
	echo "exit 0+5"
} >"$CMDFILE"

echo "soak: $LOOPS loops, smp=$SMP, mem=${MEM}MB, smpuser=${SMPUSER} smpbal=${SMPBAL}, $(wc -l <"$CMDFILE") commands"
echo "soak: log=$LOG verbose=$VLOG"

# S451: pin to the P-cores (0x0FFF) so soak numbers are not polluted by E-cores.
python tools/qdrive.py --iso out/BSD45-ELF-x86.iso --mem "$MEM" --smp "$SMP" \
	${SOAK_AFFINITY:+--affinity $SOAK_AFFINITY} \
	--boot-wait 300 --timeout $((LOOPS * 25 + 1200)) \
	--sync --max-wait 90 --tail-wait 20 --verbose --abort-after 3 \
	--gaplog C:/tmp/soak_p1.gaps \
	--cmdfile C:/tmp/soak_p1.cmds --log C:/tmp/soak_p1.log 2>"$VLOG"
RC=$?

count() { n=$(grep -ci "$2" "$1" 2>/dev/null); echo "${n:-0}"; }

echo "=== soak 结果 ==="
echo "qdrive rc       : $RC"
echo "user exit 0     : $(count "$LOG" 'user exit 0')"
echo "TRAP            : $(count "$LOG" 'TRAP')"
echo "user fault      : $(count "$LOG" 'user fault')"
echo "triple fault    : $(count "$LOG" 'triple fault')"
echo "STACK OVERFLOW  : $(count "$LOG" 'STACK OVERFLOW')"
echo "no prompt       : $(count "$VLOG" 'no prompt after')"
echo "serial gaps     : $(grep -c '^=== gap' "$GAPLOG" 2>/dev/null || echo 0)"
echo "longest gap     : $(grep -o '^=== gap [0-9.]*' "$GAPLOG" 2>/dev/null | sort -k3 -g | tail -1)"
echo "pthread PASS    : $(count "$LOG" 'pthreadtest: PASS')"
echo "aiotest PASS    : $(count "$LOG" 'aiotest: PASS')"
