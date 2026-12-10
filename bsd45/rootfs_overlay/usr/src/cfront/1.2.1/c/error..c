#line 1 "../../src/error.c"

/* <<cfront 1.2.1 2/16/87>> */
/* < ../../src/error.c */
char *_new(); char _delete(); char *_vec_new(); char _vec_delete();

#line 1 "../../src/error.c"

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

#line 22 "../../src/error.c"
int error_count = 0 ;
static int no_of_warnings ;
char scan_started = 0 ;

#line 28 "../../src/error.c"
static char *abbrev_tbl [26]= { " argument", " base", " class", " declaration", " expression", " function", "G", "H", " initialize", "J",
#line 28 "../../src/error.c"
" constructor", " list", " member", " name", " object", " pointer", " qualifie", " reference", " statement", " type", " undefined", " variable", " with", " expected",
#line 28 "../../src/error.c"
"Y", "Z"} ;

#line 57 "../../src/error.c"
struct ea *ea0 = 0 ;

#line 59 "../../src/error.c"
char error_init ()
#line 60 "../../src/error.c"
{ 
#line 61 "../../src/error.c"
static char _static_errbuf [1024];

#line 62 "../../src/error.c"
struct ea *_au0__Xthis__ctorF__ea ;
setbuf ( & (_iob [2 ]), _static_errbuf ) ;

#line 63 "../../src/error.c"
ea0 = (struct ea *)( (_au0__Xthis__ctorF__ea = 0 ), ( (_au0__Xthis__ctorF__ea = (struct ea *)_new ( (long )(sizeof (struct ea))) ), ((_au0__Xthis__ctorF__ea )))
#line 63 "../../src/error.c"
) ;
}
;

#line 68 "../../src/error.c"
extern char ext (_au0__A10 )int _au0__A10 ;
{ 
#line 71 "../../src/error.c"
if (error_count == 0 )error_count = 1 ;
exit ( error_count ) ;
}
;
static char print_loc ()
#line 76 "../../src/error.c"
{ 
#line 77 "../../src/error.c"
struct loc *_au1_sl ;
struct loc *_au1_dl ;

#line 77 "../../src/error.c"
_au1_sl = (Cstmt ? (& Cstmt -> _stmt_where ): (((struct loc *)0 )));
_au1_dl = (Cdcl ? (& Cdcl -> _name_where ): (((struct loc *)0 )));

#line 80 "../../src/error.c"
if ((_au1_sl && _au1_dl )&& (_au1_sl -> _loc_file == _au1_dl -> _loc_file ))
#line 81 "../../src/error.c"
if (_au1_sl -> _loc_line <= _au1_dl -> _loc_line )
#line 82 "../../src/error.c"
_loc_put ( _au1_dl , out_file ) ;
#line 82 "../../src/error.c"
else 
#line 84 "../../src/error.c"
_loc_put ( _au1_sl , out_file ) ;
else if (_au1_sl && (_au1_sl -> _loc_file == curr_file ))
#line 86 "../../src/error.c"
_loc_put ( _au1_sl , out_file ) ;
else if (_au1_dl && (_au1_dl -> _loc_file == curr_file ))
#line 88 "../../src/error.c"
_loc_put ( _au1_dl , out_file ) ;
else 
#line 90 "../../src/error.c"
_loc_put ( & curloc , out_file ) ;
}
;
static char print_context ()
#line 94 "../../src/error.c"
{ 
#line 95 "../../src/error.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'\n' ))))):
#line 95 "../../src/error.c"
_flsbuf ( ((unsigned int )'\n' ), out_file ) ;
}
;
static char in_error = 0 ;
struct loc dummy_loc ;

#line 101 "../../src/error.c"
extern char yyerror (_au0_s )char *_au0_s ;
{ 
#line 103 "../../src/error.c"
errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )0 , & dummy_loc , (char *)_au0_s , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ,
#line 103 "../../src/error.c"
(struct ea *)ea0 ) ;
}
;
extern int error (_au0_s , _au0_a0 , _au0_a1 , _au0_a2 , _au0_a3 )char *_au0_s ;

#line 106 "../../src/error.c"
struct ea *_au0_a0 ;

#line 106 "../../src/error.c"
struct ea *_au0_a1 ;

#line 106 "../../src/error.c"
struct ea *_au0_a2 ;

#line 106 "../../src/error.c"
struct ea *_au0_a3 ;
{ 
#line 108 "../../src/error.c"
return errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )0 , & dummy_loc , _au0_s , _au0_a0 , _au0_a1 , _au0_a2 , _au0_a3 ) ;
}
;
extern int errorFPCloc__PC_RCea__RCea__RCea__RCea___ (_au0_lc , _au0_s , _au0_a0 , _au0_a1 , _au0_a2 , _au0_a3 )struct loc *_au0_lc ;

#line 111 "../../src/error.c"
char *_au0_s ;

#line 111 "../../src/error.c"
struct ea *_au0_a0 ;

#line 111 "../../src/error.c"
struct ea *_au0_a1 ;

#line 111 "../../src/error.c"
struct ea *_au0_a2 ;

#line 111 "../../src/error.c"
struct ea *_au0_a3 ;
{ 
#line 113 "../../src/error.c"
return errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )0 , _au0_lc , _au0_s , _au0_a0 , _au0_a1 , _au0_a2 , _au0_a3 ) ;
}
;
extern int errorFI_PC_RCea__RCea__RCea__RCea___ (_au0_t , _au0_s , _au0_a0 , _au0_a1 , _au0_a2 , _au0_a3 )int _au0_t ;

#line 116 "../../src/error.c"
char *_au0_s ;

#line 116 "../../src/error.c"
struct ea *_au0_a0 ;

#line 116 "../../src/error.c"
struct ea *_au0_a1 ;

#line 116 "../../src/error.c"
struct ea *_au0_a2 ;

#line 116 "../../src/error.c"
struct ea *_au0_a3 ;
{ 
#line 118 "../../src/error.c"
return errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( _au0_t , & dummy_loc , _au0_s , _au0_a0 , _au0_a1 , _au0_a2 , _au0_a3 ) ;
}
;

#line 88 "../../src/cfront.h"
static struct ea *_ea__ctorF_ ();

#line 121 "../../src/error.c"
extern int errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ (_au0_t , _au0_lc , _au0_s , _au0_a0 , _au0_a1 , _au0_a2 , _au0_a3 )int _au0_t ;

#line 121 "../../src/error.c"
struct loc *_au0_lc ;

#line 121 "../../src/error.c"
char *_au0_s ;

#line 121 "../../src/error.c"
struct ea *_au0_a0 ;

#line 121 "../../src/error.c"
struct ea *_au0_a1 ;

#line 121 "../../src/error.c"
struct ea *_au0_a2 ;

#line 121 "../../src/error.c"
struct ea *_au0_a3 ;

#line 133 "../../src/error.c"
{ 
#line 144 "../../src/error.c"
struct _iobuf *_au1_of ;

#line 134 "../../src/error.c"
if ((_au0_t == 'w' )&& (warn == 0 ))return (int )0 ;

#line 136 "../../src/error.c"
if (in_error ++ )
#line 137 "../../src/error.c"
if ((_au0_t != 't' )|| (4 < in_error )){ 
#line 138 "../../src/error.c"
fprintf ( & (_iob [2 ]), (char *)"\nOops!, error while handling error\n") ;
ext ( 13 ) ;
}
else if (_au0_t == 't' )
#line 142 "../../src/error.c"
_au0_t = 'i' ;

#line 144 "../../src/error.c"
_au1_of = out_file ;
out_file = (& (_iob [2 ]));

#line 147 "../../src/error.c"
if ((! scan_started )|| (_au0_t == 't' ))
#line 148 "../../src/error.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int
#line 148 "../../src/error.c"
)'\n' ))))): _flsbuf ( ((unsigned int )'\n' ), out_file ) ;
else if (_au0_lc != (& dummy_loc ))
#line 150 "../../src/error.c"
_loc_put ( _au0_lc , out_file ) ;
else 
#line 152 "../../src/error.c"
print_loc ( ) ;

#line 154 "../../src/error.c"
switch (_au0_t ){ 
#line 155 "../../src/error.c"
case 0 : 
#line 156 "../../src/error.c"
fputs ( (char *)"error: ", out_file ) ;
break ;
case 'w' : 
#line 159 "../../src/error.c"
no_of_warnings ++ ;
fputs ( (char *)"warning: ", out_file ) ;
break ;
case 's' : 
#line 163 "../../src/error.c"
fputs ( (char *)"sorry, not implemented: ", out_file ) ;
break ;
case 'i' : 
#line 166 "../../src/error.c"
if (error_count ++ ){ 
#line 167 "../../src/error.c"
fprintf ( out_file , (char *)"sorry, %s cannot recover from earlier errors\n", prog_name ) ;
ext ( 127 ) ;
}
else 
#line 171 "../../src/error.c"
fprintf ( out_file , (char *)"internal %s error: ", prog_name ) ;
}

#line 174 "../../src/error.c"
{ struct ea _au1_argv [4];
struct ea *_au1_a ;

#line 181 "../../src/error.c"
int _au1_c ;

#line 174 "../../src/error.c"
_vec_new ( (char *)_au1_argv , (int )((sizeof (struct ea [4]))/ (sizeof (struct ea))), (int )(sizeof (struct ea)), (char *)_ea__ctorF_ )
#line 174 "../../src/error.c"
;
_au1_a = _au1_argv ;
(_au1_argv [0 ])= (*_au0_a0 );
(_au1_argv [1 ])= (*_au0_a1 );
(_au1_argv [2 ])= (*_au0_a2 );
(_au1_argv [3 ])= (*_au0_a3 );

#line 181 "../../src/error.c"
;

#line 183 "../../src/error.c"
while (_au1_c = (*(_au0_s ++ ))){ 
#line 184 "../../src/error.c"
if (('A' <= _au1_c )&& (_au1_c <= 'Z' ))
#line 185 "../../src/error.c"
fputs ( (char *)(abbrev_tbl [_au1_c - 'A' ]), out_file ) ;
#line 185 "../../src/error.c"
else 
#line 186 "../../src/error.c"
if (_au1_c == '%' ){ 
#line 187 "../../src/error.c"
switch (_au1_c = (*(_au0_s ++ ))){ 
#line 188 "../../src/error.c"
case 'k' : 
#line 189 "../../src/error.c"
{ TOK _au5_x ;

#line 189 "../../src/error.c"
_au5_x = _au1_a -> _ea__O1.__C1_i ;
_au1_a ++ ;
if (((0 < _au5_x )&& (_au5_x <= 255 ))&& (keys [_au5_x ]))
#line 192 "../../src/error.c"
fprintf ( out_file , (char *)" %s", keys [_au5_x ]) ;
else 
#line 194 "../../src/error.c"
fprintf ( out_file , (char *)" token(%d)", _au5_x ) ;
break ;
}
case 't' : 
#line 198 "../../src/error.c"
{ Ptype _au5_tt ;

#line 198 "../../src/error.c"
_au5_tt = (((struct type *)_au1_a -> _ea__O1.__C1_p ));
_au1_a ++ ;
if (_au5_tt ){ 
#line 201 "../../src/error.c"
TOK _au6_pm ;
extern int ntok ;
int _au6_nt ;

#line 201 "../../src/error.c"
_au6_pm = emode ;

#line 203 "../../src/error.c"
_au6_nt = ntok ;
emode = 4 ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )' ' ))))): _flsbuf ( ((unsigned int
#line 205 "../../src/error.c"
)' ' ), out_file ) ;
_type_dcl_print ( _au5_tt , (struct name *)0 ) ;
emode = _au6_pm ;
ntok = _au6_nt ;
}
break ;
}
case 'n' : 
#line 213 "../../src/error.c"
{ Pname _au5_nn ;

#line 213 "../../src/error.c"
_au5_nn = (((struct name *)_au1_a -> _ea__O1.__C1_p ));
_au1_a ++ ;
if (_au5_nn ){ 
#line 217 "../../src/error.c"
if (((_au5_nn -> _expr__O3.__C3_string [0 ])== '_' )&& ((_au5_nn -> _expr__O3.__C3_string [1 ])== 'C' ))break ;
{ TOK _au6_pm ;

#line 218 "../../src/error.c"
_au6_pm = emode ;
emode = 4 ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )' ' ))))): _flsbuf ( ((unsigned int
#line 220 "../../src/error.c"
)' ' ), out_file ) ;
_name_print ( _au5_nn ) ;
emode = _au6_pm ;
}
}
else fputs ( (char *)" ?", out_file ) ;
break ;
}
case 'p' : 
#line 229 "../../src/error.c"
{ char *_au5_p ;

#line 231 "../../src/error.c"
char *_au5_f ;

#line 229 "../../src/error.c"
_au5_p = _au1_a -> _ea__O1.__C1_p ;
_au1_a ++ ;
_au5_f = (" %d");
fprintf ( out_file , (char *)_au5_f , _au5_p ) ;
break ;
}
case 'c' : 
#line 236 "../../src/error.c"
{ char _au5_x ;

#line 236 "../../src/error.c"
_au5_x = _au1_a -> _ea__O1.__C1_i ;
_au1_a ++ ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )_au5_x ))))): _flsbuf ( ((unsigned int
#line 238 "../../src/error.c"
)_au5_x ), out_file ) ;
break ;
}
case 'd' : 
#line 242 "../../src/error.c"
{ int _au5_i ;

#line 242 "../../src/error.c"
_au5_i = _au1_a -> _ea__O1.__C1_i ;
_au1_a ++ ;
fprintf ( out_file , (char *)" %d", _au5_i ) ;
break ;
}
case 's' : 
#line 248 "../../src/error.c"
{ char *_au5_st ;

#line 248 "../../src/error.c"
_au5_st = (((char *)_au1_a -> _ea__O1.__C1_p ));
_au1_a ++ ;
( fputs ( (char *)_au5_st , out_file ) , (((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))=
#line 250 "../../src/error.c"
(((unsigned int )' ' ))))): _flsbuf ( ((unsigned int )' ' ), out_file ) )) ;
break ;
}
}
}
else 
#line 256 "../../src/error.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )_au1_c ))))): _flsbuf ( ((unsigned
#line 256 "../../src/error.c"
int )_au1_c ), out_file ) ;
}

#line 259 "../../src/error.c"
if (! scan_started )ext ( 4 ) ;

#line 261 "../../src/error.c"
switch (_au0_t ){ 
#line 262 "../../src/error.c"
case 'd' : 
#line 263 "../../src/error.c"
case 't' : 
#line 264 "../../src/error.c"
case 'w' : 
#line 265 "../../src/error.c"
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file ->
#line 265 "../../src/error.c"
__iobuf__ptr ++ ))= (((unsigned int )'\n' ))))): _flsbuf ( ((unsigned int )'\n' ), out_file ) ;
break ;
default : 
#line 268 "../../src/error.c"
print_context ( ) ;
}
fflush ( & (_iob [2 ])) ;

#line 273 "../../src/error.c"
out_file = _au1_of ;

#line 275 "../../src/error.c"
switch (_au0_t ){ 
#line 276 "../../src/error.c"
case 't' : 
#line 277 "../../src/error.c"
if (-- in_error )return (int )0 ;
case 'i' : 
#line 279 "../../src/error.c"
ext ( 127 ) ;
case 0 : 
#line 281 "../../src/error.c"
case 's' : 
#line 282 "../../src/error.c"
if (13 < (++ error_count )){ 
#line 283 "../../src/error.c"
fprintf ( & (_iob [2 ]), (char *)"Sorry, too many errors\n") ;
#line 283 "../../src/error.c"

#line 284 "../../src/error.c"
ext ( 7 ) ;
}
}

#line 288 "../../src/error.c"
in_error = 0 ;
return (int )0 ;
}
}
;

#line 88 "../../src/cfront.h"
static struct ea *_ea__ctorF_ (_au0_this )
#line 89 "../../src/cfront.h"
struct ea *_au0_this ;

#line 88 "../../src/cfront.h"
{ if (_au0_this == 0 )_au0_this = (struct ea *)_new ( (long )(sizeof (struct ea))) ;
return _au0_this ;
}

/* the end */
