# 1 ""

/* <<cfront 1.2.1 2/16/87>> */
char *_new(); char _delete(); char *_vec_new(); char _vec_delete();

# 1 ""
struct mallinfo {	/* sizeof mallinfo == 40 */

# 2 ""
int _mallinfo_arena ;
int _mallinfo_ordblks ;
int _mallinfo_smblks ;
int _mallinfo_hblks ;
int _mallinfo_hblkhd ;
int _mallinfo_usmblks ;
int _mallinfo_fsmblks ;
int _mallinfo_uordblks ;
int _mallinfo_fordblks ;
int _mallinfo_keepcost ;
};

# 13 ""
extern char *malloc ();
extern char free ();
extern char *realloc ();
extern int mallopt ();
extern struct mallinfo mallinfo ();
extern char *calloc ();

# 20 ""
extern char *strcpy ();
extern char *strncpy ();
extern char *strcat ();
extern char *strncat ();
extern char *strchr ();
extern char *strrchr ();
extern char *strpbrk ();
extern char *strtok ();
extern char *strdup ();

# 30 ""
extern int strcmp ();
extern int strncmp ();
extern int strlen ();
extern int strspn ();
extern int strcspn ();

# 36 ""
extern char *memccpy ();
extern char *memchr ();
extern char *memcpy ();
extern char *memset ();
extern int memcmp ();
struct _iobuf {	/* sizeof _iobuf == 16 */

# 42 ""
char *__iobuf__ptr ;
int __iobuf__cnt ;
char *__iobuf__base ;
char __iobuf__flag ;
char __iobuf__file ;
};
extern struct _iobuf _iob [20];
extern int _flsbuf ();
extern int _filbuf ();
extern struct _iobuf *fopen ();
extern struct _iobuf *fdopen ();
extern struct _iobuf *freopen ();
extern long ftell ();
extern char *fgets ();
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
extern char exit ();
extern int abort ();
extern int atoi ();
extern double atof ();
extern long atol ();
extern struct _iobuf *tmpfile ();
extern char *ctermid ();
extern char *cuserid ();
extern char *tempnam ();
extern char *tmpnam ();
extern char perror ();
extern int errno ;
extern char *sys_errlist [];
extern int sys_nerr ;
extern unsigned char *_bufendtab [];
extern char lex_clear ();
extern char ktbl_init ();
extern char otbl_init ();
extern char *keys [256];
typedef unsigned char TOK ;
typedef unsigned char bit ;
typedef struct node *PP ;
typedef int (*PFI )();
typedef char (*PFV )();
typedef struct node *Pnode ;
typedef struct key *Pkey ;
typedef struct name *Pname ;
typedef struct basetype *Pbase ;
typedef struct basecl *Pbcl ;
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
typedef struct virt *Pvirt ;
typedef char *Pchar ;
extern char *prog_name ;
extern int inline_restr ;
extern Pname name_free ;
extern Pexpr expr_free ;
extern Pstmt stmt_free ;
extern int Nfile ;
extern TOK tlex ();
extern Pname syn ();
extern char init_print ();
extern char init_lex ();
extern char int_syn ();
extern char ext ();
extern char *make_name ();

# 148 ""
struct loc {	/* sizeof loc == 4 */

# 149 ""
short _loc_file ;
short _loc_line ;
};
char _loc_put ();
char _loc_putline ();

# 154 ""
extern Loc curloc ;
extern int curr_file ;
union _C1 {	/* sizeof _C1 == 4 */

# 158 ""
char *__C1_p ;
long __C1_i ;
};
struct ea {	/* sizeof ea == 4 */
union _C1 _ea__O1 ;
};
	/* overload _ctor: */

# 162 ""

# 163 ""

# 165 ""
extern struct ea *ea0 ;

# 167 ""
int error ();
int errorFPC_RCea__RCea__RCea__RCea___ ();
int errorFI_PC__ ();
int errorFI_PC_RCea__RCea__RCea__RCea___ ();
int errorFPCloc__PC_RCea__RCea__RCea__RCea___ ();
int errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ();
extern int error_count ;
extern int vtbl_opt ;
extern int debug_opt ;
extern int warning_opt ;
extern int ansi_opt ;
extern int strict_opt ;
extern struct _iobuf *out_file ;
extern struct _iobuf *in_file ;
extern char scan_started ;
extern int br_level ;
extern int bl_level ;
extern Ptable ktbl ;
extern Ptable gtbl ;
extern char *oper_name ();
extern Pclass ccl ;
extern Pbase defa_type ;
extern Pbase moe_type ;
extern Pstmt Cstmt ;
extern Pname Cdcl ;
extern char put_dcl_context ();
extern Ptable any_tbl ;
extern Pbase any_type ;
extern int largest_int ;
extern Pbase int_type ;
extern Pbase char_type ;
extern Pbase short_type ;
extern Pbase long_type ;
extern Pbase uint_type ;
extern Pbase float_type ;
extern Pbase double_type ;
extern Pbase ldouble_type ;
extern Pbase void_type ;
extern Pbase uchar_type ;
extern Pbase ushort_type ;
extern Pbase ulong_type ;
extern Ptype Pchar_type ;
extern Ptype Pint_type ;
extern Ptype Pfctvec_type ;
extern Ptype Pvoid_type ;
extern Pbase zero_type ;
extern Ptype size_t_type ;
extern int byte_offset ;
extern int bit_offset ;
extern int max_align ;
extern int const_save ;
extern bit const_problem ;
extern Pexpr dummy ;
extern Pexpr zero ;
extern Pexpr one ;
extern Pname sta_name ;
struct node {	/* sizeof node == 4 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;
};

# 228 ""
extern Pclass Ebase ;

# 228 ""
extern Pclass Epriv ;
struct table {	/* sizeof table == 32 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 230 ""
bit _table_init_stat ;
short _table_size ;
short _table_hashsize ;
short _table_free_slot ;
Pname *_table_entries ;
short *_table_hashtbl ;
Pstmt _table_real_block ;
Ptable _table_next ;
Pname _table_t_name ;
};
struct table *_table__ctor ();
Pname _table_look ();
Pname _table_insert ();
char _table_grow ();

# 245 ""
Pname _table_get_mem ();

# 247 ""
char _table_dcl_print ();
char _table_del ();

# 250 ""
extern bit Nold ;
extern bit vec_const ;

# 251 ""
extern bit fct_const ;
extern char restore ();
extern char set_scope ();
extern Plist modified_tn ;
extern Plist local_tn ;
extern Plist local_class ;
extern Pbase start_cl ();
extern char end_cl ();
extern Pbase end_enum ();
extern bit new_type ;
extern Pname cl_obj_vec ;
extern Pname eobj ;
struct type {	/* sizeof type == 4 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 264 ""
bit _type_defined ;
};
char *_type_signature ();
bit _type_check ();
char _type_print ();
char _type_dcl_print ();
char _type_base_print ();
char _type_del ();
Pname _type_is_cl_obj ();
Pptr _type_is_ref ();
Pptr _type_is_ptr ();
Pptr _type_is_ptr_or_ref ();
bit _type_is_unsigned ();
char _type_dcl ();
int _type_tsizeof ();
bit _type_tconst ();
TOK _type_set_const ();
int _type_align ();
TOK _type_kind ();

# 285 ""
bit _type_vec_type ();
Ptype _type_deref ();

# 288 ""
Pfct _type_memptr ();

# 290 ""
struct enumdef {	/* sizeof enumdef == 24 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 264 ""
bit _type_defined ;

# 291 ""
bit _enumdef_e_body ;
short _enumdef_no_of_enumerators ;
unsigned char _enumdef_strlen ;
char *_enumdef_string ;
Pname _enumdef_mem ;
Pbase _enumdef_e_type ;
};

# 298 ""
char _enumdef_print ();
char _enumdef_dcl_print ();
char _enumdef_dcl ();
char _enumdef_simpl ();

# 303 ""
struct velem {	/* sizeof velem == 8 */

# 304 ""
Pname _velem_n ;
int _velem_offset ;
};

# 307 ""
struct virt {	/* sizeof virt == 20 */

# 308 ""
Pvirt _virt_next ;
struct velem *_virt_virt_init ;
Pclass _virt_vclass ;
char *_virt_string ;
bit _virt_is_vbase ;
bit _virt_printed ;
};

# 316 ""
/* enum _E2 */

# 317 ""
struct classdef {	/* sizeof classdef == 92 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 264 ""
bit _type_defined ;

# 318 ""
bit _classdef_c_body ;
TOK _classdef_csu ;
bit _classdef_obj_align ;
bit _classdef_c_xref ;
bit _classdef_virt_count ;
bit _classdef_virt_merge ;
bit _classdef_c_abstract ;
bit _classdef_has_vvtab ;
unsigned char _classdef_strlen ;
Pbcl _classdef_baselist ;
char *_classdef_string ;
Pname _classdef_mem_list ;
Ptable _classdef_memtbl ;
int _classdef_obj_size ;
int _classdef_real_size ;
Plist _classdef_friend_list ;
Pname _classdef_pubdef ;
Plist _classdef_tn_list ;
Pclass _classdef_in_class ;
Pname _classdef_in_fct ;
bit _classdef_lex_level ;
char *_classdef_lcl ;
Ptype _classdef_this_type ;
Pvirt _classdef_virt_list ;
Pname _classdef_c_ctor ;
Pname _classdef_c_dtor ;
Pname _classdef_c_itor ;
Pname _classdef_conv ;
};
struct classdef *_classdef__ctor ();

# 348 ""
char _classdef_print ();
char _classdef_dcl_print ();
char _classdef_simpl ();
char _classdef_print_members ();
char _classdef_dcl ();
	/* overload has_friend: */
bit _classdef_has_friendFPCclassdef___ ();
bit _classdef_has_friendFPCfct___ ();
bit _classdef_has_base ();
	/* overload baseof: */
bit _classdef_baseofFPCname___ ();
bit _classdef_baseofFPCclassdef___ ();
Pclass _classdef_is_base ();
Pname _classdef_has_oper ();

# 363 ""
Pname _classdef_has_ictor ();
Pname _classdef_make_itor ();
Pexpr _classdef_find_name ();
int _classdef_do_virtuals ();
int _classdef_all_virt ();
char _classdef_add_vtbl ();
char _classdef_print_all_vtbls ();
char _classdef_print_vtbl ();
char _classdef_really_print ();
int _classdef_check_dup ();
int _classdef_has_allocated_base ();
int _classdef_get_offset ();
Pbcl _classdef_get_base ();
Pexpr _classdef_get_vptr_exp ();
Pexpr _classdef_find_in_base ();

# 379 ""
struct clist {	/* sizeof clist == 8 */

# 380 ""
Pclass _clist_cl ;
struct clist *_clist_next ;
};

# 384 ""
int _clist_onlist ();
char _clist_clear ();

# 387 ""
extern struct clist *vcllist ;
struct vl {	/* sizeof vl == 12 */

# 389 ""
struct vl *_vl_next ;
Pvirt _vl_vt ;
struct classdef *_vl_cl ;
};

# 395 ""
extern struct vl *vlist ;
extern int Nvis ;
extern int Noffset ;
extern Pexpr Nptr ;
extern Pexpr rptr ();
extern Pexpr vbase_args ();
Pexpr find ();
Pexpr find_name ();

# 404 ""
union _C3 {	/* sizeof _C3 == 4 */

# 422 ""
Ptype __C3_b_fieldtype ;
char *__C3_b_linkage ;
};
struct basetype {	/* sizeof basetype == 36 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 264 ""
bit _type_defined ;

# 405 ""
bit _basetype_b_unsigned ;
bit _basetype_b_signed ;
bit _basetype_b_volatile ;
bit _basetype_b_const ;
bit _basetype_b_typedef ;
bit _basetype_b_inline ;
bit _basetype_b_virtual ;
bit _basetype_b_short ;
bit _basetype_b_long ;
bit _basetype_b_bits ;
bit _basetype_b_offset ;
TOK _basetype_b_sto ;
Pname _basetype_b_name ;
Ptable _basetype_b_table ;
Pexpr _basetype_b_field ;
Pname _basetype_b_xname ;

# 424 ""
union _C3 _basetype__O3 ;
};
struct basetype *_basetype__ctor ();
Pbase _basetype_type_adj ();
Pbase _basetype_base_adj ();
Pbase _basetype_name_adj ();
Pname _basetype_aggr ();
char _basetype_normalize ();
Pbase _basetype_check ();
char _basetype_dcl_print ();
Pbase _basetype_arit_conv ();

# 436 ""
struct fct {	/* sizeof fct == 68 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 264 ""
bit _type_defined ;

# 437 ""
TOK _fct_nargs ;
TOK _fct_nargs_known ;
bit _fct_f_vdef ;
bit _fct_f_inline ;
bit _fct_f_const ;
bit _fct_f_static ;
short _fct_f_virtual ;
short _fct_f_imeasure ;
Ptype _fct_returns ;
Pname _fct_argtype ;
Ptype _fct_s_returns ;
Pname _fct_f_this ;
Pclass _fct_memof ;
Pblock _fct_body ;
Pname _fct_f_init ;
Pexpr _fct_f_expr ;
Pexpr _fct_last_expanded ;
Pname _fct_f_result ;
Pname _fct_f_args ;
char *_fct_f_signature ;
Plist _fct_local_class ;
};
struct fct *_fct__ctor ();
char _fct_argdcl ();
Ptype _fct_normalize ();
char _fct_dcl_print ();
char _fct_dcl ();
Pexpr _fct_base_init ();
Pexpr _fct_mem_init ();
char _fct_init_bases ();

# 467 ""
char _fct_simpl ();
int _fct_ctor_simpl ();
Pstmt _fct_dtor_simpl ();
Pexpr _fct_expand ();
char _fct_sign ();

# 473 ""
struct name_list {	/* sizeof name_list == 8 */

# 474 ""
Pname _name_list_f ;
Plist _name_list_l ;
};

# 478 ""
struct gen {	/* sizeof gen == 8 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 264 ""
bit _type_defined ;

# 479 ""
Plist _gen_fct_list ;
};

# 481 ""
Pname _gen_add ();
Pname _gen_find ();
Pname _gen_match ();

# 485 ""
struct pvtyp {	/* sizeof pvtyp == 8 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 264 ""
bit _type_defined ;

# 486 ""
Ptype _pvtyp_typ ;
};

# 489 ""
struct vec {	/* sizeof vec == 16 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 264 ""
bit _type_defined ;

# 486 ""
Ptype _pvtyp_typ ;

# 490 ""
Pexpr _vec_dim ;
int _vec_size ;
};

# 493 ""
Ptype _vec_normalize ();

# 496 ""
struct ptr {	/* sizeof ptr == 16 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 264 ""
bit _type_defined ;

# 486 ""
Ptype _pvtyp_typ ;

# 497 ""
Pclass _ptr_memof ;
bit _ptr_rdo ;
};

# 500 ""
Ptype _ptr_normalize ();

# 502 ""

# 503 ""
extern bit vrp_equiv ;
extern Pexpr next_elem ();
extern char new_list ();
extern char list_check ();
extern Pexpr ref_init ();
extern Pexpr class_init ();
extern Pexpr check_cond ();

# 511 ""
union _C4 {	/* sizeof _C4 == 4 */

# 513 ""
Ptype __C4_tp ;
int __C4_syn_class ;
};
union _C5 {	/* sizeof _C5 == 4 */

# 517 ""
Pexpr __C5_e1 ;
long __C5_i1 ;
char *__C5_string ;
};
union _C6 {	/* sizeof _C6 == 4 */

# 522 ""
Pexpr __C6_e2 ;
int __C6_i2 ;
char *__C6_string2 ;
Pexpr __C6_n_initializer ;
};
union _C7 {	/* sizeof _C7 == 4 */

# 528 ""
Ptype __C7_tp2 ;
Pname __C7_fct_name ;
Pexpr __C7_cond ;
Pexpr __C7_mem ;
Ptype __C7_as_type ;
Ptable __C7_n_table ;
Pin __C7_il ;
char *__C7_string3 ;
};
struct expr {	/* sizeof expr == 20 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;
};
struct expr *_expr__ctor ();
char _expr__dtor ();
char _expr_del ();
char _expr_print ();
Pexpr _expr_typ ();
long _expr_eval ();
unsigned long _expr_ueval ();
int _expr_lval ();
Ptype _expr_call_fct ();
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

# 558 ""
struct texpr {	/* sizeof texpr == 20 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;
};

# 561 ""
struct cast {	/* sizeof cast == 20 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;
};

# 564 ""
struct ival {	/* sizeof ival == 20 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;
};

# 567 ""
struct call {	/* sizeof call == 20 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;
};

# 569 ""
char _call_simpl ();
Pexpr _call_expand ();

# 572 ""
struct qexpr {	/* sizeof qexpr == 20 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;
};

# 575 ""
struct ref {	/* sizeof ref == 20 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;
};

# 578 ""
struct mdot {	/* sizeof mdot == 20 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;
};

# 581 ""
struct text_expr {	/* sizeof text_expr == 20 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;
};

# 585 ""
char *vtbl_name ();
struct basecl {	/* sizeof basecl == 32 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 587 ""
TOK _basecl_ppp ;
bit _basecl_allocated ;
bit _basecl_promoted ;
Pclass _basecl_bclass ;
Pexpr _basecl_init ;
int _basecl_ptr_offset ;
int _basecl_obj_offset ;
Pname *_basecl_virt_init ;
struct basecl *_basecl_next ;
};

# 598 ""
union _C8 {	/* sizeof _C8 == 4 */

# 618 ""
Pname __C8_n_qualifier ;
Ptable __C8_n_realscope ;
};
struct name {	/* sizeof name == 68 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;

# 599 ""
TOK _name_n_oper ;
TOK _name_n_sto ;
TOK _name_n_stclass ;
TOK _name_n_scope ;
unsigned char _name_n_union ;
char *_name_n_anon ;
bit _name_n_evaluated ;
bit _name_n_xref ;
unsigned char _name_lex_level ;
TOK _name_n_protect ;
bit _name_n_dcl_printed ;
short _name_n_addr_taken ;
short _name_n_used ;
short _name_n_assigned_to ;
Loc _name_where ;
int _name_n_offset ;
Pname _name_n_list ;
Pname _name_n_tbl_list ;

# 620 ""
union _C8 _name__O8 ;
long _name_n_val ;
};
struct name *_name__ctor ();
char _name__dtor ();
Pname _name_normalize ();
Pname _name_tdef ();
Pname _name_tname ();
char _name_hide ();

# 629 ""
Pname _name_dcl ();
int _name_no_of_names ();

# 632 ""
char _name_assign ();

# 634 ""
char _name_check_oper ();
char _name_simpl ();
char _name_del ();
char _name_print ();
char _name_dcl_print ();
char _name_field_align ();
Pname _name_dofct ();

# 642 ""
extern int friend_in_class ;
union _C9 {	/* sizeof _C9 == 4 */

# 648 ""
Pname __C9_d ;
Pexpr __C9_e2 ;
Pstmt __C9_has_default ;
int __C9_case_value ;
Ptype __C9_ret_tp ;
};
union _C10 {	/* sizeof _C10 == 4 */

# 655 ""
Pexpr __C10_e ;
bit __C10_own_tbl ;
Pstmt __C10_s2 ;
};
union _C11 {	/* sizeof _C11 == 4 */

# 661 ""
Pstmt __C11_for_init ;
Pstmt __C11_else_stmt ;
Pstmt __C11_case_list ;
bit __C11_empty ;
};
struct stmt {	/* sizeof stmt == 32 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 644 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 653 ""
union _C9 _stmt__O9 ;

# 658 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 665 ""
union _C11 _stmt__O11 ;
};
struct stmt *_stmt__ctor ();
char _stmt__dtor ();
char _stmt_del ();
char _stmt_print ();
char _stmt_dcl ();
char _stmt_reached ();
Pstmt _stmt_simpl ();
Pstmt _stmt_expand ();
Pstmt _stmt_copy ();

# 676 ""
extern char *Neval ;
extern Ptable scope ;
extern Ptable expand_tbl ;
extern Pname expand_fn ;

# 681 ""
struct estmt {	/* sizeof estmt == 32 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 644 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 653 ""
union _C9 _stmt__O9 ;

# 658 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 665 ""
union _C11 _stmt__O11 ;
};

# 685 ""
struct ifstmt {	/* sizeof ifstmt == 32 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 644 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 653 ""
union _C9 _stmt__O9 ;

# 658 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 665 ""
union _C11 _stmt__O11 ;
};

# 690 ""
struct lstmt {	/* sizeof lstmt == 32 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 644 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 653 ""
union _C9 _stmt__O9 ;

# 658 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 665 ""
union _C11 _stmt__O11 ;
};

# 693 ""
struct forstmt {	/* sizeof forstmt == 32 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 644 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 653 ""
union _C9 _stmt__O9 ;

# 658 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 665 ""
union _C11 _stmt__O11 ;
};

# 697 ""
struct block {	/* sizeof block == 32 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 644 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 653 ""
union _C9 _stmt__O9 ;

# 658 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 665 ""
union _C11 _stmt__O11 ;
};

# 699 ""
char _block_dcl ();
Pstmt _block_simpl ();

# 702 ""
struct pair {	/* sizeof pair == 32 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 644 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 653 ""
union _C9 _stmt__O9 ;

# 658 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 665 ""
union _C11 _stmt__O11 ;
};

# 705 ""
struct nlist {	/* sizeof nlist == 8 */

# 706 ""
Pname _nlist_head ;
Pname _nlist_tail ;
};
struct nlist *_nlist__ctor ();

# 710 ""
char _nlist_add_list ();

# 712 ""
extern Pname name_unlist ();
struct slist {	/* sizeof slist == 8 */

# 714 ""
Pstmt _slist_head ;
Pstmt _slist_tail ;
};

# 719 ""
extern Pstmt stmt_unlist ();
struct elist {	/* sizeof elist == 8 */

# 721 ""
Pexpr _elist_head ;
Pexpr _elist_tail ;
};

# 726 ""
extern Pexpr expr_unlist ();
extern struct dcl_context *cc ;
struct dcl_context {	/* sizeof dcl_context == 24 */

# 729 ""
Pname _dcl_context_c_this ;
Ptype _dcl_context_tot ;
Pname _dcl_context_not ;
Pclass _dcl_context_cot ;
Ptable _dcl_context_ftbl ;
Pname _dcl_context_nof ;
};

# 738 ""
extern struct dcl_context ccvec [20];
extern char yyerror ();
extern TOK back ;
extern char *line_format ;
extern Plist isf_list ;
extern Pstmt st_ilist ;
extern Pstmt st_dlist ;
extern Ptable sti_tbl ;
extern Ptable std_tbl ;
Pexpr try_to_coerce ();
extern bit can_coerce ();
extern Ptype np_promote ();
extern char new_key ();
extern int over_call ();
extern Pname Nover ;
extern Pname Ncoerce ;
extern int Nover_coerce ;
struct ia {	/* sizeof ia == 12 */

# 756 ""
Pname _ia_local ;
Pexpr _ia_arg ;
Ptype _ia_tp ;
};

# 760 ""
struct iline {	/* sizeof iline == 20 */

# 761 ""
Pname _iline_fct_name ;
Pin _iline_i_next ;
Ptable _iline_i_table ;
int _iline_i_slots ;
struct ia *_iline_i_args ;
};

# 767 ""
extern Pexpr curr_expr ;
extern Pin curr_icall ;
extern Pstmt curr_loop ;
extern Pblock curr_block ;
extern Pstmt curr_switch ;
extern bit arg_err_suppress ;
extern struct loc last_line ;
extern int no_of_undcl ;
extern int no_of_badcall ;
extern Pname undcl ;

# 776 ""
extern Pname badcall ;
extern long str_to_long ();
extern int c_strlen ();
extern Pname vec_new_fct ;
extern Pname vec_del_fct ;
extern int Nstd ;
extern int stcount ;
extern Pname find_hidden ();
Pexpr replace_temp ();
char make_res ();
extern int Pchecked ;
Pexpr ptr_init ();
Pexpr call_ctor ();
Pexpr call_dtor ();
char check_visibility ();
int make_assignment ();
extern Pname make_tmp ();
Pexpr init_tmp ();
extern int is_unique_base ();
extern Pexpr rptr ();
extern int read_align ();
extern char new_init ();
extern char Eprint ();
extern Pexpr cast_cptr ();
extern bit fake_sizeof ;
char set_linkage ();
extern TOK lalex ();
extern int BI_IN_WORD ;
extern int BI_IN_BYTE ;
extern int SZ_CHAR ;
extern int AL_CHAR ;
extern int SZ_SHORT ;
extern int AL_SHORT ;
extern int SZ_INT ;
extern int AL_INT ;
extern int SZ_LONG ;
extern int AL_LONG ;
extern int SZ_FLOAT ;
extern int AL_FLOAT ;
extern int SZ_DOUBLE ;
extern int AL_DOUBLE ;
extern int SZ_LDOUBLE ;
extern int AL_LDOUBLE ;
extern int SZ_STRUCT ;
extern int AL_STRUCT ;
extern int SZ_WORD ;
extern int SZ_WPTR ;
extern int AL_WPTR ;
extern int SZ_BPTR ;
extern int AL_BPTR ;
extern char *LARGEST_INT ;
extern int F_SENSITIVE ;
extern int F_OPTIMIZED ;

# 830 ""
char *chunk ();
Pname conv_dominates (_au0_on1 , _au0_on2 )Pname _au0_on1 ;

# 831 ""
Pname _au0_on2 ;
{ 
# 833 ""
Ptype _au1_r1 ;
Ptype _au1_r2 ;

# 836 ""
Pptr _au1_p1 ;
Pptr _au1_p2 ;

# 833 ""
_au1_r1 = (((struct fct *)_au0_on1 -> _expr__O4.__C4_tp ))-> _fct_returns ;
_au1_r2 = (((struct fct *)_au0_on2 -> _expr__O4.__C4_tp ))-> _fct_returns ;
if ((_au1_r1 == _au1_r2 )|| (_type_check ( _au1_r1 , _au1_r2 , (unsigned char )0 ) == 0 ))return _au0_on1 ;
_au1_p1 = _type_is_ptr_or_ref ( _au1_r1 ) ;

# 836 ""
_au1_p2 = _type_is_ptr_or_ref ( _au1_r2 ) ;

# 838 ""
if (_au1_p1 && _au1_p2 ){ 
# 839 ""
Pname _au2_cn1 ;
Pname _au2_cn2 ;

# 839 ""
_au2_cn1 = _type_is_cl_obj ( _au1_p1 -> _pvtyp_typ ) ;
_au2_cn2 = _type_is_cl_obj ( _au1_p2 -> _pvtyp_typ ) ;
if (_au2_cn1 && _au2_cn2 ){ 
# 842 ""
Pclass _au3_c1 ;
Pclass _au3_c2 ;

# 842 ""
_au3_c1 = (((struct classdef *)_au2_cn1 -> _expr__O4.__C4_tp ));
_au3_c2 = (((struct classdef *)_au2_cn2 -> _expr__O4.__C4_tp ));
if (_au3_c1 && _au3_c2 ){ 
# 845 ""
if ((_au3_c1 == _au3_c2 )|| _classdef_has_base ( _au3_c1 , _au3_c2 ) )
# 846 ""
return _au0_on1 ;
else if (_classdef_has_base ( _au3_c2 , _au3_c1 ) )
# 848 ""
return _au0_on2 ;
}
}
}
return (struct name *)0 ;
}
;

# 854 ""
Pstmt curr_loop ;
Pstmt curr_switch ;
Pblock curr_block ;
char _stmt_reached (_au0_this )
# 675 ""
struct stmt *_au0_this ;

# 858 ""
{ 
# 859 ""
register Pstmt _au1_ss ;

# 859 ""
_au1_ss = _au0_this -> _stmt_s_list ;
if (_au1_ss == 0 )return ;
switch (_au1_ss -> _node_base ){ 
# 862 ""
case 115 : 
# 863 ""
case 4 : 
# 864 ""
case 8 : 
# 865 ""
break ;
default : 
# 867 ""
{ 
# 888 ""
struct ea _au0__V12 ;

# 867 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"S after%k not reached", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 867 ""
_node_base )), ((((struct ea *)(& _au0__V12 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
for(;_au1_ss ;_au1_ss = _au1_ss -> _stmt_s_list ) { 
# 869 ""
switch (_au1_ss -> _node_base ){ 
# 870 ""
case 115 : 
# 871 ""
case 4 : 
# 872 ""
case 8 : 
# 873 ""
_au0_this ->
# 873 ""
_stmt_s_list = _au1_ss ;
return ;
case 118 : 
# 876 ""
case 20 : 
# 877 ""
case 10 : 
# 878 ""
case 39 : 
# 879 ""
case 33 : 
# 880 ""
case 16 : 
# 881 ""
case 116 :
# 881 ""

# 882 ""
_au0_this -> _stmt_s_list = _au1_ss ;
return ;
}
}
_au0_this -> _stmt_s_list = 0 ;
} }
}
;

# 889 ""
bit arg_err_suppress ;
extern Pexpr check_cond (_au0_e , _au0_b , _au0_tbl )Pexpr _au0_e ;

# 890 ""
TOK _au0_b ;

# 890 ""
Ptable _au0_tbl ;
{ 
# 892 ""
Pname _au1_cn ;

# 893 ""
struct mdot *_au0__Xthis__ctor_mdot ;
if (_au0_e == dummy ){ 
# 962 ""
struct ea _au0__V13 ;

# 893 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"empty condition for %k", (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_i = ((long )_au0_b )), ((((struct ea *)(&
# 893 ""
_au0__V13 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au1_cn = _type_is_cl_obj ( _au0_e -> _expr__O4.__C4_tp ) ){ 
# 895 ""
Pclass _au2_cl ;
int _au2_i ;
Pname _au2_found ;
Pname _au2_on ;

# 895 ""
_au2_cl = (((struct classdef *)_au1_cn -> _expr__O4.__C4_tp ));
_au2_i = 0 ;
_au2_found = 0 ;
for(_au2_on = _au2_cl -> _classdef_conv ;_au2_on ;_au2_on = _au2_on -> _name_n_list ) { 
# 899 ""
Pfct _au3_f ;
Ptype _au3_t ;

# 899 ""
_au3_f = (((struct fct *)_au2_on -> _expr__O4.__C4_tp ));
_au3_t = _au3_f -> _fct_returns ;
xx :
# 902 ""
switch (_au3_t -> _node_base ){ 
# 903 ""
case 97 : 
# 904 ""
_au3_t = (((struct basetype *)_au3_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto xx ;
case 15 : 
# 907 ""
case 11 : 
# 908 ""
case 181 : 
# 909 ""
case 125 : 
# 910 ""
if (_au0_b == 111 )break ;
case 5 : 
# 912 ""
case 29 : 
# 913 ""
case 21 : 
# 914 ""
case 22 : 
# 915 ""
case 121 : 
# 916 ""
{ Pname _au5_xx ;

# 916 ""
_au5_xx = _au2_found ;
if (_au2_found == 0 ){ 
# 918 ""
_au2_i = 1 ;
_au2_found = _au2_on ;
}
else if ((_au2_found = conv_dominates ( _au2_found , _au2_on ) )== 0 ){ 
# 922 ""
_au2_i = 2 ;
_au2_found = _au2_on ;
{ 
# 962 ""
struct ea _au0__V14 ;

# 962 ""
struct ea _au0__V15 ;

# 962 ""
struct ea _au0__V16 ;

# 962 ""
struct ea _au0__V17 ;

# 924 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"two conversions for%nO in%kE: %n and %n", (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_p = ((char *)_au1_cn )), ((((struct ea *)(&
# 924 ""
_au0__V14 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_i = ((long )_au0_b )), ((((struct ea *)(&
# 924 ""
_au0__V15 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V16 ))-> _ea__O1.__C1_p = ((char *)_au5_xx )), ((((struct ea *)(&
# 924 ""
_au0__V16 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_p = ((char *)_au2_on )), ((((struct ea *)(&
# 924 ""
_au0__V17 ))))) ) ) ;
return _au0_e ;
} }
}
}
}
switch (_au2_i ){ 
# 931 ""
case 0 : 
# 932 ""
{ 
# 962 ""
struct ea _au0__V18 ;

# 962 ""
struct ea _au0__V19 ;

# 932 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%nO in%kE", (struct ea *)( ( (((struct ea *)(& _au0__V18 ))-> _ea__O1.__C1_p = ((char *)_au1_cn )), ((((struct ea *)(&
# 932 ""
_au0__V18 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V19 ))-> _ea__O1.__C1_i = ((long )_au0_b )), ((((struct ea *)(&
# 932 ""
_au0__V19 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return _au0_e ;
case 1 : 
# 935 ""
{ Pname _au4_xx ;
Pexpr _au4_c ;

# 935 ""
_au4_xx = (struct name *)_name__ctor ( (struct name *)0 , _au2_found -> _expr__O5.__C5_string ) ;

# 937 ""
if (_expr_lval ( _au0_e , (unsigned char )0 ) ){ 
# 938 ""
Pref _au5_r ;
Pexpr _au5_rr ;

# 940 ""
struct ref *_au0__Xthis__ctor_ref ;

# 938 ""
_au5_r = (struct ref *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 938 ""
((unsigned char )45 ), _au0_e , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)_au4_xx )), ((_au0__Xthis__ctor_ref )))
# 938 ""
) ) ;
_au5_rr = _expr_typ ( (struct expr *)_au5_r , _au0_tbl ) ;
_au4_c = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )146 , _au5_rr , (struct expr *)0 ) ;
}
else { 
# 943 ""
Pname _au5_tmp ;
Pexpr _au5_ass ;
Pref _au5_r ;
Pexpr _au5_rr ;

# 947 ""
struct ref *_au0__Xthis__ctor_ref ;

# 943 ""
_au5_tmp = make_tmp ( 'U' , _au0_e -> _expr__O4.__C4_tp , _au0_tbl ) ;
_au5_ass = init_tmp ( _au5_tmp , _au0_e , _au0_tbl ) ;
_au5_r = (struct ref *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 945 ""
((unsigned char )45 ), ((struct expr *)_au5_tmp ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)_au4_xx )),
# 945 ""
((_au0__Xthis__ctor_ref ))) ) ) ;
_au5_rr = _expr_typ ( (struct expr *)_au5_r , _au0_tbl ) ;
_au4_c = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )146 , _au5_rr , (struct expr *)0 ) ;
_au4_c = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au5_ass , _au4_c ) ;
}
return _expr_typ ( _au4_c , _au0_tbl ) ;
}
} }
}
if (_type_memptr ( _au0_e -> _expr__O4.__C4_tp ) ){ 
# 955 ""
_au0_e = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot =
# 955 ""
0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ), (unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) ))
# 955 ""
, ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "i"), ( (_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au0_e ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
# 955 ""

# 956 ""
_au0_e -> _expr__O5.__C5_i1 = 9 ;
_au0_e = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )63 , _au0_e , zero ) ;
}
else if (( _type_kind ( _au0_e -> _expr__O4.__C4_tp , _au0_b , (unsigned char )'P' ) ) == 108 )
# 960 ""
{ 
# 962 ""
struct
# 962 ""
ea _au0__V20 ;

# 960 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%k(F)", (struct ea *)( ( (((struct ea *)(& _au0__V20 ))-> _ea__O1.__C1_i = ((long )_au0_b )), ((((struct ea *)(&
# 960 ""
_au0__V20 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} return _au0_e ;
}
;

# 963 ""
char _stmt_dcl (_au0_this )
# 675 ""
struct stmt *_au0_this ;

# 964 ""
{ 
# 965 ""
Pstmt _au1_ss ;
Pname _au1_n ;
Pname _au1_nn ;
Pstmt _au1_ostmt ;

# 968 ""
_au1_ostmt = Cstmt ;
for(_au1_ss = _au0_this ;_au1_ss ;_au1_ss = _au1_ss -> _stmt_s_list ) { 
# 970 ""
Pstmt _au2_old_loop ;

# 970 ""
Pstmt _au2_old_switch ;

# 972 ""
Ptable _au2_tbl ;

# 971 ""
Cstmt = _au1_ss ;
_au2_tbl = curr_block -> _stmt_memtbl ;
switch (_au1_ss -> _node_base ){ 
# 974 ""
case 3 : 
# 975 ""
inline_restr |= 16 ;
if ((curr_loop == 0 )&& (curr_switch == 0 ))
# 977 ""
error ( (char *)"break not in loop or switch") ;
_stmt_reached ( _au1_ss ) ;
break ;
case 7 : 
# 981 ""
inline_restr |= 32 ;
if (curr_loop == 0 )error ( (char *)"continue not in loop") ;
_stmt_reached ( _au1_ss ) ;
break ;
case 8 : 
# 986 ""
if (curr_switch == 0 ){ 
# 987 ""
error ( (char *)"default not in switch") ;
break ;
}
if (curr_switch -> _stmt__O9.__C9_has_default )error ( (char *)"two defaults in switch") ;
curr_switch -> _stmt__O9.__C9_has_default = _au1_ss ;
_au1_ss -> _stmt_s -> _stmt_s_list = _au1_ss -> _stmt_s_list ;
_au1_ss -> _stmt_s_list = 0 ;
_stmt_dcl ( _au1_ss -> _stmt_s ) ;
break ;
case 72 : 
# 997 ""
{ if (_au1_ss -> _stmt__O10.__C10_e == 0 )break ;
{ TOK _au4_b ;

# 998 ""
_au4_b = _au1_ss -> _stmt__O10.__C10_e -> _node_base ;
switch (_au4_b ){ 
# 1000 ""
case 144 : 
# 1001 ""
_au1_ss -> _stmt__O10.__C10_e = 0 ;
break ;
case 62 : 
# 1004 ""
case 63 : 
# 1005 ""
case 54 : 
# 1006 ""
case 55 : 
# 1007 ""
case 44 : 
# 1008 ""
case 45 : 
# 1009 ""
case 50 :
# 1009 ""

# 1010 ""
case 51 : 
# 1011 ""
case 112 : 
# 1012 ""
case 52 : 
# 1013 ""
case 65 : 
# 1014 ""
case 64 : 
# 1015 ""
case 111 : 
# 1016 ""
case 66 :
# 1016 ""

# 1017 ""
case 67 : 
# 1018 ""
case 85 : 
# 1019 ""
case 157 : 
# 1020 ""
if (_au1_ss -> _stmt__O10.__C10_e -> _expr__O4.__C4_tp )break ;
_au1_ss -> _stmt__O10.__C10_e = _expr_typ ( _au1_ss -> _stmt__O10.__C10_e , _au2_tbl ) ;
if (_au1_ss -> _stmt__O10.__C10_e -> _node_base == 109 )break ;
if (_au1_ss -> _stmt__O10.__C10_e -> _expr__O4.__C4_tp -> _node_base != 38 ){ 
# 1024 ""
{ 
# 1565 ""
struct ea _au0__V21 ;

# 1024 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"result of%kE not used", (struct ea *)( ( (((struct ea *)(& _au0__V21 ))-> _ea__O1.__C1_i = ((long )_au4_b )),
# 1024 ""
((((struct ea *)(& _au0__V21 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
if (_expr_not_simple ( _au1_ss -> _stmt__O10.__C10_e ) == 0 )_au1_ss -> _stmt__O10.__C10_e = dummy ;
} }
break ;
default : 
# 1029 ""
_au1_ss -> _stmt__O10.__C10_e = _expr_typ ( _au1_ss -> _stmt__O10.__C10_e , _au2_tbl ) ;
}
break ;
}
}

# 1033 ""
case 28 : 
# 1034 ""
{ Pname _au4_fn ;
Pfct _au4_f ;
Ptype _au4_rt ;
Pexpr _au4_v ;

# 1040 ""
extern int ref_initializer ;

# 1034 ""
_au4_fn = cc -> _dcl_context_nof ;
_au4_f = (((struct fct *)_au4_fn -> _expr__O4.__C4_tp ));
_au4_rt = _au4_f -> _fct_returns ;
_au4_v = _au1_ss -> _stmt__O10.__C10_e ;
if (_au4_v != dummy ){ 
# 1039 ""
while (_au4_rt -> _node_base == 97 )_au4_rt = (((struct basetype *)_au4_rt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
;
if (_au4_rt -> _node_base == 158 ){ 
# 1042 ""
ref_initializer ++ ;
_au4_v = _expr_typ ( _au4_v , _au2_tbl ) ;
ref_initializer -- ;
}
else _au4_v = _expr_typ ( _au4_v , _au2_tbl ) ;
if (((_au4_fn -> _name_n_oper == 161 )|| (_au4_fn -> _name_n_oper == 162 ))|| ((_au4_rt -> _node_base == 38 )&& (_au4_v -> _expr__O4.__C4_tp != (struct type *)void_type )))
# 1049 ""
{
# 1049 ""

# 1050 ""
error ( (char *)"unexpected return value") ;
_au1_ss -> _stmt__O10.__C10_e = dummy ;
}
else { 
# 1054 ""
lx :
# 1055 ""
switch (_au4_rt -> _node_base ){ 
# 1056 ""
case 97 : 
# 1057 ""
_au4_rt = (((struct basetype *)_au4_rt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto lx ;
case 158 : 
# 1060 ""
switch (_au4_v -> _node_base ){ 
# 1061 ""
case 85 : 
# 1062 ""
if (((((struct name *)_au4_v ))-> _name_n_scope == 108 )|| ((((struct name *)_au4_v ))->
# 1062 ""
_name_n_scope == 136 ))
# 1064 ""
errorFI_PC__ ( (int )'w' , (char *)"R to localV returned") ;
break ;
case 82 : 
# 1067 ""
case 84 : 
# 1068 ""
case 83 : 
# 1069 ""
case 81 : 
# 1070 ""
if (_type_tconst ( (((struct ptr *)_au4_rt ))-> _pvtyp_typ ) ==
# 1070 ""
0 )
# 1071 ""
errorFI_PC__ ( (int )'w' , (char *)"R to literal returned") ;
}
_au4_v = ref_init ( ((struct ptr *)_au4_rt ), _au4_v , _au2_tbl ) ;
if (((_au4_v -> _node_base == 147 )&& (_au4_v -> _expr__O6.__C6_e2 -> _node_base == 145 ))&& (_au4_v -> _expr__O6.__C6_e2 -> _expr__O6.__C6_e2 -> _node_base == 85 ))
# 1077 ""
errorFI_PC__ ( (int
# 1077 ""
)'w' , (char *)"R to temporary returned (return value is not lvalue or of wrongT)") ;
case 141 : 
# 1079 ""
break ;
case 119 : 
# 1081 ""
if (_au4_v -> _node_base == 111 ){ 
# 1082 ""
Pexpr _au8_v1 ;

# 1082 ""
_au8_v1 = _au4_v -> _expr__O5.__C5_e1 ;
if (_au8_v1 -> _node_base == 113 ){ 
# 1084 ""
Pexpr _au9_v2 ;

# 1084 ""
_au9_v2 = _au8_v1 -> _expr__O5.__C5_e1 ;
if (_au9_v2 -> _node_base == 147 ){ 
# 1086 ""
Pexpr _au10_v3 ;

# 1086 ""
_au10_v3 = _au9_v2 -> _expr__O6.__C6_e2 ;
_au9_v2 -> _expr__O6.__C6_e2 = _au4_v ;
_au9_v2 -> _expr__O4.__C4_tp = _au4_v -> _expr__O4.__C4_tp ;
_au4_v = _au9_v2 ;
_au8_v1 -> _expr__O5.__C5_e1 = _au10_v3 ;
}
}
}
if (_au4_f -> _fct_f_result ){ 
# 1095 ""
if ((_au4_v -> _node_base == 147 )&& (_type_check ( _au4_rt , _au4_v -> _expr__O4.__C4_tp , (unsigned char )0 )
# 1095 ""
== 0 ))
# 1096 ""
_au4_v = replace_temp ( _au4_v , (struct expr *)_au4_f -> _fct_f_result ) ;
else { 
# 1098 ""
_au4_v = class_init ( _expr_contents ( (struct expr *)_au4_f -> _fct_f_result ) , _au4_rt , _au4_v , _au2_tbl ) ;
{ Pname _au9_rcn ;

# 1099 ""
_au9_rcn = _type_is_cl_obj ( _au4_rt ) ;
if (( (((struct classdef *)_au9_rcn -> _expr__O4.__C4_tp ))-> _classdef_c_itor ) == 0 ){ 
# 1101 ""
_au4_v -> _expr__O4.__C4_tp = _au4_rt ;
_au4_v = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , _expr_contents ( (struct expr *)_au4_f -> _fct_f_result ) , _au4_v )
# 1102 ""
;
_au4_v -> _expr__O4.__C4_tp = _au4_rt ;
}
}
}
}
else _au4_v = class_init ( (struct expr *)0 , _au4_rt , _au4_v , _au2_tbl ) ;
break ;
case 125 : 
# 1111 ""
{ Pexpr _au8_x ;

# 1111 ""
_au8_x = _au4_v ;
_au4_v = ptr_init ( ((struct ptr *)_au4_rt ), _au4_v , _au2_tbl ) ;
if (((_au4_v -> _node_base == 112 )&& (_au4_v -> _expr__O6.__C6_e2 -> _node_base == 85 ))&& ((((struct name *)_au4_v -> _expr__O6.__C6_e2 ))-> _name_n_stclass == 2 ))
# 1116 ""
{ 
# 1565 ""
struct
# 1565 ""
ea _au0__V22 ;

# 1116 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"P to local variable%n returned", (struct ea *)( ( (((struct ea *)(& _au0__V22 ))-> _ea__O1.__C1_p = ((char *)(((struct
# 1116 ""
name *)_au4_v -> _expr__O6.__C6_e2 )))), ((((struct ea *)(& _au0__V22 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
# 1116 ""
} 
# 1117 ""
if (Pchecked == 0 )goto def ;
goto ret_save ;
}
case 21 : 
# 1121 ""
case 5 : 
# 1122 ""
case 22 : 
# 1123 ""
case 29 : 
# 1124 ""
if (((((struct basetype *)_au4_rt ))-> _basetype_b_unsigned && (_au4_v -> _node_base ==
# 1124 ""
107 ))&& (_au4_v -> _expr__O6.__C6_e2 -> _node_base == 82 ))
# 1127 ""
errorFI_PC__ ( (int )'w' , (char *)"negative retured fromF returning unsigned") ;
default : 
# 1129 ""
def :
# 1130 ""
{ 
# 1131 ""
Pexpr _au8_x ;

# 1131 ""
_au8_x = try_to_coerce ( _au4_rt , _au4_v , "return value", _au2_tbl ) ;
if (_au8_x )
# 1133 ""
_au4_v = _au8_x ;
else if (_type_check ( _au4_rt , _au4_v -> _expr__O4.__C4_tp , (unsigned char )70 ) )
# 1135 ""
{ 
# 1565 ""
struct ea _au0__V23 ;

# 1565 ""
struct ea _au0__V24 ;

# 1565 ""
struct ea _au0__V25 ;

# 1135 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"bad return valueT for%n:%t (%tX)", (struct ea *)( ( (((struct ea *)(& _au0__V23 ))-> _ea__O1.__C1_p = ((char *)_au4_fn )), ((((struct ea *)(&
# 1135 ""
_au0__V23 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V24 ))-> _ea__O1.__C1_p = ((char *)_au4_v -> _expr__O4.__C4_tp )), ((((struct
# 1135 ""
ea *)(& _au0__V24 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V25 ))-> _ea__O1.__C1_p = ((char *)_au4_rt )), ((((struct
# 1135 ""
ea *)(& _au0__V25 ))))) ) , (struct ea *)ea0 ) ;
} }
}
ret_save :
# 1139 ""
_au1_ss -> _stmt__O9.__C9_ret_tp = _au4_rt ;
_au1_ss -> _stmt__O10.__C10_e = _au4_v ;
}
}
else { 
# 1144 ""
if (_au4_rt -> _node_base != 38 )error ( (char *)"return valueX") ;
}
_stmt_reached ( _au1_ss ) ;
break ;
}
case 10 : 
# 1150 ""
inline_restr |= 8 ;
_au2_old_loop = curr_loop ;
curr_loop = _au1_ss ;
if (_au1_ss -> _stmt_s -> _node_base == 118 )error ( (char *)"D as onlyS in do-loop") ;
_stmt_dcl ( _au1_ss -> _stmt_s ) ;
_au1_ss -> _stmt__O10.__C10_e = _expr_typ ( _au1_ss -> _stmt__O10.__C10_e , _au2_tbl ) ;
_au1_ss -> _stmt__O10.__C10_e = check_cond ( _au1_ss -> _stmt__O10.__C10_e , (unsigned char )10 , _au2_tbl ) ;
curr_loop = _au2_old_loop ;
break ;
case 39 : 
# 1160 ""
inline_restr |= 8 ;
_au2_old_loop = curr_loop ;
curr_loop = _au1_ss ;
_au1_ss -> _stmt__O10.__C10_e = _expr_typ ( _au1_ss -> _stmt__O10.__C10_e , _au2_tbl ) ;
_au1_ss -> _stmt__O10.__C10_e = check_cond ( _au1_ss -> _stmt__O10.__C10_e , (unsigned char )39 , _au2_tbl ) ;
if (_au1_ss -> _stmt_s -> _node_base == 118 )error ( (char *)"D as onlyS in while-loop") ;
_stmt_dcl ( _au1_ss -> _stmt_s ) ;
curr_loop = _au2_old_loop ;
break ;
case 33 : 
# 1170 ""
{ int _au4_ne ;

# 1170 ""
_au4_ne = 0 ;
inline_restr |= 4 ;
_au2_old_switch = curr_switch ;
curr_switch = _au1_ss ;
_au1_ss -> _stmt__O10.__C10_e = _expr_typ ( _au1_ss -> _stmt__O10.__C10_e , _au2_tbl ) ;
_au1_ss -> _stmt__O10.__C10_e = check_cond ( _au1_ss -> _stmt__O10.__C10_e , (unsigned char )33 , _au2_tbl ) ;
if (_au1_ss -> _stmt_s -> _node_base == 118 )error ( (char *)"D as onlyS in switchS") ;
{ Ptype _au5_tt ;

# 1177 ""
_au5_tt = _au1_ss -> _stmt__O10.__C10_e -> _expr__O4.__C4_tp ;
sii :
# 1179 ""
switch (_au5_tt -> _node_base ){ 
# 1180 ""
case 97 : 
# 1181 ""
_au5_tt = (((struct basetype *)_au5_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 1181 ""
goto sii ;
case 121 : 
# 1183 ""
_au4_ne = (((struct enumdef *)(((struct basetype *)_au5_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ))-> _enumdef_no_of_enumerators ;
case 138 : 
# 1185 ""
case 141 : 
# 1186 ""
case 5 : 
# 1187 ""
case 29 : 
# 1188 ""
case 21 : 
# 1189 ""
case 22 : 
# 1190 ""
case 114 :
# 1190 ""

# 1191 ""
break ;
default : 
# 1193 ""
{ 
# 1565 ""
struct ea _au0__V26 ;

# 1193 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%t switchE", (struct ea *)( ( (((struct ea *)(& _au0__V26 ))-> _ea__O1.__C1_p = ((char *)_au1_ss -> _stmt__O10.__C10_e -> _expr__O4.__C4_tp )),
# 1193 ""
((((struct ea *)(& _au0__V26 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
_stmt_dcl ( _au1_ss -> _stmt_s ) ;
if (_au4_ne ){ 
# 1198 ""
int _au5_i ;
Pstmt _au5_cs ;

# 1198 ""
_au5_i = 0 ;

# 1200 ""
for(_au5_cs = _au1_ss -> _stmt__O11.__C11_case_list ;_au5_cs ;_au5_cs = _au5_cs -> _stmt__O11.__C11_case_list ) _au5_i ++ ;
if (_au5_i && (_au5_i != _au4_ne )){ 
# 1202 ""
if (_au4_ne < _au5_i ){ 
# 1203 ""
ee :{ 
# 1565 ""
struct ea _au0__V27 ;

# 1565 ""
struct ea _au0__V28 ;

# 1565 ""
struct ea _au0__V29 ;

# 1203 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"switch (%t)W %d cases (%d enumerators)", (struct ea *)( ( (((struct ea *)(& _au0__V27 ))-> _ea__O1.__C1_p = ((char *)_au1_ss ->
# 1203 ""
_stmt__O10.__C10_e -> _expr__O4.__C4_tp )), ((((struct ea *)(& _au0__V27 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V28 ))-> _ea__O1.__C1_i =
# 1203 ""
((long )_au5_i )), ((((struct ea *)(& _au0__V28 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V29 ))-> _ea__O1.__C1_i =
# 1203 ""
((long )_au4_ne )), ((((struct ea *)(& _au0__V29 ))))) ) , (struct ea *)ea0 ) ;
} }
else { 
# 1206 ""
switch (_au4_ne - _au5_i ){ 
# 1207 ""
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
# 1220 ""
if (curr_switch == 0 ){ 
# 1221 ""
error ( (char *)"case not in switch") ;
break ;
}
_au1_ss -> _stmt__O10.__C10_e = _expr_typ ( _au1_ss -> _stmt__O10.__C10_e , _au2_tbl ) ;
( _type_kind ( _au1_ss -> _stmt__O10.__C10_e -> _expr__O4.__C4_tp , ((unsigned char )4 ), (unsigned char )'P' ) ) ;
{ Ptype _au4_tt ;

# 1226 ""
_au4_tt = _au1_ss -> _stmt__O10.__C10_e -> _expr__O4.__C4_tp ;
iii :
# 1228 ""
switch (_au4_tt -> _node_base ){ 
# 1229 ""
case 97 : 
# 1230 ""
_au4_tt = (((struct basetype *)_au4_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 1230 ""
goto iii ;
case 138 : 
# 1232 ""
case 141 : 
# 1233 ""
case 5 : 
# 1234 ""
case 29 : 
# 1235 ""
case 21 : 
# 1236 ""
case 22 : 
# 1237 ""
case 121 :
# 1237 ""

# 1238 ""
Neval = 0 ;
{ long _au5_i ;

# 1239 ""
_au5_i = _expr_eval ( _au1_ss -> _stmt__O10.__C10_e ) ;
if (Neval == 0 ){ 
# 1241 ""
Pstmt _au6_cs ;
if (largest_int < _au5_i )error ( (char *)"long case value") ;
for(_au6_cs = curr_switch -> _stmt__O11.__C11_case_list ;_au6_cs ;_au6_cs = _au6_cs -> _stmt__O11.__C11_case_list ) { 
# 1244 ""
if (_au6_cs -> _stmt__O9.__C9_case_value == _au5_i ){ 
# 1565 ""
struct ea _au0__V30 ;

# 1244 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"case %d used twice in switch", (struct ea *)( ( (((struct ea *)(& _au0__V30 ))-> _ea__O1.__C1_i = _au5_i ), ((((struct ea *)(& _au0__V30 )))))
# 1244 ""
) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
_au1_ss -> _stmt__O9.__C9_case_value = (((int )_au5_i ));
_au1_ss -> _stmt__O11.__C11_case_list = curr_switch -> _stmt__O11.__C11_case_list ;
curr_switch -> _stmt__O11.__C11_case_list = _au1_ss ;
}
else 
# 1251 ""
{ 
# 1565 ""
struct ea _au0__V31 ;

# 1251 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"bad case label: %s", (struct ea *)( ( (((struct ea *)(& _au0__V31 ))-> _ea__O1.__C1_p = ((char *)Neval )), ((((struct ea *)(&
# 1251 ""
_au0__V31 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} break ;
default : 
# 1254 ""
{ 
# 1565 ""
struct ea _au0__V32 ;

# 1254 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%t caseE", (struct ea *)( ( (((struct ea *)(& _au0__V32 ))-> _ea__O1.__C1_p = ((char *)_au1_ss -> _stmt__O10.__C10_e -> _expr__O4.__C4_tp )),
# 1254 ""
((((struct ea *)(& _au0__V32 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
}

# 1257 ""
if (_au1_ss -> _stmt_s -> _stmt_s_list ){ 
# 1565 ""
struct ea _au0__V33 ;

# 1257 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"case%k", (struct ea *)( ( (((struct ea *)(& _au0__V33 ))-> _ea__O1.__C1_i = ((long )_au1_ss ->
# 1257 ""
_stmt_s -> _stmt_s_list -> _node_base )), ((((struct ea *)(& _au0__V33 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
# 1257 ""
;
} _au1_ss -> _stmt_s -> _stmt_s_list = _au1_ss -> _stmt_s_list ;
_au1_ss -> _stmt_s_list = 0 ;
_stmt_dcl ( _au1_ss -> _stmt_s ) ;
break ;
case 19 : 
# 1263 ""
inline_restr |= 2 ;
_stmt_reached ( _au1_ss ) ;
case 115 : 
# 1266 ""
_au1_n = _au1_ss -> _stmt__O9.__C9_d ;
_au1_nn = _table_insert ( cc -> _dcl_context_ftbl , _au1_n , (unsigned char )115 ) ;
if (_au1_ss -> _node_base == 115 ){ 
# 1269 ""
_au1_nn -> _name__O8.__C8_n_realscope = curr_block -> _stmt_memtbl ;
inline_restr |= 1 ;
}
if (Nold ){ 
# 1273 ""
if (_au1_ss -> _node_base == 115 ){ 
# 1274 ""
if (_au1_nn -> _expr__O6.__C6_n_initializer ){ 
# 1565 ""
struct ea _au0__V34 ;

# 1274 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"twoDs of label%n", (struct ea *)( ( (((struct ea *)(& _au0__V34 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1274 ""
_au0__V34 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_nn -> _expr__O6.__C6_n_initializer = (((struct expr *)1 ));
}
if (_au1_n != _au1_nn )_au1_ss -> _stmt__O9.__C9_d = _au1_nn ;
}
else { 
# 1280 ""
if (_au1_ss -> _node_base == 115 )_au1_nn -> _expr__O6.__C6_n_initializer = (((struct expr *)1 ));
_au1_nn -> _name_where = _au1_ss -> _stmt_where ;
}
if (_au1_ss -> _node_base == 19 )
# 1284 ""
( (_au1_nn -> _name_n_used ++ )) ;
else { 
# 1286 ""
if (_au1_ss -> _stmt_s -> _stmt_s_list ){ 
# 1565 ""
struct ea _au0__V35 ;

# 1286 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"label%k", (struct ea *)( ( (((struct ea *)(& _au0__V35 ))-> _ea__O1.__C1_i = ((long )_au1_ss ->
# 1286 ""
_stmt_s -> _stmt_s_list -> _node_base )), ((((struct ea *)(& _au0__V35 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
# 1286 ""
;
} _au1_ss -> _stmt_s -> _stmt_s_list = _au1_ss -> _stmt_s_list ;
_au1_ss -> _stmt_s_list = 0 ;
_name_assign ( _au1_nn ) ;
}
if (_au1_ss -> _stmt_s )_stmt_dcl ( _au1_ss -> _stmt_s ) ;
break ;
case 20 : 
# 1294 ""
{ 
# 1295 ""
Pexpr _au4_ee ;

# 1295 ""
_au4_ee = _expr_typ ( _au1_ss -> _stmt__O10.__C10_e , _au2_tbl ) ;
if (_au4_ee -> _node_base == 70 ){ 
# 1297 ""
Neval = 0 ;
(_expr_eval ( _au4_ee -> _expr__O6.__C6_e2 ) );
if (Neval == 0 )
# 1300 ""
errorFI_PC__ ( (int )'w' , (char *)"constant assignment in condition") ;
}
_au1_ss -> _stmt__O10.__C10_e = (_au4_ee = check_cond ( _au4_ee , (unsigned char )20 , _au2_tbl ) );
if (_au1_ss -> _stmt_s -> _node_base == 118 )error ( (char *)"D as onlyS after `if'") ;
if (_au4_ee -> _expr__O4.__C4_tp )switch (_au4_ee -> _expr__O4.__C4_tp -> _node_base ){ 
# 1305 ""
case 21 : 
# 1306 ""
case 121 : 
# 1307 ""
case 138 : 
# 1308 ""
{ long
# 1308 ""
_au6_i ;
Neval = 0 ;
_au6_i = _expr_eval ( _au4_ee ) ;
if (Neval == 0 ){ 
# 1312 ""
Pstmt _au7_sl ;

# 1312 ""
_au7_sl = _au1_ss -> _stmt_s_list ;
if (_au6_i ){ 
# 1314 ""
if (_au1_ss -> _stmt__O11.__C11_else_stmt && (_au1_ss -> _stmt__O11.__C11_else_stmt -> _node_permanent == 0 ))_stmt_del ( _au1_ss -> _stmt__O11.__C11_else_stmt ) ;
_stmt_dcl ( _au1_ss -> _stmt_s ) ;
(*_au1_ss )= (*_au1_ss -> _stmt_s );
}
else { 
# 1319 ""
if (_au1_ss -> _stmt_s && (_au1_ss -> _stmt_s -> _node_permanent == 0 ))_stmt_del ( _au1_ss -> _stmt_s ) ;
if (_au1_ss -> _stmt__O11.__C11_else_stmt ){ 
# 1321 ""
_stmt_dcl ( _au1_ss -> _stmt__O11.__C11_else_stmt ) ;
(*_au1_ss )= (*_au1_ss -> _stmt__O11.__C11_else_stmt );
}
else { 
# 1325 ""
_au1_ss -> _node_base = 72 ;
_au1_ss -> _stmt__O10.__C10_e = dummy ;
_au1_ss -> _stmt_s = 0 ;
}
}
_au1_ss -> _stmt_s_list = _au7_sl ;
continue ;
}
}
}
_stmt_dcl ( _au1_ss -> _stmt_s ) ;
if (_au1_ss -> _stmt__O11.__C11_else_stmt ){ 
# 1337 ""
if (_au1_ss -> _stmt__O11.__C11_else_stmt -> _node_base == 118 )error ( (char *)"D as onlyS after `else'") ;
_stmt_dcl ( _au1_ss -> _stmt__O11.__C11_else_stmt ) ;
}
break ;
}
case 16 : 
# 1343 ""
inline_restr |= 8 ;
_au2_old_loop = curr_loop ;
curr_loop = _au1_ss ;
if (_au1_ss -> _stmt__O11.__C11_for_init ){ 
# 1347 ""
Pstmt _au4_fi ;

# 1347 ""
_au4_fi = _au1_ss -> _stmt__O11.__C11_for_init ;
switch (_au4_fi -> _node_base ){ 
# 1349 ""
case 72 : 
# 1350 ""
if (_au4_fi -> _stmt__O10.__C10_e == dummy ){ 
# 1351 ""
_au1_ss -> _stmt__O11.__C11_for_init = 0 ;
break ;
}
default : 
# 1355 ""
_stmt_dcl ( _au4_fi ) ;
break ;
case 118 : 
# 1358 ""
_stmt_dcl ( _au4_fi ) ;
switch (_au4_fi -> _node_base ){ 
# 1360 ""
case 116 : 
# 1361 ""
{ 
# 1362 ""
Pstmt _au7_tmp ;

# 1362 ""
_au7_tmp = (struct stmt *)_stmt__ctor ( (struct stmt *)0 , (unsigned char )72 , curloc , (struct stmt *)0 ) ;
(*_au7_tmp )= (*_au1_ss );
_au7_tmp -> _stmt__O11.__C11_for_init = 0 ;
(*_au1_ss )= (*_au4_fi );
if (_au1_ss -> _stmt_s )
# 1367 ""
_au1_ss -> _stmt_s -> _stmt_s_list = _au7_tmp ;
else 
# 1369 ""
_au1_ss -> _stmt_s = _au7_tmp ;
curr_block = (((struct block *)_au1_ss ));
_au2_tbl = curr_block -> _stmt_memtbl ;
Cstmt = (_au1_ss = _au7_tmp );
break ;
}
}
}
}
if (_au1_ss -> _stmt__O10.__C10_e == dummy )
# 1379 ""
_au1_ss -> _stmt__O10.__C10_e = 0 ;
else { 
# 1381 ""
_au1_ss -> _stmt__O10.__C10_e = _expr_typ ( _au1_ss -> _stmt__O10.__C10_e , _au2_tbl ) ;
_au1_ss -> _stmt__O10.__C10_e = check_cond ( _au1_ss -> _stmt__O10.__C10_e , (unsigned char )16 , _au2_tbl ) ;
}
if (_au1_ss -> _stmt_s -> _node_base == 118 )error ( (char *)"D as onlyS in for-loop") ;
_stmt_dcl ( _au1_ss -> _stmt_s ) ;
_au1_ss -> _stmt__O9.__C9_e2 = ((_au1_ss -> _stmt__O9.__C9_e2 == dummy )? (((struct expr *)0 )): _expr_typ ( _au1_ss -> _stmt__O9.__C9_e2 , _au2_tbl ) );
curr_loop = _au2_old_loop ;
break ;
case 118 : 
# 1390 ""
{ 
# 1391 ""
int _au4_non_trivial ;
int _au4_count ;
Pname _au4_tail ;

# 1391 ""
_au4_non_trivial = 0 ;
_au4_count = 0 ;
_au4_tail = _au1_ss -> _stmt__O9.__C9_d ;
{ Pname _au4_nn ;

# 1394 ""
_au4_nn = _au4_tail ;

# 1394 ""
for(;_au4_nn ;_au4_nn = _au4_nn -> _name_n_list ) { 
# 1395 ""
_au4_count ++ ;
if (_au4_nn -> _name_n_list )_au4_tail = _au4_nn -> _name_n_list ;
{ Pname _au5_n ;

# 1397 ""
_au5_n = _table_look ( _au2_tbl , _au4_nn -> _expr__O5.__C5_string , (unsigned char )0 ) ;
if (_au5_n && (_au5_n -> _expr__O7.__C7_n_table == _au2_tbl ))_au4_non_trivial = 2 ;
if (_au4_non_trivial == 2 )continue ;
if ((((_au4_nn -> _name_n_sto == 31 )&& (_au4_nn -> _expr__O4.__C4_tp -> _node_base != 108 ))|| _type_is_ref ( _au4_nn -> _expr__O4.__C4_tp ) )|| (_type_tconst ( _au4_nn ->
# 1400 ""
_expr__O4.__C4_tp ) && (fct_const == 0 )))
# 1402 ""
{ 
# 1403 ""
_au4_non_trivial = 2 ;
continue ;
}
{ Pexpr _au5_in ;

# 1406 ""
_au5_in = _au4_nn -> _expr__O6.__C6_n_initializer ;
if (_au5_in )
# 1408 ""
switch (_au5_in -> _node_base ){ 
# 1409 ""
case 124 : 
# 1410 ""
case 81 : 
# 1411 ""
_au4_non_trivial = 2 ;
continue ;
default : 
# 1414 ""
_au4_non_trivial = 1 ;
}
{ Pname _au5_cln ;

# 1416 ""
_au5_cln = _type_is_cl_obj ( _au4_nn -> _expr__O4.__C4_tp ) ;
if (_au5_cln == 0 )_au5_cln = cl_obj_vec ;
if (_au5_cln == 0 )continue ;
if (( (((struct classdef *)_au5_cln -> _expr__O4.__C4_tp ))-> _classdef_c_ctor ) ){ 
# 1420 ""
_au4_non_trivial = 2 ;
continue ;
}
if (( (((struct classdef *)_au5_cln -> _expr__O4.__C4_tp ))-> _classdef_c_dtor ) )_au4_non_trivial = 2 ;
}
}
}
}

# 1425 ""
while (_au1_ss -> _stmt_s_list && (_au1_ss -> _stmt_s_list -> _node_base == 118 )){ 
# 1426 ""
Pstmt _au5_sx ;

# 1426 ""
_au5_sx = _au1_ss -> _stmt_s_list ;
_au4_tail = (_au4_tail -> _name_n_list = _au5_sx -> _stmt__O9.__C9_d );
for(_au4_nn = _au5_sx -> _stmt__O9.__C9_d ;_au4_nn ;_au4_nn = _au4_nn -> _name_n_list ) { 
# 1429 ""
_au4_count ++ ;
if (_au4_nn -> _name_n_list )_au4_tail = _au4_nn -> _name_n_list ;
{ Pname _au6_n ;

# 1431 ""
_au6_n = _table_look ( _au2_tbl , _au4_nn -> _expr__O5.__C5_string , (unsigned char )0 ) ;
if (_au6_n && (_au6_n -> _expr__O7.__C7_n_table == _au2_tbl ))_au4_non_trivial = 2 ;
if (_au4_non_trivial == 2 )continue ;
if ((((_au4_nn -> _name_n_sto == 31 )&& (_au4_nn -> _expr__O4.__C4_tp -> _node_base != 108 ))|| _type_is_ref ( _au4_nn -> _expr__O4.__C4_tp ) )|| (_type_tconst ( _au4_nn ->
# 1434 ""
_expr__O4.__C4_tp ) && (fct_const == 0 )))
# 1436 ""
{ 
# 1437 ""
_au4_non_trivial = 2 ;
continue ;
}
{ Pexpr _au6_in ;

# 1440 ""
_au6_in = _au4_nn -> _expr__O6.__C6_n_initializer ;
if (_au6_in )
# 1442 ""
switch (_au6_in -> _node_base ){ 
# 1443 ""
case 124 : 
# 1444 ""
case 81 : 
# 1445 ""
_au4_non_trivial = 2 ;
continue ;
}
_au4_non_trivial = 1 ;
{ Pname _au6_cln ;

# 1449 ""
_au6_cln = _type_is_cl_obj ( _au4_nn -> _expr__O4.__C4_tp ) ;
if (_au6_cln == 0 )_au6_cln = cl_obj_vec ;
if (_au6_cln == 0 )continue ;
if (( (((struct classdef *)_au6_cln -> _expr__O4.__C4_tp ))-> _classdef_c_ctor ) ){ 
# 1453 ""
_au4_non_trivial = 2 ;
continue ;
}
if (( (((struct classdef *)_au6_cln -> _expr__O4.__C4_tp ))-> _classdef_c_dtor ) )continue ;
}
}
}
}

# 1458 ""
_au1_ss -> _stmt_s_list = _au5_sx -> _stmt_s_list ;
}
{ Pstmt _au4_next_st ;

# 1460 ""
_au4_next_st = _au1_ss -> _stmt_s_list ;
if ((_au4_non_trivial == 2 )|| ((_au4_non_trivial == 1 )&& ((curr_block -> _stmt__O10.__C10_own_tbl == 0 )|| (inline_restr & 3 ))))
# 1466 ""
{ 
# 1467 ""
if (curr_switch && (_au4_non_trivial == 2 )){
# 1467 ""

# 1468 ""
Pstmt _au6_cs ;
Pstmt _au6_ds ;
Pstmt _au6_bl ;

# 1468 ""
_au6_cs = curr_switch -> _stmt__O11.__C11_case_list ;
_au6_ds = curr_switch -> _stmt__O9.__C9_has_default ;

# 1471 ""
if (_au6_cs == 0 )
# 1472 ""
_au6_bl = _au6_ds ;
else if (_au6_ds == 0 )
# 1474 ""
_au6_bl = _au6_cs ;
else if (_au6_cs -> _stmt_where . _loc_line < _au6_ds -> _stmt_where . _loc_line )
# 1476 ""
_au6_bl = _au6_ds ;
else 
# 1478 ""
_au6_bl = _au6_cs ;
if (((_au6_bl == 0 )|| (_au6_bl -> _stmt_s -> _node_base != 116 ))&& (curr_switch -> _stmt_s -> _stmt_memtbl == _au2_tbl ))
# 1480 ""
errorFI_PC__ ( (int )'s' , (char
# 1480 ""
*)"non trivialD in switchS (try enclosing it in a block)") ;
}
_au1_ss -> _node_base = 116 ;
for(_au4_nn = _au1_ss -> _stmt__O9.__C9_d ;_au4_nn ;_au4_nn = _au4_nn -> _name_n_list ) { 
# 1484 ""
Pname _au6_n ;
if (((((curr_block -> _stmt__O10.__C10_own_tbl && (_au6_n = _table_look ( curr_block -> _stmt_memtbl , _au4_nn -> _expr__O5.__C5_string , (unsigned char )0 ) ))&& (_au6_n ->
# 1485 ""
_expr__O7.__C7_n_table -> _table_real_block == curr_block -> _stmt_memtbl -> _table_real_block ))&& (_au6_n -> _expr__O4.__C4_tp -> _node_base != 108 ))&& (_au6_n -> _expr__O4.__C4_tp -> _node_base != 76 ))&& (_au4_nn ->
# 1485 ""
_name_lex_level == _au6_n -> _name_lex_level ))
# 1490 ""
{ 
# 1565 ""
struct ea _au0__V36 ;

# 1490 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"twoDs of%n", (struct ea *)( ( (((struct ea *)(& _au0__V36 ))-> _ea__O1.__C1_p = ((char *)_au6_n )), ((((struct ea *)(&
# 1490 ""
_au0__V36 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
_au1_ss -> _stmt_s = _au4_next_st ;
_au1_ss -> _stmt_s_list = 0 ;
_au1_ss -> _stmt_memtbl = (struct table *)_table__ctor ( (struct table *)0 , (short )(_au4_count + 4 ), _au2_tbl , (struct name *)0 ) ;
_au1_ss -> _stmt_memtbl -> _table_real_block = curr_block -> _stmt_memtbl -> _table_real_block ;
_block_dcl ( ((struct block *)_au1_ss ), _au1_ss -> _stmt_memtbl ) ;
}
else { 
# 1499 ""
Pstmt _au5_sss ;

# 1499 ""
_au5_sss = _au1_ss ;
for(_au4_nn = _au1_ss -> _stmt__O9.__C9_d ;_au4_nn ;_au4_nn = _au4_nn -> _name_n_list ) { 
# 1501 ""
Pname _au6_n ;
if (((((curr_block -> _stmt__O10.__C10_own_tbl && (_au6_n = _table_look ( curr_block -> _stmt_memtbl , _au4_nn -> _expr__O5.__C5_string , (unsigned char )0 ) ))&& (_au6_n ->
# 1502 ""
_expr__O7.__C7_n_table -> _table_real_block == curr_block -> _stmt_memtbl -> _table_real_block ))&& (_au6_n -> _expr__O4.__C4_tp -> _node_base != 108 ))&& (_au6_n -> _expr__O4.__C4_tp -> _node_base != 76 ))&& (_au4_nn ->
# 1502 ""
_name_lex_level == _au6_n -> _name_lex_level ))
# 1507 ""
{ 
# 1508 ""
printf ( (char *)"\ndump tables: bl_level: %d", bl_level ) ;
{ 
# 1565 ""
struct ea _au0__V37 ;

# 1509 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"twoDs of%n", (struct ea *)( ( (((struct ea *)(& _au0__V37 ))-> _ea__O1.__C1_p = ((char *)_au6_n )), ((((struct ea *)(&
# 1509 ""
_au0__V37 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
_au6_n = _name_dcl ( _au4_nn , _au2_tbl , (unsigned char )108 ) ;
if (_au6_n == 0 ){ 
# 1513 ""
if (_au1_ss ){ 
# 1514 ""
_au1_ss -> _node_base = 72 ;
_au1_ss -> _stmt__O10.__C10_e = 0 ;
}
continue ;
}
{ Pexpr _au6_in ;

# 1520 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1519 ""
_au6_in = _au6_n -> _expr__O6.__C6_n_initializer ;
_au6_n -> _expr__O6.__C6_n_initializer = 0 ;
if (_au1_ss ){ 
# 1522 ""
_au5_sss -> _node_base = 72 ;
_au1_ss = 0 ;
}
else 
# 1526 ""
_au5_sss = (_au5_sss -> _stmt_s_list = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct
# 1526 ""
estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )72 ), _au5_sss -> _stmt_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt ->
# 1526 ""
_stmt__O10.__C10_e = ((struct expr *)0 )), ((_au0__Xthis__ctor_estmt ))) ) ) );
if (_au6_in ){ 
# 1528 ""
switch (_au6_in -> _node_base ){ 
# 1529 ""
case 146 : 
# 1530 ""
{ 
# 1531 ""
Pname _au9_fn ;

# 1531 ""
_au9_fn = _au6_in -> _expr__O7.__C7_fct_name ;
if (_au9_fn && (_au9_fn -> _name_n_oper == 161 ))break ;
}
default : 
# 1535 ""
_au6_in = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au6_n , _au6_in ) ;
# 1535 ""

# 1536 ""
_au6_in -> _expr__O4.__C4_tp = _au6_n -> _expr__O4.__C4_tp ;
}
_au5_sss -> _stmt__O10.__C10_e = _au6_in ;
}
else 
# 1541 ""
_au5_sss -> _stmt__O10.__C10_e = dummy ;
}
}

# 1543 ""
_au1_ss = _au5_sss ;
_au1_ss -> _stmt_s_list = _au4_next_st ;
}
break ;
}
}
}

# 1548 ""
case 116 : 
# 1549 ""
_block_dcl ( ((struct block *)_au1_ss ), _au2_tbl ) ;
break ;
case 1 : 
# 1552 ""
{ 
# 1553 ""
char *_au4_s ;
int _au4_ll ;
char *_au4_s2 ;

# 1553 ""
_au4_s = (((char *)_au1_ss -> _stmt__O10.__C10_e ));
_au4_ll = strlen ( (char *)_au4_s ) ;
_au4_s2 = (((char *)_new ( (long )((sizeof (char ))* (_au4_ll + 1 ))) ));
strcpy ( _au4_s2 , (char *)_au4_s ) ;
_au1_ss -> _stmt__O10.__C10_e = (((struct expr *)_au4_s2 ));
break ;
}
default : 
# 1561 ""
{ 
# 1565 ""
struct ea _au0__V38 ;

# 1565 ""
struct ea _au0__V39 ;

# 1561 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"badS(%p %d)", (struct ea *)( ( (((struct ea *)(& _au0__V38 ))-> _ea__O1.__C1_p = ((char *)_au1_ss )),
# 1561 ""
((((struct ea *)(& _au0__V38 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V39 ))-> _ea__O1.__C1_i = ((long )_au1_ss ->
# 1561 ""
_node_base )), ((((struct ea *)(& _au0__V39 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
Cstmt = _au1_ostmt ;
}
;

# 1566 ""
extern int in_class_dcl ;
char _block_dcl (_au0_this , _au0_tbl )
# 701 ""
struct block *_au0_this ;

# 1567 ""
Ptable _au0_tbl ;
{ 
# 1569 ""
int _au1_bit_old ;
int _au1_byte_old ;
int _au1_max_old ;
Pblock _au1_block_old ;

# 1584 ""
Pname _au2_nx ;

# 1569 ""
_au1_bit_old = bit_offset ;
_au1_byte_old = byte_offset ;
_au1_max_old = max_align ;
_au1_block_old = curr_block ;
if (_au0_this -> _node_base != 116 ){ 
# 1659 ""
struct ea _au0__V40 ;

# 1573 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"block::dcl(%d)", (struct ea *)( ( (((struct ea *)(& _au0__V40 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1573 ""
_node_base )), ((((struct ea *)(& _au0__V40 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} curr_block = _au0_this ;
if (_au0_this -> _stmt__O9.__C9_d ){ 
# 1576 ""
_au0_this -> _stmt__O10.__C10_own_tbl = 1 ;
if (_au0_this -> _stmt_memtbl == 0 ){ 
# 1578 ""
int _au3_nmem ;

# 1578 ""
_au3_nmem = (_name_no_of_names ( _au0_this -> _stmt__O9.__C9_d ) + 4 );
_au0_this -> _stmt_memtbl = (struct table *)_table__ctor ( (struct table *)0 , (short )_au3_nmem , _au0_tbl , (struct name *)0 ) ;
_au0_this -> _stmt_memtbl -> _table_real_block = (struct stmt *)_au0_this ;
}
else 
# 1583 ""
if (_au0_this -> _stmt_memtbl != _au0_tbl )errorFI_PC__ ( (int )'i' , (char *)"block::dcl(?)") ;
;
{ Pname _au2_n ;

# 1585 ""
_au2_n = _au0_this -> _stmt__O9.__C9_d ;

# 1585 ""
for(;_au2_n ;_au2_n = _au2_nx ) { 
# 1586 ""
_au2_nx = _au2_n -> _name_n_list ;
_name_dcl ( _au2_n , _au0_this -> _stmt_memtbl , (unsigned char )108 ) ;
switch (_au2_n -> _expr__O4.__C4_tp -> _node_base ){ 
# 1589 ""
case 6 : 
# 1590 ""
case 167 : 
# 1591 ""
case 13 : 
# 1592 ""
break ;
default : 
# 1594 ""
_name__dtor ( _au2_n , 1) ;
}
}
}
}
else _au0_this -> _stmt_memtbl = _au0_tbl ;
if (_au0_this -> _stmt_s ){ 
# 1601 ""
Pname _au2_odcl ;
Pname _au2_m ;
int _au2_i ;

# 1601 ""
_au2_odcl = Cdcl ;

# 1604 ""
_stmt_dcl ( _au0_this -> _stmt_s ) ;
if (_au0_this -> _stmt__O10.__C10_own_tbl )
# 1606 ""
for(_au2_m = _table_get_mem ( _au0_this -> _stmt_memtbl , _au2_i = 1 ) ;_au2_m ;_au2_m = _table_get_mem ( _au0_this -> _stmt_memtbl , ++ _au2_i )
# 1606 ""
) { 
# 1607 ""
Ptype _au3_t ;

# 1607 ""
_au3_t = _au2_m -> _expr__O4.__C4_tp ;
if (in_class_dcl )_au2_m -> _name_lex_level -= 1 ;
if (_au3_t == 0 ){ 
# 1610 ""
if (_au2_m -> _name_n_assigned_to == 0 )
# 1611 ""
{ 
# 1659 ""
struct ea _au0__V41 ;

# 1611 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"label %sU", (struct ea *)( ( (((struct ea *)(& _au0__V41 ))-> _ea__O1.__C1_p = ((char *)_au2_m -> _expr__O5.__C5_string )), ((((struct
# 1611 ""
ea *)(& _au0__V41 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au2_m -> _name_n_used == 0 )
# 1613 ""
{ 
# 1659 ""
struct ea _au0__V42 ;

# 1613 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"label %s not used", (struct ea *)( ( (((struct ea *)(& _au0__V42 ))-> _ea__O1.__C1_p = ((char *)_au2_m ->
# 1613 ""
_expr__O5.__C5_string )), ((((struct ea *)(& _au0__V42 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} continue ;
}
ll :
# 1617 ""
switch (_au3_t -> _node_base ){ 
# 1618 ""
case 97 : _au3_t = (((struct basetype *)_au3_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 1618 ""
goto ll ;
case 6 : 
# 1620 ""
case 167 : 
# 1621 ""
case 13 : 
# 1622 ""
case 108 : 
# 1623 ""
case 110 : continue ;
}
if (_au2_m -> _name_n_addr_taken == 0 ){ 
# 1626 ""
if (_au2_m -> _name_n_used ){ 
# 1627 ""
if (_au2_m -> _name_n_assigned_to ){ }
else 
# 1629 ""
{ 
# 1630 ""
switch (_au2_m ->
# 1630 ""
_name_n_scope ){ 
# 1631 ""
case 108 : 
# 1632 ""
Cdcl = _au2_m ;
if (((_au2_m -> _expr__O5.__C5_string [0 ])!= '_' )&& ((_au2_m -> _expr__O5.__C5_string [1 ])!= '_' ))
# 1634 ""
{ 
# 1659 ""
struct ea _au0__V43 ;

# 1634 ""
errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )'w' , & _au2_m -> _name_where , (char *)"%n used but not set", (struct ea *)( ( (((struct ea *)(& _au0__V43 ))->
# 1634 ""
_ea__O1.__C1_p = ((char *)_au2_m )), ((((struct ea *)(& _au0__V43 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
# 1634 ""
;
} }
}
}
else { 
# 1639 ""
if (_au2_m -> _name_n_assigned_to ){ }
else 
# 1641 ""
if (((_au2_m -> _expr__O5.__C5_string [0 ])!= '_' )|| ((_au2_m -> _expr__O5.__C5_string [1 ])!= '_' )){
# 1641 ""

# 1642 ""
switch (_au2_m -> _name_n_scope ){ 
# 1643 ""
case 136 : 
# 1644 ""
case 108 : 
# 1645 ""
Cdcl = _au2_m ;
{ 
# 1659 ""
struct ea _au0__V44 ;

# 1646 ""
errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )'w' , & _au2_m -> _name_where , (char *)"%n not used", (struct ea *)( ( (((struct ea *)(& _au0__V44 ))->
# 1646 ""
_ea__O1.__C1_p = ((char *)_au2_m )), ((((struct ea *)(& _au0__V44 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
# 1646 ""
;
} }
}
}
}
}
Cdcl = _au2_odcl ;
}
_au0_this -> _stmt__O9.__C9_d = 0 ;
if (bit_offset )byte_offset += SZ_WORD ;
bit_offset = _au1_bit_old ;
byte_offset = _au1_byte_old ;
curr_block = _au1_block_old ;
}
;

# 1660 ""
char _name_field_align (_au0_this )
# 641 ""
struct name *_au0_this ;

# 1661 ""
{ 
# 1662 ""
Pbase _au1_fld ;
int _au1_a ;

# 1680 ""
int _au1_x ;

# 1662 ""
_au1_fld = (((struct basetype *)_au0_this -> _expr__O4.__C4_tp ));
_au1_a = (F_SENSITIVE ? _type_align ( _au1_fld -> _basetype__O3.__C3_b_fieldtype ) : SZ_WORD );
if (max_align < _au1_a )max_align = _au1_a ;
if (_au1_fld -> _basetype_b_bits == 0 ){ 
# 1666 ""
int _au2_b ;
if (bit_offset )
# 1668 ""
_au1_fld -> _basetype_b_bits = (BI_IN_WORD - bit_offset );
else if (_au2_b = (byte_offset % SZ_WORD ))
# 1670 ""
_au1_fld -> _basetype_b_bits = (_au2_b * BI_IN_BYTE );
if (max_align < SZ_WORD )max_align = SZ_WORD ;
}
else if (bit_offset == 0 ){ 
# 1674 ""
int _au2_b ;

# 1674 ""
_au2_b = (byte_offset % SZ_WORD );
if (_au2_b ){ 
# 1676 ""
byte_offset -= _au2_b ;
bit_offset = (_au2_b * BI_IN_BYTE );
}
}
_au1_x = (bit_offset += _au1_fld -> _basetype_b_bits );
if (BI_IN_WORD < _au1_x ){ 
# 1682 ""
_au1_fld -> _basetype_b_offset = 0 ;
byte_offset += SZ_WORD ;
bit_offset = _au1_fld -> _basetype_b_bits ;
}
else { 
# 1687 ""
_au1_fld -> _basetype_b_offset = bit_offset ;
if (BI_IN_WORD == _au1_x ){ 
# 1689 ""
bit_offset = 0 ;
byte_offset += SZ_WORD ;
}
else 
# 1693 ""
bit_offset = _au1_x ;
}
_au0_this -> _name_n_offset = byte_offset ;
}
;

/* the end */
