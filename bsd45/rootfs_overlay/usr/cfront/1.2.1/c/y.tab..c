#line 1 "../../src/y.tab.c"

/* <<cfront 1.2.1 2/16/87>> */
/* < ../../src/y.tab.c */
char *_new(); char _delete(); char *_vec_new(); char _vec_delete();

#line 1 "../../src/cfront.h"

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

#line 30 "gram.y"
static int cdi = 0 ;
static Pnlist cd = 0 ;

#line 31 "gram.y"
static Pnlist cd_vec [50];
static char stmt_seen = 0 ;

#line 32 "gram.y"
static char stmt_vec [50];
static Plist tn_vec [50];

#line 35 "gram.y"
char sig_name ();
Ptype tok_to_type ();
char memptrdcl ();

#line 123 "gram.y"
union _C10 {	/* sizeof _C10 == 4 */

#line 124 "gram.y"
char *__C10_s ;
TOK __C10_t ;
int __C10_i ;
struct loc __C10_l ;
Pname __C10_pn ;
Ptype __C10_pt ;
Pexpr __C10_pe ;
Pstmt __C10_ps ;
Pbase __C10_pb ;
Pnlist __C10_nl ;
Pslist __C10_sl ;
Pelist __C10_el ;
PP __C10_p ;
};
typedef union _C10 YYSTYPE ;

#line 139 "gram.y"
extern union _C10 yylval ;

#line 139 "gram.y"
extern union _C10 yyval ;
extern int yyparse ();

#line 142 "gram.y"
extern Pname syn ()
#line 143 "gram.y"
{ 
#line 144 "gram.y"
ll :
#line 145 "gram.y"
switch (yyparse ( ) ){ 
#line 146 "gram.y"
case 0 : return (struct name *)0 ;
case 1 : goto ll ;
default : return yyval . __C10_pn ;
}
}
;
char look_for_hidden (_au0_n , _au0_nn )Pname _au0_n ;

#line 152 "gram.y"
Pname _au0_nn ;
{ 
#line 154 "gram.y"
Pname _au1_nx ;

#line 154 "gram.y"
_au1_nx = _table_look ( ktbl , _au0_n -> _expr__O3.__C3_string , (unsigned char )159 ) ;
if (_au1_nx == 0 ){ 
#line 157 "gram.y"
struct ea _au0__V11 ;

#line 157 "gram.y"
struct ea _au0__V12 ;

#line 155 "gram.y"
error ( (char *)"nonTN%n before ::%n", (struct ea *)( ( ((& _au0__V11 )-> _ea__O1.__C1_p = ((char *)_au0_n )), (((& _au0__V11 )))) )
#line 155 "gram.y"
, (struct ea *)( ( ((& _au0__V12 )-> _ea__O1.__C1_p = ((char *)_au0_nn )), (((& _au0__V12 )))) ) , (struct
#line 155 "gram.y"
ea *)ea0 , (struct ea *)ea0 ) ;
} _au0_nn -> _name__O6.__C6_n_qualifier = _au1_nx ;
}
;

#line 228 "gram.y"
extern int yychar ;
extern int yyerrflag ;

#line 233 "gram.y"
union _C10 yylval ;

#line 233 "gram.y"
union _C10 yyval ;
typedef int yytabelem ;

#line 1228 "gram.y"
yytabelem yyexca [144]= { - 1 , 1 , 0 , - 1 , - 2 , 0 , - 1 , 31 ,
#line 1228 "gram.y"
71 , 21 , 72 , 21 , - 2 , 20 , - 1 , 45 , 155 , 237 , - 2 ,
#line 1228 "gram.y"
181 , - 1 , 52 , 155 , 237 , - 2 , 181 , - 1 , 231 , 1 , 129 ,
#line 1228 "gram.y"
3 , 129 , 4 , 129 , 7 , 129 , 8 , 129 , 9 , 129 , 10 , 129 , 13 , 129 ,
#line 1228 "gram.y"
16 , 129 , 19 , 129 , 20 , 129 , 23 , 129 , 24 , 129 , 28 , 129 , 30 , 129 ,
#line 1228 "gram.y"
33 , 129 , 34 , 129 , 39 , 129 , 40 , 129 , 46 , 129 , 47 , 129 , 50 , 129 ,
#line 1228 "gram.y"
52 , 129 , 54 , 129 , 55 , 129 , 64 , 129 , 65 , 129 , 66 , 129 , 67 , 129 ,
#line 1228 "gram.y"
68 , 129 , 70 , 129 , 71 , 129 , 72 , 129 , 73 , 129 , 113 , 129 , 80 , 129 ,
#line 1228 "gram.y"
81 , 129 , 82 , 129 , 83 , 129 , 84 , 129 , 86 , 129 , 90 , 129 , 91 , 129 ,
#line 1228 "gram.y"
92 , 129 , 93 , 129 , 94 , 129 , 95 , 129 , 97 , 129 , 123 , 129 , 156 , 129 ,
#line 1228 "gram.y"
160 , 129 , - 2 , 0 , - 1 , 258 , 72 , 52 , - 2 , 102 , -
#line 1228 "gram.y"
1 , 259 , 72 , 51 , - 2 , 63 } ;

#line 1304 "gram.y"
yytabelem yyact [1573]= { 133 , 388 , 46 , 44 , 140 , 17 , 171 , 233 , 144 , 63 , 64 , 108 ,
#line 1304 "gram.y"
302 , 353 , 299 , 242 , 53 , 51 , 143 , 311 , 212 , 209 , 122 , 20 , 264 , 304 ,
#line 1304 "gram.y"
24 , 358 , 25 , 95 , 170 , 10 , 21 , 207 , 36 , 24 , 14 , 25 , 53 , 51 ,
#line 1304 "gram.y"
208 , 106 , 225 , 37 , 393 , 160 , 23 , 331 , 149 , 52 , 132 , 47 , 62 , 57 ,
#line 1304 "gram.y"
49 , 48 , 349 , 151 , 237 , 99 , 150 , 96 , 53 , 51 , 53 , 51 , 28 , 23 ,
#line 1304 "gram.y"
301 , 22 , 28 , 98 , 28 , 185 , 92 , 138 , 265 , 146 , 96 , 91 , 357 , 6 ,
#line 1304 "gram.y"
404 , 18 , 146 , 100 , 397 , 172 , 239 , 261 , 22 , 153 , 329 , 24 , 161 , 25 ,
#line 1304 "gram.y"
234 , 245 , 261 , 210 , 372 , 260 , 259 , 24 , 97 , 25 , 181 , 24 , 245 , 25 ,
#line 1304 "gram.y"
309 , 178 , 40 , 175 , 39 , 380 , 191 , 174 , 24 , 198 , 25 , 97 , 308 , 38 ,
#line 1304 "gram.y"
224 , 214 , 215 , 216 , 217 , 218 , 219 , 220 , 221 , 138 , 330 , 225 , 235 , 243 ,
#line 1304 "gram.y"
28 , 229 , 16 , 226 , 227 , 211 , 213 , 258 , 231 , 28 , 243 , 26 , 34 , 223 ,
#line 1304 "gram.y"
244 , 208 , 34 , 173 , 19 , 422 , 26 , 386 , 250 , 249 , 36 , 230 , 326 , 304 ,
#line 1304 "gram.y"
61 , 161 , 297 , 50 , 36 , 37 , 238 , 135 , 165 , 24 , 241 , 25 , 96 , 37 ,
#line 1304 "gram.y"
241 , 28 , 139 , 268 , 269 , 270 , 271 , 272 , 273 , 274 , 275 , 276 , 277 , 278 ,
#line 1304 "gram.y"
279 , 280 , 281 , 282 , 283 , 257 , 284 , 312 , 285 , 94 , 263 , 267 , 57 , 252 ,
#line 1304 "gram.y"
287 , 29 , 96 , 294 , 295 , 29 , 286 , 29 , 26 , 300 , 179 , 303 , 7 , 97 ,
#line 1304 "gram.y"
34 , 266 , 96 , 255 , 26 , 288 , 291 , 8 , 26 , 19 , 298 , 254 , 169 , 36 ,
#line 1304 "gram.y"
23 , 36 , 296 , 314 , 131 , 26 , 211 , 305 , 37 , 320 , 37 , 131 , 241 , 319 ,
#line 1304 "gram.y"
244 , 244 , 18 , 97 , 213 , 307 , 23 , 139 , 318 , 22 , 323 , 324 , 24 , 328 ,
#line 1304 "gram.y"
25 , 19 , 292 , 97 , 327 , 103 , 104 , 146 , 18 , 289 , 228 , 177 , 23 , 313 ,
#line 1304 "gram.y"
240 , 22 , 262 , 29 , 24 , 146 , 25 , 156 , 395 , 256 , 155 , 317 , 29 , 139 ,
#line 1304 "gram.y"
15 , 28 , 356 , 5 , 130 , 159 , 26 , 22 , 54 , 336 , 343 , 130 , 337 , 346 ,
#line 1304 "gram.y"
300 , 340 , 341 , 303 , 303 , 366 , 15 , 345 , 166 , 344 , 347 , 348 , 350 , 351 ,
#line 1304 "gram.y"
375 , 373 , 414 , 167 , 29 , 399 , 320 , 320 , 376 , 379 , 377 , 245 , 56 , 381 ,
#line 1304 "gram.y"
374 , 61 , 342 , 339 , 136 , 293 , 47 , 24 , 23 , 25 , 48 , 382 , 290 , 343 ,
#line 1304 "gram.y"
54 , 137 , 346 , 346 , 203 , 366 , 201 , 59 , 204 , 205 , 202 , 47 , 338 , 345 ,
#line 1304 "gram.y"
390 , 48 , 392 , 22 , 384 , 45 , 321 , 47 , 396 , 243 , 105 , 48 , 335 , 55 ,
#line 1304 "gram.y"
316 , 19 , 45 , 389 , 47 , 401 , 400 , 247 , 48 , 26 , 403 , 402 , 164 , 366 ,
#line 1304 "gram.y"
406 , 366 , 236 , 366 , 176 , 411 , 136 , 102 , 154 , 366 , 158 , 391 , 405 , 139 ,
#line 1304 "gram.y"
407 , 26 , 409 , 200 , 41 , 366 , 42 , 366 , 413 , 366 , 322 , 387 , 366 , 107 ,
#line 1304 "gram.y"
424 , 251 , 366 , 28 , 417 , 426 , 418 , 421 , 420 , 315 , 428 , 423 , 366 , 111 ,
#line 1304 "gram.y"
131 , 425 , 28 , 185 , 29 , 206 , 120 , 183 , 184 , 30 , 129 , 430 , 251 , 23 ,
#line 1304 "gram.y"
47 , 203 , 123 , 201 , 48 , 204 , 205 , 43 , 117 , 118 , 415 , 412 , 113 , 394 ,
#line 1304 "gram.y"
114 , 18 , 116 , 115 , 26 , 11 , 410 , 408 , 22 , 383 , 47 , 24 , 398 , 25 ,
#line 1304 "gram.y"
48 , 310 , 31 , 141 , 191 , 189 , 45 , 134 , 47 , 58 , 60 , 101 , 48 , 145 ,
#line 1304 "gram.y"
130 , 127 , 125 , 126 , 128 , 88 , 124 , 162 , 142 , 354 , 45 , 325 , 47 , 15 ,
#line 1304 "gram.y"
200 , 119 , 48 , 147 , 352 , 355 , 32 , 367 , 364 , 163 , 93 , 368 , 365 , 107 ,
#line 1304 "gram.y"
371 , 27 , 19 , 28 , 12 , 112 , 361 , 185 , 1 , 370 , 359 , 183 , 184 , 111 ,
#line 1304 "gram.y"
131 , 148 , 378 , 47 , 369 , 232 , 120 , 48 , 2 , 362 , 129 , 45 , 157 , 47 ,
#line 1304 "gram.y"
13 , 360 , 123 , 48 , 0 , 0 , 0 , 0 , 117 , 118 , 0 , 0 , 113 , 0 ,
#line 1304 "gram.y"
114 , 0 , 116 , 115 , 0 , 0 , 29 , 0 , 191 , 0 , 121 , 180 , 0 , 0 ,
#line 1304 "gram.y"
0 , 0 , 0 , 0 , 0 , 29 , 0 , 231 , 385 , 152 , 0 , 0 , 0 , 0 ,
#line 1304 "gram.y"
363 , 127 , 125 , 126 , 128 , 0 , 124 , 0 , 26 , 0 , 168 , 0 , 0 , 0 ,
#line 1304 "gram.y"
0 , 119 , 0 , 147 , 180 , 355 , 0 , 367 , 364 , 0 , 0 , 368 , 365 , 107 ,
#line 1304 "gram.y"
371 , 0 , 0 , 28 , 248 , 112 , 361 , 0 , 0 , 370 , 359 , 0 , 0 , 111 ,
#line 1304 "gram.y"
131 , 148 , 0 , 185 , 369 , 186 , 120 , 183 , 184 , 362 , 129 , 0 , 0 , 0 ,
#line 1304 "gram.y"
0 , 360 , 123 , 188 , 187 , 193 , 194 , 197 , 117 , 118 , 0 , 0 , 113 , 0 ,
#line 1304 "gram.y"
114 , 0 , 116 , 115 , 0 , 0 , 29 , 0 , 0 , 0 , 121 , 0 , 4 , 9 ,
#line 1304 "gram.y"
0 , 0 , 192 , 190 , 191 , 189 , 0 , 231 , 0 , 0 , 0 , 28 , 28 , 0 ,
#line 1304 "gram.y"
363 , 127 , 125 , 126 , 128 , 0 , 124 , 0 , 23 , 23 , 0 , 0 , 0 , 0 ,
#line 1304 "gram.y"
0 , 119 , 0 , 147 , 0 , 0 , 0 , 0 , 0 , 0 , 18 , 18 , 0 , 0 ,
#line 1304 "gram.y"
0 , 0 , 0 , 22 , 22 , 112 , 24 , 24 , 25 , 25 , 0 , 0 , 0 , 0 ,
#line 1304 "gram.y"
0 , 148 , 0 , 0 , 107 , 0 , 0 , 0 , 28 , 0 , 0 , 0 , 40 , 0 ,
#line 1304 "gram.y"
3 , 33 , 0 , 0 , 111 , 131 , 0 , 0 , 15 , 38 , 0 , 120 , 0 , 0 ,
#line 1304 "gram.y"
185 , 129 , 186 , 0 , 183 , 184 , 29 , 123 , 0 , 0 , 121 , 19 , 34 , 117 ,
#line 1304 "gram.y"
118 , 0 , 0 , 113 , 0 , 114 , 0 , 116 , 115 , 0 , 0 , 185 , 0 , 186 ,
#line 1304 "gram.y"
0 , 183 , 184 , 0 , 0 , 0 , 0 , 0 , 0 , 13 , 35 , 188 , 134 , 192 ,
#line 1304 "gram.y"
190 , 191 , 189 , 0 , 0 , 130 , 127 , 125 , 126 , 128 , 0 , 124 , 0 , 0 ,
#line 1304 "gram.y"
0 , 0 , 107 , 0 , 0 , 0 , 119 , 0 , 147 , 0 , 192 , 190 , 191 , 189 ,
#line 1304 "gram.y"
29 , 29 , 111 , 131 , 0 , 0 , 0 , 185 , 0 , 120 , 112 , 183 , 184 , 129 ,
#line 1304 "gram.y"
0 , 0 , 0 , 26 , 26 , 123 , 148 , 0 , 0 , 0 , 0 , 117 , 118 , 0 ,
#line 1304 "gram.y"
0 , 113 , 0 , 114 , 0 , 116 , 115 , 0 , 0 , 0 , 0 , 0 , 0 , 0 ,
#line 1304 "gram.y"
0 , 0 , 0 , 0 , 0 , 0 , 192 , 190 , 191 , 189 , 134 , 29 , 0 , 0 ,
#line 1304 "gram.y"
0 , 121 , 107 , 130 , 127 , 125 , 126 , 128 , 0 , 124 , 185 , 0 , 186 , 0 ,
#line 1304 "gram.y"
183 , 184 , 111 , 131 , 119 , 0 , 109 , 0 , 0 , 120 , 188 , 187 , 193 , 129 ,
#line 1304 "gram.y"
0 , 0 , 0 , 0 , 0 , 123 , 0 , 0 , 112 , 0 , 0 , 117 , 118 , 0 ,
#line 1304 "gram.y"
0 , 113 , 0 , 114 , 110 , 116 , 115 , 0 , 0 , 192 , 190 , 191 , 189 , 0 ,
#line 1304 "gram.y"
0 , 0 , 0 , 0 , 111 , 131 , 0 , 0 , 0 , 0 , 0 , 120 , 0 , 0 ,
#line 1304 "gram.y"
0 , 129 , 0 , 130 , 127 , 125 , 126 , 128 , 0 , 124 , 111 , 131 , 0 , 121 ,
#line 1304 "gram.y"
118 , 0 , 0 , 120 , 119 , 185 , 109 , 129 , 0 , 183 , 184 , 0 , 0 , 123 ,
#line 1304 "gram.y"
0 , 199 , 0 , 0 , 0 , 117 , 118 , 0 , 112 , 113 , 0 , 114 , 0 , 116 ,
#line 1304 "gram.y"
115 , 0 , 0 , 0 , 110 , 130 , 127 , 125 , 126 , 128 , 0 , 124 , 0 , 0 ,
#line 1304 "gram.y"
0 , 0 , 0 , 0 , 192 , 0 , 191 , 189 , 0 , 0 , 0 , 130 , 127 , 125 ,
#line 1304 "gram.y"
126 , 128 , 0 , 124 , 111 , 131 , 0 , 0 , 0 , 0 , 112 , 120 , 119 , 121 ,
#line 1304 "gram.y"
109 , 129 , 0 , 0 , 0 , 0 , 110 , 123 , 0 , 0 , 0 , 0 , 0 , 117 ,
#line 1304 "gram.y"
118 , 0 , 112 , 113 , 0 , 114 , 0 , 116 , 115 , 0 , 0 , 185 , 110 , 186 ,
#line 1304 "gram.y"
0 , 183 , 184 , 0 , 0 , 0 , 0 , 111 , 131 , 0 , 0 , 188 , 187 , 0 ,
#line 1304 "gram.y"
120 , 121 , 0 , 0 , 129 , 130 , 127 , 125 , 126 , 128 , 123 , 124 , 111 , 131 ,
#line 1304 "gram.y"
0 , 0 , 0 , 118 , 0 , 120 , 119 , 121 , 109 , 129 , 192 , 190 , 191 , 189 ,
#line 1304 "gram.y"
0 , 123 , 0 , 0 , 0 , 0 , 0 , 117 , 118 , 0 , 112 , 113 , 0 , 114 ,
#line 1304 "gram.y"
0 , 116 , 115 , 0 , 0 , 0 , 110 , 0 , 130 , 127 , 125 , 126 , 128 , 0 ,
#line 1304 "gram.y"
124 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 119 , 0 , 0 , 0 , 130 ,
#line 1304 "gram.y"
127 , 125 , 126 , 128 , 0 , 124 , 0 , 0 , 85 , 0 , 0 , 0 , 0 , 112 ,
#line 1304 "gram.y"
119 , 121 , 109 , 0 , 0 , 0 , 0 , 0 , 84 , 110 , 0 , 0 , 0 , 0 ,
#line 1304 "gram.y"
0 , 0 , 0 , 0 , 222 , 0 , 0 , 0 , 0 , 0 , 0 , 77 , 0 , 78 ,
#line 1304 "gram.y"
110 , 86 , 87 , 79 , 80 , 0 , 429 , 67 , 0 , 68 , 0 , 65 , 66 , 0 ,
#line 1304 "gram.y"
0 , 185 , 0 , 186 , 121 , 183 , 184 , 70 , 69 , 75 , 76 , 0 , 0 , 83 ,
#line 1304 "gram.y"
0 , 188 , 187 , 193 , 194 , 197 , 0 , 182 , 196 , 121 , 0 , 0 , 0 , 0 ,
#line 1304 "gram.y"
0 , 0 , 0 , 0 , 0 , 82 , 74 , 72 , 73 , 71 , 81 , 0 , 89 , 195 ,
#line 1304 "gram.y"
192 , 190 , 191 , 189 , 0 , 185 , 0 , 186 , 0 , 183 , 184 , 0 , 0 , 0 ,
#line 1304 "gram.y"
0 , 0 , 0 , 0 , 0 , 188 , 187 , 193 , 194 , 197 , 90 , 182 , 196 , 427 ,
#line 1304 "gram.y"
0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 185 , 0 , 186 , 0 , 183 , 184 ,
#line 1304 "gram.y"
0 , 0 , 0 , 195 , 192 , 190 , 191 , 189 , 188 , 187 , 193 , 194 , 197 , 419 ,
#line 1304 "gram.y"
182 , 196 , 416 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 185 , 0 , 186 ,
#line 1304 "gram.y"
0 , 183 , 184 , 0 , 0 , 0 , 195 , 192 , 190 , 191 , 189 , 188 , 187 , 193 ,
#line 1304 "gram.y"
194 , 197 , 0 , 182 , 196 , 0 , 0 , 334 , 0 , 0 , 0 , 0 , 0 , 0 ,
#line 1304 "gram.y"
185 , 0 , 186 , 0 , 183 , 184 , 0 , 0 , 0 , 195 , 192 , 190 , 191 , 189 ,
#line 1304 "gram.y"
188 , 187 , 193 , 194 , 197 , 0 , 182 , 196 , 0 , 0 , 333 , 0 , 0 , 0 ,
#line 1304 "gram.y"
0 , 0 , 0 , 185 , 0 , 186 , 0 , 183 , 184 , 0 , 0 , 0 , 195 , 192 ,
#line 1304 "gram.y"
190 , 191 , 189 , 188 , 187 , 193 , 194 , 197 , 0 , 182 , 196 , 0 , 0 , 0 ,
#line 1304 "gram.y"
0 , 0 , 0 , 0 , 0 , 0 , 185 , 0 , 186 , 0 , 183 , 184 , 0 , 0 ,
#line 1304 "gram.y"
0 , 195 , 192 , 190 , 191 , 189 , 188 , 187 , 193 , 194 , 197 , 332 , 182 , 196 ,
#line 1304 "gram.y"
306 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 185 , 0 , 186 , 0 , 183 ,
#line 1304 "gram.y"
184 , 0 , 0 , 0 , 195 , 192 , 190 , 191 , 189 , 188 , 187 , 193 , 194 , 197 ,
#line 1304 "gram.y"
0 , 182 , 196 , 0 , 0 , 246 , 0 , 0 , 0 , 0 , 0 , 0 , 185 , 0 ,
#line 1304 "gram.y"
186 , 0 , 183 , 184 , 0 , 0 , 0 , 195 , 192 , 190 , 191 , 189 , 188 , 187 ,
#line 1304 "gram.y"
193 , 194 , 197 , 0 , 182 , 196 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 ,
#line 1304 "gram.y"
0 , 185 , 0 , 186 , 0 , 183 , 184 , 0 , 0 , 0 , 195 , 192 , 190 , 191 ,
#line 1304 "gram.y"
189 , 188 , 187 , 193 , 194 , 197 , 0 , 182 , 196 , 0 , 0 , 0 , 0 , 0 ,
#line 1304 "gram.y"
0 , 0 , 0 , 0 , 185 , 0 , 186 , 0 , 183 , 184 , 0 , 0 , 0 , 195 ,
#line 1304 "gram.y"
192 , 190 , 191 , 189 , 188 , 187 , 193 , 194 , 197 , 0 , 182 , 0 , 0 , 0 ,
#line 1304 "gram.y"
0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 ,
#line 1304 "gram.y"
0 , 0 , 195 , 192 , 190 , 191 , 189 } ;

#line 1464 "gram.y"
yytabelem yypact [431]= { 668 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 , -
#line 1464 "gram.y"
1000 , - 1000 , - 1000 , 401 , 669 , 338 , - 1000 , 9 , - 1000 , 255 ,
#line 1464 "gram.y"
252 , 232 , 212 , - 1000 , - 1000 , - 1000 , - 71 , 1145 , - 18 ,
#line 1464 "gram.y"
- 23 , - 1000 , - 1000 , 130 , - 2 , 4 , 327 , 198 , - 1000 ,
#line 1464 "gram.y"
- 1000 , 9 , - 1000 , - 1000 , 303 , - 1000 , 873 , 803 , - 1000 ,
#line 1464 "gram.y"
280 , - 1000 , 721 , - 1000 , 873 , 917 , - 1000 , - 1000 , - 1000 ,
#line 1464 "gram.y"
408 , - 1000 , 318 , 243 , 240 , - 1000 , 440 , 9 , 501 , 9 , - 1000 ,
#line 1464 "gram.y"
- 1000 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 ,
#line 1464 "gram.y"
- 1000 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 ,
#line 1464 "gram.y"
359 , 254 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 ,
#line 1464 "gram.y"
- 1000 , - 1000 , - 1000 , - 24 , - 1000 , - 1000 , - 1000 ,
#line 1464 "gram.y"
- 1000 , 421 , 7 , 82 , - 1000 , - 1000 , - 1000 , 44 , 353 , 280 ,
#line 1464 "gram.y"
803 , 43 , - 1000 , 873 , 1478 , 937 , 312 , 397 , - 7 , 59 , 168 , 1001 ,
#line 1464 "gram.y"
1001 , 1001 , 1001 , 1001 , 1001 , 1001 , 1065 , - 19 , - 1000 , 873 , - 1000 ,
#line 1464 "gram.y"
- 1000 , - 1000 , - 1000 , - 1000 , - 1000 , - 118 , 1145 , 202 ,
#line 1464 "gram.y"
1478 , 803 , 73 , - 1000 , 56 , 669 , - 1000 , 351 , 17 , 207 , - 1000 ,
#line 1464 "gram.y"
- 1000 , - 1000 , 57 , 397 , - 7 , 1416 , - 1000 , 342 , 212 , -
#line 1464 "gram.y"
1000 , - 1000 , - 1000 , - 1000 , 404 , - 1000 , - 1000 , - 1000 ,
#line 1464 "gram.y"
- 24 , - 1000 , - 1000 , - 1000 , 161 , 153 , - 1000 , 218 , 22 ,
#line 1464 "gram.y"
27 , - 1000 , 210 , 7 , - 1000 , - 99 , 151 , 73 , - 1000 , -
#line 1464 "gram.y"
1000 , 327 , 1478 , 873 , 873 , 873 , 873 , 873 , 873 , 873 , 873 , 873 , 873 , 873 ,
#line 1464 "gram.y"
873 , 873 , 873 , 873 , 873 , 312 , 873 , - 1000 , 873 , 1001 , 803 , 223 , 216 ,
#line 1464 "gram.y"
803 , 803 , 144 , - 1000 , 168 , 53 , - 54 , 125 , 312 , 312 , 312 , 312 ,
#line 1464 "gram.y"
312 , 312 , 407 , 407 , 168 , - 1000 , 1385 , 98 , - 1000 , - 1000 , -
#line 1464 "gram.y"
1000 , 36 , - 1000 , - 55 , 206 , - 1000 , 803 , 387 , - 1000 , -
#line 1464 "gram.y"
1000 , 335 , 134 , 803 , - 1000 , 298 , - 1000 , 291 , 68 , - 1000 , -
#line 1464 "gram.y"
1000 , 458 , - 1000 , - 1000 , 168 , - 1000 , - 1000 , - 1000 , -
#line 1464 "gram.y"
1000 , - 1000 , 92 , 243 , 240 , - 1000 , 7 , 873 , 18 , 61 , - 76 ,
#line 1464 "gram.y"
- 1000 , - 1000 , 1478 , 23 , 23 , - 1000 , 781 , 729 , 704 , 473 , 919 ,
#line 1464 "gram.y"
- 1000 , 385 , 1009 , 840 , 1478 , 1478 , 1354 , 1323 , 1292 , - 1000 , 333 , -
#line 1464 "gram.y"
1000 , 1001 , - 120 , - 1000 , 1001 , - 120 , 319 , 296 , - 1000 , 1145 ,
#line 1464 "gram.y"
295 , 317 , - 24 , 1001 , 317 , - 15 , - 15 , - 66 , - 1000 ,
#line 1464 "gram.y"
- 1000 , 1145 , - 1000 , 604 , - 1000 , 26 , 56 , 293 , 803 , - 1000 ,
#line 1464 "gram.y"
287 , - 1000 , - 1000 , - 1000 , 803 , - 1000 , 317 , 491 , 379 , -
#line 1464 "gram.y"
1000 , - 1000 , 1478 , - 1000 , - 1000 , 42 , 873 , 1001 , - 1000 , -
#line 1464 "gram.y"
1000 , 312 , 312 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 , -
#line 1464 "gram.y"
1000 , 317 , 407 , - 1000 , 317 , 428 , 1046 , - 1000 , - 1000 , 506 , -
#line 1464 "gram.y"
1000 , 87 , 375 , - 1000 , - 1000 , - 1000 , 339 , 339 , 361 , 339 , -
#line 1464 "gram.y"
25 , - 1000 , 217 , 1447 , - 1000 , - 1000 , 873 , 6 , - 1000 , -
#line 1464 "gram.y"
1000 , - 1000 , - 1000 , 284 , - 1000 , - 1000 , 404 , - 1000 , -
#line 1464 "gram.y"
1000 , 581 , 312 , 404 , - 1000 , - 1000 , - 1000 , 1 , 604 , 873 , 604 ,
#line 1464 "gram.y"
- 1000 , 604 , - 1000 , 873 , - 1000 , 1447 , - 1000 , 604 , - 1000 ,
#line 1464 "gram.y"
- 1000 , - 1000 , - 1000 , - 1000 , 281 , 444 , 1261 , - 1000 , 604 ,
#line 1464 "gram.y"
- 1000 , 604 , 1230 , 604 , 386 , 85 , 604 , - 1000 , 873 , - 1000 , 604 ,
#line 1464 "gram.y"
- 1000 , 339 , - 1000 , - 1000 , 1199 , - 1000 , - 1000 , 873 , 1153 ,
#line 1464 "gram.y"
604 , - 1000 } ;

#line 1510 "gram.y"
yytabelem yypgo [58]= { 0 , 538 , 229 , 220 , 80 , 453 , 173 , 535 , 7 , 294 , 524 , 2 ,
#line 1510 "gram.y"
5 , 31 , 520 , 32 , 30 , 6 , 29 , 517 , 23 , 512 , 511 , 114 , 508 , 36 ,
#line 1510 "gram.y"
465 , 8 , 506 , 27 , 13 , 497 , 496 , 4 , 0 , 11 , 22 , 12 , 20 , 45 ,
#line 1510 "gram.y"
10 , 493 , 15 , 18 , 487 , 3 , 477 , 14 , 21 , 1 , 140 , 9 , 475 , 472 ,
#line 1510 "gram.y"
467 , 466 , 459 , 457 } ;

#line 1518 "gram.y"
yytabelem yyr1 [246]= { 0 , 10 , 10 , 10 , 1 , 1 , 1 , 1 , 1 , 2 , 2 , 4 ,
#line 1518 "gram.y"
3 , 6 , 6 , 7 , 7 , 8 , 8 , 5 , 5 , 23 , 23 , 23 , 23 , 24 ,
#line 1518 "gram.y"
24 , 9 , 9 , 14 , 14 , 14 , 14 , 13 , 13 , 13 , 13 , 13 , 15 , 15 ,
#line 1518 "gram.y"
16 , 16 , 17 , 17 , 17 , 20 , 20 , 19 , 19 , 19 , 19 , 18 , 18 , 21 ,
#line 1518 "gram.y"
21 , 22 , 22 , 22 , 22 , 22 , 22 , 22 , 22 , 25 , 25 , 25 , 25 , 51 ,
#line 1518 "gram.y"
51 , 51 , 51 , 51 , 51 , 51 , 51 , 51 , 51 , 51 , 51 , 51 , 51 , 51 ,
#line 1518 "gram.y"
51 , 51 , 51 , 51 , 51 , 51 , 51 , 51 , 50 , 50 , 50 , 50 , 26 , 26 ,
#line 1518 "gram.y"
26 , 26 , 26 , 26 , 26 , 26 , 26 , 26 , 26 , 26 , 26 , 26 , 26 , 42 ,
#line 1518 "gram.y"
42 , 42 , 42 , 42 , 42 , 42 , 47 , 47 , 47 , 37 , 37 , 37 , 37 , 37 ,
#line 1518 "gram.y"
39 , 39 , 28 , 28 , 49 , 52 , 29 , 29 , 29 , 31 , 31 , 31 , 31 , 31 ,
#line 1518 "gram.y"
53 , 31 , 30 , 30 , 30 , 30 , 30 , 30 , 30 , 30 , 54 , 30 , 30 , 55 ,
#line 1518 "gram.y"
30 , 56 , 30 , 57 , 30 , 33 , 32 , 32 , 27 , 27 , 34 , 34 , 34 , 34 ,
#line 1518 "gram.y"
34 , 34 , 34 , 34 , 34 , 34 , 34 , 34 , 34 , 34 , 34 , 34 , 34 , 34 ,
#line 1518 "gram.y"
34 , 34 , 35 , 35 , 35 , 35 , 35 , 35 , 35 , 35 , 35 , 35 , 35 , 35 ,
#line 1518 "gram.y"
35 , 35 , 35 , 35 , 35 , 35 , 35 , 35 , 35 , 35 , 35 , 35 , 35 , 35 ,
#line 1518 "gram.y"
35 , 35 , 35 , 35 , 35 , 35 , 35 , 36 , 36 , 36 , 36 , 36 , 36 , 36 ,
#line 1518 "gram.y"
36 , 36 , 38 , 41 , 41 , 40 , 48 , 44 , 44 , 45 , 45 , 45 , 46 , 46 ,
#line 1518 "gram.y"
43 , 43 , 12 , 12 , 12 , 12 , 12 , 11 , 11 , 11 } ;

#line 1545 "gram.y"
yytabelem yyr2 [246]= { 0 , 3 , 3 , 3 , 3 , 3 , 3 , 3 , 11 , 9 , 5 , 11 ,
#line 1545 "gram.y"
9 , 5 , 1 , 2 , 7 , 7 , 9 , 5 , 1 , 2 , 7 , 5 , 7 , 3 ,
#line 1545 "gram.y"
7 , 7 , 5 , 3 , 3 , 2 , 2 , 2 , 5 , 5 , 5 , 5 , 9 , 11 ,
#line 1545 "gram.y"
3 , 7 , 3 , 7 , 1 , 7 , 9 , 5 , 7 , 11 , 13 , 3 , 2 , 5 ,
#line 1545 "gram.y"
1 , 2 , 4 , 2 , 4 , 2 , 2 , 5 , 7 , 3 , 5 , 5 , 5 , 2 ,
#line 1545 "gram.y"
2 , 2 , 2 , 2 , 2 , 2 , 2 , 2 , 2 , 2 , 2 , 5 , 5 , 2 ,
#line 1545 "gram.y"
2 , 2 , 2 , 2 , 3 , 3 , 3 , 3 , 4 , 4 , 7 , 7 , 5 , 5 ,
#line 1545 "gram.y"
9 , 9 , 13 , 2 , 7 , 5 , 5 , 5 , 5 , 5 , 5 , 9 , 9 , 3 ,
#line 1545 "gram.y"
5 , 1 , 5 , 5 , 9 , 9 , 1 , 5 , 5 , 1 , 5 , 5 , 9 , 9 ,
#line 1545 "gram.y"
1 , 5 , 5 , 3 , 7 , 1 , 9 , 5 , 7 , 3 , 3 , 3 , 5 , 5 ,
#line 1545 "gram.y"
1 , 11 , 4 , 11 , 3 , 3 , 2 , 7 , 11 , 7 , 1 , 19 , 7 , 1 ,
#line 1545 "gram.y"
9 , 1 , 11 , 1 , 9 , 3 , 3 , 7 , 2 , 7 , 7 , 7 , 7 , 7 ,
#line 1545 "gram.y"
7 , 7 , 7 , 7 , 7 , 7 , 7 , 7 , 7 , 7 , 7 , 11 , 5 , 11 ,
#line 1545 "gram.y"
2 , 1 , 9 , 9 , 5 , 9 , 5 , 9 , 5 , 5 , 5 , 5 , 5 , 5 ,
#line 1545 "gram.y"
5 , 5 , 9 , 9 , 7 , 9 , 7 , 9 , 7 , 7 , 9 , 7 , 5 , 2 ,
#line 1545 "gram.y"
7 , 3 , 3 , 3 , 3 , 3 , 3 , 3 , 7 , 7 , 5 , 9 , 9 , 5 ,
#line 1545 "gram.y"
9 , 9 , 5 , 3 , 3 , 5 , 5 , 5 , 9 , 7 , 9 , 11 , 7 , 3 ,
#line 1545 "gram.y"
2 , 1 , 3 , 3 , 5 , 5 , 3 , 7 , 5 , 3 } ;

#line 1572 "gram.y"
yytabelem yychk [431]= { - 1000 , - 10 , - 1 , 72 , 0 , - 9 , - 4 ,
#line 1572 "gram.y"
- 3 , - 2 , 1 , - 13 , - 26 , - 14 , 123 , - 25 ,
#line 1572 "gram.y"
80 , - 50 , - 12 , 40 , 97 , - 20 , - 15 , 47 , 24 , 50 ,
#line 1572 "gram.y"
52 , 173 , - 19 , 13 , 156 , 40 , - 26 , - 24 , 72 , 97 , 123 ,
#line 1572 "gram.y"
- 20 , - 15 , 80 , - 23 , 69 , 70 , 72 , - 5 , - 45 ,
#line 1572 "gram.y"
40 , - 11 , 42 , 46 , 45 , 160 , - 45 , 40 , - 11 , 45 , 123 ,
#line 1572 "gram.y"
80 , - 25 , - 26 , 123 , - 26 , 123 , 123 , - 51 , - 40 ,
#line 1572 "gram.y"
54 , 55 , 50 , 52 , 65 , 64 , 94 , 92 , 93 , 91 , 66 , 67 , 40 , 42 ,
#line 1572 "gram.y"
46 , 47 , 95 , 90 , 70 , 23 , 9 , 44 , 45 , - 41 , 97 , 123 , 97 ,
#line 1572 "gram.y"
97 , - 21 , 73 , - 18 , 80 , 123 , 73 , - 18 , 81 , - 5 ,
#line 1572 "gram.y"
70 , 71 , 72 , 69 , - 34 , 9 , - 35 , 97 , 123 , 23 , 113 , 50 ,
#line 1572 "gram.y"
52 , 55 , 54 , 46 , 47 , 95 , 30 , 160 , - 36 , 40 , 86 , 82 , 83 ,
#line 1572 "gram.y"
81 , 84 , 34 , 80 , 24 , - 27 , - 34 , 73 , - 6 , - 9 ,
#line 1572 "gram.y"
69 , - 13 , 123 , - 33 , - 46 , - 32 , - 43 , - 27 ,
#line 1572 "gram.y"
- 44 , - 13 , 97 , 123 , - 34 , - 35 , - 33 , 173 , -
#line 1572 "gram.y"
25 , 80 , 45 , 45 , 41 , 41 , 43 , - 39 , - 12 , 74 , - 22 ,
#line 1572 "gram.y"
- 9 , - 4 , - 3 , - 2 , 175 , - 50 , - 16 , -
#line 1572 "gram.y"
17 , 80 , 73 , 73 , 69 , 41 , - 6 , - 27 , - 23 , - 26 ,
#line 1572 "gram.y"
- 34 , 70 , 54 , 55 , 50 , 52 , 65 , 64 , 94 , 92 , 93 , 91 , 66 ,
#line 1572 "gram.y"
67 , 90 , 71 , 68 , - 35 , 42 , 95 , 42 , 46 , 40 , 44 , 45 , 40 ,
#line 1572 "gram.y"
40 , 160 , - 48 , 40 , - 13 , - 38 , - 13 , - 35 , -
#line 1572 "gram.y"
35 , - 35 , - 35 , - 35 , - 35 , - 35 , - 35 , 113 ,
#line 1572 "gram.y"
- 18 , - 34 , 160 , - 51 , - 40 , 72 , - 33 , - 29 ,
#line 1572 "gram.y"
73 , - 7 , - 8 , 40 , 80 , 41 , 41 , 155 , 71 , 71 , 123 , -
#line 1572 "gram.y"
42 , 80 , - 12 , 40 , 43 , 41 , - 26 , - 45 , - 11 , 40 ,
#line 1572 "gram.y"
- 39 , 97 , 72 , 72 , 69 , - 18 , 123 , 80 , 74 , 71 , 70 , -
#line 1572 "gram.y"
16 , 123 , 175 , 72 , - 29 , - 34 , - 34 , - 34 , - 34 ,
#line 1572 "gram.y"
- 34 , - 34 , - 34 , - 34 , - 34 , - 34 , - 34 ,
#line 1572 "gram.y"
- 34 , - 34 , - 34 , - 34 , - 34 , - 34 , - 34 ,
#line 1572 "gram.y"
- 35 , - 33 , - 36 , 50 , 123 , - 36 , 50 , 123 , - 33 ,
#line 1572 "gram.y"
- 33 , - 18 , 24 , - 48 , - 47 , - 12 , 122 , - 37 ,
#line 1572 "gram.y"
- 12 , 40 , - 38 , 41 , - 18 , 24 , 74 , - 52 , 74 , 256 ,
#line 1572 "gram.y"
71 , - 33 , 40 , 41 , 155 , - 43 , - 27 , - 11 , 70 , 123 ,
#line 1572 "gram.y"
- 42 , - 42 , 41 , 72 , - 17 , - 34 , 74 , 73 , 123 , 69 ,
#line 1572 "gram.y"
43 , 43 , 41 , - 35 , - 35 , 41 , 41 , - 51 , - 40 , 41 ,
#line 1572 "gram.y"
- 11 , - 47 , - 35 , - 11 , - 37 , - 37 , 122 , -
#line 1572 "gram.y"
51 , - 40 , - 28 , - 30 , - 31 , 1 , - 9 , - 4 ,
#line 1572 "gram.y"
- 29 , 20 , 39 , 16 , 33 , 80 , 4 , 8 , - 34 , 3 , 7 , 28 ,
#line 1572 "gram.y"
19 , 10 , 74 , - 8 , 41 , - 33 , 41 , - 27 , 41 , - 45 ,
#line 1572 "gram.y"
73 , - 34 , - 35 , 41 , - 30 , 74 , 72 , 40 , - 49 , 40 ,
#line 1572 "gram.y"
- 49 , 40 , - 49 , 69 , - 56 , 69 , - 34 , 80 , - 53 ,
#line 1572 "gram.y"
41 , - 45 , - 11 , - 45 , - 11 , 81 , - 30 , - 34 ,
#line 1572 "gram.y"
- 30 , - 54 , - 30 , - 55 , - 34 , - 57 , - 30 ,
#line 1572 "gram.y"
41 , 12 , 41 , - 30 , - 30 , 69 , - 30 , 39 , 72 , - 30 ,
#line 1572 "gram.y"
- 34 , - 30 , - 49 , 72 , - 34 , 41 , - 30 } ;

#line 1618 "gram.y"
yytabelem yydef [431]= { 0 , - 2 , 1 , 2 , 3 , 4 , 5 , 6 , 7 , 0 , 0 ,
#line 1618 "gram.y"
20 , 33 , 30 , 99 , 63 , 0 , 0 , 0 , 29 , 31 , 32 , 0 , 0 , 238 ,
#line 1618 "gram.y"
239 , 242 , 54 , 0 , 0 , 0 , - 2 , 0 , 28 , 34 , 35 , 36 , 37 ,
#line 1618 "gram.y"
63 , 25 , 181 , 181 , 10 , 14 , 94 , - 2 , 106 , 181 , 245 , 90 , 91 ,
#line 1618 "gram.y"
95 , - 2 , 105 , 0 , 102 , 63 , 101 , 103 , 104 , 0 , 0 , 64 , 65 ,
#line 1618 "gram.y"
66 , 67 , 68 , 69 , 70 , 71 , 72 , 73 , 74 , 75 , 76 , 77 , 78 , 0 ,
#line 1618 "gram.y"
0 , 81 , 82 , 83 , 84 , 85 , 86 , 87 , 88 , 89 , 124 , 225 , 226 , 240 ,
#line 1618 "gram.y"
241 , 0 , 44 , 0 , 51 , 52 , 47 , 0 , 0 , 14 , 181 , 0 , 27 , 181 ,
#line 1618 "gram.y"
23 , 0 , 180 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 ,
#line 1618 "gram.y"
0 , 0 , 207 , 181 , 209 , 210 , 211 , 212 , 213 , 214 , 215 , 0 , 0 , 160 ,
#line 1618 "gram.y"
181 , 0 , 19 , 0 , 0 , 30 , 0 , 0 , 157 , 235 , 158 , 236 , 111 , 29 ,
#line 1618 "gram.y"
30 , 0 , 244 , 0 , 0 , 100 , 63 , 92 , 93 , 0 , 79 , 80 , 227 , 124 ,
#line 1618 "gram.y"
45 , 53 , 55 , 57 , 59 , 60 , 0 , 0 , 0 , 40 , 42 , 44 , 48 , 0 ,
#line 1618 "gram.y"
0 , 0 , 24 , 26 , 21 , 22 , 181 , 181 , 181 , 181 , 181 , 181 , 181 , 181 ,
#line 1618 "gram.y"
181 , 181 , 181 , 181 , 181 , 181 , 181 , 181 , 178 , 181 , 186 , 181 , 0 , 181 ,
#line 1618 "gram.y"
0 , 0 , 181 , 181 , 0 , 184 , 0 , 116 , 0 , 119 , 188 , 189 , 190 , 191 ,
#line 1618 "gram.y"
192 , 193 , 194 , 195 , 0 , 206 , 0 , 0 , 218 , 221 , 9 , 0 , 12 , -
#line 1618 "gram.y"
2 , 13 , 15 , 181 , 0 , 96 , 231 , 0 , 237 , 181 , 35 , 229 , 109 , 111 ,
#line 1618 "gram.y"
111 , 243 , 97 , 0 , 107 , 108 , 237 , 125 , 46 , 56 , 58 , 61 , 0 , -
#line 1618 "gram.y"
2 , - 2 , 38 , 44 , 181 , 0 , 0 , 0 , 8 , 11 , 162 , 163 , 164 ,
#line 1618 "gram.y"
165 , 166 , 167 , 168 , 169 , 170 , 171 , 172 , 173 , 174 , 175 , 176 , 0 , 0 ,
#line 1618 "gram.y"
0 , 198 , 0 , 200 , 0 , 202 , 203 , 0 , 205 , 0 , 0 , 216 , 0 , 0 ,
#line 1618 "gram.y"
228 , 116 , 0 , 224 , 119 , 119 , 0 , 208 , 217 , 0 , 161 , 181 , 131 , 0 ,
#line 1618 "gram.y"
0 , 0 , 181 , 232 , 0 , 234 , 159 , 113 , 181 , 110 , 112 , 0 , 0 , 62 ,
#line 1618 "gram.y"
41 , 43 , 39 , 49 , 0 , 181 , 0 , 197 , 199 , 201 , 204 , 182 , 183 , 219 ,
#line 1618 "gram.y"
222 , 185 , 118 , 117 , 187 , 121 , 120 , 0 , 196 , 220 , 223 , 181 , 127 , 0 ,
#line 1618 "gram.y"
0 , 142 , 143 , 144 , 0 , 0 , 0 , 0 , 215 , 153 , 0 , 133 , 134 , 135 ,
#line 1618 "gram.y"
181 , 0 , 138 , 132 , 16 , 17 , 0 , 233 , 230 , 0 , 98 , 50 , 177 , 179 ,
#line 1618 "gram.y"
0 , 126 , 130 , 140 , 0 , 181 , 181 , 181 , 148 , 181 , 151 , 181 , 155 , 136 ,
#line 1618 "gram.y"
137 , 181 , 18 , 114 , 115 , 122 , 123 , 0 , 145 , 0 , 147 , 181 , 150 , 181 ,
#line 1618 "gram.y"
0 , 181 , 0 , 0 , 181 , 128 , 181 , 152 , 181 , 156 , 0 , 141 , 146 , 0 ,
#line 1618 "gram.y"
154 , 139 , 181 , 0 , 181 , 149 } ;

#line 1664 "gram.y"
struct _C13 {	/* sizeof _C13 == 8 */
char *__C13_t_name ;

#line 1664 "gram.y"
int __C13_t_val ;
};

#line 1664 "gram.y"
typedef struct _C13 yytoktype ;

#line 2026 "gram.y"
int yydebug = 0 ;

#line 2036 "gram.y"
union _C10 yyv [300];
int yys [300];

#line 2039 "gram.y"
union _C10 *yypv = 0 ;
int *yyps = 0 ;

#line 2042 "gram.y"
int yystate = 0 ;
int yytmp = 0 ;

#line 2045 "gram.y"
int yynerrs = 0 ;
int yyerrflag = 0 ;
int yychar = 0 ;

#line 2055 "gram.y"
extern int yyparse ()
#line 2056 "gram.y"
{ 
#line 2057 "gram.y"
register union _C10 *_au1_yypvt ;

#line 2058 "gram.y"
struct slist *_au0__Xthis__ctor_slist ;

#line 2058 "gram.y"
struct block *_au0__Xthis__ctor_block ;

#line 2058 "gram.y"
struct estmt *_au0__Xthis__ctor_estmt ;

#line 2058 "gram.y"
struct lstmt *_au0__Xthis__ctor_lstmt ;

#line 2058 "gram.y"
struct ifstmt *_au0__Xthis__ctor_ifstmt ;

#line 2058 "gram.y"
struct forstmt *_au0__Xthis__ctor_forstmt ;

#line 2058 "gram.y"
struct elist *_au0__Xthis__ctor_elist ;

#line 2058 "gram.y"
Pexpr _au1__Xe__ctor_elist ;

#line 2058 "gram.y"
Pexpr _au1__Xe_add_elist ;

#line 2058 "gram.y"
struct qexpr *_au0__Xthis__ctor_qexpr ;

#line 2058 "gram.y"
struct texpr *_au0__Xthis__ctor_texpr ;

#line 2058 "gram.y"
Ptype _au1__Xtt__ctor_texpr ;

#line 2058 "gram.y"
struct ref *_au0__Xthis__ctor_ref ;

#line 2058 "gram.y"
Pname _au1__Xb__ctor_ref ;

#line 2058 "gram.y"
struct ptr *_au0__Xthis__ctor_ptr ;

#line 2058 "gram.y"
struct vec *_au0__Xthis__ctor_vec ;

#line 2062 "gram.y"
yypv = (& (yyv [-1]));
yyps = (& (yys [-1]));
yystate = 0 ;
yytmp = 0 ;
yynerrs = 0 ;
yyerrflag = 0 ;
yychar = -1;

#line 2070 "gram.y"
goto yystack ;
{ 
#line 2072 "gram.y"
register union _C10 *_au2_yy_pv ;
register int *_au2_yy_ps ;
register int _au2_yy_state ;
register int _au2_yy_n ;

#line 2081 "gram.y"
yynewstate :
#line 2082 "gram.y"
_au2_yy_pv = yypv ;
_au2_yy_ps = yyps ;
_au2_yy_state = yystate ;
goto yy_newstate ;

#line 2091 "gram.y"
yystack :
#line 2092 "gram.y"
_au2_yy_pv = yypv ;
_au2_yy_ps = yyps ;
_au2_yy_state = yystate ;

#line 2099 "gram.y"
yy_stack :
#line 2131 "gram.y"
if ((++ _au2_yy_ps )>= (& (yys [300 ])))
#line 2132 "gram.y"
{ 
#line 2133 "gram.y"
yyerror ( "yacc stack overflow") ;
return 1 ;
}
(*_au2_yy_ps )= _au2_yy_state ;
(*(++ _au2_yy_pv ))= yyval ;

#line 2142 "gram.y"
yy_newstate :
#line 2143 "gram.y"
if ((_au2_yy_n = (yypact [_au2_yy_state ]))<= -1000)
#line 2144 "gram.y"
goto yydefault ;

#line 2151 "gram.y"
if ((yychar < 0 )&& ((yychar = lalex ( ) )< 0 ))
#line 2152 "gram.y"
yychar = 0 ;

#line 2175 "gram.y"
if (((_au2_yy_n += yychar )< 0 )|| (_au2_yy_n >= 1573 ))
#line 2176 "gram.y"
goto yydefault ;
if ((yychk [_au2_yy_n = (yyact [_au2_yy_n ])])== yychar )
#line 2178 "gram.y"
{ 
#line 2179 "gram.y"
yychar = -1;
yyval = yylval ;
_au2_yy_state = _au2_yy_n ;
if (yyerrflag > 0 )
#line 2183 "gram.y"
yyerrflag -- ;
goto yy_stack ;
}

#line 2187 "gram.y"
yydefault :
#line 2188 "gram.y"
if ((_au2_yy_n = (yydef [_au2_yy_state ]))== -2)
#line 2189 "gram.y"
{ 
#line 2193 "gram.y"
if ((yychar < 0 )&& ((yychar = lalex ( ) )< 0 ))
#line 2194 "gram.y"
yychar = 0 ;

#line 2224 "gram.y"
{ 
#line 2225 "gram.y"
register int *_au4_yyxi ;

#line 2225 "gram.y"
_au4_yyxi = yyexca ;

#line 2227 "gram.y"
while (((*_au4_yyxi )!= -1)|| ((_au4_yyxi [1 ])!= _au2_yy_state ))
#line 2229 "gram.y"
{ 
#line 2230 "gram.y"
_au4_yyxi += 2 ;
}
while (((*(_au4_yyxi += 2 ))>= 0 )&& ((*_au4_yyxi )!= yychar ))
#line 2234 "gram.y"
;
if ((_au2_yy_n = (_au4_yyxi [1 ]))< 0 )
#line 2236 "gram.y"
return (int )0 ;
}
}

#line 2243 "gram.y"
if (_au2_yy_n == 0 )
#line 2244 "gram.y"
{ 
#line 2246 "gram.y"
switch (yyerrflag )
#line 2247 "gram.y"
{ 
#line 2248 "gram.y"
case 0 : 
#line 2249 "gram.y"
yyerror ( "syntax error") ;
goto skip_init ;
yyerrlab :
#line 2256 "gram.y"
_au2_yy_pv = yypv ;
_au2_yy_ps = yyps ;
_au2_yy_state = yystate ;
yynerrs ++ ;
skip_init :
#line 2261 "gram.y"
case 1 : 
#line 2262 "gram.y"
case 2 : 
#line 2264 "gram.y"
yyerrflag = 3 ;

#line 2269 "gram.y"
while (_au2_yy_ps >= yys )
#line 2270 "gram.y"
{ 
#line 2271 "gram.y"
_au2_yy_n = ((yypact [*_au2_yy_ps ])+ 256 );
if (((_au2_yy_n >= 0 )&& (_au2_yy_n < 1573 ))&& ((yychk [yyact [_au2_yy_n ]])== 256 ))
#line 2273 "gram.y"
{ 
#line 2277 "gram.y"
_au2_yy_state = (yyact [_au2_yy_n ]);
goto yy_stack ;
}

#line 2291 "gram.y"
_au2_yy_ps -- ;
_au2_yy_pv -- ;
}

#line 2298 "gram.y"
return 1 ;
case 3 : 
#line 2334 "gram.y"
if (yychar == 0 )
#line 2335 "gram.y"
return 1 ;
yychar = -1;
goto yy_newstate ;
}
}

#line 2354 "gram.y"
yytmp = _au2_yy_n ;
_au1_yypvt = _au2_yy_pv ;

#line 2368 "gram.y"
{ 
#line 2370 "gram.y"
register int _au3_yy_len ;

#line 2370 "gram.y"
_au3_yy_len = (yyr2 [_au2_yy_n ]);

#line 2372 "gram.y"
if (! (_au3_yy_len & 01 ))
#line 2373 "gram.y"
{ 
#line 2374 "gram.y"
_au3_yy_len >>= 1 ;
yyval = ((_au2_yy_pv -= _au3_yy_len )[1 ]);

#line 2377 "gram.y"
_au2_yy_state = (((yypgo [_au2_yy_n = (yyr1 [_au2_yy_n ])])+ (*(_au2_yy_ps -= _au3_yy_len )))+ 1 );
if ((_au2_yy_state >= 1573 )|| ((yychk [_au2_yy_state = (yyact [_au2_yy_state ])])!= (- _au2_yy_n )))
#line 2381 "gram.y"
{ 
#line 2382 "gram.y"
_au2_yy_state = (yyact [yypgo [_au2_yy_n ]]);
}
goto yy_stack ;
}
_au3_yy_len >>= 1 ;
yyval = ((_au2_yy_pv -= _au3_yy_len )[1 ]);

#line 2389 "gram.y"
_au2_yy_state = (((yypgo [_au2_yy_n = (yyr1 [_au2_yy_n ])])+ (*(_au2_yy_ps -= _au3_yy_len )))+ 1 );
if ((_au2_yy_state >= 1573 )|| ((yychk [_au2_yy_state = (yyact [_au2_yy_state ])])!= (- _au2_yy_n )))
#line 2392 "gram.y"
{ 
#line 2393 "gram.y"
_au2_yy_state = (yyact [yypgo [_au2_yy_n ]]);
}
}

#line 2397 "gram.y"
yystate = _au2_yy_state ;
yyps = _au2_yy_ps ;
yypv = _au2_yy_pv ;
}

#line 2404 "gram.y"
switch (yytmp )
#line 2405 "gram.y"
{ 
#line 2407 "gram.y"
case 1 : 
#line 308 "gram.y"
{ return 2 ;
}

#line 308 "gram.y"
break ;
case 2 : { return 1 ;
}

#line 309 "gram.y"
break ;
case 3 : { return (int )0 ;
}

#line 310 "gram.y"
break ;
case 4 : 
#line 314 "gram.y"
{ modified_tn = 0 ;

#line 314 "gram.y"
if ((_au1_yypvt [- 0 ]). __C10_pn == 0 )yyval . __C10_i = 1 ;
}

#line 314 "gram.y"
break ;
case 5 : 
#line 316 "gram.y"
{ goto mod ;
}

#line 316 "gram.y"
break ;
case 6 : 
#line 318 "gram.y"
{ goto mod ;
}

#line 318 "gram.y"
break ;
case 7 : 
#line 320 "gram.y"
{ mod :if (modified_tn ){ 
#line 321 "gram.y"
restore ( ) ;
modified_tn = 0 ;
}
}

#line 324 "gram.y"
break ;
case 8 : 
#line 326 "gram.y"
{ Pname _au3_n ;

#line 326 "gram.y"
_au3_n = (struct name *)_name__ctor ( (struct name *)0 , make_name ( (unsigned char )'A' ) ) ;
_au3_n -> _expr__O2.__C2_tp = (struct type *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )1 , (struct name *)0 ) ;
(((struct basetype *)_au3_n -> _expr__O2.__C2_tp ))-> _basetype_b_name = (((struct name *)(_au1_yypvt [-2]). __C10_s ));
yyval . __C10_p = (struct node *)_au3_n ;
}

#line 330 "gram.y"
break ;
case 9 : 
#line 334 "gram.y"
{ errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"T ofIdE too complicated (useTdef or leave out theIr)", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ,
#line 334 "gram.y"
(struct ea *)ea0 ) ;
goto fix ;
}

#line 336 "gram.y"
break ;
case 10 : 
#line 338 "gram.y"
{ Pname _au3_n ;
Ptype _au3_t ;
fix :
#line 341 "gram.y"
if ((_au3_n = (_au1_yypvt [-1]). __C10_pn )== 0 ){ 
#line 342 "gram.y"
error ( (char *)"syntax error:TX", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ,
#line 342 "gram.y"
(struct ea *)ea0 ) ;
yyval . __C10_p = (struct node *)_name_normalize ( _au3_n , ((struct basetype *)defa_type ), (struct block *)0 , (char )0 ) ;
}
else if ((_au3_t = _au3_n -> _expr__O2.__C2_tp )== 0 ){ 
#line 346 "gram.y"
{ 
#line 1226 "gram.y"
struct ea _au0__V14 ;

#line 346 "gram.y"
error ( (char *)"TX for%n", (struct ea *)( ( ((& _au0__V14 )-> _ea__O1.__C1_p = ((char *)_au3_n )), (((& _au0__V14 )))) )
#line 346 "gram.y"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
yyval . __C10_p = (struct node *)_name_normalize ( _au3_n , ((struct basetype *)defa_type ), (struct block *)0 , (char )0 ) ;
} }
else if (_au3_t -> _node_base == 108 ){ 
#line 350 "gram.y"
if ((((struct fct *)_au3_t ))-> _fct_returns == 0 )
#line 351 "gram.y"
yyval . __C10_p = (struct node *)_name_normalize (
#line 351 "gram.y"
_au3_n , ((struct basetype *)defa_type ), ((struct block *)0 ), (char )0 ) ;
else 
#line 353 "gram.y"
yyval . __C10_p = (struct node *)_name_normalize ( _au3_n , ((struct basetype *)0 ), (struct block *)0 , (char )0 ) ;
}
else { 
#line 356 "gram.y"
{ 
#line 1226 "gram.y"
struct ea _au0__V15 ;

#line 1226 "gram.y"
struct ea _au0__V16 ;

#line 356 "gram.y"
error ( (char *)"syntax error:TX for%k%n", (struct ea *)( ( ((& _au0__V15 )-> _ea__O1.__C1_i = ((int )_au3_t -> _node_base )), (((& _au0__V15 ))))
#line 356 "gram.y"
) , (struct ea *)( ( ((& _au0__V16 )-> _ea__O1.__C1_p = ((char *)_au3_n )), (((& _au0__V16 )))) ) ,
#line 356 "gram.y"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
yyval . __C10_p = (struct node *)_name_normalize ( _au3_n , ((struct basetype *)defa_type ), (struct block *)0 , (char )0 ) ;
} }
}

#line 359 "gram.y"
break ;
case 11 : 
#line 364 "gram.y"
{ Pname _au3_n ;

#line 364 "gram.y"
_au3_n = _name_normalize ( (_au1_yypvt [-3]). __C10_pn , ((struct basetype *)(_au1_yypvt [-4]). __C10_p ), ((struct block *)(_au1_yypvt [- 0 ]). __C10_p ), (char )0 ) ;
#line 364 "gram.y"

#line 365 "gram.y"
_fct_argdcl ( ((struct fct *)_au3_n -> _expr__O2.__C2_tp ), name_unlist ( (_au1_yypvt [-2]). __C10_nl ) , _au3_n ) ;
(((struct fct *)_au3_n -> _expr__O2.__C2_tp ))-> _fct_f_init = (_au1_yypvt [-1]). __C10_pn ;
yyval . __C10_p = (struct node *)_au3_n ;
}

#line 368 "gram.y"
break ;
case 12 : 
#line 372 "gram.y"
{ Pname _au3_n ;

#line 372 "gram.y"
_au3_n = _name_normalize ( (_au1_yypvt [-3]). __C10_pn , ((struct basetype *)defa_type ), ((struct block *)(_au1_yypvt [- 0 ]). __C10_p ), (char )0 ) ;
_fct_argdcl ( ((struct fct *)_au3_n -> _expr__O2.__C2_tp ), name_unlist ( (_au1_yypvt [-2]). __C10_nl ) , _au3_n ) ;
(((struct fct *)_au3_n -> _expr__O2.__C2_tp ))-> _fct_f_init = (_au1_yypvt [-1]). __C10_pn ;
yyval . __C10_p = (struct node *)_au3_n ;
}

#line 376 "gram.y"
break ;
case 13 : 
#line 380 "gram.y"
{ yyval . __C10_p = (_au1_yypvt [- 0 ]). __C10_p ;
}

#line 380 "gram.y"
break ;
case 14 : 
#line 382 "gram.y"
{ yyval . __C10_p = 0 ;
}

#line 382 "gram.y"
break ;
case 16 : 
#line 387 "gram.y"
{ yyval . __C10_pn = (_au1_yypvt [- 0 ]). __C10_pn ;

#line 387 "gram.y"
yyval . __C10_pn -> _name_n_list = (_au1_yypvt [-2]). __C10_pn ;
}

#line 387 "gram.y"
break ;
case 17 : 
#line 391 "gram.y"
{ yyval . __C10_pn = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
yyval . __C10_pn -> _expr__O4.__C4_n_initializer = (_au1_yypvt [-1]). __C10_pe ;
}

#line 393 "gram.y"
break ;
case 18 : 
#line 395 "gram.y"
{ yyval . __C10_pn = (_au1_yypvt [-3]). __C10_pn ;
yyval . __C10_pn -> _expr__O4.__C4_n_initializer = (_au1_yypvt [-1]). __C10_pe ;
}

#line 397 "gram.y"
break ;
case 19 : 
#line 406 "gram.y"
{ if ((_au1_yypvt [- 0 ]). __C10_pn == 0 )
#line 407 "gram.y"
error ( (char *)"badAD", (struct ea *)ea0 , (struct ea *)ea0 ,
#line 407 "gram.y"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
else if ((_au1_yypvt [- 0 ]). __C10_pn -> _expr__O2.__C2_tp -> _node_base == 108 )
#line 409 "gram.y"
{ 
#line 1226 "gram.y"
struct ea _au0__V17 ;

#line 409 "gram.y"
error ( (char *)"FD inAL (%n)", (struct ea *)( ( ((& _au0__V17 )-> _ea__O1.__C1_p = ((char *)(_au1_yypvt [- 0 ]). __C10_pn )), (((&
#line 409 "gram.y"
_au0__V17 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if ((_au1_yypvt [-1]). __C10_p )
#line 411 "gram.y"
( ((_au1_yypvt [-1]). __C10_nl -> _nlist_tail -> _name_n_list = (_au1_yypvt [- 0 ]). __C10_pn ), ((_au1_yypvt [-1]). __C10_nl ->
#line 411 "gram.y"
_nlist_tail = (_au1_yypvt [- 0 ]). __C10_pn )) ;
else 
#line 413 "gram.y"
yyval . __C10_nl = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , (_au1_yypvt [- 0 ]). __C10_pn ) ;
}

#line 414 "gram.y"
break ;
case 20 : 
#line 416 "gram.y"
{ yyval . __C10_p = 0 ;
}

#line 416 "gram.y"
break ;
case 22 : 
#line 421 "gram.y"
{ yyval . __C10_p = (struct node *)(_au1_yypvt [-2]). __C10_pn ;
yyval . __C10_pn -> _expr__O2.__C2_tp = (struct type *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )114 , (_au1_yypvt [- 0 ]). __C10_pn ) ;
#line 422 "gram.y"
}
break ;
case 23 : 
#line 425 "gram.y"
{ yyval . __C10_p = (struct node *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
yyval . __C10_pn -> _expr__O2.__C2_tp = (struct type *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )114 , (_au1_yypvt [- 0 ]). __C10_pn ) ;
#line 426 "gram.y"
}
break ;
case 24 : 
#line 429 "gram.y"
{ Pexpr _au3_e ;

#line 429 "gram.y"
_au3_e = (_au1_yypvt [- 0 ]). __C10_pe ;
if (_au3_e == dummy )error ( (char *)"emptyIr", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 430 "gram.y"

#line 431 "gram.y"
(_au1_yypvt [-2]). __C10_pn -> _expr__O4.__C4_n_initializer = _au3_e ;
}

#line 432 "gram.y"
break ;
case 25 : 
#line 436 "gram.y"
{ if ((_au1_yypvt [- 0 ]). __C10_p )yyval . __C10_nl = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , (_au1_yypvt [- 0 ]).
#line 436 "gram.y"
__C10_pn ) ;
}

#line 436 "gram.y"
break ;
case 26 : 
#line 438 "gram.y"
{ if ((_au1_yypvt [-2]). __C10_p )
#line 439 "gram.y"
if ((_au1_yypvt [- 0 ]). __C10_p )
#line 440 "gram.y"
( ((_au1_yypvt [-2]). __C10_nl -> _nlist_tail -> _name_n_list = (_au1_yypvt [-
#line 440 "gram.y"
0 ]). __C10_pn ), ((_au1_yypvt [-2]). __C10_nl -> _nlist_tail = (_au1_yypvt [- 0 ]). __C10_pn )) ;
else 
#line 442 "gram.y"
error ( (char *)"DL syntax", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
else { 
#line 444 "gram.y"
if ((_au1_yypvt [- 0 ]). __C10_p )yyval . __C10_nl = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , (_au1_yypvt [- 0 ]). __C10_pn )
#line 444 "gram.y"
;
error ( (char *)"DL syntax", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
}
}

#line 447 "gram.y"
break ;
case 27 : 
#line 450 "gram.y"
{ yyval . __C10_p = (struct node *)_name_normalize ( name_unlist ( (_au1_yypvt [-1]). __C10_nl ) , ((struct basetype *)(_au1_yypvt [-2]). __C10_p ),
#line 450 "gram.y"
(struct block *)0 , (char )0 ) ;
}

#line 450 "gram.y"
break ;
case 28 : { yyval . __C10_p = (struct node *)_basetype_aggr ( (_au1_yypvt [-1]). __C10_pb ) ;
}

#line 451 "gram.y"
break ;
case 29 : 
#line 455 "gram.y"
{ yyval . __C10_p = (struct node *)_basetype__ctor ( (struct basetype *)0 , (_au1_yypvt [- 0 ]). __C10_t , (struct name *)0 )
#line 455 "gram.y"
;
}

#line 455 "gram.y"
break ;
case 30 : { yyval . __C10_p = (struct node *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )97 , (_au1_yypvt [- 0 ]).
#line 456 "gram.y"
__C10_pn ) ;
}

#line 456 "gram.y"
break ;
case 34 : 
#line 462 "gram.y"
{ yyval . __C10_p = (struct node *)_basetype_type_adj ( (_au1_yypvt [-1]). __C10_pb , (_au1_yypvt [- 0 ]). __C10_t ) ;
}

#line 462 "gram.y"
break ;
case 35 : { yyval . __C10_p = (struct node *)_basetype_name_adj ( (_au1_yypvt [-1]). __C10_pb , (_au1_yypvt [- 0 ]). __C10_pn ) ;
}

#line 463 "gram.y"
break ;
case 36 : { yyval . __C10_p = (struct node *)_basetype_base_adj ( (_au1_yypvt [-1]). __C10_pb , (_au1_yypvt [- 0 ]). __C10_pb ) ;
}

#line 464 "gram.y"
break ;
case 37 : { yyval . __C10_p = (struct node *)_basetype_base_adj ( (_au1_yypvt [-1]). __C10_pb , (_au1_yypvt [- 0 ]). __C10_pb ) ;
}

#line 465 "gram.y"
break ;
case 38 : 
#line 474 "gram.y"
{ yyval . __C10_p = (struct node *)end_enum ( (struct name *)0 , (_au1_yypvt [-1]). __C10_pn ) ;
}

#line 474 "gram.y"
break ;
case 39 : { yyval . __C10_p = (struct node *)end_enum ( (_au1_yypvt [-3]). __C10_pn , (_au1_yypvt [-1]). __C10_pn ) ;
}

#line 475 "gram.y"
break ;
case 40 : 
#line 479 "gram.y"
{ if ((_au1_yypvt [- 0 ]). __C10_p )yyval . __C10_nl = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , (_au1_yypvt [- 0 ]).
#line 479 "gram.y"
__C10_pn ) ;
}

#line 479 "gram.y"
break ;
case 41 : 
#line 481 "gram.y"
{ if ((_au1_yypvt [- 0 ]). __C10_p )
#line 482 "gram.y"
if ((_au1_yypvt [-2]). __C10_p )
#line 483 "gram.y"
( ((_au1_yypvt [-2]). __C10_nl -> _nlist_tail -> _name_n_list = (_au1_yypvt [-
#line 483 "gram.y"
0 ]). __C10_pn ), ((_au1_yypvt [-2]). __C10_nl -> _nlist_tail = (_au1_yypvt [- 0 ]). __C10_pn )) ;
else 
#line 485 "gram.y"
yyval . __C10_nl = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , (_au1_yypvt [- 0 ]). __C10_pn ) ;
}

#line 486 "gram.y"
break ;
case 42 : 
#line 490 "gram.y"
{ yyval . __C10_p = (struct node *)(_au1_yypvt [- 0 ]). __C10_pn ;

#line 490 "gram.y"
yyval . __C10_pn -> _expr__O2.__C2_tp = (struct type *)moe_type ;
}

#line 490 "gram.y"
break ;
case 43 : 
#line 492 "gram.y"
{ yyval . __C10_p = (struct node *)(_au1_yypvt [-2]). __C10_pn ;
yyval . __C10_pn -> _expr__O2.__C2_tp = (struct type *)moe_type ;
yyval . __C10_pn -> _expr__O4.__C4_n_initializer = (_au1_yypvt [- 0 ]). __C10_pe ;
}

#line 495 "gram.y"
break ;
case 44 : 
#line 497 "gram.y"
{ yyval . __C10_p = 0 ;
}

#line 497 "gram.y"
break ;
case 45 : 
#line 502 "gram.y"
{ 
#line 503 "gram.y"
ccl -> _classdef_mem_list = name_unlist ( (_au1_yypvt [-1]). __C10_nl ) ;
end_cl ( ) ;
}

#line 505 "gram.y"
break ;
case 46 : 
#line 507 "gram.y"
{ 
#line 508 "gram.y"
ccl -> _classdef_mem_list = name_unlist ( (_au1_yypvt [-2]). __C10_nl ) ;
end_cl ( ) ;
error ( (char *)"`;' or declaratorX afterCD", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
back = (_au1_yypvt [- 0 ]). __C10_t ;
}
break ;
case 47 : 
#line 517 "gram.y"
{ yyval . __C10_p = (struct node *)start_cl ( (_au1_yypvt [-1]). __C10_t , (struct name *)0 , (struct name *)0 ) ;
#line 517 "gram.y"
}

#line 517 "gram.y"
break ;
case 48 : 
#line 519 "gram.y"
{ yyval . __C10_p = (struct node *)start_cl ( (_au1_yypvt [-2]). __C10_t , (_au1_yypvt [-1]). __C10_pn , (struct name *)0 ) ;
#line 519 "gram.y"
}

#line 519 "gram.y"
break ;
case 49 : 
#line 521 "gram.y"
{ yyval . __C10_p = (struct node *)start_cl ( (_au1_yypvt [-4]). __C10_t , (_au1_yypvt [-3]). __C10_pn , (_au1_yypvt [-1]). __C10_pn ) ;
#line 521 "gram.y"

#line 522 "gram.y"
if ((_au1_yypvt [-4]). __C10_t == 32 )ccl -> _classdef_pubbase = 1 ;
}

#line 523 "gram.y"
break ;
case 50 : 
#line 525 "gram.y"
{ 
#line 526 "gram.y"
yyval . __C10_p = (struct node *)start_cl ( (_au1_yypvt [-5]). __C10_t , (_au1_yypvt [-4]). __C10_pn , (_au1_yypvt [-1]). __C10_pn ) ;
#line 526 "gram.y"

#line 527 "gram.y"
ccl -> _classdef_pubbase = 1 ;
}

#line 528 "gram.y"
break ;
case 51 : 
#line 550 "gram.y"
{ yyval . __C10_p = (struct node *)(_au1_yypvt [- 0 ]). __C10_pn ;
}

#line 550 "gram.y"
break ;
case 53 : 
#line 555 "gram.y"
{ if ((_au1_yypvt [- 0 ]). __C10_p ){ 
#line 556 "gram.y"
if ((_au1_yypvt [-1]). __C10_p )
#line 557 "gram.y"
_nlist_add_list ( (_au1_yypvt [-1]). __C10_nl , (_au1_yypvt [- 0 ]).
#line 557 "gram.y"
__C10_pn ) ;
else 
#line 559 "gram.y"
yyval . __C10_nl = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , (_au1_yypvt [- 0 ]). __C10_pn ) ;
}
}

#line 561 "gram.y"
break ;
case 54 : 
#line 563 "gram.y"
{ yyval . __C10_p = 0 ;
}

#line 563 "gram.y"
break ;
case 61 : 
#line 572 "gram.y"
{ yyval . __C10_p = (struct node *)_name__ctor ( (struct name *)0 , (char *)0 ) ;

#line 572 "gram.y"
yyval . __C10_pn -> _node_base = (_au1_yypvt [-1]). __C10_t ;
}

#line 572 "gram.y"
break ;
case 62 : 
#line 574 "gram.y"
{ Pname _au3_n ;

#line 574 "gram.y"
_au3_n = (((_au1_yypvt [-1]). __C10_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 , (_au1_yypvt [-1]). __C10_pn -> _expr__O3.__C3_string ) : (_au1_yypvt [-1]). __C10_pn );
#line 574 "gram.y"

#line 575 "gram.y"
_au3_n -> _name__O6.__C6_n_qualifier = (_au1_yypvt [-2]). __C10_pn ;
_au3_n -> _node_base = 25 ;
yyval . __C10_p = (struct node *)_au3_n ;
}

#line 578 "gram.y"
break ;
case 63 : 
#line 597 "gram.y"
{ yyval . __C10_p = (struct node *)(_au1_yypvt [- 0 ]). __C10_pn ;
}

#line 597 "gram.y"
break ;
case 64 : 
#line 599 "gram.y"
{ yyval . __C10_p = (struct node *)(((_au1_yypvt [- 0 ]). __C10_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 ,
#line 599 "gram.y"
(_au1_yypvt [- 0 ]). __C10_pn -> _expr__O3.__C3_string ) : (_au1_yypvt [- 0 ]). __C10_pn );
yyval . __C10_pn -> _name_n_oper = 162 ;
}

#line 601 "gram.y"
break ;
case 65 : 
#line 603 "gram.y"
{ yyval . __C10_p = (struct node *)_name__ctor ( (struct name *)0 , oper_name ( (_au1_yypvt [- 0 ]). __C10_t ) )
#line 603 "gram.y"
;
yyval . __C10_pn -> _name_n_oper = (_au1_yypvt [- 0 ]). __C10_t ;
}

#line 605 "gram.y"
break ;
case 66 : 
#line 607 "gram.y"
{ Pname _au3_n ;

#line 607 "gram.y"
_au3_n = (_au1_yypvt [- 0 ]). __C10_pn ;
_au3_n -> _expr__O3.__C3_string = "_type";
_au3_n -> _name_n_oper = 97 ;
_au3_n -> _expr__O4.__C4_n_initializer = (((struct expr *)_au3_n -> _expr__O2.__C2_tp ));
_au3_n -> _expr__O2.__C2_tp = 0 ;
yyval . __C10_p = (struct node *)_au3_n ;
}

#line 613 "gram.y"
break ;
case 79 : 
#line 628 "gram.y"
{ yyval . __C10_t = 109 ;
}

#line 628 "gram.y"
break ;
case 80 : { yyval . __C10_t = 111 ;
}

#line 629 "gram.y"
break ;
case 86 : 
#line 635 "gram.y"
{ yyval . __C10_t = 23 ;
}

#line 635 "gram.y"
break ;
case 87 : { yyval . __C10_t = 9 ;
}

#line 636 "gram.y"
break ;
case 88 : { yyval . __C10_t = 44 ;
}

#line 637 "gram.y"
break ;
case 89 : { yyval . __C10_t = 45 ;
}

#line 638 "gram.y"
break ;
case 92 : 
#line 643 "gram.y"
{ error ( (char *)"CNs do not nest", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
#line 643 "gram.y"
;
}

#line 643 "gram.y"
break ;
case 93 : { error ( (char *)"CNs do not nest", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
#line 644 "gram.y"
;
}

#line 644 "gram.y"
break ;
case 94 : 
#line 649 "gram.y"
{ (((struct fct *)(_au1_yypvt [- 0 ]). __C10_p ))-> _fct_returns = (_au1_yypvt [-1]). __C10_pn -> _expr__O2.__C2_tp ;
(_au1_yypvt [-1]). __C10_pn -> _expr__O2.__C2_tp = (_au1_yypvt [- 0 ]). __C10_pt ;
}

#line 651 "gram.y"
break ;
case 95 : 
#line 653 "gram.y"
{ Pname _au3_n ;

#line 653 "gram.y"
_au3_n = (_au1_yypvt [-1]). __C10_pn ;
yyval . __C10_p = (struct node *)((_au3_n -> _node_base == 123 )? _name__ctor ( (struct name *)0 , _au3_n -> _expr__O3.__C3_string ) : _au3_n );
if (ccl && strcmp ( (char *)_au3_n -> _expr__O3.__C3_string , (char *)ccl -> _classdef_string ) )_name_hide ( _au3_n ) ;
yyval . __C10_pn -> _name_n_oper = 123 ;
(((struct fct *)(_au1_yypvt [- 0 ]). __C10_p ))-> _fct_returns = yyval . __C10_pn -> _expr__O2.__C2_tp ;
yyval . __C10_pn -> _expr__O2.__C2_tp = (_au1_yypvt [- 0 ]). __C10_pt ;
}

#line 659 "gram.y"
break ;
case 96 : 
#line 665 "gram.y"
{ TOK _au3_k ;
Pname _au3_l ;

#line 665 "gram.y"
_au3_k = 1 ;
_au3_l = (_au1_yypvt [-1]). __C10_pn ;
if (fct_void && (_au3_l == 0 ))_au3_k = 0 ;
(_au1_yypvt [-3]). __C10_pn -> _expr__O2.__C2_tp = (struct type *)_fct__ctor ( (struct fct *)0 , (_au1_yypvt [-3]). __C10_pn -> _expr__O2.__C2_tp , _au3_l , _au3_k ) ;
}

#line 669 "gram.y"
break ;
case 97 : 
#line 671 "gram.y"
{ TOK _au3_k ;
Pname _au3_l ;

#line 671 "gram.y"
_au3_k = 1 ;
_au3_l = (_au1_yypvt [-1]). __C10_pn ;
if (fct_void && (_au3_l == 0 ))_au3_k = 0 ;
yyval . __C10_p = (struct node *)(((_au1_yypvt [-3]). __C10_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 , (_au1_yypvt [-3]). __C10_pn -> _expr__O3.__C3_string ) :
#line 674 "gram.y"
(_au1_yypvt [-3]). __C10_pn );
yyval . __C10_pn -> _name_n_oper = 123 ;
yyval . __C10_pn -> _expr__O2.__C2_tp = (struct type *)_fct__ctor ( (struct fct *)0 , (struct type *)0 , _au3_l , _au3_k ) ;
}

#line 677 "gram.y"
break ;
case 98 : 
#line 679 "gram.y"
{ memptrdcl ( (_au1_yypvt [-3]). __C10_pn , (_au1_yypvt [-5]). __C10_pn , (_au1_yypvt [- 0 ]). __C10_pt , (_au1_yypvt [-2]). __C10_pn ) ;
#line 679 "gram.y"

#line 680 "gram.y"
yyval . __C10_p = (_au1_yypvt [-2]). __C10_p ;
}

#line 681 "gram.y"
break ;
case 100 : 
#line 684 "gram.y"
{ yyval . __C10_p = (struct node *)(((_au1_yypvt [- 0 ]). __C10_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 ,
#line 684 "gram.y"
(_au1_yypvt [- 0 ]). __C10_pn -> _expr__O3.__C3_string ) : (_au1_yypvt [- 0 ]). __C10_pn );
yyval . __C10_pn -> _name__O6.__C6_n_qualifier = (_au1_yypvt [-2]). __C10_pn ;
}

#line 686 "gram.y"
break ;
case 101 : 
#line 688 "gram.y"
{ yyval . __C10_p = (_au1_yypvt [- 0 ]). __C10_p ;
set_scope ( (_au1_yypvt [-1]). __C10_pn ) ;
yyval . __C10_pn -> _name__O6.__C6_n_qualifier = (_au1_yypvt [-1]). __C10_pn ;
}

#line 691 "gram.y"
break ;
case 102 : 
#line 693 "gram.y"
{ yyval . __C10_p = (struct node *)(((_au1_yypvt [- 0 ]). __C10_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 ,
#line 693 "gram.y"
(_au1_yypvt [- 0 ]). __C10_pn -> _expr__O3.__C3_string ) : (_au1_yypvt [- 0 ]). __C10_pn );
set_scope ( (_au1_yypvt [-1]). __C10_pn ) ;
yyval . __C10_pn -> _name_n_oper = 123 ;
yyval . __C10_pn -> _name__O6.__C6_n_qualifier = (_au1_yypvt [-1]). __C10_pn ;
}

#line 697 "gram.y"
break ;
case 103 : 
#line 699 "gram.y"
{ (((struct ptr *)(_au1_yypvt [-1]). __C10_p ))-> _pvtyp_typ = (_au1_yypvt [- 0 ]). __C10_pn -> _expr__O2.__C2_tp ;
(_au1_yypvt [- 0 ]). __C10_pn -> _expr__O2.__C2_tp = (_au1_yypvt [-1]). __C10_pt ;
yyval . __C10_p = (_au1_yypvt [- 0 ]). __C10_p ;
}

#line 702 "gram.y"
break ;
case 104 : 
#line 704 "gram.y"
{ yyval . __C10_p = (struct node *)(((_au1_yypvt [- 0 ]). __C10_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 ,
#line 704 "gram.y"
(_au1_yypvt [- 0 ]). __C10_pn -> _expr__O3.__C3_string ) : (_au1_yypvt [- 0 ]). __C10_pn );
yyval . __C10_pn -> _name_n_oper = 123 ;
_name_hide ( (_au1_yypvt [- 0 ]). __C10_pn ) ;
yyval . __C10_pn -> _expr__O2.__C2_tp = (_au1_yypvt [-1]). __C10_pt ;
}

#line 708 "gram.y"
break ;
case 105 : 
#line 710 "gram.y"
{ yyval . __C10_p = (struct node *)(((_au1_yypvt [-1]). __C10_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 , (_au1_yypvt [-1]).
#line 710 "gram.y"
__C10_pn -> _expr__O3.__C3_string ) : (_au1_yypvt [-1]). __C10_pn );
yyval . __C10_pn -> _name_n_oper = 123 ;
_name_hide ( (_au1_yypvt [-1]). __C10_pn ) ;
yyval . __C10_pn -> _expr__O2.__C2_tp = (_au1_yypvt [- 0 ]). __C10_pt ;
}

#line 714 "gram.y"
break ;
case 106 : 
#line 716 "gram.y"
{ (((struct vec *)(_au1_yypvt [- 0 ]). __C10_p ))-> _pvtyp_typ = (_au1_yypvt [-1]). __C10_pn -> _expr__O2.__C2_tp ;
(_au1_yypvt [-1]). __C10_pn -> _expr__O2.__C2_tp = (_au1_yypvt [- 0 ]). __C10_pt ;
}

#line 718 "gram.y"
break ;
case 107 : 
#line 720 "gram.y"
{ (((struct fct *)(_au1_yypvt [- 0 ]). __C10_p ))-> _fct_returns = (_au1_yypvt [-2]). __C10_pn -> _expr__O2.__C2_tp ;
(_au1_yypvt [-2]). __C10_pn -> _expr__O2.__C2_tp = (_au1_yypvt [- 0 ]). __C10_pt ;
yyval . __C10_p = (_au1_yypvt [-2]). __C10_p ;
}

#line 723 "gram.y"
break ;
case 108 : 
#line 725 "gram.y"
{ (((struct vec *)(_au1_yypvt [- 0 ]). __C10_p ))-> _pvtyp_typ = (_au1_yypvt [-2]). __C10_pn -> _expr__O2.__C2_tp ;
(_au1_yypvt [-2]). __C10_pn -> _expr__O2.__C2_tp = (_au1_yypvt [- 0 ]). __C10_pt ;
yyval . __C10_p = (_au1_yypvt [-2]). __C10_p ;
}

#line 728 "gram.y"
break ;
case 109 : 
#line 732 "gram.y"
{ yyval . __C10_p = (struct node *)(_au1_yypvt [- 0 ]). __C10_pn ;
}

#line 732 "gram.y"
break ;
case 110 : 
#line 734 "gram.y"
{ yyval . __C10_p = (struct node *)(((_au1_yypvt [- 0 ]). __C10_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 ,
#line 734 "gram.y"
(_au1_yypvt [- 0 ]). __C10_pn -> _expr__O3.__C3_string ) : (_au1_yypvt [- 0 ]). __C10_pn );
yyval . __C10_pn -> _name_n_oper = 123 ;
_name_hide ( (_au1_yypvt [- 0 ]). __C10_pn ) ;
yyval . __C10_pn -> _expr__O2.__C2_tp = (_au1_yypvt [-1]). __C10_pt ;
}

#line 738 "gram.y"
break ;
case 111 : 
#line 740 "gram.y"
{ yyval . __C10_p = (struct node *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
}

#line 740 "gram.y"
break ;
case 112 : 
#line 742 "gram.y"
{ (((struct ptr *)(_au1_yypvt [-1]). __C10_p ))-> _pvtyp_typ = (_au1_yypvt [- 0 ]). __C10_pn -> _expr__O2.__C2_tp ;
(_au1_yypvt [- 0 ]). __C10_pn -> _expr__O2.__C2_tp = (((struct type *)(_au1_yypvt [-1]). __C10_p ));
yyval . __C10_p = (_au1_yypvt [- 0 ]). __C10_p ;
}

#line 745 "gram.y"
break ;
case 113 : 
#line 747 "gram.y"
{ (((struct vec *)(_au1_yypvt [- 0 ]). __C10_p ))-> _pvtyp_typ = (_au1_yypvt [-1]). __C10_pn -> _expr__O2.__C2_tp ;
(_au1_yypvt [-1]). __C10_pn -> _expr__O2.__C2_tp = (((struct type *)(_au1_yypvt [- 0 ]). __C10_p ));
}

#line 749 "gram.y"
break ;
case 114 : 
#line 751 "gram.y"
{ (((struct fct *)(_au1_yypvt [- 0 ]). __C10_p ))-> _fct_returns = (_au1_yypvt [-2]). __C10_pn -> _expr__O2.__C2_tp ;
(_au1_yypvt [-2]). __C10_pn -> _expr__O2.__C2_tp = (((struct type *)(_au1_yypvt [- 0 ]). __C10_p ));
yyval . __C10_p = (_au1_yypvt [-2]). __C10_p ;
}

#line 754 "gram.y"
break ;
case 115 : 
#line 756 "gram.y"
{ (((struct vec *)(_au1_yypvt [- 0 ]). __C10_p ))-> _pvtyp_typ = (_au1_yypvt [-2]). __C10_pn -> _expr__O2.__C2_tp ;
(_au1_yypvt [-2]). __C10_pn -> _expr__O2.__C2_tp = (((struct type *)(_au1_yypvt [- 0 ]). __C10_p ));
yyval . __C10_p = (_au1_yypvt [-2]). __C10_p ;
}

#line 759 "gram.y"
break ;
case 116 : 
#line 763 "gram.y"
{ yyval . __C10_p = (struct node *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
}

#line 763 "gram.y"
break ;
case 117 : 
#line 765 "gram.y"
{ (((struct ptr *)(_au1_yypvt [-1]). __C10_p ))-> _pvtyp_typ = (_au1_yypvt [- 0 ]). __C10_pn -> _expr__O2.__C2_tp ;
(_au1_yypvt [- 0 ]). __C10_pn -> _expr__O2.__C2_tp = (((struct type *)(_au1_yypvt [-1]). __C10_p ));
yyval . __C10_p = (_au1_yypvt [- 0 ]). __C10_p ;
}

#line 768 "gram.y"
break ;
case 118 : 
#line 770 "gram.y"
{ (((struct vec *)(_au1_yypvt [- 0 ]). __C10_p ))-> _pvtyp_typ = (_au1_yypvt [-1]). __C10_pn -> _expr__O2.__C2_tp ;
(_au1_yypvt [-1]). __C10_pn -> _expr__O2.__C2_tp = (((struct type *)(_au1_yypvt [- 0 ]). __C10_p ));
}

#line 772 "gram.y"
break ;
case 119 : 
#line 776 "gram.y"
{ yyval . __C10_p = (struct node *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
}

#line 776 "gram.y"
break ;
case 120 : 
#line 778 "gram.y"
{ (((struct ptr *)(_au1_yypvt [-1]). __C10_p ))-> _pvtyp_typ = (_au1_yypvt [- 0 ]). __C10_pn -> _expr__O2.__C2_tp ;
(_au1_yypvt [- 0 ]). __C10_pn -> _expr__O2.__C2_tp = (((struct type *)(_au1_yypvt [-1]). __C10_p ));
yyval . __C10_p = (_au1_yypvt [- 0 ]). __C10_p ;
}

#line 781 "gram.y"
break ;
case 121 : 
#line 783 "gram.y"
{ (((struct vec *)(_au1_yypvt [- 0 ]). __C10_p ))-> _pvtyp_typ = (_au1_yypvt [-1]). __C10_pn -> _expr__O2.__C2_tp ;
(_au1_yypvt [-1]). __C10_pn -> _expr__O2.__C2_tp = (((struct type *)(_au1_yypvt [- 0 ]). __C10_p ));
}

#line 785 "gram.y"
break ;
case 122 : 
#line 787 "gram.y"
{ (((struct fct *)(_au1_yypvt [- 0 ]). __C10_p ))-> _fct_returns = (_au1_yypvt [-2]). __C10_pn -> _expr__O2.__C2_tp ;
(_au1_yypvt [-2]). __C10_pn -> _expr__O2.__C2_tp = (_au1_yypvt [- 0 ]). __C10_pt ;
yyval . __C10_p = (_au1_yypvt [-2]). __C10_p ;
}

#line 790 "gram.y"
break ;
case 123 : 
#line 792 "gram.y"
{ (((struct vec *)(_au1_yypvt [- 0 ]). __C10_p ))-> _pvtyp_typ = (_au1_yypvt [-2]). __C10_pn -> _expr__O2.__C2_tp ;
(_au1_yypvt [-2]). __C10_pn -> _expr__O2.__C2_tp = (_au1_yypvt [- 0 ]). __C10_pt ;
yyval . __C10_p = (_au1_yypvt [-2]). __C10_p ;
}

#line 795 "gram.y"
break ;
case 124 : 
#line 799 "gram.y"
{ yyval . __C10_p = (struct node *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
}

#line 799 "gram.y"
break ;
case 125 : 
#line 801 "gram.y"
{ (((struct ptr *)(_au1_yypvt [-1]). __C10_p ))-> _pvtyp_typ = (_au1_yypvt [- 0 ]). __C10_pn -> _expr__O2.__C2_tp ;
(_au1_yypvt [- 0 ]). __C10_pn -> _expr__O2.__C2_tp = (((struct type *)(_au1_yypvt [-1]). __C10_p ));
yyval . __C10_p = (_au1_yypvt [- 0 ]). __C10_p ;
}

#line 804 "gram.y"
break ;
case 126 : 
#line 812 "gram.y"
{ if ((_au1_yypvt [- 0 ]). __C10_p )
#line 813 "gram.y"
if ((_au1_yypvt [-1]). __C10_p )
#line 814 "gram.y"
( ((_au1_yypvt [-1]). __C10_sl -> _slist_tail -> _stmt_s_list = (_au1_yypvt [-
#line 814 "gram.y"
0 ]). __C10_ps ), ((_au1_yypvt [-1]). __C10_sl -> _slist_tail = (_au1_yypvt [- 0 ]). __C10_ps )) ;
else { 
#line 816 "gram.y"
yyval . __C10_sl = (struct slist *)( (_au0__Xthis__ctor_slist = 0 ), ( (_au0__Xthis__ctor_slist = (struct slist *)_new ( (long )(sizeof
#line 816 "gram.y"
(struct slist))) ), ( (Nl ++ ), ( (_au0__Xthis__ctor_slist -> _slist_head = (_au0__Xthis__ctor_slist -> _slist_tail = (_au1_yypvt [- 0 ]). __C10_ps )), ((_au0__Xthis__ctor_slist )))
#line 816 "gram.y"
) ) ) ;
stmt_seen = 1 ;
}
}

#line 819 "gram.y"
break ;
case 127 : 
#line 821 "gram.y"
{ if ((_au1_yypvt [- 0 ]). __C10_p ){ 
#line 822 "gram.y"
yyval . __C10_sl = (struct slist *)( (_au0__Xthis__ctor_slist = 0 ), (
#line 822 "gram.y"
(_au0__Xthis__ctor_slist = (struct slist *)_new ( (long )(sizeof (struct slist))) ), ( (Nl ++ ), ( (_au0__Xthis__ctor_slist -> _slist_head = (_au0__Xthis__ctor_slist ->
#line 822 "gram.y"
_slist_tail = (_au1_yypvt [- 0 ]). __C10_ps )), ((_au0__Xthis__ctor_slist ))) ) ) ) ;
stmt_seen = 1 ;
}
}

#line 825 "gram.y"
break ;
case 128 : 
#line 829 "gram.y"
{ yyval . __C10_p = (_au1_yypvt [-1]). __C10_p ;
if (yyval . __C10_pe == dummy )error ( (char *)"empty condition", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
#line 830 "gram.y"
;
stmt_seen = 1 ;
}

#line 832 "gram.y"
break ;
case 129 : 
#line 836 "gram.y"
{ (cd_vec [cdi ])= cd ;
(stmt_vec [cdi ])= stmt_seen ;
(tn_vec [cdi ++ ])= modified_tn ;
cd = 0 ;
stmt_seen = 0 ;
modified_tn = 0 ;
}

#line 842 "gram.y"
break ;
case 130 : 
#line 844 "gram.y"
{ Pname _au3_n ;
Pstmt _au3_ss ;

#line 846 "gram.y"
struct block *_au0__Xthis__ctor_block ;

#line 844 "gram.y"
_au3_n = name_unlist ( cd ) ;
_au3_ss = stmt_unlist ( (_au1_yypvt [-1]). __C10_sl ) ;
yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_block = 0 ), ( ( (_au0__Xthis__ctor_block = 0 ), (_au0__Xthis__ctor_block = (struct block *)_stmt__ctor ( ((struct
#line 846 "gram.y"
stmt *)_au0__Xthis__ctor_block ), (unsigned char )116 , (_au1_yypvt [-3]). __C10_l , _au3_ss ) )) , ( (_au0__Xthis__ctor_block -> _stmt__O7.__C7_d = _au3_n ), ((_au0__Xthis__ctor_block )))
#line 846 "gram.y"
) ) ;
if (modified_tn )restore ( ) ;
cd = (cd_vec [-- cdi ]);
stmt_seen = (stmt_vec [cdi ]);
modified_tn = (tn_vec [cdi ]);
if (cdi < 0 ){ 
#line 1226 "gram.y"
struct ea _au0__V18 ;

#line 851 "gram.y"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"block level(%d)", (struct ea *)( ( ((& _au0__V18 )-> _ea__O1.__C1_i = cdi ), (((& _au0__V18 ))))
#line 851 "gram.y"
) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }

#line 852 "gram.y"
break ;
case 131 : 
#line 854 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_block = 0 ), ( ( (_au0__Xthis__ctor_block = 0 ), (_au0__Xthis__ctor_block =
#line 854 "gram.y"
(struct block *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_block ), (unsigned char )116 , (_au1_yypvt [-1]). __C10_l , ((struct stmt *)0 )) )) , (
#line 854 "gram.y"
(_au0__Xthis__ctor_block -> _stmt__O7.__C7_d = ((struct name *)0 )), ((_au0__Xthis__ctor_block ))) ) ) ;
}

#line 854 "gram.y"
break ;
case 132 : 
#line 856 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_block = 0 ), ( ( (_au0__Xthis__ctor_block = 0 ), (_au0__Xthis__ctor_block =
#line 856 "gram.y"
(struct block *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_block ), (unsigned char )116 , (_au1_yypvt [-2]). __C10_l , ((struct stmt *)0 )) )) , (
#line 856 "gram.y"
(_au0__Xthis__ctor_block -> _stmt__O7.__C7_d = ((struct name *)0 )), ((_au0__Xthis__ctor_block ))) ) ) ;
}

#line 856 "gram.y"
break ;
case 133 : 
#line 860 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt =
#line 860 "gram.y"
(struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )72 ), curloc , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt ->
#line 860 "gram.y"
_stmt__O8.__C8_e = (_au1_yypvt [- 0 ]). __C10_pe ), ((_au0__Xthis__ctor_estmt ))) ) ) ;
}

#line 860 "gram.y"
break ;
case 134 : 
#line 862 "gram.y"
{ yyval . __C10_p = (struct node *)_stmt__ctor ( (struct stmt *)0 , (unsigned char )3 , (_au1_yypvt [- 0 ]).
#line 862 "gram.y"
__C10_l , (struct stmt *)0 ) ;
}

#line 862 "gram.y"
break ;
case 135 : 
#line 864 "gram.y"
{ yyval . __C10_p = (struct node *)_stmt__ctor ( (struct stmt *)0 , (unsigned char )7 , (_au1_yypvt [- 0 ]).
#line 864 "gram.y"
__C10_l , (struct stmt *)0 ) ;
}

#line 864 "gram.y"
break ;
case 136 : 
#line 866 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt =
#line 866 "gram.y"
(struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )28 ), (_au1_yypvt [-1]). __C10_l , ((struct stmt *)0 )) )) , (
#line 866 "gram.y"
(_au0__Xthis__ctor_estmt -> _stmt__O8.__C8_e = (_au1_yypvt [- 0 ]). __C10_pe ), ((_au0__Xthis__ctor_estmt ))) ) ) ;
}

#line 866 "gram.y"
break ;
case 137 : 
#line 868 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_lstmt = 0 ), ( ( (_au0__Xthis__ctor_lstmt = 0 ), (_au0__Xthis__ctor_lstmt =
#line 868 "gram.y"
(struct lstmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_lstmt ), ((unsigned char )19 ), (_au1_yypvt [-1]). __C10_l , ((struct stmt *)0 )) )) , (
#line 868 "gram.y"
(_au0__Xthis__ctor_lstmt -> _stmt__O7.__C7_d = (_au1_yypvt [- 0 ]). __C10_pn ), ((_au0__Xthis__ctor_lstmt ))) ) ) ;
}

#line 868 "gram.y"
break ;
case 138 : { stmt_seen = 1 ;
}

#line 869 "gram.y"
break ;
case 139 : { yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt =
#line 870 "gram.y"
(struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )10 ), (_au1_yypvt [-4]). __C10_l , (_au1_yypvt [-2]). __C10_ps ) )) , (
#line 870 "gram.y"
(_au0__Xthis__ctor_estmt -> _stmt__O8.__C8_e = (_au1_yypvt [- 0 ]). __C10_pe ), ((_au0__Xthis__ctor_estmt ))) ) ) ;
}

#line 870 "gram.y"
break ;
case 141 : 
#line 875 "gram.y"
{ 
#line 876 "gram.y"
if (stmt_seen )
#line 877 "gram.y"
yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ),
#line 877 "gram.y"
(_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )1 ), curloc , ((struct stmt *)0 )) )) , (
#line 877 "gram.y"
(_au0__Xthis__ctor_estmt -> _stmt__O8.__C8_e = (((struct expr *)(_au1_yypvt [-2]). __C10_s ))), ((_au0__Xthis__ctor_estmt ))) ) ) ;
else { 
#line 879 "gram.y"
Pname _au4_n ;

#line 879 "gram.y"
_au4_n = (struct name *)_name__ctor ( (struct name *)0 , make_name ( (unsigned char )'A' ) ) ;
_au4_n -> _expr__O2.__C2_tp = (struct type *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )1 , ((struct name *)(_au1_yypvt [-2]). __C10_s )) ;
if (cd )
#line 882 "gram.y"
_nlist_add_list ( cd , _au4_n ) ;
else 
#line 884 "gram.y"
cd = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , _au4_n ) ;
yyval . __C10_p = 0 ;
}
}

#line 887 "gram.y"
break ;
case 142 : 
#line 889 "gram.y"
{ Pname _au3_n ;

#line 890 "gram.y"
struct block *_au0__Xthis__ctor_block ;

#line 889 "gram.y"
_au3_n = (_au1_yypvt [- 0 ]). __C10_pn ;
if (_au3_n )
#line 891 "gram.y"
if (stmt_seen ){ 
#line 892 "gram.y"
yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_block = 0 ), ( ( (_au0__Xthis__ctor_block = 0 ), (_au0__Xthis__ctor_block =
#line 892 "gram.y"
(struct block *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_block ), (unsigned char )116 , _au3_n -> _name_where , ((struct stmt *)0 )) )) , (
#line 892 "gram.y"
(_au0__Xthis__ctor_block -> _stmt__O7.__C7_d = _au3_n ), ((_au0__Xthis__ctor_block ))) ) ) ;
yyval . __C10_ps -> _node_base = 118 ;
}
else { 
#line 896 "gram.y"
if (cd )
#line 897 "gram.y"
_nlist_add_list ( cd , _au3_n ) ;
else 
#line 899 "gram.y"
cd = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , _au3_n ) ;
yyval . __C10_p = 0 ;
}
}

#line 902 "gram.y"
break ;
case 143 : 
#line 904 "gram.y"
{ Pname _au3_n ;

#line 904 "gram.y"
_au3_n = (_au1_yypvt [- 0 ]). __C10_pn ;
back = 74 ;
{ 
#line 1226 "gram.y"
struct ea _au0__V19 ;

#line 906 "gram.y"
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & _au3_n -> _name_where , (char *)"%n's definition is nested (did you forget a ``}''?)", (struct ea *)( ( ((& _au0__V19 )-> _ea__O1.__C1_p = ((char *)_au3_n )),
#line 906 "gram.y"
(((& _au0__V19 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
if (cd )
#line 908 "gram.y"
_nlist_add_list ( cd , _au3_n ) ;
else 
#line 910 "gram.y"
cd = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , _au3_n ) ;
yyval . __C10_p = 0 ;
} }

#line 912 "gram.y"
break ;
case 145 : 
#line 915 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_ifstmt = 0 ), ( ( (_au0__Xthis__ctor_ifstmt = 0 ), (_au0__Xthis__ctor_ifstmt =
#line 915 "gram.y"
(struct ifstmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_ifstmt ), (unsigned char )20 , (_au1_yypvt [-2]). __C10_l , (_au1_yypvt [- 0 ]). __C10_ps ) )) ,
#line 915 "gram.y"
( (_au0__Xthis__ctor_ifstmt -> _stmt__O8.__C8_e = (_au1_yypvt [-1]). __C10_pe ), ( (_au0__Xthis__ctor_ifstmt -> _stmt__O9.__C9_else_stmt = ((struct stmt *)0 )), ((_au0__Xthis__ctor_ifstmt ))) ) ) )
#line 915 "gram.y"
;
}

#line 915 "gram.y"
break ;
case 146 : 
#line 917 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_ifstmt = 0 ), ( ( (_au0__Xthis__ctor_ifstmt = 0 ), (_au0__Xthis__ctor_ifstmt =
#line 917 "gram.y"
(struct ifstmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_ifstmt ), (unsigned char )20 , (_au1_yypvt [-4]). __C10_l , (_au1_yypvt [-2]). __C10_ps ) )) , (
#line 917 "gram.y"
(_au0__Xthis__ctor_ifstmt -> _stmt__O8.__C8_e = (_au1_yypvt [-3]). __C10_pe ), ( (_au0__Xthis__ctor_ifstmt -> _stmt__O9.__C9_else_stmt = (_au1_yypvt [- 0 ]). __C10_ps ), ((_au0__Xthis__ctor_ifstmt ))) ) ) )
#line 917 "gram.y"
;
}

#line 917 "gram.y"
break ;
case 147 : 
#line 919 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt =
#line 919 "gram.y"
(struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )39 ), (_au1_yypvt [-2]). __C10_l , (_au1_yypvt [- 0 ]). __C10_ps ) )) ,
#line 919 "gram.y"
( (_au0__Xthis__ctor_estmt -> _stmt__O8.__C8_e = (_au1_yypvt [-1]). __C10_pe ), ((_au0__Xthis__ctor_estmt ))) ) ) ;
}

#line 919 "gram.y"
break ;
case 148 : { stmt_seen = 1 ;
}

#line 920 "gram.y"
break ;
case 149 : { yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_forstmt = 0 ), ( ( (_au0__Xthis__ctor_forstmt = 0 ), (_au0__Xthis__ctor_forstmt =
#line 921 "gram.y"
(struct forstmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_forstmt ), (unsigned char )16 , (_au1_yypvt [-8]). __C10_l , (_au1_yypvt [- 0 ]). __C10_ps ) )) ,
#line 921 "gram.y"
( (_au0__Xthis__ctor_forstmt -> _stmt__O9.__C9_for_init = (_au1_yypvt [-5]). __C10_ps ), ( (_au0__Xthis__ctor_forstmt -> _stmt__O8.__C8_e = (_au1_yypvt [-4]). __C10_pe ), ( (_au0__Xthis__ctor_forstmt -> _stmt__O7.__C7_e2 = (_au1_yypvt [-2]).
#line 921 "gram.y"
__C10_pe ), ((_au0__Xthis__ctor_forstmt ))) ) ) ) ) ;
}

#line 921 "gram.y"
break ;
case 150 : 
#line 923 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt =
#line 923 "gram.y"
(struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )33 ), (_au1_yypvt [-2]). __C10_l , (_au1_yypvt [- 0 ]). __C10_ps ) )) ,
#line 923 "gram.y"
( (_au0__Xthis__ctor_estmt -> _stmt__O8.__C8_e = (_au1_yypvt [-1]). __C10_pe ), ((_au0__Xthis__ctor_estmt ))) ) ) ;
}

#line 923 "gram.y"
break ;
case 151 : { yyval . __C10_p = (struct node *)(_au1_yypvt [-1]). __C10_pn ;

#line 924 "gram.y"
stmt_seen = 1 ;
}

#line 924 "gram.y"
break ;
case 152 : { Pname _au3_n ;

#line 926 "gram.y"
struct lstmt *_au0__Xthis__ctor_lstmt ;

#line 925 "gram.y"
_au3_n = (_au1_yypvt [-1]). __C10_pn ;
yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_lstmt = 0 ), ( ( (_au0__Xthis__ctor_lstmt = 0 ), (_au0__Xthis__ctor_lstmt = (struct lstmt *)_stmt__ctor ( ((struct
#line 926 "gram.y"
stmt *)_au0__Xthis__ctor_lstmt ), ((unsigned char )115 ), _au3_n -> _name_where , (_au1_yypvt [- 0 ]). __C10_ps ) )) , ( (_au0__Xthis__ctor_lstmt -> _stmt__O7.__C7_d =
#line 926 "gram.y"
_au3_n ), ((_au0__Xthis__ctor_lstmt ))) ) ) ;
}

#line 927 "gram.y"
break ;
case 153 : { stmt_seen = 1 ;
}

#line 928 "gram.y"
break ;
case 154 : { if ((_au1_yypvt [-2]). __C10_pe == dummy )error ( (char *)"empty case label", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 929 "gram.y"
ea *)ea0 , (struct ea *)ea0 ) ;
yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct
#line 930 "gram.y"
stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )4 ), (_au1_yypvt [-4]). __C10_l , (_au1_yypvt [- 0 ]). __C10_ps ) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O8.__C8_e =
#line 930 "gram.y"
(_au1_yypvt [-2]). __C10_pe ), ((_au0__Xthis__ctor_estmt ))) ) ) ;
}

#line 931 "gram.y"
break ;
case 155 : { stmt_seen = 1 ;
}

#line 932 "gram.y"
break ;
case 156 : { yyval . __C10_p = (struct node *)_stmt__ctor ( (struct stmt *)0 , (unsigned char )8 , (_au1_yypvt [-3]). __C10_l ,
#line 933 "gram.y"
(_au1_yypvt [- 0 ]). __C10_ps ) ;
}

#line 933 "gram.y"
break ;
case 157 : 
#line 942 "gram.y"
{ Pexpr _au3_e ;

#line 942 "gram.y"
_au3_e = expr_unlist ( (_au1_yypvt [- 0 ]). __C10_el ) ;
while (_au3_e && (_au3_e -> _expr__O3.__C3_e1 == dummy )){ 
#line 944 "gram.y"
register Pexpr _au4_ee2 ;

#line 944 "gram.y"
_au4_ee2 = _au3_e -> _expr__O4.__C4_e2 ;
if (_au4_ee2 )error ( (char *)"EX inEL", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_expr__dtor ( _au3_e , 1) ;
_au3_e = _au4_ee2 ;
}
yyval . __C10_p = (struct node *)_au3_e ;
}

#line 950 "gram.y"
break ;
case 158 : 
#line 953 "gram.y"
{ yyval . __C10_el = (struct elist *)( (_au0__Xthis__ctor_elist = 0 ), ( (_au1__Xe__ctor_elist = (struct expr *)_expr__ctor ( (struct
#line 953 "gram.y"
expr *)0 , (unsigned char )140 , (_au1_yypvt [- 0 ]). __C10_pe , (struct expr *)0 ) ), ( (_au0__Xthis__ctor_elist = (struct elist *)_new (
#line 953 "gram.y"
(long )(sizeof (struct elist))) ), ( (Nl ++ ), ( (_au0__Xthis__ctor_elist -> _elist_head = (_au0__Xthis__ctor_elist -> _elist_tail = _au1__Xe__ctor_elist )), ((_au0__Xthis__ctor_elist )))
#line 953 "gram.y"
) ) ) ) ;
}

#line 953 "gram.y"
break ;
case 159 : 
#line 955 "gram.y"
{ ( (_au1__Xe_add_elist = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , (_au1_yypvt [- 0 ]).
#line 955 "gram.y"
__C10_pe , (struct expr *)0 ) ), ( ((_au1_yypvt [-2]). __C10_el -> _elist_tail -> _expr__O4.__C4_e2 = _au1__Xe_add_elist ), ((_au1_yypvt [-2]). __C10_el -> _elist_tail = _au1__Xe_add_elist ))
#line 955 "gram.y"
) ;
}

#line 955 "gram.y"
break ;
case 161 : 
#line 960 "gram.y"
{ Pexpr _au3_e ;
if ((_au1_yypvt [-1]). __C10_p )
#line 962 "gram.y"
_au3_e = (_au1_yypvt [-1]). __C10_pe ;
else 
#line 964 "gram.y"
_au3_e = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , dummy , (struct expr *)0 ) ;
yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )124 , _au3_e , (struct expr *)0 ) ;
}

#line 966 "gram.y"
break ;
case 162 : 
#line 972 "gram.y"
{ binop :yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (_au1_yypvt [-1]). __C10_t , (_au1_yypvt [-2]). __C10_pe , (_au1_yypvt [-
#line 972 "gram.y"
0 ]). __C10_pe ) ;
}

#line 972 "gram.y"
break ;
case 163 : { goto binop ;
}

#line 973 "gram.y"
break ;
case 164 : { goto binop ;
}

#line 974 "gram.y"
break ;
case 165 : { goto binop ;
}

#line 975 "gram.y"
break ;
case 166 : { goto binop ;
}

#line 976 "gram.y"
break ;
case 167 : { goto binop ;
}

#line 977 "gram.y"
break ;
case 168 : { goto binop ;
}

#line 978 "gram.y"
break ;
case 169 : { goto binop ;
}

#line 979 "gram.y"
break ;
case 170 : { goto binop ;
}

#line 980 "gram.y"
break ;
case 171 : { goto binop ;
}

#line 981 "gram.y"
break ;
case 172 : { goto binop ;
}

#line 982 "gram.y"
break ;
case 173 : { goto binop ;
}

#line 983 "gram.y"
break ;
case 174 : { goto binop ;
}

#line 984 "gram.y"
break ;
case 175 : { goto binop ;
}

#line 985 "gram.y"
break ;
case 176 : { goto binop ;
}

#line 986 "gram.y"
break ;
case 177 : 
#line 988 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_qexpr = 0 ), ( ( (_au0__Xthis__ctor_qexpr = 0 ), (_au0__Xthis__ctor_qexpr =
#line 988 "gram.y"
(struct qexpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_qexpr ), (unsigned char )68 , (_au1_yypvt [-2]). __C10_pe , (_au1_yypvt [- 0 ]). __C10_pe ) )) ,
#line 988 "gram.y"
( (_au0__Xthis__ctor_qexpr -> _expr__O5.__C5_cond = (_au1_yypvt [-4]). __C10_pe ), ((_au0__Xthis__ctor_qexpr ))) ) ) ;
}

#line 988 "gram.y"
break ;
case 178 : 
#line 990 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )9 , (_au1_yypvt [- 0 ]).
#line 990 "gram.y"
__C10_pe , (struct expr *)0 ) ;
}

#line 990 "gram.y"
break ;
case 179 : 
#line 992 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )9 , (_au1_yypvt [- 0 ]).
#line 992 "gram.y"
__C10_pe , (_au1_yypvt [-2]). __C10_pe ) ;
}

#line 992 "gram.y"
break ;
case 181 : 
#line 995 "gram.y"
{ yyval . __C10_p = (struct node *)dummy ;
}

#line 995 "gram.y"
break ;
case 182 : 
#line 999 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_texpr = 0 ), ( (_au1__Xtt__ctor_texpr = tok_to_type ( (_au1_yypvt [-3]). __C10_t )
#line 999 "gram.y"
), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )157 ), (_au1_yypvt [-1]).
#line 999 "gram.y"
__C10_pe , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O5.__C5_tp2 = _au1__Xtt__ctor_texpr ), ((_au0__Xthis__ctor_texpr ))) ) ) ) ;
#line 999 "gram.y"
}

#line 999 "gram.y"
break ;
case 183 : 
#line 1001 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr =
#line 1001 "gram.y"
(struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )157 ), (_au1_yypvt [-1]). __C10_pe , (struct expr *)0 ) )) , (
#line 1001 "gram.y"
(_au0__Xthis__ctor_texpr -> _expr__O5.__C5_tp2 = (_au1_yypvt [-3]). __C10_pn -> _expr__O2.__C2_tp ), ((_au0__Xthis__ctor_texpr ))) ) ) ;
}

#line 1001 "gram.y"
break ;
case 184 : 
#line 1003 "gram.y"
{ Ptype _au3_t ;

#line 1004 "gram.y"
struct texpr *_au0__Xthis__ctor_texpr ;

#line 1003 "gram.y"
_au3_t = (_au1_yypvt [- 0 ]). __C10_pn -> _expr__O2.__C2_tp ;

#line 1003 "gram.y"
yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct
#line 1003 "gram.y"
expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )23 ), ((struct expr *)0 ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O5.__C5_tp2 = _au3_t ),
#line 1003 "gram.y"
((_au0__Xthis__ctor_texpr ))) ) ) ;
}

#line 1003 "gram.y"
break ;
case 185 : 
#line 1005 "gram.y"
{ Ptype _au3_t ;

#line 1006 "gram.y"
struct texpr *_au0__Xthis__ctor_texpr ;

#line 1005 "gram.y"
_au3_t = (_au1_yypvt [-1]). __C10_pn -> _expr__O2.__C2_tp ;

#line 1005 "gram.y"
yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct
#line 1005 "gram.y"
expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )23 ), ((struct expr *)0 ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O5.__C5_tp2 = _au3_t ),
#line 1005 "gram.y"
((_au0__Xthis__ctor_texpr ))) ) ) ;
}

#line 1005 "gram.y"
break ;
case 186 : 
#line 1007 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (_au1_yypvt [- 0 ]). __C10_t , (_au1_yypvt [-1]). __C10_pe ,
#line 1007 "gram.y"
(struct expr *)0 ) ;
}

#line 1007 "gram.y"
break ;
case 187 : 
#line 1009 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr =
#line 1009 "gram.y"
(struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )113 ), (_au1_yypvt [- 0 ]). __C10_pe , (struct expr *)0 ) )) ,
#line 1009 "gram.y"
( (_au0__Xthis__ctor_texpr -> _expr__O5.__C5_tp2 = (_au1_yypvt [-2]). __C10_pn -> _expr__O2.__C2_tp ), ((_au0__Xthis__ctor_texpr ))) ) ) ;
}

#line 1009 "gram.y"
break ;
case 188 : 
#line 1011 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )111 , (_au1_yypvt [- 0 ]).
#line 1011 "gram.y"
__C10_pe , (struct expr *)0 ) ;
}

#line 1011 "gram.y"
break ;
case 189 : 
#line 1013 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )112 , (struct expr *)0 ,
#line 1013 "gram.y"
(_au1_yypvt [- 0 ]). __C10_pe ) ;
}

#line 1013 "gram.y"
break ;
case 190 : 
#line 1015 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )107 , (struct expr *)0 ,
#line 1015 "gram.y"
(_au1_yypvt [- 0 ]). __C10_pe ) ;
}

#line 1015 "gram.y"
break ;
case 191 : 
#line 1017 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )172 , (struct expr *)0 ,
#line 1017 "gram.y"
(_au1_yypvt [- 0 ]). __C10_pe ) ;
}

#line 1017 "gram.y"
break ;
case 192 : 
#line 1019 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )46 , (struct expr *)0 ,
#line 1019 "gram.y"
(_au1_yypvt [- 0 ]). __C10_pe ) ;
}

#line 1019 "gram.y"
break ;
case 193 : 
#line 1021 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )47 , (struct expr *)0 ,
#line 1021 "gram.y"
(_au1_yypvt [- 0 ]). __C10_pe ) ;
}

#line 1021 "gram.y"
break ;
case 194 : 
#line 1023 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (_au1_yypvt [-1]). __C10_t , (struct expr *)0 , (_au1_yypvt [-
#line 1023 "gram.y"
0 ]). __C10_pe ) ;
}

#line 1023 "gram.y"
break ;
case 195 : 
#line 1025 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr =
#line 1025 "gram.y"
(struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )30 ), (_au1_yypvt [- 0 ]). __C10_pe , (struct expr *)0 ) )) ,
#line 1025 "gram.y"
( (_au0__Xthis__ctor_texpr -> _expr__O5.__C5_tp2 = ((struct type *)0 )), ((_au0__Xthis__ctor_texpr ))) ) ) ;
}

#line 1025 "gram.y"
break ;
case 196 : 
#line 1027 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr =
#line 1027 "gram.y"
(struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )30 ), ((struct expr *)0 ), (struct expr *)0 ) )) , (
#line 1027 "gram.y"
(_au0__Xthis__ctor_texpr -> _expr__O5.__C5_tp2 = (_au1_yypvt [-1]). __C10_pn -> _expr__O2.__C2_tp ), ((_au0__Xthis__ctor_texpr ))) ) ) ;
}

#line 1027 "gram.y"
break ;
case 197 : 
#line 1029 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )111 , (_au1_yypvt [-3]). __C10_pe ,
#line 1029 "gram.y"
(_au1_yypvt [-1]). __C10_pe ) ;
}

#line 1029 "gram.y"
break ;
case 198 : 
#line 1031 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )111 , (_au1_yypvt [-2]). __C10_pe ,
#line 1031 "gram.y"
(_au1_yypvt [- 0 ]). __C10_pe ) ;
}

#line 1031 "gram.y"
break ;
case 199 : 
#line 1033 "gram.y"
{ Pexpr _au3_ee ;
Pexpr _au3_e ;

#line 1035 "gram.y"
struct call *_au0__Xthis__ctor_call ;

#line 1033 "gram.y"
_au3_ee = (_au1_yypvt [-1]). __C10_pe ;
_au3_e = (_au1_yypvt [-3]). __C10_pe ;
if (_au3_e -> _node_base == 23 )
#line 1036 "gram.y"
_au3_e -> _expr__O3.__C3_e1 = _au3_ee ;
else 
#line 1038 "gram.y"
yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_call = 0 ), ( ( (_au0__Xthis__ctor_call = 0 ), (_au0__Xthis__ctor_call = (struct call *)_expr__ctor (
#line 1038 "gram.y"
((struct expr *)_au0__Xthis__ctor_call ), (unsigned char )109 , _au3_e , _au3_ee ) )) , ((_au0__Xthis__ctor_call ))) ) ;
}

#line 1039 "gram.y"
break ;
case 200 : 
#line 1041 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref =
#line 1041 "gram.y"
(struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ), ((unsigned char )44 ), (_au1_yypvt [-2]). __C10_pe , (struct expr *)0 ) )) , (
#line 1041 "gram.y"
(_au0__Xthis__ctor_ref -> _expr__O5.__C5_mem = (_au1_yypvt [- 0 ]). __C10_pn ), ((_au0__Xthis__ctor_ref ))) ) ) ;
}

#line 1041 "gram.y"
break ;
case 201 : 
#line 1043 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )44 , (_au1_yypvt [-3]). __C10_pe ,
#line 1043 "gram.y"
(_au1_yypvt [- 0 ]). __C10_pe ) ;
}

#line 1043 "gram.y"
break ;
case 202 : 
#line 1045 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_ref = 0 ), ( (_au1__Xb__ctor_ref = (((_au1_yypvt [- 0 ]). __C10_pn ->
#line 1045 "gram.y"
_node_base == 123 )? _name__ctor ( (struct name *)0 , (_au1_yypvt [- 0 ]). __C10_pn -> _expr__O3.__C3_string ) : (_au1_yypvt [- 0 ]). __C10_pn )), (
#line 1045 "gram.y"
( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ), ((unsigned char )44 ), (_au1_yypvt [-2]). __C10_pe , (struct
#line 1045 "gram.y"
expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O5.__C5_mem = _au1__Xb__ctor_ref ), ((_au0__Xthis__ctor_ref ))) ) ) ) ;
}

#line 1045 "gram.y"
break ;
case 203 : 
#line 1047 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref =
#line 1047 "gram.y"
(struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ), ((unsigned char )45 ), (_au1_yypvt [-2]). __C10_pe , (struct expr *)0 ) )) , (
#line 1047 "gram.y"
(_au0__Xthis__ctor_ref -> _expr__O5.__C5_mem = (_au1_yypvt [- 0 ]). __C10_pn ), ((_au0__Xthis__ctor_ref ))) ) ) ;
}

#line 1047 "gram.y"
break ;
case 204 : 
#line 1049 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )45 , (_au1_yypvt [-3]). __C10_pe ,
#line 1049 "gram.y"
(_au1_yypvt [- 0 ]). __C10_pe ) ;
}

#line 1049 "gram.y"
break ;
case 205 : 
#line 1051 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_ref = 0 ), ( (_au1__Xb__ctor_ref = (((_au1_yypvt [- 0 ]). __C10_pn ->
#line 1051 "gram.y"
_node_base == 123 )? _name__ctor ( (struct name *)0 , (_au1_yypvt [- 0 ]). __C10_pn -> _expr__O3.__C3_string ) : (_au1_yypvt [- 0 ]). __C10_pn )), (
#line 1051 "gram.y"
( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ), ((unsigned char )45 ), (_au1_yypvt [-2]). __C10_pe , (struct
#line 1051 "gram.y"
expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O5.__C5_mem = _au1__Xb__ctor_ref ), ((_au0__Xthis__ctor_ref ))) ) ) ) ;
}

#line 1051 "gram.y"
break ;
case 206 : 
#line 1053 "gram.y"
{ yyval . __C10_p = (struct node *)(((_au1_yypvt [- 0 ]). __C10_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 ,
#line 1053 "gram.y"
(_au1_yypvt [- 0 ]). __C10_pn -> _expr__O3.__C3_string ) : (_au1_yypvt [- 0 ]). __C10_pn );
yyval . __C10_pn -> _name__O6.__C6_n_qualifier = sta_name ;
}

#line 1055 "gram.y"
break ;
case 208 : 
#line 1058 "gram.y"
{ yyval . __C10_p = (_au1_yypvt [-1]). __C10_p ;
}

#line 1058 "gram.y"
break ;
case 209 : 
#line 1060 "gram.y"
{ yyval . __C10_p = (struct node *)zero ;
}

#line 1060 "gram.y"
break ;
case 210 : 
#line 1062 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )82 , (struct expr *)0 ,
#line 1062 "gram.y"
(struct expr *)0 ) ;
yyval . __C10_pe -> _expr__O3.__C3_string = (_au1_yypvt [- 0 ]). __C10_s ;
}

#line 1064 "gram.y"
break ;
case 211 : 
#line 1066 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )83 , (struct expr *)0 ,
#line 1066 "gram.y"
(struct expr *)0 ) ;
yyval . __C10_pe -> _expr__O3.__C3_string = (_au1_yypvt [- 0 ]). __C10_s ;
}

#line 1068 "gram.y"
break ;
case 212 : 
#line 1070 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )81 , (struct expr *)0 ,
#line 1070 "gram.y"
(struct expr *)0 ) ;
yyval . __C10_pe -> _expr__O3.__C3_string = (_au1_yypvt [- 0 ]). __C10_s ;
}

#line 1072 "gram.y"
break ;
case 213 : 
#line 1074 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )84 , (struct expr *)0 ,
#line 1074 "gram.y"
(struct expr *)0 ) ;
yyval . __C10_pe -> _expr__O3.__C3_string = (_au1_yypvt [- 0 ]). __C10_s ;
}

#line 1076 "gram.y"
break ;
case 214 : 
#line 1078 "gram.y"
{ yyval . __C10_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )34 , (struct expr *)0 ,
#line 1078 "gram.y"
(struct expr *)0 ) ;
}

#line 1078 "gram.y"
break ;
case 215 : 
#line 1082 "gram.y"
{ yyval . __C10_p = (struct node *)(_au1_yypvt [- 0 ]). __C10_pn ;
}

#line 1082 "gram.y"
break ;
case 216 : 
#line 1084 "gram.y"
{ yyval . __C10_p = (struct node *)(((_au1_yypvt [- 0 ]). __C10_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 ,
#line 1084 "gram.y"
(_au1_yypvt [- 0 ]). __C10_pn -> _expr__O3.__C3_string ) : (_au1_yypvt [- 0 ]). __C10_pn );
yyval . __C10_pn -> _name__O6.__C6_n_qualifier = (_au1_yypvt [-2]). __C10_pn ;
}

#line 1086 "gram.y"
break ;
case 217 : 
#line 1088 "gram.y"
{ yyval . __C10_p = (struct node *)(((_au1_yypvt [- 0 ]). __C10_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 ,
#line 1088 "gram.y"
(_au1_yypvt [- 0 ]). __C10_pn -> _expr__O3.__C3_string ) : (_au1_yypvt [- 0 ]). __C10_pn );
look_for_hidden ( (_au1_yypvt [-2]). __C10_pn , yyval . __C10_pn ) ;
}

#line 1090 "gram.y"
break ;
case 218 : 
#line 1092 "gram.y"
{ yyval . __C10_p = (struct node *)_name__ctor ( (struct name *)0 , oper_name ( (_au1_yypvt [- 0 ]). __C10_t ) )
#line 1092 "gram.y"
;
yyval . __C10_pn -> _name_n_oper = (_au1_yypvt [- 0 ]). __C10_t ;
}

#line 1094 "gram.y"
break ;
case 219 : 
#line 1096 "gram.y"
{ yyval . __C10_p = (struct node *)_name__ctor ( (struct name *)0 , oper_name ( (_au1_yypvt [- 0 ]). __C10_t ) )
#line 1096 "gram.y"
;
yyval . __C10_pn -> _name_n_oper = (_au1_yypvt [- 0 ]). __C10_t ;
yyval . __C10_pn -> _name__O6.__C6_n_qualifier = (_au1_yypvt [-3]). __C10_pn ;
}

#line 1099 "gram.y"
break ;
case 220 : 
#line 1101 "gram.y"
{ yyval . __C10_p = (struct node *)_name__ctor ( (struct name *)0 , oper_name ( (_au1_yypvt [- 0 ]). __C10_t ) )
#line 1101 "gram.y"
;
yyval . __C10_pn -> _name_n_oper = (_au1_yypvt [- 0 ]). __C10_t ;
look_for_hidden ( (_au1_yypvt [-3]). __C10_pn , yyval . __C10_pn ) ;
}

#line 1104 "gram.y"
break ;
case 221 : 
#line 1106 "gram.y"
{ yyval . __C10_p = (_au1_yypvt [- 0 ]). __C10_p ;
sig_name ( yyval . __C10_pn ) ;
}

#line 1108 "gram.y"
break ;
case 222 : 
#line 1110 "gram.y"
{ yyval . __C10_p = (_au1_yypvt [- 0 ]). __C10_p ;
sig_name ( yyval . __C10_pn ) ;
yyval . __C10_pn -> _name__O6.__C6_n_qualifier = (_au1_yypvt [-3]). __C10_pn ;
}

#line 1113 "gram.y"
break ;
case 223 : 
#line 1115 "gram.y"
{ yyval . __C10_p = (_au1_yypvt [- 0 ]). __C10_p ;
sig_name ( yyval . __C10_pn ) ;
look_for_hidden ( (_au1_yypvt [-3]). __C10_pn , yyval . __C10_pn ) ;
}

#line 1118 "gram.y"
break ;
case 224 : 
#line 1126 "gram.y"
{ yyval . __C10_p = (struct node *)_name_normalize ( (_au1_yypvt [- 0 ]). __C10_pn , ((struct basetype *)(_au1_yypvt [-1]). __C10_p ), (struct
#line 1126 "gram.y"
block *)0 , (char )1 ) ;
}

#line 1126 "gram.y"
break ;
case 225 : 
#line 1130 "gram.y"
{ yyval . __C10_p = (struct node *)_basetype__ctor ( (struct basetype *)0 , (_au1_yypvt [- 0 ]). __C10_t , (struct name *)0 )
#line 1130 "gram.y"
;
}

#line 1130 "gram.y"
break ;
case 226 : 
#line 1132 "gram.y"
{ yyval . __C10_p = (struct node *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )97 , (_au1_yypvt [- 0 ]).
#line 1132 "gram.y"
__C10_pn ) ;
}

#line 1132 "gram.y"
break ;
case 227 : 
#line 1136 "gram.y"
{ yyval . __C10_p = (struct node *)_name_normalize ( (_au1_yypvt [- 0 ]). __C10_pn , ((struct basetype *)(_au1_yypvt [-1]). __C10_p ), (struct
#line 1136 "gram.y"
block *)0 , (char )1 ) ;
}

#line 1136 "gram.y"
break ;
case 228 : 
#line 1140 "gram.y"
{ yyval . __C10_p = (struct node *)_name_normalize ( (_au1_yypvt [- 0 ]). __C10_pn , ((struct basetype *)(_au1_yypvt [-1]). __C10_p ), (struct
#line 1140 "gram.y"
block *)0 , (char )1 ) ;
}

#line 1140 "gram.y"
break ;
case 229 : 
#line 1143 "gram.y"
{ yyval . __C10_p = (struct node *)_name_normalize ( (_au1_yypvt [- 0 ]). __C10_pn , ((struct basetype *)(_au1_yypvt [-1]). __C10_p ), (struct
#line 1143 "gram.y"
block *)0 , (char )0 ) ;
}

#line 1143 "gram.y"
break ;
case 230 : 
#line 1145 "gram.y"
{ yyval . __C10_p = (struct node *)_name_normalize ( (_au1_yypvt [-2]). __C10_pn , ((struct basetype *)(_au1_yypvt [-3]). __C10_p ), (struct block *)0 ,
#line 1145 "gram.y"
(char )0 ) ;
yyval . __C10_pn -> _expr__O4.__C4_n_initializer = (_au1_yypvt [- 0 ]). __C10_pe ;
}

#line 1147 "gram.y"
break ;
case 231 : 
#line 1151 "gram.y"
{ yyval . __C10_p = (struct node *)_fct__ctor ( (struct fct *)0 , (struct type *)0 , name_unlist ( (_au1_yypvt [-1]). __C10_nl )
#line 1151 "gram.y"
, (unsigned char )1 ) ;
}

#line 1151 "gram.y"
break ;
case 232 : 
#line 1153 "gram.y"
{ yyval . __C10_p = (struct node *)_fct__ctor ( (struct fct *)0 , (struct type *)0 , name_unlist ( (_au1_yypvt [-2]). __C10_nl )
#line 1153 "gram.y"
, (unsigned char )155 ) ;
}

#line 1153 "gram.y"
break ;
case 233 : 
#line 1155 "gram.y"
{ yyval . __C10_p = (struct node *)_fct__ctor ( (struct fct *)0 , (struct type *)0 , name_unlist ( (_au1_yypvt [-3]). __C10_nl )
#line 1155 "gram.y"
, (unsigned char )155 ) ;
}

#line 1155 "gram.y"
break ;
case 234 : 
#line 1159 "gram.y"
{ if ((_au1_yypvt [- 0 ]). __C10_p )
#line 1160 "gram.y"
if ((_au1_yypvt [-2]). __C10_p )
#line 1161 "gram.y"
( ((_au1_yypvt [-2]). __C10_nl -> _nlist_tail -> _name_n_list = (_au1_yypvt [-
#line 1161 "gram.y"
0 ]). __C10_pn ), ((_au1_yypvt [-2]). __C10_nl -> _nlist_tail = (_au1_yypvt [- 0 ]). __C10_pn )) ;
else { 
#line 1163 "gram.y"
error ( (char *)"AD syntax", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 1163 "gram.y"

#line 1164 "gram.y"
yyval . __C10_nl = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , (_au1_yypvt [- 0 ]). __C10_pn ) ;
}
else 
#line 1167 "gram.y"
error ( (char *)"AD syntax", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
}

#line 1168 "gram.y"
break ;
case 235 : 
#line 1170 "gram.y"
{ if ((_au1_yypvt [- 0 ]). __C10_p )yyval . __C10_nl = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , (_au1_yypvt [- 0 ]).
#line 1170 "gram.y"
__C10_pn ) ;
}

#line 1170 "gram.y"
break ;
case 237 : 
#line 1176 "gram.y"
{ yyval . __C10_p = 0 ;
}

#line 1176 "gram.y"
break ;
case 238 : 
#line 1181 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long
#line 1181 "gram.y"
)(sizeof (struct ptr))) ), ( (Nt ++ ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr ->
#line 1181 "gram.y"
_pvtyp_typ = ((struct type *)0 )), ( (_au0__Xthis__ctor_ptr -> _ptr_rdo = ((char )0 )), ((_au0__Xthis__ctor_ptr ))) ) ) ) ) )
#line 1181 "gram.y"
;
}

#line 1181 "gram.y"
break ;
case 239 : 
#line 1183 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long
#line 1183 "gram.y"
)(sizeof (struct ptr))) ), ( (Nt ++ ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )158 )), ( (_au0__Xthis__ctor_ptr ->
#line 1183 "gram.y"
_pvtyp_typ = ((struct type *)0 )), ( (_au0__Xthis__ctor_ptr -> _ptr_rdo = ((char )0 )), ((_au0__Xthis__ctor_ptr ))) ) ) ) ) )
#line 1183 "gram.y"
;
}

#line 1183 "gram.y"
break ;
case 240 : 
#line 1185 "gram.y"
{ TOK _au3_t ;

#line 1186 "gram.y"
struct ptr *_au0__Xthis__ctor_ptr ;

#line 1185 "gram.y"
_au3_t = (_au1_yypvt [- 0 ]). __C10_t ;
switch (_au3_t ){ 
#line 1187 "gram.y"
case 170 : 
#line 1188 "gram.y"
{ 
#line 1226 "gram.y"
struct ea _au0__V20 ;

#line 1188 "gram.y"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"\"%k\" not implemented (ignored)", (struct ea *)( ( ((& _au0__V20 )-> _ea__O1.__C1_i = ((int )_au3_t )), (((&
#line 1188 "gram.y"
_au0__V20 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr))) ),
#line 1189 "gram.y"
( (Nt ++ ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)0 )),
#line 1189 "gram.y"
( (_au0__Xthis__ctor_ptr -> _ptr_rdo = ((char )0 )), ((_au0__Xthis__ctor_ptr ))) ) ) ) ) ) ;
break ;
default : 
#line 1192 "gram.y"
{ 
#line 1226 "gram.y"
struct ea _au0__V21 ;

#line 1192 "gram.y"
error ( (char *)"syntax error: *%k", (struct ea *)( ( ((& _au0__V21 )-> _ea__O1.__C1_i = ((int )_au3_t )), (((& _au0__V21 )))) )
#line 1192 "gram.y"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 26 : 
#line 1194 "gram.y"
yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof
#line 1194 "gram.y"
(struct ptr))) ), ( (Nt ++ ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ =
#line 1194 "gram.y"
((struct type *)0 )), ( (_au0__Xthis__ctor_ptr -> _ptr_rdo = ((char )1 )), ((_au0__Xthis__ctor_ptr ))) ) ) ) ) ) ;
#line 1194 "gram.y"
} } }
}
break ;
case 241 : 
#line 1198 "gram.y"
{ TOK _au3_t ;

#line 1199 "gram.y"
struct ptr *_au0__Xthis__ctor_ptr ;

#line 1198 "gram.y"
_au3_t = (_au1_yypvt [- 0 ]). __C10_t ;
switch (_au3_t ){ 
#line 1200 "gram.y"
case 170 : 
#line 1201 "gram.y"
{ 
#line 1226 "gram.y"
struct ea _au0__V22 ;

#line 1201 "gram.y"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"\"%k\" not implemented (ignored)", (struct ea *)( ( ((& _au0__V22 )-> _ea__O1.__C1_i = ((int )_au3_t )), (((&
#line 1201 "gram.y"
_au0__V22 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr))) ),
#line 1202 "gram.y"
( (Nt ++ ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )158 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)0 )),
#line 1202 "gram.y"
( (_au0__Xthis__ctor_ptr -> _ptr_rdo = ((char )0 )), ((_au0__Xthis__ctor_ptr ))) ) ) ) ) ) ;
break ;
default : 
#line 1205 "gram.y"
{ 
#line 1226 "gram.y"
struct ea _au0__V23 ;

#line 1205 "gram.y"
error ( (char *)"syntax error: &%k", (struct ea *)( ( ((& _au0__V23 )-> _ea__O1.__C1_i = ((int )_au3_t )), (((& _au0__V23 )))) )
#line 1205 "gram.y"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 26 : 
#line 1207 "gram.y"
yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof
#line 1207 "gram.y"
(struct ptr))) ), ( (Nt ++ ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )158 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ =
#line 1207 "gram.y"
((struct type *)0 )), ( (_au0__Xthis__ctor_ptr -> _ptr_rdo = ((char )1 )), ((_au0__Xthis__ctor_ptr ))) ) ) ) ) ) ;
#line 1207 "gram.y"
} } }
}
break ;
case 242 : 
#line 1211 "gram.y"
{ Pptr _au3_p ;

#line 1212 "gram.y"
struct ptr *_au0__Xthis__ctor_ptr ;

#line 1211 "gram.y"
_au3_p = (struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr))) ), (
#line 1211 "gram.y"
(Nt ++ ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)0 )), (
#line 1211 "gram.y"
(_au0__Xthis__ctor_ptr -> _ptr_rdo = ((char )0 )), ((_au0__Xthis__ctor_ptr ))) ) ) ) ) ) ;
_au3_p -> _ptr_memof = (((struct classdef *)(((struct basetype *)(_au1_yypvt [- 0 ]). __C10_pn -> _expr__O2.__C2_tp ))-> _basetype_b_name -> _expr__O2.__C2_tp ));
yyval . __C10_p = (struct node *)_au3_p ;
}

#line 1214 "gram.y"
break ;
case 243 : 
#line 1219 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_vec = 0 ), ( (_au0__Xthis__ctor_vec = (struct vec *)_new ( (long
#line 1219 "gram.y"
)(sizeof (struct vec))) ), ( (Nt ++ ), ( (_au0__Xthis__ctor_vec -> _node_base = 110 ), ( (_au0__Xthis__ctor_vec -> _pvtyp_typ = ((struct
#line 1219 "gram.y"
type *)0 )), ( (_au0__Xthis__ctor_vec -> _vec_dim = (((_au1_yypvt [-1]). __C10_pe != dummy )? (_au1_yypvt [-1]). __C10_pe : (((struct expr *)0 )))), ((_au0__Xthis__ctor_vec ))) ) )
#line 1219 "gram.y"
) ) ) ;
}

#line 1219 "gram.y"
break ;
case 244 : 
#line 1221 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_vec = 0 ), ( (_au0__Xthis__ctor_vec = (struct vec *)_new ( (long
#line 1221 "gram.y"
)(sizeof (struct vec))) ), ( (Nt ++ ), ( (_au0__Xthis__ctor_vec -> _node_base = 110 ), ( (_au0__Xthis__ctor_vec -> _pvtyp_typ = ((struct
#line 1221 "gram.y"
type *)0 )), ( (_au0__Xthis__ctor_vec -> _vec_dim = (_au1_yypvt [- 0 ]). __C10_pe ), ((_au0__Xthis__ctor_vec ))) ) ) ) ) ) ;
#line 1221 "gram.y"
}

#line 1221 "gram.y"
break ;
case 245 : 
#line 1223 "gram.y"
{ yyval . __C10_p = (struct node *)( (_au0__Xthis__ctor_vec = 0 ), ( (_au0__Xthis__ctor_vec = (struct vec *)_new ( (long
#line 1223 "gram.y"
)(sizeof (struct vec))) ), ( (Nt ++ ), ( (_au0__Xthis__ctor_vec -> _node_base = 110 ), ( (_au0__Xthis__ctor_vec -> _pvtyp_typ = ((struct
#line 1223 "gram.y"
type *)0 )), ( (_au0__Xthis__ctor_vec -> _vec_dim = ((struct expr *)0 )), ((_au0__Xthis__ctor_vec ))) ) ) ) ) ) ;
}

#line 1223 "gram.y"
break ;
}
goto yystack ;
}
;

/* the end */
