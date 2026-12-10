#line 1 "../../src/expand.c"

/* <<cfront 1.2.1 2/16/87>> */
/* < ../../src/expand.c */
char *_new(); char _delete(); char *_vec_new(); char _vec_delete();

#line 1 "../../src/expand.c"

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

#line 19 "../../src/expand.c"
extern char *temp (_au0_vn , _au0_fn , _au0_cn )char *_au0_vn ;

#line 19 "../../src/expand.c"
char *_au0_fn ;

#line 19 "../../src/expand.c"
char *_au0_cn ;

#line 23 "../../src/expand.c"
{ if (((_au0_vn [0 ])!= '_' )|| ((_au0_vn [1 ])!= 'X' )){ 
#line 24 "../../src/expand.c"
int _au2_vnl ;
int _au2_fnl ;
int _au2_cnl ;
char *_au2_s ;

#line 24 "../../src/expand.c"
_au2_vnl = strlen ( (char *)_au0_vn ) ;
_au2_fnl = strlen ( (char *)_au0_fn ) ;
_au2_cnl = (_au0_cn ? strlen ( (char *)_au0_cn ) : 0);
_au2_s = (((char *)_new ( (long )((sizeof (char ))* (((_au2_vnl + _au2_fnl )+ _au2_cnl )+ 5 ))) ));

#line 29 "../../src/expand.c"
(_au2_s [0 ])= '_' ;
(_au2_s [1 ])= 'X' ;
strcpy ( _au2_s + 2 , (char *)_au0_vn ) ;
(_au2_s [_au2_vnl + 2 ])= '_' ;
strcpy ( (_au2_s + _au2_vnl )+ 3 , (char *)_au0_fn ) ;
if (_au2_cnl ){ 
#line 35 "../../src/expand.c"
(_au2_s [(_au2_vnl + _au2_fnl )+ 3 ])= '_' ;
strcpy ( ((_au2_s + _au2_vnl )+ _au2_fnl )+ 4 , (char *)_au0_cn ) ;
}
return _au2_s ;
}
else 
#line 41 "../../src/expand.c"
return _au0_vn ;
}
;

#line 45 "../../src/expand.c"
Pname dcl_local (_au0_scope , _au0_an , _au0_fn )Ptable _au0_scope ;

#line 45 "../../src/expand.c"
Pname _au0_an ;

#line 45 "../../src/expand.c"
Pname _au0_fn ;
{ 
#line 55 "../../src/expand.c"
Pname _au1_cn ;
char *_au1_s ;
Pname _au1_nx ;

#line 66 "../../src/expand.c"
Pname _au1_r ;

#line 47 "../../src/expand.c"
if (_au0_scope == 0 ){ 
#line 48 "../../src/expand.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"cannot expand inlineF needing temporaryV in nonF context", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ,
#line 48 "../../src/expand.c"
(struct ea *)ea0 ) ;
return _au0_an ;
}
if (_au0_an -> _name_n_stclass == 31 ){ 
#line 52 "../../src/expand.c"
{ 
#line 71 "../../src/expand.c"
struct ea _au0__V10 ;

#line 52 "../../src/expand.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"static%n in inlineF", (struct ea *)( ( ((& _au0__V10 )-> _ea__O1.__C1_p = ((char *)_au0_an )), (((&
#line 52 "../../src/expand.c"
_au0__V10 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return _au0_an ;
} }
_au1_cn = _au0_fn -> _expr__O5.__C5_n_table -> _table_t_name ;

#line 55 "../../src/expand.c"
_au1_s = temp ( _au0_an -> _expr__O3.__C3_string , _au0_fn -> _expr__O3.__C3_string , _au1_cn ? _au1_cn -> _expr__O3.__C3_string : (((char *)0 ))) ;

#line 55 "../../src/expand.c"
_au1_nx = (struct name *)_name__ctor ( (struct name *)0 , _au1_s ) ;

#line 59 "../../src/expand.c"
_au1_nx -> _expr__O2.__C2_tp = _au0_an -> _expr__O2.__C2_tp ;
_au1_nx -> _expr__O2.__C2_tp -> _node_permanent = 1 ;
_au1_nx -> _name_n_used = _au0_an -> _name_n_used ;
_au1_nx -> _name_n_assigned_to = _au0_an -> _name_n_assigned_to ;
_au1_nx -> _name_n_addr_taken = _au0_an -> _name_n_addr_taken ;
_au1_nx -> _name_n_xref = _au0_an -> _name_n_xref ;
_au1_nx -> _name_lex_level = _au0_an -> _name_lex_level ;
_au1_r = _table_insert ( _au0_scope , _au1_nx , (unsigned char )0 ) ;
_au1_r -> _name_n_stclass = _au0_an -> _name_n_stclass ;
_name__dtor ( _au1_nx , 1) ;
_au1_r -> _name_where . _loc_line = 0 ;
return _au1_r ;
}
;
int needs_zero (_au0_e )Pexpr _au0_e ;

#line 79 "../../src/expand.c"
{ 
#line 80 "../../src/expand.c"
int _au1_val ;

#line 80 "../../src/expand.c"
int _au1_tmp ;
Pexpr _au1_ee ;

#line 80 "../../src/expand.c"
_au1_val = 0 ;

#line 80 "../../src/expand.c"
_au1_tmp = 1 ;
_au1_ee = _au0_e -> _expr__O3.__C3_e1 ;
if (_au1_ee -> _expr__O2.__C2_tp == 0 )return (int )0 ;

#line 84 "../../src/expand.c"
xxx :
#line 85 "../../src/expand.c"
switch (_au1_ee -> _expr__O2.__C2_tp -> _node_base ){ 
#line 86 "../../src/expand.c"
case 97 : 
#line 87 "../../src/expand.c"
case 123 : 
#line 88 "../../src/expand.c"
{ Pbase _au2_b ;

#line 88 "../../src/expand.c"
_au2_b = (((struct basetype *)_au1_ee -> _expr__O2.__C2_tp ));
if (_au2_b -> _basetype_b_name -> _expr__O2.__C2_tp -> _node_base == 119 )_au1_val += _au1_tmp ;
break ;
case 119 : 
#line 92 "../../src/expand.c"
_au1_val += _au1_tmp ;

#line 92 "../../src/expand.c"
break ;
}
}
if (_au1_tmp == 1 ){ 
#line 96 "../../src/expand.c"
_au1_tmp ++ ;

#line 96 "../../src/expand.c"
if (_au1_ee = _au0_e -> _expr__O4.__C4_e2 )goto xxx ;
}

#line 99 "../../src/expand.c"
return _au1_val ;
}
;
int ck_cast (_au0_t1 , _au0_t2 )Ptype _au0_t1 ;

#line 102 "../../src/expand.c"
Ptype _au0_t2 ;
{ 
#line 104 "../../src/expand.c"
/* enum _E11 */

#line 106 "../../src/expand.c"
while (_au0_t1 -> _node_base == 97 )_au0_t1 = (((struct basetype *)_au0_t1 ))-> _basetype_b_name -> _expr__O2.__C2_tp ;
while (_au0_t2 -> _node_base == 97 )_au0_t2 = (((struct basetype *)_au0_t2 ))-> _basetype_b_name -> _expr__O2.__C2_tp ;

#line 109 "../../src/expand.c"
if ((_au0_t1 -> _node_base != _au0_t2 -> _node_base )|| (_au0_t1 -> _node_base == 119 )){ 
#line 110 "../../src/expand.c"
if (_au0_t1 -> _node_base == 119 ){ 
#line 111 "../../src/expand.c"
Pname _au3_nn ;

#line 111 "../../src/expand.c"
_au3_nn = (((struct basetype *)_au0_t1 ))-> _basetype_b_name ;
if (! _au3_nn )return (int )0;

#line 114 "../../src/expand.c"
if ((_au3_nn -> _expr__O2.__C2_tp -> _node_base == 6 )&& ((((struct classdef *)_au3_nn -> _expr__O2.__C2_tp ))-> _classdef_csu == 36 ))
#line 116 "../../src/expand.c"
return (int )0;

#line 118 "../../src/expand.c"
if ((_au0_t2 -> _node_base == 119 )&& (! strcmp ( (char *)_au3_nn -> _expr__O3.__C3_string , (char *)(((struct basetype *)_au0_t2 ))-> _basetype_b_name -> _expr__O3.__C3_string )
#line 118 "../../src/expand.c"
))
#line 120 "../../src/expand.c"
return (int )0;
}
return (int )1;
}
return (int )0;
}
;
Pstmt _stmt_expand (_au0_this )
#line 650 "../../src/cfront.h"
struct stmt *_au0_this ;

#line 135 "../../src/expand.c"
{ 
#line 136 "../../src/expand.c"
if (_au0_this == 0 ){ 
#line 280 "../../src/expand.c"
struct ea _au0__V12 ;

#line 136 "../../src/expand.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"0->S::expand() for%n", (struct ea *)( ( ((& _au0__V12 )-> _ea__O1.__C1_p = ((char *)expand_fn )), (((&
#line 136 "../../src/expand.c"
_au0__V12 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} 
#line 139 "../../src/expand.c"
if (_au0_this -> _stmt_memtbl ){ 
#line 140 "../../src/expand.c"
register Ptable _au2_t ;
register int _au2_i ;
register Pname _au2_n ;

#line 140 "../../src/expand.c"
_au2_t = _au0_this -> _stmt_memtbl ;

#line 142 "../../src/expand.c"
for(_au2_n = _table_get_mem ( _au2_t , _au2_i = 1 ) ;_au2_n ;_au2_n = _table_get_mem ( _au2_t , ++ _au2_i ) ) { 
#line 143 "../../src/expand.c"
if (_au2_n ->
#line 143 "../../src/expand.c"
_name_n_stclass == 31 ){ 
#line 144 "../../src/expand.c"
{ 
#line 280 "../../src/expand.c"
struct ea _au0__V13 ;

#line 144 "../../src/expand.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"static%n in inlineF", (struct ea *)( ( ((& _au0__V13 )-> _ea__O1.__C1_p = ((char *)_au2_n )), (((&
#line 144 "../../src/expand.c"
_au0__V13 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au2_n -> _name_n_stclass = 2 ;
} }
_au2_n -> _name_where . _loc_line = 0 ;
}
}

#line 151 "../../src/expand.c"
if (expand_tbl ){ 
#line 152 "../../src/expand.c"
Pexpr _au2_ee ;
static int _static_ret_seen = 0 ;

#line 155 "../../src/expand.c"
if (_au0_this -> _stmt_memtbl ){ 
#line 156 "../../src/expand.c"
int _au3_i ;
Pname _au3_n ;
Ptable _au3_tbl ;

#line 158 "../../src/expand.c"
_au3_tbl = _au0_this -> _stmt_memtbl ;
for(_au3_n = _table_get_mem ( _au3_tbl , _au3_i = 1 ) ;_au3_n ;_au3_n = _table_get_mem ( _au3_tbl , ++ _au3_i ) ) { 
#line 160 "../../src/expand.c"
if ((_au3_n ->
#line 160 "../../src/expand.c"
_node_base != 85 )|| (_au3_n -> _expr__O2.__C2_tp == (struct type *)any_type ))continue ;
if ((_au0_this -> _node_base == 116 )&& (_au3_n -> _name_lex_level < ((((struct fct *)expand_fn -> _expr__O2.__C2_tp ))-> _fct_memof ? 3 : 2 )))
#line 163 "../../src/expand.c"
continue ;
{ Pname _au4_nn ;

#line 164 "../../src/expand.c"
_au4_nn = dcl_local ( scope , _au3_n , expand_fn ) ;
_au4_nn -> _node_base = 85 ;
_au3_n -> _expr__O3.__C3_string = _au4_nn -> _expr__O3.__C3_string ;
}
}
}
switch (_au0_this -> _node_base ){ 
#line 171 "../../src/expand.c"
default : 
#line 172 "../../src/expand.c"
{ 
#line 280 "../../src/expand.c"
struct ea _au0__V14 ;

#line 280 "../../src/expand.c"
struct ea _au0__V15 ;

#line 172 "../../src/expand.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"%kS in inline%n", (struct ea *)( ( ((& _au0__V14 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )),
#line 172 "../../src/expand.c"
(((& _au0__V14 )))) ) , (struct ea *)( ( ((& _au0__V15 )-> _ea__O1.__C1_p = ((char *)expand_fn )), (((& _au0__V15 ))))
#line 172 "../../src/expand.c"
) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (((struct stmt *)dummy ));

#line 175 "../../src/expand.c"
case 116 : 
#line 176 "../../src/expand.c"
if (_au0_this -> _stmt_s_list ){ 
#line 177 "../../src/expand.c"
_au2_ee = (((struct expr *)_stmt_expand ( _au0_this -> _stmt_s_list ) ));
if (_au0_this -> _stmt_s ){ 
#line 179 "../../src/expand.c"
_au2_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , ((struct expr *)_stmt_expand ( _au0_this ->
#line 179 "../../src/expand.c"
_stmt_s ) ), _au2_ee ) ;
_au2_ee -> _node_permanent = 1 ;
}
return (((struct stmt *)_au2_ee ));
}

#line 185 "../../src/expand.c"
if (_au0_this -> _stmt_s )return _stmt_expand ( _au0_this -> _stmt_s ) ;

#line 187 "../../src/expand.c"
return (((struct stmt *)zero ));

#line 189 "../../src/expand.c"
case 166 : 
#line 190 "../../src/expand.c"
_au2_ee = (_au0_this -> _stmt__O8.__C8_s2 ? (((struct expr *)_stmt_expand ( _au0_this -> _stmt__O8.__C8_s2 ) )): (((struct expr *)0 )));
_au2_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au0_this -> _stmt_s ? (((struct expr *)_stmt_expand ( _au0_this -> _stmt_s )
#line 191 "../../src/expand.c"
)): (((struct expr *)0 )), _au2_ee ) ;
if (_au0_this -> _stmt_s_list )_au2_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au2_ee , ((struct expr *)_stmt_expand ( _au0_this ->
#line 192 "../../src/expand.c"
_stmt_s_list ) )) ;
_au2_ee -> _node_permanent = 1 ;
return (((struct stmt *)_au2_ee ));

#line 196 "../../src/expand.c"
case 28 : 
#line 197 "../../src/expand.c"
_static_ret_seen = 1 ;
_au0_this -> _stmt_s_list = 0 ;

#line 200 "../../src/expand.c"
if (_au0_this -> _stmt__O8.__C8_e == 0 )
#line 201 "../../src/expand.c"
_au2_ee = zero ;
else { 
#line 204 "../../src/expand.c"
_au2_ee = _expr_expand ( _au0_this -> _stmt__O8.__C8_e ) ;
{ Ptype _au4_tt ;

#line 206 "../../src/expand.c"
struct texpr *_au0__Xthis__ctor_texpr ;

#line 205 "../../src/expand.c"
_au4_tt = (((struct fct *)expand_fn -> _expr__O2.__C2_tp ))-> _fct_returns ;
if (ck_cast ( _au4_tt , _au2_ee -> _expr__O2.__C2_tp ) )
#line 207 "../../src/expand.c"
_au2_ee = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ),
#line 207 "../../src/expand.c"
(_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )113 ), _au2_ee , (struct expr *)0 ) )) , (
#line 207 "../../src/expand.c"
(_au0__Xthis__ctor_texpr -> _expr__O5.__C5_tp2 = _au4_tt ), ((_au0__Xthis__ctor_texpr ))) ) ) ;
}
}
return (((struct stmt *)_au2_ee ));

#line 212 "../../src/expand.c"
case 72 : 
#line 213 "../../src/expand.c"
if ((_au0_this -> _stmt__O8.__C8_e == 0 )|| (_au0_this -> _stmt__O8.__C8_e == dummy ))
#line 214 "../../src/expand.c"
_au2_ee = zero ;
else { 
#line 216 "../../src/expand.c"
if (_au0_this -> _stmt__O8.__C8_e -> _node_base == 111 )_au0_this -> _stmt__O8.__C8_e = _au0_this -> _stmt__O8.__C8_e -> _expr__O3.__C3_e1 ;
_au2_ee = _expr_expand ( _au0_this -> _stmt__O8.__C8_e ) ;
}
if (_au0_this -> _stmt_s_list ){ 
#line 220 "../../src/expand.c"
_au2_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au2_ee , ((struct expr *)_stmt_expand (
#line 220 "../../src/expand.c"
_au0_this -> _stmt_s_list ) )) ;
_au2_ee -> _node_permanent = 1 ;
}
return (((struct stmt *)_au2_ee ));

#line 225 "../../src/expand.c"
case 1 : 
#line 226 "../../src/expand.c"
if (_au0_this -> _stmt_s_list ){ 
#line 227 "../../src/expand.c"
_au2_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au2_ee ,
#line 227 "../../src/expand.c"
((struct expr *)_stmt_expand ( _au0_this -> _stmt_s_list ) )) ;
_au2_ee -> _node_permanent = 1 ;
}
return (((struct stmt *)_au2_ee ));

#line 232 "../../src/expand.c"
case 20 : 
#line 233 "../../src/expand.c"
{ _static_ret_seen = 0 ;
{ Pexpr _au4_qq ;

#line 234 "../../src/expand.c"
_au4_qq = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )68 , ((struct expr *)_stmt_expand ( _au0_this -> _stmt_s ) ), (struct
#line 234 "../../src/expand.c"
expr *)0 ) ;
_au4_qq -> _expr__O5.__C5_cond = _expr_expand ( _au0_this -> _stmt__O8.__C8_e ) ;
_au4_qq -> _expr__O4.__C4_e2 = (_au0_this -> _stmt__O9.__C9_else_stmt ? (((struct expr *)_stmt_expand ( _au0_this -> _stmt__O9.__C9_else_stmt ) )): zero );

#line 238 "../../src/expand.c"
switch (needs_zero ( _au4_qq ) ){ 
#line 239 "../../src/expand.c"
case 1 : _au4_qq -> _expr__O3.__C3_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char
#line 239 "../../src/expand.c"
)71 , _au4_qq -> _expr__O3.__C3_e1 , zero ) ;

#line 239 "../../src/expand.c"
break ;
case 2 : _au4_qq -> _expr__O4.__C4_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au4_qq -> _expr__O4.__C4_e2 , zero )
#line 240 "../../src/expand.c"
;

#line 240 "../../src/expand.c"
break ;
}

#line 243 "../../src/expand.c"
if (_static_ret_seen && _au0_this -> _stmt_s_list )errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"S after \"return\" in inlineF", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ,
#line 243 "../../src/expand.c"
(struct ea *)ea0 ) ;
_static_ret_seen = 0 ;
if (_au0_this -> _stmt_s_list )_au4_qq = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au4_qq , ((struct expr *)_stmt_expand ( _au0_this ->
#line 245 "../../src/expand.c"
_stmt_s_list ) )) ;
_au4_qq -> _node_permanent = 1 ;
return (((struct stmt *)_au4_qq ));
}
}
} }
}
_au0_this -> _stmt_where . _loc_line = 0 ;

#line 254 "../../src/expand.c"
switch (_au0_this -> _node_base ){ 
#line 255 "../../src/expand.c"
default : 
#line 256 "../../src/expand.c"
if (_au0_this -> _stmt__O8.__C8_e )_au0_this -> _stmt__O8.__C8_e = _expr_expand ( _au0_this -> _stmt__O8.__C8_e ) ;
break ;
case 166 : 
#line 259 "../../src/expand.c"
if (_au0_this -> _stmt__O8.__C8_s2 )_au0_this -> _stmt__O8.__C8_s2 = _stmt_expand ( _au0_this -> _stmt__O8.__C8_s2 ) ;
break ;
case 1 : 
#line 262 "../../src/expand.c"
case 116 : 
#line 263 "../../src/expand.c"
break ;
case 16 : 
#line 265 "../../src/expand.c"
if (_au0_this -> _stmt__O9.__C9_for_init )_au0_this -> _stmt__O9.__C9_for_init = _stmt_expand ( _au0_this -> _stmt__O9.__C9_for_init ) ;
if (_au0_this -> _stmt__O7.__C7_e2 )_au0_this -> _stmt__O7.__C7_e2 = _expr_expand ( _au0_this -> _stmt__O7.__C7_e2 ) ;
break ;
case 115 : 
#line 269 "../../src/expand.c"
case 19 : 
#line 270 "../../src/expand.c"
case 28 : 
#line 271 "../../src/expand.c"
case 3 : 
#line 272 "../../src/expand.c"
case 7 : 
#line 273 "../../src/expand.c"
{ 
#line 280 "../../src/expand.c"
struct ea _au0__V16 ;

#line 280 "../../src/expand.c"
struct ea _au0__V17 ;

#line 273 "../../src/expand.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"%kS in inline%n", (struct ea *)( ( ((& _au0__V16 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )),
#line 273 "../../src/expand.c"
(((& _au0__V16 )))) ) , (struct ea *)( ( ((& _au0__V17 )-> _ea__O1.__C1_p = ((char *)expand_fn )), (((& _au0__V17 ))))
#line 273 "../../src/expand.c"
) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }

#line 276 "../../src/expand.c"
if (_au0_this -> _stmt_s )_au0_this -> _stmt_s = _stmt_expand ( _au0_this -> _stmt_s ) ;
if (_au0_this -> _stmt_s_list )_au0_this -> _stmt_s_list = _stmt_expand ( _au0_this -> _stmt_s_list ) ;
_au0_this -> _node_permanent = 1 ;
return _au0_this ;
}
;
Pexpr _expr_expand (_au0_this )
#line 524 "../../src/cfront.h"
struct expr *_au0_this ;

#line 283 "../../src/expand.c"
{ 
#line 284 "../../src/expand.c"
if (_au0_this == 0 )errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"E::expand(0)", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ,
#line 284 "../../src/expand.c"
(struct ea *)ea0 ) ;

#line 286 "../../src/expand.c"
switch (_au0_this -> _node_base ){ 
#line 287 "../../src/expand.c"
case 85 : 
#line 289 "../../src/expand.c"
if (expand_tbl && ((((struct name *)_au0_this ))-> _name_n_scope == 108 )){ 
#line 290 "../../src/expand.c"
Pname _au3_n ;
char *_au3_s ;

#line 293 "../../src/expand.c"
Pname _au3_cn ;

#line 290 "../../src/expand.c"
_au3_n = (((struct name *)_au0_this ));
_au3_s = _au3_n -> _expr__O3.__C3_string ;
if (((_au3_s [0 ])== '_' )&& ((_au3_s [1 ])== 'X' ))break ;
_au3_cn = expand_fn -> _expr__O5.__C5_n_table -> _table_t_name ;
_au3_n -> _expr__O3.__C3_string = temp ( _au3_s , expand_fn -> _expr__O3.__C3_string , _au3_cn ? _au3_cn -> _expr__O3.__C3_string : (((char *)0 ))) ;
}
case 144 : 
#line 297 "../../src/expand.c"
case 82 : 
#line 298 "../../src/expand.c"
case 83 : 
#line 299 "../../src/expand.c"
case 84 : 
#line 300 "../../src/expand.c"
case 150 : 
#line 301 "../../src/expand.c"
case 151 : 
#line 302 "../../src/expand.c"
case 152 :
#line 302 "../../src/expand.c"

#line 303 "../../src/expand.c"
case 81 : 
#line 304 "../../src/expand.c"
case 86 : 
#line 305 "../../src/expand.c"
case 165 : 
#line 306 "../../src/expand.c"
case 169 : 
#line 307 "../../src/expand.c"
break ;
case 168 : 
#line 309 "../../src/expand.c"
if (expand_tbl && (_au0_this -> _expr__O3.__C3_e1 == 0 )){ 
#line 310 "../../src/expand.c"
Pname _au3_fn ;
Pfct _au3_f ;

#line 310 "../../src/expand.c"
_au3_fn = _au0_this -> _expr__O5.__C5_il -> _iline_fct_name ;
_au3_f = (((struct fct *)_au3_fn -> _expr__O2.__C2_tp ));
if (((_au3_f -> _fct_returns == (struct type *)void_type )&& (_au3_f -> _fct_s_returns != (struct type *)int_type ))&& (_au3_fn -> _name_n_oper != 161 ))
#line 315 "../../src/expand.c"
{ 
#line 337 "../../src/expand.c"
struct ea _au0__V18 ;
#line 337 "../../src/expand.c"
struct ea _au0__V19 ;

#line 315 "../../src/expand.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"non-value-returning inline%n called in value-returning inline%n", (struct ea *)( ( ((& _au0__V18 )-> _ea__O1.__C1_p = ((char *)_au3_fn )), (((&
#line 315 "../../src/expand.c"
_au0__V18 )))) ) , (struct ea *)( ( ((& _au0__V19 )-> _ea__O1.__C1_p = ((char *)expand_fn )), (((& _au0__V19 )))) )
#line 315 "../../src/expand.c"
, (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
#line 317 "../../src/expand.c"
{ 
#line 337 "../../src/expand.c"
struct ea _au0__V20 ;

#line 317 "../../src/expand.c"
error ( (char *)"inline%n called before defined", (struct ea *)( ( ((& _au0__V20 )-> _ea__O1.__C1_p = ((char *)_au3_fn )), (((& _au0__V20 )))) )
#line 317 "../../src/expand.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
break ;
case 30 : 
#line 321 "../../src/expand.c"
case 113 : 
#line 322 "../../src/expand.c"
if (_au0_this -> _expr__O5.__C5_tp2 )_au0_this -> _expr__O5.__C5_tp2 -> _node_permanent = 1 ;
goto rrr ;
case 68 : 
#line 325 "../../src/expand.c"
_au0_this -> _expr__O5.__C5_cond = _expr_expand ( _au0_this -> _expr__O5.__C5_cond ) ;
default : 
#line 327 "../../src/expand.c"
if (_au0_this -> _expr__O4.__C4_e2 )_au0_this -> _expr__O4.__C4_e2 = _expr_expand ( _au0_this -> _expr__O4.__C4_e2 ) ;
case 44 : 
#line 329 "../../src/expand.c"
case 45 : 
#line 330 "../../src/expand.c"
rrr :
#line 331 "../../src/expand.c"
if (_au0_this -> _expr__O3.__C3_e1 )_au0_this -> _expr__O3.__C3_e1 = _expr_expand ( _au0_this -> _expr__O3.__C3_e1 ) ;
break ;
}

#line 335 "../../src/expand.c"
_au0_this -> _node_permanent = 1 ;
return _au0_this ;
}
;
bit _expr_not_simple (_au0_this )
#line 524 "../../src/cfront.h"
struct expr *_au0_this ;

#line 346 "../../src/expand.c"
{ 
#line 347 "../../src/expand.c"
int _au1_s ;

#line 349 "../../src/expand.c"
switch (_au0_this -> _node_base ){ 
#line 350 "../../src/expand.c"
default : 
#line 351 "../../src/expand.c"
return (char )2 ;
case 86 : 
#line 353 "../../src/expand.c"
case 150 : 
#line 354 "../../src/expand.c"
case 151 : 
#line 355 "../../src/expand.c"
case 82 : 
#line 356 "../../src/expand.c"
case 84 : 
#line 357 "../../src/expand.c"
case 83 : 
#line 358 "../../src/expand.c"
case 81 :
#line 358 "../../src/expand.c"

#line 359 "../../src/expand.c"
case 85 : 
#line 360 "../../src/expand.c"
return (char )0 ;
case 30 : 
#line 362 "../../src/expand.c"
return (char )(((_au0_this -> _expr__O3.__C3_e1 == 0 )|| (_au0_this -> _expr__O3.__C3_e1 == dummy ))? 0: (((int )_expr_not_simple ( _au0_this ->
#line 362 "../../src/expand.c"
_expr__O3.__C3_e1 ) )));
case 145 : 
#line 364 "../../src/expand.c"
case 112 : 
#line 365 "../../src/expand.c"
return _expr_not_simple ( _au0_this -> _expr__O4.__C4_e2 ) ;
case 113 : 
#line 367 "../../src/expand.c"
case 45 : 
#line 368 "../../src/expand.c"
case 44 : 
#line 369 "../../src/expand.c"
return _expr_not_simple ( _au0_this -> _expr__O3.__C3_e1 ) ;
case 107 : 
#line 371 "../../src/expand.c"
case 46 : 
#line 372 "../../src/expand.c"
case 47 : 
#line 373 "../../src/expand.c"
return _expr_not_simple ( _au0_this -> _expr__O4.__C4_e2 ) ;
case 111 : 
#line 375 "../../src/expand.c"
_au1_s = _expr_not_simple ( _au0_this -> _expr__O3.__C3_e1 ) ;
if (1 < _au1_s )return (char )2 ;
if (_au0_this -> _expr__O4.__C4_e2 == 0 )return (char )_au1_s ;
return (char )(_au1_s |= _expr_not_simple ( _au0_this -> _expr__O4.__C4_e2 ) );
case 50 : 
#line 380 "../../src/expand.c"
case 51 : 
#line 381 "../../src/expand.c"
case 53 : 
#line 382 "../../src/expand.c"
case 54 : 
#line 383 "../../src/expand.c"
case 55 : 
#line 384 "../../src/expand.c"
case 56 : 
#line 385 "../../src/expand.c"
case 57 :
#line 385 "../../src/expand.c"

#line 386 "../../src/expand.c"
case 52 : 
#line 387 "../../src/expand.c"
case 65 : 
#line 388 "../../src/expand.c"
case 64 : 
#line 389 "../../src/expand.c"
case 58 : 
#line 390 "../../src/expand.c"
case 59 : 
#line 391 "../../src/expand.c"
case 60 : 
#line 392 "../../src/expand.c"
case 61 :
#line 392 "../../src/expand.c"

#line 393 "../../src/expand.c"
case 62 : 
#line 394 "../../src/expand.c"
case 63 : 
#line 395 "../../src/expand.c"
case 66 : 
#line 396 "../../src/expand.c"
case 67 : 
#line 397 "../../src/expand.c"
case 71 : 
#line 398 "../../src/expand.c"
_au1_s = _expr_not_simple ( _au0_this -> _expr__O3.__C3_e1 )
#line 398 "../../src/expand.c"
;
if (1 < _au1_s )return (char )2 ;
return (char )(_au1_s |= _expr_not_simple ( _au0_this -> _expr__O4.__C4_e2 ) );
case 68 : 
#line 402 "../../src/expand.c"
_au1_s = _expr_not_simple ( _au0_this -> _expr__O5.__C5_cond ) ;
if (1 < _au1_s )return (char )2 ;
_au1_s |= _expr_not_simple ( _au0_this -> _expr__O3.__C3_e1 ) ;
if (1 < _au1_s )return (char )2 ;
return (char )(_au1_s |= _expr_not_simple ( _au0_this -> _expr__O4.__C4_e2 ) );
case 169 : 
#line 408 "../../src/expand.c"
if (curr_icall ){ 
#line 409 "../../src/expand.c"
Pname _au3_n ;
int _au3_argno ;
Pin _au3_il ;

#line 409 "../../src/expand.c"
_au3_n = (((struct name *)_au0_this ));
_au3_argno = _au3_n -> _name_n_val ;
for(_au3_il = curr_icall ;_au3_il ;_au3_il = _au3_il -> _iline_i_next ) 
#line 412 "../../src/expand.c"
if (_au3_n -> _expr__O5.__C5_n_table == _au3_il -> _iline_i_table )goto aok ;
goto bok ;
aok :
#line 415 "../../src/expand.c"
return (char )((_au3_il -> _iline_local [_au3_argno ])? 0: (((int )_expr_not_simple ( _au3_il -> _iline_arg [_au3_argno ]) )));
}
bok :{ 
#line 439 "../../src/expand.c"
struct ea _au0__V21 ;

#line 417 "../../src/expand.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"expand aname%n", (struct ea *)( ( ((& _au0__V21 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((&
#line 417 "../../src/expand.c"
_au0__V21 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 147 : 
#line 419 "../../src/expand.c"
case 157 : 
#line 420 "../../src/expand.c"
case 23 : 
#line 421 "../../src/expand.c"
case 109 : 
#line 422 "../../src/expand.c"
case 146 : 
#line 423 "../../src/expand.c"
case 168 : 
#line 424 "../../src/expand.c"
case 70 :
#line 424 "../../src/expand.c"

#line 425 "../../src/expand.c"
case 48 : 
#line 426 "../../src/expand.c"
case 49 : 
#line 427 "../../src/expand.c"
case 126 : 
#line 428 "../../src/expand.c"
case 127 : 
#line 429 "../../src/expand.c"
case 128 : 
#line 430 "../../src/expand.c"
case 129 : 
#line 431 "../../src/expand.c"
case 130 :
#line 431 "../../src/expand.c"

#line 432 "../../src/expand.c"
case 131 : 
#line 433 "../../src/expand.c"
case 132 : 
#line 434 "../../src/expand.c"
case 133 : 
#line 435 "../../src/expand.c"
case 134 : 
#line 436 "../../src/expand.c"
case 135 : 
#line 437 "../../src/expand.c"
return (char )2 ;
} }
}
;

#line 442 "../../src/expand.c"
Pexpr _fct_expand (_au0_this , _au0_fn , _au0_scope , _au0_ll )
#line 399 "../../src/cfront.h"
struct fct *_au0_this ;

#line 442 "../../src/expand.c"
Pname _au0_fn ;

#line 442 "../../src/expand.c"
Ptable _au0_scope ;

#line 442 "../../src/expand.c"
Pexpr _au0_ll ;

#line 450 "../../src/expand.c"
{ 
#line 471 "../../src/expand.c"
Pin _au1_il ;
Pexpr _au1_ic ;

#line 476 "../../src/expand.c"
Pname _au1_n ;
Pname _au1_at ;

#line 479 "../../src/expand.c"
int _au1_i ;
int _au1_not_simple ;

#line 487 "../../src/expand.c"
Pexpr _au2_ee ;

#line 488 "../../src/expand.c"
struct texpr *_au0__Xthis__ctor_texpr ;

#line 452 "../../src/expand.c"
if ((((((_au0_this -> _fct_body == 0 )&& (_au0_this -> _fct_f_expr == 0 ))|| ((_au0_this -> _type_defined & 02 )== 0 ))|| ((((struct fct *)_au0_fn -> _expr__O2.__C2_tp ))->
#line 452 "../../src/expand.c"
_fct_body -> _stmt_memtbl == _au0_scope ))|| (_au0_this -> _fct_f_inline == 2 ))|| (_au0_this -> _fct_last_expanded && (_au0_this -> _fct_last_expanded == curr_expr )))
#line 457 "../../src/expand.c"
{ 
#line 458 "../../src/expand.c"
( (_au0_fn -> _name_n_addr_taken ++
#line 458 "../../src/expand.c"
)) ;
if (_au0_fn -> _name_n_addr_taken == 1 ){ 
#line 460 "../../src/expand.c"
Pname _au3_nn ;

#line 460 "../../src/expand.c"
_au3_nn = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
(*_au3_nn )= (*_au0_fn );
_au3_nn -> _name_n_list = dcl_list ;
_au3_nn -> _name_n_sto = 31 ;
dcl_list = _au3_nn ;
}
return (struct expr *)0 ;
}

#line 469 "../../src/expand.c"
_au0_this -> _fct_f_inline = 2 ;

#line 471 "../../src/expand.c"
_au1_il = (((struct iline *)_new ( (long )(sizeof (struct iline ))) ));

#line 471 "../../src/expand.c"
_au1_ic = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
#line 471 "../../src/expand.c"
((unsigned char )168 ), ((struct expr *)0 ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O5.__C5_tp2 = ((struct type *)0 )),
#line 471 "../../src/expand.c"
((_au0__Xthis__ctor_texpr ))) ) ) ;

#line 473 "../../src/expand.c"
_au1_il -> _iline_fct_name = _au0_fn ;
_au1_ic -> _expr__O5.__C5_il = _au1_il ;
_au1_ic -> _expr__O2.__C2_tp = _au0_this -> _fct_returns ;
;

#line 476 "../../src/expand.c"
_au1_at = (_au0_this -> _fct_f_this ? _au0_this -> _fct_f_this : (_au0_this -> _fct_f_result ? _au0_this -> _fct_f_result : _au0_this -> _fct_argtype ));

#line 478 "../../src/expand.c"
if (_au1_at )_au1_il -> _iline_i_table = _au1_at -> _expr__O5.__C5_n_table ;
_au1_i = 0 ;

#line 479 "../../src/expand.c"
_au1_not_simple = 0 ;

#line 482 "../../src/expand.c"
for(_au1_n = _au1_at ;_au1_n ;( (_au1_n = _au1_n -> _name_n_list ), (_au1_i ++ )) ) { 
#line 486 "../../src/expand.c"
if (_au0_ll == 0 ){ 
#line 618 "../../src/expand.c"
struct ea _au0__V22 ;
#line 618 "../../src/expand.c"

#line 486 "../../src/expand.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"F::expand(%n):AX", (struct ea *)( ( ((& _au0__V22 )-> _ea__O1.__C1_p = ((char *)_au0_fn )), (((&
#line 486 "../../src/expand.c"
_au0__V22 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} ;

#line 489 "../../src/expand.c"
if (_au0_ll -> _node_base == 140 ){ 
#line 490 "../../src/expand.c"
_au2_ee = _au0_ll -> _expr__O3.__C3_e1 ;
_au0_ll = _au0_ll -> _expr__O4.__C4_e2 ;
}
else { 
#line 494 "../../src/expand.c"
_au2_ee = _au0_ll ;
_au0_ll = 0 ;
}

#line 498 "../../src/expand.c"
{ int _au2_s ;
Pname _au2_nn ;

#line 499 "../../src/expand.c"
_au2_nn = 0 ;

#line 501 "../../src/expand.c"
if (_au1_n -> _name_n_assigned_to == 111 ){ 
#line 502 "../../src/expand.c"
if ((_au2_ee != zero )&& (_expr_not_simple ( _au2_ee ) == 0 )){ 
#line 504 "../../src/expand.c"
(_au1_il -> _iline_local [_au1_i ])= 0 ;
#line 504 "../../src/expand.c"

#line 505 "../../src/expand.c"
goto zxc ;
}
}

#line 509 "../../src/expand.c"
if (_au1_n -> _name_n_addr_taken || _au1_n -> _name_n_assigned_to ){ 
#line 510 "../../src/expand.c"
_au2_nn = dcl_local ( _au0_scope , _au1_n , _au0_fn ) ;
_au2_nn -> _node_base = 85 ;
(_au1_il -> _iline_local [_au1_i ])= _au2_nn ;
++ _au1_not_simple ;
}
else if ((_au1_n -> _name_n_used && (_au2_s = _expr_not_simple ( _au2_ee ) ))&& ((1 < _au2_s )|| (1 < _au1_n -> _name_n_used )))
#line 517 "../../src/expand.c"
{ 
#line 518 "../../src/expand.c"
_au2_nn =
#line 518 "../../src/expand.c"
dcl_local ( _au0_scope , _au1_n , _au0_fn ) ;
_au2_nn -> _node_base = 85 ;
(_au1_il -> _iline_local [_au1_i ])= _au2_nn ;
++ _au1_not_simple ;
}
else if (_expr_not_simple ( _au2_ee ) ){ 
#line 525 "../../src/expand.c"
_au2_nn = dcl_local ( _au0_scope , _au1_n , _au0_fn ) ;
_au2_nn -> _node_base = 85 ;
(_au1_il -> _iline_local [_au1_i ])= _au2_nn ;
++ _au1_not_simple ;
}
else 
#line 531 "../../src/expand.c"
(_au1_il -> _iline_local [_au1_i ])= 0 ;
zxc :
#line 533 "../../src/expand.c"
(_au1_il -> _iline_arg [_au1_i ])= _au2_ee ;
(_au1_il -> _iline_tp [_au1_i ])= _au1_n -> _expr__O2.__C2_tp ;
}
}
{ Ptable _au1_tbl ;

#line 587 "../../src/expand.c"
Pstmt _au2_ss ;

#line 537 "../../src/expand.c"
_au1_tbl = _au0_this -> _fct_body -> _stmt_memtbl ;
if (_au0_this -> _fct_f_expr ){ 
#line 539 "../../src/expand.c"
char _au2_loc_var ;

#line 556 "../../src/expand.c"
Pexpr _au2_ex ;

#line 539 "../../src/expand.c"
_au2_loc_var = 0 ;

#line 542 "../../src/expand.c"
for(_au1_n = _table_get_mem ( _au1_tbl , _au1_i = 1 ) ;_au1_n ;_au1_n = _table_get_mem ( _au1_tbl , ++ _au1_i ) ) { 
#line 544 "../../src/expand.c"
if ((_au1_n ->
#line 544 "../../src/expand.c"
_node_base == 85 )&& ((_au1_n -> _name_n_used || _au1_n -> _name_n_assigned_to )|| _au1_n -> _name_n_addr_taken ))
#line 545 "../../src/expand.c"
{ 
#line 546 "../../src/expand.c"
Pname _au4_nn ;

#line 546 "../../src/expand.c"
_au4_nn = dcl_local ( _au0_scope , _au1_n , _au0_fn ) ;
_au4_nn -> _node_base = 85 ;
_au1_n -> _expr__O3.__C3_string = _au4_nn -> _expr__O3.__C3_string ;
_au2_loc_var ++ ;
}
}

#line 554 "../../src/expand.c"
if (_au1_not_simple || _au2_loc_var )_au0_this -> _fct_last_expanded = curr_expr ;

#line 556 "../../src/expand.c"
;
if (_au1_not_simple ){ 
#line 558 "../../src/expand.c"
Pexpr _au3_etail ;

#line 558 "../../src/expand.c"
_au3_etail = (_au2_ex = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , (struct expr *)0 , (struct expr *)0 ) );
#line 558 "../../src/expand.c"

#line 559 "../../src/expand.c"
for(_au1_i = 0 ;_au1_i < 8;_au1_i ++ ) { 
#line 560 "../../src/expand.c"
Pname _au4_n ;

#line 560 "../../src/expand.c"
_au4_n = (_au1_il -> _iline_local [_au1_i ]);
if (_au4_n == 0 )continue ;
{ Pexpr _au4_e ;

#line 562 "../../src/expand.c"
_au4_e = (_au1_il -> _iline_arg [_au1_i ]);

#line 564 "../../src/expand.c"
_au3_etail -> _expr__O3.__C3_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au4_n , _au4_e ) ;
if (-- _au1_not_simple )
#line 566 "../../src/expand.c"
_au3_etail = (_au3_etail -> _expr__O4.__C4_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , (struct expr *)0 ,
#line 566 "../../src/expand.c"
(struct expr *)0 ) );
else 
#line 568 "../../src/expand.c"
break ;
}
}

#line 570 "../../src/expand.c"
_au3_etail -> _expr__O4.__C4_e2 = _au0_this -> _fct_f_expr ;
}
else { 
#line 573 "../../src/expand.c"
_au2_ex = _au0_this -> _fct_f_expr ;
}
_au1_ic -> _expr__O3.__C3_e1 = _au2_ex ;
}
else { 
#line 578 "../../src/expand.c"
for(_au1_n = _table_get_mem ( _au1_tbl , _au1_i = 1 ) ;_au1_n ;_au1_n = _table_get_mem ( _au1_tbl , ++ _au1_i ) ) {
#line 578 "../../src/expand.c"

#line 581 "../../src/expand.c"
if ((_au1_n -> _node_base == 85 )&& ((_au1_n -> _name_n_used || _au1_n -> _name_n_assigned_to )|| _au1_n -> _name_n_addr_taken ))
#line 582 "../../src/expand.c"
{ 
#line 583 "../../src/expand.c"
Pname _au4_cn ;

#line 583 "../../src/expand.c"
_au4_cn = _au0_fn -> _expr__O5.__C5_n_table -> _table_t_name ;
_au1_n -> _expr__O3.__C3_string = temp ( _au1_n -> _expr__O3.__C3_string , _au0_fn -> _expr__O3.__C3_string , _au4_cn ? _au4_cn -> _expr__O3.__C3_string : (((char *)0 ))) ;
}
}
;
if (_au1_not_simple ){ 
#line 589 "../../src/expand.c"
_au0_this -> _fct_last_expanded = curr_expr ;
{ Pstmt _au3_st ;

#line 591 "../../src/expand.c"
struct estmt *_au0__Xthis__ctor_estmt ;

#line 590 "../../src/expand.c"
_au3_st = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
#line 590 "../../src/expand.c"
((unsigned char )72 ), curloc , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O8.__C8_e = ((struct expr *)0 )), ((_au0__Xthis__ctor_estmt )))
#line 590 "../../src/expand.c"
) ) ;
_au3_st -> _stmt_where . _loc_line = 0 ;
{ Pstmt _au3_stail ;

#line 593 "../../src/expand.c"
struct block *_au0__Xthis__ctor_block ;

#line 592 "../../src/expand.c"
_au3_stail = _au3_st ;
for(_au1_i = 0 ;_au1_i < 8;_au1_i ++ ) { 
#line 594 "../../src/expand.c"
Pname _au4_n ;

#line 594 "../../src/expand.c"
_au4_n = (_au1_il -> _iline_local [_au1_i ]);
if (_au4_n == 0 )continue ;
{ Pexpr _au4_e ;

#line 597 "../../src/expand.c"
struct estmt *_au0__Xthis__ctor_estmt ;

#line 596 "../../src/expand.c"
_au4_e = (_au1_il -> _iline_arg [_au1_i ]);
_au3_stail -> _stmt__O8.__C8_e = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au4_n , _au4_e ) ;

#line 599 "../../src/expand.c"
if (-- _au1_not_simple ){ 
#line 600 "../../src/expand.c"
_au3_stail = (_au3_stail -> _stmt_s_list = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ),
#line 600 "../../src/expand.c"
(_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )72 ), curloc , ((struct stmt *)0 )) )) , (
#line 600 "../../src/expand.c"
(_au0__Xthis__ctor_estmt -> _stmt__O8.__C8_e = ((struct expr *)0 )), ((_au0__Xthis__ctor_estmt ))) ) ) );
_au3_stail -> _stmt_where . _loc_line = 0 ;
}
else 
#line 604 "../../src/expand.c"
break ;
}
}

#line 606 "../../src/expand.c"
_au3_stail -> _stmt_s_list = (struct stmt *)_au0_this -> _fct_body ;
_au2_ss = (struct stmt *)( (_au0__Xthis__ctor_block = 0 ), ( ( (_au0__Xthis__ctor_block = 0 ), (_au0__Xthis__ctor_block = (struct block *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_block ),
#line 607 "../../src/expand.c"
(unsigned char )116 , curloc , _au3_st ) )) , ( (_au0__Xthis__ctor_block -> _stmt__O7.__C7_d = ((struct name *)0 )), ((_au0__Xthis__ctor_block ))) )
#line 607 "../../src/expand.c"
) ;
_au2_ss -> _stmt_where . _loc_line = 0 ;
}
}
}
else 
#line 610 "../../src/expand.c"
{ 
#line 611 "../../src/expand.c"
_au2_ss = (struct stmt *)_au0_this -> _fct_body ;
}
_au1_ic -> _expr__O4.__C4_e2 = (((struct expr *)_au2_ss ));
}

#line 616 "../../src/expand.c"
_au0_this -> _fct_f_inline = 1 ;
return _au1_ic ;
}
}
;

/* the end */
