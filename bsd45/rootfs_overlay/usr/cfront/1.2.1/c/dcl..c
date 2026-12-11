#line 1 "../../src/dcl.c"

/* <<cfront 1.2.1 2/16/87>> */
/* < ../../src/dcl.c */
char *_new(); char _delete(); char *_vec_new(); char _vec_delete();

#line 1 "../../src/dcl.c"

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

#line 27 "../../src/dcl.c"
struct dcl_context ccvec [20];

#line 27 "../../src/dcl.c"
struct dcl_context *cc = ccvec ;
int byte_offset = 0 ;
int bit_offset = 0 ;
int max_align = 0 ;
int stack_size = 0 ;
int enum_count = 0 ;
int friend_in_class = 0 ;

#line 35 "../../src/dcl.c"
Pname dclass ();
Pname denum ();
char dargs ();
char merge_init ();

#line 40 "../../src/dcl.c"
Pname _name_dcl (_au0_this , _au0_tbl , _au0_scope )
#line 606 "../../src/cfront.h"
struct name *_au0_this ;

#line 40 "../../src/dcl.c"
Ptable _au0_tbl ;

#line 40 "../../src/dcl.c"
TOK _au0_scope ;

#line 77 "../../src/dcl.c"
{ 
#line 78 "../../src/dcl.c"
Pname _au1_nn ;
Ptype _au1_nnt ;
Pname _au1_odcl ;

#line 79 "../../src/dcl.c"
_au1_nnt = 0 ;
_au1_odcl = Cdcl ;

#line 87 "../../src/dcl.c"
Cdcl = _au0_this ;
switch (_au0_this -> _node_base ){ 
#line 89 "../../src/dcl.c"
case 123 : 
#line 90 "../../src/dcl.c"
_type_dcl ( _au0_this -> _expr__O2.__C2_tp , _au0_tbl ) ;
_au0_this -> _expr__O2.__C2_tp -> _node_permanent = 1 ;
_au1_nn = (struct name *)_name__ctor ( (struct name *)0 , _au0_this -> _expr__O3.__C3_string ) ;
_au1_nn -> _node_base = 123 ;
_au1_nn -> _expr__O2.__C2_tp = _au0_this -> _expr__O2.__C2_tp ;
(_table_insert ( _au0_tbl , _au1_nn , (unsigned char )0 ) );
_name__dtor ( _au1_nn , 1) ;
Cdcl = _au1_odcl ;
return _au0_this ;
case 85 : 
#line 100 "../../src/dcl.c"
switch (_au0_this -> _name_n_oper ){ 
#line 101 "../../src/dcl.c"
case 123 : 
#line 102 "../../src/dcl.c"
if (_au0_this -> _expr__O2.__C2_tp -> _node_base != 108 )_au0_this -> _name_n_oper = 0 ;
#line 102 "../../src/dcl.c"

#line 103 "../../src/dcl.c"
break ;
case 47 : 
#line 105 "../../src/dcl.c"
if (_au0_this -> _expr__O2.__C2_tp -> _node_base != 108 ){ 
#line 106 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V10 ;

#line 106 "../../src/dcl.c"
error ( (char *)"~%s notF", (struct ea *)( ( ((& _au0__V10 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O3.__C3_string )), (((& _au0__V10 ))))
#line 106 "../../src/dcl.c"
) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _name_n_oper = 0 ;
} }
break ;
}
break ;
default : 
#line 113 "../../src/dcl.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"NX in N::dcl()", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 113 "../../src/dcl.c"
ea *)ea0 ) ;
}

#line 116 "../../src/dcl.c"
if (_au0_this -> _name__O6.__C6_n_qualifier ){ 
#line 117 "../../src/dcl.c"
if (_au0_this -> _expr__O2.__C2_tp -> _node_base != 108 ){ 
#line 118 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V11 ;

#line 118 "../../src/dcl.c"
error ( (char *)"QdN%n inD of nonF", (struct ea *)( ( ((& _au0__V11 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V11 )))) )
#line 118 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }

#line 123 "../../src/dcl.c"
{ Pname _au2_cn ;

#line 139 "../../src/dcl.c"
Pclass _au2_cl ;

#line 123 "../../src/dcl.c"
_au2_cn = _au0_this -> _name__O6.__C6_n_qualifier ;
switch (_au2_cn -> _node_base ){ 
#line 125 "../../src/dcl.c"
case 123 : 
#line 126 "../../src/dcl.c"
break ;
case 85 : 
#line 128 "../../src/dcl.c"
_au2_cn = _table_look ( gtbl , _au2_cn -> _expr__O3.__C3_string , (unsigned char )0 ) ;
if (_au2_cn && (_au2_cn -> _node_base == 123 ))break ;
default : 
#line 131 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V12 ;

#line 1001 "../../src/dcl.c"
struct ea _au0__V13 ;

#line 131 "../../src/dcl.c"
error ( (char *)"badQr%n for%n", (struct ea *)( ( ((& _au0__V12 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _name__O6.__C6_n_qualifier )), (((& _au0__V12 ))))
#line 131 "../../src/dcl.c"
) , (struct ea *)( ( ((& _au0__V13 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V13 )))) ) ,
#line 131 "../../src/dcl.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }

#line 136 "../../src/dcl.c"
_au2_cn = (((struct basetype *)_au2_cn -> _expr__O2.__C2_tp ))-> _basetype_b_name ;
if (_au0_this -> _name_n_oper )_name_check_oper ( _au0_this , _au2_cn ) ;

#line 139 "../../src/dcl.c"
_au2_cl = (((struct classdef *)_au2_cn -> _expr__O2.__C2_tp ));
if (_au2_cl == cc -> _dcl_context_cot ){ 
#line 141 "../../src/dcl.c"
_au0_this -> _name__O6.__C6_n_qualifier = 0 ;
goto xdr ;
}
else if ((_au2_cl -> _type_defined & 3)== 0 ){ 
#line 145 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V14 ;

#line 145 "../../src/dcl.c"
error ( (char *)"C%nU", (struct ea *)( ( ((& _au0__V14 )-> _ea__O1.__C1_p = ((char *)_au2_cn )), (((& _au0__V14 )))) )
#line 145 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }

#line 150 "../../src/dcl.c"
{ Ptable _au2_etbl ;
Pname _au2_x ;

#line 150 "../../src/dcl.c"
_au2_etbl = _au2_cl -> _classdef_memtbl ;
_au2_x = _table_look ( _au2_etbl , _au0_this -> _expr__O3.__C3_string , (unsigned char )0 ) ;
if ((_au2_x == 0 )|| (_au2_x -> _expr__O5.__C5_n_table != _au2_etbl )){ 
#line 153 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V15 ;

#line 1001 "../../src/dcl.c"
struct ea _au0__V16 ;

#line 153 "../../src/dcl.c"
error ( (char *)"%n is not aM of%n", (struct ea *)( ( ((& _au0__V15 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V15 )))) )
#line 153 "../../src/dcl.c"
, (struct ea *)( ( ((& _au0__V16 )-> _ea__O1.__C1_p = ((char *)_au2_cn )), (((& _au0__V16 )))) ) , (struct
#line 153 "../../src/dcl.c"
ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }
}
}
}

#line 158 "../../src/dcl.c"
xdr :
#line 159 "../../src/dcl.c"
if ((_au0_this -> _name_n_oper && (_au0_this -> _expr__O2.__C2_tp -> _node_base != 108 ))&& (_au0_this -> _name_n_sto != 76 ))
#line 160 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V17 ;

#line 160 "../../src/dcl.c"
error ( (char *)"operator%k not aF", (struct ea *)( ( ((& _au0__V17 )-> _ea__O1.__C1_i = ((int )_au0_this -> _name_n_oper )), (((& _au0__V17 ))))
#line 160 "../../src/dcl.c"
) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} 
#line 170 "../../src/dcl.c"
_au0_this -> _name_n_stclass = _au0_this -> _name_n_sto ;
_au0_this -> _name_n_scope = _au0_scope ;

#line 173 "../../src/dcl.c"
switch (_au0_this -> _name_n_sto ){ 
#line 174 "../../src/dcl.c"
default : 
#line 175 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V18 ;

#line 175 "../../src/dcl.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"unexpected %k", (struct ea *)( ( ((& _au0__V18 )-> _ea__O1.__C1_i = ((int )_au0_this -> _name_n_sto )),
#line 175 "../../src/dcl.c"
(((& _au0__V18 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 18 : 
#line 177 "../../src/dcl.c"
{ 
#line 178 "../../src/dcl.c"
Pclass _au3_cl ;

#line 179 "../../src/dcl.c"
struct name_list *_au0__Xthis__ctor_name_list ;

#line 178 "../../src/dcl.c"
_au3_cl = cc -> _dcl_context_cot ;

#line 180 "../../src/dcl.c"
switch (_au0_scope ){ 
#line 181 "../../src/dcl.c"
case 0 : 
#line 182 "../../src/dcl.c"
case 25 : 
#line 183 "../../src/dcl.c"
break ;
default : 
#line 185 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V19 ;

#line 1001 "../../src/dcl.c"
struct ea _au0__V20 ;

#line 185 "../../src/dcl.c"
error ( (char *)"friend%n not inCD(%k)", (struct ea *)( ( ((& _au0__V19 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V19 )))) )
#line 185 "../../src/dcl.c"
, (struct ea *)( ( ((& _au0__V20 )-> _ea__O1.__C1_i = ((int )_au0_scope )), (((& _au0__V20 )))) ) , (struct
#line 185 "../../src/dcl.c"
ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _node_base = 0 ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }

#line 191 "../../src/dcl.c"
switch (_au0_this -> _name_n_oper ){ 
#line 192 "../../src/dcl.c"
case 0 : 
#line 193 "../../src/dcl.c"
case 23 : 
#line 194 "../../src/dcl.c"
case 9 : 
#line 195 "../../src/dcl.c"
case 161 : 
#line 196 "../../src/dcl.c"
case 162 :
#line 196 "../../src/dcl.c"

#line 197 "../../src/dcl.c"
case 97 : 
#line 198 "../../src/dcl.c"
_au0_this -> _name_n_sto = 0 ;
break ;
default : 
#line 201 "../../src/dcl.c"
_au0_this -> _name_n_sto = 76 ;
}

#line 204 "../../src/dcl.c"
switch (_au0_this -> _expr__O2.__C2_tp -> _node_base ){ 
#line 210 "../../src/dcl.c"
case 119 : 
#line 211 "../../src/dcl.c"
_au1_nn = (((struct basetype *)_au0_this -> _expr__O2.__C2_tp ))-> _basetype_b_name ;
break ;
case 6 : 
#line 214 "../../src/dcl.c"
_au1_nn = _au0_this ;
break ;
case 108 : 
#line 217 "../../src/dcl.c"
( (cc ++ ), ((*cc )= (*(cc - 1 )))) ;
cc -> _dcl_context_not = 0 ;
cc -> _dcl_context_tot = 0 ;
cc -> _dcl_context_cot = 0 ;
friend_in_class ++ ;
_au0_this -> _name_n_sto = 14 ;
_au1_nn = _name_dcl ( _au0_this , gtbl , (unsigned char )14 ) ;
friend_in_class -- ;
( (cc -- )) ;
if (_au1_nn -> _expr__O2.__C2_tp -> _node_base == 76 ){ 
#line 227 "../../src/dcl.c"
Pgen _au5_g ;

#line 227 "../../src/dcl.c"
_au5_g = (((struct gen *)_au1_nn -> _expr__O2.__C2_tp ));
_au1_nn = _gen_find ( _au5_g , ((struct fct *)_au0_this -> _expr__O2.__C2_tp ), (char )1 ) ;
}
break ;
default : 
#line 232 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V21 ;

#line 1001 "../../src/dcl.c"
struct ea _au0__V22 ;

#line 232 "../../src/dcl.c"
error ( (char *)"badT%t of friend%n", (struct ea *)( ( ((& _au0__V21 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O2.__C2_tp )), (((& _au0__V21 ))))
#line 232 "../../src/dcl.c"
) , (struct ea *)( ( ((& _au0__V22 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V22 )))) ) ,
#line 232 "../../src/dcl.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
_au1_nn -> _node_permanent = 1 ;
_au3_cl -> _classdef_friend_list = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list))) ),
#line 235 "../../src/dcl.c"
( (_au0__Xthis__ctor_name_list -> _name_list_f = _au1_nn ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = _au3_cl -> _classdef_friend_list ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
#line 235 "../../src/dcl.c"

#line 236 "../../src/dcl.c"
Cdcl = _au1_odcl ;
return _au1_nn ;
}
case 76 : 
#line 240 "../../src/dcl.c"
_au0_this -> _name_n_sto = 0 ;
switch (_au0_scope ){ 
#line 242 "../../src/dcl.c"
case 0 : 
#line 243 "../../src/dcl.c"
case 25 : 
#line 244 "../../src/dcl.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"overload inCD (ignored)", (struct ea *)ea0 , (struct
#line 244 "../../src/dcl.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
switch (_au0_this -> _expr__O2.__C2_tp -> _node_base ){ 
#line 246 "../../src/dcl.c"
case 21 : 
#line 247 "../../src/dcl.c"
_au0_this -> _node_base = 0 ;
Cdcl = _au1_odcl ;
return _au0_this ;
case 108 : 
#line 251 "../../src/dcl.c"
return _name_dcl ( _au0_this , _au0_tbl , _au0_scope ) ;
}
}
if (_au0_this -> _name_n_oper && (_au0_this -> _expr__O2.__C2_tp -> _node_base == 108 ))break ;
_au1_nn = _table_insert ( _au0_tbl , _au0_this , (unsigned char )0 ) ;

#line 257 "../../src/dcl.c"
if (Nold ){ 
#line 258 "../../src/dcl.c"
if (_au1_nn -> _expr__O2.__C2_tp -> _node_base != 76 ){ 
#line 259 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V23 ;

#line 259 "../../src/dcl.c"
error ( (char *)"%n redefined as overloaded", (struct ea *)( ( ((& _au0__V23 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V23 )))) )
#line 259 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au1_nn -> _expr__O2.__C2_tp = (struct type *)_gen__ctor ( (struct gen *)0 , _au0_this -> _expr__O3.__C3_string ) ;
} }
}
else { 
#line 264 "../../src/dcl.c"
_au1_nn -> _expr__O2.__C2_tp = (struct type *)_gen__ctor ( (struct gen *)0 , _au0_this -> _expr__O3.__C3_string ) ;
}

#line 267 "../../src/dcl.c"
switch (_au0_this -> _expr__O2.__C2_tp -> _node_base ){ 
#line 268 "../../src/dcl.c"
case 21 : 
#line 269 "../../src/dcl.c"
_au0_this -> _node_base = 0 ;
Cdcl = _au1_odcl ;
return _au1_nn ;
case 108 : 
#line 273 "../../src/dcl.c"
break ;
default : 
#line 275 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V24 ;

#line 1001 "../../src/dcl.c"
struct ea _au0__V25 ;

#line 275 "../../src/dcl.c"
error ( (char *)"N%n ofT%k cannot be overloaded", (struct ea *)( ( ((& _au0__V24 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V24 )))) )
#line 275 "../../src/dcl.c"
, (struct ea *)( ( ((& _au0__V25 )-> _ea__O1.__C1_i = ((int )_au0_this -> _expr__O2.__C2_tp -> _node_base )), (((& _au0__V25 )))) )
#line 275 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return _au1_nn ;
} }
break ;
case 27 : 
#line 281 "../../src/dcl.c"
if (_au0_this -> _expr__O2.__C2_tp -> _node_base == 108 ){ 
#line 282 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V26 ;

#line 282 "../../src/dcl.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%n: register (ignored)", (struct ea *)( ( ((& _au0__V26 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((&
#line 282 "../../src/dcl.c"
_au0__V26 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
goto ddd ;
} }
case 2 : 
#line 286 "../../src/dcl.c"
switch (_au0_scope ){ 
#line 287 "../../src/dcl.c"
case 0 : 
#line 288 "../../src/dcl.c"
case 25 : 
#line 289 "../../src/dcl.c"
case 14 : 
#line 290 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V27 ;
#line 1001 "../../src/dcl.c"

#line 290 "../../src/dcl.c"
error ( (char *)"%k not inF", (struct ea *)( ( ((& _au0__V27 )-> _ea__O1.__C1_i = ((int )_au0_this -> _name_n_sto )), (((& _au0__V27 ))))
#line 290 "../../src/dcl.c"
) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
goto ddd ;
} }
if (_au0_this -> _name_n_sto != 27 )_au0_this -> _name_n_sto = 0 ;
break ;
case 14 : 
#line 296 "../../src/dcl.c"
switch (_au0_scope ){ 
#line 297 "../../src/dcl.c"
case 136 : 
#line 298 "../../src/dcl.c"
error ( (char *)"externA", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 298 "../../src/dcl.c"
ea *)ea0 , (struct ea *)ea0 ) ;
goto ddd ;
case 0 : 
#line 301 "../../src/dcl.c"
case 25 : 
#line 303 "../../src/dcl.c"
if (_au0_this -> _expr__O2.__C2_tp -> _node_base != 108 ){ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V28 ;

#line 303 "../../src/dcl.c"
error ( (char *)"externM%n", (struct ea *)( ( ((& _au0__V28 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V28 )))) )
#line 303 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} goto ddd ;
}
_au0_this -> _name_n_stclass = 31 ;
_au0_this -> _name_n_scope = 14 ;
break ;
case 31 : 
#line 310 "../../src/dcl.c"
switch (_au0_scope ){ 
#line 311 "../../src/dcl.c"
case 136 : 
#line 312 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V29 ;

#line 312 "../../src/dcl.c"
error ( (char *)"static used forA%n", (struct ea *)( ( ((& _au0__V29 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V29 )))) )
#line 312 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
goto ddd ;
case 0 : 
#line 315 "../../src/dcl.c"
case 25 : 
#line 316 "../../src/dcl.c"
_au0_this -> _name_n_stclass = 31 ;
_au0_this -> _name_n_scope = _au0_scope ;
break ;
default : 
#line 320 "../../src/dcl.c"
_au0_this -> _name_n_scope = 31 ;
} }
break ;
case 0 : 
#line 324 "../../src/dcl.c"
ddd :
#line 325 "../../src/dcl.c"
switch (_au0_scope ){ 
#line 326 "../../src/dcl.c"
case 14 : 
#line 327 "../../src/dcl.c"
_au0_this -> _name_n_scope = 14 ;
_au0_this -> _name_n_stclass = 31 ;
break ;
case 108 : 
#line 331 "../../src/dcl.c"
if (_au0_this -> _expr__O2.__C2_tp -> _node_base == 108 ){ 
#line 332 "../../src/dcl.c"
_au0_this -> _name_n_stclass = 31 ;
_au0_this -> _name_n_scope = 14 ;
}
else 
#line 336 "../../src/dcl.c"
_au0_this -> _name_n_stclass = 2 ;
break ;
case 136 : 
#line 339 "../../src/dcl.c"
_au0_this -> _name_n_stclass = 2 ;
break ;
case 0 : 
#line 342 "../../src/dcl.c"
case 25 : 
#line 343 "../../src/dcl.c"
_au0_this -> _name_n_stclass = 0 ;
break ;
}
} }

#line 356 "../../src/dcl.c"
switch (_au0_this -> _expr__O2.__C2_tp -> _node_base ){ 
#line 357 "../../src/dcl.c"
case 1 : 
#line 358 "../../src/dcl.c"
{ Pbase _au3_b ;
Pname _au3_n ;

#line 358 "../../src/dcl.c"
_au3_b = (((struct basetype *)_au0_this -> _expr__O2.__C2_tp ));
_au3_n = _table_insert ( _au0_tbl , _au0_this , (unsigned char )0 ) ;
_name_assign ( _au3_n ) ;
( (_au3_n -> _name_n_used ++ )) ;
{ char *_au3_s ;
int _au3_ll ;
char *_au3_s2 ;

#line 362 "../../src/dcl.c"
_au3_s = (((char *)_au3_b -> _basetype_b_name ));
_au3_ll = strlen ( (char *)_au3_s ) ;
_au3_s2 = (((char *)_new ( (long )((sizeof (char ))* (_au3_ll + 1 ))) ));
strcpy ( _au3_s2 , (char *)_au3_s ) ;
_au3_b -> _basetype_b_name = (((struct name *)_au3_s2 ));
return _au0_this ;
}
}
case 6 : 
#line 371 "../../src/dcl.c"
_au1_nn = dclass ( _au0_this , _au0_tbl ) ;
Cdcl = _au1_odcl ;
return _au1_nn ;

#line 375 "../../src/dcl.c"
case 13 : 
#line 376 "../../src/dcl.c"
_au1_nn = denum ( _au0_this , _au0_tbl ) ;
Cdcl = _au1_odcl ;
return _au1_nn ;

#line 380 "../../src/dcl.c"
case 108 : 
#line 381 "../../src/dcl.c"
_au1_nn = _name_dofct ( _au0_this , _au0_tbl , _au0_scope ) ;
if (_au1_nn == 0 ){ 
#line 383 "../../src/dcl.c"
Cdcl = _au1_odcl ;
return (struct name *)0 ;
}
break ;

#line 388 "../../src/dcl.c"
case 114 : 
#line 389 "../../src/dcl.c"
switch (_au0_this -> _name_n_stclass ){ 
#line 390 "../../src/dcl.c"
case 0 : 
#line 391 "../../src/dcl.c"
case 25 : 
#line 392 "../../src/dcl.c"
break ;
default : 
#line 394 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V30 ;

#line 394 "../../src/dcl.c"
error ( (char *)"%k field", (struct ea *)( ( ((& _au0__V30 )-> _ea__O1.__C1_i = ((int )_au0_this -> _name_n_stclass )), (((& _au0__V30 ))))
#line 394 "../../src/dcl.c"
) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _name_n_stclass = 0 ;
} }

#line 398 "../../src/dcl.c"
if ((cc -> _dcl_context_not == 0 )|| (cc -> _dcl_context_cot -> _classdef_csu == 36 )){ 
#line 399 "../../src/dcl.c"
error ( (char *)(cc -> _dcl_context_not ? "field in union":
#line 399 "../../src/dcl.c"
"field not inC"), (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _expr__O2.__C2_tp -> _node_permanent = 1 ;
Cdcl = _au1_odcl ;
return _au0_this ;
}

#line 405 "../../src/dcl.c"
if (_au0_this -> _expr__O3.__C3_string ){ 
#line 406 "../../src/dcl.c"
_au1_nn = _table_insert ( _au0_tbl , _au0_this , (unsigned char )0 ) ;
_au0_this -> _expr__O5.__C5_n_table = _au1_nn -> _expr__O5.__C5_n_table ;
if (Nold ){ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V31 ;

#line 408 "../../src/dcl.c"
error ( (char *)"twoDs of field%n", (struct ea *)( ( ((& _au0__V31 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V31 )))) )
#line 408 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }

#line 411 "../../src/dcl.c"
_type_dcl ( _au0_this -> _expr__O2.__C2_tp , _au0_tbl ) ;
_name_field_align ( _au0_this ) ;
break ;

#line 415 "../../src/dcl.c"
case 119 : 
#line 416 "../../src/dcl.c"
{ Pclass _au3_cl ;

#line 416 "../../src/dcl.c"
_au3_cl = (((struct classdef *)(((struct basetype *)_au0_this -> _expr__O2.__C2_tp ))-> _basetype_b_name -> _expr__O2.__C2_tp ));

#line 418 "../../src/dcl.c"
if (_au3_cl -> _classdef_csu == 167 ){ 
#line 421 "../../src/dcl.c"
char *_au4_p ;

#line 421 "../../src/dcl.c"
_au4_p = _au3_cl -> _classdef_string ;
while ((*(_au4_p ++ ))!= 'C' );
{ int _au4_uindex ;

#line 423 "../../src/dcl.c"
_au4_uindex = str_to_int ( (char *)_au4_p ) ;

#line 426 "../../src/dcl.c"
(((struct basetype *)_au0_this -> _expr__O2.__C2_tp ))-> _basetype_b_name -> _name_n_used = 1 ;
(((struct basetype *)_au0_this -> _expr__O2.__C2_tp ))-> _basetype_b_name -> _name_n_assigned_to = 1 ;

#line 429 "../../src/dcl.c"
{ Ptable _au4_mtbl ;
int _au4_i ;

#line 429 "../../src/dcl.c"
_au4_mtbl = _au3_cl -> _classdef_memtbl ;

#line 431 "../../src/dcl.c"
{ Pname _au4_nn ;

#line 431 "../../src/dcl.c"
_au4_nn = _table_get_mem ( _au4_mtbl , _au4_i = 1 ) ;

#line 431 "../../src/dcl.c"
for(;_au4_nn ;_au4_nn = _table_get_mem ( _au4_mtbl , ++ _au4_i ) ) { 
#line 432 "../../src/dcl.c"
if (_au4_nn -> _expr__O2.__C2_tp -> _node_base == 108 ){ 
#line 433 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct
#line 1001 "../../src/dcl.c"
ea _au0__V32 ;

#line 433 "../../src/dcl.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"M%n for anonomous union", (struct ea *)( ( ((& _au0__V32 )-> _ea__O1.__C1_p = ((char *)_au4_nn )), (((&
#line 433 "../../src/dcl.c"
_au0__V32 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
} }
{ Ptable _au5_tb ;

#line 436 "../../src/dcl.c"
_au5_tb = _au4_nn -> _expr__O5.__C5_n_table ;
_au4_nn -> _expr__O5.__C5_n_table = 0 ;
{ Pname _au5_n ;

#line 438 "../../src/dcl.c"
_au5_n = _table_insert ( _au0_tbl , _au4_nn , (unsigned char )0 ) ;
if (Nold ){ 
#line 440 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V33 ;

#line 440 "../../src/dcl.c"
error ( (char *)"twoDs of%n (one in anonomous union)", (struct ea *)( ( ((& _au0__V33 )-> _ea__O1.__C1_p = ((char *)_au4_nn )), (((& _au0__V33 )))) )
#line 440 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
} }
_au5_n -> _name_n_union = _au4_uindex ;
_au4_nn -> _expr__O5.__C5_n_table = _au5_tb ;
}
}
}
}
}
}
}

#line 447 "../../src/dcl.c"
goto cde ;
}

#line 450 "../../src/dcl.c"
case 110 : 
#line 451 "../../src/dcl.c"
case 125 : 
#line 452 "../../src/dcl.c"
case 158 : 
#line 453 "../../src/dcl.c"
_type_dcl ( _au0_this -> _expr__O2.__C2_tp , _au0_tbl ) ;

#line 455 "../../src/dcl.c"
default : 
#line 456 "../../src/dcl.c"
cde :
#line 457 "../../src/dcl.c"
_au1_nn = _table_insert ( _au0_tbl , _au0_this , (unsigned char )0 ) ;

#line 460 "../../src/dcl.c"
_au0_this -> _expr__O5.__C5_n_table = _au1_nn -> _expr__O5.__C5_n_table ;
if (Nold ){ 
#line 462 "../../src/dcl.c"
if (_au1_nn -> _expr__O2.__C2_tp -> _node_base == 141 )goto zzz ;

#line 464 "../../src/dcl.c"
if (_type_check ( _au0_this -> _expr__O2.__C2_tp , _au1_nn -> _expr__O2.__C2_tp , (unsigned char )0 ) ){ 
#line 465 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V34 ;

#line 1001 "../../src/dcl.c"
struct ea _au0__V35 ;

#line 1001 "../../src/dcl.c"
struct ea _au0__V36 ;

#line 465 "../../src/dcl.c"
error ( (char *)"twoDs of%n;Ts:%t and%t", (struct ea *)( ( ((& _au0__V34 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V34 )))) )
#line 465 "../../src/dcl.c"
, (struct ea *)( ( ((& _au0__V35 )-> _ea__O1.__C1_p = ((char *)_au1_nn -> _expr__O2.__C2_tp )), (((& _au0__V35 )))) ) ,
#line 465 "../../src/dcl.c"
(struct ea *)( ( ((& _au0__V36 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O2.__C2_tp )), (((& _au0__V36 )))) ) , (struct
#line 465 "../../src/dcl.c"
ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }

#line 470 "../../src/dcl.c"
if (_au0_this -> _name_n_sto && (_au0_this -> _name_n_sto != _au1_nn -> _name_n_scope ))
#line 471 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V37 ;

#line 1001 "../../src/dcl.c"
struct ea _au0__V38 ;

#line 1001 "../../src/dcl.c"
struct ea _au0__V39 ;

#line 471 "../../src/dcl.c"
error ( (char *)"%n both%k and not%k", (struct ea *)( ( ((& _au0__V37 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V37 )))) )
#line 471 "../../src/dcl.c"
, (struct ea *)( ( ((& _au0__V38 )-> _ea__O1.__C1_i = ((int )_au0_this -> _name_n_sto )), (((& _au0__V38 )))) ) ,
#line 471 "../../src/dcl.c"
(struct ea *)( ( ((& _au0__V39 )-> _ea__O1.__C1_i = ((int )_au0_this -> _name_n_sto )), (((& _au0__V39 )))) ) , (struct
#line 471 "../../src/dcl.c"
ea *)ea0 ) ;
} else if ((_au1_nn -> _name_n_scope == 31 )&& (_au0_this -> _name_n_scope == 14 ))
#line 473 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V40 ;

#line 473 "../../src/dcl.c"
error ( (char *)"%n both static and extern", (struct ea *)( ( ((& _au0__V40 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V40 )))) )
#line 473 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if ((_au1_nn -> _name_n_sto == 31 )&& (_au0_this -> _name_n_sto == 31 ))
#line 475 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V41 ;

#line 475 "../../src/dcl.c"
error ( (char *)"static%n declared twice", (struct ea *)( ( ((& _au0__V41 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V41 )))) )
#line 475 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
#line 477 "../../src/dcl.c"
if ((((_au0_this -> _name_n_sto == 0 )&& (_au1_nn -> _name_n_sto == 14 ))&& _au0_this -> _expr__O4.__C4_n_initializer )&& _type_tconst ( _au0_this ->
#line 477 "../../src/dcl.c"
_expr__O2.__C2_tp ) )
#line 481 "../../src/dcl.c"
_au0_this -> _name_n_sto = 14 ;
_au0_this -> _name_n_scope = _au1_nn -> _name_n_scope ;

#line 484 "../../src/dcl.c"
switch (_au0_scope ){ 
#line 485 "../../src/dcl.c"
case 108 : 
#line 486 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V42 ;

#line 486 "../../src/dcl.c"
error ( (char *)"twoDs of%n", (struct ea *)( ( ((& _au0__V42 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V42 )))) )
#line 486 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
case 136 : 
#line 490 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V43 ;

#line 490 "../../src/dcl.c"
error ( (char *)"twoAs%n", (struct ea *)( ( ((& _au0__V43 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V43 )))) )
#line 490 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
case 0 : 
#line 494 "../../src/dcl.c"
case 25 : 
#line 495 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V44 ;

#line 495 "../../src/dcl.c"
error ( (char *)"twoDs ofM%n", (struct ea *)( ( ((& _au0__V44 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V44 )))) )
#line 495 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
case 14 : 
#line 499 "../../src/dcl.c"
if (((fct_void == 0 )&& (_au0_this -> _name_n_sto == 0 ))&& (_au1_nn -> _name_n_sto == 0 ))
#line 501 "../../src/dcl.c"
{ 
#line 502 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V45 ;
#line 1001 "../../src/dcl.c"

#line 502 "../../src/dcl.c"
error ( (char *)"two definitions of%n", (struct ea *)( ( ((& _au0__V45 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V45 )))) )
#line 502 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }
} } } }
}
_au0_this -> _name_n_scope = _au1_nn -> _name_n_scope ;

#line 510 "../../src/dcl.c"
if (_au0_this -> _expr__O4.__C4_n_initializer ){ 
#line 511 "../../src/dcl.c"
if (_au1_nn -> _expr__O4.__C4_n_initializer || _au1_nn -> _name_n_val ){ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V46 ;

#line 511 "../../src/dcl.c"
error ( (char *)"twoIrs for%n", (struct ea *)( ( ((& _au0__V46 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V46 )))) )
#line 511 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_nn -> _expr__O4.__C4_n_initializer = _au0_this -> _expr__O4.__C4_n_initializer ;
}
if (_au0_this -> _expr__O2.__C2_tp -> _node_base == 110 ){ 
#line 517 "../../src/dcl.c"
Ptype _au4_ntp ;

#line 517 "../../src/dcl.c"
_au4_ntp = _au1_nn -> _expr__O2.__C2_tp ;
while (_au4_ntp -> _node_base == 97 )_au4_ntp = (((struct basetype *)_au4_ntp ))-> _basetype_b_name -> _expr__O2.__C2_tp ;

#line 520 "../../src/dcl.c"
if ((((struct vec *)_au4_ntp ))-> _vec_dim == 0 )(((struct vec *)_au4_ntp ))-> _vec_dim = (((struct vec *)_au0_this -> _expr__O2.__C2_tp ))-> _vec_dim ;
if ((((struct vec *)_au4_ntp ))-> _vec_size == 0 )(((struct vec *)_au4_ntp ))-> _vec_size = (((struct vec *)_au0_this -> _expr__O2.__C2_tp ))-> _vec_size ;
}
}
else { 
#line 531 "../../src/dcl.c"
if (((((_au0_scope != 136 )&& (_au0_this -> _name_n_sto != 14 ))&& (_au0_this -> _expr__O4.__C4_n_initializer == 0 ))&& (_au0_this -> _expr__O2.__C2_tp -> _node_base ==
#line 531 "../../src/dcl.c"
110 ))&& ((((struct vec *)_au0_this -> _expr__O2.__C2_tp ))-> _vec_size == 0 ))
#line 532 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V47 ;

#line 532 "../../src/dcl.c"
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & _au0_this -> _name_where , (char *)"dimension missing for vector%n", (struct ea *)( ( ((& _au0__V47 )-> _ea__O1.__C1_p = ((char *)_au0_this )),
#line 532 "../../src/dcl.c"
(((& _au0__V47 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }

#line 535 "../../src/dcl.c"
zzz :
#line 536 "../../src/dcl.c"
if (_au0_this -> _node_base != 123 ){ 
#line 537 "../../src/dcl.c"
Ptype _au3_t ;

#line 537 "../../src/dcl.c"
_au3_t = _au1_nn -> _expr__O2.__C2_tp ;

#line 539 "../../src/dcl.c"
if (_au3_t -> _node_base == 97 ){ 
#line 540 "../../src/dcl.c"
Ptype _au4_tt ;

#line 540 "../../src/dcl.c"
_au4_tt = (((struct basetype *)_au3_t ))-> _basetype_b_name -> _expr__O2.__C2_tp ;
if (_au4_tt -> _node_base == 108 )_au1_nn -> _expr__O2.__C2_tp = (_au3_t = _au4_tt );
}

#line 544 "../../src/dcl.c"
switch (_au3_t -> _node_base ){ 
#line 545 "../../src/dcl.c"
case 108 : 
#line 546 "../../src/dcl.c"
case 76 : 
#line 547 "../../src/dcl.c"
break ;
default : 
#line 549 "../../src/dcl.c"
fake_sizeof = 1 ;
switch (_au1_nn -> _name_n_stclass ){ 
#line 551 "../../src/dcl.c"
default : 
#line 552 "../../src/dcl.c"
if (_au1_nn -> _name_n_scope != 136 ){ 
#line 553 "../../src/dcl.c"
int _au6_x ;
int _au6_y ;

#line 553 "../../src/dcl.c"
_au6_x = _type_align ( _au3_t ) ;
_au6_y = _type_tsizeof ( _au3_t ) ;

#line 556 "../../src/dcl.c"
if (max_align < _au6_x )max_align = _au6_x ;

#line 558 "../../src/dcl.c"
while (0 < bit_offset ){ 
#line 559 "../../src/dcl.c"
byte_offset ++ ;
bit_offset -= BI_IN_BYTE ;
}
bit_offset = 0 ;

#line 564 "../../src/dcl.c"
if (byte_offset && (1 < _au6_x ))byte_offset = ((((byte_offset - 1 )/ _au6_x )* _au6_x )+ _au6_x );
_au1_nn -> _name_n_offset = byte_offset ;
byte_offset += _au6_y ;
}
break ;
case 31 : 
#line 570 "../../src/dcl.c"
_type_tsizeof ( _au3_t ) ;
}
fake_sizeof = 0 ;
}
}

#line 576 "../../src/dcl.c"
{ Ptype _au3_t ;
int _au3_const_old ;
bit _au3_vec_seen ;
Pexpr _au3_init ;

#line 576 "../../src/dcl.c"
_au3_t = _au1_nn -> _expr__O2.__C2_tp ;
_au3_const_old = const_save ;
_au3_vec_seen = 0 ;
_au3_init = _au0_this -> _expr__O4.__C4_n_initializer ;

#line 581 "../../src/dcl.c"
if (_au3_init ){ 
#line 582 "../../src/dcl.c"
switch (_au0_this -> _name_n_scope ){ 
#line 583 "../../src/dcl.c"
case 0 : 
#line 584 "../../src/dcl.c"
case 25 : 
#line 585 "../../src/dcl.c"
if (_au0_this -> _name_n_stclass != 31 ){ 
#line 1001 "../../src/dcl.c"
struct
#line 1001 "../../src/dcl.c"
ea _au0__V48 ;

#line 585 "../../src/dcl.c"
error ( (char *)"Ir forM%n", (struct ea *)( ( ((& _au0__V48 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V48 )))) )
#line 585 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} break ;
}
}

#line 592 "../../src/dcl.c"
lll :
#line 593 "../../src/dcl.c"
switch (_au3_t -> _node_base ){ 
#line 594 "../../src/dcl.c"
case 158 : 
#line 595 "../../src/dcl.c"
if (_au3_init ){ 
#line 596 "../../src/dcl.c"
if (_au1_nn -> _name_n_scope == 136 )break ;
_au3_init = _expr_typ ( _au3_init , _au0_tbl ) ;
if ((_au0_this -> _name_n_sto == 31 )&& (_expr_lval ( _au3_init , (unsigned char )0 ) == 0 ))
#line 599 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V49 ;

#line 599 "../../src/dcl.c"
error ( (char *)"Ir for staticR%n not an lvalue", (struct ea *)( ( ((& _au0__V49 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V49 )))) )
#line 599 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
#line 601 "../../src/dcl.c"
_au1_nn -> _expr__O4.__C4_n_initializer = (_au0_this -> _expr__O4.__C4_n_initializer = ref_init ( ((struct ptr *)_au3_t ), _au3_init , _au0_tbl ) );
_name_assign ( _au1_nn ) ;
}
else { 
#line 605 "../../src/dcl.c"
switch (_au1_nn -> _name_n_scope ){ 
#line 606 "../../src/dcl.c"
default : 
#line 607 "../../src/dcl.c"
if (_au0_this -> _name_n_sto == 14 )break ;
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V50 ;

#line 608 "../../src/dcl.c"
error ( (char *)"unIdR%n", (struct ea *)( ( ((& _au0__V50 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V50 )))) )
#line 608 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 136 : 
#line 610 "../../src/dcl.c"
break ;
case 25 : 
#line 612 "../../src/dcl.c"
case 0 : 
#line 613 "../../src/dcl.c"
if (_au0_this -> _name_n_sto == 31 ){ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V51 ;

#line 613 "../../src/dcl.c"
error ( (char *)"a staticM%n cannot be aR", (struct ea *)( ( ((& _au0__V51 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V51 )))) )
#line 613 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} break ;
} }
}
break ;
case 119 : 
#line 619 "../../src/dcl.c"
{ Pname _au5_cn ;
Pclass _au5_cl ;
Pname _au5_ctor ;
Pname _au5_dtor ;

#line 619 "../../src/dcl.c"
_au5_cn = (((struct basetype *)_au3_t ))-> _basetype_b_name ;
_au5_cl = (((struct classdef *)_au5_cn -> _expr__O2.__C2_tp ));
_au5_ctor = ( _table_look ( _au5_cl -> _classdef_memtbl , "_ctor", (unsigned char )0 ) ) ;
_au5_dtor = ( _table_look ( _au5_cl -> _classdef_memtbl , "_dtor", (unsigned char )0 ) ) ;

#line 624 "../../src/dcl.c"
if (_au5_dtor ){ 
#line 625 "../../src/dcl.c"
Pstmt _au6_dls ;
switch (_au1_nn -> _name_n_scope ){ 
#line 627 "../../src/dcl.c"
case 14 : 
#line 628 "../../src/dcl.c"
if (_au0_this -> _name_n_sto == 14 )break ;
case 31 : 
#line 630 "../../src/dcl.c"
{ Ptable _au8_otbl ;

#line 630 "../../src/dcl.c"
_au8_otbl = _au0_tbl ;

#line 634 "../../src/dcl.c"
if (std_tbl == 0 )std_tbl = (struct table *)_table__ctor ( (struct table *)0 , (short )8 , gtbl , (struct name *)0 ) ;
_au0_tbl = std_tbl ;
if (_au3_vec_seen ){ 
#line 637 "../../src/dcl.c"
int _au9_esz ;
Pexpr _au9_noe ;
Pexpr _au9_sz ;
Pexpr _au9_arg ;

#line 641 "../../src/dcl.c"
struct call *_au0__Xthis__ctor_call ;

#line 641 "../../src/dcl.c"
struct estmt *_au0__Xthis__ctor_estmt ;

#line 641 "../../src/dcl.c"
struct ival *_au0__Xthis__ctor_ival ;

#line 641 "../../src/dcl.c"
int _au1__Xii__ctor_ival ;

#line 637 "../../src/dcl.c"
_au9_esz = _type_tsizeof ( (struct type *)_au5_cl ) ;
_au9_noe = (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), ( (_au1__Xii__ctor_ival = (_type_tsizeof ( _au1_nn -> _expr__O2.__C2_tp ) / _au9_esz )), ( (
#line 638 "../../src/dcl.c"
(_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ival ), (unsigned char )150 , (struct expr *)0 , (struct expr *)0 )
#line 638 "../../src/dcl.c"
)) , ( (_au0__Xthis__ctor_ival -> _expr__O3.__C3_i1 = _au1__Xii__ctor_ival ), ((_au0__Xthis__ctor_ival ))) ) ) ) ;
_au9_sz = (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), ( ( (_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ival ),
#line 639 "../../src/dcl.c"
(unsigned char )150 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ival -> _expr__O3.__C3_i1 = _au9_esz ), ((_au0__Xthis__ctor_ival )))
#line 639 "../../src/dcl.c"
) ) ;
_au9_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , (struct expr *)_au5_dtor , zero ) ;
_expr_lval ( (struct expr *)_au5_dtor , (unsigned char )112 ) ;
_au9_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au9_sz , _au9_arg ) ;
_au9_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au9_noe , _au9_arg ) ;
_au9_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , (struct expr *)_au1_nn , _au9_arg ) ;
_au9_arg = (struct expr *)( (_au0__Xthis__ctor_call = 0 ), ( ( (_au0__Xthis__ctor_call = 0 ), (_au0__Xthis__ctor_call = (struct call *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_call ),
#line 645 "../../src/dcl.c"
(unsigned char )109 , ((struct expr *)vec_del_fct ), _au9_arg ) )) , ((_au0__Xthis__ctor_call ))) ) ;
_au9_arg -> _node_base = 146 ;
_au9_arg -> _expr__O5.__C5_fct_name = vec_del_fct ;
_au9_arg -> _expr__O2.__C2_tp = (struct type *)any_type ;
_au6_dls = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
#line 649 "../../src/dcl.c"
((unsigned char )72 ), _au1_nn -> _name_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O8.__C8_e = _au9_arg ), ((_au0__Xthis__ctor_estmt )))
#line 649 "../../src/dcl.c"
) ) ;
}
else { 
#line 652 "../../src/dcl.c"
Pref _au9_r ;
Pexpr _au9_ee ;
Pcall _au9_dl ;

#line 655 "../../src/dcl.c"
struct estmt *_au0__Xthis__ctor_estmt ;

#line 655 "../../src/dcl.c"
struct ref *_au0__Xthis__ctor_ref ;

#line 655 "../../src/dcl.c"
struct call *_au0__Xthis__ctor_call ;

#line 652 "../../src/dcl.c"
_au9_r = (struct ref *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
#line 652 "../../src/dcl.c"
((unsigned char )45 ), ((struct expr *)_au1_nn ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O5.__C5_mem = _au5_dtor ), ((_au0__Xthis__ctor_ref )))
#line 652 "../../src/dcl.c"
) ) ;
_au9_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , zero , (struct expr *)0 ) ;
_au9_dl = (struct call *)( (_au0__Xthis__ctor_call = 0 ), ( ( (_au0__Xthis__ctor_call = 0 ), (_au0__Xthis__ctor_call = (struct call *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_call ),
#line 654 "../../src/dcl.c"
(unsigned char )109 , ((struct expr *)_au9_r ), _au9_ee ) )) , ((_au0__Xthis__ctor_call ))) ) ;
_au6_dls = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
#line 655 "../../src/dcl.c"
((unsigned char )72 ), _au1_nn -> _name_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O8.__C8_e = ((struct expr *)_au9_dl )),
#line 655 "../../src/dcl.c"
((_au0__Xthis__ctor_estmt ))) ) ) ;
_au9_dl -> _node_base = 146 ;
_au9_dl -> _expr__O5.__C5_fct_name = _au5_dtor ;
_au9_dl -> _expr__O2.__C2_tp = (struct type *)any_type ;
}

#line 661 "../../src/dcl.c"
if (st_dlist )_au6_dls -> _stmt_s_list = st_dlist ;
st_dlist = _au6_dls ;
_au0_tbl = _au8_otbl ;
}
}
}
if (_au5_ctor ){ 
#line 668 "../../src/dcl.c"
Pexpr _au6_oo ;

#line 668 "../../src/dcl.c"
_au6_oo = (struct expr *)_au1_nn ;
{ int _au6_vi ;

#line 669 "../../src/dcl.c"
_au6_vi = _au3_vec_seen ;

#line 669 "../../src/dcl.c"
for(;_au6_vi ;_au6_vi -- ) _au6_oo = _expr_contents ( _au6_oo ) ;
{ int _au6_sti ;

#line 670 "../../src/dcl.c"
_au6_sti = 0 ;

#line 672 "../../src/dcl.c"
switch (_au1_nn -> _name_n_scope ){ 
#line 673 "../../src/dcl.c"
case 14 : 
#line 674 "../../src/dcl.c"
if ((_au3_init == 0 )&& (_au0_this -> _name_n_sto == 14 ))goto ggg ;
case 31 : 
#line 676 "../../src/dcl.c"
_au6_sti = 1 ;
if (_au0_tbl != gtbl ){ 
#line 680 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V52 ;

#line 680 "../../src/dcl.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"local static%n ofCWK", (struct ea *)( ( ((& _au0__V52 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((&
#line 680 "../../src/dcl.c"
_au0__V52 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
default : 
#line 683 "../../src/dcl.c"
if (_au3_vec_seen && _au3_init ){ 
#line 684 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V53 ;

#line 684 "../../src/dcl.c"
error ( (char *)"Ir forCO%n\[\]", (struct ea *)( ( ((& _au0__V53 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V53 )))) )
#line 684 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _expr__O4.__C4_n_initializer = (_au3_init = 0 );
} }
break ;
case 136 : 
#line 701 "../../src/dcl.c"
case 25 : 
#line 702 "../../src/dcl.c"
case 0 : 
#line 703 "../../src/dcl.c"
goto ggg ;
}
const_save = 1 ;
_name_assign ( _au1_nn ) ;

#line 708 "../../src/dcl.c"
{ Ptable _au6_otbl ;

#line 756 "../../src/dcl.c"
Pname _au6_c ;

#line 757 "../../src/dcl.c"
struct texpr *_au0__Xthis__ctor_texpr ;

#line 708 "../../src/dcl.c"
_au6_otbl = _au0_tbl ;
if (_au6_sti ){ 
#line 712 "../../src/dcl.c"
if (sti_tbl == 0 )sti_tbl = (struct table *)_table__ctor ( (struct table *)0 , (short )8 , gtbl , (struct name *)0 )
#line 712 "../../src/dcl.c"
;
_au0_tbl = sti_tbl ;
if (_au0_this -> _name_n_sto == 14 )_au1_nn -> _name_n_sto = (_au0_this -> _name_n_sto = 0 );
}

#line 717 "../../src/dcl.c"
if (_au3_init ){ 
#line 718 "../../src/dcl.c"
if (_au3_init -> _node_base == 157 ){ 
#line 720 "../../src/dcl.c"
switch (_au3_init -> _expr__O5.__C5_tp2 -> _node_base ){ 
#line 721 "../../src/dcl.c"
case 6 : 
#line 722 "../../src/dcl.c"
if ((((struct
#line 722 "../../src/dcl.c"
classdef *)_au3_init -> _expr__O5.__C5_tp2 ))!= _au5_cl )goto inin ;
break ;
default : 
#line 725 "../../src/dcl.c"
{ Pname _au9_n2 ;

#line 725 "../../src/dcl.c"
_au9_n2 = _type_is_cl_obj ( _au3_init -> _expr__O5.__C5_tp2 ) ;
if ((_au9_n2 == 0 )|| ((((struct classdef *)_au9_n2 -> _expr__O2.__C2_tp ))!= _au5_cl ))goto inin ;
}
}

#line 728 "../../src/dcl.c"
_au3_init -> _expr__O4.__C4_e2 = _au6_oo ;
_au3_init = _expr_typ ( _au3_init , _au0_tbl ) ;
if (_au3_init -> _node_base == 147 )
#line 731 "../../src/dcl.c"
switch (_au3_init -> _expr__O5.__C5_tp2 -> _node_base ){ 
#line 732 "../../src/dcl.c"
case 6 : 
#line 733 "../../src/dcl.c"
if ((((struct classdef *)_au3_init -> _expr__O5.__C5_tp2 ))!= _au5_cl )goto
#line 733 "../../src/dcl.c"
inin ;
break ;
default : 
#line 736 "../../src/dcl.c"
{ Pname _au9_n2 ;

#line 736 "../../src/dcl.c"
_au9_n2 = _type_is_cl_obj ( _au3_init -> _expr__O5.__C5_tp2 ) ;
if ((_au9_n2 == 0 )|| ((((struct classdef *)_au9_n2 -> _expr__O2.__C2_tp ))!= _au5_cl ))goto inin ;
}
}
}
else 
#line 740 "../../src/dcl.c"
{ 
#line 741 "../../src/dcl.c"
inin :
#line 743 "../../src/dcl.c"
_au3_init = _expr_typ ( _au3_init , _au0_tbl ) ;
if ((_au3_init -> _node_base == 147 )&& (_type_check ( _au1_nn -> _expr__O2.__C2_tp , _au3_init -> _expr__O2.__C2_tp , (unsigned char )70 ) == 0 ))
#line 745 "../../src/dcl.c"
(replace_temp (
#line 745 "../../src/dcl.c"
_au3_init , _expr_address ( (struct expr *)_au1_nn ) ) );
else 
#line 747 "../../src/dcl.c"
_au3_init = class_init ( (struct expr *)_au1_nn , _au1_nn -> _expr__O2.__C2_tp , _au3_init , _au0_tbl ) ;
}
}
else 
#line 751 "../../src/dcl.c"
{ 
#line 752 "../../src/dcl.c"
_au3_init = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor (
#line 752 "../../src/dcl.c"
((struct expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )157 ), ((struct expr *)0 ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O5.__C5_tp2 =
#line 752 "../../src/dcl.c"
((struct type *)_au5_cl )), ((_au0__Xthis__ctor_texpr ))) ) ) ;
_au3_init -> _expr__O4.__C4_e2 = _au6_oo ;
_au3_init = _expr_typ ( _au3_init , _au0_tbl ) ;
}
;
if (_au3_vec_seen ){ 
#line 758 "../../src/dcl.c"
_au6_c = _classdef_has_ictor ( _au5_cl ) ;
if (_au6_c == 0 )
#line 760 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V54 ;

#line 760 "../../src/dcl.c"
error ( (char *)"vector ofC%n that does not have aK taking noAs", (struct ea *)( ( ((& _au0__V54 )-> _ea__O1.__C1_p = ((char *)_au5_cn )), (((& _au0__V54 )))) )
#line 760 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if ((((struct fct *)_au6_c -> _expr__O2.__C2_tp ))-> _fct_nargs )
#line 762 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V55 ;

#line 762 "../../src/dcl.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"defaultAs forK for vector ofC%n", (struct ea *)( ( ((& _au0__V55 )-> _ea__O1.__C1_p = ((char *)_au5_cn )), (((&
#line 762 "../../src/dcl.c"
_au0__V55 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }

#line 765 "../../src/dcl.c"
if (_au6_sti ){ 
#line 766 "../../src/dcl.c"
if (_au3_vec_seen ){ 
#line 767 "../../src/dcl.c"
int _au8_esz ;
Pexpr _au8_noe ;
Pexpr _au8_sz ;
Pexpr _au8_arg ;

#line 771 "../../src/dcl.c"
struct call *_au0__Xthis__ctor_call ;

#line 771 "../../src/dcl.c"
struct ival *_au0__Xthis__ctor_ival ;

#line 771 "../../src/dcl.c"
int _au1__Xii__ctor_ival ;

#line 767 "../../src/dcl.c"
_au8_esz = _type_tsizeof ( (struct type *)_au5_cl ) ;
_au8_noe = (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), ( (_au1__Xii__ctor_ival = (_type_tsizeof ( _au1_nn -> _expr__O2.__C2_tp ) / _au8_esz )), ( (
#line 768 "../../src/dcl.c"
(_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ival ), (unsigned char )150 , (struct expr *)0 , (struct expr *)0 )
#line 768 "../../src/dcl.c"
)) , ( (_au0__Xthis__ctor_ival -> _expr__O3.__C3_i1 = _au1__Xii__ctor_ival ), ((_au0__Xthis__ctor_ival ))) ) ) ) ;
_au8_sz = (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), ( ( (_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ival ),
#line 769 "../../src/dcl.c"
(unsigned char )150 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ival -> _expr__O3.__C3_i1 = _au8_esz ), ((_au0__Xthis__ctor_ival )))
#line 769 "../../src/dcl.c"
) ) ;
_au8_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , (struct expr *)_au6_c , (struct expr *)0 ) ;
_expr_lval ( (struct expr *)_au6_c , (unsigned char )112 ) ;
_au8_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au8_sz , _au8_arg ) ;
_au8_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au8_noe , _au8_arg ) ;
_au8_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , (struct expr *)_au1_nn , _au8_arg ) ;
_au3_init = (struct expr *)( (_au0__Xthis__ctor_call = 0 ), ( ( (_au0__Xthis__ctor_call = 0 ), (_au0__Xthis__ctor_call = (struct call *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_call ),
#line 775 "../../src/dcl.c"
(unsigned char )109 , ((struct expr *)vec_new_fct ), _au8_arg ) )) , ((_au0__Xthis__ctor_call ))) ) ;
_au3_init -> _node_base = 146 ;
_au3_init -> _expr__O5.__C5_fct_name = vec_new_fct ;
_au3_init -> _expr__O2.__C2_tp = (struct type *)any_type ;
}
else { 
#line 782 "../../src/dcl.c"
switch (_au3_init -> _node_base ){ 
#line 783 "../../src/dcl.c"
case 111 : 
#line 784 "../../src/dcl.c"
if (_au3_init -> _expr__O3.__C3_e1 -> _node_base == 146 ){ 
#line 785 "../../src/dcl.c"
Pname _au10_fn ;

#line 785 "../../src/dcl.c"
_au10_fn = _au3_init -> _expr__O3.__C3_e1 -> _expr__O5.__C5_fct_name ;
if ((_au10_fn == 0 )|| (_au10_fn -> _name_n_oper != 161 ))goto as ;
_au3_init = _au3_init -> _expr__O3.__C3_e1 ;
break ;
}
goto as ;
case 70 : 
#line 792 "../../src/dcl.c"
if (_au3_init -> _expr__O3.__C3_e1 == (struct expr *)_au1_nn )break ;
as :
#line 794 "../../src/dcl.c"
default : 
#line 795 "../../src/dcl.c"
_au3_init = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au1_nn , _au3_init ) ;
#line 795 "../../src/dcl.c"
}
}

#line 798 "../../src/dcl.c"
{ Pstmt _au7_ist ;

#line 800 "../../src/dcl.c"
static Pstmt _static_itail = 0 ;

#line 801 "../../src/dcl.c"
struct estmt *_au0__Xthis__ctor_estmt ;

#line 798 "../../src/dcl.c"
_au7_ist = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
#line 798 "../../src/dcl.c"
((unsigned char )72 ), _au1_nn -> _name_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O8.__C8_e = _au3_init ), ((_au0__Xthis__ctor_estmt )))
#line 798 "../../src/dcl.c"
) ) ;

#line 801 "../../src/dcl.c"
if (st_ilist == 0 )
#line 802 "../../src/dcl.c"
st_ilist = _au7_ist ;
else 
#line 804 "../../src/dcl.c"
_static_itail -> _stmt_s_list = _au7_ist ;
_static_itail = _au7_ist ;
_au3_init = 0 ;
}
}

#line 808 "../../src/dcl.c"
_au1_nn -> _expr__O4.__C4_n_initializer = (_au0_this -> _expr__O4.__C4_n_initializer = _au3_init );
const_save = _au3_const_old ;
_au0_tbl = _au6_otbl ;
}
}
}
}
else 
#line 812 "../../src/dcl.c"
if (_au3_init == 0 )
#line 813 "../../src/dcl.c"
goto str ;
else if ((( (((unsigned char )((_au5_cl -> _classdef_csu == 6 )? (((unsigned int )0 )): (((unsigned int )_au5_cl ->
#line 814 "../../src/dcl.c"
_classdef_csu )))))) && (_au5_cl -> _classdef_csu != 36 ))&& (_au5_cl -> _classdef_csu != 167 ))
#line 816 "../../src/dcl.c"
{ 
#line 818 "../../src/dcl.c"
_au3_init = _expr_typ ( _au3_init , _au0_tbl ) ;
if ((_type_check ( _au1_nn -> _expr__O2.__C2_tp , _au3_init -> _expr__O2.__C2_tp , (unsigned char )70 ) == 0 )&& (_au3_init -> _node_base == 147 ))
#line 821 "../../src/dcl.c"
(replace_temp (
#line 821 "../../src/dcl.c"
_au3_init , _expr_address ( (struct expr *)_au1_nn ) ) );
else 
#line 823 "../../src/dcl.c"
goto str ;
}
else if (_au3_init -> _node_base == 124 ){ 
#line 826 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V56 ;

#line 826 "../../src/dcl.c"
error ( (char *)"cannotI%nWIrL", (struct ea *)( ( ((& _au0__V56 )-> _ea__O1.__C1_p = ((char *)_au1_nn )), (((& _au0__V56 )))) )
#line 826 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else { 
#line 831 "../../src/dcl.c"
_au3_init = _expr_typ ( _au3_init , _au0_tbl ) ;
if (_type_check ( _au1_nn -> _expr__O2.__C2_tp , _au3_init -> _expr__O2.__C2_tp , (unsigned char )70 ) == 0 ){ 
#line 833 "../../src/dcl.c"
if (_au3_init -> _node_base ==
#line 833 "../../src/dcl.c"
147 )
#line 834 "../../src/dcl.c"
(replace_temp ( _au3_init , _expr_address ( (struct expr *)_au1_nn ) ) );
else 
#line 836 "../../src/dcl.c"
goto str ;
}
else 
#line 839 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V57 ;

#line 1001 "../../src/dcl.c"
struct ea _au0__V58 ;

#line 1001 "../../src/dcl.c"
struct ea _au0__V59 ;

#line 839 "../../src/dcl.c"
error ( (char *)"cannotI%n:%k %s has noK", (struct ea *)( ( ((& _au0__V57 )-> _ea__O1.__C1_p = ((char *)_au1_nn )), (((& _au0__V57 )))) )
#line 839 "../../src/dcl.c"
, (struct ea *)( ( ((& _au0__V58 )-> _ea__O1.__C1_i = ((int )_au5_cl -> _classdef_csu )), (((& _au0__V58 )))) ) ,
#line 839 "../../src/dcl.c"
(struct ea *)( ( ((& _au0__V59 )-> _ea__O1.__C1_p = ((char *)_au5_cl -> _classdef_string )), (((& _au0__V59 )))) ) , (struct
#line 839 "../../src/dcl.c"
ea *)ea0 ) ;
} }
break ;
}
case 110 : 
#line 844 "../../src/dcl.c"
_au3_t = (((struct vec *)_au3_t ))-> _pvtyp_typ ;
_au3_vec_seen ++ ;
goto lll ;
case 97 : 
#line 848 "../../src/dcl.c"
if ((_au3_init == 0 )&& (((struct basetype *)_au3_t ))-> _basetype_b_const ){ 
#line 849 "../../src/dcl.c"
switch (_au0_this -> _name_n_scope ){ 
#line 850 "../../src/dcl.c"
case 136 : 
#line 851 "../../src/dcl.c"
case
#line 851 "../../src/dcl.c"
0 : 
#line 852 "../../src/dcl.c"
case 25 : 
#line 853 "../../src/dcl.c"
break ;
default : 
#line 855 "../../src/dcl.c"
if ((_au0_this -> _name_n_sto != 14 )&& (_type_is_cl_obj ( _au3_t ) == 0 )){ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V60 ;

#line 855 "../../src/dcl.c"
error ( (char *)"unId const%n", (struct ea *)( ( ((& _au0__V60 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V60 )))) )
#line 855 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
_au3_t = (((struct basetype *)_au3_t ))-> _basetype_b_name -> _expr__O2.__C2_tp ;
goto lll ;
default : 
#line 861 "../../src/dcl.c"
str :
#line 863 "../../src/dcl.c"
if (_au3_init == 0 ){ 
#line 864 "../../src/dcl.c"
switch (_au0_this -> _name_n_scope ){ 
#line 865 "../../src/dcl.c"
case 136 : 
#line 866 "../../src/dcl.c"
case 0 : 
#line 867 "../../src/dcl.c"
case 25 :
#line 867 "../../src/dcl.c"

#line 868 "../../src/dcl.c"
break ;
default : 
#line 870 "../../src/dcl.c"
if ((_au0_this -> _name_n_sto != 14 )&& _type_tconst ( _au3_t ) ){ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V61 ;

#line 870 "../../src/dcl.c"
error ( (char *)"unId const%n", (struct ea *)( ( ((& _au0__V61 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V61 )))) )
#line 870 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }

#line 873 "../../src/dcl.c"
break ;
}

#line 878 "../../src/dcl.c"
const_save = ((const_save || (_au0_this -> _name_n_scope == 136 ))|| (_type_tconst ( _au3_t ) && (vec_const == 0 )));
_au1_nn -> _expr__O4.__C4_n_initializer = (_au0_this -> _expr__O4.__C4_n_initializer = (_au3_init = _expr_typ ( _au3_init , _au0_tbl ) ));
if (const_save )_au3_init -> _node_permanent = 1 ;
_name_assign ( _au1_nn ) ;
const_save = _au3_const_old ;

#line 884 "../../src/dcl.c"
switch (_au3_init -> _node_base ){ 
#line 885 "../../src/dcl.c"
case 124 : 
#line 886 "../../src/dcl.c"
new_list ( _au3_init ) ;
list_check ( _au1_nn , _au1_nn -> _expr__O2.__C2_tp , (struct expr *)0 ) ;
if (next_elem ( ) )error ( (char *)"IrL too long", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
#line 888 "../../src/dcl.c"
;
break ;
case 81 : 
#line 891 "../../src/dcl.c"
if (_au1_nn -> _expr__O2.__C2_tp -> _node_base == 110 ){ 
#line 892 "../../src/dcl.c"
Pvec _au6_v ;

#line 892 "../../src/dcl.c"
_au6_v = (((struct vec *)_au1_nn -> _expr__O2.__C2_tp ));
if (_au6_v -> _pvtyp_typ -> _node_base == 5 ){ 
#line 895 "../../src/dcl.c"
int _au7_sz ;
int _au7_isz ;

#line 895 "../../src/dcl.c"
_au7_sz = _au6_v -> _vec_size ;
_au7_isz = (((struct vec *)_au3_init -> _expr__O2.__C2_tp ))-> _vec_size ;
if (_au7_sz == 0 )
#line 898 "../../src/dcl.c"
_au6_v -> _vec_size = _au7_isz ;
else if (_au7_sz < _au7_isz )
#line 900 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V62 ;

#line 1001 "../../src/dcl.c"
struct ea _au0__V63 ;

#line 1001 "../../src/dcl.c"
struct ea _au0__V64 ;

#line 900 "../../src/dcl.c"
error ( (char *)"Ir too long (%d characters) for%n[%d]", (struct ea *)( ( ((& _au0__V62 )-> _ea__O1.__C1_i = _au7_isz ), (((& _au0__V62 )))) ) ,
#line 900 "../../src/dcl.c"
(struct ea *)( ( ((& _au0__V63 )-> _ea__O1.__C1_p = ((char *)_au1_nn )), (((& _au0__V63 )))) ) , (struct ea *)(
#line 900 "../../src/dcl.c"
( ((& _au0__V64 )-> _ea__O1.__C1_i = _au7_sz ), (((& _au0__V64 )))) ) , (struct ea *)ea0 ) ;
} break ;
}
}
default : 
#line 905 "../../src/dcl.c"
{ Ptype _au6_nt ;
int _au6_ntc ;

#line 905 "../../src/dcl.c"
_au6_nt = _au1_nn -> _expr__O2.__C2_tp ;
_au6_ntc = (((struct basetype *)_au6_nt ))-> _basetype_b_const ;

#line 908 "../../src/dcl.c"
if (_au3_vec_seen ){ 
#line 909 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V65 ;

#line 909 "../../src/dcl.c"
error ( (char *)"badIr for vector%n", (struct ea *)( ( ((& _au0__V65 )-> _ea__O1.__C1_p = ((char *)_au1_nn )), (((& _au0__V65 )))) )
#line 909 "../../src/dcl.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
} }
tlx :
#line 913 "../../src/dcl.c"
switch (_au6_nt -> _node_base ){ 
#line 914 "../../src/dcl.c"
case 97 : 
#line 915 "../../src/dcl.c"
_au6_nt = (((struct basetype *)_au6_nt ))-> _basetype_b_name -> _expr__O2.__C2_tp ;
_au6_ntc |= (((struct basetype *)_au6_nt ))-> _basetype_b_const ;
goto tlx ;
case 21 : 
#line 919 "../../src/dcl.c"
case 5 : 
#line 920 "../../src/dcl.c"
case 29 : 
#line 921 "../../src/dcl.c"
if ((_au3_init -> _node_base == 82 )&& (_au3_init -> _expr__O2.__C2_tp == (struct type *)long_type ))
#line 922 "../../src/dcl.c"
{
#line 922 "../../src/dcl.c"

#line 1001 "../../src/dcl.c"
struct ea _au0__V66 ;

#line 1001 "../../src/dcl.c"
struct ea _au0__V67 ;

#line 922 "../../src/dcl.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"longIr constant for%k%n", (struct ea *)( ( ((& _au0__V66 )-> _ea__O1.__C1_i = ((int )_au1_nn -> _expr__O2.__C2_tp ->
#line 922 "../../src/dcl.c"
_node_base )), (((& _au0__V66 )))) ) , (struct ea *)( ( ((& _au0__V67 )-> _ea__O1.__C1_p = ((char *)_au1_nn )), (((&
#line 922 "../../src/dcl.c"
_au0__V67 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} case 22 : 
#line 924 "../../src/dcl.c"
if (((((struct basetype *)_au6_nt ))-> _basetype_b_unsigned && (_au3_init -> _node_base == 107 ))&& (_au3_init -> _expr__O4.__C4_e2 -> _node_base == 82 ))
#line 927 "../../src/dcl.c"
{
#line 927 "../../src/dcl.c"

#line 1001 "../../src/dcl.c"
struct ea _au0__V68 ;

#line 927 "../../src/dcl.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"negativeIr for unsigned%n", (struct ea *)( ( ((& _au0__V68 )-> _ea__O1.__C1_p = ((char *)_au1_nn )), (((&
#line 927 "../../src/dcl.c"
_au0__V68 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au6_ntc && (_au0_scope != 136 )){ 
#line 929 "../../src/dcl.c"
int _au8_i ;
Neval = 0 ;
_au8_i = _expr_eval ( _au3_init ) ;
if (Neval == 0 ){ 
#line 933 "../../src/dcl.c"
if (_au3_init && (_au3_init -> _node_permanent == 0 ))_expr_del ( _au3_init ) ;
_au1_nn -> _name_n_evaluated = (_au0_this -> _name_n_evaluated = 1 );
_au1_nn -> _name_n_val = (_au0_this -> _name_n_val = _au8_i );
_au1_nn -> _expr__O4.__C4_n_initializer = (_au0_this -> _expr__O4.__C4_n_initializer = 0 );
}
}
break ;
case 125 : 
#line 941 "../../src/dcl.c"
_au0_this -> _expr__O4.__C4_n_initializer = (_au3_init = ptr_init ( ((struct ptr *)_au6_nt ), _au3_init , _au0_tbl ) );
}

#line 944 "../../src/dcl.c"
{ Pexpr _au7_x ;

#line 944 "../../src/dcl.c"
_au7_x = try_to_coerce ( _au6_nt , _au3_init , "initializer", _au0_tbl ) ;
if (_au7_x ){ 
#line 946 "../../src/dcl.c"
_au0_this -> _expr__O4.__C4_n_initializer = _au7_x ;
goto stgg ;
}
}

#line 951 "../../src/dcl.c"
if (_type_check ( _au6_nt , _au3_init -> _expr__O2.__C2_tp , (unsigned char )70 ) )
#line 952 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V69 ;

#line 1001 "../../src/dcl.c"
struct ea _au0__V70 ;

#line 1001 "../../src/dcl.c"
struct ea _au0__V71 ;

#line 952 "../../src/dcl.c"
error ( (char *)"badIrT%t for%n (%tX)", (struct ea *)( ( ((& _au0__V69 )-> _ea__O1.__C1_p = ((char *)_au3_init -> _expr__O2.__C2_tp )), (((& _au0__V69 ))))
#line 952 "../../src/dcl.c"
) , (struct ea *)( ( ((& _au0__V70 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V70 )))) ) ,
#line 952 "../../src/dcl.c"
(struct ea *)( ( ((& _au0__V71 )-> _ea__O1.__C1_p = ((char *)_au1_nn -> _expr__O2.__C2_tp )), (((& _au0__V71 )))) ) , (struct
#line 952 "../../src/dcl.c"
ea *)ea0 ) ;
} else { 
#line 954 "../../src/dcl.c"
stgg :
#line 955 "../../src/dcl.c"
if (_au3_init && (_au0_this -> _name_n_stclass == 31 )){ 
#line 958 "../../src/dcl.c"
switch (_au3_init -> _node_base ){ 
#line 959 "../../src/dcl.c"
case 85 : 
#line 960 "../../src/dcl.c"
if
#line 960 "../../src/dcl.c"
(_type_tconst ( _au3_init -> _expr__O2.__C2_tp ) == 0 ){ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V72 ;

#line 1001 "../../src/dcl.c"
struct ea _au0__V73 ;

#line 960 "../../src/dcl.c"
error ( (char *)"V%n used inIr for%n", (struct ea *)( ( ((& _au0__V72 )-> _ea__O1.__C1_p = ((char *)_au3_init )), (((& _au0__V72 )))) )
#line 960 "../../src/dcl.c"
, (struct ea *)( ( ((& _au0__V73 )-> _ea__O1.__C1_p = ((char *)_au1_nn )), (((& _au0__V73 )))) ) , (struct
#line 960 "../../src/dcl.c"
ea *)ea0 , (struct ea *)ea0 ) ;
} break ;
case 111 : 
#line 963 "../../src/dcl.c"
case 45 : 
#line 964 "../../src/dcl.c"
case 44 : 
#line 965 "../../src/dcl.c"
case 109 : 
#line 966 "../../src/dcl.c"
case 146 : 
#line 967 "../../src/dcl.c"
{ 
#line 1001 "../../src/dcl.c"
struct ea _au0__V74 ;

#line 1001 "../../src/dcl.c"
struct ea _au0__V75 ;

#line 967 "../../src/dcl.c"
error ( (char *)"%k inIr of static%n", (struct ea *)( ( ((& _au0__V74 )-> _ea__O1.__C1_i = ((int )_au3_init -> _node_base )), (((& _au0__V74 ))))
#line 967 "../../src/dcl.c"
) , (struct ea *)( ( ((& _au0__V75 )-> _ea__O1.__C1_p = ((char *)_au1_nn )), (((& _au0__V75 )))) ) ,
#line 967 "../../src/dcl.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
}
}
}
}
}
}

#line 977 "../../src/dcl.c"
ggg :
#line 978 "../../src/dcl.c"
_au1_nn -> _node_permanent = 1 ;
switch (_au0_this -> _name_n_scope ){ 
#line 980 "../../src/dcl.c"
case 108 : 
#line 981 "../../src/dcl.c"
_au1_nn -> _expr__O4.__C4_n_initializer = _au0_this -> _expr__O4.__C4_n_initializer ;
break ;
default : 
#line 984 "../../src/dcl.c"
{ 
#line 985 "../../src/dcl.c"
Ptype _au3_t ;

#line 985 "../../src/dcl.c"
_au3_t = _au1_nn -> _expr__O2.__C2_tp ;

#line 987 "../../src/dcl.c"
px :
#line 988 "../../src/dcl.c"
_au3_t -> _node_permanent = 1 ;
switch (_au3_t -> _node_base ){ 
#line 990 "../../src/dcl.c"
case 125 : 
#line 991 "../../src/dcl.c"
case 158 : 
#line 992 "../../src/dcl.c"
case 110 : _au3_t = (((struct ptr *)_au3_t ))-> _pvtyp_typ ;

#line 992 "../../src/dcl.c"
goto px ;
case 97 : _au3_t = (((struct basetype *)_au3_t ))-> _basetype_b_name -> _expr__O2.__C2_tp ;

#line 993 "../../src/dcl.c"
goto px ;
case 108 : _au3_t = (((struct fct *)_au3_t ))-> _fct_returns ;

#line 994 "../../src/dcl.c"
goto px ;
}
}
}

#line 999 "../../src/dcl.c"
Cdcl = _au1_odcl ;
return _au1_nn ;
}
;

/* the end */
