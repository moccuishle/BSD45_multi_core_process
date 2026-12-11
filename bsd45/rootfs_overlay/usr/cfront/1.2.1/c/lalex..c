#line 1 "../../src/lalex.c"

/* <<cfront 1.2.1 2/16/87>> */
/* < ../../src/lalex.c */
char *_new(); char _delete(); char *_vec_new(); char _vec_delete();

#line 1 "../../src/lalex.c"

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

#line 2 "../../src/yystype.h"
union _C10 {	/* sizeof _C10 == 4 */

#line 3 "../../src/yystype.h"
char *__C10_s ;
TOK __C10_t ;
int __C10_i ;
struct loc __C10_l ;
Pname __C10_pn ;
Ptype __C10_pt ;
Pexpr __C10_pe ;
Pstmt __C10_ps ;
PP __C10_p ;
};
typedef union _C10 YYSTYPE ;
extern union _C10 yylval ;

#line 5 "../../src/tqueue.h"
extern int printf ();
extern int fprintf ();

#line 9 "../../src/tqueue.h"
struct toknode {	/* sizeof toknode == 16 */

#line 10 "../../src/tqueue.h"
TOK _toknode_tok ;
union _C10 _toknode_retval ;
struct toknode *_toknode_next ;
struct toknode *_toknode_last ;
};
struct toknode *_toknode__ctor ();

#line 17 "../../src/tqueue.h"
extern struct toknode *front ;
extern struct toknode *rear ;

#line 20 "../../src/tqueue.h"
extern char addtok ();
extern TOK deltok ();

#line 24 "../../src/tqueue.h"
extern char tlex ();
extern TOK lalex ();
extern char *malloc ();

#line 28 "../../src/tqueue.h"
extern union _C10 yylval ;
extern TOK tk ;

#line 31 "../../src/tqueue.h"
extern char *image ();

#line 28 "../../src/lalex.c"
struct toknode *front = 0 ;
struct toknode *rear = 0 ;

#line 31 "../../src/lalex.c"
struct toknode *free_toks = 0 ;

#line 34 "../../src/lalex.c"
struct toknode *_toknode__ctor (_au0_this , _au0_t , _au0_r )
#line 16 "../../src/tqueue.h"
struct toknode *_au0_this ;

#line 34 "../../src/lalex.c"
TOK _au0_t ;

#line 34 "../../src/lalex.c"
union _C10 _au0_r ;
{ 
#line 36 "../../src/lalex.c"
if (free_toks == 0 ){ 
#line 37 "../../src/lalex.c"
int _au2_i ;
register struct toknode *_au2_q ;

#line 37 "../../src/lalex.c"
_au2_i = (sizeof (struct toknode ));
_au2_q = (((struct toknode *)malloc ( (unsigned int )(16 * _au2_i )) ));
free_toks = _au2_q ;
for(( (_au2_q += 15), (_au2_q -> _toknode_next = 0 )) ;_au2_q != free_toks ;_au2_q -- ) (_au2_q - 1 )-> _toknode_next = _au2_q ;
}
_au0_this = free_toks ;
free_toks = free_toks -> _toknode_next ;
_au0_this -> _toknode_tok = _au0_t ;
_au0_this -> _toknode_retval = _au0_r ;
_au0_this -> _toknode_next = (_au0_this -> _toknode_last = 0 );
return _au0_this ;
}
;

#line 49 "../../src/lalex.c"

#line 57 "../../src/lalex.c"
extern char addtok (_au0_t , _au0_r )TOK _au0_t ;

#line 57 "../../src/lalex.c"
union _C10 _au0_r ;
{ 
#line 59 "../../src/lalex.c"
struct toknode *_au1_T ;

#line 59 "../../src/lalex.c"
_au1_T = (struct toknode *)_toknode__ctor ( (struct toknode *)0 , _au0_t , _au0_r ) ;
if (front == 0 )
#line 61 "../../src/lalex.c"
front = (rear = _au1_T );
else { 
#line 63 "../../src/lalex.c"
rear -> _toknode_next = _au1_T ;
_au1_T -> _toknode_last = rear ;
rear = _au1_T ;
}
}
;

#line 70 "../../src/lalex.c"
TOK tk ;

#line 72 "../../src/lalex.c"
extern TOK deltok ()
#line 73 "../../src/lalex.c"
{ 
#line 74 "../../src/lalex.c"
struct toknode *_au1_T ;

#line 75 "../../src/lalex.c"
struct toknode *_au0__Xthis__dtor_toknode ;

#line 74 "../../src/lalex.c"
_au1_T = front ;
tk = _au1_T -> _toknode_tok ;
yylval = _au1_T -> _toknode_retval ;
if (front = front -> _toknode_next )front -> _toknode_last = 0 ;
( (_au0__Xthis__dtor_toknode = _au1_T ), ( (_au0__Xthis__dtor_toknode ? ( (_au0__Xthis__dtor_toknode -> _toknode_next = free_toks ), ( (free_toks = _au0__Xthis__dtor_toknode ), ( (_au0__Xthis__dtor_toknode =
#line 78 "../../src/lalex.c"
0 ), (_au0__Xthis__dtor_toknode ? (_delete ( (char *)_au0__Xthis__dtor_toknode ) ): 0 )) ) ) : 0 )) ) ;
return tk ;
}
;
int scan_type ();
int scan_mod ();
int scan_tlist ();
int scan_suf ();
char get_tag ();
char scan_e ();

#line 90 "../../src/lalex.c"
struct toknode *latok = 0 ;

#line 92 "../../src/lalex.c"

#line 99 "../../src/lalex.c"

#line 106 "../../src/lalex.c"

#line 112 "../../src/lalex.c"
char insert_tok (_au0_t )TOK _au0_t ;
{ 
#line 114 "../../src/lalex.c"
struct toknode *_au1_nt ;

#line 114 "../../src/lalex.c"
_au1_nt = (struct toknode *)_toknode__ctor ( (struct toknode *)0 , _au0_t , yylval ) ;
_au1_nt -> _toknode_last = latok -> _toknode_last ;
_au1_nt -> _toknode_last -> _toknode_next = _au1_nt ;
_au1_nt -> _toknode_next = latok ;
latok -> _toknode_last = _au1_nt ;
latok = _au1_nt ;
}
;
char rep_cast ()
#line 124 "../../src/lalex.c"
{ 
#line 125 "../../src/lalex.c"
struct toknode *_au1_tt ;
struct toknode *_au1_junk ;

#line 125 "../../src/lalex.c"
_au1_tt = front -> _toknode_next ;
_au1_junk = _au1_tt -> _toknode_next ;
if (_au1_junk == latok )return ;
_au1_tt -> _toknode_tok = 97 ;
_au1_tt -> _toknode_retval . __C10_pt = (struct type *)any_type ;
_au1_tt -> _toknode_next = latok ;
latok -> _toknode_last -> _toknode_next = 0 ;
latok -> _toknode_last = _au1_tt ;
_au1_tt = _au1_junk ;
while (_au1_tt ){ 
#line 135 "../../src/lalex.c"
register struct toknode *_au2_tx ;

#line 136 "../../src/lalex.c"
struct toknode *_au0__Xthis__dtor_toknode ;

#line 135 "../../src/lalex.c"
_au2_tx = _au1_tt -> _toknode_next ;
( (_au0__Xthis__dtor_toknode = _au1_tt ), ( (_au0__Xthis__dtor_toknode ? ( (_au0__Xthis__dtor_toknode -> _toknode_next = free_toks ), ( (free_toks = _au0__Xthis__dtor_toknode ), ( (_au0__Xthis__dtor_toknode =
#line 136 "../../src/lalex.c"
0 ), (_au0__Xthis__dtor_toknode ? (_delete ( (char *)_au0__Xthis__dtor_toknode ) ): 0 )) ) ) : 0 )) ) ;
_au1_tt = _au2_tx ;
}
}
;

#line 147 "../../src/lalex.c"
int bad_cast = 0 ;

#line 149 "../../src/lalex.c"
extern TOK lalex ()
#line 150 "../../src/lalex.c"
{ 
#line 151 "../../src/lalex.c"
static int _static_nocast = 0 ;

#line 153 "../../src/lalex.c"
static int _static_incast = 0 ;
static int _static_in_enum ;
static int _static_fr ;
char _au1_en ;

#line 156 "../../src/lalex.c"
_au1_en = 0 ;

#line 158 "../../src/lalex.c"
switch (( ((front == 0 )? tlex ( ) : 0 ), ( (latok = front ), latok -> _toknode_tok ) )
#line 158 "../../src/lalex.c"
){ 
#line 159 "../../src/lalex.c"
case 13 : 
#line 160 "../../src/lalex.c"
_au1_en = 1 ;
case 156 : 
#line 162 "../../src/lalex.c"
switch (tk ){ 
#line 169 "../../src/lalex.c"
case 0 : 
#line 170 "../../src/lalex.c"
case 40 : 
#line 171 "../../src/lalex.c"
case 71 : 
#line 172 "../../src/lalex.c"
case 23 : 
#line 173 "../../src/lalex.c"
case 113 :
#line 173 "../../src/lalex.c"

#line 174 "../../src/lalex.c"
case 41 : 
#line 175 "../../src/lalex.c"
case 24 : 
#line 176 "../../src/lalex.c"
case 10 : 
#line 177 "../../src/lalex.c"
case 97 : 
#line 178 "../../src/lalex.c"
case 69 : 
#line 179 "../../src/lalex.c"
case 72 : 
#line 180 "../../src/lalex.c"
case 74 :
#line 180 "../../src/lalex.c"

#line 181 "../../src/lalex.c"
case 73 : 
#line 182 "../../src/lalex.c"
break ;
default : 
#line 184 "../../src/lalex.c"
{ 
#line 560 "../../src/lalex.c"
struct ea _au0__V11 ;

#line 184 "../../src/lalex.c"
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & curloc , (char *)"';' missing afterS orD before\"%k\"", (struct ea *)( ( ((& _au0__V11 )-> _ea__O1.__C1_i = ((int )latok -> _toknode_tok )),
#line 184 "../../src/lalex.c"
(((& _au0__V11 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (tk = 72 );
} }

#line 188 "../../src/lalex.c"
{ TOK _au3_t ;
TOK _au3_x ;

#line 188 "../../src/lalex.c"
_au3_t = ( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ), latok -> _toknode_tok )
#line 188 "../../src/lalex.c"
) ;

#line 191 "../../src/lalex.c"
switch (_au3_t ){ 
#line 192 "../../src/lalex.c"
case 123 : 
#line 193 "../../src/lalex.c"
_au3_x = ( ((latok == rear )? tlex ( ) : 0 ), ( (latok =
#line 193 "../../src/lalex.c"
latok -> _toknode_next ), latok -> _toknode_tok ) ) ;
break ;
case 80 : 
#line 196 "../../src/lalex.c"
_au3_x = ( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ),
#line 196 "../../src/lalex.c"
latok -> _toknode_tok ) ) ;
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 197 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;

#line 199 "../../src/lalex.c"
switch (_au3_x ){ 
#line 200 "../../src/lalex.c"
case 73 : 
#line 201 "../../src/lalex.c"
_static_in_enum = _au1_en ;
case 69 : 
#line 203 "../../src/lalex.c"
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct
#line 203 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;
_static_fr = 0 ;
goto ret ;
default : 
#line 207 "../../src/lalex.c"
{ Pname _au6_n ;

#line 207 "../../src/lalex.c"
_au6_n = _table_look ( ktbl , latok -> _toknode_retval . __C10_s , (unsigned char )159 ) ;
if (_au6_n == 0 ){ 
#line 209 "../../src/lalex.c"
_au6_n = (struct name *)_name__ctor ( (struct name *)0 , latok -> _toknode_retval . __C10_s ) ;
_au6_n -> _name_lex_level = 0 ;
_au6_n = _name_tname ( _au6_n , latok -> _toknode_last -> _toknode_retval . __C10_t ) ;
modified_tn = modified_tn -> _name_list_l ;
}
else { 
#line 215 "../../src/lalex.c"
switch (_au6_n -> _expr__O2.__C2_tp -> _node_base ){ 
#line 216 "../../src/lalex.c"
case 119 : 
#line 217 "../../src/lalex.c"
case 121 : 
#line 218 "../../src/lalex.c"
break ;
default : 
#line 220 "../../src/lalex.c"
{ 
#line 560 "../../src/lalex.c"
struct ea _au0__V12 ;

#line 560 "../../src/lalex.c"
struct ea _au0__V13 ;

#line 220 "../../src/lalex.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"hidden%n:%t", (struct ea *)( ( ((& _au0__V12 )-> _ea__O1.__C1_p = ((char *)_au6_n )), (((&
#line 220 "../../src/lalex.c"
_au0__V12 )))) ) , (struct ea *)( ( ((& _au0__V13 )-> _ea__O1.__C1_p = ((char *)_au6_n -> _expr__O2.__C2_tp )), (((& _au0__V13 ))))
#line 220 "../../src/lalex.c"
) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
latok -> _toknode_tok = 123 ;
latok -> _toknode_retval . __C10_pn = _au6_n ;
}
}
(( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ), latok -> _toknode_tok ) )
#line 227 "../../src/lalex.c"
);
break ;
case 73 : 
#line 230 "../../src/lalex.c"
_static_in_enum = _au1_en ;
default : 
#line 232 "../../src/lalex.c"
_static_fr = 0 ;
goto ret ;
}

#line 234 "../../src/lalex.c"
;

#line 237 "../../src/lalex.c"
switch (_au3_x ){ 
#line 238 "../../src/lalex.c"
case 73 : 
#line 239 "../../src/lalex.c"
_static_in_enum = _au1_en ;
case 69 : 
#line 241 "../../src/lalex.c"
_static_fr = 0 ;
goto ret ;
case 72 : 
#line 244 "../../src/lalex.c"
if ((tk != 23 )&& (_static_fr == 0 )){ 
#line 246 "../../src/lalex.c"
switch (tk ){ 
#line 247 "../../src/lalex.c"
case 0 : 
#line 248 "../../src/lalex.c"
case 74 : 
#line 249 "../../src/lalex.c"
case
#line 249 "../../src/lalex.c"
72 : break ;
default : 
#line 251 "../../src/lalex.c"
{ 
#line 560 "../../src/lalex.c"
struct ea _au0__V14 ;

#line 251 "../../src/lalex.c"
error ( (char *)"syntax error: invalid token: %k", (struct ea *)( ( ((& _au0__V14 )-> _ea__O1.__C1_i = ((int )tk )), (((& _au0__V14 )))) )
#line 251 "../../src/lalex.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }

#line 254 "../../src/lalex.c"
deltok ( ) ;
deltok ( ) ;
deltok ( ) ;
return lalex ( ) ;
}

#line 260 "../../src/lalex.c"
default : 
#line 261 "../../src/lalex.c"
deltok ( ) ;
_static_fr = 0 ;
goto ret ;
}
}

#line 267 "../../src/lalex.c"
case 40 : 
#line 269 "../../src/lalex.c"
_static_fr = 0 ;
if (_static_nocast ){ 
#line 271 "../../src/lalex.c"
_static_nocast = 0 ;
goto ret ;
}
else 
#line 276 "../../src/lalex.c"
if (_static_incast )
#line 277 "../../src/lalex.c"
goto ret ;

#line 279 "../../src/lalex.c"
bad_cast = 0 ;
if (scan_type ( ) ){ 
#line 281 "../../src/lalex.c"
if (scan_mod ( ) ){ 
#line 282 "../../src/lalex.c"
if (( ((latok == rear )? tlex ( )
#line 282 "../../src/lalex.c"
: 0 ), ( (latok = latok -> _toknode_next ), latok -> _toknode_tok ) ) != 41 )goto ret ;
switch (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ), latok -> _toknode_tok )
#line 283 "../../src/lalex.c"
) ){ 
#line 284 "../../src/lalex.c"
case 71 : case 41 : case 72 : case 73 : case 70 : 
#line 286 "../../src/lalex.c"
if (tk !=
#line 286 "../../src/lalex.c"
30 )goto ret ;
break ;

#line 289 "../../src/lalex.c"
case 54 : case 55 : case 50 : case 52 : 
#line 290 "../../src/lalex.c"
case 23 : case 9 : case 30 :
#line 290 "../../src/lalex.c"
case 160 : 
#line 291 "../../src/lalex.c"
case 46 : case 47 : case 95 : 
#line 292 "../../src/lalex.c"
case 40 : case 113 : 
#line 293 "../../src/lalex.c"
case 80 :
#line 293 "../../src/lalex.c"
case 97 : case 123 : 
#line 294 "../../src/lalex.c"
case 34 : case 24 : case 86 : 
#line 295 "../../src/lalex.c"
case 82 : case 83 :
#line 295 "../../src/lalex.c"
case 84 : case 81 : 
#line 297 "../../src/lalex.c"
break ;
default : 
#line 302 "../../src/lalex.c"
if (bad_cast )goto ret ;
else break ;
}
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 305 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;
front -> _toknode_tok = 113 ;
latok -> _toknode_tok = 122 ;
if (bad_cast ){ 
#line 309 "../../src/lalex.c"
error ( (char *)"can't cast toF", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 309 "../../src/lalex.c"

#line 310 "../../src/lalex.c"
rep_cast ( ) ;
}
_static_incast = 1 ;
}
}
goto ret ;
case 113 : 
#line 317 "../../src/lalex.c"
_static_incast ++ ;
goto ret ;
case 122 : 
#line 320 "../../src/lalex.c"
if ((-- _static_incast )== 0 )_static_nocast = 0 ;
goto ret ;
case 80 : 
#line 323 "../../src/lalex.c"
{ char *_au3_s ;

#line 323 "../../src/lalex.c"
_au3_s = front -> _toknode_retval . __C10_s ;

#line 325 "../../src/lalex.c"
_static_fr = 0 ;
_static_nocast = 1 ;
switch (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ), latok -> _toknode_tok )
#line 327 "../../src/lalex.c"
) ){ 
#line 328 "../../src/lalex.c"
case 80 : 
#line 329 "../../src/lalex.c"
{ 
#line 331 "../../src/lalex.c"
char *_au5_s2 ;

#line 331 "../../src/lalex.c"
_au5_s2 = latok -> _toknode_retval . __C10_s ;
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 332 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;
{ Pname _au5_n ;

#line 333 "../../src/lalex.c"
_au5_n = _table_look ( ktbl , _au3_s , (unsigned char )159 ) ;
if (_au5_n == 0 ){ 
#line 335 "../../src/lalex.c"
{ 
#line 560 "../../src/lalex.c"
struct ea _au0__V15 ;

#line 560 "../../src/lalex.c"
struct ea _au0__V16 ;

#line 560 "../../src/lalex.c"
struct ea _au0__V17 ;

#line 335 "../../src/lalex.c"
error ( (char *)"%s %s:TX (%s is not a TN)", (struct ea *)( ( ((& _au0__V15 )-> _ea__O1.__C1_p = ((char *)_au3_s )), (((& _au0__V15 )))) )
#line 335 "../../src/lalex.c"
, (struct ea *)( ( ((& _au0__V16 )-> _ea__O1.__C1_p = ((char *)_au5_s2 )), (((& _au0__V16 )))) ) , (struct
#line 335 "../../src/lalex.c"
ea *)( ( ((& _au0__V17 )-> _ea__O1.__C1_p = ((char *)_au3_s )), (((& _au0__V17 )))) ) , (struct ea *)ea0 ) ;
#line 335 "../../src/lalex.c"

#line 336 "../../src/lalex.c"
_au5_n = (struct name *)_name__ctor ( (struct name *)0 , _au3_s ) ;
_au5_n -> _name_lex_level = 0 ;
_au5_n = _name_tname ( _au5_n , (unsigned char )0 ) ;
modified_tn = modified_tn -> _name_list_l ;
_au5_n -> _expr__O2.__C2_tp = (struct type *)any_type ;
} }
else { 
#line 343 "../../src/lalex.c"
{ 
#line 560 "../../src/lalex.c"
struct ea _au0__V18 ;

#line 560 "../../src/lalex.c"
struct ea _au0__V19 ;

#line 560 "../../src/lalex.c"
struct ea _au0__V20 ;

#line 343 "../../src/lalex.c"
error ( (char *)"%s %s: %s is hidden", (struct ea *)( ( ((& _au0__V18 )-> _ea__O1.__C1_p = ((char *)_au3_s )), (((& _au0__V18 )))) )
#line 343 "../../src/lalex.c"
, (struct ea *)( ( ((& _au0__V19 )-> _ea__O1.__C1_p = ((char *)_au5_s2 )), (((& _au0__V19 )))) ) , (struct
#line 343 "../../src/lalex.c"
ea *)( ( ((& _au0__V20 )-> _ea__O1.__C1_p = ((char *)_au3_s )), (((& _au0__V20 )))) ) , (struct ea *)ea0 ) ;
#line 343 "../../src/lalex.c"
} }

#line 345 "../../src/lalex.c"
latok -> _toknode_tok = 123 ;
latok -> _toknode_retval . __C10_pn = _au5_n ;
break ;
}
}

#line 349 "../../src/lalex.c"
case 73 : 
#line 350 "../../src/lalex.c"
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct
#line 350 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;
front -> _toknode_retval . __C10_pn = (struct name *)_name__ctor ( (struct name *)0 , _au3_s ) ;
front -> _toknode_retval . __C10_pn -> _name_lex_level -- ;
break ;
default : 
#line 355 "../../src/lalex.c"
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct
#line 355 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;
front -> _toknode_retval . __C10_pn = (struct name *)_name__ctor ( (struct name *)0 , _au3_s ) ;
}
goto ret ;
}
case 4 : 
#line 361 "../../src/lalex.c"
case 8 : 
#line 362 "../../src/lalex.c"
case 175 : 
#line 363 "../../src/lalex.c"
case 12 : 
#line 364 "../../src/lalex.c"
_static_fr = 0 ;
switch (tk ){ 
#line 366 "../../src/lalex.c"
case 69 : 
#line 367 "../../src/lalex.c"
case 72 : 
#line 368 "../../src/lalex.c"
case 74 : 
#line 369 "../../src/lalex.c"
case 73 : 
#line 370 "../../src/lalex.c"
goto ret ;
default : 
#line 372 "../../src/lalex.c"
{ 
#line 560 "../../src/lalex.c"
struct ea _au0__V21 ;

#line 372 "../../src/lalex.c"
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & curloc , (char *)"';' missing afterS orD before\"%k\"", (struct ea *)( ( ((& _au0__V21 )-> _ea__O1.__C1_i = ((int )latok -> _toknode_tok )),
#line 372 "../../src/lalex.c"
(((& _au0__V21 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (tk = 72 );
} }
case 10 : 
#line 376 "../../src/lalex.c"
case 19 : 
#line 377 "../../src/lalex.c"
case 7 : 
#line 378 "../../src/lalex.c"
case 3 : 
#line 379 "../../src/lalex.c"
case 28 : 
#line 380 "../../src/lalex.c"
_static_fr = 0 ;
switch (tk ){ 
#line 382 "../../src/lalex.c"
case 12 : 
#line 383 "../../src/lalex.c"
case 10 : 
#line 384 "../../src/lalex.c"
case 69 : 
#line 385 "../../src/lalex.c"
case 41 : 
#line 386 "../../src/lalex.c"
case 72 : 
#line 387 "../../src/lalex.c"
case 74 :
#line 387 "../../src/lalex.c"

#line 388 "../../src/lalex.c"
case 73 : 
#line 389 "../../src/lalex.c"
goto ret ;
default : 
#line 391 "../../src/lalex.c"
{ 
#line 560 "../../src/lalex.c"
struct ea _au0__V22 ;

#line 391 "../../src/lalex.c"
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & curloc , (char *)"';' missing afterS orD before\"%k\"", (struct ea *)( ( ((& _au0__V22 )-> _ea__O1.__C1_i = ((int )latok -> _toknode_tok )),
#line 391 "../../src/lalex.c"
(((& _au0__V22 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (tk = 72 );
} }
case 20 : 
#line 395 "../../src/lalex.c"
case 39 : 
#line 396 "../../src/lalex.c"
case 16 : 
#line 397 "../../src/lalex.c"
case 33 : 
#line 398 "../../src/lalex.c"
_static_fr = 0 ;
switch (tk ){ 
#line 400 "../../src/lalex.c"
case 12 : 
#line 401 "../../src/lalex.c"
case 10 : 
#line 402 "../../src/lalex.c"
case 69 : 
#line 403 "../../src/lalex.c"
case 41 : 
#line 404 "../../src/lalex.c"
case 72 : 
#line 405 "../../src/lalex.c"
case 74 :
#line 405 "../../src/lalex.c"

#line 406 "../../src/lalex.c"
case 73 : 
#line 407 "../../src/lalex.c"
_static_nocast = 1 ;
goto ret ;
default : 
#line 410 "../../src/lalex.c"
{ 
#line 560 "../../src/lalex.c"
struct ea _au0__V23 ;

#line 410 "../../src/lalex.c"
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & curloc , (char *)"';' missing afterS orD before\"%k\"", (struct ea *)( ( ((& _au0__V23 )-> _ea__O1.__C1_i = ((int )latok -> _toknode_tok )),
#line 410 "../../src/lalex.c"
(((& _au0__V23 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (tk = 72 );
} }
case 97 : 
#line 415 "../../src/lalex.c"
_static_fr = 0 ;
switch (tk ){ 
#line 417 "../../src/lalex.c"
case 80 : 
#line 419 "../../src/lalex.c"
case 43 : 
#line 420 "../../src/lalex.c"
{ 
#line 560 "../../src/lalex.c"
struct ea _au0__V24 ;

#line 420 "../../src/lalex.c"
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & curloc , (char *)"';' missing afterS orD before\"%k\"", (struct ea *)( ( ((& _au0__V24 )-> _ea__O1.__C1_i = ((int )latok -> _toknode_tok )),
#line 420 "../../src/lalex.c"
(((& _au0__V24 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (tk = 72 );
} }
if (latok -> _toknode_retval . __C10_t == 18 )_static_fr = 1 ;
_static_nocast = 1 ;
goto ret ;
case 123 : 
#line 427 "../../src/lalex.c"
{ Pname _au3_n ;

#line 427 "../../src/lalex.c"
_au3_n = latok -> _toknode_retval . __C10_pn ;
if (_static_fr ){ 
#line 429 "../../src/lalex.c"
_static_nocast = 1 ;
_static_fr = 0 ;
goto ret ;
}
_static_fr = 0 ;
{ TOK _au3_otk ;

#line 434 "../../src/lalex.c"
_au3_otk = tk ;
switch (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ), latok -> _toknode_tok )
#line 435 "../../src/lalex.c"
) ){ 
#line 436 "../../src/lalex.c"
case 160 : 
#line 438 "../../src/lalex.c"
switch (( ((latok == rear )? tlex ( ) : 0 ), ( (latok =
#line 438 "../../src/lalex.c"
latok -> _toknode_next ), latok -> _toknode_tok ) ) ){ 
#line 439 "../../src/lalex.c"
case 50 : 
#line 440 "../../src/lalex.c"
deltok ( ) ;
deltok ( ) ;

#line 443 "../../src/lalex.c"
front -> _toknode_tok = 173 ;
front -> _toknode_retval . __C10_pn = _au3_n ;
_static_nocast = 1 ;
goto ret ;
default : 
#line 448 "../../src/lalex.c"
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct
#line 448 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;
}
break ;
default : ;
}

#line 454 "../../src/lalex.c"
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 454 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;
tk = _au3_otk ;

#line 457 "../../src/lalex.c"
switch (tk ){ 
#line 458 "../../src/lalex.c"
case 97 : 
#line 460 "../../src/lalex.c"
switch (( ((latok == rear )? tlex ( ) : 0 ), ( (latok =
#line 460 "../../src/lalex.c"
latok -> _toknode_next ), latok -> _toknode_tok ) ) ){ 
#line 461 "../../src/lalex.c"
case 72 : 
#line 462 "../../src/lalex.c"
case 43 : 
#line 463 "../../src/lalex.c"
case 69 : 
#line 464 "../../src/lalex.c"
case 70 :
#line 464 "../../src/lalex.c"

#line 465 "../../src/lalex.c"
goto hid ;

#line 467 "../../src/lalex.c"
default : 
#line 468 "../../src/lalex.c"
_static_nocast = 1 ;
goto ret ;
}

#line 472 "../../src/lalex.c"
case 123 : 
#line 473 "../../src/lalex.c"
switch (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ),
#line 473 "../../src/lalex.c"
latok -> _toknode_tok ) ) ){ 
#line 474 "../../src/lalex.c"
case 160 : 
#line 475 "../../src/lalex.c"
case 45 : 
#line 476 "../../src/lalex.c"
_static_nocast = 1 ;
goto ret ;
}
hid :
#line 480 "../../src/lalex.c"
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 480 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;
_name_hide ( _au3_n ) ;
_au3_n = (struct name *)_name__ctor ( (struct name *)0 , _au3_n -> _expr__O3.__C3_string ) ;
_au3_n -> _name_n_oper = 123 ;
latok -> _toknode_tok = 80 ;
latok -> _toknode_retval . __C10_pn = _au3_n ;
}
}
}

#line 488 "../../src/lalex.c"
case 23 : 
#line 489 "../../src/lalex.c"
_static_fr = 0 ;
_static_nocast = 1 ;
goto ret ;

#line 511 "../../src/lalex.c"
case 74 : 
#line 513 "../../src/lalex.c"
_static_fr = 0 ;
switch (tk ){ 
#line 515 "../../src/lalex.c"
case 74 : 
#line 516 "../../src/lalex.c"
case 73 : 
#line 517 "../../src/lalex.c"
case 72 : 
#line 518 "../../src/lalex.c"
break ;
default : 
#line 520 "../../src/lalex.c"
{ TOK _au4_t ;
struct loc _au4_x ;

#line 521 "../../src/lalex.c"
_au4_x = curloc ;
switch (_au4_t = ( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ), latok ->
#line 522 "../../src/lalex.c"
_toknode_tok ) ) ){ 
#line 523 "../../src/lalex.c"
case 12 : 
#line 524 "../../src/lalex.c"
case 74 : 
#line 525 "../../src/lalex.c"
case 71 : 
#line 526 "../../src/lalex.c"
case 72 : 
#line 527 "../../src/lalex.c"
case 41 : 
#line 528 "../../src/lalex.c"
break
#line 528 "../../src/lalex.c"
;
default : 
#line 533 "../../src/lalex.c"
if (_static_in_enum == 0 ){ 
#line 534 "../../src/lalex.c"
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & _au4_x , (char *)"';'X at end ofS orD before '}'", (struct ea *)ea0 , (struct ea *)ea0 ,
#line 534 "../../src/lalex.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
return (tk = 72 );
}
_static_in_enum = 0 ;
}
}
}
_static_in_enum = 0 ;
default : 
#line 543 "../../src/lalex.c"
_static_fr = 0 ;
_static_nocast = 0 ;
goto ret ;
}
ret :
#line 551 "../../src/lalex.c"
{ struct toknode *_au1_T ;

#line 552 "../../src/lalex.c"
struct toknode *_au0__Xthis__dtor_toknode ;

#line 551 "../../src/lalex.c"
_au1_T = front ;
tk = _au1_T -> _toknode_tok ;
yylval = _au1_T -> _toknode_retval ;
if (front = front -> _toknode_next )front -> _toknode_last = 0 ;
( (_au0__Xthis__dtor_toknode = _au1_T ), ( (_au0__Xthis__dtor_toknode ? ( (_au0__Xthis__dtor_toknode -> _toknode_next = free_toks ), ( (free_toks = _au0__Xthis__dtor_toknode ), ( (_au0__Xthis__dtor_toknode =
#line 555 "../../src/lalex.c"
0 ), (_au0__Xthis__dtor_toknode ? (_delete ( (char *)_au0__Xthis__dtor_toknode ) ): 0 )) ) ) : 0 )) ) ;

#line 557 "../../src/lalex.c"
return tk ;
}
}
;

#line 563 "../../src/lalex.c"
extern int scan_type ()
#line 572 "../../src/lalex.c"
{ 
#line 573 "../../src/lalex.c"
int _au1_is_type ;

#line 573 "../../src/lalex.c"
_au1_is_type = 0 ;
for(;;) 
#line 575 "../../src/lalex.c"
switch (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ), latok ->
#line 575 "../../src/lalex.c"
_toknode_tok ) ) ){ 
#line 576 "../../src/lalex.c"
case 123 : 
#line 577 "../../src/lalex.c"
if (( ((latok == rear )? tlex ( ) : 0 ), (
#line 577 "../../src/lalex.c"
(latok = latok -> _toknode_next ), latok -> _toknode_tok ) ) == 160 ){ 
#line 578 "../../src/lalex.c"
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int
#line 578 "../../src/lalex.c"
)'i' , (char *)"token q backup", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok =
#line 578 "../../src/lalex.c"
latok -> _toknode_last )) ;
goto def ;
}
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 581 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;
goto ttt ;
case 156 : 
#line 584 "../../src/lalex.c"
case 13 : 
#line 585 "../../src/lalex.c"
get_tag ( ) ;
case 97 : 
#line 587 "../../src/lalex.c"
ttt :
#line 588 "../../src/lalex.c"
_au1_is_type = 1 ;
continue ;
default : 
#line 591 "../../src/lalex.c"
def :
#line 592 "../../src/lalex.c"
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct
#line 592 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;
return _au1_is_type ;
}
}
;

#line 598 "../../src/lalex.c"
extern int scan_mod ()
#line 606 "../../src/lalex.c"
{ 
#line 607 "../../src/lalex.c"
for(;;) 
#line 608 "../../src/lalex.c"
switch (( ((latok == rear )? tlex ( ) : 0 ), ( (latok =
#line 608 "../../src/lalex.c"
latok -> _toknode_next ), latok -> _toknode_tok ) ) ){ 
#line 609 "../../src/lalex.c"
case 52 : 
#line 610 "../../src/lalex.c"
case 50 : 
#line 611 "../../src/lalex.c"
continue ;
case 40 : 
#line 613 "../../src/lalex.c"
switch (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ),
#line 613 "../../src/lalex.c"
latok -> _toknode_tok ) ) ){ 
#line 614 "../../src/lalex.c"
case 52 : 
#line 615 "../../src/lalex.c"
case 50 : 
#line 616 "../../src/lalex.c"
case 40 : 
#line 617 "../../src/lalex.c"
case 42 : 
#line 618 "../../src/lalex.c"
( ((latok ->
#line 618 "../../src/lalex.c"
_toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 618 "../../src/lalex.c"
ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;
if (! scan_mod ( ) )return (int )0 ;
if (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ), latok -> _toknode_tok )
#line 620 "../../src/lalex.c"
) != 41 )return (int )0 ;
if (! scan_suf ( ) )return (int )0 ;
return 1 ;
case 156 : case 13 : case 97 : case 123 : 
#line 624 "../../src/lalex.c"
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int
#line 624 "../../src/lalex.c"
)'i' , (char *)"token q backup", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok =
#line 624 "../../src/lalex.c"
latok -> _toknode_last )) ;
if (! scan_tlist ( ) )return (int )0 ;
if (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ), latok -> _toknode_tok )
#line 626 "../../src/lalex.c"
) != 41 )return (int )0 ;

#line 628 "../../src/lalex.c"
case 41 : 
#line 629 "../../src/lalex.c"
bad_cast = 1 ;
if (! scan_suf ( ) )return (int )0 ;
return 1 ;
default : 
#line 633 "../../src/lalex.c"
return (int )0 ;
}
case 42 : 
#line 636 "../../src/lalex.c"
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct
#line 636 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;
if (! scan_suf ( ) )return (int )0 ;
return 1 ;
case 41 : 
#line 640 "../../src/lalex.c"
case 71 : 
#line 641 "../../src/lalex.c"
case 155 : 
#line 642 "../../src/lalex.c"
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char
#line 642 "../../src/lalex.c"
*)"token q backup", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last ))
#line 642 "../../src/lalex.c"
;
return 1 ;
case 123 : 
#line 645 "../../src/lalex.c"
if (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ),
#line 645 "../../src/lalex.c"
latok -> _toknode_tok ) ) == 160 ){ 
#line 646 "../../src/lalex.c"
if (( ((latok == rear )? tlex ( ) : 0 ), (
#line 646 "../../src/lalex.c"
(latok = latok -> _toknode_next ), latok -> _toknode_tok ) ) == 50 )continue ;
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 647 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;
}
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 649 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;
default : 
#line 651 "../../src/lalex.c"
return (int )0 ;
}
}
;

#line 656 "../../src/lalex.c"
extern int scan_suf ()
#line 666 "../../src/lalex.c"
{ 
#line 667 "../../src/lalex.c"
int _au1_found ;

#line 667 "../../src/lalex.c"
_au1_found = 0 ;
for(;;) 
#line 669 "../../src/lalex.c"
switch (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ), latok ->
#line 669 "../../src/lalex.c"
_toknode_tok ) ) ){ 
#line 670 "../../src/lalex.c"
case 42 : 
#line 671 "../../src/lalex.c"
scan_e ( ) ;
_au1_found = 1 ;
continue ;
case 40 : 
#line 675 "../../src/lalex.c"
if (! scan_tlist ( ) )return (int )0 ;
if (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ), latok -> _toknode_tok )
#line 676 "../../src/lalex.c"
) != 41 )return (int )0 ;
if (_au1_found )
#line 678 "../../src/lalex.c"
bad_cast = 1 ;
else 
#line 680 "../../src/lalex.c"
_au1_found = 1 ;
continue ;
default : 
#line 683 "../../src/lalex.c"
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct
#line 683 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;
return 1 ;
}
}
;

#line 689 "../../src/lalex.c"
extern int scan_tlist ()
#line 694 "../../src/lalex.c"
{ 
#line 695 "../../src/lalex.c"
for(;;) { 
#line 696 "../../src/lalex.c"
switch (( ((latok == rear )? tlex ( ) : 0 ), (
#line 696 "../../src/lalex.c"
(latok = latok -> _toknode_next ), latok -> _toknode_tok ) ) ){ 
#line 697 "../../src/lalex.c"
case 156 : 
#line 698 "../../src/lalex.c"
case 13 : 
#line 699 "../../src/lalex.c"
get_tag ( ) ;
#line 699 "../../src/lalex.c"

#line 700 "../../src/lalex.c"
case 97 : 
#line 701 "../../src/lalex.c"
case 123 : 
#line 702 "../../src/lalex.c"
scan_type ( ) ;
break ;
case 155 : 
#line 705 "../../src/lalex.c"
if (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ),
#line 705 "../../src/lalex.c"
latok -> _toknode_tok ) ) != 41 ){ 
#line 706 "../../src/lalex.c"
error ( (char *)"missing ')' after '...'", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ,
#line 706 "../../src/lalex.c"
(struct ea *)ea0 ) ;
insert_tok ( (unsigned char )41 ) ;
}
case 41 : 
#line 710 "../../src/lalex.c"
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct
#line 710 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;
return 1 ;
default : 
#line 713 "../../src/lalex.c"
return (int )0 ;
}

#line 717 "../../src/lalex.c"
if (! scan_mod ( ) )return (int )0 ;

#line 719 "../../src/lalex.c"
switch (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ), latok -> _toknode_tok )
#line 719 "../../src/lalex.c"
) ){ 
#line 720 "../../src/lalex.c"
case 71 : 
#line 721 "../../src/lalex.c"
continue ;
case 155 : 
#line 723 "../../src/lalex.c"
if (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ),
#line 723 "../../src/lalex.c"
latok -> _toknode_tok ) ) != 41 ){ 
#line 724 "../../src/lalex.c"
error ( (char *)"missing ')' after '...'", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ,
#line 724 "../../src/lalex.c"
(struct ea *)ea0 ) ;
insert_tok ( (unsigned char )41 ) ;
}
case 41 : 
#line 728 "../../src/lalex.c"
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct
#line 728 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;
return 1 ;
default : 
#line 731 "../../src/lalex.c"
return (int )0 ;
}
}
}
;
extern char get_tag ()
#line 738 "../../src/lalex.c"
{ 
#line 739 "../../src/lalex.c"
switch (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok ->
#line 739 "../../src/lalex.c"
_toknode_next ), latok -> _toknode_tok ) ) ){ 
#line 740 "../../src/lalex.c"
default : 
#line 741 "../../src/lalex.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'e' , (char *)"missing tag", (struct ea *)ea0 ,
#line 741 "../../src/lalex.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
insert_tok ( (unsigned char )80 ) ;
latok -> _toknode_retval . __C10_s = "__MISSING__";
case 80 : 
#line 745 "../../src/lalex.c"
{ 
#line 746 "../../src/lalex.c"
Pname _au3_n ;

#line 746 "../../src/lalex.c"
_au3_n = _table_look ( ktbl , latok -> _toknode_retval . __C10_s , (unsigned char )159 ) ;
if (_au3_n == 0 ){ 
#line 748 "../../src/lalex.c"
_au3_n = (struct name *)_name__ctor ( (struct name *)0 , latok -> _toknode_retval . __C10_s ) ;
_au3_n -> _name_lex_level = 0 ;
_au3_n = _name_tname ( _au3_n , latok -> _toknode_last -> _toknode_retval . __C10_t ) ;
modified_tn = modified_tn -> _name_list_l ;
}
else { 
#line 754 "../../src/lalex.c"
switch (_au3_n -> _expr__O2.__C2_tp -> _node_base ){ 
#line 755 "../../src/lalex.c"
case 119 : 
#line 756 "../../src/lalex.c"
case 121 : 
#line 757 "../../src/lalex.c"
break ;
default : 
#line 759 "../../src/lalex.c"
{ 
#line 790 "../../src/lalex.c"
struct ea _au0__V25 ;

#line 790 "../../src/lalex.c"
struct ea _au0__V26 ;

#line 759 "../../src/lalex.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"hidden%n:%t", (struct ea *)( ( ((& _au0__V25 )-> _ea__O1.__C1_p = ((char *)_au3_n )), (((&
#line 759 "../../src/lalex.c"
_au0__V25 )))) ) , (struct ea *)( ( ((& _au0__V26 )-> _ea__O1.__C1_p = ((char *)_au3_n -> _expr__O2.__C2_tp )), (((& _au0__V26 ))))
#line 759 "../../src/lalex.c"
) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
latok -> _toknode_tok = 123 ;
latok -> _toknode_retval . __C10_pn = _au3_n ;
break ;
}
case 123 : 
#line 767 "../../src/lalex.c"
break ;
}

#line 770 "../../src/lalex.c"
switch (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ), latok -> _toknode_tok )
#line 770 "../../src/lalex.c"
) ){ 
#line 771 "../../src/lalex.c"
default : 
#line 772 "../../src/lalex.c"
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct
#line 772 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;

#line 772 "../../src/lalex.c"
return ;
case 69 : 
#line 774 "../../src/lalex.c"
switch (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ),
#line 774 "../../src/lalex.c"
latok -> _toknode_tok ) ) ){ 
#line 775 "../../src/lalex.c"
case 80 : case 123 : case 73 : 
#line 776 "../../src/lalex.c"
break ;
default : 
#line 778 "../../src/lalex.c"
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct
#line 778 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;

#line 778 "../../src/lalex.c"
return ;
}
case 73 : { int _au3_level ;

#line 780 "../../src/lalex.c"
_au3_level = 1 ;
for(;;) switch (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ), latok ->
#line 781 "../../src/lalex.c"
_toknode_tok ) ) ){ 
#line 782 "../../src/lalex.c"
case 73 : _au3_level ++ ;

#line 782 "../../src/lalex.c"
break ;
case 74 : if ((-- _au3_level )== 0 )return ;
break ;
case 0 : 
#line 786 "../../src/lalex.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"unexpected eof", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 786 "../../src/lalex.c"
ea *)ea0 ) ;
}
}
}
}
;
extern char scan_e ()
#line 794 "../../src/lalex.c"
{ 
#line 795 "../../src/lalex.c"
long _au1_brcount ;
int _au1_localcast ;

#line 795 "../../src/lalex.c"
_au1_brcount = 1L ;
_au1_localcast = 0 ;
for(;;) 
#line 798 "../../src/lalex.c"
switch (( ((latok == rear )? tlex ( ) : 0 ), ( (latok = latok -> _toknode_next ), latok ->
#line 798 "../../src/lalex.c"
_toknode_tok ) ) ){ 
#line 799 "../../src/lalex.c"
case 43 : 
#line 800 "../../src/lalex.c"
if ((-- _au1_brcount )== 0L )return ;
continue ;
case 42 : 
#line 803 "../../src/lalex.c"
_au1_brcount ++ ;
continue ;
case 40 : 
#line 806 "../../src/lalex.c"
{ if (_au1_localcast )
#line 807 "../../src/lalex.c"
continue ;
{ struct toknode *_au3_mark ;

#line 808 "../../src/lalex.c"
_au3_mark = latok ;
if (scan_type ( ) )
#line 810 "../../src/lalex.c"
if (scan_mod ( ) )
#line 811 "../../src/lalex.c"
if (( ((latok == rear )? tlex ( ) : 0 ),
#line 811 "../../src/lalex.c"
( (latok = latok -> _toknode_next ), latok -> _toknode_tok ) ) == 41 )
#line 812 "../../src/lalex.c"
switch (( ((latok == rear )? tlex ( )
#line 812 "../../src/lalex.c"
: 0 ), ( (latok = latok -> _toknode_next ), latok -> _toknode_tok ) ) ){ 
#line 813 "../../src/lalex.c"
case 71 : 
#line 814 "../../src/lalex.c"
case 41 :
#line 814 "../../src/lalex.c"

#line 815 "../../src/lalex.c"
case 72 : 
#line 816 "../../src/lalex.c"
case 73 : 
#line 817 "../../src/lalex.c"
case 70 : 
#line 818 "../../src/lalex.c"
break ;
default : 
#line 820 "../../src/lalex.c"
( ((latok -> _toknode_last == 0 )? errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"token q backup", (struct ea *)ea0 , (struct
#line 820 "../../src/lalex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) : 0 ), (latok = latok -> _toknode_last )) ;
_au3_mark -> _toknode_tok = 113 ;
latok -> _toknode_tok = 122 ;
}
continue ;
}
}

#line 826 "../../src/lalex.c"
case 113 : 
#line 831 "../../src/lalex.c"
_au1_localcast ++ ;
continue ;
case 122 : 
#line 834 "../../src/lalex.c"
_au1_localcast -- ;
continue ;
default : 
#line 837 "../../src/lalex.c"
continue ;
}
}
;

/* the end */
