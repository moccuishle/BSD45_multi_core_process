#line 1 "../../src/print.c"

/* <<cfront 1.2.1 2/16/87>> */
/* < ../../src/print.c */
char *_new(); char _delete(); char *_vec_new(); char _vec_delete();

#line 1 "../../src/print.c"

#line 11 "../../incl/stdio.h"
struct _iobuf {	/* sizeof _iobuf == 16 */

#line 13 "../../incl/stdio.h"
int __iobuf__cnt ;
char *__iobuf__ptr ;

#line 19 "../../incl/stdio.h"
char *__iobuf__base ;

#line 24 "../../incl/stdio.h"
char __iobuf__flag ;

#line 26 "../../incl/stdio.h"
char __iobuf__file ;
};
extern struct _iobuf _iob [20];

#line 43 "../../incl/stdio.h"
extern int _flsbuf ();
extern int _filbuf ();

#line 58 "../../incl/stdio.h"
extern struct _iobuf *fopen ();
extern struct _iobuf *fdopen ();
extern struct _iobuf *freopen ();
extern long ftell ();
extern char *fgets ();

#line 69 "../../incl/stdio.h"
extern char *gets ();
extern int puts ();
extern int fputs ();
extern int printf ();
extern int fprintf ();
extern int sprintf ();
extern int scanf ();
extern int fscanf ();
extern int sscanf ();
extern int fread ();
extern int fwrite ();
extern int fclose ();
extern int fflush ();
extern char clearerr ();
extern int fseek ();
extern char rewind ();
extern int getw ();
extern int fgetc ();
extern struct _iobuf *popen ();
extern int pclose ();
extern int putw ();
extern int fputc ();
extern char setbuf ();
extern int ungetc ();

#line 94 "../../incl/stdio.h"
extern char exit ();
extern int abort ();

#line 97 "../../incl/stdio.h"
extern int atoi ();
extern double atof ();
extern long atol ();

#line 104 "../../incl/stdio.h"
extern struct _iobuf *tmpfile ();
extern char *ctermid ();
extern char *cuserid ();
extern char *tempnam ();
extern char *tmpnam ();

#line 110 "../../incl/stdio.h"
extern char perror ();

#line 112 "../../incl/stdio.h"
extern int errno ;
extern char *sys_errlist [];
extern int sys_nerr ;
extern unsigned char *_bufendtab [];

#line 19 "../../src/token.h"
extern char lex_clear ();
extern char ktbl_init ();
extern char otbl_init ();

#line 32 "../../src/token.h"
extern char *keys [256];

#line 2 "../../src/typedef.h"
typedef unsigned char TOK ;
typedef struct node *PP ;
typedef char bit ;
typedef int (*PFI )();
typedef char (*PFV )();
typedef struct node *Pnode ;
typedef struct key *Pkey ;
typedef struct name *Pname ;
typedef struct basetype *Pbase ;
typedef struct type *Ptype ;
typedef struct fct *Pfct ;
typedef struct field *Pfield ;
typedef struct expr *Pexpr ;
typedef struct qexpr *Pqexpr ;
typedef struct texpr *Ptexpr ;
typedef struct classdef *Pclass ;
typedef struct enumdef *Penum ;
typedef struct stmt *Pstmt ;
typedef struct estmt *Pestmt ;
typedef struct tstmt *Ptstmt ;
typedef struct vec *Pvec ;
typedef struct ptr *Pptr ;
typedef struct block *Pblock ;
typedef struct table *Ptable ;
typedef struct loc Loc ;
typedef struct call *Pcall ;
typedef struct gen *Pgen ;
typedef struct ref *Pref ;
typedef struct name_list *Plist ;
typedef struct iline *Pin ;
typedef struct nlist *Pnlist ;
typedef struct slist *Pslist ;
typedef struct elist *Pelist ;

#line 28 "../../src/cfront.h"
extern bit old_fct_accepted ;

#line 32 "../../src/cfront.h"
extern bit fct_void ;

#line 42 "../../src/cfront.h"
extern char *prog_name ;
extern int inline_restr ;
extern bit emode ;

#line 47 "../../src/cfront.h"
extern Pname name_free ;
extern Pexpr expr_free ;
extern Pstmt stmt_free ;

#line 52 "../../src/cfront.h"
extern int Nspy ;
extern int Nfile ;

#line 53 "../../src/cfront.h"
extern int Nline ;

#line 53 "../../src/cfront.h"
extern int Ntoken ;

#line 53 "../../src/cfront.h"
extern int Nname ;

#line 53 "../../src/cfront.h"
extern int Nfree_store ;

#line 53 "../../src/cfront.h"
extern int Nalloc ;

#line 53 "../../src/cfront.h"
extern int Nfree ;
extern int Nn ;

#line 54 "../../src/cfront.h"
extern int Nbt ;

#line 54 "../../src/cfront.h"
extern int Nt ;

#line 54 "../../src/cfront.h"
extern int Ne ;

#line 54 "../../src/cfront.h"
extern int Ns ;

#line 54 "../../src/cfront.h"
extern int Nstr ;

#line 54 "../../src/cfront.h"
extern int Nc ;

#line 54 "../../src/cfront.h"
extern int Nl ;
extern int NFn ;

#line 55 "../../src/cfront.h"
extern int NFtn ;

#line 55 "../../src/cfront.h"
extern int NFpv ;

#line 55 "../../src/cfront.h"
extern int NFbt ;

#line 55 "../../src/cfront.h"
extern int NFf ;

#line 55 "../../src/cfront.h"
extern int NFs ;

#line 55 "../../src/cfront.h"
extern int NFc ;

#line 55 "../../src/cfront.h"
extern int NFe ;

#line 55 "../../src/cfront.h"
extern int NFl ;

#line 57 "../../src/cfront.h"
extern TOK lex ();
extern Pname syn ();

#line 60 "../../src/cfront.h"
extern char init_print ();
extern char init_lex ();
extern char int_syn ();
extern char ext ();

#line 65 "../../src/cfront.h"
extern char *make_name ();

#line 68 "../../src/cfront.h"
struct loc {	/* sizeof loc == 4 */

#line 69 "../../src/cfront.h"
short _loc_file ;
short _loc_line ;
};

#line 72 "../../src/cfront.h"
char _loc_put ();
char _loc_putline ();

#line 77 "../../src/cfront.h"
extern Loc curloc ;
extern int curr_file ;

#line 80 "../../src/cfront.h"
union _C1 {	/* sizeof _C1 == 4 */

#line 82 "../../src/cfront.h"
char *__C1_p ;
int __C1_i ;
};
struct ea {	/* sizeof ea == 4 */
union _C1 _ea__O1 ;
};

#line 86 "../../src/cfront.h"
	/* overload _ctor: */

#line 87 "../../src/cfront.h"

#line 88 "../../src/cfront.h"

#line 91 "../../src/cfront.h"
extern struct ea *ea0 ;

#line 94 "../../src/cfront.h"
int error ();
int errorFPCloc__PC_RCea__RCea__RCea__RCea___ ();
int errorFI_PC_RCea__RCea__RCea__RCea___ ();
int errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ();

#line 100 "../../src/cfront.h"
extern int error_count ;
extern bit debug ;
extern int vtbl_opt ;
extern struct _iobuf *out_file ;
extern struct _iobuf *in_file ;
extern char scan_started ;
extern bit warn ;

#line 109 "../../src/cfront.h"
extern int br_level ;
extern int bl_level ;
extern Ptable ktbl ;
extern Ptable gtbl ;
extern char *oper_name ();
extern Pclass ccl ;
extern Pbase defa_type ;
extern Pbase moe_type ;

#line 119 "../../src/cfront.h"
extern Pstmt Cstmt ;
extern Pname Cdcl ;
extern char put_dcl_context ();

#line 123 "../../src/cfront.h"
extern Ptable any_tbl ;
extern Pbase any_type ;

#line 127 "../../src/cfront.h"
extern Pbase int_type ;
extern Pbase char_type ;
extern Pbase short_type ;
extern Pbase long_type ;
extern Pbase uint_type ;
extern Pbase float_type ;
extern Pbase double_type ;
extern Pbase void_type ;

#line 137 "../../src/cfront.h"
extern Pbase uchar_type ;
extern Pbase ushort_type ;
extern Pbase ulong_type ;
extern Ptype Pchar_type ;
extern Ptype Pint_type ;
extern Ptype Pfctvec_type ;
extern Ptype Pfctchar_type ;
extern Ptype Pvoid_type ;
extern Pbase zero_type ;

#line 147 "../../src/cfront.h"
extern int byte_offset ;
extern int bit_offset ;
extern int max_align ;
extern int stack_size ;
extern int enum_count ;
extern int const_save ;

#line 155 "../../src/cfront.h"
extern Pexpr dummy ;
extern Pexpr zero ;
extern Pexpr one ;
extern Pname sta_name ;

#line 164 "../../src/cfront.h"
struct node {	/* sizeof node == 4 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;
};

#line 171 "../../src/cfront.h"
extern Pclass Ebase ;

#line 171 "../../src/cfront.h"
extern Pclass Epriv ;

#line 174 "../../src/cfront.h"
struct table {	/* sizeof table == 32 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 176 "../../src/cfront.h"
char _table_init_stat ;

#line 180 "../../src/cfront.h"
short _table_size ;
short _table_hashsize ;
short _table_free_slot ;
Pname *_table_entries ;
short *_table_hashtbl ;
Pstmt _table_real_block ;

#line 188 "../../src/cfront.h"
Ptable _table_next ;
Pname _table_t_name ;
};

#line 191 "../../src/cfront.h"
struct table *_table__ctor ();

#line 193 "../../src/cfront.h"
Pname _table_look ();
Pname _table_insert ();

#line 196 "../../src/cfront.h"
char _table_grow ();

#line 199 "../../src/cfront.h"
Pname _table_get_mem ();

#line 201 "../../src/cfront.h"
char _table_dcl_print ();
Pname _table_lookc ();
Pexpr _table_find_name ();
char _table_del ();

#line 209 "../../src/cfront.h"
extern bit Nold ;
extern bit vec_const ;

#line 210 "../../src/cfront.h"
extern bit fct_const ;

#line 213 "../../src/cfront.h"
extern char restore ();
extern char set_scope ();
extern Plist modified_tn ;
extern Pbase start_cl ();
extern char end_cl ();
extern Pbase end_enum ();

#line 223 "../../src/cfront.h"
extern bit new_type ;
extern Pname cl_obj_vec ;
extern Pname eobj ;

#line 235 "../../src/cfront.h"
struct type {	/* sizeof type == 4 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 236 "../../src/cfront.h"
bit _type_defined ;
};

#line 239 "../../src/cfront.h"
char *_type_signature ();

#line 241 "../../src/cfront.h"
char _type_print ();
char _type_dcl_print ();
char _type_base_print ();
char _type_del ();

#line 246 "../../src/cfront.h"
Pname _type_is_cl_obj ();
int _type_is_ref ();
char _type_dcl ();
int _type_tsizeof ();
bit _type_tconst ();
TOK _type_set_const ();
int _type_align ();
TOK _type_kind ();

#line 257 "../../src/cfront.h"
bit _type_vec_type ();
bit _type_check ();
Ptype _type_deref ();
Pptr _type_addrof ();

#line 264 "../../src/cfront.h"
struct enumdef {	/* sizeof enumdef == 12 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 236 "../../src/cfront.h"
bit _type_defined ;

#line 265 "../../src/cfront.h"
bit _enumdef_e_body ;
short _enumdef_no_of_enumerators ;
Pname _enumdef_mem ;
};

#line 270 "../../src/cfront.h"
char _enumdef_print ();
char _enumdef_dcl_print ();
char _enumdef_dcl ();
char _enumdef_simpl ();

#line 277 "../../src/cfront.h"
struct classdef {	/* sizeof classdef == 68 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 236 "../../src/cfront.h"
bit _type_defined ;

#line 278 "../../src/cfront.h"
bit _classdef_pubbase ;
bit _classdef_c_body ;
TOK _classdef_csu ;
char _classdef_obj_align ;
char _classdef_bit_ass ;
char _classdef_virt_count ;

#line 285 "../../src/cfront.h"
Pname _classdef_clbase ;
char *_classdef_string ;
Pname _classdef_mem_list ;
Ptable _classdef_memtbl ;
int _classdef_obj_size ;
int _classdef_real_size ;
Plist _classdef_friend_list ;
Pname _classdef_pubdef ;
Plist _classdef_tn_list ;
Pclass _classdef_in_class ;
Ptype _classdef_this_type ;
Pname *_classdef_virt_init ;
Pname _classdef_itor ;
Pname _classdef_conv ;
};

#line 300 "../../src/cfront.h"
struct classdef *_classdef__ctor ();

#line 303 "../../src/cfront.h"
char _classdef_print ();
char _classdef_dcl_print ();
char _classdef_simpl ();

#line 307 "../../src/cfront.h"
char _classdef_print_members ();
char _classdef_dcl ();
bit _classdef_has_friend ();
	/* overload baseof: */
bit _classdef_baseofFPCname___ ();
bit _classdef_baseofFPCclassdef___ ();
Pname _classdef_has_oper ();

#line 316 "../../src/cfront.h"
Pname _classdef_has_ictor ();

#line 332 "../../src/cfront.h"
struct basetype {	/* sizeof basetype == 36 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 236 "../../src/cfront.h"
bit _type_defined ;

#line 333 "../../src/cfront.h"
bit _basetype_b_unsigned ;
bit _basetype_b_const ;
bit _basetype_b_typedef ;
bit _basetype_b_inline ;
bit _basetype_b_virtual ;
bit _basetype_b_short ;
bit _basetype_b_long ;
char _basetype_b_bits ;
char _basetype_b_offset ;
TOK _basetype_b_sto ;
Pname _basetype_b_name ;
Ptable _basetype_b_table ;
Pexpr _basetype_b_field ;
Pname _basetype_b_xname ;
Ptype _basetype_b_fieldtype ;
};

#line 349 "../../src/cfront.h"
struct basetype *_basetype__ctor ();

#line 351 "../../src/cfront.h"
Pbase _basetype_type_adj ();
Pbase _basetype_base_adj ();
Pbase _basetype_name_adj ();
Pname _basetype_aggr ();
char _basetype_normalize ();

#line 357 "../../src/cfront.h"
Pbase _basetype_check ();
char _basetype_dcl_print ();
Pbase _basetype_arit_conv ();

#line 365 "../../src/cfront.h"
struct fct {	/* sizeof fct == 52 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 236 "../../src/cfront.h"
bit _type_defined ;

#line 366 "../../src/cfront.h"
TOK _fct_nargs ;
TOK _fct_nargs_known ;
char _fct_f_virtual ;
char _fct_f_inline ;
Ptype _fct_returns ;
Pname _fct_argtype ;
Ptype _fct_s_returns ;
Pname _fct_f_this ;
Pclass _fct_memof ;
Pblock _fct_body ;
Pname _fct_f_init ;

#line 379 "../../src/cfront.h"
Pexpr _fct_b_init ;

#line 382 "../../src/cfront.h"
Pexpr _fct_f_expr ;
Pexpr _fct_last_expanded ;
Pname _fct_f_result ;
};

#line 386 "../../src/cfront.h"
struct fct *_fct__ctor ();

#line 388 "../../src/cfront.h"
char _fct_argdcl ();

#line 390 "../../src/cfront.h"
Ptype _fct_normalize ();
char _fct_dcl_print ();
char _fct_dcl ();
Pexpr _fct_base_init ();
Pexpr _fct_mem_init ();

#line 396 "../../src/cfront.h"
char _fct_simpl ();
Pexpr _fct_expand ();

#line 402 "../../src/cfront.h"
struct name_list {	/* sizeof name_list == 8 */

#line 403 "../../src/cfront.h"
Pname _name_list_f ;
Plist _name_list_l ;
};

#line 409 "../../src/cfront.h"
struct gen {	/* sizeof gen == 12 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 236 "../../src/cfront.h"
bit _type_defined ;

#line 410 "../../src/cfront.h"
Plist _gen_fct_list ;
char *_gen_string ;
};
struct gen *_gen__ctor ();
Pname _gen_add ();
Pname _gen_find ();

#line 418 "../../src/cfront.h"
struct pvtyp {	/* sizeof pvtyp == 8 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 236 "../../src/cfront.h"
bit _type_defined ;

#line 419 "../../src/cfront.h"
Ptype _pvtyp_typ ;
};

#line 424 "../../src/cfront.h"
struct vec {	/* sizeof vec == 16 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 236 "../../src/cfront.h"
bit _type_defined ;

#line 419 "../../src/cfront.h"
Ptype _pvtyp_typ ;

#line 425 "../../src/cfront.h"
Pexpr _vec_dim ;
int _vec_size ;
};

#line 430 "../../src/cfront.h"
Ptype _vec_normalize ();

#line 435 "../../src/cfront.h"
struct ptr {	/* sizeof ptr == 16 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 236 "../../src/cfront.h"
bit _type_defined ;

#line 419 "../../src/cfront.h"
Ptype _pvtyp_typ ;

#line 436 "../../src/cfront.h"
Pclass _ptr_memof ;
bit _ptr_rdo ;
};

#line 441 "../../src/cfront.h"
Ptype _ptr_normalize ();

#line 446 "../../src/cfront.h"

#line 448 "../../src/cfront.h"
extern bit vrp_equiv ;

#line 460 "../../src/cfront.h"
extern Pexpr next_elem ();
extern char new_list ();
extern char list_check ();
extern Pexpr ref_init ();
extern Pexpr class_init ();
extern Pexpr check_cond ();

#line 478 "../../src/cfront.h"
union _C2 {	/* sizeof _C2 == 4 */

#line 480 "../../src/cfront.h"
Ptype __C2_tp ;
int __C2_syn_class ;
};
union _C3 {	/* sizeof _C3 == 4 */

#line 484 "../../src/cfront.h"
Pexpr __C3_e1 ;
char *__C3_string ;
int __C3_i1 ;
};
union _C4 {	/* sizeof _C4 == 4 */

#line 489 "../../src/cfront.h"
Pexpr __C4_e2 ;
Pexpr __C4_n_initializer ;
char *__C4_string2 ;
};
union _C5 {	/* sizeof _C5 == 4 */

#line 494 "../../src/cfront.h"
Ptype __C5_tp2 ;
Pname __C5_fct_name ;
Pexpr __C5_cond ;
Pname __C5_mem ;
Ptype __C5_as_type ;
Ptable __C5_n_table ;
Pin __C5_il ;
};
struct expr {	/* sizeof expr == 20 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 482 "../../src/cfront.h"
union _C2 _expr__O2 ;

#line 487 "../../src/cfront.h"
union _C3 _expr__O3 ;

#line 492 "../../src/cfront.h"
union _C4 _expr__O4 ;

#line 501 "../../src/cfront.h"
union _C5 _expr__O5 ;
};

#line 503 "../../src/cfront.h"
struct expr *_expr__ctor ();
char _expr__dtor ();

#line 506 "../../src/cfront.h"
char _expr_del ();
char _expr_print ();
Pexpr _expr_typ ();
int _expr_eval ();
int _expr_lval ();
Ptype _expr_fct_call ();
Pexpr _expr_address ();
Pexpr _expr_contents ();
char _expr_simpl ();
Pexpr _expr_expand ();
bit _expr_not_simple ();
Pexpr _expr_try_to_overload ();
Pexpr _expr_docast ();
Pexpr _expr_dovalue ();
Pexpr _expr_donew ();
char _expr_simpl_new ();
char _expr_simpl_delete ();

#line 526 "../../src/cfront.h"
struct texpr {	/* sizeof texpr == 20 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 482 "../../src/cfront.h"
union _C2 _expr__O2 ;

#line 487 "../../src/cfront.h"
union _C3 _expr__O3 ;

#line 492 "../../src/cfront.h"
union _C4 _expr__O4 ;

#line 501 "../../src/cfront.h"
union _C5 _expr__O5 ;
};

#line 530 "../../src/cfront.h"
struct ival {	/* sizeof ival == 20 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 482 "../../src/cfront.h"
union _C2 _expr__O2 ;

#line 487 "../../src/cfront.h"
union _C3 _expr__O3 ;

#line 492 "../../src/cfront.h"
union _C4 _expr__O4 ;

#line 501 "../../src/cfront.h"
union _C5 _expr__O5 ;
};

#line 534 "../../src/cfront.h"
struct call {	/* sizeof call == 20 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 482 "../../src/cfront.h"
union _C2 _expr__O2 ;

#line 487 "../../src/cfront.h"
union _C3 _expr__O3 ;

#line 492 "../../src/cfront.h"
union _C4 _expr__O4 ;

#line 501 "../../src/cfront.h"
union _C5 _expr__O5 ;
};

#line 537 "../../src/cfront.h"
char _call_simpl ();
Pexpr _call_expand ();

#line 542 "../../src/cfront.h"
struct qexpr {	/* sizeof qexpr == 20 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 482 "../../src/cfront.h"
union _C2 _expr__O2 ;

#line 487 "../../src/cfront.h"
union _C3 _expr__O3 ;

#line 492 "../../src/cfront.h"
union _C4 _expr__O4 ;

#line 501 "../../src/cfront.h"
union _C5 _expr__O5 ;
};

#line 546 "../../src/cfront.h"
struct ref {	/* sizeof ref == 20 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 482 "../../src/cfront.h"
union _C2 _expr__O2 ;

#line 487 "../../src/cfront.h"
union _C3 _expr__O3 ;

#line 492 "../../src/cfront.h"
union _C4 _expr__O4 ;

#line 501 "../../src/cfront.h"
union _C5 _expr__O5 ;
};

#line 550 "../../src/cfront.h"
struct text_expr {	/* sizeof text_expr == 20 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 482 "../../src/cfront.h"
union _C2 _expr__O2 ;

#line 487 "../../src/cfront.h"
union _C3 _expr__O3 ;

#line 492 "../../src/cfront.h"
union _C4 _expr__O4 ;

#line 501 "../../src/cfront.h"
union _C5 _expr__O5 ;
};

#line 556 "../../src/cfront.h"
union _C6 {	/* sizeof _C6 == 4 */

#line 577 "../../src/cfront.h"
Pname __C6_n_qualifier ;
Ptable __C6_n_realscope ;
};
struct name {	/* sizeof name == 60 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 482 "../../src/cfront.h"
union _C2 _expr__O2 ;

#line 487 "../../src/cfront.h"
union _C3 _expr__O3 ;

#line 492 "../../src/cfront.h"
union _C4 _expr__O4 ;

#line 501 "../../src/cfront.h"
union _C5 _expr__O5 ;

#line 557 "../../src/cfront.h"
TOK _name_n_oper ;
TOK _name_n_sto ;
TOK _name_n_stclass ;
TOK _name_n_scope ;
unsigned char _name_n_union ;
bit _name_n_evaluated ;
bit _name_n_xref ;
unsigned char _name_lex_level ;
TOK _name_n_protect ;
short _name_n_addr_taken ;
short _name_n_used ;
short _name_n_assigned_to ;
Loc _name_where ;
int _name_n_val ;

#line 573 "../../src/cfront.h"
int _name_n_offset ;
Pname _name_n_list ;
Pname _name_n_tbl_list ;

#line 582 "../../src/cfront.h"
union _C6 _name__O6 ;
};

#line 584 "../../src/cfront.h"
struct name *_name__ctor ();
char _name__dtor ();

#line 587 "../../src/cfront.h"
Pname _name_normalize ();
Pname _name_tdef ();
Pname _name_tname ();
char _name_hide ();

#line 593 "../../src/cfront.h"
Pname _name_dcl ();
int _name_no_of_names ();

#line 596 "../../src/cfront.h"
char _name_assign ();

#line 598 "../../src/cfront.h"
char _name_check_oper ();
char _name_simpl ();
char _name_del ();
char _name_print ();
char _name_dcl_print ();
char _name_field_align ();
Pname _name_dofct ();

#line 609 "../../src/cfront.h"
extern int friend_in_class ;

#line 614 "../../src/cfront.h"
union _C7 {	/* sizeof _C7 == 4 */

#line 620 "../../src/cfront.h"
Pname __C7_d ;
Pexpr __C7_e2 ;
Pstmt __C7_has_default ;
int __C7_case_value ;
Ptype __C7_ret_tp ;
};
union _C8 {	/* sizeof _C8 == 4 */

#line 627 "../../src/cfront.h"
Pexpr __C8_e ;
bit __C8_own_tbl ;
Pstmt __C8_s2 ;
};
union _C9 {	/* sizeof _C9 == 4 */

#line 633 "../../src/cfront.h"
Pstmt __C9_for_init ;
Pstmt __C9_else_stmt ;
Pstmt __C9_case_list ;
bit __C9_empty ;
};
struct stmt {	/* sizeof stmt == 32 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 616 "../../src/cfront.h"
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

#line 625 "../../src/cfront.h"
union _C7 _stmt__O7 ;

#line 630 "../../src/cfront.h"
union _C8 _stmt__O8 ;
Ptable _stmt_memtbl ;

#line 637 "../../src/cfront.h"
union _C9 _stmt__O9 ;
};

#line 639 "../../src/cfront.h"
struct stmt *_stmt__ctor ();
char _stmt__dtor ();

#line 642 "../../src/cfront.h"
char _stmt_del ();
char _stmt_print ();
char _stmt_dcl ();
char _stmt_reached ();
Pstmt _stmt_simpl ();
Pstmt _stmt_expand ();
Pstmt _stmt_copy ();

#line 653 "../../src/cfront.h"
extern char *Neval ;
extern Pname dcl_temp ();
extern char *temp ();
extern Ptable scope ;
extern Ptable expand_tbl ;
extern Pname expand_fn ;

#line 667 "../../src/cfront.h"
struct estmt {	/* sizeof estmt == 32 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 616 "../../src/cfront.h"
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

#line 625 "../../src/cfront.h"
union _C7 _stmt__O7 ;

#line 630 "../../src/cfront.h"
union _C8 _stmt__O8 ;
Ptable _stmt_memtbl ;

#line 637 "../../src/cfront.h"
union _C9 _stmt__O9 ;
};

#line 674 "../../src/cfront.h"
struct ifstmt {	/* sizeof ifstmt == 32 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 616 "../../src/cfront.h"
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

#line 625 "../../src/cfront.h"
union _C7 _stmt__O7 ;

#line 630 "../../src/cfront.h"
union _C8 _stmt__O8 ;
Ptable _stmt_memtbl ;

#line 637 "../../src/cfront.h"
union _C9 _stmt__O9 ;
};

#line 684 "../../src/cfront.h"
struct lstmt {	/* sizeof lstmt == 32 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 616 "../../src/cfront.h"
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

#line 625 "../../src/cfront.h"
union _C7 _stmt__O7 ;

#line 630 "../../src/cfront.h"
union _C8 _stmt__O8 ;
Ptable _stmt_memtbl ;

#line 637 "../../src/cfront.h"
union _C9 _stmt__O9 ;
};

#line 688 "../../src/cfront.h"
struct forstmt {	/* sizeof forstmt == 32 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 616 "../../src/cfront.h"
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

#line 625 "../../src/cfront.h"
union _C7 _stmt__O7 ;

#line 630 "../../src/cfront.h"
union _C8 _stmt__O8 ;
Ptable _stmt_memtbl ;

#line 637 "../../src/cfront.h"
union _C9 _stmt__O9 ;
};

#line 693 "../../src/cfront.h"
struct block {	/* sizeof block == 32 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 616 "../../src/cfront.h"
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

#line 625 "../../src/cfront.h"
union _C7 _stmt__O7 ;

#line 630 "../../src/cfront.h"
union _C8 _stmt__O8 ;
Ptable _stmt_memtbl ;

#line 637 "../../src/cfront.h"
union _C9 _stmt__O9 ;
};

#line 696 "../../src/cfront.h"
char _block_dcl ();
Pstmt _block_simpl ();

#line 702 "../../src/cfront.h"
struct pair {	/* sizeof pair == 32 */

#line 165 "../../src/cfront.h"
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

#line 616 "../../src/cfront.h"
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

#line 625 "../../src/cfront.h"
union _C7 _stmt__O7 ;

#line 630 "../../src/cfront.h"
union _C8 _stmt__O8 ;
Ptable _stmt_memtbl ;

#line 637 "../../src/cfront.h"
union _C9 _stmt__O9 ;
};

#line 707 "../../src/cfront.h"
struct nlist {	/* sizeof nlist == 8 */

#line 708 "../../src/cfront.h"
Pname _nlist_head ;
Pname _nlist_tail ;
};
struct nlist *_nlist__ctor ();

#line 712 "../../src/cfront.h"
char _nlist_add_list ();

#line 715 "../../src/cfront.h"
extern Pname name_unlist ();

#line 717 "../../src/cfront.h"
struct slist {	/* sizeof slist == 8 */

#line 718 "../../src/cfront.h"
Pstmt _slist_head ;
Pstmt _slist_tail ;
};

#line 724 "../../src/cfront.h"
extern Pstmt stmt_unlist ();

#line 726 "../../src/cfront.h"
struct elist {	/* sizeof elist == 8 */

#line 727 "../../src/cfront.h"
Pexpr _elist_head ;
Pexpr _elist_tail ;
};

#line 733 "../../src/cfront.h"
extern Pexpr expr_unlist ();

#line 736 "../../src/cfront.h"
extern struct dcl_context *cc ;

#line 738 "../../src/cfront.h"
struct dcl_context {	/* sizeof dcl_context == 24 */

#line 739 "../../src/cfront.h"
Pname _dcl_context_c_this ;
Ptype _dcl_context_tot ;
Pname _dcl_context_not ;
Pclass _dcl_context_cot ;
Ptable _dcl_context_ftbl ;
Pname _dcl_context_nof ;
};

#line 751 "../../src/cfront.h"
extern struct dcl_context ccvec [20];

#line 754 "../../src/cfront.h"
extern char yyerror ();
extern TOK back ;

#line 759 "../../src/cfront.h"
extern char *line_format ;

#line 761 "../../src/cfront.h"
extern Plist isf_list ;
extern Pstmt st_ilist ;
extern Pstmt st_dlist ;
extern Ptable sti_tbl ;
extern Ptable std_tbl ;
Pexpr try_to_coerce ();
extern bit can_coerce ();
extern Ptype np_promote ();
extern char new_key ();

#line 771 "../../src/cfront.h"
extern Pname dcl_list ;
extern int over_call ();
extern Pname Nover ;
extern Pname Ntncheck ;
extern Pname Ncoerce ;
extern int Nover_coerce ;

#line 778 "../../src/cfront.h"

#line 779 "../../src/cfront.h"
struct iline {	/* sizeof iline == 108 */

#line 780 "../../src/cfront.h"
Pname _iline_fct_name ;
Pin _iline_i_next ;
Ptable _iline_i_table ;
Pname _iline_local [8];
Pexpr _iline_arg [8];
Ptype _iline_tp [8];
};

#line 788 "../../src/cfront.h"
extern Pexpr curr_expr ;
extern Pin curr_icall ;

#line 792 "../../src/cfront.h"
extern Pstmt curr_loop ;
extern Pblock curr_block ;
extern Pstmt curr_switch ;
extern bit arg_err_suppress ;
extern struct loc last_line ;

#line 798 "../../src/cfront.h"
extern int no_of_undcl ;
extern int no_of_badcall ;
extern Pname undcl ;

#line 800 "../../src/cfront.h"
extern Pname badcall ;

#line 802 "../../src/cfront.h"
extern int strlen ();
extern char *strcpy ();
extern int str_to_int ();
extern int c_strlen ();

#line 808 "../../src/cfront.h"
extern int strcmp ();

#line 811 "../../src/cfront.h"
extern Pname vec_new_fct ;
extern Pname vec_del_fct ;

#line 814 "../../src/cfront.h"
extern int Nstd ;

#line 816 "../../src/cfront.h"
extern int stcount ;

#line 818 "../../src/cfront.h"
extern Pname find_hidden ();
Pexpr replace_temp ();
char make_res ();
Pexpr ptr_init ();

#line 825 "../../src/cfront.h"
extern bit fake_sizeof ;

#line 827 "../../src/cfront.h"
extern TOK lalex ();

#line 19 "../../src/size.h"
extern int BI_IN_WORD ;
extern int BI_IN_BYTE ;

#line 22 "../../src/size.h"
extern int SZ_CHAR ;
extern int AL_CHAR ;

#line 25 "../../src/size.h"
extern int SZ_SHORT ;
extern int AL_SHORT ;

#line 28 "../../src/size.h"
extern int SZ_INT ;
extern int AL_INT ;

#line 31 "../../src/size.h"
extern int SZ_LONG ;
extern int AL_LONG ;

#line 34 "../../src/size.h"
extern int SZ_FLOAT ;
extern int AL_FLOAT ;

#line 37 "../../src/size.h"
extern int SZ_DOUBLE ;
extern int AL_DOUBLE ;

#line 40 "../../src/size.h"
extern int SZ_STRUCT ;
extern int AL_STRUCT ;

#line 46 "../../src/size.h"
extern int SZ_WORD ;

#line 48 "../../src/size.h"
extern int SZ_WPTR ;
extern int AL_WPTR ;

#line 51 "../../src/size.h"
extern int SZ_BPTR ;
extern int AL_BPTR ;

#line 57 "../../src/size.h"
extern char *LARGEST_INT ;
extern int F_SENSITIVE ;
extern int F_OPTIMIZED ;

#line 285 "../../src/size.h"

#line 286 "../../src/size.h"
char *chunk ();

#line 20 "../../src/print.c"
extern struct _iobuf *out_file ;
char emode = 0 ;
extern int ntok ;
int ntok = 0 ;
bit Cast ;
Pin curr_icall ;
static int last_ll = 1 ;

#line 28 "../../src/print.c"
int MAIN = 0 ;

#line 30 "../../src/print.c"
char puttok (_au0_t )TOK _au0_t ;

#line 34 "../../src/print.c"
{ 
#line 38 "../../src/print.c"
if (keys [_au0_t ])fputs ( (char *)(keys [_au0_t ]), out_file ) ;
if (12 < (ntok ++ )){ 
#line 40 "../../src/print.c"
ntok = 0 ;
_loc_putline ( & last_line ) ;
}
else if (_au0_t == 72 ){ 
#line 44 "../../src/print.c"
ntok = 0 ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'\n' ))))): _flsbuf ( ((unsigned int
#line 45 "../../src/print.c"
)'\n' ), out_file ) ;
if (last_ll )last_line . _loc_line ++ ;
}
else 
#line 49 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )' ' ))))): _flsbuf ( ((unsigned
#line 49 "../../src/print.c"
int )' ' ), out_file ) ;
}
;

#line 54 "../../src/print.c"
struct dcl_buf {	/* sizeof dcl_buf == 216 */

#line 67 "../../src/print.c"
Pbase _dcl_buf_b ;
Pname _dcl_buf_n ;
TOK _dcl_buf_left [20];

#line 69 "../../src/print.c"
TOK _dcl_buf_right [20];
Pnode _dcl_buf_rnode [20];
Pclass _dcl_buf_lnode [20];
int _dcl_buf_li ;

#line 72 "../../src/print.c"
int _dcl_buf_ri ;
};

#line 76 "../../src/print.c"
	/* overload front: */

#line 77 "../../src/print.c"

#line 80 "../../src/print.c"
char _dcl_buf_put ();
struct dcl_buf *tbufvec [10]= { 0 } ;

#line 81 "../../src/print.c"
struct dcl_buf *tbuf = 0 ;

#line 83 "../../src/print.c"
int freetbuf = 0 ;

#line 85 "../../src/print.c"
char _dcl_buf_put (_au0_this )
#line 81 "../../src/print.c"
struct dcl_buf *_au0_this ;

#line 86 "../../src/print.c"
{ 
#line 87 "../../src/print.c"
int _au1_i ;

#line 89 "../../src/print.c"
if ((20 <= _au0_this -> _dcl_buf_li )|| (20 <= _au0_this -> _dcl_buf_ri ))errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"T buffer overflow", (struct ea *)ea0 , (struct
#line 89 "../../src/print.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
if (_au0_this -> _dcl_buf_b == 0 ){ 
#line 157 "../../src/print.c"
struct ea _au0__V10 ;

#line 90 "../../src/print.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"noBT%s", (struct ea *)( ( ((& _au0__V10 )-> _ea__O1.__C1_p = ((char *)(Cast ? " in cast":
#line 90 "../../src/print.c"
""))), (((& _au0__V10 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} 
#line 92 "../../src/print.c"
if ((_au0_this -> _dcl_buf_n && _au0_this -> _dcl_buf_n -> _name_n_sto )&& (_au0_this -> _dcl_buf_n -> _name_n_sto != 27 ))puttok ( _au0_this -> _dcl_buf_n -> _name_n_sto )
#line 92 "../../src/print.c"
;

#line 94 "../../src/print.c"
_basetype_dcl_print ( _au0_this -> _dcl_buf_b ) ;

#line 96 "../../src/print.c"
for(;_au0_this -> _dcl_buf_li ;_au0_this -> _dcl_buf_li -- ) { 
#line 97 "../../src/print.c"
switch (_au0_this -> _dcl_buf_left [_au0_this -> _dcl_buf_li ]){ 
#line 98 "../../src/print.c"
case 40 : 
#line 99 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>=
#line 99 "../../src/print.c"
0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int )'(' ), out_file ) ;
#line 99 "../../src/print.c"

#line 100 "../../src/print.c"
break ;
case 125 : 
#line 102 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'*' ))))): _flsbuf (
#line 102 "../../src/print.c"
((unsigned int )'*' ), out_file ) ;
break ;
case 158 : 
#line 105 "../../src/print.c"
if (emode )
#line 106 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'&' ))))):
#line 106 "../../src/print.c"
_flsbuf ( ((unsigned int )'&' ), out_file ) ;
else 
#line 108 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'*' ))))): _flsbuf ( ((unsigned
#line 108 "../../src/print.c"
int )'*' ), out_file ) ;
break ;
case 163 : 
#line 111 "../../src/print.c"
if (emode )
#line 112 "../../src/print.c"
fputs ( (char *)"*const ", out_file ) ;
else 
#line 114 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'*' ))))): _flsbuf ( ((unsigned
#line 114 "../../src/print.c"
int )'*' ), out_file ) ;
break ;
case 164 : 
#line 117 "../../src/print.c"
if (emode )
#line 118 "../../src/print.c"
fputs ( (char *)"&const ", out_file ) ;
else 
#line 120 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'*' ))))): _flsbuf ( ((unsigned
#line 120 "../../src/print.c"
int )'*' ), out_file ) ;
break ;
case 173 : 
#line 123 "../../src/print.c"
if (_au0_this -> _dcl_buf_lnode [_au0_this -> _dcl_buf_li ])fprintf ( out_file , (char *)"%s::", (_au0_this -> _dcl_buf_lnode [_au0_this -> _dcl_buf_li ])-> _classdef_string ) ;
#line 123 "../../src/print.c"
}
}

#line 127 "../../src/print.c"
if (_au0_this -> _dcl_buf_n )_name_print ( _au0_this -> _dcl_buf_n ) ;

#line 129 "../../src/print.c"
for(_au1_i = 1 ;_au1_i <= _au0_this -> _dcl_buf_ri ;_au1_i ++ ) 
#line 130 "../../src/print.c"
switch (_au0_this -> _dcl_buf_right [_au1_i ]){ 
#line 131 "../../src/print.c"
case 41 : 
#line 132 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )?
#line 132 "../../src/print.c"
(((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int )')' ), out_file ) ;
break ;
case 110 : 
#line 135 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'[' ))))): _flsbuf (
#line 135 "../../src/print.c"
((unsigned int )'[' ), out_file ) ;
{ Pvec _au3_v ;
Pexpr _au3_d ;
int _au3_s ;

#line 136 "../../src/print.c"
_au3_v = (((struct vec *)(_au0_this -> _dcl_buf_rnode [_au1_i ])));
_au3_d = _au3_v -> _vec_dim ;
_au3_s = _au3_v -> _vec_size ;
if (_au3_d )_expr_print ( _au3_d ) ;
if (_au3_s )fprintf ( out_file , (char *)"%d", _au3_s ) ;
}
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )']' ))))): _flsbuf ( ((unsigned int
#line 142 "../../src/print.c"
)']' ), out_file ) ;
break ;
case 108 : 
#line 145 "../../src/print.c"
_fct_dcl_print ( ((struct fct *)(_au0_this -> _dcl_buf_rnode [_au1_i ]))) ;
break ;
case 114 : 
#line 148 "../../src/print.c"
{ Pbase _au3_f ;
Pexpr _au3_d ;
int _au3_s ;

#line 148 "../../src/print.c"
_au3_f = (((struct basetype *)(_au0_this -> _dcl_buf_rnode [_au1_i ])));
_au3_d = (((struct expr *)_au3_f -> _basetype_b_name ));
_au3_s = _au3_f -> _basetype_b_bits ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )':' ))))): _flsbuf ( ((unsigned int
#line 151 "../../src/print.c"
)':' ), out_file ) ;
if (_au3_d )_expr_print ( _au3_d ) ;
if (_au3_s )fprintf ( out_file , (char *)"%d", _au3_s ) ;
}
break ;
}
}
;

#line 161 "../../src/print.c"
char Eprint (_au0_e )Pexpr _au0_e ;
{ 
#line 163 "../../src/print.c"
switch (_au0_e -> _node_base ){ 
#line 164 "../../src/print.c"
case 44 : 
#line 165 "../../src/print.c"
if ((((struct ref *)_au0_e ))-> _expr__O5.__C5_mem -> _expr__O2.__C2_tp -> _node_base == 108 ){ 
#line 168 "../../src/print.c"
_name_print (
#line 168 "../../src/print.c"
(((struct ref *)_au0_e ))-> _expr__O5.__C5_mem ) ;
break ;
}
case 85 : 
#line 172 "../../src/print.c"
case 80 : 
#line 173 "../../src/print.c"
case 86 : 
#line 174 "../../src/print.c"
case 82 : 
#line 175 "../../src/print.c"
case 84 : 
#line 176 "../../src/print.c"
case 83 : 
#line 177 "../../src/print.c"
case 81 :
#line 177 "../../src/print.c"

#line 178 "../../src/print.c"
case 150 : 
#line 179 "../../src/print.c"
case 165 : 
#line 180 "../../src/print.c"
case 71 : 
#line 181 "../../src/print.c"
case 147 : 
#line 182 "../../src/print.c"
case 140 : 
#line 183 "../../src/print.c"
case 69 : 
#line 184 "../../src/print.c"
case 124 :
#line 184 "../../src/print.c"

#line 185 "../../src/print.c"
case 45 : 
#line 186 "../../src/print.c"
case 34 : 
#line 187 "../../src/print.c"
case 109 : 
#line 188 "../../src/print.c"
case 146 : 
#line 189 "../../src/print.c"
case 168 : 
#line 190 "../../src/print.c"
case 169 : 
#line 191 "../../src/print.c"
_expr_print ( _au0_e )
#line 191 "../../src/print.c"
;
case 144 : 
#line 193 "../../src/print.c"
break ;
default : 
#line 195 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf (
#line 195 "../../src/print.c"
((unsigned int )'(' ), out_file ) ;
_expr_print ( _au0_e ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
#line 197 "../../src/print.c"
)')' ), out_file ) ;
}
}
;
char _name_dcl_print (_au0_this , _au0_list )
#line 606 "../../src/cfront.h"
struct name *_au0_this ;

#line 201 "../../src/print.c"
TOK _au0_list ;

#line 214 "../../src/print.c"
{ 
#line 215 "../../src/print.c"
Pname _au1_n ;

#line 217 "../../src/print.c"
if (_au0_this == 0 )error ( (char *)"0->N::dcl_print()", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 217 "../../src/print.c"

#line 219 "../../src/print.c"
for(_au1_n = _au0_this ;_au1_n ;_au1_n = _au1_n -> _name_n_list ) { 
#line 220 "../../src/print.c"
Ptype _au2_t ;
int _au2_sm ;

#line 232 "../../src/print.c"
int _au2_tc ;
Ptype _au2_tt ;

#line 220 "../../src/print.c"
_au2_t = _au1_n -> _expr__O2.__C2_tp ;
_au2_sm = 0 ;

#line 223 "../../src/print.c"
if (_au2_t == 0 ){ 
#line 458 "../../src/print.c"
struct ea _au0__V11 ;

#line 223 "../../src/print.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"N::dcl_print(%n)T missing", (struct ea *)( ( ((& _au0__V11 )-> _ea__O1.__C1_p = ((char *)_au1_n )), (((&
#line 223 "../../src/print.c"
_au0__V11 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au1_n -> _name_n_stclass == 13 )continue ;

#line 226 "../../src/print.c"
if (_au1_n -> _name_where . _loc_line != last_line . _loc_line )
#line 227 "../../src/print.c"
if (last_ll = _au1_n -> _name_where . _loc_line )
#line 228 "../../src/print.c"
_loc_putline ( & _au1_n -> _name_where ) ;
#line 228 "../../src/print.c"
else 
#line 230 "../../src/print.c"
_loc_putline ( & last_line ) ;

#line 232 "../../src/print.c"
_au2_tc = (((struct basetype *)_au2_t ))-> _basetype_b_const ;
for(_au2_tt = _au2_t ;_au2_tt -> _node_base == 97 ;_au2_tt = (((struct basetype *)_au2_tt ))-> _basetype_b_name -> _expr__O2.__C2_tp ) 
#line 234 "../../src/print.c"
_au2_tc |= (((struct basetype *)_au2_tt ))-> _basetype_b_const ;

#line 236 "../../src/print.c"
switch (_au2_t -> _node_base ){ 
#line 237 "../../src/print.c"
case 6 : 
#line 238 "../../src/print.c"
if (_au1_n -> _node_base != 123 ){ 
#line 239 "../../src/print.c"
_classdef_dcl_print ( ((struct classdef *)_au2_t ), _au1_n ) ;
#line 239 "../../src/print.c"

#line 240 "../../src/print.c"
_au2_sm = 1 ;
}
break ;

#line 244 "../../src/print.c"
case 13 : 
#line 245 "../../src/print.c"
_enumdef_dcl_print ( ((struct enumdef *)_au2_t ), _au1_n ) ;
_au2_sm = 1 ;
break ;

#line 249 "../../src/print.c"
case 108 : 
#line 250 "../../src/print.c"
{ Pfct _au4_f ;

#line 251 "../../src/print.c"
struct name *_au0__Xthis_use_name ;

#line 250 "../../src/print.c"
_au4_f = (((struct fct *)_au2_t ));
if (_au1_n -> _node_base == 123 )puttok ( (unsigned char )35 ) ;

#line 253 "../../src/print.c"
if (_au4_f -> _fct_f_inline ){ 
#line 254 "../../src/print.c"
if (_au4_f -> _fct_f_virtual || _au1_n -> _name_n_addr_taken ){ 
#line 255 "../../src/print.c"
TOK _au6_st ;
Pblock _au6_b ;

#line 255 "../../src/print.c"
_au6_st = _au1_n -> _name_n_sto ;
_au6_b = _au4_f -> _fct_body ;
_au4_f -> _fct_body = 0 ;

#line 259 "../../src/print.c"
_type_dcl_print ( _au2_t , _au1_n ) ;
_au1_n -> _name_n_sto = _au6_st ;
_au4_f -> _fct_body = _au6_b ;
}
else 
#line 264 "../../src/print.c"
_au2_sm = 1 ;
}
else if ((_au1_n -> _expr__O5.__C5_n_table == gtbl )&& (strcmp ( (char *)_au1_n -> _expr__O3.__C3_string , (char *)"main") == 0 )){ 
#line 267 "../../src/print.c"
MAIN =
#line 267 "../../src/print.c"
1 ;
( (_au0__Xthis_use_name = _table_look ( gtbl , "main", (unsigned char )0 ) ), ( (_au0__Xthis_use_name -> _name_n_used ++ )) )
#line 268 "../../src/print.c"
;
_type_dcl_print ( _au2_t , _au1_n ) ;
MAIN = 0 ;
}
else 
#line 273 "../../src/print.c"
_type_dcl_print ( _au2_t , _au1_n ) ;
break ;
}

#line 277 "../../src/print.c"
case 76 : 
#line 278 "../../src/print.c"
{ Pgen _au4_g ;
Plist _au4_gl ;

#line 278 "../../src/print.c"
_au4_g = (((struct gen *)_au2_t ));

#line 280 "../../src/print.c"
fprintf ( out_file , (char *)"\t/* overload %s: */\n", _au4_g -> _gen_string ) ;
for(_au4_gl = _au4_g -> _gen_fct_list ;_au4_gl ;_au4_gl = _au4_gl -> _name_list_l ) { 
#line 282 "../../src/print.c"
Pname _au5_nn ;

#line 282 "../../src/print.c"
_au5_nn = _au4_gl -> _name_list_f ;
_name_dcl_print ( _au5_nn , (unsigned char )0 ) ;
_au2_sm = 1 ;
}
break ;
}

#line 289 "../../src/print.c"
case 1 : 
#line 290 "../../src/print.c"
fprintf ( out_file , (char *)"asm(\"%s\")\n", ((char *)(((struct basetype *)_au2_t ))-> _basetype_b_name )) ;
break ;

#line 293 "../../src/print.c"
case 21 : 
#line 294 "../../src/print.c"
case 5 : 
#line 295 "../../src/print.c"
case 22 : 
#line 296 "../../src/print.c"
case 29 : 
#line 297 "../../src/print.c"
tcx :
#line 299 "../../src/print.c"
if ((_au2_tc && (_au1_n -> _name_n_sto != 14 ))&& (((_au1_n ->
#line 299 "../../src/print.c"
_name_n_scope == 14 )|| (_au1_n -> _name_n_scope == 31 ))|| (_au1_n -> _name_n_scope == 108 )))
#line 308 "../../src/print.c"
{ 
#line 309 "../../src/print.c"
if (_au1_n -> _name_n_evaluated ){ 
#line 310 "../../src/print.c"
_au2_sm = 1 ;
break ;
}
}
_au2_tc = 0 ;

#line 317 "../../src/print.c"
default : 
#line 318 "../../src/print.c"
{ Pexpr _au4_i ;

#line 318 "../../src/print.c"
_au4_i = _au1_n -> _expr__O4.__C4_n_initializer ;

#line 320 "../../src/print.c"
if (_au2_tc ){ 
#line 321 "../../src/print.c"
switch (_au2_tt -> _node_base ){ 
#line 322 "../../src/print.c"
case 5 : 
#line 323 "../../src/print.c"
case 29 : 
#line 324 "../../src/print.c"
case 21 : 
#line 325 "../../src/print.c"
case 22 : 
#line 326 "../../src/print.c"
goto
#line 326 "../../src/print.c"
tcx ;
}
}
if (_au1_n -> _node_base == 123 )puttok ( (unsigned char )35 ) ;
if (_au1_n -> _name_n_stclass == 27 ){ 
#line 333 "../../src/print.c"
Pname _au5_cln ;

#line 333 "../../src/print.c"
_au5_cln = _type_is_cl_obj ( _au1_n -> _expr__O2.__C2_tp ) ;
if (_au5_cln ){ 
#line 335 "../../src/print.c"
Pclass _au6_cl ;

#line 335 "../../src/print.c"
_au6_cl = (((struct classdef *)_au5_cln -> _expr__O2.__C2_tp ));
if ((((_au6_cl -> _classdef_csu != 6 )&& (_au6_cl -> _classdef_clbase == 0 ))&& (_au6_cl -> _classdef_itor == 0 ))&& (_au6_cl -> _classdef_virt_count == 0 ))
#line 339 "../../src/print.c"
puttok ( (unsigned
#line 339 "../../src/print.c"
char )27 ) ;
}
else 
#line 342 "../../src/print.c"
puttok ( (unsigned char )27 ) ;
}

#line 345 "../../src/print.c"
if (_au4_i ){ 
#line 346 "../../src/print.c"
if ((_au1_n -> _name_n_sto == 14 )&& (_au1_n -> _name_n_stclass == 31 )){ 
#line 347 "../../src/print.c"
_au1_n -> _expr__O4.__C4_n_initializer = 0 ;
_type_dcl_print ( _au2_t , _au1_n ) ;
puttok ( (unsigned char )72 ) ;
_au1_n -> _expr__O4.__C4_n_initializer = _au4_i ;
_au1_n -> _name_n_sto = 0 ;
_type_dcl_print ( _au2_t , _au1_n ) ;
_au1_n -> _name_n_sto = 14 ;
}
else 
#line 356 "../../src/print.c"
_type_dcl_print ( _au2_t , _au1_n ) ;
}
else if (_au1_n -> _name_n_evaluated && (((struct basetype *)_au2_t ))-> _basetype_b_const ){ 
#line 359 "../../src/print.c"
if ((_au1_n -> _name_n_sto == 14 )&& (_au1_n -> _name_n_stclass == 31 )){
#line 359 "../../src/print.c"

#line 360 "../../src/print.c"
int _au6_v ;

#line 360 "../../src/print.c"
_au6_v = _au1_n -> _name_n_evaluated ;
_au1_n -> _name_n_evaluated = 0 ;
_type_dcl_print ( _au2_t , _au1_n ) ;
puttok ( (unsigned char )72 ) ;
_au1_n -> _name_n_evaluated = _au6_v ;
_au1_n -> _name_n_sto = 0 ;
_type_dcl_print ( _au2_t , _au1_n ) ;
_au1_n -> _name_n_sto = 14 ;
}
else 
#line 370 "../../src/print.c"
_type_dcl_print ( _au2_t , _au1_n ) ;
}
else { 
#line 373 "../../src/print.c"
if ((((fct_void == 0 )&& (_au1_n -> _name_n_sto == 0 ))&& (_au0_this -> _name_n_stclass == 31 ))&& (_au1_n -> _expr__O5.__C5_n_table == gtbl ))
#line 376 "../../src/print.c"
{
#line 376 "../../src/print.c"

#line 377 "../../src/print.c"
switch (_au2_t -> _node_base ){ 
#line 378 "../../src/print.c"
case 5 : 
#line 379 "../../src/print.c"
case 29 : 
#line 380 "../../src/print.c"
case 21 : 
#line 381 "../../src/print.c"
case 22 : 
#line 382 "../../src/print.c"
case 15 : 
#line 383 "../../src/print.c"
case
#line 383 "../../src/print.c"
11 : 
#line 384 "../../src/print.c"
case 121 : 
#line 385 "../../src/print.c"
case 125 : 
#line 387 "../../src/print.c"
_au1_n -> _expr__O4.__C4_n_initializer = (_au4_i = zero );
}
}
_type_dcl_print ( _au2_t , _au1_n ) ;
}

#line 393 "../../src/print.c"
if (_au1_n -> _name_n_scope != 136 ){ 
#line 394 "../../src/print.c"
if (_au4_i ){ 
#line 395 "../../src/print.c"
puttok ( (unsigned char )70 ) ;
if (((_au2_t != _au4_i -> _expr__O2.__C2_tp )&& (_au4_i -> _node_base != 86 ))&& (_au4_i -> _node_base != 124 ))
#line 398 "../../src/print.c"
{ 
#line 399 "../../src/print.c"
Ptype _au7_t1 ;

#line 399 "../../src/print.c"
_au7_t1 = _au1_n -> _expr__O2.__C2_tp ;
cmp :
#line 401 "../../src/print.c"
switch (_au7_t1 -> _node_base ){ 
#line 402 "../../src/print.c"
default : 
#line 403 "../../src/print.c"
_expr_print ( _au4_i ) ;
break ;
case 97 : 
#line 406 "../../src/print.c"
_au7_t1 = (((struct basetype *)_au7_t1 ))-> _basetype_b_name -> _expr__O2.__C2_tp ;
goto cmp ;
case 110 : 
#line 409 "../../src/print.c"
if ((((struct vec *)_au7_t1 ))-> _pvtyp_typ -> _node_base == 5 ){ 
#line 410 "../../src/print.c"
_expr_print ( _au4_i ) ;
break ;
}
case 125 : 
#line 414 "../../src/print.c"
case 158 : 
#line 415 "../../src/print.c"
if ((_au4_i -> _expr__O2.__C2_tp == 0 )|| _type_check ( _au1_n -> _expr__O2.__C2_tp , _au4_i -> _expr__O2.__C2_tp , (unsigned
#line 415 "../../src/print.c"
char )0 ) ){ 
#line 416 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))):
#line 416 "../../src/print.c"
_flsbuf ( ((unsigned int )'(' ), out_file ) ;
{ bit _au9_oc ;

#line 417 "../../src/print.c"
_au9_oc = Cast ;
Cast = 1 ;
_type_print ( _au2_t ) ;
Cast = _au9_oc ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
#line 421 "../../src/print.c"
)')' ), out_file ) ;
}
}

#line 423 "../../src/print.c"
if (_au4_i )Eprint ( _au4_i ) ;
}
}
else 
#line 427 "../../src/print.c"
_expr_print ( _au4_i ) ;
}
else if (_au1_n -> _name_n_evaluated ){ 
#line 430 "../../src/print.c"
puttok ( (unsigned char )70 ) ;
if (_au1_n -> _expr__O2.__C2_tp -> _node_base != 21 ){ 
#line 432 "../../src/print.c"
fputs ( (char *)"((", out_file ) ;
{ bit _au7_oc ;

#line 433 "../../src/print.c"
_au7_oc = Cast ;
Cast = 1 ;
_type_print ( _au1_n -> _expr__O2.__C2_tp ) ;
Cast = _au7_oc ;
fprintf ( out_file , (char *)")%d)", _au1_n -> _name_n_val ) ;
}
}
else fprintf ( out_file , (char *)"%d", _au1_n -> _name_n_val ) ;
}
}
}
}

#line 446 "../../src/print.c"
switch (_au0_list ){ 
#line 447 "../../src/print.c"
case 72 : 
#line 448 "../../src/print.c"
if (_au2_sm == 0 )puttok ( (unsigned char )72 ) ;
break ;
case 0 : 
#line 451 "../../src/print.c"
if (_au2_sm == 0 )puttok ( (unsigned char )72 ) ;
return ;
case 71 : 
#line 454 "../../src/print.c"
if (_au1_n -> _name_n_list )puttok ( (unsigned char )71 ) ;
break ;
}
}
}
;
char _name_print (_au0_this )
#line 606 "../../src/cfront.h"
struct name *_au0_this ;

#line 464 "../../src/print.c"
{ 
#line 465 "../../src/print.c"
if (_au0_this == 0 )errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"0->N::print()", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ,
#line 465 "../../src/print.c"
(struct ea *)ea0 ) ;

#line 467 "../../src/print.c"
if (_au0_this -> _expr__O3.__C3_string == 0 ){ 
#line 468 "../../src/print.c"
if (emode )((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned
#line 468 "../../src/print.c"
int )'?' ))))): _flsbuf ( ((unsigned int )'?' ), out_file ) ;
return ;
}

#line 472 "../../src/print.c"
switch (_au0_this -> _node_base ){ 
#line 473 "../../src/print.c"
default : 
#line 474 "../../src/print.c"
{ 
#line 594 "../../src/print.c"
struct ea _au0__V12 ;

#line 594 "../../src/print.c"
struct ea _au0__V13 ;

#line 474 "../../src/print.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"%p->N::print() base=%d", (struct ea *)( ( ((& _au0__V12 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((&
#line 474 "../../src/print.c"
_au0__V12 )))) ) , (struct ea *)( ( ((& _au0__V13 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )), (((& _au0__V13 ))))
#line 474 "../../src/print.c"
) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 123 : 
#line 476 "../../src/print.c"
( fputs ( (char *)_au0_this -> _expr__O3.__C3_string , out_file ) , (((-- out_file -> __iobuf__cnt )>= 0 )? (((int
#line 476 "../../src/print.c"
)((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )' ' ))))): _flsbuf ( ((unsigned int )' ' ), out_file ) )) ;
return ;
case 85 : 
#line 479 "../../src/print.c"
case 169 : 
#line 480 "../../src/print.c"
break ;
} }

#line 483 "../../src/print.c"
if (emode ){ 
#line 484 "../../src/print.c"
Ptable _au2_tbl ;
char *_au2_cs ;
bit _au2_f ;

#line 485 "../../src/print.c"
_au2_cs = 0 ;
_au2_f = 0 ;
if (_au0_this -> _expr__O2.__C2_tp ){ 
#line 488 "../../src/print.c"
switch (_au0_this -> _expr__O2.__C2_tp -> _node_base ){ 
#line 489 "../../src/print.c"
case 76 : 
#line 490 "../../src/print.c"
case 108 : 
#line 491 "../../src/print.c"
_au2_f = 1 ;
default : 
#line 493 "../../src/print.c"
if (_au2_tbl = _au0_this -> _expr__O5.__C5_n_table ){ 
#line 494 "../../src/print.c"
if (_au2_tbl == gtbl ){ 
#line 495 "../../src/print.c"
if (_au2_f == 0 )fputs ( (char *)"::",
#line 495 "../../src/print.c"
out_file ) ;
}
else { 
#line 498 "../../src/print.c"
if (_au2_tbl -> _table_t_name ){ 
#line 499 "../../src/print.c"
_au2_cs = _au2_tbl -> _table_t_name -> _expr__O3.__C3_string ;
fprintf ( out_file , (char *)"%s::", _au2_cs ) ;
}
}
}

#line 505 "../../src/print.c"
if ((_au0_this -> _name_n_scope == 136 )&& (strcmp ( (char *)_au0_this -> _expr__O3.__C3_string , (char *)"this") == 0 )){ 
#line 507 "../../src/print.c"
Ptype _au5_tt ;
Pname _au5_cn ;

#line 507 "../../src/print.c"
_au5_tt = (((struct ptr *)_au0_this -> _expr__O2.__C2_tp ))-> _pvtyp_typ ;
_au5_cn = (((struct basetype *)_au5_tt ))-> _basetype_b_name ;
fprintf ( out_file , (char *)"%s::", _au5_cn -> _expr__O3.__C3_string ) ;
}

#line 512 "../../src/print.c"
case 6 : 
#line 513 "../../src/print.c"
case 13 : 
#line 515 "../../src/print.c"
break ;
}
switch (_au0_this -> _name_n_oper ){ 
#line 518 "../../src/print.c"
case 97 : 
#line 519 "../../src/print.c"
fputs ( (char *)"operator ", out_file ) ;
_type_dcl_print ( (((struct fct *)_au0_this -> _expr__O2.__C2_tp ))-> _fct_returns , (struct name *)0 ) ;
break ;
case 0 : 
#line 523 "../../src/print.c"
fputs ( (char *)_au0_this -> _expr__O3.__C3_string , out_file ) ;
break ;
case 162 : 
#line 526 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'~' ))))): _flsbuf (
#line 526 "../../src/print.c"
((unsigned int )'~' ), out_file ) ;
case 161 : 
#line 528 "../../src/print.c"
if (_au2_cs )
#line 529 "../../src/print.c"
fputs ( (char *)_au2_cs , out_file ) ;
else { 
#line 531 "../../src/print.c"
fputs ( (char *)"constructor", out_file ) ;
_au2_f = 0 ;
}
break ;
case 123 : 
#line 536 "../../src/print.c"
fputs ( (char *)_au0_this -> _expr__O3.__C3_string , out_file ) ;
break ;
default : 
#line 539 "../../src/print.c"
fputs ( (char *)"operator ", out_file ) ;
fputs ( (char *)(keys [_au0_this -> _name_n_oper ]), out_file ) ;
break ;
}
if (_au2_f )fputs ( (char *)"()", out_file ) ;
}
else 
#line 546 "../../src/print.c"
if (_au0_this -> _expr__O3.__C3_string )fputs ( (char *)_au0_this -> _expr__O3.__C3_string , out_file ) ;
return ;
}

#line 550 "../../src/print.c"
if (_au0_this -> _expr__O2.__C2_tp ){ 
#line 551 "../../src/print.c"
Ptable _au2_tbl ;
int _au2_i ;

#line 552 "../../src/print.c"
_au2_i = _au0_this -> _name_n_union ;

#line 554 "../../src/print.c"
switch (_au0_this -> _expr__O2.__C2_tp -> _node_base ){ 
#line 555 "../../src/print.c"
default : 
#line 556 "../../src/print.c"
if (_au2_tbl = _au0_this -> _expr__O5.__C5_n_table ){ 
#line 557 "../../src/print.c"
Pname _au4_tn ;
if (_au2_tbl == gtbl ){ 
#line 559 "../../src/print.c"
if (_au2_i )fprintf ( out_file , (char *)"_O%d.__C%d_", _au2_i , _au2_i ) ;
break ;
}
if (_au4_tn = _au2_tbl -> _table_t_name ){ 
#line 563 "../../src/print.c"
if (_au2_i )
#line 564 "../../src/print.c"
fprintf ( out_file , (char *)"_%s__O%d.__C%d_", _au4_tn -> _expr__O3.__C3_string , _au2_i , _au2_i ) ;
#line 564 "../../src/print.c"
else 
#line 566 "../../src/print.c"
fprintf ( out_file , (char *)"_%s_", _au4_tn -> _expr__O3.__C3_string ) ;
break ;
}
}

#line 571 "../../src/print.c"
switch (_au0_this -> _name_n_stclass ){ 
#line 572 "../../src/print.c"
case 31 : 
#line 573 "../../src/print.c"
case 14 : 
#line 574 "../../src/print.c"
if (_au2_i )
#line 575 "../../src/print.c"
fprintf ( out_file , (char *)"_O%d.__C%d_", _au2_i , _au2_i )
#line 575 "../../src/print.c"
;
else if ((_au0_this -> _name_n_sto == 31 )&& (_au0_this -> _expr__O2.__C2_tp -> _node_base != 108 ))
#line 577 "../../src/print.c"
fputs ( (char *)"_static_", out_file ) ;
break ;
default : 
#line 580 "../../src/print.c"
if (_au2_i )
#line 581 "../../src/print.c"
fprintf ( out_file , (char *)"_auto__O%d.__C%d_", _au2_i , _au2_i ) ;
else 
#line 584 "../../src/print.c"
fprintf ( out_file , (char *)"_au%d_", _au0_this -> _name_lex_level ) ;
}
break ;
case 6 : 
#line 588 "../../src/print.c"
case 13 : 
#line 589 "../../src/print.c"
break ;
}
}

#line 593 "../../src/print.c"
if (_au0_this -> _expr__O3.__C3_string )( fputs ( (char *)_au0_this -> _expr__O3.__C3_string , out_file ) , (((-- out_file -> __iobuf__cnt )>= 0 )? (((int
#line 593 "../../src/print.c"
)((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )' ' ))))): _flsbuf ( ((unsigned int )' ' ), out_file ) )) ;
}
;

#line 597 "../../src/print.c"
char _type_print (_au0_this )
#line 262 "../../src/cfront.h"
struct type *_au0_this ;

#line 598 "../../src/print.c"
{ 
#line 599 "../../src/print.c"
switch (_au0_this -> _node_base ){ 
#line 600 "../../src/print.c"
case 125 : 
#line 601 "../../src/print.c"
case 158 : 
#line 602 "../../src/print.c"
_type_dcl_print ( (struct type *)(((struct ptr *)_au0_this )), (struct name *)0 )
#line 602 "../../src/print.c"
;
break ;
case 108 : 
#line 605 "../../src/print.c"
_fct_dcl_print ( ((struct fct *)_au0_this )) ;
break ;
case 110 : 
#line 608 "../../src/print.c"
_type_dcl_print ( (struct type *)(((struct vec *)_au0_this )), (struct name *)0 ) ;
break ;
case 6 : 
#line 611 "../../src/print.c"
case 13 : 
#line 612 "../../src/print.c"
if (emode )
#line 613 "../../src/print.c"
fprintf ( out_file , (char *)"%s", (_au0_this -> _node_base == 6 )? "class": "enum")
#line 613 "../../src/print.c"
;
else 
#line 615 "../../src/print.c"
{ 
#line 625 "../../src/print.c"
struct ea _au0__V14 ;

#line 625 "../../src/print.c"
struct ea _au0__V15 ;

#line 615 "../../src/print.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"%p->T::print(%k)", (struct ea *)( ( ((& _au0__V14 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((&
#line 615 "../../src/print.c"
_au0__V14 )))) ) , (struct ea *)( ( ((& _au0__V15 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )), (((& _au0__V15 ))))
#line 615 "../../src/print.c"
) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} break ;
case 97 : 
#line 618 "../../src/print.c"
if (Cast ){ 
#line 619 "../../src/print.c"
_type_print ( (((struct basetype *)_au0_this ))-> _basetype_b_name -> _expr__O2.__C2_tp ) ;
break ;
}
default : 
#line 623 "../../src/print.c"
_basetype_dcl_print ( ((struct basetype *)_au0_this )) ;
}
}
;
char *_type_signature (_au0_this , _au0_p )
#line 262 "../../src/cfront.h"
struct type *_au0_this ;

#line 627 "../../src/print.c"
register char *_au0_p ;

#line 632 "../../src/print.c"
{ 
#line 635 "../../src/print.c"
Ptype _au1_t ;
int _au1_pp ;

#line 635 "../../src/print.c"
_au1_t = _au0_this ;
_au1_pp = 0 ;

#line 638 "../../src/print.c"
xx :
#line 640 "../../src/print.c"
switch (_au1_t -> _node_base ){ 
#line 641 "../../src/print.c"
case 97 : _au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O2.__C2_tp ;

#line 641 "../../src/print.c"
goto xx ;
case 125 : (*(_au0_p ++ ))= 'P' ;

#line 642 "../../src/print.c"
_au1_t = (((struct ptr *)_au1_t ))-> _pvtyp_typ ;

#line 642 "../../src/print.c"
_au1_pp = 1 ;

#line 642 "../../src/print.c"
goto xx ;
case 158 : (*(_au0_p ++ ))= 'R' ;

#line 643 "../../src/print.c"
_au1_t = (((struct ptr *)_au1_t ))-> _pvtyp_typ ;

#line 643 "../../src/print.c"
_au1_pp = 1 ;

#line 643 "../../src/print.c"
goto xx ;
case 110 : (*(_au0_p ++ ))= 'V' ;

#line 644 "../../src/print.c"
_au1_t = (((struct vec *)_au1_t ))-> _pvtyp_typ ;

#line 644 "../../src/print.c"
_au1_pp = 1 ;

#line 644 "../../src/print.c"
goto xx ;
case 108 : 
#line 646 "../../src/print.c"
{ Pfct _au3_f ;

#line 646 "../../src/print.c"
_au3_f = (((struct fct *)_au1_t ));
(*(_au0_p ++ ))= 'F' ;

#line 653 "../../src/print.c"
if (_au1_pp ){ 
#line 654 "../../src/print.c"
(*(_au0_p ++ ))= 'T' ;
_au0_p = _type_signature ( _au3_f -> _fct_returns , _au0_p ) ;
(*(_au0_p ++ ))= '_' ;
}
{ Pname _au3_n ;

#line 658 "../../src/print.c"
_au3_n = _au3_f -> _fct_argtype ;

#line 658 "../../src/print.c"
for(;_au3_n ;_au3_n = _au3_n -> _name_n_list ) { 
#line 659 "../../src/print.c"
if (_au3_n -> _name_n_xref )(*(_au0_p ++ ))= 'X' ;
_au0_p = _type_signature ( _au3_n -> _expr__O2.__C2_tp , _au0_p ) ;
(*(_au0_p ++ ))= '_' ;
}
(*(_au0_p ++ ))= '_' ;
if (_au3_f -> _fct_nargs_known == 155 )(*(_au0_p ++ ))= 'E' ;
(*_au0_p )= 0 ;
return _au0_p ;
}
}
}
if ((((struct basetype *)_au1_t ))-> _basetype_b_unsigned )(*(_au0_p ++ ))= 'U' ;

#line 672 "../../src/print.c"
switch (_au1_t -> _node_base ){ 
#line 673 "../../src/print.c"
case 141 : (*(_au0_p ++ ))= 'A' ;

#line 673 "../../src/print.c"
break ;
case 138 : (*(_au0_p ++ ))= 'Z' ;

#line 674 "../../src/print.c"
break ;
case 38 : (*(_au0_p ++ ))= 'V' ;

#line 675 "../../src/print.c"
break ;
case 5 : (*(_au0_p ++ ))= (_au1_pp ? 'C' : 'I' );

#line 676 "../../src/print.c"
break ;
case 29 : (*(_au0_p ++ ))= (_au1_pp ? 'S' : 'I' );

#line 677 "../../src/print.c"
break ;
case 121 : 
#line 679 "../../src/print.c"
case 21 : (*(_au0_p ++ ))= 'I' ;

#line 679 "../../src/print.c"
break ;
case 22 : (*(_au0_p ++ ))= 'L' ;

#line 680 "../../src/print.c"
break ;
case 15 : (*(_au0_p ++ ))= 'F' ;

#line 681 "../../src/print.c"
break ;
case 11 : (*(_au0_p ++ ))= 'D' ;

#line 682 "../../src/print.c"
break ;
case 119 : (*(_au0_p ++ ))= 'C' ;
strcpy ( _au0_p , (char *)(((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O3.__C3_string ) ;
while (*(_au0_p ++ ));
(*(_au0_p - 1 ))= '_' ;
break ;
case 114 : 
#line 689 "../../src/print.c"
default : 
#line 690 "../../src/print.c"
{ 
#line 695 "../../src/print.c"
struct ea _au0__V16 ;

#line 690 "../../src/print.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"signature of %k", (struct ea *)( ( ((& _au0__V16 )-> _ea__O1.__C1_i = ((int )_au1_t -> _node_base )),
#line 690 "../../src/print.c"
(((& _au0__V16 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }

#line 693 "../../src/print.c"
(*_au0_p )= 0 ;
return _au0_p ;
}
;
char _basetype_dcl_print (_au0_this )
#line 361 "../../src/cfront.h"
struct basetype *_au0_this ;

#line 698 "../../src/print.c"
{ 
#line 699 "../../src/print.c"
Pname _au1_nn ;
Pclass _au1_cl ;

#line 702 "../../src/print.c"
if (emode ){ 
#line 703 "../../src/print.c"
if (_au0_this -> _basetype_b_virtual )puttok ( (unsigned char )77 ) ;
if (_au0_this -> _basetype_b_inline )puttok ( (unsigned char )75 ) ;
if (_au0_this -> _basetype_b_const )puttok ( (unsigned char )26 ) ;
}
if (_au0_this -> _basetype_b_unsigned )puttok ( (unsigned char )37 ) ;

#line 709 "../../src/print.c"
switch (_au0_this -> _node_base ){ 
#line 710 "../../src/print.c"
case 141 : 
#line 711 "../../src/print.c"
fputs ( (char *)"any ", out_file ) ;
break ;

#line 714 "../../src/print.c"
case 138 : 
#line 715 "../../src/print.c"
fputs ( (char *)"zero ", out_file ) ;
break ;

#line 718 "../../src/print.c"
case 38 : 
#line 719 "../../src/print.c"
if (emode == 0 ){ 
#line 720 "../../src/print.c"
puttok ( (unsigned char )5 ) ;
break ;
}
case 5 : 
#line 724 "../../src/print.c"
case 29 : 
#line 725 "../../src/print.c"
case 21 : 
#line 726 "../../src/print.c"
case 22 : 
#line 727 "../../src/print.c"
case 15 : 
#line 728 "../../src/print.c"
case 11 : 
#line 729 "../../src/print.c"
puttok ( _au0_this ->
#line 729 "../../src/print.c"
_node_base ) ;
break ;

#line 732 "../../src/print.c"
case 121 : 
#line 733 "../../src/print.c"
_au1_nn = _au0_this -> _basetype_b_name ;
eob :
#line 735 "../../src/print.c"
if (emode == 0 )
#line 736 "../../src/print.c"
puttok ( (unsigned char )21 ) ;
else { 
#line 738 "../../src/print.c"
puttok ( (unsigned char )13 ) ;
_name_print ( _au1_nn ) ;
}
break ;

#line 743 "../../src/print.c"
case 119 : 
#line 744 "../../src/print.c"
_au1_nn = _au0_this -> _basetype_b_name ;
cob :
#line 746 "../../src/print.c"
_au1_cl = (((struct classdef *)_au1_nn -> _expr__O2.__C2_tp ));
switch (_au1_cl -> _classdef_csu ){ 
#line 748 "../../src/print.c"
case 36 : 
#line 749 "../../src/print.c"
case 167 : puttok ( (unsigned char )36 ) ;

#line 749 "../../src/print.c"
break ;
default : puttok ( (unsigned char )32 ) ;
}
( fputs ( (char *)_au1_cl -> _classdef_string , out_file ) , (((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++
#line 752 "../../src/print.c"
))= (((unsigned int )' ' ))))): _flsbuf ( ((unsigned int )' ' ), out_file ) )) ;
break ;

#line 755 "../../src/print.c"
case 97 : 
#line 756 "../../src/print.c"
if (emode == 0 ){ 
#line 757 "../../src/print.c"
switch (_au0_this -> _basetype_b_name -> _expr__O2.__C2_tp -> _node_base ){ 
#line 758 "../../src/print.c"
case 119 : 
#line 759 "../../src/print.c"
_au1_nn = (((struct
#line 759 "../../src/print.c"
basetype *)_au0_this -> _basetype_b_name -> _expr__O2.__C2_tp ))-> _basetype_b_name ;
goto cob ;
case 121 : 
#line 762 "../../src/print.c"
_au1_nn = (((struct basetype *)_au0_this -> _basetype_b_name -> _expr__O2.__C2_tp ))-> _basetype_b_name ;
goto eob ;
}
}
_name_print ( _au0_this -> _basetype_b_name ) ;
break ;

#line 769 "../../src/print.c"
default : 
#line 770 "../../src/print.c"
if (emode ){ 
#line 771 "../../src/print.c"
if (((0 < _au0_this -> _node_base )&& (_au0_this -> _node_base <= 255 ))&& (keys [_au0_this -> _node_base ]))
#line 772 "../../src/print.c"
fprintf ( out_file ,
#line 772 "../../src/print.c"
(char *)" %s", keys [_au0_this -> _node_base ]) ;
else 
#line 774 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'?' ))))): _flsbuf ( ((unsigned
#line 774 "../../src/print.c"
int )'?' ), out_file ) ;
}
else 
#line 777 "../../src/print.c"
{ 
#line 779 "../../src/print.c"
struct ea _au0__V17 ;

#line 779 "../../src/print.c"
struct ea _au0__V18 ;

#line 777 "../../src/print.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"%p->BT::dcl_print(%d)", (struct ea *)( ( ((& _au0__V17 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((&
#line 777 "../../src/print.c"
_au0__V17 )))) ) , (struct ea *)( ( ((& _au0__V18 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )), (((& _au0__V18 ))))
#line 777 "../../src/print.c"
) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
;
char _type_dcl_print (_au0_this , _au0_n )
#line 262 "../../src/cfront.h"
struct type *_au0_this ;

#line 781 "../../src/print.c"
Pname _au0_n ;

#line 785 "../../src/print.c"
{ 
#line 786 "../../src/print.c"
Ptype _au1_t ;
Pfct _au1_f ;
Pvec _au1_v ;
Pptr _au1_p ;
TOK _au1_pre ;

#line 786 "../../src/print.c"
_au1_t = _au0_this ;

#line 790 "../../src/print.c"
_au1_pre = 0 ;

#line 792 "../../src/print.c"
if (_au1_t == 0 )errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"0->dcl_print()", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 792 "../../src/print.c"
ea *)ea0 ) ;
if (_au0_n && (_au0_n -> _expr__O2.__C2_tp != _au1_t )){ 
#line 892 "../../src/print.c"
struct ea _au0__V19 ;

#line 892 "../../src/print.c"
struct ea _au0__V20 ;

#line 793 "../../src/print.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"not %n'sT (%p)", (struct ea *)( ( ((& _au0__V19 )-> _ea__O1.__C1_p = ((char *)_au0_n )), (((&
#line 793 "../../src/print.c"
_au0__V19 )))) ) , (struct ea *)( ( ((& _au0__V20 )-> _ea__O1.__C1_p = ((char *)_au1_t )), (((& _au0__V20 )))) )
#line 793 "../../src/print.c"
, (struct ea *)ea0 , (struct ea *)ea0 ) ;
} 
#line 795 "../../src/print.c"
if (_au0_this -> _node_base == 76 ){ 
#line 796 "../../src/print.c"
if (emode ){ 
#line 797 "../../src/print.c"
puttok ( (unsigned char )76 ) ;
return ;
}
{ Pgen _au2_g ;
Plist _au2_gl ;

#line 800 "../../src/print.c"
_au2_g = (((struct gen *)_au0_this ));

#line 802 "../../src/print.c"
fprintf ( out_file , (char *)"\t/* overload %s: */\n", _au2_g -> _gen_string ) ;
for(_au2_gl = _au2_g -> _gen_fct_list ;_au2_gl ;_au2_gl = _au2_gl -> _name_list_l ) { 
#line 804 "../../src/print.c"
Pname _au3_nn ;

#line 804 "../../src/print.c"
_au3_nn = _au2_gl -> _name_list_f ;
_type_dcl_print ( _au3_nn -> _expr__O2.__C2_tp , _au3_nn ) ;
if (_au2_gl -> _name_list_l )puttok ( (unsigned char )72 ) ;
}
return ;
}
}
tbuf = (tbufvec [freetbuf ]);
if (tbuf == 0 ){ 
#line 813 "../../src/print.c"
if (freetbuf == 9)errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"AT nesting overflow", (struct ea *)ea0 , (struct ea *)ea0 ,
#line 813 "../../src/print.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
(tbufvec [freetbuf ])= (tbuf = (((struct dcl_buf *)_new ( (long )(sizeof (struct dcl_buf ))) )));
}
freetbuf ++ ;
( (tbuf -> _dcl_buf_b = 0 ), ( (tbuf -> _dcl_buf_n = _au0_n ), (tbuf -> _dcl_buf_li = (tbuf -> _dcl_buf_ri = 0 ))) )
#line 817 "../../src/print.c"
;
if (_au0_n && _au0_n -> _name_n_xref )( ((tbuf -> _dcl_buf_left [++ tbuf -> _dcl_buf_li ])= ((unsigned char )125 ))) ;

#line 820 "../../src/print.c"
while (_au1_t ){ 
#line 821 "../../src/print.c"
TOK _au2_k ;

#line 823 "../../src/print.c"
switch (_au1_t -> _node_base ){ 
#line 824 "../../src/print.c"
case 125 : 
#line 825 "../../src/print.c"
_au1_p = (((struct ptr *)_au1_t ));
_au2_k = (_au1_p -> _ptr_rdo ? 163 : 125 );
goto ppp ;
case 158 : 
#line 829 "../../src/print.c"
_au1_p = (((struct ptr *)_au1_t ));
_au2_k = (_au1_p -> _ptr_rdo ? 164 : 158 );
ppp :
#line 832 "../../src/print.c"
( ((tbuf -> _dcl_buf_left [++ tbuf -> _dcl_buf_li ])= _au2_k )) ;
if (emode && _au1_p -> _ptr_memof )( ((tbuf -> _dcl_buf_left [++ tbuf -> _dcl_buf_li ])= 173 ), ((tbuf -> _dcl_buf_lnode [tbuf -> _dcl_buf_li ])= _au1_p -> _ptr_memof ))
#line 833 "../../src/print.c"
;
_au1_pre = 125 ;
_au1_t = _au1_p -> _pvtyp_typ ;
break ;
case 110 : 
#line 838 "../../src/print.c"
_au1_v = (((struct vec *)_au1_t ));
if (Cast ){ 
#line 840 "../../src/print.c"
( ((tbuf -> _dcl_buf_left [++ tbuf -> _dcl_buf_li ])= ((unsigned char )125 ))) ;
_au1_pre = 125 ;
}
else { 
#line 844 "../../src/print.c"
if (_au1_pre == 125 )( ( ((tbuf -> _dcl_buf_left [++ tbuf -> _dcl_buf_li ])= ((unsigned char )40 ))) ,
#line 844 "../../src/print.c"
( ((tbuf -> _dcl_buf_right [++ tbuf -> _dcl_buf_ri ])= ((unsigned char )41 )), ((tbuf -> _dcl_buf_rnode [tbuf -> _dcl_buf_ri ])= ((struct node *)0 ))) )
#line 844 "../../src/print.c"
;
( ((tbuf -> _dcl_buf_right [++ tbuf -> _dcl_buf_ri ])= ((unsigned char )110 )), ((tbuf -> _dcl_buf_rnode [tbuf -> _dcl_buf_ri ])= ((struct node *)_au1_v ))) ;
#line 845 "../../src/print.c"

#line 846 "../../src/print.c"
_au1_pre = 110 ;
}
_au1_t = _au1_v -> _pvtyp_typ ;
break ;
case 108 : 
#line 851 "../../src/print.c"
_au1_f = (((struct fct *)_au1_t ));
if (_au1_pre == 125 )
#line 853 "../../src/print.c"
( ( ((tbuf -> _dcl_buf_left [++ tbuf -> _dcl_buf_li ])= ((unsigned char )40 ))) , ( ((tbuf ->
#line 853 "../../src/print.c"
_dcl_buf_right [++ tbuf -> _dcl_buf_ri ])= ((unsigned char )41 )), ((tbuf -> _dcl_buf_rnode [tbuf -> _dcl_buf_ri ])= ((struct node *)0 ))) ) ;
else if (emode && _au1_f -> _fct_memof )
#line 855 "../../src/print.c"
( ((tbuf -> _dcl_buf_left [++ tbuf -> _dcl_buf_li ])= 173 ), ((tbuf -> _dcl_buf_lnode [tbuf -> _dcl_buf_li ])= _au1_f ->
#line 855 "../../src/print.c"
_fct_memof )) ;
( ((tbuf -> _dcl_buf_right [++ tbuf -> _dcl_buf_ri ])= ((unsigned char )108 )), ((tbuf -> _dcl_buf_rnode [tbuf -> _dcl_buf_ri ])= ((struct node *)_au1_f ))) ;
#line 856 "../../src/print.c"

#line 857 "../../src/print.c"
_au1_pre = 108 ;

#line 859 "../../src/print.c"
if (((_au1_f -> _fct_f_inline && _au1_f -> _fct_returns )&& (_au1_f -> _fct_returns -> _node_base == 38 ))&& (_au1_f -> _fct_s_returns && (_au1_f -> _fct_s_returns -> _node_base !=
#line 859 "../../src/print.c"
125 )))
#line 864 "../../src/print.c"
_au1_t = _au1_f -> _fct_returns ;
else 
#line 866 "../../src/print.c"
_au1_t = (_au1_f -> _fct_s_returns ? _au1_f -> _fct_s_returns : _au1_f -> _fct_returns );
break ;
case 114 : 
#line 869 "../../src/print.c"
( ((tbuf -> _dcl_buf_right [++ tbuf -> _dcl_buf_ri ])= ((unsigned char )114 )), ((tbuf -> _dcl_buf_rnode [tbuf -> _dcl_buf_ri ])= ((struct
#line 869 "../../src/print.c"
node *)_au1_t ))) ;
( (tbuf -> _dcl_buf_b = (((struct basetype *)(((struct basetype *)_au1_t ))-> _basetype_b_fieldtype )))) ;
_au1_t = 0 ;
break ;
case 6 : 
#line 874 "../../src/print.c"
case 13 : 
#line 875 "../../src/print.c"
{ 
#line 892 "../../src/print.c"
struct ea _au0__V21 ;

#line 875 "../../src/print.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"unexpected%k asBT", (struct ea *)( ( ((& _au0__V21 )-> _ea__O1.__C1_i = ((int )_au1_t -> _node_base )),
#line 875 "../../src/print.c"
(((& _au0__V21 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 0 : 
#line 877 "../../src/print.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"noBT(B=0)", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 877 "../../src/print.c"
ea *)ea0 ) ;
case 97 : 
#line 879 "../../src/print.c"
if (Cast ){ 
#line 880 "../../src/print.c"
_au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O2.__C2_tp ;
break ;
}
default : 
#line 884 "../../src/print.c"
( (tbuf -> _dcl_buf_b = (((struct basetype *)_au1_t )))) ;
_au1_t = 0 ;
break ;
} }
}

#line 890 "../../src/print.c"
_dcl_buf_put ( tbuf ) ;
freetbuf -- ;
}
;
char _fct_dcl_print (_au0_this )
#line 399 "../../src/cfront.h"
struct fct *_au0_this ;

#line 895 "../../src/print.c"
{ 
#line 896 "../../src/print.c"
Pname _au1_nn ;

#line 912 "../../src/print.c"
Pname _au1_at ;

#line 898 "../../src/print.c"
if (emode ){ 
#line 899 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf (
#line 899 "../../src/print.c"
((unsigned int )'(' ), out_file ) ;
for(_au1_nn = _au0_this -> _fct_argtype ;_au1_nn ;) { 
#line 901 "../../src/print.c"
_type_dcl_print ( _au1_nn -> _expr__O2.__C2_tp , (struct name *)0 ) ;
if (_au1_nn = _au1_nn -> _name_n_list )puttok ( (unsigned char )71 ) ;
else 
#line 902 "../../src/print.c"
break ;
}
switch (_au0_this -> _fct_nargs_known ){ 
#line 905 "../../src/print.c"
case 0 : 
#line 906 "../../src/print.c"
case 155 : puttok ( (unsigned char )155 ) ;

#line 906 "../../src/print.c"
break ;
}
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
#line 908 "../../src/print.c"
)')' ), out_file ) ;
return ;
}

#line 912 "../../src/print.c"
_au1_at = (_au0_this -> _fct_f_this ? _au0_this -> _fct_f_this : (_au0_this -> _fct_f_result ? _au0_this -> _fct_f_result : _au0_this -> _fct_argtype ));
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int
#line 913 "../../src/print.c"
)'(' ), out_file ) ;
if (_au0_this -> _fct_body && (Cast == 0 )){ 
#line 916 "../../src/print.c"
for(_au1_nn = _au1_at ;_au1_nn ;) { 
#line 917 "../../src/print.c"
_name_print ( _au1_nn ) ;
if (_au1_nn = _au1_nn -> _name_n_list )puttok ( (unsigned char )71 ) ;
else 
#line 918 "../../src/print.c"
break ;
}
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
#line 920 "../../src/print.c"
)')' ), out_file ) ;

#line 922 "../../src/print.c"
if (_au1_at )_name_dcl_print ( _au1_at , (unsigned char )72 ) ;

#line 924 "../../src/print.c"
if (MAIN ){ 
#line 925 "../../src/print.c"
fputs ( (char *)"{ _main(); ", out_file ) ;
_stmt_print ( (struct stmt *)_au0_this -> _fct_body ) ;

#line 931 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'}' ))))): _flsbuf ( ((unsigned int
#line 931 "../../src/print.c"
)'}' ), out_file ) ;
}
else 
#line 934 "../../src/print.c"
_stmt_print ( (struct stmt *)_au0_this -> _fct_body ) ;
}
else 
#line 937 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned
#line 937 "../../src/print.c"
int )')' ), out_file ) ;
}
;
char _classdef_print_members (_au0_this )
#line 318 "../../src/cfront.h"
struct classdef *_au0_this ;

#line 941 "../../src/print.c"
{ 
#line 942 "../../src/print.c"
int _au1_i ;

#line 949 "../../src/print.c"
Pname _au1_nn ;

#line 944 "../../src/print.c"
if (_au0_this -> _classdef_clbase ){ 
#line 945 "../../src/print.c"
Pclass _au2_bcl ;

#line 945 "../../src/print.c"
_au2_bcl = (((struct classdef *)_au0_this -> _classdef_clbase -> _expr__O2.__C2_tp ));
_classdef_print_members ( _au2_bcl ) ;
}

#line 949 "../../src/print.c"
for(_au1_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , _au1_i = 1 ) ;_au1_nn ;_au1_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , ++ _au1_i ) ) {
#line 949 "../../src/print.c"

#line 950 "../../src/print.c"
if (((((((_au1_nn -> _node_base == 85 )&& (_au1_nn -> _name_n_union == 0 ))&& (_au1_nn -> _expr__O2.__C2_tp -> _node_base != 108 ))&& (_au1_nn -> _expr__O2.__C2_tp -> _node_base !=
#line 950 "../../src/print.c"
76 ))&& (_au1_nn -> _expr__O2.__C2_tp -> _node_base != 6 ))&& (_au1_nn -> _expr__O2.__C2_tp -> _node_base != 13 ))&& (_au1_nn -> _name_n_stclass != 31 ))
#line 956 "../../src/print.c"
{ 
#line 957 "../../src/print.c"
Pexpr _au3_i ;

#line 957 "../../src/print.c"
_au3_i = _au1_nn -> _expr__O4.__C4_n_initializer ;
_au1_nn -> _expr__O4.__C4_n_initializer = 0 ;
_name_dcl_print ( _au1_nn , (unsigned char )0 ) ;
_au1_nn -> _expr__O4.__C4_n_initializer = _au3_i ;
}
}
}
;
char _classdef_dcl_print (_au0_this , _au0__A22 )
#line 318 "../../src/cfront.h"
struct classdef *_au0_this ;

#line 965 "../../src/print.c"
Pname _au0__A22 ;
{ 
#line 967 "../../src/print.c"
Plist _au1_l ;
TOK _au1_c ;

#line 970 "../../src/print.c"
int _au1_i ;

#line 973 "../../src/print.c"
Pname _au1_nn ;

#line 985 "../../src/print.c"
int _au1_sm ;
int _au1_sz ;

#line 968 "../../src/print.c"
_au1_c = ((_au0_this -> _classdef_csu == 6 )? (((unsigned int )32 )): (((unsigned int )_au0_this -> _classdef_csu )));

#line 973 "../../src/print.c"
for(_au1_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , _au1_i = 1 ) ;_au1_nn ;_au1_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , ++ _au1_i ) ) {
#line 973 "../../src/print.c"

#line 974 "../../src/print.c"
if ((_au1_nn -> _node_base == 85 )&& (_au1_nn -> _name_n_union == 0 )){ 
#line 975 "../../src/print.c"
if (_au1_nn -> _expr__O2.__C2_tp -> _node_base == 6 )_classdef_dcl_print ( ((struct classdef *)_au1_nn ->
#line 975 "../../src/print.c"
_expr__O2.__C2_tp ), _au1_nn ) ;
}
}

#line 979 "../../src/print.c"
puttok ( _au1_c ) ;
( fputs ( (char *)_au0_this -> _classdef_string , out_file ) , (((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++
#line 980 "../../src/print.c"
))= (((unsigned int )' ' ))))): _flsbuf ( ((unsigned int )' ' ), out_file ) )) ;

#line 982 "../../src/print.c"
if (_au0_this -> _classdef_c_body == 0 )return ;
_au0_this -> _classdef_c_body = 0 ;

#line 985 "../../src/print.c"
_au1_sm = 0 ;

#line 985 "../../src/print.c"
_au1_sz = _type_tsizeof ( (struct type *)_au0_this ) ;

#line 988 "../../src/print.c"
fprintf ( out_file , (char *)"{\t/* sizeof %s == %d */\n", _au0_this -> _classdef_string , _au0_this -> _classdef_obj_size ) ;

#line 990 "../../src/print.c"
if (_au0_this -> _classdef_real_size )
#line 991 "../../src/print.c"
_classdef_print_members ( _au0_this ) ;
else 
#line 993 "../../src/print.c"
fputs ( (char *)"char _dummy; ", out_file ) ;
fputs ( (char *)"};\n", out_file ) ;

#line 996 "../../src/print.c"
if (_au0_this -> _classdef_virt_count ){ 
#line 998 "../../src/print.c"
for(_au1_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , _au1_i = 1 ) ;_au1_nn ;_au1_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , ++
#line 998 "../../src/print.c"
_au1_i ) ) { 
#line 999 "../../src/print.c"
if ((_au1_nn -> _node_base == 85 )&& (_au1_nn -> _name_n_union == 0 )){ 
#line 1000 "../../src/print.c"
Ptype _au4_t ;

#line 1000 "../../src/print.c"
_au4_t = _au1_nn -> _expr__O2.__C2_tp ;
switch (_au4_t -> _node_base ){ 
#line 1002 "../../src/print.c"
case 108 : 
#line 1003 "../../src/print.c"
{ Pfct _au6_f ;

#line 1003 "../../src/print.c"
_au6_f = (((struct fct *)_au4_t ));
if (_au6_f -> _fct_f_virtual == 0 )break ;
if (_au6_f -> _fct_f_inline && (vtbl_opt == -1))puttok ( (unsigned char )31 ) ;
_type_print ( _au6_f -> _fct_returns ) ;
_name_print ( _au1_nn ) ;
fputs ( (char *)"()", out_file ) ;
puttok ( (unsigned char )72 ) ;
break ;
}
case 76 : 
#line 1013 "../../src/print.c"
{ Pgen _au6_g ;
Plist _au6_gl ;

#line 1013 "../../src/print.c"
_au6_g = (((struct gen *)_au4_t ));

#line 1015 "../../src/print.c"
for(_au6_gl = _au6_g -> _gen_fct_list ;_au6_gl ;_au6_gl = _au6_gl -> _name_list_l ) { 
#line 1016 "../../src/print.c"
Pfct _au7_f ;

#line 1016 "../../src/print.c"
_au7_f = (((struct fct *)_au6_gl -> _name_list_f -> _expr__O2.__C2_tp ));
if (_au7_f -> _fct_f_virtual == 0 )continue ;
if (_au7_f -> _fct_f_inline )puttok ( (unsigned char )31 ) ;
_type_print ( _au7_f -> _fct_returns ) ;
_name_print ( _au6_gl -> _name_list_f ) ;
fputs ( (char *)"()", out_file ) ;
puttok ( (unsigned char )72 ) ;
}
}
}
}
}

#line 1029 "../../src/print.c"
switch (vtbl_opt ){ 
#line 1030 "../../src/print.c"
case -1: 
#line 1031 "../../src/print.c"
fputs ( (char *)"static ", out_file ) ;
case 1 : 
#line 1033 "../../src/print.c"
fprintf ( out_file , (char *)"int (*%s__vtbl[])() = {", _au0_this -> _classdef_string ) ;
for(_au1_i = 0 ;_au1_i < _au0_this -> _classdef_virt_count ;_au1_i ++ ) { 
#line 1035 "../../src/print.c"
fputs ( (char *)"\n(int(*)()) ", out_file ) ;
_name_print ( _au0_this -> _classdef_virt_init [_au1_i ]) ;
puttok ( (unsigned char )71 ) ;
}
fputs ( (char *)"0}", out_file ) ;
puttok ( (unsigned char )72 ) ;
break ;
case 0 : 
#line 1043 "../../src/print.c"
fprintf ( out_file , (char *)"int (*%s__vtbl[])();", _au0_this -> _classdef_string ) ;
break ;
}
}

#line 1048 "../../src/print.c"
for(_au1_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , _au1_i = 1 ) ;_au1_nn ;_au1_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , ++ _au1_i ) ) {
#line 1048 "../../src/print.c"

#line 1049 "../../src/print.c"
if ((_au1_nn -> _node_base == 85 )&& (_au1_nn -> _name_n_union == 0 )){ 
#line 1050 "../../src/print.c"
Ptype _au3_t ;

#line 1050 "../../src/print.c"
_au3_t = _au1_nn -> _expr__O2.__C2_tp ;
switch (_au3_t -> _node_base ){ 
#line 1052 "../../src/print.c"
case 108 : 
#line 1053 "../../src/print.c"
case 76 : 
#line 1054 "../../src/print.c"
break ;
default : 
#line 1056 "../../src/print.c"
if (_au1_nn -> _name_n_stclass == 31 ){ 
#line 1057 "../../src/print.c"
TOK _au5_b ;

#line 1057 "../../src/print.c"
_au5_b = _au1_nn -> _name_n_sto ;
_au1_nn -> _name_n_sto = 0 ;
_name_dcl_print ( _au1_nn , (unsigned char )0 ) ;
_au1_nn -> _name_n_sto = _au5_b ;
}
}
}
}

#line 1066 "../../src/print.c"
for(_au1_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , _au1_i = 1 ) ;_au1_nn ;_au1_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , ++ _au1_i ) ) {
#line 1066 "../../src/print.c"

#line 1067 "../../src/print.c"
if ((_au1_nn -> _node_base == 85 )&& (_au1_nn -> _name_n_union == 0 )){ 
#line 1068 "../../src/print.c"
Pfct _au3_f ;

#line 1068 "../../src/print.c"
_au3_f = (((struct fct *)_au1_nn -> _expr__O2.__C2_tp ));
switch (_au3_f -> _node_base ){ 
#line 1070 "../../src/print.c"
case 108 : 
#line 1072 "../../src/print.c"
if (_au3_f -> _fct_f_virtual || _au3_f -> _fct_f_inline )break ;
case 76 : 
#line 1074 "../../src/print.c"
_name_dcl_print ( _au1_nn , (unsigned char )0 ) ;
}
}
}

#line 1079 "../../src/print.c"
for(_au1_l = _au0_this -> _classdef_friend_list ;_au1_l ;_au1_l = _au1_l -> _name_list_l ) { 
#line 1080 "../../src/print.c"
Pname _au2_nn ;

#line 1080 "../../src/print.c"
_au2_nn = _au1_l -> _name_list_f ;
switch (_au2_nn -> _expr__O2.__C2_tp -> _node_base ){ 
#line 1082 "../../src/print.c"
case 108 : 
#line 1083 "../../src/print.c"
Cast = 1 ;
_name_dcl_print ( _au2_nn , (unsigned char )0 ) ;
Cast = 0 ;
break ;
case 76 : 
#line 1088 "../../src/print.c"
_au1_l -> _name_list_f = (_au2_nn = (((struct gen *)_au2_nn -> _expr__O2.__C2_tp ))-> _gen_fct_list -> _name_list_f );
_name_dcl_print ( _au2_nn , (unsigned char )0 ) ;
break ;
}
}
}
;

#line 1096 "../../src/print.c"
char _enumdef_dcl_print (_au0_this , _au0_n )
#line 275 "../../src/cfront.h"
struct enumdef *_au0_this ;

#line 1096 "../../src/print.c"
Pname _au0_n ;
{ 
#line 1098 "../../src/print.c"
if (_au0_this -> _enumdef_mem ){ 
#line 1099 "../../src/print.c"
fprintf ( out_file , (char *)"/* enum %s */\n", _au0_n -> _expr__O3.__C3_string ) ;
_name_dcl_print ( _au0_this -> _enumdef_mem , (unsigned char )72 ) ;
}
}
;
int addrof_cm = 0 ;

#line 1106 "../../src/print.c"
char _expr_print (_au0_this )
#line 524 "../../src/cfront.h"
struct expr *_au0_this ;

#line 1107 "../../src/print.c"
{ 
#line 1108 "../../src/print.c"
if (_au0_this == 0 )errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"0->E::print()", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ,
#line 1108 "../../src/print.c"
(struct ea *)ea0 ) ;
if ((_au0_this == _au0_this -> _expr__O3.__C3_e1 )|| (_au0_this == _au0_this -> _expr__O4.__C4_e2 )){ 
#line 1678 "../../src/print.c"
struct ea _au0__V23 ;

#line 1678 "../../src/print.c"
struct ea _au0__V24 ;

#line 1678 "../../src/print.c"
struct ea _au0__V25 ;

#line 1678 "../../src/print.c"
struct ea _au0__V26 ;

#line 1109 "../../src/print.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"(%p%k)->E::print(%p %p)", (struct ea *)( ( ((& _au0__V23 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((&
#line 1109 "../../src/print.c"
_au0__V23 )))) ) , (struct ea *)( ( ((& _au0__V24 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )), (((& _au0__V24 ))))
#line 1109 "../../src/print.c"
) , (struct ea *)( ( ((& _au0__V25 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O3.__C3_e1 )), (((& _au0__V25 )))) )
#line 1109 "../../src/print.c"
, (struct ea *)( ( ((& _au0__V26 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O4.__C4_e2 )), (((& _au0__V26 )))) ) )
#line 1109 "../../src/print.c"
;
} switch (_au0_this -> _node_base ){ 
#line 1111 "../../src/print.c"
case 85 : 
#line 1112 "../../src/print.c"
{ Pname _au3_n ;

#line 1112 "../../src/print.c"
_au3_n = (((struct name *)_au0_this ));
if (_au3_n -> _name_n_evaluated && (_au3_n -> _name_n_scope != 136 )){ 
#line 1114 "../../src/print.c"
if (_au0_this -> _expr__O2.__C2_tp -> _node_base != 21 ){ 
#line 1115 "../../src/print.c"
fputs ( (char *)"((",
#line 1115 "../../src/print.c"
out_file ) ;
{ bit _au5_oc ;

#line 1116 "../../src/print.c"
_au5_oc = Cast ;
Cast = 1 ;
_type_print ( _au0_this -> _expr__O2.__C2_tp ) ;
Cast = _au5_oc ;
fprintf ( out_file , (char *)")%d)", _au3_n -> _name_n_val ) ;
}
}
else fprintf ( out_file , (char *)"%d", _au3_n -> _name_n_val ) ;
}
else 
#line 1126 "../../src/print.c"
_name_print ( _au3_n ) ;
break ;
}
case 169 : 
#line 1130 "../../src/print.c"
if (curr_icall ){ 
#line 1131 "../../src/print.c"
Pname _au3_n ;
int _au3_argno ;

#line 1134 "../../src/print.c"
Pin _au3_il ;

#line 1131 "../../src/print.c"
_au3_n = (((struct name *)_au0_this ));
_au3_argno = _au3_n -> _name_n_val ;

#line 1134 "../../src/print.c"
for(_au3_il = curr_icall ;_au3_il ;_au3_il = _au3_il -> _iline_i_next ) 
#line 1135 "../../src/print.c"
if (_au3_n -> _expr__O5.__C5_n_table == _au3_il -> _iline_i_table )goto aok ;
goto bok ;
aok :
#line 1138 "../../src/print.c"
if (_au3_n = (_au3_il -> _iline_local [_au3_argno ])){ 
#line 1139 "../../src/print.c"
_name_print ( _au3_n ) ;
}
else { 
#line 1142 "../../src/print.c"
Pexpr _au4_ee ;
Ptype _au4_t ;

#line 1142 "../../src/print.c"
_au4_ee = (_au3_il -> _iline_arg [_au3_argno ]);
_au4_t = (_au3_il -> _iline_tp [_au3_argno ]);
if ((_au4_ee == 0 )|| (_au4_ee == _au0_this )){ 
#line 1678 "../../src/print.c"
struct ea _au0__V27 ;

#line 1678 "../../src/print.c"
struct ea _au0__V28 ;

#line 1144 "../../src/print.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"%p->E::print(A %p)", (struct ea *)( ( ((& _au0__V27 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((&
#line 1144 "../../src/print.c"
_au0__V27 )))) ) , (struct ea *)( ( ((& _au0__V28 )-> _ea__O1.__C1_p = ((char *)_au4_ee )), (((& _au0__V28 )))) )
#line 1144 "../../src/print.c"
, (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if ((_au4_ee -> _expr__O2.__C2_tp == 0 )|| ((((_au4_t != _au4_ee -> _expr__O2.__C2_tp )&& _type_check ( _au4_t , _au4_ee -> _expr__O2.__C2_tp , (unsigned char
#line 1145 "../../src/print.c"
)0 ) )&& (_type_is_cl_obj ( _au4_t ) == 0 ))&& (eobj == 0 )))
#line 1150 "../../src/print.c"
{ 
#line 1151 "../../src/print.c"
fputs ( (char *)"((", out_file ) ;
{ bit _au5_oc ;

#line 1152 "../../src/print.c"
_au5_oc = Cast ;
Cast = 1 ;
_type_print ( _au4_t ) ;
Cast = _au5_oc ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
#line 1156 "../../src/print.c"
)')' ), out_file ) ;
if (_au4_ee )Eprint ( _au4_ee ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
#line 1158 "../../src/print.c"
)')' ), out_file ) ;
}
}
else if (_au4_ee )Eprint ( _au4_ee ) ;
}
}
else { 
#line 1165 "../../src/print.c"
bok :
#line 1166 "../../src/print.c"
_name_print ( ((struct name *)_au0_this )) ;
}
break ;

#line 1170 "../../src/print.c"
case 168 : 
#line 1171 "../../src/print.c"
{ _au0_this -> _expr__O5.__C5_il -> _iline_i_next = curr_icall ;
curr_icall = _au0_this -> _expr__O5.__C5_il ;
if (_au0_this -> _expr__O5.__C5_il == 0 )errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"E::print: iline missing", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ,
#line 1173 "../../src/print.c"
(struct ea *)ea0 ) ;
{ Pexpr _au3_a0 ;
int _au3_val ;

#line 1174 "../../src/print.c"
_au3_a0 = (_au0_this -> _expr__O5.__C5_il -> _iline_arg [0 ]);
_au3_val = 68 ;
if (_au0_this -> _expr__O5.__C5_il -> _iline_fct_name -> _name_n_oper != 161 )goto dumb ;

#line 1183 "../../src/print.c"
switch (_au3_a0 -> _node_base ){ 
#line 1184 "../../src/print.c"
case 86 : 
#line 1185 "../../src/print.c"
_au3_val = 0 ;
break ;
case 112 : 
#line 1188 "../../src/print.c"
case 145 : 
#line 1189 "../../src/print.c"
_au3_val = 1 ;
break ;
case 113 : 
#line 1192 "../../src/print.c"
if ((_au3_a0 -> _expr__O3.__C3_e1 -> _node_base == 169 )|| (_au3_a0 -> _expr__O3.__C3_e1 -> _node_base == 85 )){ 
#line 1193 "../../src/print.c"
Pname _au5_a ;

#line 1193 "../../src/print.c"
_au5_a = (((struct name *)_au3_a0 -> _expr__O3.__C3_e1 ));
if (_au5_a -> _name_n_assigned_to == 111 )_au3_val = 111 ;
}
}
if (_au3_val == 68 )goto dumb ;

#line 1207 "../../src/print.c"
{ Pexpr _au4_e ;

#line 1207 "../../src/print.c"
_au4_e = _au0_this -> _expr__O3.__C3_e1 ;
lx :
#line 1209 "../../src/print.c"
switch (_au4_e -> _node_base ){ 
#line 1210 "../../src/print.c"
case 71 : 
#line 1211 "../../src/print.c"
_au4_e = (((_au4_e -> _expr__O4.__C4_e2 -> _node_base == 68 )|| (_au4_e -> _expr__O3.__C3_e1 -> _node_base == 70 ))?
#line 1211 "../../src/print.c"
_au4_e -> _expr__O4.__C4_e2 : _au4_e -> _expr__O3.__C3_e1 );
goto lx ;

#line 1214 "../../src/print.c"
case 68 : 
#line 1215 "../../src/print.c"
{ Pexpr _au6_q ;

#line 1215 "../../src/print.c"
_au6_q = _au4_e -> _expr__O5.__C5_cond ;
if (((_au6_q -> _node_base == 62 )&& (_au6_q -> _expr__O3.__C3_e1 -> _node_base == 169 ))&& (_au6_q -> _expr__O4.__C4_e2 == zero )){ 
#line 1217 "../../src/print.c"
Pexpr _au7_saved ;
Pexpr _au7_from ;

#line 1217 "../../src/print.c"
_au7_saved = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )0 , (struct expr *)0 , (struct expr *)0 ) ;
_au7_from = ((_au3_val == 0 )? _au4_e -> _expr__O3.__C3_e1 : _au4_e -> _expr__O4.__C4_e2 );
(*_au7_saved )= (*_au4_e );
(*_au4_e )= (*_au7_from );
if (_au0_this -> _expr__O3.__C3_e1 )Eprint ( _au0_this -> _expr__O3.__C3_e1 ) ;
(*_au4_e )= (*_au7_saved );
_expr__dtor ( _au7_saved , 1) ;
curr_icall = _au0_this -> _expr__O5.__C5_il -> _iline_i_next ;
return ;
}
}
}
}
dumb :
#line 1231 "../../src/print.c"
if (_au0_this -> _expr__O3.__C3_e1 )Eprint ( _au0_this -> _expr__O3.__C3_e1 ) ;
if (_au0_this -> _expr__O4.__C4_e2 )_stmt_print ( ((struct stmt *)_au0_this -> _expr__O4.__C4_e2 )) ;
curr_icall = _au0_this -> _expr__O5.__C5_il -> _iline_i_next ;
break ;
}
}

#line 1236 "../../src/print.c"
case 44 : 
#line 1237 "../../src/print.c"
case 45 : 
#line 1238 "../../src/print.c"
if (_au0_this -> _expr__O3.__C3_e1 )Eprint ( _au0_this -> _expr__O3.__C3_e1 ) ;
puttok ( _au0_this -> _node_base ) ;
if (_au0_this -> _expr__O5.__C5_mem -> _node_base == 85 )
#line 1241 "../../src/print.c"
_name_print ( ((struct name *)_au0_this -> _expr__O5.__C5_mem )) ;
else 
#line 1243 "../../src/print.c"
_name_print ( _au0_this -> _expr__O5.__C5_mem ) ;
break ;

#line 1246 "../../src/print.c"
case 157 : 
#line 1247 "../../src/print.c"
_type_print ( _au0_this -> _expr__O5.__C5_tp2 ) ;
puttok ( (unsigned char )40 ) ;

#line 1255 "../../src/print.c"
if (_au0_this -> _expr__O3.__C3_e1 )_expr_print ( _au0_this -> _expr__O3.__C3_e1 ) ;
puttok ( (unsigned char )41 ) ;
break ;

#line 1259 "../../src/print.c"
case 30 : 
#line 1260 "../../src/print.c"
puttok ( (unsigned char )30 ) ;
if (_au0_this -> _expr__O3.__C3_e1 && (_au0_this -> _expr__O3.__C3_e1 != dummy )){ 
#line 1262 "../../src/print.c"
if (_au0_this -> _expr__O3.__C3_e1 )Eprint ( _au0_this -> _expr__O3.__C3_e1 ) ;
}
else if (_au0_this -> _expr__O5.__C5_tp2 ){ 
#line 1265 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int
#line 1265 "../../src/print.c"
)'(' ))))): _flsbuf ( ((unsigned int )'(' ), out_file ) ;
if (_au0_this -> _expr__O5.__C5_tp2 -> _node_base == 6 ){ 
#line 1267 "../../src/print.c"
if ((((struct classdef *)_au0_this -> _expr__O5.__C5_tp2 ))-> _classdef_csu == 36 )
#line 1268 "../../src/print.c"
fputs ( (char *)"union ", out_file )
#line 1268 "../../src/print.c"
;
else fputs ( (char *)"struct ", out_file ) ;
fputs ( (char *)(((struct classdef *)_au0_this -> _expr__O5.__C5_tp2 ))-> _classdef_string , out_file ) ;
}
else 
#line 1273 "../../src/print.c"
_type_print ( _au0_this -> _expr__O5.__C5_tp2 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
#line 1274 "../../src/print.c"
)')' ), out_file ) ;
}
break ;

#line 1278 "../../src/print.c"
case 23 : 
#line 1279 "../../src/print.c"
puttok ( (unsigned char )23 ) ;
_type_print ( _au0_this -> _expr__O5.__C5_tp2 ) ;
if (_au0_this -> _expr__O3.__C3_e1 ){ 
#line 1282 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))):
#line 1282 "../../src/print.c"
_flsbuf ( ((unsigned int )'(' ), out_file ) ;
_expr_print ( _au0_this -> _expr__O3.__C3_e1 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
#line 1284 "../../src/print.c"
)')' ), out_file ) ;
}
break ;

#line 1288 "../../src/print.c"
case 9 : 
#line 1289 "../../src/print.c"
puttok ( (unsigned char )9 ) ;
_expr_print ( _au0_this -> _expr__O3.__C3_e1 ) ;
break ;

#line 1293 "../../src/print.c"
case 113 : 
#line 1294 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf (
#line 1294 "../../src/print.c"
((unsigned int )'(' ), out_file ) ;
if (_au0_this -> _expr__O5.__C5_tp2 -> _node_base != 38 ){ 
#line 1296 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned
#line 1296 "../../src/print.c"
int )'(' ))))): _flsbuf ( ((unsigned int )'(' ), out_file ) ;
{ bit _au3_oc ;

#line 1297 "../../src/print.c"
_au3_oc = Cast ;
Cast = 1 ;
_type_print ( _au0_this -> _expr__O5.__C5_tp2 ) ;
Cast = _au3_oc ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
#line 1301 "../../src/print.c"
)')' ), out_file ) ;
}
}

#line 1303 "../../src/print.c"
if (_au0_this -> _expr__O3.__C3_e1 )Eprint ( _au0_this -> _expr__O3.__C3_e1 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
#line 1304 "../../src/print.c"
)')' ), out_file ) ;
break ;

#line 1307 "../../src/print.c"
case 82 : 
#line 1308 "../../src/print.c"
case 83 : 
#line 1309 "../../src/print.c"
case 84 : 
#line 1310 "../../src/print.c"
case 80 : 
#line 1311 "../../src/print.c"
if (_au0_this -> _expr__O3.__C3_string )( fputs ( (char *)_au0_this ->
#line 1311 "../../src/print.c"
_expr__O3.__C3_string , out_file ) , (((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )' ' ))))):
#line 1311 "../../src/print.c"
_flsbuf ( ((unsigned int )' ' ), out_file ) )) ;
break ;

#line 1314 "../../src/print.c"
case 81 : 
#line 1315 "../../src/print.c"
fprintf ( out_file , (char *)"\"%s\"", _au0_this -> _expr__O3.__C3_string ) ;
break ;

#line 1318 "../../src/print.c"
case 34 : 
#line 1319 "../../src/print.c"
case 86 : 
#line 1320 "../../src/print.c"
fputs ( (char *)"0 ", out_file ) ;
break ;

#line 1323 "../../src/print.c"
case 150 : 
#line 1324 "../../src/print.c"
fprintf ( out_file , (char *)"%d", _au0_this -> _expr__O3.__C3_i1 ) ;
break ;

#line 1327 "../../src/print.c"
case 165 : 
#line 1328 "../../src/print.c"
if (_au0_this -> _expr__O4.__C4_string2 )
#line 1329 "../../src/print.c"
fprintf ( out_file , (char *)" %s_%s", _au0_this -> _expr__O3.__C3_string , _au0_this -> _expr__O4.__C4_string2 ) ;
else 
#line 1331 "../../src/print.c"
fprintf ( out_file , (char *)" %s", _au0_this -> _expr__O3.__C3_string ) ;
break ;

#line 1334 "../../src/print.c"
case 144 : 
#line 1335 "../../src/print.c"
break ;

#line 1337 "../../src/print.c"
case 146 : 
#line 1338 "../../src/print.c"
case 109 : 
#line 1339 "../../src/print.c"
{ Pname _au3_fn ;
Pname _au3_at ;

#line 1339 "../../src/print.c"
_au3_fn = _au0_this -> _expr__O5.__C5_fct_name ;

#line 1341 "../../src/print.c"
if (_au3_fn ){ 
#line 1342 "../../src/print.c"
Pfct _au4_f ;

#line 1342 "../../src/print.c"
_au4_f = (((struct fct *)_au3_fn -> _expr__O2.__C2_tp ));

#line 1344 "../../src/print.c"
if (_au4_f -> _node_base == 76 ){ 
#line 1345 "../../src/print.c"
Pgen _au5_g ;

#line 1345 "../../src/print.c"
_au5_g = (((struct gen *)_au4_f ));
_au0_this -> _expr__O5.__C5_fct_name = (_au3_fn = _au5_g -> _gen_fct_list -> _name_list_f );
_au4_f = (((struct fct *)_au3_fn -> _expr__O2.__C2_tp ));
}
_name_print ( _au3_fn ) ;
_au3_at = (_au4_f -> _fct_f_this ? _au4_f -> _fct_f_this : (_au4_f -> _fct_f_result ? _au4_f -> _fct_f_result : _au4_f -> _fct_argtype ));
}
else { 
#line 1353 "../../src/print.c"
Pfct _au4_f ;

#line 1353 "../../src/print.c"
_au4_f = (((struct fct *)_au0_this -> _expr__O3.__C3_e1 -> _expr__O2.__C2_tp ));

#line 1355 "../../src/print.c"
if (_au4_f ){ 
#line 1356 "../../src/print.c"
while (_au4_f -> _node_base == 97 )_au4_f = (((struct fct *)(((struct basetype *)_au4_f ))-> _basetype_b_name -> _expr__O2.__C2_tp ));
if (_au4_f -> _node_base == 125 ){ 
#line 1358 "../../src/print.c"
fputs ( (char *)"(*", out_file ) ;
_expr_print ( _au0_this -> _expr__O3.__C3_e1 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
#line 1360 "../../src/print.c"
)')' ), out_file ) ;
_au4_f = (((struct fct *)(((struct ptr *)_au4_f ))-> _pvtyp_typ ));
while (_au4_f -> _node_base == 97 )_au4_f = (((struct fct *)(((struct basetype *)_au4_f ))-> _basetype_b_name -> _expr__O2.__C2_tp ));
}
else 
#line 1365 "../../src/print.c"
if (_au0_this -> _expr__O3.__C3_e1 )Eprint ( _au0_this -> _expr__O3.__C3_e1 ) ;

#line 1368 "../../src/print.c"
_au3_at = (_au4_f -> _fct_f_result ? _au4_f -> _fct_f_result : _au4_f -> _fct_argtype );
}
else 
#line 1371 "../../src/print.c"
{ 
#line 1373 "../../src/print.c"
_au3_at = ((_au0_this -> _expr__O3.__C3_e1 -> _node_base == 68 )? (((struct name *)_au0_this -> _expr__O3.__C3_e1 -> _expr__O3.__C3_e1 -> _expr__O5.__C5_tp2 )): (((struct name *)_au0_this ->
#line 1373 "../../src/print.c"
_expr__O3.__C3_e1 -> _expr__O5.__C5_tp2 )));

#line 1375 "../../src/print.c"
if (_au0_this -> _expr__O3.__C3_e1 )Eprint ( _au0_this -> _expr__O3.__C3_e1 ) ;
}
}

#line 1379 "../../src/print.c"
puttok ( (unsigned char )40 ) ;
if (_au0_this -> _expr__O4.__C4_e2 ){ 
#line 1381 "../../src/print.c"
if (_au3_at ){ 
#line 1382 "../../src/print.c"
Pexpr _au5_e ;

#line 1382 "../../src/print.c"
_au5_e = _au0_this -> _expr__O4.__C4_e2 ;
while (_au3_at ){ 
#line 1384 "../../src/print.c"
Pexpr _au6_ex ;
Ptype _au6_t ;

#line 1385 "../../src/print.c"
_au6_t = _au3_at -> _expr__O2.__C2_tp ;

#line 1387 "../../src/print.c"
if (_au5_e == 0 ){ 
#line 1678 "../../src/print.c"
struct ea _au0__V29 ;

#line 1387 "../../src/print.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"A missing for %s()", (struct ea *)( ( ((& _au0__V29 )-> _ea__O1.__C1_p = ((char *)(_au3_fn ? _au3_fn ->
#line 1387 "../../src/print.c"
_expr__O3.__C3_string : "??"))), (((& _au0__V29 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au5_e -> _node_base == 140 ){ 
#line 1389 "../../src/print.c"
_au6_ex = _au5_e -> _expr__O3.__C3_e1 ;
_au5_e = _au5_e -> _expr__O4.__C4_e2 ;
}
else 
#line 1393 "../../src/print.c"
_au6_ex = _au5_e ;

#line 1395 "../../src/print.c"
if (_au6_ex == 0 ){ 
#line 1678 "../../src/print.c"
struct ea _au0__V30 ;

#line 1395 "../../src/print.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"A ofT%t missing", (struct ea *)( ( ((& _au0__V30 )-> _ea__O1.__C1_p = ((char *)_au6_t )), (((&
#line 1395 "../../src/print.c"
_au0__V30 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (((((_au6_t != _au6_ex -> _expr__O2.__C2_tp )&& _au6_ex -> _expr__O2.__C2_tp )&& _type_check ( _au6_t , _au6_ex -> _expr__O2.__C2_tp , (unsigned char )0 )
#line 1396 "../../src/print.c"
)&& (_type_is_cl_obj ( _au6_t ) == 0 ))&& (eobj == 0 ))
#line 1400 "../../src/print.c"
{ 
#line 1401 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++
#line 1401 "../../src/print.c"
))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int )'(' ), out_file ) ;
{ bit _au7_oc ;

#line 1402 "../../src/print.c"
_au7_oc = Cast ;
Cast = 1 ;
_type_print ( _au6_t ) ;
Cast = _au7_oc ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
#line 1406 "../../src/print.c"
)')' ), out_file ) ;

#line 1415 "../../src/print.c"
if (_au6_ex )Eprint ( _au6_ex ) ;
}
}
else _expr_print ( _au6_ex ) ;
_au3_at = _au3_at -> _name_n_list ;
if (_au3_at )puttok ( (unsigned char )71 ) ;
}
if (_au5_e ){ 
#line 1423 "../../src/print.c"
puttok ( (unsigned char )71 ) ;
_expr_print ( _au5_e ) ;
}
}
else 
#line 1428 "../../src/print.c"
_expr_print ( _au0_this -> _expr__O4.__C4_e2 ) ;
}
puttok ( (unsigned char )41 ) ;
break ;
}

#line 1434 "../../src/print.c"
case 70 : 
#line 1435 "../../src/print.c"
if ((_au0_this -> _expr__O3.__C3_e1 -> _node_base == 169 )&& ((((struct name *)_au0_this -> _expr__O3.__C3_e1 ))-> _name_n_assigned_to == 111 )){ 
#line 1437 "../../src/print.c"
Pname _au3_n ;
int _au3_argno ;
Pin _au3_il ;

#line 1437 "../../src/print.c"
_au3_n = (((struct name *)_au0_this -> _expr__O3.__C3_e1 ));
_au3_argno = _au3_n -> _name_n_val ;

#line 1440 "../../src/print.c"
for(_au3_il = curr_icall ;_au3_il ;_au3_il = _au3_il -> _iline_i_next ) 
#line 1441 "../../src/print.c"
if (_au3_il -> _iline_i_table == _au3_n -> _expr__O5.__C5_n_table )goto akk ;
goto bkk ;
akk :
#line 1444 "../../src/print.c"
if ((_au3_il -> _iline_local [_au3_argno ])== 0 ){ 
#line 1445 "../../src/print.c"
_expr_print ( _au0_this -> _expr__O4.__C4_e2 ) ;
break ;
}
}
case 62 : 
#line 1450 "../../src/print.c"
case 63 : 
#line 1451 "../../src/print.c"
case 60 : 
#line 1452 "../../src/print.c"
case 61 : 
#line 1453 "../../src/print.c"
case 59 : 
#line 1454 "../../src/print.c"
case 58 : 
#line 1455 "../../src/print.c"
bkk :
#line 1456 "../../src/print.c"
if (_au0_this ->
#line 1456 "../../src/print.c"
_expr__O3.__C3_e1 )Eprint ( _au0_this -> _expr__O3.__C3_e1 ) ;
puttok ( _au0_this -> _node_base ) ;

#line 1459 "../../src/print.c"
if ((_au0_this -> _expr__O3.__C3_e1 -> _expr__O2.__C2_tp != _au0_this -> _expr__O4.__C4_e2 -> _expr__O2.__C2_tp )&& (_au0_this -> _expr__O4.__C4_e2 -> _node_base != 86 )){ 
#line 1461 "../../src/print.c"
Ptype _au3_t1 ;

#line 1461 "../../src/print.c"
_au3_t1 = _au0_this -> _expr__O3.__C3_e1 -> _expr__O2.__C2_tp ;
cmp :
#line 1463 "../../src/print.c"
switch (_au3_t1 -> _node_base ){ 
#line 1464 "../../src/print.c"
default : 
#line 1465 "../../src/print.c"
break ;
case 97 : 
#line 1467 "../../src/print.c"
_au3_t1 = (((struct basetype *)_au3_t1 ))-> _basetype_b_name -> _expr__O2.__C2_tp ;

#line 1467 "../../src/print.c"
goto cmp ;
case 125 : 
#line 1469 "../../src/print.c"
case 158 : 
#line 1470 "../../src/print.c"
case 110 : 
#line 1471 "../../src/print.c"
if ((_au0_this -> _expr__O4.__C4_e2 -> _expr__O2.__C2_tp == 0 )|| (((((struct ptr *)_au3_t1 ))-> _pvtyp_typ !=
#line 1471 "../../src/print.c"
(((struct ptr *)_au0_this -> _expr__O4.__C4_e2 -> _expr__O2.__C2_tp ))-> _pvtyp_typ )&& _type_check ( _au3_t1 , _au0_this -> _expr__O4.__C4_e2 -> _expr__O2.__C2_tp , (unsigned char )0 ) ))
#line 1473 "../../src/print.c"
{
#line 1473 "../../src/print.c"

#line 1474 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int
#line 1474 "../../src/print.c"
)'(' ), out_file ) ;
{ bit _au5_oc ;

#line 1475 "../../src/print.c"
_au5_oc = Cast ;
Cast = 1 ;
_type_print ( _au0_this -> _expr__O3.__C3_e1 -> _expr__O2.__C2_tp ) ;
Cast = _au5_oc ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
#line 1479 "../../src/print.c"
)')' ), out_file ) ;
}
}
}
}
if (_au0_this -> _expr__O4.__C4_e2 )Eprint ( _au0_this -> _expr__O4.__C4_e2 ) ;
break ;

#line 1487 "../../src/print.c"
case 111 : 
#line 1488 "../../src/print.c"
if (_au0_this -> _expr__O4.__C4_e2 ){ 
#line 1489 "../../src/print.c"
if (_au0_this -> _expr__O3.__C3_e1 )Eprint ( _au0_this -> _expr__O3.__C3_e1 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'[' ))))): _flsbuf ( ((unsigned int
#line 1490 "../../src/print.c"
)'[' ), out_file ) ;
_expr_print ( _au0_this -> _expr__O4.__C4_e2 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )']' ))))): _flsbuf ( ((unsigned int
#line 1492 "../../src/print.c"
)']' ), out_file ) ;
}
else { 
#line 1495 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'*' ))))): _flsbuf (
#line 1495 "../../src/print.c"
((unsigned int )'*' ), out_file ) ;
if (_au0_this -> _expr__O3.__C3_e1 )Eprint ( _au0_this -> _expr__O3.__C3_e1 ) ;
}
break ;

#line 1500 "../../src/print.c"
case 124 : 
#line 1501 "../../src/print.c"
puttok ( (unsigned char )73 ) ;
if (_au0_this -> _expr__O3.__C3_e1 )_expr_print ( _au0_this -> _expr__O3.__C3_e1 ) ;
puttok ( (unsigned char )74 ) ;
break ;

#line 1506 "../../src/print.c"
case 140 : 
#line 1507 "../../src/print.c"
{ Pexpr _au3_e ;

#line 1507 "../../src/print.c"
_au3_e = _au0_this ;
for(;;) { 
#line 1509 "../../src/print.c"
if (_au3_e -> _node_base == 140 ){ 
#line 1510 "../../src/print.c"
_expr_print ( _au3_e -> _expr__O3.__C3_e1 ) ;
if (_au3_e = _au3_e -> _expr__O4.__C4_e2 )
#line 1512 "../../src/print.c"
puttok ( (unsigned char )71 ) ;
else 
#line 1514 "../../src/print.c"
return ;
}
else { 
#line 1517 "../../src/print.c"
_expr_print ( _au3_e ) ;
return ;
}
}
}

#line 1523 "../../src/print.c"
case 68 : 
#line 1524 "../../src/print.c"
{ 
#line 1525 "../../src/print.c"
extern bit binary_val ;
Neval = 0 ;
binary_val = 1 ;
{ int _au3_i ;

#line 1528 "../../src/print.c"
_au3_i = _expr_eval ( _au0_this -> _expr__O5.__C5_cond ) ;
binary_val = 0 ;
if (Neval == 0 )
#line 1531 "../../src/print.c"
_expr_print ( _au3_i ? _au0_this -> _expr__O3.__C3_e1 : _au0_this -> _expr__O4.__C4_e2 ) ;
else { 
#line 1533 "../../src/print.c"
if (_au0_this -> _expr__O5.__C5_cond )Eprint ( _au0_this -> _expr__O5.__C5_cond ) ;
puttok ( (unsigned char )68 ) ;
if (_au0_this -> _expr__O3.__C3_e1 )Eprint ( _au0_this -> _expr__O3.__C3_e1 ) ;
puttok ( (unsigned char )69 ) ;
if (_au0_this -> _expr__O4.__C4_e2 )Eprint ( _au0_this -> _expr__O4.__C4_e2 ) ;
}
break ;
}
}
case 71 : 
#line 1543 "../../src/print.c"
case 147 : 
#line 1544 "../../src/print.c"
puttok ( (unsigned char )40 ) ;

#line 1546 "../../src/print.c"
switch (_au0_this -> _expr__O3.__C3_e1 -> _node_base ){ 
#line 1547 "../../src/print.c"
case 86 : 
#line 1548 "../../src/print.c"
case 150 : 
#line 1549 "../../src/print.c"
case 82 : 
#line 1550 "../../src/print.c"
case 85 : 
#line 1551 "../../src/print.c"
case 45 :
#line 1551 "../../src/print.c"

#line 1552 "../../src/print.c"
case 44 : 
#line 1553 "../../src/print.c"
case 83 : 
#line 1554 "../../src/print.c"
case 151 : 
#line 1555 "../../src/print.c"
case 81 : 
#line 1556 "../../src/print.c"
goto le2 ;
default : 
#line 1558 "../../src/print.c"
{ int _au4_oo ;

#line 1558 "../../src/print.c"
_au4_oo = addrof_cm ;
addrof_cm = 0 ;
if (_au0_this -> _expr__O3.__C3_e1 )Eprint ( _au0_this -> _expr__O3.__C3_e1 ) ;
addrof_cm = _au4_oo ;
}
puttok ( (unsigned char )71 ) ;
le2 :
#line 1565 "../../src/print.c"
if (addrof_cm ){ 
#line 1566 "../../src/print.c"
switch (_au0_this -> _expr__O4.__C4_e2 -> _node_base ){ 
#line 1567 "../../src/print.c"
case 113 : 
#line 1568 "../../src/print.c"
switch (_au0_this -> _expr__O4.__C4_e2 -> _expr__O4.__C4_e2 -> _node_base ){ 
#line 1569 "../../src/print.c"
case
#line 1569 "../../src/print.c"
71 : 
#line 1570 "../../src/print.c"
case 147 : 
#line 1571 "../../src/print.c"
case 168 : goto ec ;
}
case 85 : 
#line 1574 "../../src/print.c"
case 45 : 
#line 1575 "../../src/print.c"
case 111 : 
#line 1576 "../../src/print.c"
case 44 : 
#line 1577 "../../src/print.c"
case 169 : 
#line 1578 "../../src/print.c"
puttok ( (unsigned char )112 )
#line 1578 "../../src/print.c"
;
addrof_cm -- ;
if (_au0_this -> _expr__O4.__C4_e2 )Eprint ( _au0_this -> _expr__O4.__C4_e2 ) ;
addrof_cm ++ ;
break ;
case 168 : 
#line 1584 "../../src/print.c"
case 109 : 
#line 1585 "../../src/print.c"
case 71 : 
#line 1586 "../../src/print.c"
case 147 : 
#line 1587 "../../src/print.c"
ec :
#line 1588 "../../src/print.c"
if (_au0_this -> _expr__O4.__C4_e2 )Eprint ( _au0_this -> _expr__O4.__C4_e2 ) ;
#line 1588 "../../src/print.c"

#line 1589 "../../src/print.c"
break ;
case 146 : 
#line 1592 "../../src/print.c"
if (_au0_this -> _expr__O4.__C4_e2 -> _expr__O5.__C5_fct_name && (_au0_this -> _expr__O4.__C4_e2 -> _expr__O5.__C5_fct_name -> _name_n_oper == 161 ))
#line 1593 "../../src/print.c"
{ 
#line 1594 "../../src/print.c"
addrof_cm -- ;
if (_au0_this -> _expr__O4.__C4_e2 )Eprint ( _au0_this -> _expr__O4.__C4_e2 ) ;
addrof_cm ++ ;
break ;
}
default : 
#line 1600 "../../src/print.c"
{ 
#line 1678 "../../src/print.c"
struct ea _au0__V31 ;

#line 1600 "../../src/print.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"& inlineF call (%k)", (struct ea *)( ( ((& _au0__V31 )-> _ea__O1.__C1_i = ((int )_au0_this -> _expr__O4.__C4_e2 ->
#line 1600 "../../src/print.c"
_node_base )), (((& _au0__V31 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
else 
#line 1605 "../../src/print.c"
if (_au0_this -> _expr__O4.__C4_e2 )Eprint ( _au0_this -> _expr__O4.__C4_e2 ) ;
puttok ( (unsigned char )41 ) ;
}
break ;

#line 1610 "../../src/print.c"
case 107 : 
#line 1611 "../../src/print.c"
case 46 : 
#line 1612 "../../src/print.c"
case 47 : 
#line 1613 "../../src/print.c"
puttok ( _au0_this -> _node_base ) ;
if (_au0_this -> _expr__O4.__C4_e2 )Eprint ( _au0_this -> _expr__O4.__C4_e2 ) ;
break ;
case 112 : 
#line 1617 "../../src/print.c"
case 145 : 
#line 1618 "../../src/print.c"
switch (_au0_this -> _expr__O4.__C4_e2 -> _node_base ){ 
#line 1619 "../../src/print.c"
case 111 : 
#line 1620 "../../src/print.c"
if (_au0_this -> _expr__O4.__C4_e2 -> _expr__O4.__C4_e2 ==
#line 1620 "../../src/print.c"
0 ){ 
#line 1621 "../../src/print.c"
_expr_print ( _au0_this -> _expr__O4.__C4_e2 -> _expr__O3.__C3_e1 ) ;
return ;
}
break ;
case 168 : 
#line 1626 "../../src/print.c"
addrof_cm ++ ;
if (_au0_this -> _expr__O4.__C4_e2 )Eprint ( _au0_this -> _expr__O4.__C4_e2 ) ;
addrof_cm -- ;
return ;
}

#line 1633 "../../src/print.c"
if ((_au0_this -> _expr__O4.__C4_e2 -> _expr__O2.__C2_tp == 0 )|| (_au0_this -> _expr__O4.__C4_e2 -> _expr__O2.__C2_tp -> _node_base != 108 ))puttok ( (unsigned char )112 ) ;
#line 1633 "../../src/print.c"

#line 1635 "../../src/print.c"
if (_au0_this -> _expr__O4.__C4_e2 )Eprint ( _au0_this -> _expr__O4.__C4_e2 ) ;
break ;

#line 1638 "../../src/print.c"
case 54 : 
#line 1639 "../../src/print.c"
case 55 : 
#line 1640 "../../src/print.c"
case 50 : 
#line 1641 "../../src/print.c"
case 51 : 
#line 1642 "../../src/print.c"
case 53 : 
#line 1643 "../../src/print.c"
case 56 : 
#line 1644 "../../src/print.c"
case 57 :
#line 1644 "../../src/print.c"

#line 1652 "../../src/print.c"
case 52 : 
#line 1653 "../../src/print.c"
case 65 : 
#line 1654 "../../src/print.c"
case 64 : 
#line 1655 "../../src/print.c"
case 66 : 
#line 1656 "../../src/print.c"
case 67 : 
#line 1658 "../../src/print.c"
case 132 : 
#line 1659 "../../src/print.c"
case 133 :
#line 1659 "../../src/print.c"

#line 1660 "../../src/print.c"
case 131 : 
#line 1661 "../../src/print.c"
case 126 : 
#line 1662 "../../src/print.c"
case 127 : 
#line 1663 "../../src/print.c"
case 128 : 
#line 1664 "../../src/print.c"
case 130 : 
#line 1665 "../../src/print.c"
case 129 : 
#line 1666 "../../src/print.c"
case 134 :
#line 1666 "../../src/print.c"

#line 1667 "../../src/print.c"
case 135 : 
#line 1668 "../../src/print.c"
case 49 : 
#line 1669 "../../src/print.c"
case 48 : 
#line 1670 "../../src/print.c"
if (_au0_this -> _expr__O3.__C3_e1 )Eprint ( _au0_this -> _expr__O3.__C3_e1 ) ;
puttok ( _au0_this -> _node_base ) ;
if (_au0_this -> _expr__O4.__C4_e2 )Eprint ( _au0_this -> _expr__O4.__C4_e2 ) ;
break ;

#line 1675 "../../src/print.c"
default : 
#line 1676 "../../src/print.c"
{ 
#line 1678 "../../src/print.c"
struct ea _au0__V32 ;

#line 1678 "../../src/print.c"
struct ea _au0__V33 ;

#line 1676 "../../src/print.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"%p->E::print%k", (struct ea *)( ( ((& _au0__V32 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((&
#line 1676 "../../src/print.c"
_au0__V32 )))) ) , (struct ea *)( ( ((& _au0__V33 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )), (((& _au0__V33 ))))
#line 1676 "../../src/print.c"
) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
;
Pexpr aval (_au0_a )Pname _au0_a ;
{ 
#line 1682 "../../src/print.c"
int _au1_argno ;
Pin _au1_il ;

#line 1682 "../../src/print.c"
_au1_argno = _au0_a -> _name_n_val ;

#line 1684 "../../src/print.c"
for(_au1_il = curr_icall ;_au1_il ;_au1_il = _au1_il -> _iline_i_next ) 
#line 1685 "../../src/print.c"
if (_au1_il -> _iline_i_table == _au0_a -> _expr__O5.__C5_n_table )goto aok ;
return (struct expr *)0 ;
aok :
#line 1688 "../../src/print.c"
{ Pexpr _au1_aa ;

#line 1688 "../../src/print.c"
_au1_aa = (_au1_il -> _iline_arg [_au1_argno ]);
ll :
#line 1690 "../../src/print.c"
switch (_au1_aa -> _node_base ){ 
#line 1691 "../../src/print.c"
case 113 : _au1_aa = _au1_aa -> _expr__O3.__C3_e1 ;

#line 1691 "../../src/print.c"
goto ll ;
case 169 : return aval ( ((struct name *)_au1_aa )) ;
default : return _au1_aa ;
}
}
}
;

#line 1699 "../../src/print.c"
char _stmt_print (_au0_this )
#line 650 "../../src/cfront.h"
struct stmt *_au0_this ;

#line 1700 "../../src/print.c"
{ 
#line 1702 "../../src/print.c"
if (_au0_this -> _stmt_where . _loc_line != last_line . _loc_line )
#line 1703 "../../src/print.c"
if (last_ll = _au0_this -> _stmt_where . _loc_line )
#line 1704 "../../src/print.c"
_loc_putline ( & _au0_this -> _stmt_where )
#line 1704 "../../src/print.c"
;
else 
#line 1706 "../../src/print.c"
_loc_putline ( & last_line ) ;

#line 1708 "../../src/print.c"
if (_au0_this -> _stmt_memtbl && (_au0_this -> _node_base != 116 )){ 
#line 1709 "../../src/print.c"
puttok ( (unsigned char )73 ) ;
{ Ptable _au2_tbl ;

#line 1712 "../../src/print.c"
int _au2_i ;
int _au2_bl ;
Pname _au2_n ;

#line 1710 "../../src/print.c"
_au2_tbl = _au0_this -> _stmt_memtbl ;
_au0_this -> _stmt_memtbl = 0 ;
;

#line 1712 "../../src/print.c"
_au2_bl = 1 ;

#line 1714 "../../src/print.c"
for(_au2_n = _table_get_mem ( _au2_tbl , _au2_i = 1 ) ;_au2_n ;_au2_n = _table_get_mem ( _au2_tbl , ++ _au2_i ) ) { 
#line 1715 "../../src/print.c"
if (_au2_n ->
#line 1715 "../../src/print.c"
_expr__O2.__C2_tp == (struct type *)any_type )continue ;

#line 1717 "../../src/print.c"
{ char *_au3_s ;

#line 1722 "../../src/print.c"
Pname _au3_cn ;

#line 1717 "../../src/print.c"
_au3_s = _au2_n -> _expr__O3.__C3_string ;
if (((_au3_s [0 ])!= '_' )|| ((_au3_s [1 ])!= 'X' )){ 
#line 1719 "../../src/print.c"
_name_dcl_print ( _au2_n , (unsigned char )0 ) ;
_au2_bl = 0 ;
}
;
if ((_au2_bl && (_au3_cn = _type_is_cl_obj ( _au2_n -> _expr__O2.__C2_tp ) ))&& ( _table_look ( (((struct classdef *)_au3_cn -> _expr__O2.__C2_tp ))-> _classdef_memtbl , "_dtor",
#line 1723 "../../src/print.c"
(unsigned char )0 ) ) )
#line 1725 "../../src/print.c"
_au2_bl = 0 ;
}
}
if (_au2_bl ){ 
#line 1729 "../../src/print.c"
Pstmt _au3_sl ;

#line 1729 "../../src/print.c"
_au3_sl = _au0_this -> _stmt_s_list ;
_au0_this -> _stmt_s_list = 0 ;
_stmt_print ( _au0_this ) ;
_au0_this -> _stmt_memtbl = _au2_tbl ;
puttok ( (unsigned char )74 ) ;
if (_au3_sl ){ 
#line 1735 "../../src/print.c"
_au0_this -> _stmt_s_list = _au3_sl ;
_stmt_print ( _au3_sl ) ;
}
}
else { 
#line 1740 "../../src/print.c"
_stmt_print ( _au0_this ) ;
_au0_this -> _stmt_memtbl = _au2_tbl ;
puttok ( (unsigned char )74 ) ;
}
return ;
}
}
switch (_au0_this -> _node_base ){ 
#line 1748 "../../src/print.c"
default : 
#line 1749 "../../src/print.c"
{ 
#line 1970 "../../src/print.c"
struct ea _au0__V34 ;

#line 1749 "../../src/print.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"S::print(base=%k)", (struct ea *)( ( ((& _au0__V34 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )),
#line 1749 "../../src/print.c"
(((& _au0__V34 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;

#line 1751 "../../src/print.c"
case 1 : 
#line 1752 "../../src/print.c"
fprintf ( out_file , (char *)"asm(\"%s\");\n", ((char *)_au0_this -> _stmt__O8.__C8_e )) ;
break ;

#line 1755 "../../src/print.c"
case 118 : 
#line 1756 "../../src/print.c"
_name_dcl_print ( _au0_this -> _stmt__O7.__C7_d , (unsigned char )72 ) ;
break ;

#line 1759 "../../src/print.c"
case 3 : 
#line 1760 "../../src/print.c"
case 7 : 
#line 1761 "../../src/print.c"
puttok ( _au0_this -> _node_base ) ;
puttok ( (unsigned char )72 ) ;
break ;

#line 1765 "../../src/print.c"
case 8 : 
#line 1766 "../../src/print.c"
puttok ( _au0_this -> _node_base ) ;
puttok ( (unsigned char )69 ) ;
_stmt_print ( _au0_this -> _stmt_s ) ;
break ;

#line 1771 "../../src/print.c"
case 72 : 
#line 1773 "../../src/print.c"
if (_au0_this -> _stmt__O8.__C8_e ){ 
#line 1774 "../../src/print.c"
_expr_print ( _au0_this -> _stmt__O8.__C8_e ) ;
if ((_au0_this -> _stmt__O8.__C8_e -> _node_base == 168 )&& _au0_this -> _stmt__O8.__C8_e -> _expr__O4.__C4_e2 )break ;
}
puttok ( (unsigned char )72 ) ;
break ;

#line 1780 "../../src/print.c"
case 39 : 
#line 1781 "../../src/print.c"
puttok ( (unsigned char )39 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int
#line 1782 "../../src/print.c"
)'(' ), out_file ) ;

#line 1782 "../../src/print.c"
_expr_print ( _au0_this -> _stmt__O8.__C8_e ) ;

#line 1782 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
#line 1782 "../../src/print.c"
)')' ), out_file ) ;
if (_au0_this -> _stmt_s -> _stmt_s_list ){ 
#line 1784 "../../src/print.c"
puttok ( (unsigned char )73 ) ;
_stmt_print ( _au0_this -> _stmt_s ) ;
puttok ( (unsigned char )74 ) ;
}
else 
#line 1789 "../../src/print.c"
_stmt_print ( _au0_this -> _stmt_s ) ;
break ;

#line 1792 "../../src/print.c"
case 10 : 
#line 1793 "../../src/print.c"
puttok ( (unsigned char )10 ) ;
_stmt_print ( _au0_this -> _stmt_s ) ;
puttok ( (unsigned char )39 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int
#line 1796 "../../src/print.c"
)'(' ), out_file ) ;

#line 1796 "../../src/print.c"
_expr_print ( _au0_this -> _stmt__O8.__C8_e ) ;

#line 1796 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
#line 1796 "../../src/print.c"
)')' ), out_file ) ;
puttok ( (unsigned char )72 ) ;
break ;

#line 1800 "../../src/print.c"
case 33 : 
#line 1801 "../../src/print.c"
puttok ( (unsigned char )33 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int
#line 1802 "../../src/print.c"
)'(' ), out_file ) ;

#line 1802 "../../src/print.c"
_expr_print ( _au0_this -> _stmt__O8.__C8_e ) ;

#line 1802 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
#line 1802 "../../src/print.c"
)')' ), out_file ) ;
_stmt_print ( _au0_this -> _stmt_s ) ;
break ;

#line 1806 "../../src/print.c"
case 28 : 
#line 1815 "../../src/print.c"
{ 
#line 1816 "../../src/print.c"
puttok ( (unsigned char )28 ) ;
if (_au0_this -> _stmt__O8.__C8_e ){ 
#line 1818 "../../src/print.c"
if (_au0_this -> _stmt__O7.__C7_ret_tp && (_au0_this -> _stmt__O7.__C7_ret_tp != _au0_this -> _stmt__O8.__C8_e -> _expr__O2.__C2_tp )){ 
#line 1819 "../../src/print.c"
Ptype _au5_tt ;

#line 1819 "../../src/print.c"
_au5_tt = _au0_this -> _stmt__O7.__C7_ret_tp ;
gook :
#line 1821 "../../src/print.c"
switch (_au5_tt -> _node_base ){ 
#line 1822 "../../src/print.c"
case 97 : 
#line 1823 "../../src/print.c"
_au5_tt = (((struct basetype *)_au5_tt ))-> _basetype_b_name -> _expr__O2.__C2_tp ;
goto gook ;
case 119 : 
#line 1826 "../../src/print.c"
break ;
case 158 : 
#line 1828 "../../src/print.c"
case 125 : 
#line 1829 "../../src/print.c"
if ((((struct ptr *)_au5_tt ))-> _pvtyp_typ == (((struct ptr *)_au0_this -> _stmt__O8.__C8_e -> _expr__O2.__C2_tp ))-> _pvtyp_typ )break ;
#line 1829 "../../src/print.c"

#line 1830 "../../src/print.c"
default : 
#line 1831 "../../src/print.c"
if ((_au0_this -> _stmt__O8.__C8_e -> _expr__O2.__C2_tp == 0 )|| _type_check ( _au0_this -> _stmt__O7.__C7_ret_tp , _au0_this -> _stmt__O8.__C8_e -> _expr__O2.__C2_tp , (unsigned
#line 1831 "../../src/print.c"
char )0 ) ){ 
#line 1832 "../../src/print.c"
int _au7_oc ;

#line 1832 "../../src/print.c"
_au7_oc = Cast ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int
#line 1833 "../../src/print.c"
)'(' ), out_file ) ;
Cast = 1 ;
_type_print ( _au0_this -> _stmt__O7.__C7_ret_tp ) ;
Cast = _au7_oc ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
#line 1837 "../../src/print.c"
)')' ), out_file ) ;
}
}
}
if (_au0_this -> _stmt__O8.__C8_e )Eprint ( _au0_this -> _stmt__O8.__C8_e ) ;
}
puttok ( (unsigned char )72 ) ;
}
while (_au0_this -> _stmt_s_list && (_au0_this -> _stmt_s_list -> _node_base == 72 ))_au0_this -> _stmt_s_list = _au0_this -> _stmt_s_list -> _stmt_s_list ;
break ;

#line 1848 "../../src/print.c"
case 4 : 
#line 1849 "../../src/print.c"
puttok ( (unsigned char )4 ) ;
if (_au0_this -> _stmt__O8.__C8_e )Eprint ( _au0_this -> _stmt__O8.__C8_e ) ;
puttok ( (unsigned char )69 ) ;
_stmt_print ( _au0_this -> _stmt_s ) ;
break ;

#line 1855 "../../src/print.c"
case 19 : 
#line 1856 "../../src/print.c"
puttok ( (unsigned char )19 ) ;
_name_print ( _au0_this -> _stmt__O7.__C7_d ) ;
puttok ( (unsigned char )72 ) ;
break ;

#line 1861 "../../src/print.c"
case 115 : 
#line 1862 "../../src/print.c"
_name_print ( _au0_this -> _stmt__O7.__C7_d ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )':' ))))): _flsbuf ( ((unsigned int
#line 1863 "../../src/print.c"
)':' ), out_file ) ;
_stmt_print ( _au0_this -> _stmt_s ) ;
break ;

#line 1867 "../../src/print.c"
case 20 : 
#line 1868 "../../src/print.c"
{ int _au3_val ;

#line 1868 "../../src/print.c"
_au3_val = 68 ;
if (_au0_this -> _stmt__O8.__C8_e -> _node_base == 169 ){ 
#line 1870 "../../src/print.c"
Pname _au4_a ;
Pexpr _au4_arg ;

#line 1870 "../../src/print.c"
_au4_a = (((struct name *)_au0_this -> _stmt__O8.__C8_e ));
_au4_arg = aval ( _au4_a ) ;

#line 1873 "../../src/print.c"
if (_au4_arg )
#line 1874 "../../src/print.c"
switch (_au4_arg -> _node_base ){ 
#line 1875 "../../src/print.c"
case 86 : _au3_val = 0 ;

#line 1875 "../../src/print.c"
break ;
case 112 : 
#line 1877 "../../src/print.c"
case 145 : _au3_val = 1 ;

#line 1877 "../../src/print.c"
break ;
case 150 : _au3_val = (_au4_arg -> _expr__O3.__C3_i1 != 0 );
}
}

#line 1882 "../../src/print.c"
switch (_au3_val ){ 
#line 1883 "../../src/print.c"
case 1 : 
#line 1884 "../../src/print.c"
_stmt_print ( _au0_this -> _stmt_s ) ;
break ;
case 0 : 
#line 1887 "../../src/print.c"
if (_au0_this -> _stmt__O9.__C9_else_stmt )
#line 1888 "../../src/print.c"
_stmt_print ( _au0_this -> _stmt__O9.__C9_else_stmt ) ;
else 
#line 1890 "../../src/print.c"
puttok ( (unsigned char )72 ) ;
break ;
default : 
#line 1893 "../../src/print.c"
puttok ( (unsigned char )20 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int
#line 1894 "../../src/print.c"
)'(' ), out_file ) ;

#line 1894 "../../src/print.c"
_expr_print ( _au0_this -> _stmt__O8.__C8_e ) ;

#line 1894 "../../src/print.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
#line 1894 "../../src/print.c"
)')' ), out_file ) ;
if (_au0_this -> _stmt_s -> _stmt_s_list ){ 
#line 1896 "../../src/print.c"
puttok ( (unsigned char )73 ) ;
_stmt_print ( _au0_this -> _stmt_s ) ;
puttok ( (unsigned char )74 ) ;
}
else 
#line 1901 "../../src/print.c"
_stmt_print ( _au0_this -> _stmt_s ) ;
if (_au0_this -> _stmt__O9.__C9_else_stmt ){ 
#line 1903 "../../src/print.c"
puttok ( (unsigned char )12 ) ;
if (_au0_this -> _stmt__O9.__C9_else_stmt -> _stmt_s_list ){ 
#line 1905 "../../src/print.c"
puttok ( (unsigned char )73 ) ;
_stmt_print ( _au0_this -> _stmt__O9.__C9_else_stmt ) ;
puttok ( (unsigned char )74 ) ;
}
else 
#line 1910 "../../src/print.c"
_stmt_print ( _au0_this -> _stmt__O9.__C9_else_stmt ) ;
}
}
break ;
}

#line 1916 "../../src/print.c"
case 16 : 
#line 1917 "../../src/print.c"
{ int _au3_fi ;

#line 1917 "../../src/print.c"
_au3_fi = (_au0_this -> _stmt__O9.__C9_for_init && (((_au0_this -> _stmt__O9.__C9_for_init -> _node_base != 72 )|| _au0_this -> _stmt__O9.__C9_for_init -> _stmt_memtbl )|| _au0_this -> _stmt__O9.__C9_for_init -> _stmt_s_list ));

#line 1919 "../../src/print.c"
if (_au3_fi ){ 
#line 1920 "../../src/print.c"
puttok ( (unsigned char )73 ) ;
_stmt_print ( _au0_this -> _stmt__O9.__C9_for_init ) ;
}
fputs ( (char *)"for(", out_file ) ;
if ((_au3_fi == 0 )&& _au0_this -> _stmt__O9.__C9_for_init )_expr_print ( _au0_this -> _stmt__O9.__C9_for_init -> _stmt__O8.__C8_e ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )';' ))))): _flsbuf ( ((unsigned int
#line 1925 "../../src/print.c"
)';' ), out_file ) ;
if (_au0_this -> _stmt__O8.__C8_e )_expr_print ( _au0_this -> _stmt__O8.__C8_e ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )';' ))))): _flsbuf ( ((unsigned int
#line 1927 "../../src/print.c"
)';' ), out_file ) ;
if (_au0_this -> _stmt__O7.__C7_e2 )_expr_print ( _au0_this -> _stmt__O7.__C7_e2 ) ;
puttok ( (unsigned char )41 ) ;
_stmt_print ( _au0_this -> _stmt_s ) ;
if (_au3_fi )puttok ( (unsigned char )74 ) ;
break ;
}

#line 1935 "../../src/print.c"
case 166 : 
#line 1936 "../../src/print.c"
if (_au0_this -> _stmt_s && _au0_this -> _stmt__O8.__C8_s2 ){ 
#line 1937 "../../src/print.c"
puttok ( (unsigned char )73 ) ;
_stmt_print ( _au0_this -> _stmt_s ) ;
_stmt_print ( _au0_this -> _stmt__O8.__C8_s2 ) ;
puttok ( (unsigned char )74 ) ;
}
else { 
#line 1943 "../../src/print.c"
if (_au0_this -> _stmt_s )_stmt_print ( _au0_this -> _stmt_s ) ;
if (_au0_this -> _stmt__O8.__C8_s2 )_stmt_print ( _au0_this -> _stmt__O8.__C8_s2 ) ;
}
break ;

#line 1948 "../../src/print.c"
case 116 : 
#line 1949 "../../src/print.c"
puttok ( (unsigned char )73 ) ;
if (_au0_this -> _stmt__O7.__C7_d )_name_dcl_print ( _au0_this -> _stmt__O7.__C7_d , (unsigned char )72 ) ;
if (_au0_this -> _stmt_memtbl && _au0_this -> _stmt__O8.__C8_own_tbl ){ 
#line 1952 "../../src/print.c"
int _au3_i ;
{ Pname _au3_n ;

#line 1953 "../../src/print.c"
_au3_n = _table_get_mem ( _au0_this -> _stmt_memtbl , _au3_i = 1 ) ;

#line 1953 "../../src/print.c"
for(;_au3_n ;_au3_n = _table_get_mem ( _au0_this -> _stmt_memtbl , ++ _au3_i ) ) { 
#line 1954 "../../src/print.c"
if ((_au3_n -> _expr__O2.__C2_tp && (_au3_n -> _name_n_union == 0 ))&&
#line 1954 "../../src/print.c"
(_au3_n -> _expr__O2.__C2_tp != (struct type *)any_type ))
#line 1955 "../../src/print.c"
switch (_au3_n -> _name_n_scope ){ 
#line 1956 "../../src/print.c"
case 139 : 
#line 1957 "../../src/print.c"
case 136 : 
#line 1958 "../../src/print.c"
break ;
default : 
#line 1960 "../../src/print.c"
_name_dcl_print ( _au3_n , (unsigned char )0 ) ;
}
}
}
}

#line 1964 "../../src/print.c"
if (_au0_this -> _stmt_s )_stmt_print ( _au0_this -> _stmt_s ) ;
fputs ( (char *)"}\n", out_file ) ;
if (last_ll && _au0_this -> _stmt_where . _loc_line )last_line . _loc_line ++ ;
} }

#line 1969 "../../src/print.c"
if (_au0_this -> _stmt_s_list )_stmt_print ( _au0_this -> _stmt_s_list ) ;
}
;
char _table_dcl_print (_au0_this , _au0_s , _au0_pub )
#line 206 "../../src/cfront.h"
struct table *_au0_this ;

#line 1972 "../../src/print.c"
TOK _au0_s ;

#line 1972 "../../src/print.c"
TOK _au0_pub ;

#line 1977 "../../src/print.c"
{ 
#line 1978 "../../src/print.c"
register Pname *_au1_np ;
register int _au1_i ;

#line 1981 "../../src/print.c"
if (_au0_this == 0 )return ;

#line 1983 "../../src/print.c"
_au1_np = _au0_this -> _table_entries ;
for(_au1_i = 1 ;_au1_i < _au0_this -> _table_free_slot ;_au1_i ++ ) { 
#line 1985 "../../src/print.c"
register Pname _au2_n ;

#line 1985 "../../src/print.c"
_au2_n = (_au1_np [_au1_i ]);
switch (_au0_s ){ 
#line 1987 "../../src/print.c"
case 0 : 
#line 1988 "../../src/print.c"
_name_dcl_print ( _au2_n , (unsigned char )0 ) ;
break ;
case 62 : 
#line 1991 "../../src/print.c"
if (_au2_n -> _expr__O2.__C2_tp && (_au2_n -> _name_n_scope == _au0_pub ))_name_dcl_print ( _au2_n , (unsigned char )0 ) ;
break ;
case 63 : 
#line 1994 "../../src/print.c"
if (_au2_n -> _expr__O2.__C2_tp && (_au2_n -> _name_n_scope != _au0_pub ))_name_dcl_print ( _au2_n , (unsigned char )0 ) ;
break ;
}
}
}
;

/* the end */
