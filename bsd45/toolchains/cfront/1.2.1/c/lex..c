#line 1 "../../src/lex.c"

/* <<cfront 1.2.1 2/16/87>> */
/* < ../../src/lex.c */
char *_new(); char _delete(); char *_vec_new(); char _vec_delete();

#line 1 "../../src/lex.c"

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

#line 77 "../../src/lex.c"
static char inbuf [49152];
char *txtmax = (& (inbuf [49151]));
char *txtstart = 0 ;
char *txtfree = 0 ;

#line 85 "../../src/lex.c"
static char *file_name [508];

#line 88 "../../src/lex.c"
static short file_stack [127];
int curr_file = 0 ;

#line 92 "../../src/lex.c"
struct loc curloc ;
struct _iobuf *out_file = (& (_iob [1 ]));
struct _iobuf *in_file = (& (_iob [0 ]));
Ptable ktbl ;
int br_level = 0 ;
int bl_level = 0 ;

#line 111 "../../src/lex.c"
static short lxmask [129];

#line 113 "../../src/lex.c"
int saved = 0 ;
extern int lxtitle ();

#line 117 "../../src/lex.c"

#line 118 "../../src/lex.c"

#line 119 "../../src/lex.c"

#line 120 "../../src/lex.c"

#line 130 "../../src/lex.c"
extern char ktbl_init ()
#line 135 "../../src/lex.c"
{ 
#line 136 "../../src/lex.c"
ktbl = (struct table *)_table__ctor ( (struct table *)0 , (short )123 , (struct table *)0 , (struct name *)0 )
#line 136 "../../src/lex.c"
;

#line 138 "../../src/lex.c"
new_key ( "asm", (unsigned char )1 , (unsigned char )0 ) ;
new_key ( "auto", (unsigned char )2 , (unsigned char )97 ) ;
new_key ( "break", (unsigned char )143 , (unsigned char )3 ) ;
new_key ( "case", (unsigned char )143 , (unsigned char )4 ) ;
new_key ( "continue", (unsigned char )143 , (unsigned char )7 ) ;
new_key ( "char", (unsigned char )5 , (unsigned char )97 ) ;
new_key ( "do", (unsigned char )143 , (unsigned char )10 ) ;
new_key ( "double", (unsigned char )11 , (unsigned char )97 ) ;
new_key ( "default", (unsigned char )143 , (unsigned char )8 ) ;
new_key ( "enum", (unsigned char )13 , (unsigned char )0 ) ;
new_key ( "else", (unsigned char )143 , (unsigned char )12 ) ;
new_key ( "extern", (unsigned char )14 , (unsigned char )97 ) ;
new_key ( "float", (unsigned char )15 , (unsigned char )97 ) ;
new_key ( "for", (unsigned char )143 , (unsigned char )16 ) ;

#line 153 "../../src/lex.c"
new_key ( "goto", (unsigned char )143 , (unsigned char )19 ) ;
new_key ( "if", (unsigned char )143 , (unsigned char )20 ) ;
new_key ( "int", (unsigned char )21 , (unsigned char )97 ) ;
new_key ( "long", (unsigned char )22 , (unsigned char )97 ) ;
new_key ( "return", (unsigned char )143 , (unsigned char )28 ) ;
new_key ( "register", (unsigned char )27 , (unsigned char )97 ) ;
new_key ( "static", (unsigned char )31 , (unsigned char )97 ) ;
new_key ( "struct", (unsigned char )32 , (unsigned char )156 ) ;
new_key ( "sizeof", (unsigned char )30 , (unsigned char )0 ) ;
new_key ( "short", (unsigned char )29 , (unsigned char )97 ) ;
new_key ( "switch", (unsigned char )143 , (unsigned char )33 ) ;
new_key ( "typedef", (unsigned char )35 , (unsigned char )97 ) ;
new_key ( "unsigned", (unsigned char )37 , (unsigned char )97 ) ;
new_key ( "union", (unsigned char )36 , (unsigned char )156 ) ;
new_key ( "void", (unsigned char )38 , (unsigned char )97 ) ;
new_key ( "while", (unsigned char )143 , (unsigned char )39 ) ;

#line 170 "../../src/lex.c"
new_key ( "class", (unsigned char )6 , (unsigned char )156 ) ;
new_key ( "const", (unsigned char )26 , (unsigned char )97 ) ;
new_key ( "delete", (unsigned char )143 , (unsigned char )9 ) ;
new_key ( "friend", (unsigned char )18 , (unsigned char )97 ) ;
new_key ( "inline", (unsigned char )75 , (unsigned char )97 ) ;
new_key ( "new", (unsigned char )23 , (unsigned char )0 ) ;
new_key ( "operator", (unsigned char )24 , (unsigned char )0 ) ;
new_key ( "overload", (unsigned char )76 , (unsigned char )97 ) ;
new_key ( "private", (unsigned char )174 , (unsigned char )175 ) ;
new_key ( "protected", (unsigned char )79 , (unsigned char )175 ) ;
new_key ( "public", (unsigned char )25 , (unsigned char )175 ) ;
new_key ( "signed", (unsigned char )171 , (unsigned char )97 ) ;
new_key ( "this", (unsigned char )34 , (unsigned char )0 ) ;
new_key ( "virtual", (unsigned char )77 , (unsigned char )97 ) ;
new_key ( "volatile", (unsigned char )170 , (unsigned char )97 ) ;
}
;

#line 195 "../../src/lex.c"
extern char *src_file_name ;
extern char *line_format ;
struct loc last_line ;

#line 199 "../../src/lex.c"
char _loc_putline (_au0_this )
#line 75 "../../src/cfront.h"
struct loc *_au0_this ;

#line 200 "../../src/lex.c"
{ 
#line 201 "../../src/lex.c"
if ((_au0_this -> _loc_file == 0 )&& (_au0_this -> _loc_line == 0 ))return ;
if ((0 <= _au0_this -> _loc_file )&& (_au0_this -> _loc_file < 127 )){ 
#line 203 "../../src/lex.c"
char *_au2_f ;

#line 203 "../../src/lex.c"
_au2_f = (file_name [_au0_this -> _loc_file ]);
if (_au2_f == 0 )_au2_f = (src_file_name ? src_file_name : "");
fprintf ( out_file , (char *)line_format , _au0_this -> _loc_line , _au2_f ) ;
last_line = (*_au0_this );
}
}
;
char _loc_put (_au0_this , _au0_p )
#line 75 "../../src/cfront.h"
struct loc *_au0_this ;

#line 210 "../../src/lex.c"
struct _iobuf *_au0_p ;
{ 
#line 212 "../../src/lex.c"
if ((0 <= _au0_this -> _loc_file )&& (_au0_this -> _loc_file < 127 )){ 
#line 213 "../../src/lex.c"
char *_au2_f ;

#line 213 "../../src/lex.c"
_au2_f = (file_name [_au0_this -> _loc_file ]);
if (_au2_f == 0 )_au2_f = (src_file_name ? src_file_name : "");
fprintf ( _au0_p , (char *)"\"%s\", line %d: ", _au2_f , _au0_this -> _loc_line ) ;
}
}
;
char lxenter (_au0_s , _au0_m )register char *_au0_s ;

#line 219 "../../src/lex.c"
short _au0_m ;

#line 221 "../../src/lex.c"
{ 
#line 222 "../../src/lex.c"
register int _au1_c ;

#line 224 "../../src/lex.c"
while (_au1_c = (*(_au0_s ++ )))(lxmask [_au1_c + 1 ])|= _au0_m ;
}
;

#line 229 "../../src/lex.c"
char lxget (_au0_c , _au0_m )register int _au0_c ;

#line 229 "../../src/lex.c"
register int _au0_m ;

#line 235 "../../src/lex.c"
{ 
#line 236 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 ,
#line 236 "../../src/lex.c"
(struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= _au0_c )));
while (( (_au0_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )),
#line 237 "../../src/lex.c"
((lxmask [_au0_c + 1 ])& _au0_m )) )(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 ,
#line 237 "../../src/lex.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= _au0_c )));
ungetc ( _au0_c , in_file ) ;
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 239 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= '\0' )));
}
;
struct LXDOPE {	/* sizeof LXDOPE == 8 */

#line 243 "../../src/lex.c"
short _LXDOPE_lxch ;
short _LXDOPE_lxact ;
TOK _LXDOPE_lxtok ;
};
struct LXDOPE lxdope [34]= { '$' , 0 , 0 , '_' , 1 , 0 , '0' , 2 , 0 , ' ' , 10 ,
#line 246 "../../src/lex.c"
0 , '\n' , 11 , 0 , '"' , 4 , 0 , '\'' , 5 , 0 , '`' , 6 , 0 , '(' ,
#line 246 "../../src/lex.c"
14 , 40 , ')' , 15 , 41 , '{' , 12 , 73 , '}' , 13 , 74 , '[' , 3 , 42 ,
#line 246 "../../src/lex.c"
']' , 3 , 43 , '*' , 26 , 50 , '?' , 3 , 68 , ':' , 28 , 69 , '+' , 27 ,
#line 246 "../../src/lex.c"
54 , '-' , 25 , 55 , '/' , 7 , 51 , '%' , 23 , 53 , '&' , 22 , 52 , '|' ,
#line 246 "../../src/lex.c"
21 , 65 , '^' , 20 , 64 , '!' , 24 , 46 , '~' , 3 , 47 , ',' , 3 , 71 ,
#line 246 "../../src/lex.c"
';' , 3 , 72 , '.' , 8 , 45 , '<' , 18 , 58 , '>' , 19 , 60 , '=' , 17 ,
#line 246 "../../src/lex.c"
70 , '#' , 29 , 0 , - 1 , 16 , 0 } ;

#line 288 "../../src/lex.c"
static struct LXDOPE *lxcp [129];

#line 290 "../../src/lex.c"
extern char lex_init ();

#line 292 "../../src/lex.c"
extern char lex_init ()
#line 293 "../../src/lex.c"
{ 
#line 294 "../../src/lex.c"
register struct LXDOPE *_au1_p ;
register int _au1_i ;
register char *_au1_cp ;

#line 300 "../../src/lex.c"
for(_au1_i = 0 ;_au1_i <= 128 ;_au1_i ++ ) (lxmask [_au1_i ])= 0 ;

#line 305 "../../src/lex.c"
lxenter ( "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_", (short )01 ) ;

#line 307 "../../src/lex.c"
lxenter ( "0123456789", (short )02 ) ;
lxenter ( "0123456789abcdefABCDEF", (short )010 ) ;

#line 310 "../../src/lex.c"
lxenter ( " \t\r\b\f\013", (short )020 ) ;
(lxmask [47])|= 040 ;

#line 317 "../../src/lex.c"
for(_au1_i = 0 ;_au1_i <= 128 ;++ _au1_i ) (lxcp [_au1_i ])= lxdope ;

#line 321 "../../src/lex.c"
for(_au1_p = lxdope ;;++ _au1_p ) { 
#line 322 "../../src/lex.c"
(lxcp [_au1_p -> _LXDOPE_lxch + 1 ])= _au1_p ;
if (_au1_p -> _LXDOPE_lxch < 0 )break ;
}

#line 329 "../../src/lex.c"
_au1_cp = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
while (*_au1_cp )(lxcp [(*(_au1_cp ++ ))+ 1 ])= (& (lxdope [1 ]));
_au1_cp = "123456789";
while (*_au1_cp )(lxcp [(*(_au1_cp ++ ))+ 1 ])= (& (lxdope [2 ]));
_au1_cp = "\t\b\r\f\013";
while (*_au1_cp )(lxcp [(*(_au1_cp ++ ))+ 1 ])= (& (lxdope [3 ]));

#line 336 "../../src/lex.c"
(file_name [0 ])= src_file_name ;
curloc . _loc_file = 0 ;
curloc . _loc_line = 1 ;

#line 340 "../../src/lex.c"
ktbl_init ( ) ;

#line 342 "../../src/lex.c"
lex_clear ( ) ;

#line 344 "../../src/lex.c"
saved = lxtitle ( ) ;
}
;
extern char lex_clear ()
#line 348 "../../src/lex.c"
{ 
#line 349 "../../src/lex.c"
txtstart = (txtfree = inbuf );
}
;
int int_val (_au0_hex )char _au0_hex ;
{ 
#line 354 "../../src/lex.c"
switch (_au0_hex ){ 
#line 355 "../../src/lex.c"
case '0' : case '1' : case '2' : case '3' : case '4' : 
#line 356 "../../src/lex.c"
case
#line 356 "../../src/lex.c"
'5' : case '6' : case '7' : case '8' : case '9' : 
#line 357 "../../src/lex.c"
return (_au0_hex - '0' );
case 'a' : case 'b' : case 'c' : case 'd' : case 'e' : case 'f' : 
#line 359 "../../src/lex.c"
return ((_au0_hex -
#line 359 "../../src/lex.c"
'a' )+ 10 );
case 'A' : case 'B' : case 'C' : case 'D' : case 'E' : case 'F' : 
#line 361 "../../src/lex.c"
return ((_au0_hex -
#line 361 "../../src/lex.c"
'A' )+ 10 );
}
}
;
char hex_to_oct ()
#line 370 "../../src/lex.c"
{ 
#line 371 "../../src/lex.c"
int _au1_i ;
int _au1_c ;

#line 371 "../../src/lex.c"
_au1_i = 0 ;

#line 373 "../../src/lex.c"
_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) );
if ((lxmask [_au1_c + 1 ])& 010 ){ 
#line 375 "../../src/lex.c"
_au1_i = int_val ( (char )_au1_c ) ;
_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) );
if ((lxmask [_au1_c + 1 ])& 010 ){ 
#line 378 "../../src/lex.c"
_au1_i = ((_au1_i << 4 )+ int_val ( (char )_au1_c ) );
_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) );
if ((lxmask [_au1_c + 1 ])& 010 ){ 
#line 381 "../../src/lex.c"
_au1_i = ((_au1_i << 4 )+ int_val ( (char )_au1_c ) );
}
else 
#line 384 "../../src/lex.c"
ungetc ( _au1_c , in_file ) ;
}
else 
#line 387 "../../src/lex.c"
ungetc ( _au1_c , in_file ) ;
}
else { 
#line 390 "../../src/lex.c"
error ( (char *)"hexadecimal digitE after \\x", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 390 "../../src/lex.c"

#line 391 "../../src/lex.c"
ungetc ( _au1_c , in_file ) ;
}

#line 394 "../../src/lex.c"
if (0777 < _au1_i )errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"hexadecimal constant too large", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 394 "../../src/lex.c"
ea *)ea0 ) ;

#line 396 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 396 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= ('0' + (_au1_i >> 6 )))));
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 397 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= ('0' + ((_au1_i & 070 )>> 3 )))));
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 398 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= ('0' + (_au1_i & 7 )))));
}
;

#line 402 "../../src/lex.c"
char *chconst ()
#line 406 "../../src/lex.c"
{ 
#line 407 "../../src/lex.c"
register int _au1_c ;
int _au1_nch ;

#line 408 "../../src/lex.c"
_au1_nch = 0 ;

#line 410 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 410 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= '\'' )));

#line 412 "../../src/lex.c"
for(;;) { 
#line 413 "../../src/lex.c"
if (SZ_INT < (_au1_nch ++ )){ 
#line 414 "../../src/lex.c"
error ( (char *)"char constant too long", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 414 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) ;
goto ex ;
}

#line 418 "../../src/lex.c"
switch (_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){ 
#line 419 "../../src/lex.c"
case
#line 419 "../../src/lex.c"
'\'' : 
#line 420 "../../src/lex.c"
goto ex ;
case -1: 
#line 422 "../../src/lex.c"
error ( (char *)"eof in char constant", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 422 "../../src/lex.c"

#line 423 "../../src/lex.c"
goto ex ;
case '\n' : 
#line 425 "../../src/lex.c"
error ( (char *)"newline in char constant", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 425 "../../src/lex.c"

#line 426 "../../src/lex.c"
goto ex ;
case '\\' : 
#line 428 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct
#line 428 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= _au1_c )));
switch (_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){ 
#line 430 "../../src/lex.c"
case
#line 430 "../../src/lex.c"
'\n' : 
#line 431 "../../src/lex.c"
++ curloc . _loc_line ;
default : 
#line 433 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct
#line 433 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= _au1_c )));
break ;
case '0' : case '1' : case '2' : case '3' : case '4' : 
#line 436 "../../src/lex.c"
case '5' : case '6' :
#line 436 "../../src/lex.c"
case '7' : 
#line 437 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct
#line 437 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= _au1_c )));
_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) );
if (((lxmask [_au1_c + 1 ])& 02 )&& (_au1_c < '8' )){ 
#line 440 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char
#line 440 "../../src/lex.c"
*)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++
#line 440 "../../src/lex.c"
))= _au1_c )));
_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) );
if (((lxmask [_au1_c + 1 ])& 02 )&& (_au1_c < '8' ))
#line 443 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow",
#line 443 "../../src/lex.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))=
#line 443 "../../src/lex.c"
_au1_c )));
else 
#line 445 "../../src/lex.c"
ungetc ( _au1_c , in_file ) ;
}
else 
#line 448 "../../src/lex.c"
ungetc ( _au1_c , in_file ) ;
break ;
case 'x' : 
#line 451 "../../src/lex.c"
hex_to_oct ( ) ;
break ;
}

#line 453 "../../src/lex.c"
;
break ;
default : 
#line 456 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct
#line 456 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= _au1_c )));
}
}
ex :
#line 460 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 460 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= '\'' )));
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 461 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= '\0' )));
return txtstart ;
}
;
char lxcom ()
#line 467 "../../src/lex.c"
{ 
#line 468 "../../src/lex.c"
register int _au1_c ;

#line 470 "../../src/lex.c"
for(;;) 
#line 471 "../../src/lex.c"
switch (_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){
#line 471 "../../src/lex.c"

#line 472 "../../src/lex.c"
case -1: 
#line 473 "../../src/lex.c"
error ( (char *)"eof in comment", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 473 "../../src/lex.c"

#line 474 "../../src/lex.c"
return ;
case '\n' : 
#line 476 "../../src/lex.c"
curloc . _loc_line ++ ;
Nline ++ ;
break ;
case '*' : 
#line 480 "../../src/lex.c"
if ((_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
#line 480 "../../src/lex.c"
))== '/' )return ;
ungetc ( _au1_c , in_file ) ;
break ;
case '/' : 
#line 484 "../../src/lex.c"
if ((_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
#line 484 "../../src/lex.c"
))== '*' )errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"``/*'' in comment", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
#line 484 "../../src/lex.c"
;
ungetc ( _au1_c , in_file ) ;
break ;
}
}
;

#line 491 "../../src/lex.c"
char linecom ()
#line 493 "../../src/lex.c"
{ 
#line 494 "../../src/lex.c"
register int _au1_c ;

#line 496 "../../src/lex.c"
for(;;) 
#line 497 "../../src/lex.c"
switch (_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){
#line 497 "../../src/lex.c"

#line 498 "../../src/lex.c"
case -1: 
#line 499 "../../src/lex.c"
error ( (char *)"eof in comment", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 499 "../../src/lex.c"

#line 500 "../../src/lex.c"
return ;
case '\n' : 
#line 502 "../../src/lex.c"
curloc . _loc_line ++ ;
Nline ++ ;
saved = lxtitle ( ) ;
return ;
}
}
;

#line 510 "../../src/lex.c"
extern char tlex ()
#line 511 "../../src/lex.c"
{ 
#line 512 "../../src/lex.c"
TOK _au1_ret ;
Pname _au1_n ;

#line 515 "../../src/lex.c"
Ntoken ++ ;

#line 517 "../../src/lex.c"
for(;;) { 
#line 518 "../../src/lex.c"
register int _au2_lxchar ;
register struct LXDOPE *_au2_p ;

#line 520 "../../src/lex.c"
union _C10 _au1__Xy_rtFUI___global ;

#line 520 "../../src/lex.c"
union _C10 _au1__Xy_rt_global ;

#line 520 "../../src/lex.c"
char *_au0__Xx_rt_global ;

#line 520 "../../src/lex.c"
union _C10 _au1__Xy_rtFCloc____global ;

#line 521 "../../src/lex.c"
txtstart = txtfree ;

#line 523 "../../src/lex.c"
if (saved ){ 
#line 524 "../../src/lex.c"
_au2_lxchar = saved ;
saved = 0 ;
}
else 
#line 528 "../../src/lex.c"
_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) );

#line 530 "../../src/lex.c"
switch ((_au2_p = (lxcp [_au2_lxchar + 1 ]))-> _LXDOPE_lxact ){ 
#line 532 "../../src/lex.c"
case 3 : 
#line 533 "../../src/lex.c"
{ addtok ( _au2_p -> _LXDOPE_lxtok , ( (_au1__Xy_rtFUI___global . __C10_t =
#line 533 "../../src/lex.c"
_au2_p -> _LXDOPE_lxtok ), _au1__Xy_rtFUI___global ) ) ;

#line 533 "../../src/lex.c"
return ;
}

#line 533 "../../src/lex.c"
;

#line 535 "../../src/lex.c"
case 16 : 
#line 536 "../../src/lex.c"
if (br_level || bl_level )
#line 537 "../../src/lex.c"
{ 
#line 985 "../../src/lex.c"
struct ea _au0__V11 ;

#line 537 "../../src/lex.c"
error ( (char *)"'%s' missing at end of input", (struct ea *)( ( ((& _au0__V11 )-> _ea__O1.__C1_p = ((char *)(bl_level ? "}": ")"))), (((&
#line 537 "../../src/lex.c"
_au0__V11 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} { addtok ( (unsigned char )0 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )0 )), _au1__Xy_rtFUI___global ) )
#line 538 "../../src/lex.c"
;

#line 538 "../../src/lex.c"
return ;
}

#line 538 "../../src/lex.c"
;

#line 540 "../../src/lex.c"
case 29 : 
#line 546 "../../src/lex.c"
ungetc ( (int )'#' , in_file ) ;
saved = lxtitle ( ) ;
continue ;

#line 550 "../../src/lex.c"
case 0 : 
#line 551 "../../src/lex.c"
if ((' ' <= _au2_lxchar )&& (_au2_lxchar <= '~' ))
#line 552 "../../src/lex.c"
{ 
#line 985 "../../src/lex.c"
struct ea _au0__V12 ;

#line 552 "../../src/lex.c"
error ( (char *)"illegal character '%c' (ignored)", (struct ea *)( ( ((& _au0__V12 )-> _ea__O1.__C1_i = _au2_lxchar ), (((& _au0__V12 )))) ) ,
#line 552 "../../src/lex.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
#line 554 "../../src/lex.c"
{ 
#line 985 "../../src/lex.c"
struct ea _au0__V13 ;

#line 554 "../../src/lex.c"
error ( (char *)"illegal character '0%o' (ignored)", (struct ea *)( ( ((& _au0__V13 )-> _ea__O1.__C1_i = _au2_lxchar ), (((& _au0__V13 )))) ) ,
#line 554 "../../src/lex.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} continue ;

#line 557 "../../src/lex.c"
case 1 : 
#line 558 "../../src/lex.c"
lxget ( _au2_lxchar , 3) ;

#line 560 "../../src/lex.c"
if (_au1_n = _table_look ( ktbl , txtstart , (unsigned char )0 ) ){ 
#line 561 "../../src/lex.c"
TOK _au4_x ;

#line 562 "../../src/lex.c"
union _C10 _au1__Xy_rtFPV___global ;

#line 562 "../../src/lex.c"
union _C10 _au1__Xy_rtFCloc____global ;

#line 562 "../../src/lex.c"
union _C10 _au1__Xy_rtFUI___global ;
txtfree = txtstart ;

#line 563 "../../src/lex.c"
switch (_au4_x = _au1_n -> _node_base ){ 
#line 564 "../../src/lex.c"
case 123 : 
#line 565 "../../src/lex.c"
{ addtok ( (unsigned char )123 , ( (_au1__Xy_rtFPV___global . __C10_pn =
#line 565 "../../src/lex.c"
(((struct name *)((char *)(((struct node *)_au1_n )))))), _au1__Xy_rtFPV___global ) ) ;

#line 565 "../../src/lex.c"
return ;
}

#line 565 "../../src/lex.c"
;
break ;
case 143 : 
#line 568 "../../src/lex.c"
{ addtok ( (unsigned char )_au1_n -> _expr__O2.__C2_syn_class , ( (_au1__Xy_rtFCloc____global . __C10_l = curloc ), _au1__Xy_rtFCloc____global ) )
#line 568 "../../src/lex.c"
;

#line 568 "../../src/lex.c"
return ;
}

#line 568 "../../src/lex.c"
;
default : 
#line 580 "../../src/lex.c"
{ addtok ( (unsigned char )_au1_n -> _expr__O2.__C2_syn_class , ( (_au1__Xy_rtFUI___global . __C10_t = _au4_x ), _au1__Xy_rtFUI___global ) )
#line 580 "../../src/lex.c"
;

#line 580 "../../src/lex.c"
return ;
}

#line 580 "../../src/lex.c"
;
}
}
else 
#line 584 "../../src/lex.c"
{ addtok ( (unsigned char )80 , ( (_au1__Xy_rt_global . __C10_s = txtstart ), _au1__Xy_rt_global ) ) ;

#line 584 "../../src/lex.c"
return ;
}

#line 584 "../../src/lex.c"
;

#line 586 "../../src/lex.c"
case 2 : 
#line 588 "../../src/lex.c"
_au1_ret = 82 ;

#line 590 "../../src/lex.c"
if (_au2_lxchar == '0' ){ 
#line 591 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 ,
#line 591 "../../src/lex.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= '0' )));
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){ 
#line 593 "../../src/lex.c"
case
#line 593 "../../src/lex.c"
'l' : 
#line 594 "../../src/lex.c"
case 'L' : 
#line 595 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 ,
#line 595 "../../src/lex.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= 'L' )));
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 596 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= 0 )));
{ addtok ( (unsigned char )82 , ( (_au1__Xy_rt_global . __C10_s = txtstart ), _au1__Xy_rt_global ) ) ;

#line 597 "../../src/lex.c"
return ;
}

#line 597 "../../src/lex.c"
;
case 'e' : 
#line 599 "../../src/lex.c"
case 'E' : 
#line 602 "../../src/lex.c"
goto getfp2 ;
case 'x' : 
#line 604 "../../src/lex.c"
case 'X' : 
#line 605 "../../src/lex.c"
lxget ( (int )'X' , 010 ) ;
if ((txtfree - txtstart )< 4 )
#line 607 "../../src/lex.c"
error ( (char *)"hexadecimal digitX after \"0x\"", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
#line 607 "../../src/lex.c"
;
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){ 
#line 609 "../../src/lex.c"
case
#line 609 "../../src/lex.c"
'l' : 
#line 610 "../../src/lex.c"
case 'L' : 
#line 611 "../../src/lex.c"
txtfree -- ;
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 612 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= 'L' )));
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 613 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= 0 )));
break ;
default : 
#line 616 "../../src/lex.c"
saved = _au2_lxchar ;
}
{ addtok ( (unsigned char )82 , ( (_au1__Xy_rt_global . __C10_s = txtstart ), _au1__Xy_rt_global ) ) ;

#line 618 "../../src/lex.c"
return ;
}

#line 618 "../../src/lex.c"
;
case '8' : 
#line 620 "../../src/lex.c"
case '9' : 
#line 621 "../../src/lex.c"
{ 
#line 985 "../../src/lex.c"
struct ea _au0__V14 ;

#line 621 "../../src/lex.c"
error ( (char *)"%c used as octal digit", (struct ea *)( ( ((& _au0__V14 )-> _ea__O1.__C1_i = _au2_lxchar ), (((& _au0__V14 )))) ) ,
#line 621 "../../src/lex.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case '0' : 
#line 623 "../../src/lex.c"
case '1' : 
#line 624 "../../src/lex.c"
case '2' : 
#line 625 "../../src/lex.c"
case '3' : 
#line 626 "../../src/lex.c"
case '4' : 
#line 627 "../../src/lex.c"
case '5' : 
#line 628 "../../src/lex.c"
case '6' :
#line 628 "../../src/lex.c"

#line 629 "../../src/lex.c"
case '7' : 
#line 630 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct
#line 630 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= _au2_lxchar )));
ox :
#line 632 "../../src/lex.c"
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){ 
#line 633 "../../src/lex.c"
case
#line 633 "../../src/lex.c"
'8' : 
#line 634 "../../src/lex.c"
case '9' : 
#line 635 "../../src/lex.c"
{ 
#line 985 "../../src/lex.c"
struct ea _au0__V15 ;

#line 635 "../../src/lex.c"
error ( (char *)"%c used as octal digit", (struct ea *)( ( ((& _au0__V15 )-> _ea__O1.__C1_i = _au2_lxchar ), (((& _au0__V15 )))) ) ,
#line 635 "../../src/lex.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case '0' : 
#line 637 "../../src/lex.c"
case '1' : 
#line 638 "../../src/lex.c"
case '2' : 
#line 639 "../../src/lex.c"
case '3' : 
#line 640 "../../src/lex.c"
case '4' : 
#line 641 "../../src/lex.c"
case '5' : 
#line 642 "../../src/lex.c"
case '6' :
#line 642 "../../src/lex.c"

#line 643 "../../src/lex.c"
case '7' : 
#line 644 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct
#line 644 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= _au2_lxchar )));
goto ox ;
case 'l' : 
#line 647 "../../src/lex.c"
case 'L' : 
#line 648 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct
#line 648 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= 'L' )));
#line 648 "../../src/lex.c"

#line 649 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 649 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= 0 )));
break ;
default : 
#line 652 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct
#line 652 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= 0 )));
saved = _au2_lxchar ;
} }
{ addtok ( (unsigned char )82 , ( (_au1__Xy_rt_global . __C10_s = txtstart ), _au1__Xy_rt_global ) ) ;

#line 655 "../../src/lex.c"
return ;
}

#line 655 "../../src/lex.c"
;
case '.' : 
#line 657 "../../src/lex.c"
lxget ( (int )'.' , 02 ) ;
goto getfp ;
default : 
#line 660 "../../src/lex.c"
saved = _au2_lxchar ;
{ addtok ( (unsigned char )86 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )0 )), _au1__Xy_rtFUI___global ) ) ;
#line 661 "../../src/lex.c"
return ;
}

#line 661 "../../src/lex.c"
;
} }
}
else 
#line 665 "../../src/lex.c"
lxget ( _au2_lxchar , 02 ) ;

#line 667 "../../src/lex.c"
if ((_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) ))== '.' ){
#line 667 "../../src/lex.c"

#line 668 "../../src/lex.c"
txtfree -- ;
lxget ( (int )'.' , 02 ) ;
getfp :
#line 671 "../../src/lex.c"
_au1_ret = 83 ;
_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) );
}

#line 673 "../../src/lex.c"
;

#line 675 "../../src/lex.c"
switch (_au2_lxchar ){ 
#line 676 "../../src/lex.c"
case 'e' : 
#line 677 "../../src/lex.c"
case 'E' : 
#line 678 "../../src/lex.c"
txtfree -- ;
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){ 
#line 680 "../../src/lex.c"
case
#line 680 "../../src/lex.c"
'-' : 
#line 681 "../../src/lex.c"
case '+' : 
#line 682 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 ,
#line 682 "../../src/lex.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= 'e' )));
break ;
default : 
#line 685 "../../src/lex.c"
ungetc ( _au2_lxchar , in_file ) ;
_au2_lxchar = 'e' ;
}

#line 687 "../../src/lex.c"
;
getfp2 :
#line 689 "../../src/lex.c"
lxget ( _au2_lxchar , 02 ) ;
_au1_ret = 83 ;
break ;
case 'l' : 
#line 693 "../../src/lex.c"
case 'L' : 
#line 694 "../../src/lex.c"
case 'u' : 
#line 695 "../../src/lex.c"
case 'U' : 
#line 696 "../../src/lex.c"
if (_au1_ret == 83 )
#line 697 "../../src/lex.c"
{ 
#line 985 "../../src/lex.c"
struct ea _au0__V16 ;

#line 697 "../../src/lex.c"
error ( (char *)"illegal suffix after floating point constant: %c", (struct ea *)( ( ((& _au0__V16 )-> _ea__O1.__C1_i = _au2_lxchar ), (((& _au0__V16 )))) ) ,
#line 697 "../../src/lex.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
#line 699 "../../src/lex.c"
txtfree -- ;
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 700 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= _au2_lxchar )));
}
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){ 
#line 703 "../../src/lex.c"
case
#line 703 "../../src/lex.c"
'l' : 
#line 704 "../../src/lex.c"
case 'L' : 
#line 705 "../../src/lex.c"
case 'u' : 
#line 706 "../../src/lex.c"
case 'U' : 
#line 707 "../../src/lex.c"
if (_au1_ret == 83 )
#line 708 "../../src/lex.c"
{ 
#line 985 "../../src/lex.c"
struct ea _au0__V17 ;

#line 708 "../../src/lex.c"
error ( (char *)"illegal suffix after floating point constant: %c", (struct ea *)( ( ((& _au0__V17 )-> _ea__O1.__C1_i = _au2_lxchar ), (((& _au0__V17 )))) ) ,
#line 708 "../../src/lex.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else (txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct
#line 709 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= _au2_lxchar )));
break ;
default : 
#line 712 "../../src/lex.c"
saved = _au2_lxchar ;
}
break ;
default : 
#line 716 "../../src/lex.c"
saved = _au2_lxchar ;
}

#line 717 "../../src/lex.c"
;

#line 719 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 719 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= 0 )));
{ addtok ( _au1_ret , ( (_au1__Xy_rt_global . __C10_s = txtstart ), _au1__Xy_rt_global ) ) ;

#line 720 "../../src/lex.c"
return ;
}

#line 720 "../../src/lex.c"
;

#line 722 "../../src/lex.c"
case 8 : 
#line 723 "../../src/lex.c"
if ((_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
#line 723 "../../src/lex.c"
))== '.' ){ 
#line 724 "../../src/lex.c"
if ((_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
#line 724 "../../src/lex.c"
))!= '.' ){ 
#line 725 "../../src/lex.c"
error ( (char *)"token .. ?", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 725 "../../src/lex.c"

#line 726 "../../src/lex.c"
saved = _au2_lxchar ;
}
{ addtok ( (unsigned char )155 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )0 )), _au1__Xy_rtFUI___global ) ) ;
#line 728 "../../src/lex.c"
return ;
}

#line 728 "../../src/lex.c"
;
}
if ((lxmask [_au2_lxchar + 1 ])& 02 ){ 
#line 731 "../../src/lex.c"
ungetc ( _au2_lxchar , in_file ) ;
lxget ( (int )'.' , 02 ) ;
goto getfp ;
}
saved = _au2_lxchar ;
{ addtok ( (unsigned char )45 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )0 )), _au1__Xy_rtFUI___global ) ) ;
#line 736 "../../src/lex.c"
return ;
}

#line 736 "../../src/lex.c"
;

#line 738 "../../src/lex.c"
case 4 : 
#line 740 "../../src/lex.c"
for(;;) 
#line 741 "../../src/lex.c"
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf (
#line 741 "../../src/lex.c"
in_file ) )){ 
#line 742 "../../src/lex.c"
case '\\' : 
#line 743 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct
#line 743 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= '\\' )));
#line 743 "../../src/lex.c"

#line 744 "../../src/lex.c"
_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) );
if (_au2_lxchar == 'x' )
#line 746 "../../src/lex.c"
hex_to_oct ( ) ;
else 
#line 748 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 ,
#line 748 "../../src/lex.c"
(struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= _au2_lxchar )));
break ;
case '"' : 
#line 751 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct
#line 751 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= 0 )));
{ addtok ( (unsigned char )81 , ( (_au1__Xy_rt_global . __C10_s = txtstart ), _au1__Xy_rt_global ) ) ;

#line 752 "../../src/lex.c"
return ;
}

#line 752 "../../src/lex.c"
;
case '\n' : 
#line 754 "../../src/lex.c"
error ( (char *)"newline in string", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 754 "../../src/lex.c"

#line 755 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 755 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= 0 )));
{ addtok ( (unsigned char )81 , ( (_au1__Xy_rt_global . __C10_s = txtstart ), _au1__Xy_rt_global ) ) ;

#line 756 "../../src/lex.c"
return ;
}

#line 756 "../../src/lex.c"
;
case -1: 
#line 758 "../../src/lex.c"
error ( (char *)"eof in string", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 758 "../../src/lex.c"

#line 759 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 759 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= 0 )));
{ addtok ( (unsigned char )81 , ( (_au1__Xy_rt_global . __C10_s = txtstart ), _au1__Xy_rt_global ) ) ;

#line 760 "../../src/lex.c"
return ;
}

#line 760 "../../src/lex.c"
;
default : 
#line 762 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct
#line 762 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= _au2_lxchar )));
}

#line 765 "../../src/lex.c"
case 5 : 
#line 767 "../../src/lex.c"
{ addtok ( (unsigned char )84 , ( (_au0__Xx_rt_global = chconst ( ) ), ( (_au1__Xy_rt_global .
#line 767 "../../src/lex.c"
__C10_s = _au0__Xx_rt_global ), _au1__Xy_rt_global ) ) ) ;

#line 767 "../../src/lex.c"
return ;
}

#line 767 "../../src/lex.c"
;

#line 769 "../../src/lex.c"
case 6 : 
#line 770 "../../src/lex.c"
{ 
#line 771 "../../src/lex.c"
register int _au4_i ;
int _au4_j ;

#line 773 "../../src/lex.c"
union _C10 _au1__Xy_rt_global ;

#line 774 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 774 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= '`' )));

#line 776 "../../src/lex.c"
for(_au4_i = 0 ;_au4_i < 7 ;++ _au4_i ) { 
#line 777 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow",
#line 777 "../../src/lex.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))=
#line 777 "../../src/lex.c"
(_au4_j = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )))));
if (_au4_j == '`' )break ;
}
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 780 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= 0 )));
if (6 < _au4_i )
#line 782 "../../src/lex.c"
error ( (char *)"bcd constant exceeds 6 characters", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 782 "../../src/lex.c"

#line 783 "../../src/lex.c"
{ addtok ( (unsigned char )84 , ( (_au1__Xy_rt_global . __C10_s = txtstart ), _au1__Xy_rt_global ) ) ;

#line 783 "../../src/lex.c"
return ;
}

#line 783 "../../src/lex.c"
;
}

#line 786 "../../src/lex.c"
case 7 : 
#line 787 "../../src/lex.c"
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
#line 787 "../../src/lex.c"
)){ 
#line 788 "../../src/lex.c"
case '*' : 
#line 789 "../../src/lex.c"
lxcom ( ) ;
break ;
case '/' : 
#line 792 "../../src/lex.c"
linecom ( ) ;
break ;
case '=' : 
#line 795 "../../src/lex.c"
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )129 )), _au1__Xy_rtFUI___global )
#line 795 "../../src/lex.c"
) ;

#line 795 "../../src/lex.c"
return ;
}

#line 795 "../../src/lex.c"
;
default : 
#line 797 "../../src/lex.c"
saved = _au2_lxchar ;
{ addtok ( (unsigned char )93 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )51 )), _au1__Xy_rtFUI___global ) ) ;
#line 798 "../../src/lex.c"
return ;
}

#line 798 "../../src/lex.c"
;
}

#line 801 "../../src/lex.c"
case 10 : 
#line 802 "../../src/lex.c"
continue ;

#line 804 "../../src/lex.c"
case 11 : 
#line 805 "../../src/lex.c"
++ curloc . _loc_line ;
Nline ++ ;
saved = lxtitle ( ) ;
continue ;

#line 810 "../../src/lex.c"
case 12 : 
#line 814 "../../src/lex.c"
if (50 <= (bl_level ++ )){ 
#line 815 "../../src/lex.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"blocks too deeply nested", (struct ea *)ea0 , (struct
#line 815 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
ext ( 3 ) ;
}
{ addtok ( (unsigned char )73 , ( (_au1__Xy_rtFCloc____global . __C10_l = curloc ), _au1__Xy_rtFCloc____global ) ) ;

#line 818 "../../src/lex.c"
return ;
}

#line 818 "../../src/lex.c"
;

#line 820 "../../src/lex.c"
case 13 : 
#line 824 "../../src/lex.c"
if ((bl_level -- )<= 0 ){ 
#line 825 "../../src/lex.c"
error ( (char *)"unexpected '}'", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 825 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) ;
bl_level = 0 ;
}
{ addtok ( (unsigned char )74 , ( (_au1__Xy_rtFCloc____global . __C10_l = curloc ), _au1__Xy_rtFCloc____global ) ) ;

#line 828 "../../src/lex.c"
return ;
}

#line 828 "../../src/lex.c"
;

#line 830 "../../src/lex.c"
case 14 : 
#line 837 "../../src/lex.c"
br_level ++ ;
{ addtok ( (unsigned char )40 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )0 )), _au1__Xy_rtFUI___global ) ) ;
#line 838 "../../src/lex.c"
return ;
}

#line 838 "../../src/lex.c"
;

#line 840 "../../src/lex.c"
case 15 : 
#line 841 "../../src/lex.c"
if ((br_level -- )<= 0 ){ 
#line 842 "../../src/lex.c"
error ( (char *)"unexpected ')'", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 842 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) ;
br_level = 0 ;
}
{ addtok ( (unsigned char )41 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )0 )), _au1__Xy_rtFUI___global ) ) ;
#line 845 "../../src/lex.c"
return ;
}

#line 845 "../../src/lex.c"
;

#line 847 "../../src/lex.c"
case 17 : 
#line 848 "../../src/lex.c"
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
#line 848 "../../src/lex.c"
)){ 
#line 849 "../../src/lex.c"
case '=' : 
#line 850 "../../src/lex.c"
{ addtok ( (unsigned char )92 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )62 )),
#line 850 "../../src/lex.c"
_au1__Xy_rtFUI___global ) ) ;

#line 850 "../../src/lex.c"
return ;
}

#line 850 "../../src/lex.c"
;
default : 
#line 852 "../../src/lex.c"
saved = _au2_lxchar ;
{ addtok ( (unsigned char )70 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )70 )), _au1__Xy_rtFUI___global ) ) ;
#line 853 "../../src/lex.c"
return ;
}

#line 853 "../../src/lex.c"
;
}

#line 856 "../../src/lex.c"
case 28 : 
#line 857 "../../src/lex.c"
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
#line 857 "../../src/lex.c"
)){ 
#line 858 "../../src/lex.c"
case ':' : 
#line 859 "../../src/lex.c"
{ addtok ( (unsigned char )160 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )0 )),
#line 859 "../../src/lex.c"
_au1__Xy_rtFUI___global ) ) ;

#line 859 "../../src/lex.c"
return ;
}

#line 859 "../../src/lex.c"
;
case '=' : 
#line 861 "../../src/lex.c"
error ( (char *)"':=' is not a c++ operator", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 861 "../../src/lex.c"

#line 862 "../../src/lex.c"
{ addtok ( (unsigned char )70 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )70 )), _au1__Xy_rtFUI___global ) ) ;
#line 862 "../../src/lex.c"
return ;
}

#line 862 "../../src/lex.c"
;
default : 
#line 864 "../../src/lex.c"
saved = _au2_lxchar ;
{ addtok ( (unsigned char )69 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )69 )), _au1__Xy_rtFUI___global ) ) ;
#line 865 "../../src/lex.c"
return ;
}

#line 865 "../../src/lex.c"
;
}
case 24 : 
#line 868 "../../src/lex.c"
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
#line 868 "../../src/lex.c"
)){ 
#line 869 "../../src/lex.c"
case '=' : 
#line 870 "../../src/lex.c"
{ addtok ( (unsigned char )92 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )63 )),
#line 870 "../../src/lex.c"
_au1__Xy_rtFUI___global ) ) ;

#line 870 "../../src/lex.c"
return ;
}

#line 870 "../../src/lex.c"
;
default : 
#line 872 "../../src/lex.c"
saved = _au2_lxchar ;
{ addtok ( (unsigned char )46 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )46 )), _au1__Xy_rtFUI___global ) ) ;
#line 873 "../../src/lex.c"
return ;
}

#line 873 "../../src/lex.c"
;
}
case 19 : 
#line 876 "../../src/lex.c"
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
#line 876 "../../src/lex.c"
)){ 
#line 877 "../../src/lex.c"
case '>' : 
#line 878 "../../src/lex.c"
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf (
#line 878 "../../src/lex.c"
in_file ) )){ 
#line 879 "../../src/lex.c"
case '=' : 
#line 880 "../../src/lex.c"
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char
#line 880 "../../src/lex.c"
)135 )), _au1__Xy_rtFUI___global ) ) ;

#line 880 "../../src/lex.c"
return ;
}

#line 880 "../../src/lex.c"
;
break ;
default : 
#line 883 "../../src/lex.c"
saved = _au2_lxchar ;
{ addtok ( (unsigned char )94 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )57 )), _au1__Xy_rtFUI___global ) ) ;
#line 884 "../../src/lex.c"
return ;
}

#line 884 "../../src/lex.c"
;
}
case '=' : 
#line 887 "../../src/lex.c"
{ addtok ( (unsigned char )91 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )61 )), _au1__Xy_rtFUI___global )
#line 887 "../../src/lex.c"
) ;

#line 887 "../../src/lex.c"
return ;
}

#line 887 "../../src/lex.c"
;
default : 
#line 889 "../../src/lex.c"
saved = _au2_lxchar ;
{ addtok ( (unsigned char )91 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )60 )), _au1__Xy_rtFUI___global ) ) ;
#line 890 "../../src/lex.c"
return ;
}

#line 890 "../../src/lex.c"
;
}
case 18 : 
#line 893 "../../src/lex.c"
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
#line 893 "../../src/lex.c"
)){ 
#line 894 "../../src/lex.c"
case '<' : 
#line 895 "../../src/lex.c"
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf (
#line 895 "../../src/lex.c"
in_file ) )){ 
#line 896 "../../src/lex.c"
case '=' : 
#line 897 "../../src/lex.c"
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char
#line 897 "../../src/lex.c"
)134 )), _au1__Xy_rtFUI___global ) ) ;

#line 897 "../../src/lex.c"
return ;
}

#line 897 "../../src/lex.c"
;
default : 
#line 899 "../../src/lex.c"
saved = _au2_lxchar ;
{ addtok ( (unsigned char )94 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )56 )), _au1__Xy_rtFUI___global ) ) ;
#line 900 "../../src/lex.c"
return ;
}

#line 900 "../../src/lex.c"
;
}
case '=' : 
#line 903 "../../src/lex.c"
{ addtok ( (unsigned char )91 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )59 )), _au1__Xy_rtFUI___global )
#line 903 "../../src/lex.c"
) ;

#line 903 "../../src/lex.c"
return ;
}

#line 903 "../../src/lex.c"
;
default : 
#line 905 "../../src/lex.c"
saved = _au2_lxchar ;
{ addtok ( (unsigned char )91 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )58 )), _au1__Xy_rtFUI___global ) ) ;
#line 906 "../../src/lex.c"
return ;
}

#line 906 "../../src/lex.c"
;
}
case 22 : 
#line 909 "../../src/lex.c"
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
#line 909 "../../src/lex.c"
)){ 
#line 910 "../../src/lex.c"
case '&' : 
#line 911 "../../src/lex.c"
{ addtok ( (unsigned char )66 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )66 )),
#line 911 "../../src/lex.c"
_au1__Xy_rtFUI___global ) ) ;

#line 911 "../../src/lex.c"
return ;
}

#line 911 "../../src/lex.c"
;
case '=' : 
#line 913 "../../src/lex.c"
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )131 )), _au1__Xy_rtFUI___global )
#line 913 "../../src/lex.c"
) ;

#line 913 "../../src/lex.c"
return ;
}

#line 913 "../../src/lex.c"
;
default : 
#line 915 "../../src/lex.c"
saved = _au2_lxchar ;
{ addtok ( (unsigned char )52 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )52 )), _au1__Xy_rtFUI___global ) ) ;
#line 916 "../../src/lex.c"
return ;
}

#line 916 "../../src/lex.c"
;
}
case 21 : 
#line 919 "../../src/lex.c"
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
#line 919 "../../src/lex.c"
)){ 
#line 920 "../../src/lex.c"
case '|' : 
#line 921 "../../src/lex.c"
{ addtok ( (unsigned char )67 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )67 )),
#line 921 "../../src/lex.c"
_au1__Xy_rtFUI___global ) ) ;

#line 921 "../../src/lex.c"
return ;
}

#line 921 "../../src/lex.c"
;
case '=' : 
#line 923 "../../src/lex.c"
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )132 )), _au1__Xy_rtFUI___global )
#line 923 "../../src/lex.c"
) ;

#line 923 "../../src/lex.c"
return ;
}

#line 923 "../../src/lex.c"
;
default : 
#line 925 "../../src/lex.c"
saved = _au2_lxchar ;
{ addtok ( (unsigned char )65 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )65 )), _au1__Xy_rtFUI___global ) ) ;
#line 926 "../../src/lex.c"
return ;
}

#line 926 "../../src/lex.c"
;
}
case 20 : 
#line 929 "../../src/lex.c"
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
#line 929 "../../src/lex.c"
)){ 
#line 930 "../../src/lex.c"
case '=' : 
#line 931 "../../src/lex.c"
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )133 )),
#line 931 "../../src/lex.c"
_au1__Xy_rtFUI___global ) ) ;

#line 931 "../../src/lex.c"
return ;
}

#line 931 "../../src/lex.c"
;
default : 
#line 933 "../../src/lex.c"
saved = _au2_lxchar ;
{ addtok ( (unsigned char )64 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )64 )), _au1__Xy_rtFUI___global ) ) ;
#line 934 "../../src/lex.c"
return ;
}

#line 934 "../../src/lex.c"
;
}
case 27 : 
#line 937 "../../src/lex.c"
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
#line 937 "../../src/lex.c"
)){ 
#line 938 "../../src/lex.c"
case '=' : 
#line 939 "../../src/lex.c"
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )126 )),
#line 939 "../../src/lex.c"
_au1__Xy_rtFUI___global ) ) ;

#line 939 "../../src/lex.c"
return ;
}

#line 939 "../../src/lex.c"
;
case '+' : 
#line 941 "../../src/lex.c"
{ addtok ( (unsigned char )95 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )48 )), _au1__Xy_rtFUI___global )
#line 941 "../../src/lex.c"
) ;

#line 941 "../../src/lex.c"
return ;
}

#line 941 "../../src/lex.c"
;
default : 
#line 943 "../../src/lex.c"
saved = _au2_lxchar ;
{ addtok ( (unsigned char )54 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )54 )), _au1__Xy_rtFUI___global ) ) ;
#line 944 "../../src/lex.c"
return ;
}

#line 944 "../../src/lex.c"
;
}
case 25 : 
#line 947 "../../src/lex.c"
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
#line 947 "../../src/lex.c"
)){ 
#line 948 "../../src/lex.c"
case '=' : 
#line 949 "../../src/lex.c"
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )127 )),
#line 949 "../../src/lex.c"
_au1__Xy_rtFUI___global ) ) ;

#line 949 "../../src/lex.c"
return ;
}

#line 949 "../../src/lex.c"
;
case '-' : 
#line 951 "../../src/lex.c"
{ addtok ( (unsigned char )95 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )49 )), _au1__Xy_rtFUI___global )
#line 951 "../../src/lex.c"
) ;

#line 951 "../../src/lex.c"
return ;
}

#line 951 "../../src/lex.c"
;
case '>' : 
#line 953 "../../src/lex.c"
{ addtok ( (unsigned char )44 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )44 )), _au1__Xy_rtFUI___global )
#line 953 "../../src/lex.c"
) ;

#line 953 "../../src/lex.c"
return ;
}

#line 953 "../../src/lex.c"
;
default : 
#line 955 "../../src/lex.c"
saved = _au2_lxchar ;
{ addtok ( (unsigned char )55 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )55 )), _au1__Xy_rtFUI___global ) ) ;
#line 956 "../../src/lex.c"
return ;
}

#line 956 "../../src/lex.c"
;
}
case 26 : 
#line 959 "../../src/lex.c"
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
#line 959 "../../src/lex.c"
)){ 
#line 960 "../../src/lex.c"
case '=' : 
#line 961 "../../src/lex.c"
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )128 )),
#line 961 "../../src/lex.c"
_au1__Xy_rtFUI___global ) ) ;

#line 961 "../../src/lex.c"
return ;
}

#line 961 "../../src/lex.c"
;
case '/' : 
#line 963 "../../src/lex.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"*/ not as end of comment", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 963 "../../src/lex.c"
ea *)ea0 ) ;
default : 
#line 965 "../../src/lex.c"
saved = _au2_lxchar ;
{ addtok ( (unsigned char )50 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )50 )), _au1__Xy_rtFUI___global ) ) ;
#line 966 "../../src/lex.c"
return ;
}

#line 966 "../../src/lex.c"
;
}
case 23 : 
#line 969 "../../src/lex.c"
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
#line 969 "../../src/lex.c"
)){ 
#line 970 "../../src/lex.c"
case '=' : 
#line 971 "../../src/lex.c"
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )130 )),
#line 971 "../../src/lex.c"
_au1__Xy_rtFUI___global ) ) ;

#line 971 "../../src/lex.c"
return ;
}

#line 971 "../../src/lex.c"
;
default : 
#line 973 "../../src/lex.c"
saved = _au2_lxchar ;
{ addtok ( (unsigned char )93 , ( (_au1__Xy_rtFUI___global . __C10_t = ((unsigned char )53 )), _au1__Xy_rtFUI___global ) ) ;
#line 974 "../../src/lex.c"
return ;
}

#line 974 "../../src/lex.c"
;
}
default : 
#line 977 "../../src/lex.c"
{ 
#line 985 "../../src/lex.c"
struct ea _au0__V18 ;

#line 985 "../../src/lex.c"
struct ea _au0__V19 ;

#line 977 "../../src/lex.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"lex act==%d getc()->%d", (struct ea *)( ( ((& _au0__V18 )-> _ea__O1.__C1_p = ((char *)_au2_p )), (((&
#line 977 "../../src/lex.c"
_au0__V18 )))) ) , (struct ea *)( ( ((& _au0__V19 )-> _ea__O1.__C1_i = _au2_lxchar ), (((& _au0__V19 )))) ) ,
#line 977 "../../src/lex.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
} }

#line 981 "../../src/lex.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"lex, main switch", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
#line 981 "../../src/lex.c"
;
}
}
;

#line 987 "../../src/lex.c"
extern int lxtitle ()
#line 991 "../../src/lex.c"
{ 
#line 992 "../../src/lex.c"
register int _au1_c ;

#line 1020 "../../src/lex.c"
char *_au5_fn ;

#line 994 "../../src/lex.c"
for(;;) 
#line 995 "../../src/lex.c"
switch (_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){
#line 995 "../../src/lex.c"

#line 996 "../../src/lex.c"
default : 
#line 997 "../../src/lex.c"
return _au1_c ;

#line 1000 "../../src/lex.c"
case '\n' : 
#line 1001 "../../src/lex.c"
curloc . _loc_line ++ ;
Nline ++ ;
break ;
ll :
#line 1005 "../../src/lex.c"
break ;
case '#' : 
#line 1007 "../../src/lex.c"
curloc . _loc_line = 0 ;
for(;;) 
#line 1009 "../../src/lex.c"
switch (_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){
#line 1009 "../../src/lex.c"

#line 1010 "../../src/lex.c"
case '"' : 
#line 1011 "../../src/lex.c"
txtstart = txtfree ;
for(;;) 
#line 1013 "../../src/lex.c"
switch (_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){
#line 1013 "../../src/lex.c"

#line 1014 "../../src/lex.c"
case '"' : 
#line 1015 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct
#line 1015 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= '\0' )));
while ((_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) ))!= '\n' );
#line 1016 "../../src/lex.c"

#line 1017 "../../src/lex.c"
if (*txtstart ){ 
#line 1018 "../../src/lex.c"
if (curr_file == 0 )goto push ;

#line 1020 "../../src/lex.c"
;

#line 1022 "../../src/lex.c"
if ((_au5_fn = (file_name [file_stack [curr_file ]]))&& (strcmp ( (char *)txtstart , (char *)_au5_fn ) == 0 ))
#line 1023 "../../src/lex.c"
{ }
else 
#line 1026 "../../src/lex.c"
if ((_au5_fn = (file_name [file_stack [curr_file -
#line 1026 "../../src/lex.c"
1 ]]))&& (strcmp ( (char *)txtstart , (char *)_au5_fn ) == 0 ))
#line 1027 "../../src/lex.c"
{ 
#line 1029 "../../src/lex.c"
curr_file -- ;
}
else { 
#line 1032 "../../src/lex.c"
push :
#line 1033 "../../src/lex.c"
if (508< (Nfile ++ ))errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"fileN buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 ,
#line 1033 "../../src/lex.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
if (127 < (curr_file ++ ))errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"fileN stack overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ,
#line 1034 "../../src/lex.c"
(struct ea *)ea0 ) ;
(file_stack [curr_file ])= Nfile ;

#line 1037 "../../src/lex.c"
{ char *_au6_p ;

#line 1037 "../../src/lex.c"
_au6_p = (((char *)_new ( (long )((sizeof (char ))* (txtfree - txtstart ))) ));
(strcpy ( _au6_p , (char *)txtstart ) );
(file_name [Nfile ])= _au6_p ;
Nstr ++ ;
}
}
}
else 
#line 1043 "../../src/lex.c"
{ 
#line 1044 "../../src/lex.c"
curr_file = 0 ;
}
txtfree = txtstart ;
curloc . _loc_file = (file_stack [curr_file ]);
goto ll ;
case '\n' : 
#line 1050 "../../src/lex.c"
error ( (char *)"unexpected end of line on '# line'", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 1050 "../../src/lex.c"

#line 1051 "../../src/lex.c"
default : 
#line 1052 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct
#line 1052 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= _au1_c )));
}
case ' ' : 
#line 1055 "../../src/lex.c"
break ;
case '0' : 
#line 1057 "../../src/lex.c"
case '1' : 
#line 1058 "../../src/lex.c"
case '2' : 
#line 1059 "../../src/lex.c"
case '3' : 
#line 1060 "../../src/lex.c"
case '4' : 
#line 1061 "../../src/lex.c"
case '5' : 
#line 1062 "../../src/lex.c"
case '6' :
#line 1062 "../../src/lex.c"

#line 1063 "../../src/lex.c"
case '7' : 
#line 1064 "../../src/lex.c"
case '8' : 
#line 1065 "../../src/lex.c"
case '9' : 
#line 1066 "../../src/lex.c"
curloc . _loc_line = (((curloc . _loc_line * 10 )+ _au1_c )- '0' );
break ;
default : 
#line 1069 "../../src/lex.c"
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct
#line 1069 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= '#' )));
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 1070 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= _au1_c )));
while ((_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) ))!= '\n' )(txtmax <=
#line 1071 "../../src/lex.c"
txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ,
#line 1071 "../../src/lex.c"
(struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= _au1_c )));
(txtmax <= txtfree )? (((int )( errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"input buffer overflow", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 1072 "../../src/lex.c"
ea *)ea0 , (struct ea *)ea0 ) , 0 ) )): (((int )((*(txtfree ++ ))= '\0' )));
fprintf ( out_file , (char *)"\n%s\n", txtstart ) ;
txtstart = txtfree ;
curloc . _loc_line ++ ;
Nline ++ ;
goto ll ;
case '\n' : 
#line 1079 "../../src/lex.c"
_loc_putline ( & curloc ) ;
goto ll ;
}
}
}
;

/* the end */
