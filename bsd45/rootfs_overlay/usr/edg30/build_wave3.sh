#!/bin/sh
cd /mnt/edg30
/bin/mkdir -p /mnt/tmp /mnt/tmp/wave3
# S577-20: always drop ALL wave3 objects (guest rm has no recursive delete and
# make does not track the EH-fix change), then rebuild 58 objects + link csc_wks.
/bin/rm -f /mnt/tmp/wave3/sccomp/alloc.o /mnt/tmp/wave3/sccomp/bitset.o /mnt/tmp/wave3/sccomp/clsdrec.o /mnt/tmp/wave3/sccomp/compiler.o /mnt/tmp/wave3/sccomp/complus.o /mnt/tmp/wave3/sccomp/controller.o /mnt/tmp/wave3/sccomp/cscmgd.o /mnt/tmp/wave3/sccomp/dllmain.o /mnt/tmp/wave3/sccomp/emitter.o /mnt/tmp/wave3/sccomp/error.o /mnt/tmp/wave3/sccomp/factory.o /mnt/tmp/wave3/sccomp/fncbind.o /mnt/tmp/wave3/sccomp/fncpbind.o /mnt/tmp/wave3/sccomp/ilgen.o /mnt/tmp/wave3/sccomp/import.o /mnt/tmp/wave3/sccomp/inputset.o /mnt/tmp/wave3/sccomp/inttree.o /mnt/tmp/wave3/sccomp/lexer.o /mnt/tmp/wave3/sccomp/map.o /mnt/tmp/wave3/sccomp/memlook.o /mnt/tmp/wave3/sccomp/metaattr.o /mnt/tmp/wave3/sccomp/metahelp.o /mnt/tmp/wave3/sccomp/namemgr.o /mnt/tmp/wave3/sccomp/nullable.o /mnt/tmp/wave3/sccomp/operators.o /mnt/tmp/wave3/sccomp/options.o /mnt/tmp/wave3/sccomp/parser.o /mnt/tmp/wave3/sccomp/pefile.o /mnt/tmp/wave3/sccomp/sccomp.o /mnt/tmp/wave3/sccomp/simpleparser.o /mnt/tmp/wave3/sccomp/sourceparser.o /mnt/tmp/wave3/sccomp/srcdata.o /mnt/tmp/wave3/sccomp/srcmod.o /mnt/tmp/wave3/sccomp/symmgr.o /mnt/tmp/wave3/sccomp/textparser.o /mnt/tmp/wave3/sccomp/typebind.o /mnt/tmp/wave3/shared/checksum.o /mnt/tmp/wave3/shared/file.o /mnt/tmp/wave3/shared/locks.o /mnt/tmp/wave3/shared/mempool_wrap.o /mnt/tmp/wave3/shared/node.o /mnt/tmp/wave3/shared/positiondata.o /mnt/tmp/wave3/shared/satellite.o /mnt/tmp/wave3/shared/strbuild.o /mnt/tmp/wave3/shared/table.o /mnt/tmp/wave3/unilib/ucase.o /mnt/tmp/wave3/unilib/ucasemt.o /mnt/tmp/wave3/unilib/ugentab.o /mnt/tmp/wave3/unilib/uniapi.o /mnt/tmp/wave3/unilib/utable.o /mnt/tmp/wave3/unilib/utf.o /mnt/tmp/wave3/scc/scc.o /mnt/tmp/wave3/scc/compilerhost.o /mnt/tmp/wave3/alink/dll/alinklib.o /mnt/tmp/wave3/alink/dll/asmlink.o /mnt/tmp/wave3/alink/dll/assembly.o /mnt/tmp/wave3/alink/dll/resfile.o /mnt/tmp/wave3/alink/merge/merge.o
echo W3_START
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.wave3 > /mnt/tmp/wave3_make.out 2>&1
echo "W3_RC=$?"
TMPDIR=/mnt/tmp /usr/bin/gcc -O -c /mnt/edg30/stubs/csc_stubs.c -o /mnt/tmp/csc_stubs.o > /mnt/tmp/csc_stubs.log 2>&1
echo "CSC_STUBS_RC=$?"
TMPDIR=/mnt/tmp /usr/bin/gcc -O -c /mnt/edg30/stubs/csc_ctors.c -o /mnt/tmp/csc_ctors.o >> /mnt/tmp/csc_stubs.log 2>&1
echo "CSC_CTORS_RC=$?"
echo W3_LINK
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_csc.sh > /mnt/tmp/link_csc.log 2>&1
echo "LINK_CSC_RC=$?"
tail -25 /mnt/tmp/link_csc.log
echo W3_ALLDONE_0