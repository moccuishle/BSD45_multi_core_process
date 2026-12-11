#line 1 "../../src/dcl2.c"

/* <<cfront 1.2.1 2/16/87>> */
/* < ../../src/dcl2.c */
char *_new(); char _delete(); char *_vec_new(); char _vec_delete();

#line 1 "../../src/dcl2.c"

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

#line 19 "../../src/dcl2.c"
char _classdef_dcl (_au0_this , _au0_cname , _au0_tbl )
#line 318 "../../src/cfront.h"
struct classdef *_au0_this ;

#line 19 "../../src/dcl2.c"
Pname _au0_cname ;

#line 19 "../../src/dcl2.c"
Ptable _au0_tbl ;
{ 
#line 21 "../../src/dcl2.c"
int _au1_nmem ;
Pname _au1_p ;
Pptr _au1_cct ;
Pbase _au1_bt ;
Pname _au1_px ;
Ptable _au1_btbl ;
int _au1_bvirt ;
Pclass _au1_bcl ;
int _au1_i ;
int _au1_fct_seen ;
int _au1_static_seen ;
int _au1_local ;
int _au1_scope ;
int _au1_protect ;
Pname _au1_publist ;

#line 37 "../../src/dcl2.c"
int _au1_byte_old ;
int _au1_bit_old ;
int _au1_max_old ;
int _au1_boff ;

#line 42 "../../src/dcl2.c"
int _au1_in_union ;
int _au1_usz ;
int _au1_make_ctor ;
int _au1_make_dtor ;

#line 350 "../../src/dcl2.c"
Pname _au1_pnx ;

#line 351 "../../src/dcl2.c"
struct ptr *_au0__Xthis__ctor_ptr ;

#line 30 "../../src/dcl2.c"
_au1_fct_seen = 0 ;
_au1_static_seen = 0 ;
_au1_local = (_au0_tbl != gtbl );
_au1_scope = 25 ;
_au1_protect = 0 ;
_au1_publist = 0 ;

#line 37 "../../src/dcl2.c"
_au1_byte_old = byte_offset ;
_au1_bit_old = bit_offset ;
_au1_max_old = max_align ;

#line 42 "../../src/dcl2.c"
_au1_in_union = 0 ;

#line 44 "../../src/dcl2.c"
_au1_make_ctor = 0 ;
_au1_make_dtor = 0 ;

#line 48 "../../src/dcl2.c"
if (_au0_this == 0 ){ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V10 ;

#line 48 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"0->Cdef::dcl(%p)", (struct ea *)( ( ((& _au0__V10 )-> _ea__O1.__C1_p = ((char *)_au0_tbl )), (((&
#line 48 "../../src/dcl2.c"
_au0__V10 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_this -> _node_base != 6 ){ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V11 ;

#line 49 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"Cdef::dcl(%d)", (struct ea *)( ( ((& _au0__V11 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )),
#line 49 "../../src/dcl2.c"
(((& _au0__V11 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_cname == 0 )errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"unNdC", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ,
#line 50 "../../src/dcl2.c"
(struct ea *)ea0 ) ;
if (_au0_cname -> _expr__O2.__C2_tp != (struct type *)_au0_this )errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"badCdef", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 51 "../../src/dcl2.c"
ea *)ea0 , (struct ea *)ea0 ) ;
if (_au0_tbl == 0 ){ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V12 ;

#line 52 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"Cdef::dcl(%n,0)", (struct ea *)( ( ((& _au0__V12 )-> _ea__O1.__C1_p = ((char *)_au0_cname )), (((&
#line 52 "../../src/dcl2.c"
_au0__V12 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_tbl -> _node_base != 142 ){ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V13 ;

#line 571 "../../src/dcl2.c"
struct ea _au0__V14 ;

#line 53 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"Cdef::dcl(%n,tbl=%d)", (struct ea *)( ( ((& _au0__V13 )-> _ea__O1.__C1_p = ((char *)_au0_cname )), (((&
#line 53 "../../src/dcl2.c"
_au0__V13 )))) ) , (struct ea *)( ( ((& _au0__V14 )-> _ea__O1.__C1_i = ((int )_au0_tbl -> _node_base )), (((& _au0__V14 ))))
#line 53 "../../src/dcl2.c"
) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} 
#line 55 "../../src/dcl2.c"
_au1_nmem = (_name_no_of_names ( _au0_this -> _classdef_mem_list ) + _name_no_of_names ( _au0_this -> _classdef_pubdef ) );

#line 57 "../../src/dcl2.c"
switch (_au0_this -> _classdef_csu ){ 
#line 58 "../../src/dcl2.c"
case 36 : 
#line 59 "../../src/dcl2.c"
case 167 : 
#line 60 "../../src/dcl2.c"
_au1_in_union = 1 ;
if (_au0_this -> _classdef_virt_count )error ( (char *)"virtualF in union", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 61 "../../src/dcl2.c"

#line 62 "../../src/dcl2.c"
break ;
case 6 : 
#line 64 "../../src/dcl2.c"
_au1_scope = 0 ;
if (_au0_this -> _classdef_virt_count == 0 )_au0_this -> _classdef_csu = 32 ;
}

#line 68 "../../src/dcl2.c"
if (_au0_this -> _classdef_clbase ){ 
#line 69 "../../src/dcl2.c"
if (_au0_this -> _classdef_clbase -> _node_base != 123 ){ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V15 ;

#line 69 "../../src/dcl2.c"
error ( (char *)"BC%nU", (struct ea *)( ( ((& _au0__V15 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _classdef_clbase )), (((& _au0__V15 ))))
#line 69 "../../src/dcl2.c"
) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au0_this -> _classdef_clbase = (((struct basetype *)_au0_this -> _classdef_clbase -> _expr__O2.__C2_tp ))-> _basetype_b_name ;
_au1_bcl = (((struct classdef *)_au0_this -> _classdef_clbase -> _expr__O2.__C2_tp ));
if ((_au1_bcl -> _type_defined & 3)== 0 ){ 
#line 73 "../../src/dcl2.c"
{ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V16 ;

#line 73 "../../src/dcl2.c"
error ( (char *)"BC%nU", (struct ea *)( ( ((& _au0__V16 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _classdef_clbase )), (((& _au0__V16 ))))
#line 73 "../../src/dcl2.c"
) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
goto nobase ;
} }
_au0_tbl = _au1_bcl -> _classdef_memtbl ;
if (_au0_tbl -> _node_base != 142 ){ 
#line 78 "../../src/dcl2.c"
{ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V17 ;

#line 78 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"badBC table %p", (struct ea *)( ( ((& _au0__V17 )-> _ea__O1.__C1_p = ((char *)_au0_tbl )), (((&
#line 78 "../../src/dcl2.c"
_au0__V17 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
goto nobase ;
} }
_au1_btbl = _au0_tbl ;
_au1_bvirt = _au1_bcl -> _classdef_virt_count ;
if (_au1_bcl -> _classdef_csu == 36 )error ( (char *)"C derived from union", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
#line 83 "../../src/dcl2.c"
;
if (_au1_in_union )error ( (char *)"derived union", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
if (_au0_this -> _classdef_pubbase == 0 )_au0_this -> _classdef_csu = 6 ;
_au1_boff = _au1_bcl -> _classdef_real_size ;
max_align = _type_align ( (struct type *)_au1_bcl ) ;
_au0_this -> _classdef_bit_ass = _au1_bcl -> _classdef_bit_ass ;
}
else 
#line 91 "../../src/dcl2.c"
{ 
#line 92 "../../src/dcl2.c"
nobase :
#line 93 "../../src/dcl2.c"
_au1_btbl = 0 ;
_au1_bvirt = 0 ;
_au1_boff = 0 ;
_au0_tbl = gtbl ;
while ((_au0_tbl != gtbl )&& _au0_tbl -> _table_t_name )_au0_tbl = _au0_tbl -> _table_next ;
max_align = AL_STRUCT ;
if (_au0_this -> _classdef_virt_count == 0 )_au0_this -> _classdef_bit_ass = 1 ;
}

#line 102 "../../src/dcl2.c"
( (_au0_this -> _classdef_memtbl -> _table_next = _au0_tbl )) ;
( (_au0_this -> _classdef_memtbl -> _table_t_name = _au0_cname )) ;
if (_au1_nmem )_table_grow ( _au0_this -> _classdef_memtbl , (_au1_nmem <= 2 )? 3 : _au1_nmem ) ;

#line 106 "../../src/dcl2.c"
( (cc ++ ), ((*cc )= (*(cc - 1 )))) ;
cc -> _dcl_context_not = _au0_cname ;
cc -> _dcl_context_cot = _au0_this ;

#line 110 "../../src/dcl2.c"
byte_offset = (_au1_usz = _au1_boff );
bit_offset = 0 ;

#line 113 "../../src/dcl2.c"
_au1_bt = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )119 , _au0_cname ) ;
_au1_bt -> _basetype_b_table = _au0_this -> _classdef_memtbl ;
_au0_this -> _classdef_this_type = (cc -> _dcl_context_tot = (struct type *)(_au1_cct = (struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new (
#line 115 "../../src/dcl2.c"
(long )(sizeof (struct ptr))) ), ( (Nt ++ ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), (
#line 115 "../../src/dcl2.c"
(_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)_au1_bt )), ( (_au0__Xthis__ctor_ptr -> _ptr_rdo = ((char )0 )), ((_au0__Xthis__ctor_ptr ))) ) ) ) )
#line 115 "../../src/dcl2.c"
) ));
_au1_cct -> _node_permanent = 1 ;
_au1_bt -> _node_permanent = 1 ;

#line 119 "../../src/dcl2.c"
for(_au1_p = _au0_this -> _classdef_mem_list ;_au1_p ;_au1_p = _au1_px ) { 
#line 120 "../../src/dcl2.c"
Pname _au2_m ;
_au1_px = _au1_p -> _name_n_list ;

#line 123 "../../src/dcl2.c"
switch (_au1_p -> _node_base ){ 
#line 124 "../../src/dcl2.c"
case 25 : 
#line 125 "../../src/dcl2.c"
_au1_scope = 25 ;
_au1_protect = 0 ;
goto prpr ;
case 174 : 
#line 129 "../../src/dcl2.c"
_au1_scope = 0 ;
_au1_protect = 0 ;
_au0_this -> _classdef_csu = 6 ;
goto prpr ;
case 79 : 
#line 134 "../../src/dcl2.c"
_au1_scope = 0 ;
_au1_protect = 79 ;
_au0_this -> _classdef_csu = 6 ;
prpr :
#line 139 "../../src/dcl2.c"
if (_au1_in_union ){ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V18 ;

#line 139 "../../src/dcl2.c"
error ( (char *)"%k label in unionD", (struct ea *)( ( ((& _au0__V18 )-> _ea__O1.__C1_i = ((int )_au1_p -> _node_base )), (((& _au0__V18 ))))
#line 139 "../../src/dcl2.c"
) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} continue ;
}

#line 143 "../../src/dcl2.c"
if (_au1_p -> _node_base == 175 ){ 
#line 144 "../../src/dcl2.c"
_au1_p -> _node_base = 85 ;
if (_au1_scope != 25 ){ 
#line 146 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"visibilityD not in public section", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ,
#line 146 "../../src/dcl2.c"
(struct ea *)ea0 ) ;
continue ;
}
_au1_p -> _name_n_list = _au1_publist ;
_au1_publist = _au1_p ;
continue ;
}

#line 155 "../../src/dcl2.c"
if ((_au1_scope == 0 )|| (_au1_scope == 79 ))_au0_this -> _classdef_csu = 6 ;

#line 157 "../../src/dcl2.c"
if (_au1_p -> _expr__O2.__C2_tp -> _node_base == 108 ){ 
#line 158 "../../src/dcl2.c"
Pfct _au3_f ;
Pblock _au3_b ;

#line 158 "../../src/dcl2.c"
_au3_f = (((struct fct *)_au1_p -> _expr__O2.__C2_tp ));
_au3_b = _au3_f -> _fct_body ;
_au3_f -> _fct_body = 0 ;
switch (_au1_p -> _name_n_sto ){ 
#line 162 "../../src/dcl2.c"
case 2 : 
#line 163 "../../src/dcl2.c"
case 31 : 
#line 164 "../../src/dcl2.c"
case 27 : 
#line 165 "../../src/dcl2.c"
case 14 : 
#line 166 "../../src/dcl2.c"
{ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V19 ;
#line 571 "../../src/dcl2.c"
struct ea _au0__V20 ;

#line 166 "../../src/dcl2.c"
error ( (char *)"M%n cannot be%k", (struct ea *)( ( ((& _au0__V19 )-> _ea__O1.__C1_p = ((char *)_au1_p )), (((& _au0__V19 )))) )
#line 166 "../../src/dcl2.c"
, (struct ea *)( ( ((& _au0__V20 )-> _ea__O1.__C1_i = ((int )_au1_p -> _name_n_sto )), (((& _au0__V20 )))) ) ,
#line 166 "../../src/dcl2.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
_au1_p -> _name_n_sto = 0 ;
} }
_au2_m = _name_dcl ( _au1_p , _au0_this -> _classdef_memtbl , (unsigned char )_au1_scope ) ;
_au2_m -> _name_n_protect = _au1_protect ;
if (_au3_b ){ 
#line 172 "../../src/dcl2.c"
if (_au2_m -> _expr__O2.__C2_tp -> _type_defined & 3)
#line 173 "../../src/dcl2.c"
{ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V21 ;

#line 173 "../../src/dcl2.c"
error ( (char *)"two definitions of%n", (struct ea *)( ( ((& _au0__V21 )-> _ea__O1.__C1_p = ((char *)_au2_m )), (((& _au0__V21 )))) )
#line 173 "../../src/dcl2.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if (_au1_p -> _name_where . _loc_line != _au2_m -> _name_where . _loc_line )
#line 175 "../../src/dcl2.c"
{ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V22 ;

#line 175 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"previously declared%n cannot be defined inCD", (struct ea *)( ( ((& _au0__V22 )-> _ea__O1.__C1_p = ((char *)_au1_p )), (((&
#line 175 "../../src/dcl2.c"
_au0__V22 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
#line 177 "../../src/dcl2.c"
(((struct fct *)_au2_m -> _expr__O2.__C2_tp ))-> _fct_body = _au3_b ;
}
_au1_fct_seen = 1 ;
}
else { 
#line 182 "../../src/dcl2.c"
_au2_m = _name_dcl ( _au1_p , _au0_this -> _classdef_memtbl , (unsigned char )_au1_scope ) ;
_au2_m -> _name_n_protect = _au1_protect ;
if (_au2_m ){ 
#line 185 "../../src/dcl2.c"
if (_au2_m -> _name_n_stclass == 31 ){ 
#line 186 "../../src/dcl2.c"
_au1_static_seen = 1 ;
_au2_m -> _name_n_sto = ((_au0_tbl == gtbl )? 0: 31 );
if (_au2_m -> _expr__O4.__C4_n_initializer ){ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V23 ;

#line 188 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"staticM%nWIr", (struct ea *)( ( ((& _au0__V23 )-> _ea__O1.__C1_p = ((char *)_au2_m )), (((&
#line 188 "../../src/dcl2.c"
_au0__V23 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
if (_au1_in_union ){ 
#line 191 "../../src/dcl2.c"
if (_au1_usz < byte_offset )_au1_usz = byte_offset ;
byte_offset = 0 ;
}
}
}
}

#line 200 "../../src/dcl2.c"
if (_au1_in_union )byte_offset = _au1_usz ;

#line 202 "../../src/dcl2.c"
if (_au0_this -> _classdef_virt_count || _au1_bvirt ){ 
#line 203 "../../src/dcl2.c"
Pname _au2_vp [100];
Pname _au2_nn ;

#line 206 "../../src/dcl2.c"
_au2_nn = ( _table_look ( _au0_this -> _classdef_memtbl , "_ctor", (unsigned char )0 ) ) ;
if ((_au2_nn == 0 )|| (_au2_nn -> _expr__O5.__C5_n_table != _au0_this -> _classdef_memtbl ))_au1_make_ctor = 1 ;

#line 209 "../../src/dcl2.c"
{ 
#line 210 "../../src/dcl2.c"
char _au3_s [128];
sprintf ( _au3_s , (char *)"%s__vtbl", _au0_this -> _classdef_string ) ;
{ Pname _au3_n ;

#line 212 "../../src/dcl2.c"
_au3_n = (struct name *)_name__ctor ( (struct name *)0 , _au3_s ) ;
_au3_n -> _expr__O2.__C2_tp = Pfctvec_type ;
{ Pname _au3_nn ;

#line 214 "../../src/dcl2.c"
_au3_nn = _table_insert ( gtbl , _au3_n , (unsigned char )0 ) ;
( (_au3_nn -> _name_n_used ++ )) ;
}
}
}

#line 218 "../../src/dcl2.c"
if (_au0_this -> _classdef_virt_count = _au1_bvirt )
#line 219 "../../src/dcl2.c"
for(_au1_i = 0 ;_au1_i < _au1_bvirt ;_au1_i ++ ) (_au2_vp [_au1_i ])= (_au1_bcl -> _classdef_virt_init [_au1_i ]);

#line 221 "../../src/dcl2.c"
for(_au2_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , _au1_i = 1 ) ;_au2_nn ;_au2_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , ++ _au1_i ) ) {
#line 221 "../../src/dcl2.c"

#line 222 "../../src/dcl2.c"
switch (_au2_nn -> _expr__O2.__C2_tp -> _node_base ){ 
#line 223 "../../src/dcl2.c"
case 108 : 
#line 224 "../../src/dcl2.c"
{ Pfct _au5_f ;

#line 224 "../../src/dcl2.c"
_au5_f = (((struct fct *)_au2_nn -> _expr__O2.__C2_tp ));
if (_au1_bvirt ){ 
#line 226 "../../src/dcl2.c"
Pname _au6_vn ;

#line 229 "../../src/dcl2.c"
Pfct _au7_vnf ;

#line 226 "../../src/dcl2.c"
_au6_vn = _table_look ( _au1_btbl , _au2_nn -> _expr__O3.__C3_string , (unsigned char )0 ) ;
if (_au6_vn ){ 
#line 228 "../../src/dcl2.c"
if (_au6_vn -> _expr__O5.__C5_n_table == gtbl )goto vvv ;
;
switch (_au6_vn -> _expr__O2.__C2_tp -> _node_base ){ 
#line 231 "../../src/dcl2.c"
case 108 : 
#line 232 "../../src/dcl2.c"
_au7_vnf = (((struct fct *)_au6_vn -> _expr__O2.__C2_tp ));
if (_au7_vnf -> _fct_f_virtual ){ 
#line 234 "../../src/dcl2.c"
if (_type_check ( (struct type *)_au7_vnf , (struct type *)_au5_f , (unsigned char )0 ) ){ 
#line 571 "../../src/dcl2.c"
struct
#line 571 "../../src/dcl2.c"
ea _au0__V24 ;

#line 571 "../../src/dcl2.c"
struct ea _au0__V25 ;

#line 571 "../../src/dcl2.c"
struct ea _au0__V26 ;

#line 234 "../../src/dcl2.c"
error ( (char *)"virtual%nT mismatch:%t and%t", (struct ea *)( ( ((& _au0__V24 )-> _ea__O1.__C1_p = ((char *)_au2_nn )), (((& _au0__V24 )))) )
#line 234 "../../src/dcl2.c"
, (struct ea *)( ( ((& _au0__V25 )-> _ea__O1.__C1_p = ((char *)_au5_f )), (((& _au0__V25 )))) ) , (struct
#line 234 "../../src/dcl2.c"
ea *)( ( ((& _au0__V26 )-> _ea__O1.__C1_p = ((char *)_au7_vnf )), (((& _au0__V26 )))) ) , (struct ea *)ea0 ) ;
#line 234 "../../src/dcl2.c"
} 
#line 235 "../../src/dcl2.c"
_au5_f -> _fct_f_virtual = _au7_vnf -> _fct_f_virtual ;
(_au2_vp [_au5_f -> _fct_f_virtual - 1 ])= _au2_nn ;
}
else 
#line 239 "../../src/dcl2.c"
goto vvv ;
break ;
case 76 : 
#line 242 "../../src/dcl2.c"
{ Pgen _au9_g ;

#line 242 "../../src/dcl2.c"
_au9_g = (((struct gen *)_au6_vn -> _expr__O2.__C2_tp ));
if (_au5_f -> _fct_f_virtual || (((struct fct *)_au9_g -> _gen_fct_list -> _name_list_f -> _expr__O2.__C2_tp ))-> _fct_f_virtual )
#line 245 "../../src/dcl2.c"
{ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V27 ;

#line 245 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"virtual%n overloaded inBC but not in derivedC", (struct ea *)( ( ((& _au0__V27 )-> _ea__O1.__C1_p = ((char *)_au2_nn )), (((&
#line 245 "../../src/dcl2.c"
_au0__V27 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} break ;
}
default : 
#line 249 "../../src/dcl2.c"
goto vvv ;
}
}
else 
#line 253 "../../src/dcl2.c"
goto vvv ;
}
else { 
#line 256 "../../src/dcl2.c"
vvv :
#line 258 "../../src/dcl2.c"
if (_au5_f -> _fct_f_virtual ){ 
#line 259 "../../src/dcl2.c"
_au5_f -> _fct_f_virtual = (++ _au0_this -> _classdef_virt_count );
switch (_au5_f -> _fct_f_virtual ){ 
#line 261 "../../src/dcl2.c"
case 1 : 
#line 262 "../../src/dcl2.c"
{ Pname _au9_vpn ;

#line 262 "../../src/dcl2.c"
_au9_vpn = (struct name *)_name__ctor ( (struct name *)0 , "_vptr") ;
_au9_vpn -> _expr__O2.__C2_tp = Pfctvec_type ;
(_name_dcl ( _au9_vpn , _au0_this -> _classdef_memtbl , (unsigned char )25 ) );
_name__dtor ( _au9_vpn , 1) ;
}
default : 
#line 268 "../../src/dcl2.c"
(_au2_vp [_au5_f -> _fct_f_virtual - 1 ])= _au2_nn ;
}
}
}
break ;
}

#line 275 "../../src/dcl2.c"
case 76 : 
#line 276 "../../src/dcl2.c"
{ Plist _au5_gl ;
Pgen _au5_g ;

#line 277 "../../src/dcl2.c"
_au5_g = (((struct gen *)_au2_nn -> _expr__O2.__C2_tp ));

#line 279 "../../src/dcl2.c"
if (_au1_bvirt ){ 
#line 280 "../../src/dcl2.c"
Pname _au6_vn ;
Pgen _au6_g2 ;
Pfct _au6_f2 ;

#line 280 "../../src/dcl2.c"
_au6_vn = _table_look ( _au1_btbl , _au2_nn -> _expr__O3.__C3_string , (unsigned char )0 ) ;

#line 283 "../../src/dcl2.c"
if (_au6_vn ){ 
#line 285 "../../src/dcl2.c"
if (_au6_vn -> _expr__O5.__C5_n_table == gtbl )goto ovvv ;
switch (_au6_vn -> _expr__O2.__C2_tp -> _node_base ){ 
#line 287 "../../src/dcl2.c"
default : 
#line 288 "../../src/dcl2.c"
goto ovvv ;
case 108 : 
#line 290 "../../src/dcl2.c"
_au6_f2 = (((struct fct *)_au6_vn -> _expr__O2.__C2_tp ));
if (_au6_f2 -> _fct_f_virtual || (((struct fct *)_au5_g -> _gen_fct_list -> _name_list_f -> _expr__O2.__C2_tp ))-> _fct_f_virtual )
#line 293 "../../src/dcl2.c"
{ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V28 ;

#line 293 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"virtual%n overloaded in derivedC but not inBC", (struct ea *)( ( ((& _au0__V28 )-> _ea__O1.__C1_p = ((char *)_au2_nn )), (((&
#line 293 "../../src/dcl2.c"
_au0__V28 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} break ;
case 76 : 
#line 296 "../../src/dcl2.c"
_au6_g2 = (((struct gen *)_au6_vn -> _expr__O2.__C2_tp ));

#line 298 "../../src/dcl2.c"
for(_au5_gl = _au5_g -> _gen_fct_list ;_au5_gl ;_au5_gl = _au5_gl -> _name_list_l ) { 
#line 299 "../../src/dcl2.c"
Pname _au9_fn ;
Pfct _au9_f ;
Pname _au9_vn2 ;

#line 299 "../../src/dcl2.c"
_au9_fn = _au5_gl -> _name_list_f ;
_au9_f = (((struct fct *)_au9_fn -> _expr__O2.__C2_tp ));
_au9_vn2 = _gen_find ( _au6_g2 , _au9_f , (char )0 ) ;

#line 303 "../../src/dcl2.c"
if (_au9_vn2 == 0 ){ 
#line 304 "../../src/dcl2.c"
if (_au9_f -> _fct_f_virtual ){ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V29 ;

#line 304 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"virtual overloaded%n not found inBC", (struct ea *)( ( ((& _au0__V29 )-> _ea__O1.__C1_p = ((char *)_au9_fn )), (((&
#line 304 "../../src/dcl2.c"
_au0__V29 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else { 
#line 307 "../../src/dcl2.c"
Pfct _au10_vn2f ;

#line 307 "../../src/dcl2.c"
_au10_vn2f = (((struct fct *)_au9_vn2 -> _expr__O2.__C2_tp ));
if (_au10_vn2f -> _fct_f_virtual ){ 
#line 309 "../../src/dcl2.c"
_au9_f -> _fct_f_virtual = _au10_vn2f -> _fct_f_virtual ;
(_au2_vp [_au9_f -> _fct_f_virtual - 1 ])= _au9_fn ;
}
}
}
break ;
}
}
else 
#line 318 "../../src/dcl2.c"
goto ovvv ;
}
else { 
#line 321 "../../src/dcl2.c"
ovvv :
#line 322 "../../src/dcl2.c"
for(_au5_gl = _au5_g -> _gen_fct_list ;_au5_gl ;_au5_gl = _au5_gl -> _name_list_l ) { 
#line 323 "../../src/dcl2.c"
Pname _au7_fn ;
Pfct _au7_f ;

#line 323 "../../src/dcl2.c"
_au7_fn = _au5_gl -> _name_list_f ;
_au7_f = (((struct fct *)_au7_fn -> _expr__O2.__C2_tp ));

#line 327 "../../src/dcl2.c"
if (_au7_f -> _fct_f_virtual ){ 
#line 328 "../../src/dcl2.c"
_au7_f -> _fct_f_virtual = (++ _au0_this -> _classdef_virt_count );
switch (_au7_f -> _fct_f_virtual ){ 
#line 330 "../../src/dcl2.c"
case 1 : 
#line 331 "../../src/dcl2.c"
{ Pname _au10_vpn ;

#line 331 "../../src/dcl2.c"
_au10_vpn = (struct name *)_name__ctor ( (struct name *)0 , "_vptr") ;
_au10_vpn -> _expr__O2.__C2_tp = Pfctvec_type ;
(_name_dcl ( _au10_vpn , _au0_this -> _classdef_memtbl , (unsigned char )0 ) );
_name__dtor ( _au10_vpn , 1) ;
}
default : 
#line 337 "../../src/dcl2.c"
(_au2_vp [_au7_f -> _fct_f_virtual - 1 ])= _au7_fn ;
}
}
}
}
break ;
}
}
}
_au0_this -> _classdef_virt_init = (((struct name **)_new ( (long )((sizeof (struct name *))* _au0_this -> _classdef_virt_count )) ));
for(_au1_i = 0 ;_au1_i < _au0_this -> _classdef_virt_count ;_au1_i ++ ) (_au0_this -> _classdef_virt_init [_au1_i ])= (_au2_vp [_au1_i ]);
}

#line 350 "../../src/dcl2.c"
;
for(_au1_p = _au1_publist ;_au1_p ;_au1_p = _au1_pnx ) { 
#line 352 "../../src/dcl2.c"
char *_au2_qs ;
char *_au2_ms ;
Pname _au2_cx ;
Ptable _au2_ctbl ;
Pname _au2_mx ;

#line 352 "../../src/dcl2.c"
_au2_qs = _au1_p -> _name__O6.__C6_n_qualifier -> _expr__O3.__C3_string ;
_au2_ms = _au1_p -> _expr__O3.__C3_string ;

#line 357 "../../src/dcl2.c"
_au1_pnx = _au1_p -> _name_n_list ;

#line 359 "../../src/dcl2.c"
if (strcmp ( (char *)_au2_ms , (char *)_au2_qs ) == 0 )_au2_ms = "_ctor";

#line 361 "../../src/dcl2.c"
for(_au2_cx = _au0_this -> _classdef_clbase ;_au2_cx ;_au2_cx = (((struct classdef *)_au2_cx -> _expr__O2.__C2_tp ))-> _classdef_clbase ) { 
#line 362 "../../src/dcl2.c"
if (strcmp ( (char *)_au2_cx -> _expr__O3.__C3_string , (char
#line 362 "../../src/dcl2.c"
*)_au2_qs ) == 0 )goto ok ;
}
{ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V30 ;

#line 364 "../../src/dcl2.c"
error ( (char *)"publicQr %s not aBC", (struct ea *)( ( ((& _au0__V30 )-> _ea__O1.__C1_p = ((char *)_au2_qs )), (((& _au0__V30 )))) )
#line 364 "../../src/dcl2.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
continue ;
ok :
#line 367 "../../src/dcl2.c"
_au2_ctbl = (((struct classdef *)_au2_cx -> _expr__O2.__C2_tp ))-> _classdef_memtbl ;
_au2_mx = _table_lookc ( _au2_ctbl , _au2_ms , (unsigned char )0 ) ;

#line 370 "../../src/dcl2.c"
if (Ebase ){ 
#line 371 "../../src/dcl2.c"
if (! _classdef_has_friend ( Ebase , cc -> _dcl_context_nof ) ){ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V31 ;

#line 371 "../../src/dcl2.c"
error ( (char *)"QdMN%n is in privateBC", (struct ea *)( ( ((& _au0__V31 )-> _ea__O1.__C1_p = ((char *)_au1_p )), (((& _au0__V31 )))) )
#line 371 "../../src/dcl2.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else if (Epriv ){ 
#line 374 "../../src/dcl2.c"
if ((! _classdef_has_friend ( Epriv , cc -> _dcl_context_nof ) )&& (! (_au2_mx -> _name_n_protect &&
#line 374 "../../src/dcl2.c"
_classdef_baseofFPCname___ ( Epriv , cc -> _dcl_context_nof ) )))
#line 375 "../../src/dcl2.c"
{ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V32 ;

#line 375 "../../src/dcl2.c"
error ( (char *)"QdMN%n is private", (struct ea *)( ( ((& _au0__V32 )-> _ea__O1.__C1_p = ((char *)_au1_p )), (((& _au0__V32 )))) )
#line 375 "../../src/dcl2.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }

#line 378 "../../src/dcl2.c"
if (_au2_mx == 0 ){ 
#line 379 "../../src/dcl2.c"
{ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V33 ;

#line 571 "../../src/dcl2.c"
struct ea _au0__V34 ;

#line 379 "../../src/dcl2.c"
error ( (char *)"C%n does not have aM %s", (struct ea *)( ( ((& _au0__V33 )-> _ea__O1.__C1_p = ((char *)_au2_cx )), (((& _au0__V33 )))) )
#line 379 "../../src/dcl2.c"
, (struct ea *)( ( ((& _au0__V34 )-> _ea__O1.__C1_p = ((char *)_au1_p -> _expr__O3.__C3_string )), (((& _au0__V34 )))) ) ,
#line 379 "../../src/dcl2.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
_au1_p -> _expr__O2.__C2_tp = (struct type *)any_type ;
} }
else { 
#line 383 "../../src/dcl2.c"
if (_au2_mx -> _expr__O2.__C2_tp -> _node_base == 76 ){ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V35 ;

#line 383 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"public specification of overloaded%n", (struct ea *)( ( ((& _au0__V35 )-> _ea__O1.__C1_p = ((char *)_au2_mx )), (((&
#line 383 "../../src/dcl2.c"
_au0__V35 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_p -> _node_base = 25 ;
}

#line 387 "../../src/dcl2.c"
_au1_p -> _name__O6.__C6_n_qualifier = _au2_mx ;
(_table_insert ( _au0_this -> _classdef_memtbl , _au1_p , (unsigned char )0 ) );

#line 390 "../../src/dcl2.c"
if (Nold ){ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V36 ;

#line 390 "../../src/dcl2.c"
error ( (char *)"twoDs of CM%n", (struct ea *)( ( ((& _au0__V36 )-> _ea__O1.__C1_p = ((char *)_au1_p )), (((& _au0__V36 )))) )
#line 390 "../../src/dcl2.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} } }

#line 393 "../../src/dcl2.c"
if (bit_offset )byte_offset += ((bit_offset / BI_IN_BYTE )+ 1 );
_au0_this -> _classdef_real_size = byte_offset ;

#line 396 "../../src/dcl2.c"
if (byte_offset < SZ_STRUCT )byte_offset = SZ_STRUCT ;
{ int _au1_waste ;

#line 397 "../../src/dcl2.c"
_au1_waste = (byte_offset % max_align );
if (_au1_waste )byte_offset += (max_align - _au1_waste );

#line 400 "../../src/dcl2.c"
_au0_this -> _classdef_obj_size = byte_offset ;
_au0_this -> _classdef_obj_align = max_align ;

#line 403 "../../src/dcl2.c"
if (( _table_look ( _au0_this -> _classdef_memtbl , "_dtor", (unsigned char )0 ) ) && (( _table_look ( _au0_this ->
#line 403 "../../src/dcl2.c"
_classdef_memtbl , "_ctor", (unsigned char )0 ) ) == 0 ))
#line 404 "../../src/dcl2.c"
{ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V37 ;

#line 404 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%s has destructor but noK", (struct ea *)( ( ((& _au0__V37 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _classdef_string )),
#line 404 "../../src/dcl2.c"
(((& _au0__V37 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} 
#line 406 "../../src/dcl2.c"
{ 
#line 407 "../../src/dcl2.c"
Pname _au2_m ;
Pclass _au2_oc ;
Pname _au2_ct ;
Pname _au2_dt ;
int _au2_un ;

#line 408 "../../src/dcl2.c"
_au2_oc = _au0_this -> _classdef_in_class ;
_au2_ct = ( _table_look ( _au0_this -> _classdef_memtbl , "_ctor", (unsigned char )0 ) ) ;
_au2_dt = ( _table_look ( _au0_this -> _classdef_memtbl , "_dtor", (unsigned char )0 ) ) ;
_au2_un = (_au0_this -> _classdef_csu == 36 );

#line 413 "../../src/dcl2.c"
if (_au2_ct && (_au2_ct -> _expr__O5.__C5_n_table != _au0_this -> _classdef_memtbl ))_au2_ct = 0 ;
if (_au2_dt && (_au2_dt -> _expr__O5.__C5_n_table != _au0_this -> _classdef_memtbl ))_au2_dt = 0 ;

#line 416 "../../src/dcl2.c"
if (((_au2_ct == 0 )|| (_au2_dt == 0 ))|| _au2_un )
#line 417 "../../src/dcl2.c"
for(_au2_m = _table_get_mem ( _au0_this -> _classdef_memtbl , _au1_i = 1 ) ;_au2_m ;_au2_m = _table_get_mem ( _au0_this ->
#line 417 "../../src/dcl2.c"
_classdef_memtbl , ++ _au1_i ) ) { 
#line 419 "../../src/dcl2.c"
Ptype _au3_t ;

#line 419 "../../src/dcl2.c"
_au3_t = _au2_m -> _expr__O2.__C2_tp ;
switch (_au3_t -> _node_base ){ 
#line 421 "../../src/dcl2.c"
default : 
#line 422 "../../src/dcl2.c"
if ((_au2_ct == 0 )&& (_au2_m -> _name_n_stclass != 13 )){ 
#line 423 "../../src/dcl2.c"
if (_type_is_ref ( _au3_t )
#line 423 "../../src/dcl2.c"
){ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V38 ;

#line 571 "../../src/dcl2.c"
struct ea _au0__V39 ;

#line 423 "../../src/dcl2.c"
error ( (char *)"R%n inC %sWoutK", (struct ea *)( ( ((& _au0__V38 )-> _ea__O1.__C1_p = ((char *)_au2_m )), (((& _au0__V38 )))) )
#line 423 "../../src/dcl2.c"
, (struct ea *)( ( ((& _au0__V39 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _classdef_string )), (((& _au0__V39 )))) ) ,
#line 423 "../../src/dcl2.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_type_tconst ( _au3_t ) && (vec_const == 0 )){ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V40 ;

#line 571 "../../src/dcl2.c"
struct ea _au0__V41 ;

#line 424 "../../src/dcl2.c"
error ( (char *)"constant%n inC %sWoutK", (struct ea *)( ( ((& _au0__V40 )-> _ea__O1.__C1_p = ((char *)_au2_m )), (((& _au0__V40 )))) )
#line 424 "../../src/dcl2.c"
, (struct ea *)( ( ((& _au0__V41 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _classdef_string )), (((& _au0__V41 )))) ) ,
#line 424 "../../src/dcl2.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
break ;
case 108 : 
#line 428 "../../src/dcl2.c"
case 76 : 
#line 429 "../../src/dcl2.c"
case 6 : 
#line 430 "../../src/dcl2.c"
case 13 : 
#line 431 "../../src/dcl2.c"
continue ;
case 110 : 
#line 433 "../../src/dcl2.c"
break ;
}
{ Pname _au3_cn ;

#line 435 "../../src/dcl2.c"
_au3_cn = _type_is_cl_obj ( _au3_t ) ;
if (_au3_cn == 0 )_au3_cn = cl_obj_vec ;
if (_au3_cn == 0 )continue ;

#line 439 "../../src/dcl2.c"
{ Pclass _au3_cl ;

#line 439 "../../src/dcl2.c"
_au3_cl = (((struct classdef *)_au3_cn -> _expr__O2.__C2_tp ));
if (_au3_cl -> _classdef_bit_ass == 0 )_au0_this -> _classdef_bit_ass = 0 ;

#line 442 "../../src/dcl2.c"
{ Pname _au3_ctor ;
Pname _au3_dtor ;

#line 442 "../../src/dcl2.c"
_au3_ctor = ( _table_look ( _au3_cl -> _classdef_memtbl , "_ctor", (unsigned char )0 ) ) ;
_au3_dtor = ( _table_look ( _au3_cl -> _classdef_memtbl , "_dtor", (unsigned char )0 ) ) ;

#line 445 "../../src/dcl2.c"
if (_au3_ctor ){ 
#line 446 "../../src/dcl2.c"
if (_au2_m -> _name_n_stclass == 31 )
#line 447 "../../src/dcl2.c"
{ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V42 ;

#line 571 "../../src/dcl2.c"
struct ea _au0__V43 ;

#line 447 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"staticM%n ofC%nWK", (struct ea *)( ( ((& _au0__V42 )-> _ea__O1.__C1_p = ((char *)_au2_m )), (((&
#line 447 "../../src/dcl2.c"
_au0__V42 )))) ) , (struct ea *)( ( ((& _au0__V43 )-> _ea__O1.__C1_p = ((char *)_au3_cn )), (((& _au0__V43 )))) )
#line 447 "../../src/dcl2.c"
, (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if (_au2_un )
#line 449 "../../src/dcl2.c"
{ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V44 ;

#line 571 "../../src/dcl2.c"
struct ea _au0__V45 ;

#line 449 "../../src/dcl2.c"
error ( (char *)"M%n ofC%nWK in union", (struct ea *)( ( ((& _au0__V44 )-> _ea__O1.__C1_p = ((char *)_au2_m )), (((& _au0__V44 )))) )
#line 449 "../../src/dcl2.c"
, (struct ea *)( ( ((& _au0__V45 )-> _ea__O1.__C1_p = ((char *)_au3_cn )), (((& _au0__V45 )))) ) , (struct
#line 449 "../../src/dcl2.c"
ea *)ea0 , (struct ea *)ea0 ) ;
} else if (_au2_ct == 0 )_au1_make_ctor = 1 ;
}

#line 453 "../../src/dcl2.c"
if (_au3_dtor ){ 
#line 454 "../../src/dcl2.c"
if (_au2_m -> _name_n_stclass == 31 )
#line 455 "../../src/dcl2.c"
{ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V46 ;

#line 571 "../../src/dcl2.c"
struct ea _au0__V47 ;

#line 455 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"staticM%n ofC%nW destructor", (struct ea *)( ( ((& _au0__V46 )-> _ea__O1.__C1_p = ((char *)_au2_m )), (((&
#line 455 "../../src/dcl2.c"
_au0__V46 )))) ) , (struct ea *)( ( ((& _au0__V47 )-> _ea__O1.__C1_p = ((char *)_au3_cn )), (((& _au0__V47 )))) )
#line 455 "../../src/dcl2.c"
, (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if (_au2_un )
#line 457 "../../src/dcl2.c"
{ 
#line 571 "../../src/dcl2.c"
struct ea _au0__V48 ;

#line 571 "../../src/dcl2.c"
struct ea _au0__V49 ;

#line 457 "../../src/dcl2.c"
error ( (char *)"M%n ofC%nW destructor in union", (struct ea *)( ( ((& _au0__V48 )-> _ea__O1.__C1_p = ((char *)_au2_m )), (((& _au0__V48 )))) )
#line 457 "../../src/dcl2.c"
, (struct ea *)( ( ((& _au0__V49 )-> _ea__O1.__C1_p = ((char *)_au3_cn )), (((& _au0__V49 )))) ) , (struct
#line 457 "../../src/dcl2.c"
ea *)ea0 , (struct ea *)ea0 ) ;
} else if (_au2_dt == 0 )_au1_make_dtor = 1 ;
}
}
}
}
}
}

#line 463 "../../src/dcl2.c"
if (_au1_make_ctor ){ 
#line 464 "../../src/dcl2.c"
Pname _au2_ct ;

#line 464 "../../src/dcl2.c"
_au2_ct = ( _table_look ( _au0_this -> _classdef_memtbl , "_ctor", (unsigned char )0 ) ) ;
if ((_au2_ct == 0 )|| (_au2_ct -> _expr__O5.__C5_n_table != _au0_this -> _classdef_memtbl )){ 
#line 468 "../../src/dcl2.c"
if (_au2_ct && (_classdef_has_ictor ( _au0_this ) == 0 )){ 
#line 571 "../../src/dcl2.c"
struct
#line 571 "../../src/dcl2.c"
ea _au0__V50 ;

#line 571 "../../src/dcl2.c"
struct ea _au0__V51 ;

#line 468 "../../src/dcl2.c"
error ( (char *)"%k %s needs aK", (struct ea *)( ( ((& _au0__V50 )-> _ea__O1.__C1_i = ((int )_au0_this -> _classdef_csu )), (((& _au0__V50 ))))
#line 468 "../../src/dcl2.c"
) , (struct ea *)( ( ((& _au0__V51 )-> _ea__O1.__C1_p = ((char *)_au0_this -> _classdef_string )), (((& _au0__V51 )))) )
#line 468 "../../src/dcl2.c"
, (struct ea *)ea0 , (struct ea *)ea0 ) ;
} { Pname _au3_n ;
Pfct _au3_f ;

#line 469 "../../src/dcl2.c"
_au3_n = (struct name *)_name__ctor ( (struct name *)0 , _au0_this -> _classdef_string ) ;
_au3_f = (struct fct *)_fct__ctor ( (struct fct *)0 , (struct type *)defa_type , (struct name *)0 , (unsigned char )1 ) ;
_au3_n -> _expr__O2.__C2_tp = (struct type *)_au3_f ;
_au3_n -> _name_n_oper = 123 ;
{ Pname _au3_m ;

#line 474 "../../src/dcl2.c"
struct block *_au0__Xthis__ctor_block ;

#line 473 "../../src/dcl2.c"
_au3_m = _name_dcl ( _au3_n , _au0_this -> _classdef_memtbl , (unsigned char )25 ) ;
(((struct fct *)_au3_m -> _expr__O2.__C2_tp ))-> _fct_body = (struct block *)( (_au0__Xthis__ctor_block = 0 ), ( ( (_au0__Xthis__ctor_block = 0 ), (_au0__Xthis__ctor_block = (struct
#line 474 "../../src/dcl2.c"
block *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_block ), (unsigned char )116 , curloc , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_block -> _stmt__O7.__C7_d =
#line 474 "../../src/dcl2.c"
((struct name *)0 )), ((_au0__Xthis__ctor_block ))) ) ) ;
}
}
}
}

#line 478 "../../src/dcl2.c"
if (_au1_make_dtor && (( _table_look ( _au0_this -> _classdef_memtbl , "_dtor", (unsigned char )0 ) ) == 0 )){ 
#line 480 "../../src/dcl2.c"
Pname _au2_n ;
#line 480 "../../src/dcl2.c"

#line 481 "../../src/dcl2.c"
Pfct _au2_f ;

#line 480 "../../src/dcl2.c"
_au2_n = (struct name *)_name__ctor ( (struct name *)0 , _au0_this -> _classdef_string ) ;
_au2_f = (struct fct *)_fct__ctor ( (struct fct *)0 , (struct type *)defa_type , (struct name *)0 , (unsigned char )1 ) ;
_au2_n -> _expr__O2.__C2_tp = (struct type *)_au2_f ;
_au2_n -> _name_n_oper = 162 ;
{ Pname _au2_m ;

#line 485 "../../src/dcl2.c"
struct block *_au0__Xthis__ctor_block ;

#line 484 "../../src/dcl2.c"
_au2_m = _name_dcl ( _au2_n , _au0_this -> _classdef_memtbl , (unsigned char )25 ) ;
(((struct fct *)_au2_m -> _expr__O2.__C2_tp ))-> _fct_body = (struct block *)( (_au0__Xthis__ctor_block = 0 ), ( ( (_au0__Xthis__ctor_block = 0 ), (_au0__Xthis__ctor_block = (struct
#line 485 "../../src/dcl2.c"
block *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_block ), (unsigned char )116 , curloc , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_block -> _stmt__O7.__C7_d =
#line 485 "../../src/dcl2.c"
((struct name *)0 )), ((_au0__Xthis__ctor_block ))) ) ) ;
}
}
_au0_this -> _type_defined |= 01 ;

#line 490 "../../src/dcl2.c"
{ Pname _au1_it ;

#line 490 "../../src/dcl2.c"
_au1_it = ( _au0_this -> _classdef_itor ) ;
for(_au1_p = _table_get_mem ( _au0_this -> _classdef_memtbl , _au1_i = 1 ) ;_au1_p ;_au1_p = _table_get_mem ( _au0_this -> _classdef_memtbl , ++ _au1_i ) ) {
#line 491 "../../src/dcl2.c"

#line 494 "../../src/dcl2.c"
switch (_au1_p -> _expr__O2.__C2_tp -> _node_base ){ 
#line 495 "../../src/dcl2.c"
case 108 : 
#line 496 "../../src/dcl2.c"
{ Pfct _au4_f ;

#line 496 "../../src/dcl2.c"
_au4_f = (((struct fct *)_au1_p -> _expr__O2.__C2_tp ));
if (_au4_f -> _fct_body ){ 
#line 498 "../../src/dcl2.c"
_au4_f -> _fct_f_inline = 1 ;
_au1_p -> _name_n_sto = 31 ;
_fct_dcl ( _au4_f , _au1_p ) ;
}

#line 505 "../../src/dcl2.c"
break ;
}
case 76 : 
#line 508 "../../src/dcl2.c"
{ Pgen _au4_g ;

#line 508 "../../src/dcl2.c"
_au4_g = (((struct gen *)_au1_p -> _expr__O2.__C2_tp ));
{ Plist _au4_gl ;

#line 509 "../../src/dcl2.c"
_au4_gl = _au4_g -> _gen_fct_list ;

#line 509 "../../src/dcl2.c"
for(;_au4_gl ;_au4_gl = _au4_gl -> _name_list_l ) { 
#line 510 "../../src/dcl2.c"
Pname _au5_n ;
Pfct _au5_f ;

#line 510 "../../src/dcl2.c"
_au5_n = _au4_gl -> _name_list_f ;
_au5_f = (((struct fct *)_au5_n -> _expr__O2.__C2_tp ));
if (_au5_f -> _fct_body ){ 
#line 513 "../../src/dcl2.c"
_au5_f -> _fct_f_inline = 1 ;
_au5_n -> _name_n_sto = 31 ;
_fct_dcl ( _au5_f , _au5_n ) ;
}
}
}
}
}
}

#line 526 "../../src/dcl2.c"
{ Plist _au1_fl ;

#line 526 "../../src/dcl2.c"
_au1_fl = _au0_this -> _classdef_friend_list ;

#line 526 "../../src/dcl2.c"
for(;_au1_fl ;_au1_fl = _au1_fl -> _name_list_l ) { 
#line 527 "../../src/dcl2.c"
Pname _au2_p ;

#line 527 "../../src/dcl2.c"
_au2_p = _au1_fl -> _name_list_f ;
switch (_au2_p -> _expr__O2.__C2_tp -> _node_base ){ 
#line 529 "../../src/dcl2.c"
case 108 : 
#line 530 "../../src/dcl2.c"
{ Pfct _au4_f ;

#line 530 "../../src/dcl2.c"
_au4_f = (((struct fct *)_au2_p -> _expr__O2.__C2_tp ));

#line 536 "../../src/dcl2.c"
if (_au4_f -> _fct_body && ((_au4_f -> _type_defined & 3)== 0 ))
#line 537 "../../src/dcl2.c"
{ 
#line 538 "../../src/dcl2.c"
_au4_f -> _fct_f_inline = 1 ;
_au2_p -> _name_n_sto = 31 ;
_fct_dcl ( _au4_f , _au2_p ) ;
}
break ;
}
case 76 : 
#line 545 "../../src/dcl2.c"
{ Pgen _au4_g ;
Plist _au4_gl ;

#line 545 "../../src/dcl2.c"
_au4_g = (((struct gen *)_au2_p -> _expr__O2.__C2_tp ));

#line 547 "../../src/dcl2.c"
for(_au4_gl = _au4_g -> _gen_fct_list ;_au4_gl ;_au4_gl = _au4_gl -> _name_list_l ) { 
#line 548 "../../src/dcl2.c"
Pname _au5_n ;
Pfct _au5_f ;

#line 548 "../../src/dcl2.c"
_au5_n = _au4_gl -> _name_list_f ;
_au5_f = (((struct fct *)_au5_n -> _expr__O2.__C2_tp ));

#line 555 "../../src/dcl2.c"
if (_au5_f -> _fct_body && ((_au5_f -> _type_defined & 3)== 0 ))
#line 556 "../../src/dcl2.c"
{ 
#line 557 "../../src/dcl2.c"
_au5_f -> _fct_f_inline = 1 ;
_au5_n -> _name_n_sto = 31 ;
_fct_dcl ( _au5_f , _au5_n ) ;
}
}
}
}
}

#line 566 "../../src/dcl2.c"
byte_offset = _au1_byte_old ;
bit_offset = _au1_bit_old ;
max_align = _au1_max_old ;

#line 570 "../../src/dcl2.c"
( (cc -- )) ;
}
}
}
}
;

#line 573 "../../src/dcl2.c"
char _enumdef_dcl (_au0_this , _au0__A52 , _au0_tbl )
#line 275 "../../src/cfront.h"
struct enumdef *_au0_this ;

#line 573 "../../src/dcl2.c"
Pname _au0__A52 ;

#line 573 "../../src/dcl2.c"
Ptable _au0_tbl ;
{ 
#line 576 "../../src/dcl2.c"
int _au1_nmem ;
Pname _au1_p ;
Pname _au1_ns ;
Pname _au1_nl ;
int _au1_enum_old ;

#line 586 "../../src/dcl2.c"
Pname _au1_px ;

#line 576 "../../src/dcl2.c"
_au1_nmem = _name_no_of_names ( _au0_this -> _enumdef_mem ) ;

#line 578 "../../src/dcl2.c"
_au1_ns = 0 ;
_au1_nl = 0 ;
_au1_enum_old = enum_count ;
_au0_this -> _enumdef_no_of_enumerators = _au1_nmem ;

#line 583 "../../src/dcl2.c"
enum_count = 0 ;

#line 585 "../../src/dcl2.c"
if (_au0_this == 0 ){ 
#line 622 "../../src/dcl2.c"
struct ea _au0__V53 ;

#line 585 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"0->enumdef::dcl(%p)", (struct ea *)( ( ((& _au0__V53 )-> _ea__O1.__C1_p = ((char *)_au0_tbl )), (((&
#line 585 "../../src/dcl2.c"
_au0__V53 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} ;
for(( (_au1_p = _au0_this -> _enumdef_mem ), (_au0_this -> _enumdef_mem = 0 )) ;_au1_p ;_au1_p = _au1_px ) { 
#line 588 "../../src/dcl2.c"
Pname _au2_nn ;
_au1_px = _au1_p -> _name_n_list ;
if (_au1_p -> _expr__O4.__C4_n_initializer ){ 
#line 591 "../../src/dcl2.c"
Pexpr _au3_i ;

#line 591 "../../src/dcl2.c"
_au3_i = _expr_typ ( _au1_p -> _expr__O4.__C4_n_initializer , _au0_tbl ) ;
Neval = 0 ;
enum_count = _expr_eval ( _au3_i ) ;
if (Neval ){ 
#line 622 "../../src/dcl2.c"
struct ea _au0__V54 ;

#line 594 "../../src/dcl2.c"
error ( (char *)"%s", (struct ea *)( ( ((& _au0__V54 )-> _ea__O1.__C1_p = ((char *)Neval )), (((& _au0__V54 )))) )
#line 594 "../../src/dcl2.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au3_i && (_au3_i -> _node_permanent == 0 ))_expr_del ( _au3_i ) ;
_au1_p -> _expr__O4.__C4_n_initializer = 0 ;
}
_au1_p -> _name_n_evaluated = 1 ;
_au1_p -> _name_n_val = (enum_count ++ );
_au2_nn = _table_insert ( _au0_tbl , _au1_p , (unsigned char )0 ) ;
if (Nold ){ 
#line 602 "../../src/dcl2.c"
if (_au2_nn -> _name_n_stclass == 13 )
#line 603 "../../src/dcl2.c"
{ 
#line 622 "../../src/dcl2.c"
struct ea _au0__V55 ;

#line 603 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (_au1_p -> _name_n_val != _au2_nn -> _name_n_val )? 0: 119, (char *)"enumerator%n declared twice", (struct ea *)( ( ((& _au0__V55 )->
#line 603 "../../src/dcl2.c"
_ea__O1.__C1_p = ((char *)_au2_nn )), (((& _au0__V55 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 603 "../../src/dcl2.c"
} else 
#line 605 "../../src/dcl2.c"
{ 
#line 622 "../../src/dcl2.c"
struct ea _au0__V56 ;

#line 605 "../../src/dcl2.c"
error ( (char *)"incompatibleDs of%n", (struct ea *)( ( ((& _au0__V56 )-> _ea__O1.__C1_p = ((char *)_au2_nn )), (((& _au0__V56 )))) )
#line 605 "../../src/dcl2.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else { 
#line 608 "../../src/dcl2.c"
_au2_nn -> _name_n_stclass = 13 ;
if (_au1_ns )
#line 610 "../../src/dcl2.c"
_au1_nl -> _name_n_list = _au2_nn ;
else 
#line 612 "../../src/dcl2.c"
_au1_ns = _au2_nn ;
_au1_nl = _au2_nn ;
}
_name__dtor ( _au1_p , 1) ;
}

#line 618 "../../src/dcl2.c"
_au0_this -> _enumdef_mem = _au1_ns ;

#line 620 "../../src/dcl2.c"
enum_count = _au1_enum_old ;
_au0_this -> _type_defined |= 01 ;
}
;
Pstmt curr_loop ;
Pstmt curr_switch ;
Pblock curr_block ;

#line 628 "../../src/dcl2.c"
char _stmt_reached (_au0_this )
#line 650 "../../src/cfront.h"
struct stmt *_au0_this ;

#line 629 "../../src/dcl2.c"
{ 
#line 630 "../../src/dcl2.c"
register Pstmt _au1_ss ;

#line 630 "../../src/dcl2.c"
_au1_ss = _au0_this -> _stmt_s_list ;

#line 632 "../../src/dcl2.c"
if (_au1_ss == 0 )return ;

#line 634 "../../src/dcl2.c"
switch (_au1_ss -> _node_base ){ 
#line 635 "../../src/dcl2.c"
case 115 : 
#line 636 "../../src/dcl2.c"
case 4 : 
#line 637 "../../src/dcl2.c"
case 8 : 
#line 638 "../../src/dcl2.c"
break ;
default : 
#line 640 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"S not reached", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 640 "../../src/dcl2.c"
ea *)ea0 ) ;
for(;_au1_ss ;_au1_ss = _au1_ss -> _stmt_s_list ) { 
#line 642 "../../src/dcl2.c"
switch (_au1_ss -> _node_base ){ 
#line 643 "../../src/dcl2.c"
case 115 : 
#line 644 "../../src/dcl2.c"
case 4 : 
#line 645 "../../src/dcl2.c"
case 8 : 
#line 646 "../../src/dcl2.c"
_au0_this ->
#line 646 "../../src/dcl2.c"
_stmt_s_list = _au1_ss ;
return ;
case 20 : 
#line 649 "../../src/dcl2.c"
case 10 : 
#line 650 "../../src/dcl2.c"
case 39 : 
#line 651 "../../src/dcl2.c"
case 33 : 
#line 652 "../../src/dcl2.c"
case 16 : 
#line 653 "../../src/dcl2.c"
case 116 : 
#line 654 "../../src/dcl2.c"
_au0_this -> _stmt_s_list =
#line 654 "../../src/dcl2.c"
_au1_ss ;
return ;
}
}
_au0_this -> _stmt_s_list = 0 ;
}
}
;
bit arg_err_suppress ;

#line 664 "../../src/dcl2.c"
extern Pexpr check_cond (_au0_e , _au0_b , _au0_tbl )Pexpr _au0_e ;

#line 664 "../../src/dcl2.c"
TOK _au0_b ;

#line 664 "../../src/dcl2.c"
Ptable _au0_tbl ;
{ 
#line 667 "../../src/dcl2.c"
Pname _au1_cn ;
if (_au1_cn = _type_is_cl_obj ( _au0_e -> _expr__O2.__C2_tp ) ){ 
#line 669 "../../src/dcl2.c"
Pclass _au2_cl ;
int _au2_i ;
Pname _au2_found ;
Pname _au2_on ;

#line 669 "../../src/dcl2.c"
_au2_cl = (((struct classdef *)_au1_cn -> _expr__O2.__C2_tp ));
_au2_i = 0 ;
_au2_found = 0 ;
for(_au2_on = _au2_cl -> _classdef_conv ;_au2_on ;_au2_on = _au2_on -> _name_n_list ) { 
#line 673 "../../src/dcl2.c"
Pfct _au3_f ;
Ptype _au3_t ;

#line 673 "../../src/dcl2.c"
_au3_f = (((struct fct *)_au2_on -> _expr__O2.__C2_tp ));
_au3_t = _au3_f -> _fct_returns ;
xx :
#line 676 "../../src/dcl2.c"
switch (_au3_t -> _node_base ){ 
#line 677 "../../src/dcl2.c"
case 97 : 
#line 678 "../../src/dcl2.c"
_au3_t = (((struct basetype *)_au3_t ))-> _basetype_b_name -> _expr__O2.__C2_tp ;
goto xx ;
case 15 : 
#line 681 "../../src/dcl2.c"
case 11 : 
#line 682 "../../src/dcl2.c"
case 125 : 
#line 683 "../../src/dcl2.c"
if (_au0_b == 111 )break ;
case 5 : 
#line 685 "../../src/dcl2.c"
case 29 : 
#line 686 "../../src/dcl2.c"
case 21 : 
#line 687 "../../src/dcl2.c"
case 22 : 
#line 688 "../../src/dcl2.c"
case 121 : 
#line 689 "../../src/dcl2.c"
_au2_i ++ ;
_au2_found = _au2_on ;
}
}
switch (_au2_i ){ 
#line 694 "../../src/dcl2.c"
case 0 : 
#line 695 "../../src/dcl2.c"
{ 
#line 716 "../../src/dcl2.c"
struct ea _au0__V57 ;

#line 716 "../../src/dcl2.c"
struct ea _au0__V58 ;

#line 695 "../../src/dcl2.c"
error ( (char *)"%nO in%kE", (struct ea *)( ( ((& _au0__V57 )-> _ea__O1.__C1_p = ((char *)_au1_cn )), (((& _au0__V57 )))) )
#line 695 "../../src/dcl2.c"
, (struct ea *)( ( ((& _au0__V58 )-> _ea__O1.__C1_i = ((int )_au0_b )), (((& _au0__V58 )))) ) , (struct
#line 695 "../../src/dcl2.c"
ea *)ea0 , (struct ea *)ea0 ) ;
return _au0_e ;
case 1 : 
#line 698 "../../src/dcl2.c"
{ 
#line 700 "../../src/dcl2.c"
Pclass _au4_cl ;
Pref _au4_r ;

#line 702 "../../src/dcl2.c"
struct ref *_au0__Xthis__ctor_ref ;

#line 700 "../../src/dcl2.c"
_au4_cl = (((struct classdef *)_au1_cn -> _expr__O2.__C2_tp ));
_au4_r = (struct ref *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
#line 701 "../../src/dcl2.c"
((unsigned char )45 ), _au0_e , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O5.__C5_mem = _au2_found ), ((_au0__Xthis__ctor_ref ))) )
#line 701 "../../src/dcl2.c"
) ;
_au4_r -> _expr__O2.__C2_tp = _au2_found -> _expr__O2.__C2_tp ;
{ Pexpr _au4_c ;

#line 703 "../../src/dcl2.c"
_au4_c = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )146 , (struct expr *)_au4_r , (struct expr *)0 ) ;
_au4_c -> _expr__O5.__C5_fct_name = _au2_found ;

#line 706 "../../src/dcl2.c"
return _expr_typ ( _au4_c , _au0_tbl ) ;
}
}

#line 708 "../../src/dcl2.c"
default : 
#line 709 "../../src/dcl2.c"
{ 
#line 716 "../../src/dcl2.c"
struct ea _au0__V59 ;

#line 716 "../../src/dcl2.c"
struct ea _au0__V60 ;

#line 716 "../../src/dcl2.c"
struct ea _au0__V61 ;

#line 709 "../../src/dcl2.c"
error ( (char *)"%d possible conversions for%nO in%kE", (struct ea *)( ( ((& _au0__V59 )-> _ea__O1.__C1_i = _au2_i ), (((& _au0__V59 )))) ) ,
#line 709 "../../src/dcl2.c"
(struct ea *)( ( ((& _au0__V60 )-> _ea__O1.__C1_p = ((char *)_au1_cn )), (((& _au0__V60 )))) ) , (struct ea *)(
#line 709 "../../src/dcl2.c"
( ((& _au0__V61 )-> _ea__O1.__C1_i = ((int )_au0_b )), (((& _au0__V61 )))) ) , (struct ea *)ea0 ) ;
return _au0_e ;
} } }
}

#line 714 "../../src/dcl2.c"
if (( _type_kind ( _au0_e -> _expr__O2.__C2_tp , _au0_b , (unsigned char )'P' ) ) == 108 ){
#line 714 "../../src/dcl2.c"

#line 716 "../../src/dcl2.c"
struct ea _au0__V62 ;

#line 714 "../../src/dcl2.c"
error ( (char *)"%k(F)", (struct ea *)( ( ((& _au0__V62 )-> _ea__O1.__C1_i = ((int )_au0_b )), (((& _au0__V62 )))) )
#line 714 "../../src/dcl2.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} return _au0_e ;
}
;
char _stmt_dcl (_au0_this )
#line 650 "../../src/cfront.h"
struct stmt *_au0_this ;

#line 722 "../../src/dcl2.c"
{ 
#line 723 "../../src/dcl2.c"
Pstmt _au1_ss ;
Pname _au1_n ;
Pname _au1_nn ;
Pstmt _au1_ostmt ;

#line 726 "../../src/dcl2.c"
_au1_ostmt = Cstmt ;

#line 728 "../../src/dcl2.c"
for(_au1_ss = _au0_this ;_au1_ss ;_au1_ss = _au1_ss -> _stmt_s_list ) { 
#line 729 "../../src/dcl2.c"
Pstmt _au2_old_loop ;

#line 729 "../../src/dcl2.c"
Pstmt _au2_old_switch ;

#line 731 "../../src/dcl2.c"
Ptable _au2_tbl ;

#line 730 "../../src/dcl2.c"
Cstmt = _au1_ss ;
_au2_tbl = curr_block -> _stmt_memtbl ;

#line 733 "../../src/dcl2.c"
switch (_au1_ss -> _node_base ){ 
#line 734 "../../src/dcl2.c"
case 3 : 
#line 735 "../../src/dcl2.c"
if ((curr_loop == 0 )&& (curr_switch == 0 ))
#line 736 "../../src/dcl2.c"
{ 
#line 1342 "../../src/dcl2.c"
struct ea _au0__V63 ;

#line 736 "../../src/dcl2.c"
error ( (char *)"%k not in loop or switch", (struct ea *)( ( ((& _au0__V63 )-> _ea__O1.__C1_i = 3 ), (((& _au0__V63 )))) ) ,
#line 736 "../../src/dcl2.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _stmt_reached ( _au1_ss ) ;
break ;

#line 740 "../../src/dcl2.c"
case 7 : 
#line 741 "../../src/dcl2.c"
if (curr_loop == 0 ){ 
#line 1342 "../../src/dcl2.c"
struct ea _au0__V64 ;

#line 741 "../../src/dcl2.c"
error ( (char *)"%k not in loop", (struct ea *)( ( ((& _au0__V64 )-> _ea__O1.__C1_i = 7 ), (((& _au0__V64 )))) ) ,
#line 741 "../../src/dcl2.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _stmt_reached ( _au1_ss ) ;
break ;

#line 745 "../../src/dcl2.c"
case 8 : 
#line 746 "../../src/dcl2.c"
if (curr_switch == 0 ){ 
#line 747 "../../src/dcl2.c"
error ( (char *)"default not in switch", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ,
#line 747 "../../src/dcl2.c"
(struct ea *)ea0 ) ;
break ;
}
if (curr_switch -> _stmt__O7.__C7_has_default )error ( (char *)"two defaults in switch", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 750 "../../src/dcl2.c"

#line 751 "../../src/dcl2.c"
curr_switch -> _stmt__O7.__C7_has_default = _au1_ss ;
_au1_ss -> _stmt_s -> _stmt_s_list = _au1_ss -> _stmt_s_list ;
_au1_ss -> _stmt_s_list = 0 ;
_stmt_dcl ( _au1_ss -> _stmt_s ) ;
break ;

#line 757 "../../src/dcl2.c"
case 72 : 
#line 758 "../../src/dcl2.c"
{ TOK _au4_b ;

#line 758 "../../src/dcl2.c"
_au4_b = _au1_ss -> _stmt__O8.__C8_e -> _node_base ;
switch (_au4_b ){ 
#line 760 "../../src/dcl2.c"
case 144 : 
#line 761 "../../src/dcl2.c"
_au1_ss -> _stmt__O8.__C8_e = 0 ;
break ;

#line 767 "../../src/dcl2.c"
case 62 : 
#line 768 "../../src/dcl2.c"
case 63 : 
#line 769 "../../src/dcl2.c"
case 54 : 
#line 770 "../../src/dcl2.c"
case 55 : 
#line 771 "../../src/dcl2.c"
case 44 : 
#line 772 "../../src/dcl2.c"
case 45 : 
#line 773 "../../src/dcl2.c"
case 50 :
#line 773 "../../src/dcl2.c"

#line 774 "../../src/dcl2.c"
case 51 : 
#line 775 "../../src/dcl2.c"
case 112 : 
#line 776 "../../src/dcl2.c"
case 52 : 
#line 777 "../../src/dcl2.c"
case 65 : 
#line 778 "../../src/dcl2.c"
case 64 : 
#line 779 "../../src/dcl2.c"
case 111 : 
#line 780 "../../src/dcl2.c"
case 66 :
#line 780 "../../src/dcl2.c"

#line 781 "../../src/dcl2.c"
case 67 : 
#line 782 "../../src/dcl2.c"
case 85 : 
#line 783 "../../src/dcl2.c"
if (_au1_ss -> _stmt__O8.__C8_e -> _expr__O2.__C2_tp )break ;
_au1_ss -> _stmt__O8.__C8_e = _expr_typ ( _au1_ss -> _stmt__O8.__C8_e , _au2_tbl ) ;
if (_au1_ss -> _stmt__O8.__C8_e -> _node_base == 109 )break ;
if (_au1_ss -> _stmt__O8.__C8_e -> _expr__O2.__C2_tp -> _node_base != 38 ){ 
#line 1342 "../../src/dcl2.c"
struct ea _au0__V65 ;

#line 786 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"result of%kE not used", (struct ea *)( ( ((& _au0__V65 )-> _ea__O1.__C1_i = ((int )_au4_b )), (((&
#line 786 "../../src/dcl2.c"
_au0__V65 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} break ;
default : 
#line 789 "../../src/dcl2.c"
_au1_ss -> _stmt__O8.__C8_e = _expr_typ ( _au1_ss -> _stmt__O8.__C8_e , _au2_tbl ) ;
}
break ;
}
case 28 : 
#line 794 "../../src/dcl2.c"
{ Pname _au4_fn ;
Pfct _au4_f ;
Ptype _au4_rt ;
Pexpr _au4_v ;

#line 794 "../../src/dcl2.c"
_au4_fn = cc -> _dcl_context_nof ;
_au4_f = (((struct fct *)_au4_fn -> _expr__O2.__C2_tp ));
_au4_rt = _au4_f -> _fct_returns ;
_au4_v = _au1_ss -> _stmt__O8.__C8_e ;
if (_au4_v != dummy ){ 
#line 799 "../../src/dcl2.c"
if (_au4_rt -> _node_base == 38 ){ 
#line 800 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"unexpected return value", (struct ea *)ea0 ,
#line 800 "../../src/dcl2.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;

#line 802 "../../src/dcl2.c"
_au1_ss -> _stmt__O8.__C8_e = dummy ;
}
else { 
#line 805 "../../src/dcl2.c"
_au4_v = _expr_typ ( _au4_v , _au2_tbl ) ;
lx :
#line 807 "../../src/dcl2.c"
switch (_au4_rt -> _node_base ){ 
#line 808 "../../src/dcl2.c"
case 97 : 
#line 809 "../../src/dcl2.c"
_au4_rt = (((struct basetype *)_au4_rt ))-> _basetype_b_name -> _expr__O2.__C2_tp ;
goto lx ;
case 158 : 
#line 812 "../../src/dcl2.c"
if ((_expr_lval ( _au4_v , (unsigned char )0 ) == 0 )&& (_type_tconst ( _au4_v -> _expr__O2.__C2_tp ) ==
#line 812 "../../src/dcl2.c"
0 ))
#line 814 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"R to non-lvalue returned", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
#line 814 "../../src/dcl2.c"
else 
#line 815 "../../src/dcl2.c"
if ((_au4_v -> _node_base == 85 )&& ((((struct name *)_au4_v ))-> _name_n_scope == 108 ))
#line 817 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"R to localV returned", (struct
#line 817 "../../src/dcl2.c"
ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au4_v = ref_init ( ((struct ptr *)_au4_rt ), _au4_v , _au2_tbl ) ;

#line 820 "../../src/dcl2.c"
case 141 : 
#line 821 "../../src/dcl2.c"
break ;
case 119 : 
#line 825 "../../src/dcl2.c"
if (_au4_v -> _node_base == 111 ){ 
#line 826 "../../src/dcl2.c"
Pexpr _au8_v1 ;

#line 826 "../../src/dcl2.c"
_au8_v1 = _au4_v -> _expr__O3.__C3_e1 ;
if (_au8_v1 -> _node_base == 113 ){ 
#line 828 "../../src/dcl2.c"
Pexpr _au9_v2 ;

#line 828 "../../src/dcl2.c"
_au9_v2 = _au8_v1 -> _expr__O3.__C3_e1 ;
if (_au9_v2 -> _node_base == 147 ){ 
#line 830 "../../src/dcl2.c"
Pexpr _au10_v3 ;

#line 830 "../../src/dcl2.c"
_au10_v3 = _au9_v2 -> _expr__O4.__C4_e2 ;
_au9_v2 -> _expr__O4.__C4_e2 = _au4_v ;
_au9_v2 -> _expr__O2.__C2_tp = _au4_v -> _expr__O2.__C2_tp ;
_au4_v = _au9_v2 ;
_au8_v1 -> _expr__O3.__C3_e1 = _au10_v3 ;
}
}
}
if (_au4_f -> _fct_f_result ){ 
#line 839 "../../src/dcl2.c"
if ((_type_check ( _au4_rt , _au4_v -> _expr__O2.__C2_tp , (unsigned char )70 ) == 0 )&& (_au4_v ->
#line 839 "../../src/dcl2.c"
_node_base == 147 ))
#line 840 "../../src/dcl2.c"
_au4_v = replace_temp ( _au4_v , (struct expr *)_au4_f -> _fct_f_result ) ;
else { 
#line 842 "../../src/dcl2.c"
_au4_v = class_init ( _expr_contents ( (struct expr *)_au4_f -> _fct_f_result ) , _au4_rt , _au4_v , _au2_tbl ) ;
{ Pname _au9_rcn ;

#line 843 "../../src/dcl2.c"
_au9_rcn = _type_is_cl_obj ( _au4_rt ) ;
if (( (((struct classdef *)_au9_rcn -> _expr__O2.__C2_tp ))-> _classdef_itor ) == 0 ){ 
#line 846 "../../src/dcl2.c"
_au4_v -> _expr__O2.__C2_tp = _au4_rt ;
_au4_v = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , _expr_contents ( (struct expr *)_au4_f -> _fct_f_result ) , _au4_v )
#line 847 "../../src/dcl2.c"
;
_au4_v -> _expr__O2.__C2_tp = _au4_rt ;
}
}
}
}
else _au4_v = class_init ( (struct expr *)0 , _au4_rt , _au4_v , _au2_tbl ) ;
break ;
case 125 : 
#line 856 "../../src/dcl2.c"
_au4_v = ptr_init ( ((struct ptr *)_au4_rt ), _au4_v , _au2_tbl ) ;
goto def ;
case 21 : 
#line 859 "../../src/dcl2.c"
case 5 : 
#line 860 "../../src/dcl2.c"
case 22 : 
#line 861 "../../src/dcl2.c"
case 29 : 
#line 862 "../../src/dcl2.c"
if (((((struct basetype *)_au4_rt ))-> _basetype_b_unsigned && (_au4_v -> _node_base ==
#line 862 "../../src/dcl2.c"
107 ))&& (_au4_v -> _expr__O4.__C4_e2 -> _node_base == 82 ))
#line 865 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"negative retured fromF returning unsigned", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 865 "../../src/dcl2.c"
ea *)ea0 , (struct ea *)ea0 ) ;
default : 
#line 867 "../../src/dcl2.c"
def :
#line 868 "../../src/dcl2.c"
if (_type_check ( _au4_rt , _au4_v -> _expr__O2.__C2_tp , (unsigned char )70 ) ){ 
#line 869 "../../src/dcl2.c"
Pexpr _au8_x ;

#line 869 "../../src/dcl2.c"
_au8_x = try_to_coerce ( _au4_rt , _au4_v , "return value", _au2_tbl ) ;
if (_au8_x )
#line 871 "../../src/dcl2.c"
_au4_v = _au8_x ;
else 
#line 873 "../../src/dcl2.c"
{ 
#line 1342 "../../src/dcl2.c"
struct ea _au0__V66 ;

#line 1342 "../../src/dcl2.c"
struct ea _au0__V67 ;

#line 1342 "../../src/dcl2.c"
struct ea _au0__V68 ;

#line 873 "../../src/dcl2.c"
error ( (char *)"bad return valueT for%n:%t (%tX)", (struct ea *)( ( ((& _au0__V66 )-> _ea__O1.__C1_p = ((char *)_au4_fn )), (((& _au0__V66 )))) )
#line 873 "../../src/dcl2.c"
, (struct ea *)( ( ((& _au0__V67 )-> _ea__O1.__C1_p = ((char *)_au4_v -> _expr__O2.__C2_tp )), (((& _au0__V67 )))) ) ,
#line 873 "../../src/dcl2.c"
(struct ea *)( ( ((& _au0__V68 )-> _ea__O1.__C1_p = ((char *)_au4_rt )), (((& _au0__V68 )))) ) , (struct ea *)ea0 )
#line 873 "../../src/dcl2.c"
;
} }
}
_au1_ss -> _stmt__O7.__C7_ret_tp = _au4_rt ;
_au1_ss -> _stmt__O8.__C8_e = _au4_v ;
}
}
else { 
#line 881 "../../src/dcl2.c"
if (_au4_rt -> _node_base != 38 )errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"return valueX", (struct ea *)ea0 , (struct ea *)ea0 ,
#line 881 "../../src/dcl2.c"
(struct ea *)ea0 , (struct ea *)ea0 ) ;
}
_stmt_reached ( _au1_ss ) ;
break ;
}

#line 887 "../../src/dcl2.c"
case 10 : 
#line 888 "../../src/dcl2.c"
inline_restr |= 8 ;
_au2_old_loop = curr_loop ;
curr_loop = _au1_ss ;
if (_au1_ss -> _stmt_s -> _node_base == 118 )errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"D as onlyS in do-loop", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 891 "../../src/dcl2.c"
ea *)ea0 , (struct ea *)ea0 ) ;
_stmt_dcl ( _au1_ss -> _stmt_s ) ;
_au1_ss -> _stmt__O8.__C8_e = _expr_typ ( _au1_ss -> _stmt__O8.__C8_e , _au2_tbl ) ;
_au1_ss -> _stmt__O8.__C8_e = check_cond ( _au1_ss -> _stmt__O8.__C8_e , (unsigned char )10 , _au2_tbl ) ;
curr_loop = _au2_old_loop ;
break ;

#line 898 "../../src/dcl2.c"
case 39 : 
#line 899 "../../src/dcl2.c"
inline_restr |= 8 ;
_au2_old_loop = curr_loop ;
curr_loop = _au1_ss ;
_au1_ss -> _stmt__O8.__C8_e = _expr_typ ( _au1_ss -> _stmt__O8.__C8_e , _au2_tbl ) ;
_au1_ss -> _stmt__O8.__C8_e = check_cond ( _au1_ss -> _stmt__O8.__C8_e , (unsigned char )39 , _au2_tbl ) ;
if (_au1_ss -> _stmt_s -> _node_base == 118 )errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"D as onlyS in while-loop", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 904 "../../src/dcl2.c"
ea *)ea0 , (struct ea *)ea0 ) ;
_stmt_dcl ( _au1_ss -> _stmt_s ) ;
curr_loop = _au2_old_loop ;
break ;

#line 909 "../../src/dcl2.c"
case 33 : 
#line 910 "../../src/dcl2.c"
{ int _au4_ne ;

#line 910 "../../src/dcl2.c"
_au4_ne = 0 ;
inline_restr |= 4 ;
_au2_old_switch = curr_switch ;
curr_switch = _au1_ss ;
_au1_ss -> _stmt__O8.__C8_e = _expr_typ ( _au1_ss -> _stmt__O8.__C8_e , _au2_tbl ) ;
_au1_ss -> _stmt__O8.__C8_e = check_cond ( _au1_ss -> _stmt__O8.__C8_e , (unsigned char )33 , _au2_tbl ) ;
{ Ptype _au5_tt ;

#line 916 "../../src/dcl2.c"
_au5_tt = _au1_ss -> _stmt__O8.__C8_e -> _expr__O2.__C2_tp ;
sii :
#line 918 "../../src/dcl2.c"
switch (_au5_tt -> _node_base ){ 
#line 919 "../../src/dcl2.c"
case 97 : 
#line 920 "../../src/dcl2.c"
_au5_tt = (((struct basetype *)_au5_tt ))-> _basetype_b_name -> _expr__O2.__C2_tp ;

#line 920 "../../src/dcl2.c"
goto sii ;
case 121 : 
#line 922 "../../src/dcl2.c"
_au4_ne = (((struct enumdef *)(((struct basetype *)_au5_tt ))-> _basetype_b_name -> _expr__O2.__C2_tp ))-> _enumdef_no_of_enumerators ;
case 138 : 
#line 924 "../../src/dcl2.c"
case 141 : 
#line 925 "../../src/dcl2.c"
case 5 : 
#line 926 "../../src/dcl2.c"
case 29 : 
#line 927 "../../src/dcl2.c"
case 21 : 
#line 928 "../../src/dcl2.c"
case 22 : 
#line 929 "../../src/dcl2.c"
case 114 :
#line 929 "../../src/dcl2.c"

#line 930 "../../src/dcl2.c"
break ;
default : 
#line 932 "../../src/dcl2.c"
{ 
#line 1342 "../../src/dcl2.c"
struct ea _au0__V69 ;

#line 932 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"%t switchE", (struct ea *)( ( ((& _au0__V69 )-> _ea__O1.__C1_p = ((char *)_au1_ss -> _stmt__O8.__C8_e ->
#line 932 "../../src/dcl2.c"
_expr__O2.__C2_tp )), (((& _au0__V69 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
_stmt_dcl ( _au1_ss -> _stmt_s ) ;
if (_au4_ne ){ 
#line 939 "../../src/dcl2.c"
int _au5_i ;
Pstmt _au5_cs ;

#line 939 "../../src/dcl2.c"
_au5_i = 0 ;

#line 941 "../../src/dcl2.c"
for(_au5_cs = _au1_ss -> _stmt__O9.__C9_case_list ;_au5_cs ;_au5_cs = _au5_cs -> _stmt__O9.__C9_case_list ) _au5_i ++ ;
if (_au5_i && (_au5_i != _au4_ne )){ 
#line 943 "../../src/dcl2.c"
if (_au4_ne < _au5_i ){ 
#line 944 "../../src/dcl2.c"
ee :{ 
#line 1342 "../../src/dcl2.c"
struct ea _au0__V70 ;

#line 1342 "../../src/dcl2.c"
struct ea _au0__V71 ;

#line 1342 "../../src/dcl2.c"
struct ea _au0__V72 ;

#line 944 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"switch (%t)W %d cases (%d enumerators)", (struct ea *)( ( ((& _au0__V70 )-> _ea__O1.__C1_p = ((char *)_au1_ss -> _stmt__O8.__C8_e ->
#line 944 "../../src/dcl2.c"
_expr__O2.__C2_tp )), (((& _au0__V70 )))) ) , (struct ea *)( ( ((& _au0__V71 )-> _ea__O1.__C1_i = _au5_i ), (((& _au0__V71 ))))
#line 944 "../../src/dcl2.c"
) , (struct ea *)( ( ((& _au0__V72 )-> _ea__O1.__C1_i = _au4_ne ), (((& _au0__V72 )))) ) , (struct
#line 944 "../../src/dcl2.c"
ea *)ea0 ) ;
} }
else { 
#line 947 "../../src/dcl2.c"
switch (_au4_ne - _au5_i ){ 
#line 948 "../../src/dcl2.c"
case 1 : if (3 < _au4_ne )goto ee ;
case 2 : if (7 < _au4_ne )goto ee ;
case 3 : if (23 < _au4_ne )goto ee ;
case 4 : if (60 < _au4_ne )goto ee ;
case 5 : if (99 < _au4_ne )goto ee ;
}
}
}
}
curr_switch = _au2_old_switch ;
break ;
}
case 4 : 
#line 961 "../../src/dcl2.c"
if (curr_switch == 0 ){ 
#line 962 "../../src/dcl2.c"
error ( (char *)"case not in switch", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ,
#line 962 "../../src/dcl2.c"
(struct ea *)ea0 ) ;
break ;
}
_au1_ss -> _stmt__O8.__C8_e = _expr_typ ( _au1_ss -> _stmt__O8.__C8_e , _au2_tbl ) ;
( _type_kind ( _au1_ss -> _stmt__O8.__C8_e -> _expr__O2.__C2_tp , ((unsigned char )4 ), (unsigned char )'P' ) ) ;
{ Ptype _au4_tt ;

#line 967 "../../src/dcl2.c"
_au4_tt = _au1_ss -> _stmt__O8.__C8_e -> _expr__O2.__C2_tp ;
iii :
#line 969 "../../src/dcl2.c"
switch (_au4_tt -> _node_base ){ 
#line 970 "../../src/dcl2.c"
case 97 : 
#line 971 "../../src/dcl2.c"
_au4_tt = (((struct basetype *)_au4_tt ))-> _basetype_b_name -> _expr__O2.__C2_tp ;

#line 971 "../../src/dcl2.c"
goto iii ;
case 138 : 
#line 973 "../../src/dcl2.c"
case 141 : 
#line 974 "../../src/dcl2.c"
case 5 : 
#line 975 "../../src/dcl2.c"
case 29 : 
#line 976 "../../src/dcl2.c"
case 21 : 
#line 977 "../../src/dcl2.c"
case 22 : 
#line 978 "../../src/dcl2.c"
break ;
#line 978 "../../src/dcl2.c"

#line 979 "../../src/dcl2.c"
default : 
#line 980 "../../src/dcl2.c"
{ 
#line 1342 "../../src/dcl2.c"
struct ea _au0__V73 ;

#line 980 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"%t caseE", (struct ea *)( ( ((& _au0__V73 )-> _ea__O1.__C1_p = ((char *)_au1_ss -> _stmt__O8.__C8_e ->
#line 980 "../../src/dcl2.c"
_expr__O2.__C2_tp )), (((& _au0__V73 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
{ 
#line 984 "../../src/dcl2.c"
Neval = 0 ;
{ int _au4_i ;

#line 985 "../../src/dcl2.c"
_au4_i = _expr_eval ( _au1_ss -> _stmt__O8.__C8_e ) ;
if (Neval == 0 ){ 
#line 987 "../../src/dcl2.c"
Pstmt _au5_cs ;
for(_au5_cs = curr_switch -> _stmt__O9.__C9_case_list ;_au5_cs ;_au5_cs = _au5_cs -> _stmt__O9.__C9_case_list ) { 
#line 989 "../../src/dcl2.c"
if (_au5_cs -> _stmt__O7.__C7_case_value == _au4_i ){ 
#line 1342 "../../src/dcl2.c"
struct ea _au0__V74 ;

#line 989 "../../src/dcl2.c"
error ( (char *)"case %d used twice in switch", (struct ea *)( ( ((& _au0__V74 )-> _ea__O1.__C1_i = _au4_i ), (((& _au0__V74 )))) ) ,
#line 989 "../../src/dcl2.c"
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
_au1_ss -> _stmt__O7.__C7_case_value = _au4_i ;
_au1_ss -> _stmt__O9.__C9_case_list = curr_switch -> _stmt__O9.__C9_case_list ;
curr_switch -> _stmt__O9.__C9_case_list = _au1_ss ;
}
else 
#line 996 "../../src/dcl2.c"
{ 
#line 1342 "../../src/dcl2.c"
struct ea _au0__V75 ;

#line 996 "../../src/dcl2.c"
error ( (char *)"bad case label: %s", (struct ea *)( ( ((& _au0__V75 )-> _ea__O1.__C1_p = ((char *)Neval )), (((& _au0__V75 )))) )
#line 996 "../../src/dcl2.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}

#line 998 "../../src/dcl2.c"
if (_au1_ss -> _stmt_s -> _stmt_s_list ){ 
#line 1342 "../../src/dcl2.c"
struct ea _au0__V76 ;

#line 998 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"case%k", (struct ea *)( ( ((& _au0__V76 )-> _ea__O1.__C1_i = ((int )_au1_ss -> _stmt_s ->
#line 998 "../../src/dcl2.c"
_stmt_s_list -> _node_base )), (((& _au0__V76 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_ss -> _stmt_s -> _stmt_s_list = _au1_ss -> _stmt_s_list ;
_au1_ss -> _stmt_s_list = 0 ;
_stmt_dcl ( _au1_ss -> _stmt_s ) ;
break ;

#line 1004 "../../src/dcl2.c"
case 19 : 
#line 1005 "../../src/dcl2.c"
inline_restr |= 2 ;
_stmt_reached ( _au1_ss ) ;
case 115 : 
#line 1011 "../../src/dcl2.c"
_au1_n = _au1_ss -> _stmt__O7.__C7_d ;
_au1_nn = _table_insert ( cc -> _dcl_context_ftbl , _au1_n , (unsigned char )115 ) ;

#line 1018 "../../src/dcl2.c"
if (_au1_ss -> _node_base == 115 ){ 
#line 1019 "../../src/dcl2.c"
_au1_nn -> _name__O6.__C6_n_realscope = curr_block -> _stmt_memtbl ;
inline_restr |= 1 ;
}

#line 1023 "../../src/dcl2.c"
if (Nold ){ 
#line 1024 "../../src/dcl2.c"
if (_au1_ss -> _node_base == 115 ){ 
#line 1025 "../../src/dcl2.c"
if (_au1_nn -> _expr__O4.__C4_n_initializer ){ 
#line 1342 "../../src/dcl2.c"
struct ea _au0__V77 ;

#line 1025 "../../src/dcl2.c"
error ( (char *)"twoDs of label%n", (struct ea *)( ( ((& _au0__V77 )-> _ea__O1.__C1_p = ((char *)_au1_n )), (((& _au0__V77 )))) )
#line 1025 "../../src/dcl2.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_nn -> _expr__O4.__C4_n_initializer = (((struct expr *)1 ));
}
if (_au1_n != _au1_nn )_au1_ss -> _stmt__O7.__C7_d = _au1_nn ;
}
else { 
#line 1031 "../../src/dcl2.c"
if (_au1_ss -> _node_base == 115 )_au1_nn -> _expr__O4.__C4_n_initializer = (((struct expr *)1 ));
_au1_nn -> _name_where = _au1_ss -> _stmt_where ;
}
if (_au1_ss -> _node_base == 19 )
#line 1035 "../../src/dcl2.c"
( (_au1_nn -> _name_n_used ++ )) ;
else { 
#line 1037 "../../src/dcl2.c"
if (_au1_ss -> _stmt_s -> _stmt_s_list ){ 
#line 1342 "../../src/dcl2.c"
struct ea _au0__V78 ;

#line 1037 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"label%k", (struct ea *)( ( ((& _au0__V78 )-> _ea__O1.__C1_i = ((int )_au1_ss -> _stmt_s ->
#line 1037 "../../src/dcl2.c"
_stmt_s_list -> _node_base )), (((& _au0__V78 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_ss -> _stmt_s -> _stmt_s_list = _au1_ss -> _stmt_s_list ;
_au1_ss -> _stmt_s_list = 0 ;
_name_assign ( _au1_nn ) ;
}
if (_au1_ss -> _stmt_s )_stmt_dcl ( _au1_ss -> _stmt_s ) ;
break ;

#line 1045 "../../src/dcl2.c"
case 20 : 
#line 1046 "../../src/dcl2.c"
{ Pexpr _au4_ee ;

#line 1046 "../../src/dcl2.c"
_au4_ee = _expr_typ ( _au1_ss -> _stmt__O8.__C8_e , _au2_tbl ) ;
if (_au4_ee -> _node_base == 70 ){ 
#line 1048 "../../src/dcl2.c"
Neval = 0 ;
(_expr_eval ( _au4_ee -> _expr__O4.__C4_e2 ) );
if (Neval == 0 )
#line 1051 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"constant assignment in condition", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 1051 "../../src/dcl2.c"
ea *)ea0 ) ;
}
_au1_ss -> _stmt__O8.__C8_e = (_au4_ee = check_cond ( _au4_ee , (unsigned char )20 , _au2_tbl ) );

#line 1055 "../../src/dcl2.c"
switch (_au4_ee -> _expr__O2.__C2_tp -> _node_base ){ 
#line 1056 "../../src/dcl2.c"
case 21 : 
#line 1057 "../../src/dcl2.c"
case 138 : 
#line 1058 "../../src/dcl2.c"
{ int _au6_i ;
Neval = 0 ;
_au6_i = _expr_eval ( _au4_ee ) ;

#line 1062 "../../src/dcl2.c"
if (Neval == 0 ){ 
#line 1063 "../../src/dcl2.c"
Pstmt _au7_sl ;

#line 1063 "../../src/dcl2.c"
_au7_sl = _au1_ss -> _stmt_s_list ;
if (_au6_i ){ 
#line 1065 "../../src/dcl2.c"
if (_au1_ss -> _stmt__O9.__C9_else_stmt && (_au1_ss -> _stmt__O9.__C9_else_stmt -> _node_permanent == 0 ))_stmt_del ( _au1_ss -> _stmt__O9.__C9_else_stmt ) ;
_stmt_dcl ( _au1_ss -> _stmt_s ) ;
(*_au1_ss )= (*_au1_ss -> _stmt_s );
}
else { 
#line 1070 "../../src/dcl2.c"
if (_au1_ss -> _stmt_s && (_au1_ss -> _stmt_s -> _node_permanent == 0 ))_stmt_del ( _au1_ss -> _stmt_s ) ;
if (_au1_ss -> _stmt__O9.__C9_else_stmt ){ 
#line 1072 "../../src/dcl2.c"
_stmt_dcl ( _au1_ss -> _stmt__O9.__C9_else_stmt ) ;
(*_au1_ss )= (*_au1_ss -> _stmt__O9.__C9_else_stmt );
}
else { 
#line 1076 "../../src/dcl2.c"
_au1_ss -> _node_base = 72 ;
_au1_ss -> _stmt__O8.__C8_e = dummy ;
_au1_ss -> _stmt_s = 0 ;
}
}
_au1_ss -> _stmt_s_list = _au7_sl ;
continue ;
}
}
}
_stmt_dcl ( _au1_ss -> _stmt_s ) ;
if (_au1_ss -> _stmt__O9.__C9_else_stmt )_stmt_dcl ( _au1_ss -> _stmt__O9.__C9_else_stmt ) ;
break ;
}
case 16 : 
#line 1091 "../../src/dcl2.c"
inline_restr |= 8 ;
_au2_old_loop = curr_loop ;
curr_loop = _au1_ss ;
if (_au1_ss -> _stmt__O9.__C9_for_init ){ 
#line 1095 "../../src/dcl2.c"
Pstmt _au4_fi ;

#line 1095 "../../src/dcl2.c"
_au4_fi = _au1_ss -> _stmt__O9.__C9_for_init ;
switch (_au4_fi -> _node_base ){ 
#line 1097 "../../src/dcl2.c"
case 72 : 
#line 1098 "../../src/dcl2.c"
if (_au4_fi -> _stmt__O8.__C8_e == dummy ){ 
#line 1099 "../../src/dcl2.c"
_au1_ss -> _stmt__O9.__C9_for_init = 0 ;
break ;
}
default : 
#line 1103 "../../src/dcl2.c"
_stmt_dcl ( _au4_fi ) ;
break ;
case 118 : 
#line 1106 "../../src/dcl2.c"
_stmt_dcl ( _au4_fi ) ;

#line 1108 "../../src/dcl2.c"
switch (_au4_fi -> _node_base ){ 
#line 1109 "../../src/dcl2.c"
case 116 : 
#line 1110 "../../src/dcl2.c"
{ 
#line 1115 "../../src/dcl2.c"
Pstmt _au7_tmp ;

#line 1115 "../../src/dcl2.c"
_au7_tmp = (struct stmt *)_stmt__ctor ( (struct stmt *)0 , (unsigned char )72 , curloc , (struct stmt *)0 ) ;
(*_au7_tmp )= (*_au1_ss );
_au7_tmp -> _stmt__O9.__C9_for_init = 0 ;
(*_au1_ss )= (*_au4_fi );
if (_au1_ss -> _stmt_s )
#line 1120 "../../src/dcl2.c"
_au1_ss -> _stmt_s -> _stmt_s_list = _au7_tmp ;
else 
#line 1122 "../../src/dcl2.c"
_au1_ss -> _stmt_s = _au7_tmp ;
curr_block = (((struct block *)_au1_ss ));
_au2_tbl = curr_block -> _stmt_memtbl ;
Cstmt = (_au1_ss = _au7_tmp );
break ;
}
}
}
}
if (_au1_ss -> _stmt__O8.__C8_e == dummy )
#line 1132 "../../src/dcl2.c"
_au1_ss -> _stmt__O8.__C8_e = 0 ;
else { 
#line 1134 "../../src/dcl2.c"
_au1_ss -> _stmt__O8.__C8_e = _expr_typ ( _au1_ss -> _stmt__O8.__C8_e , _au2_tbl ) ;
_au1_ss -> _stmt__O8.__C8_e = check_cond ( _au1_ss -> _stmt__O8.__C8_e , (unsigned char )16 , _au2_tbl ) ;
}
if (_au1_ss -> _stmt_s -> _node_base == 118 )errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"D as onlyS in for-loop", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 1137 "../../src/dcl2.c"
ea *)ea0 , (struct ea *)ea0 ) ;
_stmt_dcl ( _au1_ss -> _stmt_s ) ;
_au1_ss -> _stmt__O7.__C7_e2 = ((_au1_ss -> _stmt__O7.__C7_e2 == dummy )? (((struct expr *)0 )): _expr_typ ( _au1_ss -> _stmt__O7.__C7_e2 , _au2_tbl ) );
curr_loop = _au2_old_loop ;
break ;

#line 1143 "../../src/dcl2.c"
case 118 : 
#line 1144 "../../src/dcl2.c"
{ 
#line 1148 "../../src/dcl2.c"
int _au4_non_trivial ;
int _au4_count ;
Pname _au4_tail ;

#line 1148 "../../src/dcl2.c"
_au4_non_trivial = 0 ;
_au4_count = 0 ;
_au4_tail = _au1_ss -> _stmt__O7.__C7_d ;
{ Pname _au4_nn ;

#line 1151 "../../src/dcl2.c"
_au4_nn = _au4_tail ;

#line 1151 "../../src/dcl2.c"
for(;_au4_nn ;_au4_nn = _au4_nn -> _name_n_list ) { 
#line 1154 "../../src/dcl2.c"
_au4_count ++ ;

#line 1156 "../../src/dcl2.c"
if (_au4_nn -> _name_n_list )_au4_tail = _au4_nn -> _name_n_list ;
{ Pname _au5_n ;

#line 1157 "../../src/dcl2.c"
_au5_n = _table_look ( _au2_tbl , _au4_nn -> _expr__O3.__C3_string , (unsigned char )0 ) ;
if (_au5_n && (_au5_n -> _expr__O5.__C5_n_table == _au2_tbl ))_au4_non_trivial = 2 ;
if (_au4_non_trivial == 2 )continue ;
if ((((_au4_nn -> _name_n_sto == 31 )&& (_au4_nn -> _expr__O2.__C2_tp -> _node_base != 108 ))|| _type_is_ref ( _au4_nn -> _expr__O2.__C2_tp ) )|| (_type_tconst ( _au4_nn ->
#line 1160 "../../src/dcl2.c"
_expr__O2.__C2_tp ) && (fct_const == 0 )))
#line 1162 "../../src/dcl2.c"
{ 
#line 1163 "../../src/dcl2.c"
_au4_non_trivial = 2 ;
continue ;
}
{ Pexpr _au5_in ;

#line 1166 "../../src/dcl2.c"
_au5_in = _au4_nn -> _expr__O4.__C4_n_initializer ;
if (_au5_in )
#line 1168 "../../src/dcl2.c"
switch (_au5_in -> _node_base ){ 
#line 1169 "../../src/dcl2.c"
case 124 : 
#line 1170 "../../src/dcl2.c"
case 81 : 
#line 1171 "../../src/dcl2.c"
_au4_non_trivial = 2 ;
continue ;
default : 
#line 1174 "../../src/dcl2.c"
_au4_non_trivial = 1 ;
}
{ Pname _au5_cln ;

#line 1176 "../../src/dcl2.c"
_au5_cln = _type_is_cl_obj ( _au4_nn -> _expr__O2.__C2_tp ) ;
if (_au5_cln == 0 )_au5_cln = cl_obj_vec ;
if (_au5_cln == 0 )continue ;
if (( _table_look ( (((struct classdef *)_au5_cln -> _expr__O2.__C2_tp ))-> _classdef_memtbl , "_ctor", (unsigned char )0 ) ) ){ 
#line 1180 "../../src/dcl2.c"
_au4_non_trivial =
#line 1180 "../../src/dcl2.c"
2 ;
continue ;
}
if (( _table_look ( (((struct classdef *)_au5_cln -> _expr__O2.__C2_tp ))-> _classdef_memtbl , "_dtor", (unsigned char )0 ) ) )_au4_non_trivial = 2 ;
#line 1183 "../../src/dcl2.c"
}
}
}
}

#line 1186 "../../src/dcl2.c"
while (_au1_ss -> _stmt_s_list && (_au1_ss -> _stmt_s_list -> _node_base == 118 )){ 
#line 1187 "../../src/dcl2.c"
Pstmt _au5_sx ;

#line 1187 "../../src/dcl2.c"
_au5_sx = _au1_ss -> _stmt_s_list ;
_au4_tail = (_au4_tail -> _name_n_list = _au5_sx -> _stmt__O7.__C7_d );
for(_au4_nn = _au5_sx -> _stmt__O7.__C7_d ;_au4_nn ;_au4_nn = _au4_nn -> _name_n_list ) { 
#line 1192 "../../src/dcl2.c"
_au4_count ++ ;
if (_au4_nn -> _name_n_list )_au4_tail = _au4_nn -> _name_n_list ;
{ Pname _au6_n ;

#line 1194 "../../src/dcl2.c"
_au6_n = _table_look ( _au2_tbl , _au4_nn -> _expr__O3.__C3_string , (unsigned char )0 ) ;
if (_au6_n && (_au6_n -> _expr__O5.__C5_n_table == _au2_tbl ))_au4_non_trivial = 2 ;
if (_au4_non_trivial == 2 )continue ;
if ((((_au4_nn -> _name_n_sto == 31 )&& (_au4_nn -> _expr__O2.__C2_tp -> _node_base != 108 ))|| _type_is_ref ( _au4_nn -> _expr__O2.__C2_tp ) )|| (_type_tconst ( _au4_nn ->
#line 1197 "../../src/dcl2.c"
_expr__O2.__C2_tp ) && (fct_const == 0 )))
#line 1199 "../../src/dcl2.c"
{ 
#line 1200 "../../src/dcl2.c"
_au4_non_trivial = 2 ;
continue ;
}
{ Pexpr _au6_in ;

#line 1203 "../../src/dcl2.c"
_au6_in = _au4_nn -> _expr__O4.__C4_n_initializer ;
if (_au6_in )
#line 1205 "../../src/dcl2.c"
switch (_au6_in -> _node_base ){ 
#line 1206 "../../src/dcl2.c"
case 124 : 
#line 1207 "../../src/dcl2.c"
case 81 : 
#line 1208 "../../src/dcl2.c"
_au4_non_trivial = 2 ;
continue ;
}
_au4_non_trivial = 1 ;
{ Pname _au6_cln ;

#line 1212 "../../src/dcl2.c"
_au6_cln = _type_is_cl_obj ( _au4_nn -> _expr__O2.__C2_tp ) ;
if (_au6_cln == 0 )_au6_cln = cl_obj_vec ;
if (_au6_cln == 0 )continue ;
if (( _table_look ( (((struct classdef *)_au6_cln -> _expr__O2.__C2_tp ))-> _classdef_memtbl , "_ctor", (unsigned char )0 ) ) ){ 
#line 1216 "../../src/dcl2.c"
_au4_non_trivial =
#line 1216 "../../src/dcl2.c"
2 ;
continue ;
}
if (( _table_look ( (((struct classdef *)_au6_cln -> _expr__O2.__C2_tp ))-> _classdef_memtbl , "_dtor", (unsigned char )0 ) ) )continue ;
#line 1219 "../../src/dcl2.c"
}
}
}
}

#line 1221 "../../src/dcl2.c"
_au1_ss -> _stmt_s_list = _au5_sx -> _stmt_s_list ;
}

#line 1224 "../../src/dcl2.c"
{ Pstmt _au4_next_st ;

#line 1224 "../../src/dcl2.c"
_au4_next_st = _au1_ss -> _stmt_s_list ;

#line 1226 "../../src/dcl2.c"
if ((_au4_non_trivial == 2 )|| ((_au4_non_trivial == 1 )&& ((curr_block -> _stmt__O8.__C8_own_tbl == 0 )|| (inline_restr & 3 ))))
#line 1231 "../../src/dcl2.c"
{ 
#line 1232 "../../src/dcl2.c"
if (curr_switch && (_au4_non_trivial == 2 )){
#line 1232 "../../src/dcl2.c"

#line 1233 "../../src/dcl2.c"
Pstmt _au6_cs ;
Pstmt _au6_ds ;
Pstmt _au6_bl ;

#line 1233 "../../src/dcl2.c"
_au6_cs = curr_switch -> _stmt__O9.__C9_case_list ;
_au6_ds = curr_switch -> _stmt__O7.__C7_has_default ;

#line 1236 "../../src/dcl2.c"
if (_au6_cs == 0 )
#line 1237 "../../src/dcl2.c"
_au6_bl = _au6_ds ;
else if (_au6_ds == 0 )
#line 1239 "../../src/dcl2.c"
_au6_bl = _au6_cs ;
else if (_au6_cs -> _stmt_where . _loc_line < _au6_ds -> _stmt_where . _loc_line )
#line 1241 "../../src/dcl2.c"
_au6_bl = _au6_ds ;
else 
#line 1243 "../../src/dcl2.c"
_au6_bl = _au6_cs ;

#line 1245 "../../src/dcl2.c"
if (((_au6_bl == 0 )|| (_au6_bl -> _stmt_s -> _node_base != 116 ))&& (curr_switch -> _stmt_s -> _stmt_memtbl == _au2_tbl ))
#line 1246 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char
#line 1246 "../../src/dcl2.c"
*)"non trivialD in switchS (try enclosing it in a block)", (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
}

#line 1254 "../../src/dcl2.c"
_au1_ss -> _node_base = 116 ;

#line 1259 "../../src/dcl2.c"
for(_au4_nn = _au1_ss -> _stmt__O7.__C7_d ;_au4_nn ;_au4_nn = _au4_nn -> _name_n_list ) { 
#line 1260 "../../src/dcl2.c"
Pname _au6_n ;
if ((curr_block -> _stmt__O8.__C8_own_tbl && (_au6_n = _table_look ( curr_block -> _stmt_memtbl , _au4_nn -> _expr__O3.__C3_string , (unsigned char )0 ) ))&& (_au6_n ->
#line 1261 "../../src/dcl2.c"
_expr__O5.__C5_n_table -> _table_real_block == curr_block -> _stmt_memtbl -> _table_real_block ))
#line 1264 "../../src/dcl2.c"
{ 
#line 1342 "../../src/dcl2.c"
struct ea _au0__V79 ;

#line 1264 "../../src/dcl2.c"
error ( (char *)"twoDs of%n", (struct ea *)( ( ((& _au0__V79 )-> _ea__O1.__C1_p = ((char *)_au6_n )), (((& _au0__V79 )))) )
#line 1264 "../../src/dcl2.c"
, (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }

#line 1270 "../../src/dcl2.c"
_au1_ss -> _stmt_s = _au4_next_st ;
_au1_ss -> _stmt_s_list = 0 ;

#line 1276 "../../src/dcl2.c"
_au1_ss -> _stmt_memtbl = (struct table *)_table__ctor ( (struct table *)0 , (short )(_au4_count + 4 ), _au2_tbl , (struct name *)0 ) ;
_au1_ss -> _stmt_memtbl -> _table_real_block = curr_block -> _stmt_memtbl -> _table_real_block ;

#line 1279 "../../src/dcl2.c"
_block_dcl ( ((struct block *)_au1_ss ), _au1_ss -> _stmt_memtbl ) ;
}
else { 
#line 1287 "../../src/dcl2.c"
Pstmt _au5_sss ;

#line 1287 "../../src/dcl2.c"
_au5_sss = _au1_ss ;
for(_au4_nn = _au1_ss -> _stmt__O7.__C7_d ;_au4_nn ;_au4_nn = _au4_nn -> _name_n_list ) { 
#line 1289 "../../src/dcl2.c"
Pname _au6_n ;

#line 1289 "../../src/dcl2.c"
_au6_n = _name_dcl ( _au4_nn , _au2_tbl , (unsigned char )108 ) ;

#line 1291 "../../src/dcl2.c"
if (_au6_n == 0 )continue ;
{ Pexpr _au6_in ;

#line 1293 "../../src/dcl2.c"
struct estmt *_au0__Xthis__ctor_estmt ;

#line 1292 "../../src/dcl2.c"
_au6_in = _au6_n -> _expr__O4.__C4_n_initializer ;
_au6_n -> _expr__O4.__C4_n_initializer = 0 ;
if (_au1_ss ){ 
#line 1295 "../../src/dcl2.c"
_au5_sss -> _node_base = 72 ;
_au1_ss = 0 ;
}
else 
#line 1299 "../../src/dcl2.c"
_au5_sss = (_au5_sss -> _stmt_s_list = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct
#line 1299 "../../src/dcl2.c"
estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )72 ), _au5_sss -> _stmt_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt ->
#line 1299 "../../src/dcl2.c"
_stmt__O8.__C8_e = ((struct expr *)0 )), ((_au0__Xthis__ctor_estmt ))) ) ) );
if (_au6_in ){ 
#line 1301 "../../src/dcl2.c"
switch (_au6_in -> _node_base ){ 
#line 1302 "../../src/dcl2.c"
case 146 : 
#line 1303 "../../src/dcl2.c"
{ 
#line 1304 "../../src/dcl2.c"
Pname _au9_fn ;

#line 1304 "../../src/dcl2.c"
_au9_fn = _au6_in -> _expr__O5.__C5_fct_name ;
if (_au9_fn && (_au9_fn -> _name_n_oper == 161 ))break ;
}
default : 
#line 1308 "../../src/dcl2.c"
_au6_in = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au6_n , _au6_in ) ;
#line 1308 "../../src/dcl2.c"
}

#line 1310 "../../src/dcl2.c"
_au5_sss -> _stmt__O8.__C8_e = _expr_typ ( _au6_in , _au2_tbl ) ;
}
else 
#line 1313 "../../src/dcl2.c"
_au5_sss -> _stmt__O8.__C8_e = dummy ;
}
}

#line 1315 "../../src/dcl2.c"
_au1_ss = _au5_sss ;
_au1_ss -> _stmt_s_list = _au4_next_st ;
}
break ;
}
}
}

#line 1321 "../../src/dcl2.c"
case 116 : 
#line 1322 "../../src/dcl2.c"
_block_dcl ( ((struct block *)_au1_ss ), _au2_tbl ) ;
break ;

#line 1325 "../../src/dcl2.c"
case 1 : 
#line 1327 "../../src/dcl2.c"
{ 
#line 1328 "../../src/dcl2.c"
char *_au4_s ;
int _au4_ll ;
char *_au4_s2 ;

#line 1328 "../../src/dcl2.c"
_au4_s = (((char *)_au1_ss -> _stmt__O8.__C8_e ));
_au4_ll = strlen ( (char *)_au4_s ) ;
_au4_s2 = (((char *)_new ( (long )((sizeof (char ))* (_au4_ll + 1 ))) ));
strcpy ( _au4_s2 , (char *)_au4_s ) ;
_au1_ss -> _stmt__O8.__C8_e = (((struct expr *)_au4_s2 ));
break ;
}

#line 1336 "../../src/dcl2.c"
default : 
#line 1337 "../../src/dcl2.c"
{ 
#line 1342 "../../src/dcl2.c"
struct ea _au0__V80 ;

#line 1342 "../../src/dcl2.c"
struct ea _au0__V81 ;

#line 1337 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"badS(%p %d)", (struct ea *)( ( ((& _au0__V80 )-> _ea__O1.__C1_p = ((char *)_au1_ss )), (((&
#line 1337 "../../src/dcl2.c"
_au0__V80 )))) ) , (struct ea *)( ( ((& _au0__V81 )-> _ea__O1.__C1_i = ((int )_au1_ss -> _node_base )), (((& _au0__V81 ))))
#line 1337 "../../src/dcl2.c"
) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}

#line 1341 "../../src/dcl2.c"
Cstmt = _au1_ostmt ;
}
;
char _block_dcl (_au0_this , _au0_tbl )
#line 699 "../../src/cfront.h"
struct block *_au0_this ;

#line 1344 "../../src/dcl2.c"
Ptable _au0_tbl ;

#line 1350 "../../src/dcl2.c"
{ 
#line 1351 "../../src/dcl2.c"
int _au1_bit_old ;
int _au1_byte_old ;
int _au1_max_old ;
Pblock _au1_block_old ;

#line 1373 "../../src/dcl2.c"
Pname _au2_nx ;

#line 1351 "../../src/dcl2.c"
_au1_bit_old = bit_offset ;
_au1_byte_old = byte_offset ;
_au1_max_old = max_align ;
_au1_block_old = curr_block ;

#line 1356 "../../src/dcl2.c"
if (_au0_this -> _node_base != 116 ){ 
#line 1454 "../../src/dcl2.c"
struct ea _au0__V82 ;

#line 1356 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"block::dcl(%d)", (struct ea *)( ( ((& _au0__V82 )-> _ea__O1.__C1_i = ((int )_au0_this -> _node_base )),
#line 1356 "../../src/dcl2.c"
(((& _au0__V82 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} 
#line 1358 "../../src/dcl2.c"
curr_block = _au0_this ;

#line 1360 "../../src/dcl2.c"
if (_au0_this -> _stmt__O7.__C7_d ){ 
#line 1361 "../../src/dcl2.c"
_au0_this -> _stmt__O8.__C8_own_tbl = 1 ;
if (_au0_this -> _stmt_memtbl == 0 ){ 
#line 1363 "../../src/dcl2.c"
int _au3_nmem ;

#line 1363 "../../src/dcl2.c"
_au3_nmem = (_name_no_of_names ( _au0_this -> _stmt__O7.__C7_d ) + 4 );
_au0_this -> _stmt_memtbl = (struct table *)_table__ctor ( (struct table *)0 , (short )_au3_nmem , _au0_tbl , (struct name *)0 ) ;
_au0_this -> _stmt_memtbl -> _table_real_block = (struct stmt *)_au0_this ;
}
else 
#line 1371 "../../src/dcl2.c"
if (_au0_this -> _stmt_memtbl != _au0_tbl )errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"block::dcl(?)", (struct ea *)ea0 , (struct ea *)ea0 , (struct
#line 1371 "../../src/dcl2.c"
ea *)ea0 , (struct ea *)ea0 ) ;

#line 1373 "../../src/dcl2.c"
;
{ Pname _au2_n ;

#line 1374 "../../src/dcl2.c"
_au2_n = _au0_this -> _stmt__O7.__C7_d ;

#line 1374 "../../src/dcl2.c"
for(;_au2_n ;_au2_n = _au2_nx ) { 
#line 1375 "../../src/dcl2.c"
_au2_nx = _au2_n -> _name_n_list ;
_name_dcl ( _au2_n , _au0_this -> _stmt_memtbl , (unsigned char )108 ) ;
switch (_au2_n -> _expr__O2.__C2_tp -> _node_base ){ 
#line 1378 "../../src/dcl2.c"
case 6 : 
#line 1379 "../../src/dcl2.c"
case 167 : 
#line 1380 "../../src/dcl2.c"
case 13 : 
#line 1381 "../../src/dcl2.c"
break ;
default : 
#line 1383 "../../src/dcl2.c"
_name__dtor ( _au2_n , 1) ;
}
}
}
}
else _au0_this -> _stmt_memtbl = _au0_tbl ;

#line 1390 "../../src/dcl2.c"
if (_au0_this -> _stmt_s ){ 
#line 1391 "../../src/dcl2.c"
Pname _au2_odcl ;
Pname _au2_m ;
int _au2_i ;

#line 1391 "../../src/dcl2.c"
_au2_odcl = Cdcl ;

#line 1395 "../../src/dcl2.c"
_stmt_dcl ( _au0_this -> _stmt_s ) ;

#line 1397 "../../src/dcl2.c"
if (_au0_this -> _stmt__O8.__C8_own_tbl )
#line 1398 "../../src/dcl2.c"
for(_au2_m = _table_get_mem ( _au0_this -> _stmt_memtbl , _au2_i = 1 ) ;_au2_m ;_au2_m = _table_get_mem ( _au0_this -> _stmt_memtbl , ++ _au2_i )
#line 1398 "../../src/dcl2.c"
) { 
#line 1399 "../../src/dcl2.c"
Ptype _au3_t ;

#line 1399 "../../src/dcl2.c"
_au3_t = _au2_m -> _expr__O2.__C2_tp ;

#line 1401 "../../src/dcl2.c"
if (_au3_t == 0 ){ 
#line 1402 "../../src/dcl2.c"
if (_au2_m -> _name_n_assigned_to == 0 )
#line 1403 "../../src/dcl2.c"
{ 
#line 1454 "../../src/dcl2.c"
struct ea _au0__V83 ;

#line 1403 "../../src/dcl2.c"
error ( (char *)"label %sU", (struct ea *)( ( ((& _au0__V83 )-> _ea__O1.__C1_p = ((char *)_au2_m -> _expr__O3.__C3_string )), (((& _au0__V83 ))))
#line 1403 "../../src/dcl2.c"
) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au2_m -> _name_n_used == 0 )
#line 1405 "../../src/dcl2.c"
{ 
#line 1454 "../../src/dcl2.c"
struct ea _au0__V84 ;

#line 1405 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"label %s not used", (struct ea *)( ( ((& _au0__V84 )-> _ea__O1.__C1_p = ((char *)_au2_m -> _expr__O3.__C3_string )),
#line 1405 "../../src/dcl2.c"
(((& _au0__V84 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} continue ;
}
ll :
#line 1409 "../../src/dcl2.c"
switch (_au3_t -> _node_base ){ 
#line 1410 "../../src/dcl2.c"
case 97 : _au3_t = (((struct basetype *)_au3_t ))-> _basetype_b_name -> _expr__O2.__C2_tp ;

#line 1410 "../../src/dcl2.c"
goto ll ;
case 6 : 
#line 1412 "../../src/dcl2.c"
case 13 : 
#line 1413 "../../src/dcl2.c"
case 108 : 
#line 1414 "../../src/dcl2.c"
case 110 : continue ;
}

#line 1417 "../../src/dcl2.c"
if (_au2_m -> _name_n_addr_taken == 0 ){ 
#line 1418 "../../src/dcl2.c"
if (_au2_m -> _name_n_used ){ 
#line 1419 "../../src/dcl2.c"
if (_au2_m -> _name_n_assigned_to ){ }
else 
#line 1421 "../../src/dcl2.c"
{ 
#line 1422 "../../src/dcl2.c"
switch (_au2_m ->
#line 1422 "../../src/dcl2.c"
_name_n_scope ){ 
#line 1423 "../../src/dcl2.c"
case 108 : 
#line 1424 "../../src/dcl2.c"
Cdcl = _au2_m ;
{ 
#line 1454 "../../src/dcl2.c"
struct ea _au0__V85 ;

#line 1425 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%n used but not set", (struct ea *)( ( ((& _au0__V85 )-> _ea__O1.__C1_p = ((char *)_au2_m )), (((&
#line 1425 "../../src/dcl2.c"
_au0__V85 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
}
else { 
#line 1430 "../../src/dcl2.c"
if (_au2_m -> _name_n_assigned_to ){ }
else 
#line 1432 "../../src/dcl2.c"
{ 
#line 1433 "../../src/dcl2.c"
switch (_au2_m -> _name_n_scope ){ 
#line 1434 "../../src/dcl2.c"
case 136 : 
#line 1435 "../../src/dcl2.c"
if
#line 1435 "../../src/dcl2.c"
(((_au2_m -> _expr__O3.__C3_string [0 ])== '_' )&& ((_au2_m -> _expr__O3.__C3_string [1 ])== 'A' ))break ;
case 108 : 
#line 1437 "../../src/dcl2.c"
Cdcl = _au2_m ;
{ 
#line 1454 "../../src/dcl2.c"
struct ea _au0__V86 ;

#line 1438 "../../src/dcl2.c"
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%n not used", (struct ea *)( ( ((& _au0__V86 )-> _ea__O1.__C1_p = ((char *)_au2_m )), (((&
#line 1438 "../../src/dcl2.c"
_au0__V86 )))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
}
}
}
Cdcl = _au2_odcl ;
}

#line 1447 "../../src/dcl2.c"
_au0_this -> _stmt__O7.__C7_d = 0 ;

#line 1449 "../../src/dcl2.c"
if (bit_offset )byte_offset += SZ_WORD ;
if (stack_size < byte_offset )stack_size = byte_offset ;
bit_offset = _au1_bit_old ;
byte_offset = _au1_byte_old ;
curr_block = _au1_block_old ;
}
;
char _name_field_align (_au0_this )
#line 606 "../../src/cfront.h"
struct name *_au0_this ;

#line 1458 "../../src/dcl2.c"
{ 
#line 1459 "../../src/dcl2.c"
Pbase _au1_fld ;

#line 1461 "../../src/dcl2.c"
int _au1_a ;

#line 1482 "../../src/dcl2.c"
int _au1_x ;

#line 1459 "../../src/dcl2.c"
_au1_fld = (((struct basetype *)_au0_this -> _expr__O2.__C2_tp ));

#line 1461 "../../src/dcl2.c"
_au1_a = (F_SENSITIVE ? _type_align ( _au1_fld -> _basetype_b_fieldtype ) : SZ_WORD );
if (max_align < _au1_a )max_align = _au1_a ;

#line 1464 "../../src/dcl2.c"
if (_au1_fld -> _basetype_b_bits == 0 ){ 
#line 1465 "../../src/dcl2.c"
int _au2_b ;
if (bit_offset )
#line 1467 "../../src/dcl2.c"
_au1_fld -> _basetype_b_bits = (BI_IN_WORD - bit_offset );
else if (_au2_b = (byte_offset % SZ_WORD ))
#line 1469 "../../src/dcl2.c"
_au1_fld -> _basetype_b_bits = (_au2_b * BI_IN_BYTE );
else 
#line 1471 "../../src/dcl2.c"
_au1_fld -> _basetype_b_bits = BI_IN_WORD ;
if (max_align < SZ_WORD )max_align = SZ_WORD ;
}
else if (bit_offset == 0 ){ 
#line 1475 "../../src/dcl2.c"
int _au2_b ;

#line 1475 "../../src/dcl2.c"
_au2_b = (byte_offset % SZ_WORD );
if (_au2_b ){ 
#line 1477 "../../src/dcl2.c"
byte_offset -= _au2_b ;
bit_offset = (_au2_b * BI_IN_BYTE );
}
}

#line 1482 "../../src/dcl2.c"
_au1_x = (bit_offset += _au1_fld -> _basetype_b_bits );
if (BI_IN_WORD < _au1_x ){ 
#line 1484 "../../src/dcl2.c"
_au1_fld -> _basetype_b_offset = 0 ;
byte_offset += SZ_WORD ;
bit_offset = _au1_fld -> _basetype_b_bits ;
}
else { 
#line 1489 "../../src/dcl2.c"
_au1_fld -> _basetype_b_offset = bit_offset ;
if (BI_IN_WORD == _au1_x ){ 
#line 1491 "../../src/dcl2.c"
bit_offset = 0 ;
byte_offset += SZ_WORD ;
}
else 
#line 1495 "../../src/dcl2.c"
bit_offset = _au1_x ;
}
_au0_this -> _name_n_offset = byte_offset ;
}
;

/* the end */
