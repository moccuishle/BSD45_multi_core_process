#!/bin/sh
# Build the EDG 3.0 (2002 tag, -cafd8bd) C++/C front end inside the BSD45 guest.
#
# Everything here runs in the guest with the guest's own gcc 2.3.3. No host
# cross compilation, by design.
#
# Layout expected: this script sits in /mnt/edg30 and src/ is beside it.
# Usage:  cd /mnt/edg30 && /bin/sh build_edg.sh
#
# The file list is explicit on purpose: the 4.4BSD /bin/sh in this root has no
# reliable globbing for large argument lists, and our own make is serial, so a
# single gcc invocation with every name spelled out is the least surprising
# thing that can work.

set -e
cd src

CC=/usr/bin/gcc
CFLAGS="-O -I. -I../include_c++ -I../include_c99"

echo "EDG30_BUILD_START"

$CC -c $CFLAGS attribute.c c_gen_be.c cfe.c class_decl.c cmd_line.c const_ints.c cp_gen_be.c debug.c decl_inits.c decl_spec.c declarator.c decls.c def_arg.c disambig.c error.c expr.c exprutil.c extasm.c fe_init.c fe_wrapup.c float_pt.c folding.c func_def.c host_envir.c il_alloc.c il_display.c il_read.c il_to_str.c il_walk.c il_write.c il.c inline.c layout.c lexical.c literals.c lookup.c lower_c99.c lower_eh.c lower_il.c lower_init.c lower_name.c macro.c mem_manage.c overload.c pch.c pragma.c preproc.c scope_stk.c src_seq.c statements.c symbol_ref.c symbol_tbl.c sys_predef.c target.c templates.c trans_copy.c trans_corresp.c trans_unit.c types.c

echo "EDG30_COMPILE_DONE"
ls -l *.o | wc -l
$CC -o ../cfe *.o

echo "EDG30_LINK_DONE"
ls -l ../cfe
