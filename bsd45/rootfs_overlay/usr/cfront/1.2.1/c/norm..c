#line 1 "../../src/norm.c"

/* <<cfront 1.2.1 2/16/87>> */
/* < ../../src/norm.c */
char *_new(); char _delete(); char *_vec_new(); char _vec_delete();

#line 1 "../../src/norm.c"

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

#line 23 "../../src/norm.c"
extern char syn_init ();
extern char syn_init ()
#line 25 "../../src/norm.c"
{ 
#line 26 "../../src/norm.c"
any_type = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )141 , (struct name *)0 ) ;
#line 26 "../../src/norm.c"

#line 27 "../../src/norm.c"
any_type -> _node_permanent = 1 ;
dummy = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )144 , (struct expr *)0 , (struct expr *)0 ) ;
dummy -> _node_permanent = 1 ;
dummy -> _expr__O2.__C2_tp = (struct type *)any_type ;
zero = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )86 , (struct expr *)0 , (struct expr *)0 ) ;
zero -> _node_permanent = 1 ;
}
;
int stcount = 0 ;

#line 37 "../../src/norm.c"
extern char *make_name (_au0_c )TOK _au0_c ;
{ 
#line 39 "../../src/norm.c"
char *_au1_s ;

#line 45 "../../src/norm.c"
int _au1_count ;
int _au1_i ;

#line 39 "../../src/norm.c"
_au1_s = (((char *)_new ( (long )((sizeof (char ))* 8 )) ));

#line 41 "../../src/norm.c"
if (3100 <= (++ stcount ))errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"too many generatedNs", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ,
#line 41 "../../src/norm.c"
(struct ea *)ea0 ) ;

#line 43 "../../src/norm.c"
(_au1_s [0 ])= '_' ;
(_au1_s [1 ])= _au0_c ;
_au1_count = stcount ;

#line 45 "../../src/norm.c"
_au1_i = 2 ;

#line 47 "../../src/norm.c"
if (10000 <= _au1_count ){ 
#line 48 "../../src/norm.c"
(_au1_s [_au1_i ++ ])= ('0' + (_au1_count / 10000 ));
_au1_count %= 10000 ;
}
if (1000 <= _au1_count ){ 
#line 52 "../../src/norm.c"
(_au1_s [_au1_i ++ ])= ('0' + (_au1_count / 1000 ));
_au1_count %= 1000 ;
}
else if (2 < _au1_i )(_au1_s [_au1_i ++ ])= '0' ;

#line 57 "../../src/norm.c"
if (100 <= _au1_count ){ 
#line 58 "../../src/norm.c"
(_au1_s [_au1_i ++ ])= ('0' + (_au1_count / 100 ));
_au1_count %= 100 ;
}
else if (2 < _au1_i )(_au1_s [_au1_i ++ ])= '0' ;

#line 63 "../../src/norm.c"
if (10 <= _au1_count ){ 
#line 64 "../../src/norm.c"
(_au1_s [_au1_i ++ ])= ('0' + (_au1_count / 10 ));
_au1_count %= 10 ;
}
else if (2 < _au1_i )(_au1_s [_au1_i ++ ])= '0' ;

#line 69 "../../src/norm.c"
(_au1_s [_au1_i ++ ])= ('0' + _au1_count );
(_au1_s [_au1_i ])= 0 ;

#line 72 "../../src/norm.c"
return _au1_s ;
}
;
Pbase _basetype_type_adj (_au0_this , _au0_t )
#line 361 "../../src/cfront.h"
struct basetype *_au0_this ;

#line 75 "../../src/norm.c"
TOK _au0_t ;
{ 
#line 77 "../../src/norm.c"
switch (_au0_this -> _node_base ){ 
#line 78 "../../src/norm.c"
case 119 : 
#line 79 "../../src/norm.c"
case 121 : 
#line 80 "../../src/norm.c"
{ Pbase _au3_bt ;

#line 80 "../../src/norm.c"
_au3_bt = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )0 , (struct name *)0 ) ;
(*_au3_bt )= (*_au0_this );
if (_au0_this && (_au0_this -> _node_permanent == 0 ))_type_del ( (struct type *)_au0_this ) ;
_au0_this = _au3_bt ;
}
}

#line 87 "../../src/norm.c"
if (_au0_this -> _basetype_b_xname ){ 
#line 88 "../../src/norm.c"
if (_au0_this -> _node_base )
#line 89 "../../src/norm.c"
{ 
#line 134 "../../src/norm.c"
struct ea _au0__V10 ;

#line 134 "../../src/norm.c"
struct ea _au0__V11 ;

#line 89 "../../src/norm.c"
error ( (char *)"badBT:%n%k", (struct ea *)( ( ((& _au0__V10 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_xname )), (((& _au0__V10 ))))
#line 89 "../../src/norm.c"
) , (struct ea *)( ( ((& _au0__V11 )-> _ea__O1.__C1_i = ((int )_au0_t )), (((& _au0__V11 )))) ) ,
#line 89 "../../src/norm.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
#line 91 "../../src/norm.c"
_au0_this -> _node_base = 97 ;
_au0_this -> _basetype_b_name = _au0_this -> _basetype_b_xname ;
}
_au0_this -> _basetype_b_xname = 0 ;
}

#line 97 "../../src/norm.c"
switch (_au0_t ){ 
#line 98 "../../src/norm.c"
case 35 : _au0_this -> _basetype_b_typedef = 1 ;

#line 98 "../../src/norm.c"
break ;
case 75 : _au0_this -> _basetype_b_inline = 1 ;

#line 99 "../../src/norm.c"
break ;
case 77 : _au0_this -> _basetype_b_virtual = 1 ;

#line 100 "../../src/norm.c"
break ;
case 26 : _au0_this -> _basetype_b_const = 1 ;

#line 101 "../../src/norm.c"
break ;
case 37 : _au0_this -> _basetype_b_unsigned = 1 ;

#line 102 "../../src/norm.c"
break ;
case 29 : _au0_this -> _basetype_b_short = 1 ;

#line 103 "../../src/norm.c"
break ;
case 22 : _au0_this -> _basetype_b_long = 1 ;

#line 104 "../../src/norm.c"
break ;
case 18 : 
#line 106 "../../src/norm.c"
case 76 : 
#line 107 "../../src/norm.c"
case 14 : 
#line 108 "../../src/norm.c"
case 31 : 
#line 109 "../../src/norm.c"
case 2 : 
#line 110 "../../src/norm.c"
case 27 : 
#line 111 "../../src/norm.c"
if (_au0_this ->
#line 111 "../../src/norm.c"
_basetype_b_sto )
#line 112 "../../src/norm.c"
{ 
#line 134 "../../src/norm.c"
struct ea _au0__V12 ;

#line 134 "../../src/norm.c"
struct ea _au0__V13 ;

#line 112 "../../src/norm.c"
error ( (char *)"badBT:%k%k", (struct ea *)( ( ((& _au0__V12 )-> _ea__O1.__C1_i = ((int )_au0_this -> _basetype_b_sto )), (((& _au0__V12 ))))
#line 112 "../../src/norm.c"
) , (struct ea *)( ( ((& _au0__V13 )-> _ea__O1.__C1_i = ((int )_au0_t )), (((& _au0__V13 )))) ) ,
#line 112 "../../src/norm.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
#line 114 "../../src/norm.c"
_au0_this -> _basetype_b_sto = _au0_t ;
break ;
case 38 : 
#line 117 "../../src/norm.c"
case 5 : 
#line 118 "../../src/norm.c"
case 21 : 
#line 119 "../../src/norm.c"
case 15 : 
#line 120 "../../src/norm.c"
case 11 : 
#line 121 "../../src/norm.c"
if (_au0_this -> _node_base )
#line 122 "../../src/norm.c"
{ 
#line 134 "../../src/norm.c"
struct
#line 134 "../../src/norm.c"
ea _au0__V14 ;

#line 134 "../../src/norm.c"
struct ea _au0__V15 ;

#line 122 "../../src/norm.c"
error ( (char *)"badBT:%k%k", (struct ea *)( ( ((& _au0__V14 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )), (((& _au0__V14 ))))
#line 122 "../../src/norm.c"
) , (struct ea *)( ( ((& _au0__V15 )-> _ea__O1.__C1_i = ((int )_au0_t )), (((& _au0__V15 )))) ) ,
#line 122 "../../src/norm.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
#line 124 "../../src/norm.c"
_au0_this -> _node_base = _au0_t ;
break ;
case 171 : 
#line 127 "../../src/norm.c"
case 170 : 
#line 128 "../../src/norm.c"
{ 
#line 134 "../../src/norm.c"
struct ea _au0__V16 ;

#line 128 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"\"%k\" not implemented (ignored)", (struct ea *)( ( ((& _au0__V16 )-> _ea__O1.__C1_i = ((int )_au0_t )), (((&
#line 128 "../../src/norm.c"
_au0__V16 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
default : 
#line 131 "../../src/norm.c"
{ 
#line 134 "../../src/norm.c"
struct ea _au0__V17 ;

#line 131 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"BT::type_adj(%k)", (struct ea *)( ( ((& _au0__V17 )-> _ea__O1.__C1_i = ((int )_au0_t )), (((&
#line 131 "../../src/norm.c"
_au0__V17 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} } }
return _au0_this ;
}
;
Pbase _basetype_name_adj (_au0_this , _au0_n )
#line 361 "../../src/cfront.h"
struct basetype *_au0_this ;

#line 136 "../../src/norm.c"
Pname _au0_n ;
{ 
#line 138 "../../src/norm.c"
if (_au0_this -> _basetype_b_xname ){ 
#line 139 "../../src/norm.c"
if (_au0_this -> _node_base )
#line 140 "../../src/norm.c"
{ 
#line 149 "../../src/norm.c"
struct ea _au0__V18 ;

#line 149 "../../src/norm.c"
struct ea _au0__V19 ;

#line 140 "../../src/norm.c"
error ( (char *)"badBT:%n%n", (struct ea *)( ( ((& _au0__V18 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_xname )), (((& _au0__V18 ))))
#line 140 "../../src/norm.c"
) , (struct ea *)( ( ((& _au0__V19 )-> _ea__O1.__C1_p = ((char *)_au0_n )), (((& _au0__V19 )))) ) ,
#line 140 "../../src/norm.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
#line 142 "../../src/norm.c"
_au0_this -> _node_base = 97 ;
_au0_this -> _basetype_b_name = _au0_this -> _basetype_b_xname ;
}
_au0_this -> _basetype_b_xname = 0 ;
}
_au0_this -> _basetype_b_xname = _au0_n ;
return _au0_this ;
}
;
Pbase _basetype_base_adj (_au0_this , _au0_b )
#line 361 "../../src/cfront.h"
struct basetype *_au0_this ;

#line 151 "../../src/norm.c"
Pbase _au0_b ;
{ 
#line 153 "../../src/norm.c"
Pname _au1_bn ;

#line 153 "../../src/norm.c"
_au1_bn = _au0_b -> _basetype_b_name ;

#line 155 "../../src/norm.c"
switch (_au0_this -> _node_base ){ 
#line 156 "../../src/norm.c"
case 119 : 
#line 157 "../../src/norm.c"
case 121 : 
#line 158 "../../src/norm.c"
{ 
#line 174 "../../src/norm.c"
struct ea _au0__V20 ;

#line 174 "../../src/norm.c"
struct ea _au0__V21 ;

#line 158 "../../src/norm.c"
error ( (char *)"NX after%k%n", (struct ea *)( ( ((& _au0__V20 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )), (((& _au0__V20 ))))
#line 158 "../../src/norm.c"
) , (struct ea *)( ( ((& _au0__V21 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_name )), (((& _au0__V21 )))) )
#line 158 "../../src/norm.c"
, (struct ea *)ea0 , (struct ea *)ea0 ) ;
return _au0_this ;
} }

#line 162 "../../src/norm.c"
if (_au0_this -> _node_base ){ 
#line 163 "../../src/norm.c"
if (_au0_this -> _basetype_b_name )
#line 164 "../../src/norm.c"
{ 
#line 174 "../../src/norm.c"
struct ea _au0__V22 ;

#line 174 "../../src/norm.c"
struct ea _au0__V23 ;

#line 174 "../../src/norm.c"
struct ea _au0__V24 ;

#line 174 "../../src/norm.c"
struct ea _au0__V25 ;

#line 164 "../../src/norm.c"
error ( (char *)"badBT:%k%n%k%n", (struct ea *)( ( ((& _au0__V22 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )), (((& _au0__V22 ))))
#line 164 "../../src/norm.c"
) , (struct ea *)( ( ((& _au0__V23 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_name )), (((& _au0__V23 )))) )
#line 164 "../../src/norm.c"
, (struct ea *)( ( ((& _au0__V24 )-> _ea__O1.__C1_i = ((int )_au0_b -> _node_base )), (((& _au0__V24 )))) ) ,
#line 164 "../../src/norm.c"
(struct ea *)( ( ((& _au0__V25 )-> _ea__O1.__C1_p = ((char *)_au1_bn )), (((& _au0__V25 )))) ) ) ;
} else 
#line 166 "../../src/norm.c"
{ 
#line 174 "../../src/norm.c"
struct ea _au0__V26 ;

#line 174 "../../src/norm.c"
struct ea _au0__V27 ;

#line 174 "../../src/norm.c"
struct ea _au0__V28 ;

#line 166 "../../src/norm.c"
error ( (char *)"badBT:%k%k%n", (struct ea *)( ( ((& _au0__V26 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )), (((& _au0__V26 ))))
#line 166 "../../src/norm.c"
) , (struct ea *)( ( ((& _au0__V27 )-> _ea__O1.__C1_i = ((int )_au0_b -> _node_base )), (((& _au0__V27 )))) )
#line 166 "../../src/norm.c"
, (struct ea *)( ( ((& _au0__V28 )-> _ea__O1.__C1_p = ((char *)_au1_bn )), (((& _au0__V28 )))) ) , (struct
#line 166 "../../src/norm.c"
ea *)ea0 ) ;
} }
else { 
#line 169 "../../src/norm.c"
_au0_this -> _node_base = _au0_b -> _node_base ;
_au0_this -> _basetype_b_name = _au1_bn ;
_au0_this -> _basetype_b_table = _au0_b -> _basetype_b_table ;
}
return _au0_this ;
}
;
Pbase _basetype_check (_au0_this , _au0_n )
#line 361 "../../src/cfront.h"
struct basetype *_au0_this ;

#line 176 "../../src/norm.c"
Pname _au0_n ;

#line 182 "../../src/norm.c"
{ 
#line 183 "../../src/norm.c"
_au0_this -> _basetype_b_inline = 0 ;
_au0_this -> _basetype_b_virtual = 0 ;

#line 186 "../../src/norm.c"
if (_au0_this -> _basetype_b_xname && (_au0_n -> _expr__O2.__C2_tp || _au0_n -> _expr__O3.__C3_string )){ 
#line 187 "../../src/norm.c"
if (_au0_this -> _node_base )
#line 188 "../../src/norm.c"
{ 
#line 309 "../../src/norm.c"
struct ea _au0__V29 ;

#line 309 "../../src/norm.c"
struct ea _au0__V30 ;

#line 188 "../../src/norm.c"
error ( (char *)"badBT:%k%n", (struct ea *)( ( ((& _au0__V29 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )), (((& _au0__V29 ))))
#line 188 "../../src/norm.c"
) , (struct ea *)( ( ((& _au0__V30 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_xname )), (((& _au0__V30 )))) )
#line 188 "../../src/norm.c"
, (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
#line 190 "../../src/norm.c"
_au0_this -> _node_base = 97 ;
_au0_this -> _basetype_b_name = _au0_this -> _basetype_b_xname ;
}
_au0_this -> _basetype_b_xname = 0 ;
}

#line 196 "../../src/norm.c"
if (_au0_this -> _basetype_b_xname ){ 
#line 197 "../../src/norm.c"
if (_au0_n -> _expr__O3.__C3_string )
#line 198 "../../src/norm.c"
{ 
#line 309 "../../src/norm.c"
struct ea _au0__V31 ;

#line 309 "../../src/norm.c"
struct ea _au0__V32 ;

#line 198 "../../src/norm.c"
error ( (char *)"twoNs inD:%n%n", (struct ea *)( ( ((& _au0__V31 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_xname )), (((& _au0__V31 ))))
#line 198 "../../src/norm.c"
) , (struct ea *)( ( ((& _au0__V32 )-> _ea__O1.__C1_p = ((char *)_au0_n )), (((& _au0__V32 )))) ) ,
#line 198 "../../src/norm.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
#line 200 "../../src/norm.c"
_au0_n -> _expr__O3.__C3_string = _au0_this -> _basetype_b_xname -> _expr__O3.__C3_string ;
_name_hide ( _au0_this -> _basetype_b_xname ) ;
}
_au0_this -> _basetype_b_xname = 0 ;
}

#line 206 "../../src/norm.c"
if (((((ccl == 0 )&& _au0_n )&& (_au0_n -> _name_n_oper == 123 ))&& (_au0_n -> _name__O6.__C6_n_qualifier == 0 ))&& _au0_n -> _expr__O3.__C3_string )
#line 210 "../../src/norm.c"
{ 
#line 211 "../../src/norm.c"
Pname _au2_nx ;

#line 211 "../../src/norm.c"
_au2_nx = _table_look ( ktbl , _au0_n -> _expr__O3.__C3_string , (unsigned char )0 ) ;
if (_au2_nx )_name_hide ( _au2_nx ) ;
}

#line 215 "../../src/norm.c"
switch (_au0_this -> _node_base ){ 
#line 216 "../../src/norm.c"
case 0 : 
#line 217 "../../src/norm.c"
_au0_this -> _node_base = 21 ;
break ;
case 121 : 
#line 220 "../../src/norm.c"
case 119 : 
#line 221 "../../src/norm.c"
if (_au0_this -> _basetype_b_name -> _node_base == 123 )
#line 222 "../../src/norm.c"
{ 
#line 309 "../../src/norm.c"
struct ea _au0__V33 ;

#line 309 "../../src/norm.c"
struct ea _au0__V34 ;

#line 222 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"TN%n inCO %d", (struct ea *)( ( ((& _au0__V33 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_name )),
#line 222 "../../src/norm.c"
(((& _au0__V33 )))) ) , (struct ea *)( ( ((& _au0__V34 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V34 ))))
#line 222 "../../src/norm.c"
) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }

#line 225 "../../src/norm.c"
if (_au0_this -> _basetype_b_long || _au0_this -> _basetype_b_short ){ 
#line 226 "../../src/norm.c"
TOK _au2_sl ;

#line 226 "../../src/norm.c"
_au2_sl = (_au0_this -> _basetype_b_short ? 29 : 22 );
if (_au0_this -> _basetype_b_long && _au0_this -> _basetype_b_short ){ 
#line 309 "../../src/norm.c"
struct ea _au0__V35 ;

#line 309 "../../src/norm.c"
struct ea _au0__V36 ;

#line 227 "../../src/norm.c"
error ( (char *)"badBT:long short%k%n", (struct ea *)( ( ((& _au0__V35 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )), (((& _au0__V35 ))))
#line 227 "../../src/norm.c"
) , (struct ea *)( ( ((& _au0__V36 )-> _ea__O1.__C1_p = ((char *)_au0_n )), (((& _au0__V36 )))) ) ,
#line 227 "../../src/norm.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_this -> _node_base != 21 )
#line 229 "../../src/norm.c"
{ 
#line 309 "../../src/norm.c"
struct ea _au0__V37 ;

#line 309 "../../src/norm.c"
struct ea _au0__V38 ;

#line 309 "../../src/norm.c"
struct ea _au0__V39 ;

#line 229 "../../src/norm.c"
error ( (char *)"badBT:%k%k%n", (struct ea *)( ( ((& _au0__V37 )-> _ea__O1.__C1_i = ((int )_au2_sl )), (((& _au0__V37 )))) )
#line 229 "../../src/norm.c"
, (struct ea *)( ( ((& _au0__V38 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )), (((& _au0__V38 )))) ) ,
#line 229 "../../src/norm.c"
(struct ea *)( ( ((& _au0__V39 )-> _ea__O1.__C1_p = ((char *)_au0_n )), (((& _au0__V39 )))) ) , (struct ea *)ea0 )
#line 229 "../../src/norm.c"
;
} else 
#line 231 "../../src/norm.c"
_au0_this -> _node_base = _au2_sl ;
_au0_this -> _basetype_b_short = (_au0_this -> _basetype_b_long = 0 );
}

#line 235 "../../src/norm.c"
if (_au0_this -> _basetype_b_typedef && _au0_this -> _basetype_b_sto ){ 
#line 309 "../../src/norm.c"
struct ea _au0__V40 ;

#line 309 "../../src/norm.c"
struct ea _au0__V41 ;

#line 235 "../../src/norm.c"
error ( (char *)"badBT:Tdef%k%n", (struct ea *)( ( ((& _au0__V40 )-> _ea__O1.__C1_i = ((int )_au0_this -> _basetype_b_sto )), (((& _au0__V40 ))))
#line 235 "../../src/norm.c"
) , (struct ea *)( ( ((& _au0__V41 )-> _ea__O1.__C1_p = ((char *)_au0_n )), (((& _au0__V41 )))) ) ,
#line 235 "../../src/norm.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au0_this -> _basetype_b_typedef = (_au0_this -> _basetype_b_sto = 0 );

#line 238 "../../src/norm.c"
if (Pfctvec_type == 0 )return _au0_this ;

#line 240 "../../src/norm.c"
if (_au0_this -> _basetype_b_const ){ 
#line 241 "../../src/norm.c"
if (_au0_this -> _basetype_b_unsigned ){ 
#line 242 "../../src/norm.c"
switch (_au0_this -> _node_base ){ 
#line 243 "../../src/norm.c"
default : 
#line 244 "../../src/norm.c"
{ 
#line 309 "../../src/norm.c"
struct ea _au0__V42 ;
#line 309 "../../src/norm.c"
struct ea _au0__V43 ;

#line 244 "../../src/norm.c"
error ( (char *)"badBT: unsigned const %k%n", (struct ea *)( ( ((& _au0__V42 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )), (((& _au0__V42 ))))
#line 244 "../../src/norm.c"
) , (struct ea *)( ( ((& _au0__V43 )-> _ea__O1.__C1_p = ((char *)_au0_n )), (((& _au0__V43 )))) ) ,
#line 244 "../../src/norm.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _basetype_b_unsigned = 0 ;
case 22 : 
#line 247 "../../src/norm.c"
case 29 : 
#line 248 "../../src/norm.c"
case 21 : 
#line 249 "../../src/norm.c"
case 5 : 
#line 250 "../../src/norm.c"
return _au0_this ;
} }
}
return _au0_this ;
}
else if (_au0_this -> _basetype_b_unsigned ){ 
#line 256 "../../src/norm.c"
switch (_au0_this -> _node_base ){ 
#line 257 "../../src/norm.c"
case 22 : 
#line 258 "../../src/norm.c"
_delete ( (char *)_au0_this ) ;
return ulong_type ;
case 29 : 
#line 261 "../../src/norm.c"
_delete ( (char *)_au0_this ) ;
return ushort_type ;
case 21 : 
#line 264 "../../src/norm.c"
_delete ( (char *)_au0_this ) ;
return uint_type ;
case 5 : 
#line 267 "../../src/norm.c"
_delete ( (char *)_au0_this ) ;
return uchar_type ;
default : 
#line 270 "../../src/norm.c"
{ 
#line 309 "../../src/norm.c"
struct ea _au0__V44 ;

#line 309 "../../src/norm.c"
struct ea _au0__V45 ;

#line 270 "../../src/norm.c"
error ( (char *)"badBT: unsigned%k%n", (struct ea *)( ( ((& _au0__V44 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )), (((& _au0__V44 ))))
#line 270 "../../src/norm.c"
) , (struct ea *)( ( ((& _au0__V45 )-> _ea__O1.__C1_p = ((char *)_au0_n )), (((& _au0__V45 )))) ) ,
#line 270 "../../src/norm.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _basetype_b_unsigned = 0 ;
return _au0_this ;
} }
}
else { 
#line 276 "../../src/norm.c"
switch (_au0_this -> _node_base ){ 
#line 277 "../../src/norm.c"
case 22 : 
#line 278 "../../src/norm.c"
_delete ( (char *)_au0_this ) ;
return long_type ;
case 29 : 
#line 281 "../../src/norm.c"
_delete ( (char *)_au0_this ) ;
return short_type ;
case 21 : 
#line 284 "../../src/norm.c"
if (_au0_this != int_type )_delete ( (char *)_au0_this ) ;
return int_type ;
case 5 : 
#line 287 "../../src/norm.c"
_delete ( (char *)_au0_this ) ;
return char_type ;
case 38 : 
#line 290 "../../src/norm.c"
_delete ( (char *)_au0_this ) ;
return void_type ;
case 97 : 
#line 295 "../../src/norm.c"
if (_au0_this -> _basetype_b_name -> _name__O6.__C6_n_qualifier ){ 
#line 296 "../../src/norm.c"
Pbase _au4_rv ;

#line 296 "../../src/norm.c"
_au4_rv = (((struct basetype *)_au0_this -> _basetype_b_name -> _name__O6.__C6_n_qualifier ));
_delete ( (char *)_au0_this ) ;
return _au4_rv ;
}
else { 
#line 301 "../../src/norm.c"
_au0_this -> _node_permanent = 1 ;
_au0_this -> _basetype_b_name -> _name__O6.__C6_n_qualifier = (((struct name *)_au0_this ));
return _au0_this ;
}
default : 
#line 306 "../../src/norm.c"
return _au0_this ;
}
}
}
;
Pname _basetype_aggr (_au0_this )
#line 361 "../../src/cfront.h"
struct basetype *_au0_this ;

#line 326 "../../src/norm.c"
{ 
#line 327 "../../src/norm.c"
Pname _au1_n ;

#line 329 "../../src/norm.c"
if (_au0_this -> _basetype_b_xname ){ 
#line 330 "../../src/norm.c"
if (_au0_this -> _node_base ){ 
#line 331 "../../src/norm.c"
Pname _au3_n ;

#line 331 "../../src/norm.c"
_au3_n = (struct name *)_name__ctor ( (struct name *)0 , _au0_this -> _basetype_b_xname -> _expr__O3.__C3_string ) ;
_name_hide ( _au0_this -> _basetype_b_xname ) ;
_au0_this -> _basetype_b_xname = 0 ;
return _name_normalize ( _au3_n , _au0_this , (struct block *)0 , (char )0 ) ;
}
else { 
#line 337 "../../src/norm.c"
_au0_this -> _node_base = 97 ;
_au0_this -> _basetype_b_name = _au0_this -> _basetype_b_xname ;
_au0_this -> _basetype_b_xname = 0 ;
}
}

#line 343 "../../src/norm.c"
switch (_au0_this -> _node_base ){ 
#line 344 "../../src/norm.c"
case 119 : 
#line 345 "../../src/norm.c"
{ Pclass _au3_cl ;
char *_au3_s ;

#line 345 "../../src/norm.c"
_au3_cl = (((struct classdef *)_au0_this -> _basetype_b_name -> _expr__O2.__C2_tp ));
_au3_s = _au3_cl -> _classdef_string ;

#line 348 "../../src/norm.c"
if (_au0_this -> _basetype_b_name -> _node_base == 123 ){ 
#line 407 "../../src/norm.c"
struct ea _au0__V46 ;

#line 348 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"TN%n inCO", (struct ea *)( ( ((& _au0__V46 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_name )),
#line 348 "../../src/norm.c"
(((& _au0__V46 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_this -> _basetype_b_const ){ 
#line 407 "../../src/norm.c"
struct ea _au0__V47 ;

#line 407 "../../src/norm.c"
struct ea _au0__V48 ;

#line 349 "../../src/norm.c"
error ( (char *)"const%k%n", (struct ea *)( ( ((& _au0__V47 )-> _ea__O1.__C1_i = ((int )_au3_cl -> _classdef_csu )), (((& _au0__V47 ))))
#line 349 "../../src/norm.c"
) , (struct ea *)( ( ((& _au0__V48 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_name )), (((& _au0__V48 )))) )
#line 349 "../../src/norm.c"
, (struct ea *)ea0 , (struct ea *)ea0 ) ;
} 
#line 351 "../../src/norm.c"
if (_au3_cl -> _classdef_c_body == 2 ){ 
#line 352 "../../src/norm.c"
if (((_au3_s [0 ])== '_' )&& ((_au3_s [1 ])== 'C' )){ 
#line 353 "../../src/norm.c"
char *_au5_ss ;
Pname _au5_obj ;

#line 353 "../../src/norm.c"
_au5_ss = (((char *)_new ( (long )((sizeof (char ))* 8 )) ));
_au5_obj = (struct name *)_name__ctor ( (struct name *)0 , _au5_ss ) ;
strcpy ( _au5_ss , (char *)_au3_s ) ;
if (_au3_cl -> _classdef_csu == 36 ){ 
#line 357 "../../src/norm.c"
(_au5_ss [1 ])= 'O' ;
_au3_cl -> _classdef_csu = 167 ;
return _name_normalize ( _au5_obj , _au0_this , (struct block *)0 , (char )0 ) ;
}
{ 
#line 407 "../../src/norm.c"
struct ea _au0__V49 ;

#line 361 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"un-usable%k ignored", (struct ea *)( ( ((& _au0__V49 )-> _ea__O1.__C1_i = ((int )_au3_cl -> _classdef_csu )),
#line 361 "../../src/norm.c"
(((& _au0__V49 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
_au3_cl -> _classdef_c_body = 1 ;
return _au0_this -> _basetype_b_name ;
}
else { 
#line 367 "../../src/norm.c"
if (_au0_this -> _basetype_b_sto == 18 )goto frr ;
return (struct name *)0 ;
}
}

#line 372 "../../src/norm.c"
case 121 : 
#line 373 "../../src/norm.c"
{ Penum _au3_en ;

#line 373 "../../src/norm.c"
_au3_en = (((struct enumdef *)_au0_this -> _basetype_b_name -> _expr__O2.__C2_tp ));

#line 375 "../../src/norm.c"
if (_au0_this -> _basetype_b_name -> _node_base == 123 ){ 
#line 407 "../../src/norm.c"
struct ea _au0__V50 ;

#line 375 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"TN%n in enumO", (struct ea *)( ( ((& _au0__V50 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_name )),
#line 375 "../../src/norm.c"
(((& _au0__V50 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_this -> _basetype_b_const ){ 
#line 407 "../../src/norm.c"
struct ea _au0__V51 ;

#line 376 "../../src/norm.c"
error ( (char *)"const enum%n", (struct ea *)( ( ((& _au0__V51 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_name )), (((& _au0__V51 ))))
#line 376 "../../src/norm.c"
) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au3_en -> _enumdef_e_body == 2 ){ 
#line 378 "../../src/norm.c"
_au3_en -> _enumdef_e_body = 1 ;
return _au0_this -> _basetype_b_name ;
}
else { 
#line 382 "../../src/norm.c"
if (_au0_this -> _basetype_b_sto == 18 )goto frr ;
return (struct name *)0 ;
}
}

#line 387 "../../src/norm.c"
default : 
#line 388 "../../src/norm.c"
if (_au0_this -> _basetype_b_typedef )errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"illegalTdef ignored", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 388 "../../src/norm.c"
ea *)ea0 , (struct ea *)ea0 ) ;

#line 390 "../../src/norm.c"
if (_au0_this -> _basetype_b_sto == 18 ){ 
#line 391 "../../src/norm.c"
frr :
#line 392 "../../src/norm.c"
{ Pname _au3_fr ;

#line 392 "../../src/norm.c"
_au3_fr = _table_look ( ktbl , _au0_this -> _basetype_b_name -> _expr__O3.__C3_string , (unsigned char )0 ) ;
if (_au3_fr == 0 ){ 
#line 407 "../../src/norm.c"
struct ea _au0__V52 ;

#line 393 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"cannot find friend%n", (struct ea *)( ( ((& _au0__V52 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_name )),
#line 393 "../../src/norm.c"
(((& _au0__V52 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_n = (struct name *)_name__ctor ( (struct name *)0 , _au0_this -> _basetype_b_name -> _expr__O3.__C3_string ) ;
_au1_n -> _name_n_sto = 18 ;
_au1_n -> _expr__O2.__C2_tp = _au3_fr -> _expr__O2.__C2_tp ;
return _au1_n ;
}
}
else 
#line 399 "../../src/norm.c"
{ 
#line 400 "../../src/norm.c"
_au1_n = (struct name *)_name__ctor ( (struct name *)0 , make_name ( (unsigned char )'D' ) ) ;
_au1_n -> _expr__O2.__C2_tp = (struct type *)_au0_this ;

#line 403 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"NX inDL", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 403 "../../src/norm.c"

#line 404 "../../src/norm.c"
return _au1_n ;
}
}
}
;
char _name_hide (_au0_this )
#line 606 "../../src/cfront.h"
struct name *_au0_this ;

#line 413 "../../src/norm.c"
{ 
#line 413 "../../src/norm.c"
struct name_list *_au0__Xthis__ctor_name_list ;

#line 415 "../../src/norm.c"
if (_au0_this -> _node_base != 123 )return ;
if (_au0_this -> _node_n_key == 0 ){ 
#line 418 "../../src/norm.c"
if (_au0_this -> _name_lex_level == bl_level ){ 
#line 419 "../../src/norm.c"
if (_au0_this -> _expr__O2.__C2_tp -> _node_base != 119 ){ 
#line 424 "../../src/norm.c"
struct
#line 424 "../../src/norm.c"
ea _au0__V53 ;

#line 419 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%n redefined", (struct ea *)( ( ((& _au0__V53 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((&
#line 419 "../../src/norm.c"
_au0__V53 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
modified_tn = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list))) ),
#line 421 "../../src/norm.c"
( (_au0__Xthis__ctor_name_list -> _name_list_f = _au0_this ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = modified_tn ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
_au0_this -> _node_n_key = 159 ;
}
}
;
Pname Ntncheck ;

#line 428 "../../src/norm.c"
extern char set_scope (_au0_tn )Pname _au0_tn ;

#line 432 "../../src/norm.c"
{ 
#line 433 "../../src/norm.c"
Plist _au1_l ;
Pname _au1_n ;
int _au1_i ;

#line 439 "../../src/norm.c"
Pbase _au1_b ;

#line 444 "../../src/norm.c"
Pclass _au1_cl ;

#line 445 "../../src/norm.c"
struct name_list *_au0__Xthis__ctor_name_list ;

#line 433 "../../src/norm.c"
_au1_l = 0 ;
_au1_n = 0 ;
_au1_i = 1 ;

#line 437 "../../src/norm.c"
if (_au0_tn -> _node_base != 123 )
#line 438 "../../src/norm.c"
{ 
#line 460 "../../src/norm.c"
struct ea _au0__V54 ;

#line 460 "../../src/norm.c"
struct ea _au0__V55 ;

#line 438 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"set_scope: not aTN %d %d", (struct ea *)( ( ((& _au0__V54 )-> _ea__O1.__C1_p = ((char *)_au0_tn )), (((&
#line 438 "../../src/norm.c"
_au0__V54 )))) ) , (struct ea *)( ( ((& _au0__V55 )-> _ea__O1.__C1_i = ((int )_au0_tn -> _node_base )), (((& _au0__V55 ))))
#line 438 "../../src/norm.c"
) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_b = (((struct basetype *)_au0_tn -> _expr__O2.__C2_tp ));

#line 441 "../../src/norm.c"
if (_au1_b -> _basetype_b_name -> _expr__O2.__C2_tp -> _node_base != 6 )
#line 442 "../../src/norm.c"
{ 
#line 460 "../../src/norm.c"
struct ea _au0__V56 ;

#line 460 "../../src/norm.c"
struct ea _au0__V57 ;

#line 442 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"T of%n not aC (%k)", (struct ea *)( ( ((& _au0__V56 )-> _ea__O1.__C1_p = ((char *)_au0_tn )), (((&
#line 442 "../../src/norm.c"
_au0__V56 )))) ) , (struct ea *)( ( ((& _au0__V57 )-> _ea__O1.__C1_i = ((int )_au1_b -> _basetype_b_name -> _expr__O2.__C2_tp -> _node_base )),
#line 442 "../../src/norm.c"
(((& _au0__V57 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} 
#line 444 "../../src/norm.c"
_au1_cl = (((struct classdef *)_au1_b -> _basetype_b_name -> _expr__O2.__C2_tp ));
if ((! Ntncheck )|| strcmp ( (char *)_au0_tn -> _expr__O3.__C3_string , (char *)Ntncheck -> _expr__O3.__C3_string ) ){ 
#line 446 "../../src/norm.c"
{ Pname _au2_nn ;

#line 447 "../../src/norm.c"
struct name_list *_au0__Xthis__ctor_name_list ;

#line 446 "../../src/norm.c"
_au2_nn = _table_get_mem ( _au1_cl -> _classdef_memtbl , _au1_i ) ;

#line 446 "../../src/norm.c"
for(;_au2_nn ;_au2_nn = _table_get_mem ( _au1_cl -> _classdef_memtbl , ++ _au1_i ) ) 
#line 448 "../../src/norm.c"
if (_au1_n = _table_look ( ktbl , _au2_nn -> _expr__O3.__C3_string , (unsigned
#line 448 "../../src/norm.c"
char )0 ) )
#line 449 "../../src/norm.c"
_au1_l = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list)))
#line 449 "../../src/norm.c"
), ( (_au0__Xthis__ctor_name_list -> _name_list_f = _au1_n ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = _au1_l ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
#line 449 "../../src/norm.c"

#line 450 "../../src/norm.c"
_au1_cl -> _classdef_tn_list = _au1_l ;
Ntncheck = _au0_tn ;
}
}
for(_au1_l = _au1_cl -> _classdef_tn_list ;_au1_l ;_au1_l = _au1_l -> _name_list_l ) { 
#line 455 "../../src/norm.c"
_au1_n = _au1_l -> _name_list_f ;
_au1_n -> _node_n_key = (_au1_n -> _name_lex_level ? 0: 159 );

#line 458 "../../src/norm.c"
modified_tn = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list))) ), (
#line 458 "../../src/norm.c"
(_au0__Xthis__ctor_name_list -> _name_list_f = _au1_n ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = modified_tn ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
}
}
;
extern char restore ()
#line 463 "../../src/norm.c"
{ 
#line 464 "../../src/norm.c"
Plist _au1_l ;

#line 464 "../../src/norm.c"
for(_au1_l = modified_tn ;_au1_l ;_au1_l = _au1_l -> _name_list_l ) { 
#line 465 "../../src/norm.c"
Pname _au2_n ;

#line 465 "../../src/norm.c"
_au2_n = _au1_l -> _name_list_f ;
_au2_n -> _node_n_key = ((_au2_n -> _name_lex_level <= bl_level )? 0: 159 );
}
}
;

#line 471 "../../src/norm.c"
extern Pbase start_cl (_au0_t , _au0_c , _au0_b )TOK _au0_t ;

#line 471 "../../src/norm.c"
Pname _au0_c ;

#line 471 "../../src/norm.c"
Pname _au0_b ;
{ 
#line 475 "../../src/norm.c"
Pname _au1_n ;

#line 477 "../../src/norm.c"
Pbase _au1_bt ;

#line 482 "../../src/norm.c"
Pclass _au1_occl ;

#line 473 "../../src/norm.c"
if (_au0_c == 0 )_au0_c = (struct name *)_name__ctor ( (struct name *)0 , make_name ( (unsigned char )'C' ) ) ;

#line 475 "../../src/norm.c"
_au1_n = _name_tname ( _au0_c , _au0_t ) ;
_au1_n -> _name_where = curloc ;
_au1_bt = (((struct basetype *)_au1_n -> _expr__O2.__C2_tp ));
if (_au1_bt -> _node_base != 119 ){ 
#line 479 "../../src/norm.c"
{ 
#line 496 "../../src/norm.c"
struct ea _au0__V58 ;

#line 496 "../../src/norm.c"
struct ea _au0__V59 ;

#line 479 "../../src/norm.c"
error ( (char *)"twoDs of%n:%t andC", (struct ea *)( ( ((& _au0__V58 )-> _ea__O1.__C1_p = ((char *)_au1_n )), (((& _au0__V58 )))) )
#line 479 "../../src/norm.c"
, (struct ea *)( ( ((& _au0__V59 )-> _ea__O1.__C1_p = ((char *)_au1_bt )), (((& _au0__V59 )))) ) , (struct
#line 479 "../../src/norm.c"
ea *)ea0 , (struct ea *)ea0 ) ;
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"can't recover from previous errors", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 480 "../../src/norm.c"
} }

#line 482 "../../src/norm.c"
_au1_occl = ccl ;
ccl = (((struct classdef *)_au1_bt -> _basetype_b_name -> _expr__O2.__C2_tp ));
if (ccl -> _type_defined ){ 
#line 485 "../../src/norm.c"
error ( (char *)"C%n defined twice", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
#line 485 "../../src/norm.c"
;
ccl -> _type_defined |= 010 ;
}
ccl -> _type_defined |= 04 ;
if (ccl -> _classdef_in_class = _au1_occl )_au1_occl -> _classdef_tn_list = modified_tn ;
modified_tn = 0 ;
Ntncheck = 0 ;
ccl -> _classdef_string = _au1_n -> _expr__O3.__C3_string ;
ccl -> _classdef_csu = _au0_t ;
if (_au0_b )ccl -> _classdef_clbase = _name_tname ( _au0_b , _au0_t ) ;
return _au1_bt ;
}
;
extern char end_cl ()
#line 499 "../../src/norm.c"
{ 
#line 500 "../../src/norm.c"
Pclass _au1_occl ;
Plist _au1_ol ;

#line 500 "../../src/norm.c"
_au1_occl = ccl -> _classdef_in_class ;
_au1_ol = (_au1_occl ? _au1_occl -> _classdef_tn_list : (((struct name_list *)0 )));
ccl -> _classdef_c_body = 2 ;

#line 504 "../../src/norm.c"
if (modified_tn ){ 
#line 505 "../../src/norm.c"
Plist _au2_local ;
Plist _au2_l ;

#line 506 "../../src/norm.c"
Plist _au2_nl ;

#line 505 "../../src/norm.c"
_au2_local = 0 ;
{ _au2_l = modified_tn ;

#line 506 "../../src/norm.c"
_au2_nl = 0 ;
for(;_au2_l ;_au2_l = _au2_nl ) 
#line 506 "../../src/norm.c"
{ 
#line 507 "../../src/norm.c"
_au2_nl = _au2_l -> _name_list_l ;
{ Pname _au3_n ;

#line 508 "../../src/norm.c"
_au3_n = _au2_l -> _name_list_f ;
if (_table_look ( ktbl , _au3_n -> _expr__O3.__C3_string , (unsigned char )0 ) ){ 
#line 511 "../../src/norm.c"
_au2_l -> _name_list_l = _au1_ol ;
_au1_ol = _au2_l ;
}
else { 
#line 515 "../../src/norm.c"
_au2_l -> _name_list_l = _au2_local ;
_au2_local = _au2_l ;
}
}
}
} 
#line 519 "../../src/norm.c"
if (ccl -> _classdef_tn_list = (modified_tn = _au2_local ))restore ( ) ;
}
modified_tn = _au1_ol ;
ccl = _au1_occl ;
}
;
extern Pbase end_enum (_au0_n , _au0_b )Pname _au0_n ;

#line 525 "../../src/norm.c"
Pname _au0_b ;
{ 
#line 529 "../../src/norm.c"
Pbase _au1_bt ;

#line 534 "../../src/norm.c"
Penum _au1_en ;

#line 527 "../../src/norm.c"
if (_au0_n == 0 )_au0_n = (struct name *)_name__ctor ( (struct name *)0 , make_name ( (unsigned char )'E' ) ) ;
_au0_n = _name_tname ( _au0_n , (unsigned char )13 ) ;
_au1_bt = (((struct basetype *)_au0_n -> _expr__O2.__C2_tp ));
if (_au1_bt -> _node_base != 121 ){ 
#line 531 "../../src/norm.c"
{ 
#line 543 "../../src/norm.c"
struct ea _au0__V60 ;

#line 543 "../../src/norm.c"
struct ea _au0__V61 ;

#line 531 "../../src/norm.c"
error ( (char *)"twoDs of%n:%t and enum", (struct ea *)( ( ((& _au0__V60 )-> _ea__O1.__C1_p = ((char *)_au0_n )), (((& _au0__V60 )))) )
#line 531 "../../src/norm.c"
, (struct ea *)( ( ((& _au0__V61 )-> _ea__O1.__C1_p = ((char *)_au1_bt )), (((& _au0__V61 )))) ) , (struct
#line 531 "../../src/norm.c"
ea *)ea0 , (struct ea *)ea0 ) ;
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"can't recover from previous errors", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 532 "../../src/norm.c"
} }

#line 534 "../../src/norm.c"
_au1_en = (((struct enumdef *)_au1_bt -> _basetype_b_name -> _expr__O2.__C2_tp ));
_au1_en -> _enumdef_e_body = 2 ;
_au1_en -> _enumdef_mem = name_unlist ( ((struct nlist *)_au0_b )) ;
if (_au1_en -> _type_defined ){ 
#line 538 "../../src/norm.c"
{ 
#line 543 "../../src/norm.c"
struct ea _au0__V62 ;

#line 538 "../../src/norm.c"
error ( (char *)"enum%n defined twice", (struct ea *)( ( ((& _au0__V62 )-> _ea__O1.__C1_p = ((char *)_au0_n )), (((& _au0__V62 )))) )
#line 538 "../../src/norm.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au1_en -> _type_defined |= 010 ;
} }
_au1_en -> _type_defined |= 04 ;
return _au1_bt ;
}
;
Pname _name_tdef (_au0_this )
#line 606 "../../src/cfront.h"
struct name *_au0_this ;

#line 549 "../../src/norm.c"
{ 
#line 551 "../../src/norm.c"
Pname _au1_n ;

#line 552 "../../src/norm.c"
struct name_list *_au0__Xthis__ctor_name_list ;

#line 551 "../../src/norm.c"
_au1_n = _table_insert ( ktbl , _au0_this , (unsigned char )0 ) ;
if (_au0_this -> _expr__O2.__C2_tp == 0 ){ 
#line 558 "../../src/norm.c"
struct ea _au0__V63 ;

#line 552 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"Tdef%n tp==0", (struct ea *)( ( ((& _au0__V63 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((&
#line 552 "../../src/norm.c"
_au0__V63 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_n -> _node_base = (_au0_this -> _node_base = 123 );
_au1_n -> _node_permanent = 1 ;
_au0_this -> _expr__O2.__C2_tp -> _node_permanent = 1 ;
modified_tn = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list))) ), (
#line 556 "../../src/norm.c"
(_au0__Xthis__ctor_name_list -> _name_list_f = _au1_n ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = modified_tn ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
return _au1_n ;
}
;
Pname _name_tname (_au0_this , _au0_csu )
#line 606 "../../src/cfront.h"
struct name *_au0_this ;

#line 560 "../../src/norm.c"
TOK _au0_csu ;

#line 568 "../../src/norm.c"
{ 
#line 570 "../../src/norm.c"
switch (_au0_this -> _node_base ){ 
#line 571 "../../src/norm.c"
case 123 : 
#line 572 "../../src/norm.c"
return _au0_this ;
case 85 : 
#line 574 "../../src/norm.c"
{ Pname _au3_tn ;

#line 576 "../../src/norm.c"
Pname _au3_on ;

#line 577 "../../src/norm.c"
struct name_list *_au0__Xthis__ctor_name_list ;

#line 577 "../../src/norm.c"
struct enumdef *_au0__Xthis__ctor_enumdef ;

#line 574 "../../src/norm.c"
_au3_tn = _table_insert ( ktbl , _au0_this , (unsigned char )0 ) ;

#line 576 "../../src/norm.c"
_au3_on = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au3_tn -> _node_base = 123 ;
_au3_tn -> _name_lex_level = _au0_this -> _name_lex_level ;
modified_tn = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list))) ), (
#line 579 "../../src/norm.c"
(_au0__Xthis__ctor_name_list -> _name_list_f = _au3_tn ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = modified_tn ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
_au3_tn -> _name_n_list = (_au0_this -> _name_n_list = 0 );
_au0_this -> _expr__O3.__C3_string = _au3_tn -> _expr__O3.__C3_string ;
(*_au3_on )= (*_au0_this );
switch (_au0_csu ){ 
#line 584 "../../src/norm.c"
case 13 : 
#line 585 "../../src/norm.c"
_au3_tn -> _expr__O2.__C2_tp = (struct type *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )121 , _au3_on )
#line 585 "../../src/norm.c"
;
_au3_on -> _expr__O2.__C2_tp = (struct type *)( (_au0__Xthis__ctor_enumdef = 0 ), ( (_au0__Xthis__ctor_enumdef = (struct enumdef *)_new ( (long )(sizeof (struct enumdef))) ),
#line 586 "../../src/norm.c"
( (_au0__Xthis__ctor_enumdef -> _node_base = 13 ), ( (_au0__Xthis__ctor_enumdef -> _enumdef_mem = ((struct name *)0 )), ((_au0__Xthis__ctor_enumdef ))) ) ) ) ;
#line 586 "../../src/norm.c"

#line 587 "../../src/norm.c"
break ;
default : 
#line 589 "../../src/norm.c"
_au3_on -> _expr__O2.__C2_tp = (struct type *)_classdef__ctor ( (struct classdef *)0 , _au0_csu ) ;
(((struct classdef *)_au3_on -> _expr__O2.__C2_tp ))-> _classdef_string = _au3_tn -> _expr__O3.__C3_string ;
_au3_tn -> _expr__O2.__C2_tp = (struct type *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )119 , _au3_on ) ;
(((struct basetype *)_au3_tn -> _expr__O2.__C2_tp ))-> _basetype_b_table = (((struct classdef *)_au3_on -> _expr__O2.__C2_tp ))-> _classdef_memtbl ;
}
_au3_tn -> _node_permanent = 1 ;
_au3_tn -> _expr__O2.__C2_tp -> _node_permanent = 1 ;
_au3_on -> _node_permanent = 1 ;
_au3_on -> _expr__O2.__C2_tp -> _node_permanent = 1 ;

#line 599 "../../src/norm.c"
return _au3_tn ;
}
default : 
#line 602 "../../src/norm.c"
{ 
#line 604 "../../src/norm.c"
struct ea _au0__V64 ;

#line 604 "../../src/norm.c"
struct ea _au0__V65 ;

#line 604 "../../src/norm.c"
struct ea _au0__V66 ;

#line 602 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"tname(%s %d %k)", (struct ea *)( ( ((& _au0__V64 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O3.__C3_string )),
#line 602 "../../src/norm.c"
(((& _au0__V64 )))) ) , (struct ea *)( ( ((& _au0__V65 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V65 ))))
#line 602 "../../src/norm.c"
) , (struct ea *)( ( ((& _au0__V66 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )), (((& _au0__V66 )))) )
#line 602 "../../src/norm.c"
, (struct ea *)ea0 ) ;
} }
}
;

#line 607 "../../src/norm.c"
Pname _name_normalize (_au0_this , _au0_b , _au0_bl , _au0_cast )
#line 606 "../../src/cfront.h"
struct name *_au0_this ;
Pbase _au0_b ;

#line 607 "../../src/norm.c"
Pblock _au0_bl ;

#line 607 "../../src/norm.c"
bit _au0_cast ;

#line 622 "../../src/norm.c"
{ 
#line 623 "../../src/norm.c"
Pname _au1_n ;
Pname _au1_nn ;
TOK _au1_stc ;
bit _au1_tpdf ;
bit _au1_inli ;
bit _au1_virt ;

#line 641 "../../src/norm.c"
Pfct _au1_f ;
Pname _au1_nx ;

#line 629 "../../src/norm.c"
if (_au0_b ){ 
#line 630 "../../src/norm.c"
_au1_stc = _au0_b -> _basetype_b_sto ;
_au1_tpdf = _au0_b -> _basetype_b_typedef ;
_au1_inli = _au0_b -> _basetype_b_inline ;
_au1_virt = _au0_b -> _basetype_b_virtual ;
}
else { 
#line 636 "../../src/norm.c"
_au1_stc = 0 ;
_au1_tpdf = 0 ;
_au1_inli = 0 ;
_au1_virt = 0 ;
}
;

#line 641 "../../src/norm.c"
;

#line 647 "../../src/norm.c"
if (_au1_inli && (_au1_stc == 14 )){ 
#line 648 "../../src/norm.c"
error ( (char *)"both extern and inline", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 648 "../../src/norm.c"
ea *)ea0 ) ;
_au1_inli = 0 ;
}

#line 653 "../../src/norm.c"
if ((_au1_stc == 18 )&& (_au0_this -> _expr__O2.__C2_tp == 0 )){ 
#line 661 "../../src/norm.c"
if (_au0_b -> _node_base )errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )0 , (char *)"T specified for friend", (struct
#line 661 "../../src/norm.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
if (_au0_this -> _name_n_list ){ 
#line 663 "../../src/norm.c"
error ( (char *)"L of friends", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
#line 663 "../../src/norm.c"
;
_au0_this -> _name_n_list = 0 ;
}
{ Pname _au2_nx ;

#line 666 "../../src/norm.c"
_au2_nx = _name_tname ( _au0_this , (unsigned char )6 ) ;
modified_tn = modified_tn -> _name_list_l ;
_au0_this -> _name_n_sto = 18 ;
_au0_this -> _expr__O2.__C2_tp = _au2_nx -> _expr__O2.__C2_tp ;
return _au0_this ;
}
}
if ((_au0_this -> _expr__O2.__C2_tp && (_au0_this -> _expr__O2.__C2_tp -> _node_base == 108 ))&& ((_au0_this -> _name_n_oper == 123 )|| (((struct fct *)_au0_this -> _expr__O2.__C2_tp ))-> _fct_returns ))
#line 675 "../../src/norm.c"
{
#line 675 "../../src/norm.c"

#line 676 "../../src/norm.c"
Pfct _au2_f ;
Pfct _au2_f2 ;

#line 676 "../../src/norm.c"
_au2_f = (((struct fct *)_au0_this -> _expr__O2.__C2_tp ));
_au2_f2 = (((struct fct *)_au2_f -> _fct_returns ));

#line 680 "../../src/norm.c"
if (_au2_f2 ){ 
#line 681 "../../src/norm.c"
Ptype _au3_pt ;
Ptype _au3_t ;

#line 682 "../../src/norm.c"
_au3_t = (struct type *)_au2_f2 ;
lxlx :
#line 685 "../../src/norm.c"
switch (_au3_t -> _node_base ){ 
#line 686 "../../src/norm.c"
case 125 : 
#line 687 "../../src/norm.c"
case 110 : 
#line 688 "../../src/norm.c"
if (_au3_pt = (((struct ptr *)_au3_t ))-> _pvtyp_typ ){ 
#line 689 "../../src/norm.c"
if (_au3_pt ->
#line 689 "../../src/norm.c"
_node_base == 97 ){ 
#line 690 "../../src/norm.c"
(((struct ptr *)_au3_t ))-> _pvtyp_typ = 0 ;
_au0_b = (((struct basetype *)_au3_pt ));
_au1_stc = _au0_b -> _basetype_b_sto ;
_au1_tpdf = _au0_b -> _basetype_b_typedef ;
_au1_inli = _au0_b -> _basetype_b_inline ;
_au1_virt = _au0_b -> _basetype_b_virtual ;
}
else { 
#line 698 "../../src/norm.c"
_au3_t = _au3_pt ;
goto lxlx ;
}
}
goto zse1 ;
case 108 : 
#line 704 "../../src/norm.c"
{ Pexpr _au5_e ;

#line 704 "../../src/norm.c"
_au5_e = (struct expr *)_au2_f2 -> _fct_argtype ;

#line 706 "../../src/norm.c"
if (_au5_e && (_au5_e -> _node_base == 140 )){ 
#line 707 "../../src/norm.c"
if (_au5_e -> _expr__O4.__C4_e2 )goto zse1 ;
if (_au5_e -> _expr__O3.__C3_e1 -> _node_base != 111 )goto zse1 ;
{ Pexpr _au6_ee ;
Ptype _au6_t ;
Ptype _au6_tx ;

#line 709 "../../src/norm.c"
_au6_ee = _au5_e -> _expr__O3.__C3_e1 ;
_au6_t = 0 ;

#line 712 "../../src/norm.c"
ldld :
#line 713 "../../src/norm.c"
switch (_au6_ee -> _node_base ){ 
#line 714 "../../src/norm.c"
case 111 : 
#line 715 "../../src/norm.c"
{ Ptype _au8_tt ;

#line 716 "../../src/norm.c"
struct ptr *_au0__Xthis__ctor_ptr ;

#line 716 "../../src/norm.c"
struct vec *_au0__Xthis__ctor_vec ;

#line 715 "../../src/norm.c"
_au8_tt = (_au6_ee -> _expr__O4.__C4_e2 ? (((struct type *)( (_au0__Xthis__ctor_vec = 0 ), ( (_au0__Xthis__ctor_vec = (struct vec *)_new ( (long )(sizeof (struct vec)))
#line 715 "../../src/norm.c"
), ( (Nt ++ ), ( (_au0__Xthis__ctor_vec -> _node_base = 110 ), ( (_au0__Xthis__ctor_vec -> _pvtyp_typ = ((struct type *)0 )), (
#line 715 "../../src/norm.c"
(_au0__Xthis__ctor_vec -> _vec_dim = _au6_ee -> _expr__O4.__C4_e2 ), ((_au0__Xthis__ctor_vec ))) ) ) ) ) ) )): (((struct type *)( (_au0__Xthis__ctor_ptr =
#line 715 "../../src/norm.c"
0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr))) ), ( (Nt ++ ), ( (_au0__Xthis__ctor_ptr ->
#line 715 "../../src/norm.c"
_node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)0 )), ( (_au0__Xthis__ctor_ptr -> _ptr_rdo = ((char )0 )),
#line 715 "../../src/norm.c"
((_au0__Xthis__ctor_ptr ))) ) ) ) ) ) )));
if (_au6_t )
#line 717 "../../src/norm.c"
(((struct ptr *)_au6_t ))-> _pvtyp_typ = _au8_tt ;
else 
#line 719 "../../src/norm.c"
_au6_tx = _au8_tt ;
_au6_t = _au8_tt ;
_au6_ee = _au6_ee -> _expr__O3.__C3_e1 ;
goto ldld ;
}
case 85 : 
#line 725 "../../src/norm.c"
{ Pname _au8_rn ;

#line 725 "../../src/norm.c"
_au8_rn = (((struct name *)_au6_ee ));
_au0_b = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )97 , _table_look ( ktbl , _au0_this -> _expr__O3.__C3_string , (unsigned char
#line 726 "../../src/norm.c"
)0 ) ) ;
_au2_f -> _fct_returns = _au6_tx ;
_au0_this -> _name_n_oper = 0 ;
_au0_this -> _expr__O3.__C3_string = _au8_rn -> _expr__O3.__C3_string ;
_au0_this -> _node_base = 85 ;
}
}
}
}
}
}
}
}

#line 738 "../../src/norm.c"
zse1 :
#line 740 "../../src/norm.c"
if (_au0_b == 0 ){ 
#line 741 "../../src/norm.c"
{ 
#line 940 "../../src/norm.c"
struct ea _au0__V67 ;

#line 741 "../../src/norm.c"
error ( (char *)"BTX for %s", (struct ea *)( ( ((& _au0__V67 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O3.__C3_string )), (((& _au0__V67 ))))
#line 741 "../../src/norm.c"
) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_b = (((struct basetype *)defa_type ));
} }
if (_au0_cast )_au0_this -> _expr__O3.__C3_string = "";
_au0_b = _basetype_check ( _au0_b , _au0_this ) ;

#line 747 "../../src/norm.c"
switch (_au0_b -> _node_base ){ 
#line 749 "../../src/norm.c"
case 119 : 
#line 750 "../../src/norm.c"
_au1_nn = _au0_b -> _basetype_b_name ;

#line 752 "../../src/norm.c"
if ((((struct classdef *)_au1_nn -> _expr__O2.__C2_tp ))-> _classdef_c_body == 2 ){ 
#line 753 "../../src/norm.c"
if (_au0_this -> _expr__O2.__C2_tp && (_au0_this -> _expr__O2.__C2_tp -> _node_base == 108 )){ 
#line 754 "../../src/norm.c"
{
#line 754 "../../src/norm.c"

#line 940 "../../src/norm.c"
struct ea _au0__V68 ;

#line 940 "../../src/norm.c"
struct ea _au0__V69 ;

#line 940 "../../src/norm.c"
struct ea _au0__V70 ;

#line 754 "../../src/norm.c"
errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )'s' , & _au0_this -> _name_where , (char *)"%k%n defined as returnT for%n (did you forget a ';' after '}' ?)", (struct ea *)( ( ((& _au0__V68 )-> _ea__O1.__C1_i =
#line 754 "../../src/norm.c"
((int )(((struct classdef *)_au1_nn -> _expr__O2.__C2_tp ))-> _classdef_csu )), (((& _au0__V68 )))) ) , (struct ea *)( ( ((& _au0__V69 )->
#line 754 "../../src/norm.c"
_ea__O1.__C1_p = ((char *)_au1_nn )), (((& _au0__V69 )))) ) , (struct ea *)( ( ((& _au0__V70 )-> _ea__O1.__C1_p = ((char
#line 754 "../../src/norm.c"
*)_au0_this )), (((& _au0__V70 )))) ) , (struct ea *)ea0 ) ;
_au1_nn = _au0_this ;
break ;
} }
_au1_nn -> _name_n_list = _au0_this ;
(((struct classdef *)_au1_nn -> _expr__O2.__C2_tp ))-> _classdef_c_body = 1 ;
}
else 
#line 762 "../../src/norm.c"
_au1_nn = _au0_this ;
break ;
case 121 : 
#line 765 "../../src/norm.c"
_au1_nn = _au0_b -> _basetype_b_name ;
if ((((struct enumdef *)_au1_nn -> _expr__O2.__C2_tp ))-> _enumdef_e_body == 2 ){ 
#line 767 "../../src/norm.c"
if (_au0_this -> _expr__O2.__C2_tp && (_au0_this -> _expr__O2.__C2_tp -> _node_base == 108 )){ 
#line 768 "../../src/norm.c"
{
#line 768 "../../src/norm.c"

#line 940 "../../src/norm.c"
struct ea _au0__V71 ;

#line 940 "../../src/norm.c"
struct ea _au0__V72 ;

#line 768 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"enum%n defined as returnT for%n (did you forget a ';'?)", (struct ea *)( ( ((& _au0__V71 )-> _ea__O1.__C1_p = ((char *)_au1_nn )), (((&
#line 768 "../../src/norm.c"
_au0__V71 )))) ) , (struct ea *)( ( ((& _au0__V72 )-> _ea__O1.__C1_p = ((char *)_au0_this )), (((& _au0__V72 )))) )
#line 768 "../../src/norm.c"
, (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au1_nn = _au0_this ;
break ;
} }
_au1_nn -> _name_n_list = _au0_this ;
(((struct enumdef *)_au1_nn -> _expr__O2.__C2_tp ))-> _enumdef_e_body = 1 ;
}
else 
#line 776 "../../src/norm.c"
_au1_nn = _au0_this ;
break ;
default : 
#line 779 "../../src/norm.c"
_au1_nn = _au0_this ;
}

#line 782 "../../src/norm.c"
for(_au1_n = _au0_this ;_au1_n ;_au1_n = _au1_nx ) { 
#line 783 "../../src/norm.c"
Ptype _au2_t ;

#line 783 "../../src/norm.c"
_au2_t = _au1_n -> _expr__O2.__C2_tp ;
_au1_nx = _au1_n -> _name_n_list ;
_au1_n -> _name_n_sto = _au1_stc ;

#line 787 "../../src/norm.c"
if (_au1_n -> _node_base == 123 ){ 
#line 940 "../../src/norm.c"
struct ea _au0__V73 ;

#line 787 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"redefinition ofTN%n", (struct ea *)( ( ((& _au0__V73 )-> _ea__O1.__C1_p = ((char *)_au1_n )), (((&
#line 787 "../../src/norm.c"
_au0__V73 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} 
#line 789 "../../src/norm.c"
if (_au2_t == 0 ){ 
#line 790 "../../src/norm.c"
if (_au0_bl == 0 )
#line 791 "../../src/norm.c"
_au1_n -> _expr__O2.__C2_tp = (_au2_t = (struct type *)_au0_b );
else { 
#line 793 "../../src/norm.c"
{ 
#line 940 "../../src/norm.c"
struct ea _au0__V74 ;

#line 793 "../../src/norm.c"
error ( (char *)"body of nonF%n", (struct ea *)( ( ((& _au0__V74 )-> _ea__O1.__C1_p = ((char *)_au1_n )), (((& _au0__V74 )))) )
#line 793 "../../src/norm.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au2_t = (struct type *)_fct__ctor ( (struct fct *)0 , (struct type *)defa_type , (struct name *)0 , (unsigned char )0 ) ;
} }
}

#line 798 "../../src/norm.c"
switch (_au2_t -> _node_base ){ 
#line 799 "../../src/norm.c"
case 125 : 
#line 800 "../../src/norm.c"
case 158 : 
#line 801 "../../src/norm.c"
_au1_n -> _expr__O2.__C2_tp = _ptr_normalize ( ((struct ptr *)_au2_t ), (struct
#line 801 "../../src/norm.c"
type *)_au0_b ) ;
break ;
case 110 : 
#line 804 "../../src/norm.c"
_au1_n -> _expr__O2.__C2_tp = _vec_normalize ( ((struct vec *)_au2_t ), (struct type *)_au0_b ) ;
break ;
case 108 : 
#line 807 "../../src/norm.c"
_au1_n -> _expr__O2.__C2_tp = _fct_normalize ( ((struct fct *)_au2_t ), (struct type *)_au0_b ) ;
break ;
case 114 : 
#line 810 "../../src/norm.c"
if (_au1_n -> _expr__O3.__C3_string == 0 )_au1_n -> _expr__O3.__C3_string = make_name ( (unsigned char )'F' ) ;
_au1_n -> _expr__O2.__C2_tp = _au2_t ;
{ Pbase _au3_tb ;

#line 812 "../../src/norm.c"
_au3_tb = _au0_b ;
flatten :
#line 815 "../../src/norm.c"
switch (_au3_tb -> _node_base ){ 
#line 816 "../../src/norm.c"
case 97 : 
#line 817 "../../src/norm.c"
_au3_tb = (((struct basetype *)_au3_tb -> _basetype_b_name -> _expr__O2.__C2_tp ));
goto flatten ;
case 21 : 
#line 820 "../../src/norm.c"
(((struct basetype *)_au2_t ))-> _basetype_b_fieldtype = (struct type *)(_au0_b -> _basetype_b_unsigned ? uint_type : int_type );
goto iii ;
case 5 : 
#line 823 "../../src/norm.c"
(((struct basetype *)_au2_t ))-> _basetype_b_fieldtype = (struct type *)(_au0_b -> _basetype_b_unsigned ? uchar_type : char_type );
goto iii ;
case 29 : 
#line 826 "../../src/norm.c"
(((struct basetype *)_au2_t ))-> _basetype_b_fieldtype = (struct type *)(_au0_b -> _basetype_b_unsigned ? ushort_type : short_type );
goto iii ;
iii :
#line 829 "../../src/norm.c"
(((struct basetype *)_au2_t ))-> _basetype_b_unsigned = _au0_b -> _basetype_b_unsigned ;
(((struct basetype *)_au2_t ))-> _basetype_b_const = _au0_b -> _basetype_b_const ;
break ;
default : 
#line 833 "../../src/norm.c"
error ( (char *)"non-int field", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 833 "../../src/norm.c"

#line 834 "../../src/norm.c"
_au1_n -> _expr__O2.__C2_tp = (struct type *)defa_type ;
}
break ;
}
}
_au1_f = (((struct fct *)_au1_n -> _expr__O2.__C2_tp ));

#line 841 "../../src/norm.c"
if (_au1_f -> _node_base != 108 ){ 
#line 842 "../../src/norm.c"
if (_au0_bl ){ 
#line 843 "../../src/norm.c"
{ 
#line 940 "../../src/norm.c"
struct ea _au0__V75 ;

#line 843 "../../src/norm.c"
error ( (char *)"body for nonF%n", (struct ea *)( ( ((& _au0__V75 )-> _ea__O1.__C1_p = ((char *)_au1_n )), (((& _au0__V75 )))) )
#line 843 "../../src/norm.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au1_n -> _expr__O2.__C2_tp = (struct type *)(_au1_f = (struct fct *)_fct__ctor ( (struct fct *)0 , (struct type *)defa_type , (struct name *)0 , (unsigned char
#line 844 "../../src/norm.c"
)0 ) );
continue ;
} }
if (_au1_inli ){ 
#line 940 "../../src/norm.c"
struct ea _au0__V76 ;

#line 847 "../../src/norm.c"
error ( (char *)"inline nonF%n", (struct ea *)( ( ((& _au0__V76 )-> _ea__O1.__C1_p = ((char *)_au1_n )), (((& _au0__V76 )))) )
#line 847 "../../src/norm.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au1_virt ){ 
#line 940 "../../src/norm.c"
struct ea _au0__V77 ;

#line 848 "../../src/norm.c"
error ( (char *)"virtual nonF%n", (struct ea *)( ( ((& _au0__V77 )-> _ea__O1.__C1_p = ((char *)_au1_n )), (((& _au0__V77 )))) )
#line 848 "../../src/norm.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} 
#line 850 "../../src/norm.c"
if (_au1_tpdf ){ 
#line 851 "../../src/norm.c"
if (_au1_n -> _expr__O4.__C4_n_initializer ){ 
#line 852 "../../src/norm.c"
{ 
#line 940 "../../src/norm.c"
struct ea _au0__V78 ;

#line 852 "../../src/norm.c"
error ( (char *)"Ir forTdefN%n", (struct ea *)( ( ((& _au0__V78 )-> _ea__O1.__C1_p = ((char *)_au1_n )), (((& _au0__V78 )))) )
#line 852 "../../src/norm.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au1_n -> _expr__O4.__C4_n_initializer = 0 ;
} }
_name_tdef ( _au1_n ) ;
}
continue ;
}

#line 860 "../../src/norm.c"
_au1_f -> _fct_f_inline = _au1_inli ;
_au1_f -> _fct_f_virtual = _au1_virt ;

#line 863 "../../src/norm.c"
if (_au1_tpdf ){ 
#line 864 "../../src/norm.c"
if (_au1_f -> _fct_body = _au0_bl ){ 
#line 940 "../../src/norm.c"
struct ea _au0__V79 ;

#line 864 "../../src/norm.c"
error ( (char *)"Tdef%n { ... }", (struct ea *)( ( ((& _au0__V79 )-> _ea__O1.__C1_p = ((char *)_au1_n )), (((& _au0__V79 )))) )
#line 864 "../../src/norm.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au1_n -> _name__O6.__C6_n_qualifier ){ 
#line 869 "../../src/norm.c"
_au1_f -> _fct_memof = (((struct classdef *)(((struct basetype *)_au1_n -> _name__O6.__C6_n_qualifier -> _expr__O2.__C2_tp ))-> _basetype_b_name -> _expr__O2.__C2_tp ));
_au1_n -> _name__O6.__C6_n_qualifier = 0 ;
}
_name_tdef ( _au1_n ) ;
continue ;
}

#line 876 "../../src/norm.c"
if (_au1_f -> _fct_body = _au0_bl )continue ;

#line 886 "../../src/norm.c"
{ Pname _au3_cn ;
bit _au3_clob ;

#line 886 "../../src/norm.c"
_au3_cn = _type_is_cl_obj ( _au1_f -> _fct_returns ) ;
_au3_clob = (_au3_cn || cl_obj_vec );

#line 889 "../../src/norm.c"
if (_au1_f -> _fct_argtype ){ 
#line 890 "../../src/norm.c"
Pname _au4_nn ;

#line 891 "../../src/norm.c"
struct texpr *_au0__Xthis__ctor_texpr ;

#line 892 "../../src/norm.c"
for(_au4_nn = _au1_f -> _fct_argtype ;_au4_nn ;_au4_nn = _au4_nn -> _name_n_list ) { 
#line 893 "../../src/norm.c"
if (_au4_nn -> _node_base != 85 ){ 
#line 894 "../../src/norm.c"
if (! _au3_clob ){ 
#line 895 "../../src/norm.c"
{
#line 895 "../../src/norm.c"

#line 940 "../../src/norm.c"
struct ea _au0__V80 ;

#line 895 "../../src/norm.c"
error ( (char *)"ATX for%n", (struct ea *)( ( ((& _au0__V80 )-> _ea__O1.__C1_p = ((char *)_au1_n )), (((& _au0__V80 )))) )
#line 895 "../../src/norm.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
goto zzz ;
} }
goto is_obj ;
}

#line 906 "../../src/norm.c"
if (_au4_nn -> _expr__O2.__C2_tp )goto ok ;
}
if (! _au3_clob ){ 
#line 909 "../../src/norm.c"
error ( (char *)"FALX", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
#line 909 "../../src/norm.c"
;
goto zzz ;
}
is_obj :
#line 915 "../../src/norm.c"
_au1_n -> _expr__O2.__C2_tp = _au1_f -> _fct_returns ;
if (_au1_f -> _fct_argtype -> _node_base != 140 )_au1_f -> _fct_argtype = (((struct name *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , ((struct
#line 916 "../../src/norm.c"
expr *)_au1_f -> _fct_argtype ), (struct expr *)0 ) ));
_au1_n -> _expr__O4.__C4_n_initializer = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct
#line 917 "../../src/norm.c"
expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )157 ), (((struct expr *)_au1_f -> _fct_argtype )), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O5.__C5_tp2 =
#line 917 "../../src/norm.c"
_au3_cn -> _expr__O2.__C2_tp ), ((_au0__Xthis__ctor_texpr ))) ) ) ;
goto ok ;
zzz :
#line 920 "../../src/norm.c"
if (_au1_f -> _fct_argtype ){ 
#line 921 "../../src/norm.c"
if (_au1_f -> _fct_argtype && (_au1_f -> _fct_argtype -> _node_permanent == 0 ))_name_del ( _au1_f -> _fct_argtype ) ;
_au1_f -> _fct_argtype = 0 ;
_au1_f -> _fct_nargs = 0 ;
_au1_f -> _fct_nargs_known = (! fct_void );
}
}
else { }

#line 935 "../../src/norm.c"
ok :
#line 936 "../../src/norm.c"
;
}
}
return _au1_nn ;
}
;
Ptype _vec_normalize (_au0_this , _au0_vecof )
#line 432 "../../src/cfront.h"
struct vec *_au0_this ;

#line 942 "../../src/norm.c"
Ptype _au0_vecof ;
{ 
#line 945 "../../src/norm.c"
Ptype _au1_t ;

#line 945 "../../src/norm.c"
_au1_t = _au0_this -> _pvtyp_typ ;
_au0_this -> _pvtyp_typ = _au0_vecof ;
if (_au1_t == 0 )return (struct type *)_au0_this ;

#line 949 "../../src/norm.c"
xx :
#line 950 "../../src/norm.c"
switch (_au1_t -> _node_base ){ 
#line 951 "../../src/norm.c"
case 97 : _au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O2.__C2_tp ;

#line 951 "../../src/norm.c"
goto xx ;
case 125 : 
#line 953 "../../src/norm.c"
case 158 : return _ptr_normalize ( ((struct ptr *)_au1_t ), (struct type *)_au0_this ) ;
case 110 : return _vec_normalize ( ((struct vec *)_au1_t ), (struct type *)_au0_this ) ;
case 108 : return _fct_normalize ( ((struct fct *)_au1_t ), (struct type *)_au0_this ) ;
default : { 
#line 958 "../../src/norm.c"
struct ea _au0__V81 ;

#line 956 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"bad vectorT(%d)", (struct ea *)( ( ((& _au0__V81 )-> _ea__O1.__C1_i = ((int )_au1_t -> _node_base )),
#line 956 "../../src/norm.c"
(((& _au0__V81 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
;
Ptype _ptr_normalize (_au0_this , _au0_ptrto )
#line 443 "../../src/cfront.h"
struct ptr *_au0_this ;

#line 960 "../../src/norm.c"
Ptype _au0_ptrto ;
{ 
#line 963 "../../src/norm.c"
Ptype _au1_t ;

#line 963 "../../src/norm.c"
_au1_t = _au0_this -> _pvtyp_typ ;
_au0_this -> _pvtyp_typ = _au0_ptrto ;
while (_au0_ptrto -> _node_base == 97 )_au0_ptrto = (((struct basetype *)_au0_ptrto ))-> _basetype_b_name -> _expr__O2.__C2_tp ;
if (_au0_ptrto -> _node_base == 108 )
#line 967 "../../src/norm.c"
if (_au0_this -> _ptr_memof )
#line 968 "../../src/norm.c"
if ((((struct fct *)_au0_ptrto ))-> _fct_memof ){ 
#line 969 "../../src/norm.c"
if (_au0_this -> _ptr_memof != (((struct fct *)_au0_ptrto ))->
#line 969 "../../src/norm.c"
_fct_memof ){ 
#line 1003 "../../src/norm.c"
struct ea _au0__V82 ;

#line 1003 "../../src/norm.c"
struct ea _au0__V83 ;

#line 969 "../../src/norm.c"
error ( (char *)"P toMF mismatch: %s and %s", (struct ea *)( ( ((& _au0__V82 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _ptr_memof -> _classdef_string )), (((&
#line 969 "../../src/norm.c"
_au0__V82 )))) ) , (struct ea *)( ( ((& _au0__V83 )-> _ea__O1.__C1_p = ((char *)(((struct fct *)_au0_ptrto ))-> _fct_memof -> _classdef_string )),
#line 969 "../../src/norm.c"
(((& _au0__V83 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else 
#line 972 "../../src/norm.c"
(((struct fct *)_au0_ptrto ))-> _fct_memof = _au0_this -> _ptr_memof ;
else 
#line 974 "../../src/norm.c"
_au0_this -> _ptr_memof = (((struct fct *)_au0_ptrto ))-> _fct_memof ;

#line 976 "../../src/norm.c"
if (_au1_t == 0 ){ 
#line 977 "../../src/norm.c"
Pbase _au2_b ;

#line 977 "../../src/norm.c"
_au2_b = (((struct basetype *)_au0_ptrto ));
if (((((Pfctvec_type && (_au0_this -> _ptr_rdo == 0 ))&& (_au2_b -> _basetype_b_unsigned == 0 ))&& (_au2_b -> _basetype_b_const == 0 ))&& (_au0_this -> _ptr_memof == 0 ))&&
#line 978 "../../src/norm.c"
(_au0_this -> _node_base == 125 ))
#line 983 "../../src/norm.c"
{ 
#line 984 "../../src/norm.c"
switch (_au2_b -> _node_base ){ 
#line 985 "../../src/norm.c"
case 21 : _delete ( (char *)_au0_this ) ;

#line 985 "../../src/norm.c"
return Pint_type ;
case 5 : _delete ( (char *)_au0_this ) ;

#line 986 "../../src/norm.c"
return Pchar_type ;
case 38 : _delete ( (char *)_au0_this ) ;

#line 987 "../../src/norm.c"
return Pvoid_type ;
}
}
if ((_au0_this -> _node_base == 158 )&& (_au2_b -> _node_base == 38 ))error ( (char *)"void& is not a validT", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 990 "../../src/norm.c"
ea *)ea0 , (struct ea *)ea0 ) ;
return (struct type *)_au0_this ;
}

#line 994 "../../src/norm.c"
xx :
#line 995 "../../src/norm.c"
switch (_au1_t -> _node_base ){ 
#line 996 "../../src/norm.c"
case 97 : _au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O2.__C2_tp ;

#line 996 "../../src/norm.c"
goto xx ;
case 125 : 
#line 998 "../../src/norm.c"
case 158 : return _ptr_normalize ( ((struct ptr *)_au1_t ), (struct type *)_au0_this ) ;
case 110 : return _vec_normalize ( ((struct vec *)_au1_t ), (struct type *)_au0_this ) ;
case 108 : return _fct_normalize ( ((struct fct *)_au1_t ), (struct type *)_au0_this ) ;
default : { 
#line 1003 "../../src/norm.c"
struct ea _au0__V84 ;

#line 1001 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"badPT(%k)", (struct ea *)( ( ((& _au0__V84 )-> _ea__O1.__C1_i = ((int )_au1_t -> _node_base )),
#line 1001 "../../src/norm.c"
(((& _au0__V84 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
;
Ptype _fct_normalize (_au0_this , _au0_ret )
#line 399 "../../src/cfront.h"
struct fct *_au0_this ;

#line 1005 "../../src/norm.c"
Ptype _au0_ret ;

#line 1009 "../../src/norm.c"
{ 
#line 1012 "../../src/norm.c"
register Ptype _au1_t ;

#line 1012 "../../src/norm.c"
_au1_t = _au0_this -> _fct_returns ;
_au0_this -> _fct_returns = _au0_ret ;
if (_au1_t == 0 )return (struct type *)_au0_this ;

#line 1016 "../../src/norm.c"
if (_au0_this -> _fct_argtype && (_au0_this -> _fct_argtype -> _node_base != 85 )){ 
#line 1017 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"syntax: ANX", (struct ea *)ea0 ,
#line 1017 "../../src/norm.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _fct_argtype = 0 ;
_au0_this -> _fct_nargs = 0 ;
_au0_this -> _fct_nargs_known = 0 ;
}

#line 1023 "../../src/norm.c"
xx :
#line 1024 "../../src/norm.c"
switch (_au1_t -> _node_base ){ 
#line 1025 "../../src/norm.c"
case 125 : 
#line 1026 "../../src/norm.c"
case 158 : return _ptr_normalize ( ((struct ptr *)_au1_t ), (struct type *)_au0_this ) ;
#line 1026 "../../src/norm.c"

#line 1027 "../../src/norm.c"
case 110 : return _vec_normalize ( ((struct vec *)_au1_t ), (struct type *)_au0_this ) ;
case 108 : return _fct_normalize ( ((struct fct *)_au1_t ), (struct type *)_au0_this ) ;
case 97 : _au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O2.__C2_tp ;

#line 1029 "../../src/norm.c"
goto xx ;
default : { 
#line 1033 "../../src/norm.c"
struct ea _au0__V85 ;

#line 1030 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"badFT:%k", (struct ea *)( ( ((& _au0__V85 )-> _ea__O1.__C1_i = ((int )_au1_t -> _node_base )),
#line 1030 "../../src/norm.c"
(((& _au0__V85 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
;

#line 1036 "../../src/norm.c"
char _fct_argdcl (_au0_this , _au0_dcl , _au0_fn )
#line 399 "../../src/cfront.h"
struct fct *_au0_this ;

#line 1036 "../../src/norm.c"
Pname _au0_dcl ;

#line 1036 "../../src/norm.c"
Pname _au0_fn ;

#line 1043 "../../src/norm.c"
{ 
#line 1044 "../../src/norm.c"
Pname _au1_n ;

#line 1046 "../../src/norm.c"
switch (_au0_this -> _node_base ){ 
#line 1047 "../../src/norm.c"
case 108 : break ;
case 141 : return ;
default : { 
#line 1159 "../../src/norm.c"
struct ea _au0__V86 ;

#line 1049 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"fct::argdcl(%d)", (struct ea *)( ( ((& _au0__V86 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )),
#line 1049 "../../src/norm.c"
(((& _au0__V86 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }

#line 1052 "../../src/norm.c"
if (_au0_this -> _fct_argtype ){ 
#line 1053 "../../src/norm.c"
switch (_au0_this -> _fct_argtype -> _node_base ){ 
#line 1054 "../../src/norm.c"
case 85 : 
#line 1055 "../../src/norm.c"
if (_au0_dcl )error ( (char *)"badF definition syntax",
#line 1055 "../../src/norm.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
for(_au1_n = _au0_this -> _fct_argtype ;_au1_n ;_au1_n = _au1_n -> _name_n_list ) { 
#line 1057 "../../src/norm.c"
if (_au1_n -> _expr__O3.__C3_string == 0 )_au1_n -> _expr__O3.__C3_string = make_name ( (unsigned char
#line 1057 "../../src/norm.c"
)'A' ) ;
}
return ;
case 140 : 
#line 1062 "../../src/norm.c"
{ Pexpr _au4_e ;
Pname _au4_nn ;
Pname _au4_tail ;

#line 1064 "../../src/norm.c"
_au4_tail = 0 ;
_au1_n = 0 ;
if (old_fct_accepted == 0 ){ 
#line 1159 "../../src/norm.c"
struct ea _au0__V87 ;

#line 1066 "../../src/norm.c"
errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )'w' , & _au0_fn -> _name_where , (char *)"old style definition of%n", (struct ea *)( ( ((& _au0__V87 )-> _ea__O1.__C1_p =
#line 1066 "../../src/norm.c"
((char *)_au0_fn )), (((& _au0__V87 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} for(_au4_e = (((struct expr *)_au0_this -> _fct_argtype ));_au4_e ;_au4_e = _au4_e -> _expr__O4.__C4_e2 ) { 
#line 1068 "../../src/norm.c"
Pexpr _au5_id ;

#line 1068 "../../src/norm.c"
_au5_id = _au4_e -> _expr__O3.__C3_e1 ;
if (_au5_id -> _node_base != 85 ){ 
#line 1070 "../../src/norm.c"
error ( (char *)"NX inAL", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 1070 "../../src/norm.c"
ea *)ea0 ) ;
_au0_this -> _fct_argtype = 0 ;
_au0_dcl = 0 ;
break ;
}
_au4_nn = (struct name *)_name__ctor ( (struct name *)0 , _au5_id -> _expr__O3.__C3_string ) ;
if (_au1_n )
#line 1077 "../../src/norm.c"
_au4_tail = (_au4_tail -> _name_n_list = _au4_nn );
else 
#line 1079 "../../src/norm.c"
_au4_tail = (_au1_n = _au4_nn );
}
_au0_this -> _fct_argtype = _au1_n ;
break ;
}
default : 
#line 1085 "../../src/norm.c"
{ 
#line 1159 "../../src/norm.c"
struct ea _au0__V88 ;

#line 1085 "../../src/norm.c"
error ( (char *)"ALX(%d)", (struct ea *)( ( ((& _au0__V88 )-> _ea__O1.__C1_i = ((int )_au0_this -> _fct_argtype -> _node_base )), (((&
#line 1085 "../../src/norm.c"
_au0__V88 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _fct_argtype = 0 ;
_au0_dcl = 0 ;
} }
}
else { 
#line 1091 "../../src/norm.c"
_au0_this -> _fct_nargs_known = (! fct_void );
_au0_this -> _fct_nargs = 0 ;
if (_au0_dcl )error ( (char *)"ADL forFWoutAs", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return ;
}

#line 1097 "../../src/norm.c"
_au0_this -> _fct_nargs_known = 0 ;

#line 1099 "../../src/norm.c"
if (_au0_dcl ){ 
#line 1100 "../../src/norm.c"
Pname _au2_d ;
Pname _au2_dx ;

#line 1106 "../../src/norm.c"
for(_au1_n = _au0_this -> _fct_argtype ;_au1_n ;_au1_n = _au1_n -> _name_n_list ) { 
#line 1107 "../../src/norm.c"
char *_au3_s ;

#line 1107 "../../src/norm.c"
_au3_s = _au1_n -> _expr__O3.__C3_string ;
if (_au3_s == 0 ){ 
#line 1109 "../../src/norm.c"
error ( (char *)"AN missing inF definition", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
#line 1109 "../../src/norm.c"
;
_au1_n -> _expr__O3.__C3_string = (_au3_s = make_name ( (unsigned char )'A' ) );
}
else if (_au1_n -> _expr__O2.__C2_tp ){ 
#line 1159 "../../src/norm.c"
struct ea _au0__V89 ;

#line 1112 "../../src/norm.c"
error ( (char *)"twoTs forA %s", (struct ea *)( ( ((& _au0__V89 )-> _ea__O1.__C1_p = ((char *)_au1_n -> _expr__O3.__C3_string )), (((& _au0__V89 ))))
#line 1112 "../../src/norm.c"
) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} 
#line 1114 "../../src/norm.c"
for(_au2_d = _au0_dcl ;_au2_d ;_au2_d = _au2_d -> _name_n_list ) { 
#line 1115 "../../src/norm.c"
if (strcmp ( (char *)_au3_s , (char *)_au2_d -> _expr__O3.__C3_string ) ==
#line 1115 "../../src/norm.c"
0 ){ 
#line 1116 "../../src/norm.c"
if (_au2_d -> _expr__O2.__C2_tp -> _node_base == 38 ){ 
#line 1117 "../../src/norm.c"
{ 
#line 1159 "../../src/norm.c"
struct ea _au0__V90 ;

#line 1117 "../../src/norm.c"
error ( (char *)"voidA%n", (struct ea *)( ( ((& _au0__V90 )-> _ea__O1.__C1_p = ((char *)_au2_d )), (((& _au0__V90 )))) )
#line 1117 "../../src/norm.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au2_d -> _expr__O2.__C2_tp = (struct type *)any_type ;
} }
_au1_n -> _expr__O2.__C2_tp = _au2_d -> _expr__O2.__C2_tp ;
_au1_n -> _name_n_sto = _au2_d -> _name_n_sto ;
_au2_d -> _expr__O2.__C2_tp = 0 ;
goto xx ;
}
}
_au1_n -> _expr__O2.__C2_tp = (struct type *)defa_type ;
xx :;
if (_au1_n -> _expr__O2.__C2_tp == 0 ){ 
#line 1159 "../../src/norm.c"
struct ea _au0__V91 ;

#line 1128 "../../src/norm.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"noT for %s", (struct ea *)( ( ((& _au0__V91 )-> _ea__O1.__C1_p = ((char *)_au1_n -> _expr__O3.__C3_string )),
#line 1128 "../../src/norm.c"
(((& _au0__V91 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }

#line 1134 "../../src/norm.c"
for(_au2_d = _au0_dcl ;_au2_d ;_au2_d = _au2_dx ) { 
#line 1135 "../../src/norm.c"
_au2_dx = _au2_d -> _name_n_list ;
if (_au2_d -> _expr__O2.__C2_tp ){ 
#line 1138 "../../src/norm.c"
switch (_au2_d -> _expr__O2.__C2_tp -> _node_base ){ 
#line 1139 "../../src/norm.c"
case 6 : 
#line 1140 "../../src/norm.c"
case 13 : 
#line 1144 "../../src/norm.c"
_au2_d -> _name_n_list = _au0_this ->
#line 1144 "../../src/norm.c"
_fct_argtype ;
_au0_this -> _fct_argtype = _au2_d ;
break ;
default : 
#line 1148 "../../src/norm.c"
{ 
#line 1159 "../../src/norm.c"
struct ea _au0__V92 ;

#line 1148 "../../src/norm.c"
error ( (char *)"%n inADL not inAL", (struct ea *)( ( ((& _au0__V92 )-> _ea__O1.__C1_p = ((char *)_au2_d )), (((& _au0__V92 )))) )
#line 1148 "../../src/norm.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
}
}

#line 1155 "../../src/norm.c"
for(_au1_n = _au0_this -> _fct_argtype ;_au1_n ;_au1_n = _au1_n -> _name_n_list ) { 
#line 1156 "../../src/norm.c"
if (_au1_n -> _expr__O2.__C2_tp == 0 )_au1_n -> _expr__O2.__C2_tp = (struct type *)defa_type ;
#line 1156 "../../src/norm.c"

#line 1157 "../../src/norm.c"
_au0_this -> _fct_nargs ++ ;
}
}
;
Pname cl_obj_vec ;
Pname eobj ;

#line 1164 "../../src/norm.c"
Pname _type_is_cl_obj (_au0_this )
#line 262 "../../src/cfront.h"
struct type *_au0_this ;

#line 1173 "../../src/norm.c"
{ 
#line 1174 "../../src/norm.c"
bit _au1_v ;
register Ptype _au1_t ;

#line 1174 "../../src/norm.c"
_au1_v = 0 ;
_au1_t = _au0_this ;

#line 1177 "../../src/norm.c"
eobj = 0 ;
cl_obj_vec = 0 ;
xx :
#line 1180 "../../src/norm.c"
switch (_au1_t -> _node_base ){ 
#line 1181 "../../src/norm.c"
case 97 : 
#line 1182 "../../src/norm.c"
_au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O2.__C2_tp ;
goto xx ;

#line 1185 "../../src/norm.c"
case 119 : 
#line 1186 "../../src/norm.c"
if (_au1_v ){ 
#line 1187 "../../src/norm.c"
cl_obj_vec = (((struct basetype *)_au1_t ))-> _basetype_b_name ;
return (struct name *)0 ;
}
else 
#line 1191 "../../src/norm.c"
return (((struct basetype *)_au1_t ))-> _basetype_b_name ;

#line 1193 "../../src/norm.c"
case 110 : 
#line 1194 "../../src/norm.c"
_au1_t = (((struct vec *)_au1_t ))-> _pvtyp_typ ;
_au1_v = 1 ;
goto xx ;

#line 1198 "../../src/norm.c"
case 121 : 
#line 1199 "../../src/norm.c"
eobj = (((struct basetype *)_au1_t ))-> _basetype_b_name ;
default : 
#line 1201 "../../src/norm.c"
return (struct name *)0 ;
}
}
;

/* the end */
