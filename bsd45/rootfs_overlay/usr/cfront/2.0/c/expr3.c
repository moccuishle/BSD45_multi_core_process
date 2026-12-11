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
int pr_dominate (_au0_t1 , _au0_t2 )Ptype _au0_t1 ;

# 831 ""
Ptype _au0_t2 ;
{ 
# 833 ""
Pname _au1_cn1 ;
Pname _au1_cn2 ;

# 855 ""
Pclass _au1_c1 ;
Pclass _au1_c2 ;

# 833 ""
_au1_cn1 = _type_is_cl_obj ( _au0_t1 ) ;
_au1_cn2 = _type_is_cl_obj ( _au0_t2 ) ;
if ((_au1_cn1 == 0 )|| (_au1_cn2 == 0 )){ 
# 836 ""
Ptype _au2_p1 ;
Ptype _au2_p2 ;

# 836 ""
_au2_p1 = (struct type *)_type_is_ptr ( _au0_t1 ) ;
_au2_p2 = (struct type *)_type_is_ptr ( _au0_t2 ) ;
if (_au2_p1 && _au2_p2 ){ 
# 839 ""
_au1_cn1 = _type_is_cl_obj ( (((struct ptr *)_au2_p1 ))-> _pvtyp_typ ) ;
_au1_cn2 = _type_is_cl_obj ( (((struct ptr *)_au2_p2 ))-> _pvtyp_typ ) ;
if ((_au1_cn1 == 0 )|| (_au1_cn2 == 0 ))return (int )0 ;
}
else { 
# 844 ""
_au2_p1 = (struct type *)_type_is_ref ( _au0_t1 ) ;
_au2_p2 = (struct type *)_type_is_ref ( _au0_t2 ) ;
if (_au2_p1 && _au2_p2 ){ 
# 847 ""
_au1_cn1 = _type_is_cl_obj ( (((struct ptr *)_au2_p1 ))-> _pvtyp_typ ) ;
_au1_cn2 = _type_is_cl_obj ( (((struct ptr *)_au2_p2 ))-> _pvtyp_typ ) ;
if ((_au1_cn1 == 0 )|| (_au1_cn2 == 0 ))return (int )0 ;
}
else 
# 852 ""
return (int )0 ;
}
}
_au1_c1 = (((struct classdef *)_au1_cn1 -> _expr__O4.__C4_tp ));

# 855 ""
_au1_c2 = (((struct classdef *)_au1_cn2 -> _expr__O4.__C4_tp ));

# 857 ""
if (_classdef_has_base ( _au1_c1 , _au1_c2 ) )return 1 ;
if (_classdef_has_base ( _au1_c2 , _au1_c1 ) )return 2 ;
}
;

# 860 ""
static int exact1 ();
static int exact2 ();
static int exact3 ();
static Pname user_dominate (_au0_n1 , _au0_n2 )Pname _au0_n1 ;

# 863 ""
Pname _au0_n2 ;
{ 
# 865 ""
Pfct _au1_f1 ;
Pfct _au1_f2 ;
Pname _au1_a1 ;
Pname _au1_a2 ;
int _au1_k1 ;
int _au1_k2 ;

# 865 ""
_au1_f1 = (((struct fct *)_au0_n1 -> _expr__O4.__C4_tp ));
_au1_f2 = (((struct fct *)_au0_n2 -> _expr__O4.__C4_tp ));
_au1_a1 = _au1_f1 -> _fct_argtype ;
_au1_a2 = _au1_f2 -> _fct_argtype ;
_au1_k1 = (_au1_f1 -> _fct_nargs_known != 155 );
_au1_k2 = (_au1_f2 -> _fct_nargs_known != 155 );
if (_au1_k1 && (_au1_k2 == 0 ))return _au0_n1 ;
if (_au1_k2 && (_au1_k1 == 0 ))return _au0_n2 ;
for(;_au1_a1 && _au1_a2 ;( (_au1_a1 = _au1_a1 -> _name_n_list ), (_au1_a2 = _au1_a2 -> _name_n_list )) ) { 
# 874 ""
Ptype _au2_t1 ;
Ptype _au2_t2 ;

# 874 ""
_au2_t1 = _au1_a1 -> _expr__O4.__C4_tp ;
_au2_t2 = _au1_a2 -> _expr__O4.__C4_tp ;
}
if (_au1_a1 )return _au0_n1 ;
if (_au1_a2 )return _au0_n2 ;
return (struct name *)0 ;
}
;

# 881 ""
Pname dominate (_au0_n1 , _au0_n2 , _au0_arg , _au0_const_obj , _au0_level )Pname _au0_n1 ;

# 881 ""
Pname _au0_n2 ;

# 881 ""
Pexpr _au0_arg ;

# 881 ""
int _au0_const_obj ;

# 881 ""
int _au0_level ;
{ 
# 883 ""
Pname _au1_res ;
Pfct _au1_f1 ;
Pfct _au1_f2 ;
Pname _au1_a1 ;
Pname _au1_a2 ;
Pexpr _au1_e ;

# 883 ""
_au1_res = 0 ;
_au1_f1 = (((struct fct *)_au0_n1 -> _expr__O4.__C4_tp ));
_au1_f2 = (((struct fct *)_au0_n2 -> _expr__O4.__C4_tp ));
_au1_a1 = _au1_f1 -> _fct_argtype ;
_au1_a2 = _au1_f2 -> _fct_argtype ;
_au1_e = _au0_arg ;
if (_au1_e == 0 ){ 
# 890 ""
if (_au0_const_obj ){ 
# 891 ""
if (_au1_f1 -> _fct_f_const && (_au1_f2 -> _fct_f_const == 0 ))return _au0_n1 ;
if (_au1_f2 -> _fct_f_const && (_au1_f1 -> _fct_f_const == 0 ))return _au0_n2 ;
}
else { 
# 895 ""
if ((_au1_f1 -> _fct_f_const == 0 )&& _au1_f2 -> _fct_f_const )return _au0_n1 ;
if ((_au1_f2 -> _fct_f_const == 0 )&& _au1_f1 -> _fct_f_const )return _au0_n2 ;
}
return (struct name *)0 ;
}
for(;(_au1_a1 && _au1_a2 )&& _au1_e ;( ( (_au1_a1 = _au1_a1 -> _name_n_list ), (_au1_a2 = _au1_a2 -> _name_n_list )) , (_au1_e = _au1_e -> _expr__O6.__C6_e2 ))
# 900 ""
) { 
# 901 ""
Ptype _au2_t1 ;
Ptype _au2_t2 ;
Ptype _au2_at ;

# 905 ""
Pptr _au2_r1 ;
Pptr _au2_r2 ;

# 901 ""
_au2_t1 = _au1_a1 -> _expr__O4.__C4_tp ;
_au2_t2 = _au1_a2 -> _expr__O4.__C4_tp ;
_au2_at = _au1_e -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
if ((_au2_t1 == _au2_t2 )|| (_type_check ( _au2_t1 , _au2_t2 , (unsigned char )0 ) == 0 ))continue ;
_au2_r1 = _type_is_ref ( _au2_t1 ) ;

# 905 ""
_au2_r2 = _type_is_ref ( _au2_t2 ) ;

# 907 ""
if (const_problem ){ 
# 908 ""
Pname _au3_rr ;
if ((_type_check ( _au2_at , _au2_t1 , (unsigned char )0 ) == 0 )&& (const_problem == 0 )){ 
# 910 ""
if (_type_is_ptr ( _au2_t1 )
# 910 ""
)
# 911 ""
_au3_rr = _au0_n1 ;
else 
# 913 ""
goto nc ;
}
else if ((_type_check ( _au2_at , _au2_t2 , (unsigned char )0 ) == 0 )&& (const_problem == 0 )){ 
# 916 ""
if (_type_is_ptr (
# 916 ""
_au2_t2 ) )
# 917 ""
_au3_rr = _au0_n2 ;
else 
# 919 ""
goto nc ;
}
else if ((_au2_r1 && (_type_check ( _au2_r1 -> _pvtyp_typ , _au2_at , (unsigned char )0 ) == 0 ))&& (const_problem == 0 ))
# 922 ""
_au3_rr =
# 922 ""
_au0_n1 ;
else if ((_au2_r2 && (_type_check ( _au2_r2 -> _pvtyp_typ , _au2_at , (unsigned char )0 ) == 0 ))&& (const_problem == 0 ))
# 924 ""
_au3_rr =
# 924 ""
_au0_n2 ;
else 
# 926 ""
return (struct name *)0 ;
if (_au1_res && (_au1_res != _au3_rr ))return (struct name *)0 ;
_au1_res = _au3_rr ;
continue ;
}
nc :
# 932 ""
if (_au2_r2 && ((_au2_t1 == (struct type *)_au2_r2 )|| (_type_check ( _au2_t1 , _au2_r2 -> _pvtyp_typ , (unsigned char )0 ) == 0 )))continue
# 932 ""
;
if (_au2_r1 && ((_au2_t2 == (struct type *)_au2_r1 )|| (_type_check ( _au2_t2 , _au2_r1 -> _pvtyp_typ , (unsigned char )0 ) == 0 )))continue
# 933 ""
;
{ int _au2_r ;

# 934 ""
_au2_r = pr_dominate ( _au2_t1 , _au2_t2 ) ;
if (_au2_r ){ 
# 936 ""
Pname _au3_rr ;

# 936 ""
_au3_rr = ((_au2_r == 1 )? _au0_n1 : _au0_n2 );
if (_au1_res && (_au1_res != _au3_rr ))return (struct name *)0 ;
_au1_res = _au3_rr ;
continue ;
}
_au2_r = pr_dominate ( _au2_t1 , _au2_at ) ;
if (_au2_r == 2 ){ 
# 943 ""
if (_au1_res && (_au1_res != _au0_n1 ))return (struct name *)0 ;
_au1_res = _au0_n1 ;
_au2_r = pr_dominate ( _au2_t2 , _au2_at ) ;
if (_au2_r == 2 )return (struct name *)0 ;
continue ;
}
_au2_r = pr_dominate ( _au2_t2 , _au2_at ) ;
if (_au2_r == 2 ){ 
# 951 ""
if (_au1_res && (_au1_res != _au0_n2 ))return (struct name *)0 ;
_au1_res = _au0_n2 ;
continue ;
}
{ Pname _au2_rr ;

# 955 ""
_au2_rr = 0 ;
if ((_au2_t1 == _au2_at )|| exact1 ( _au1_a1 , _au2_at ) )
# 957 ""
_au2_rr = _au0_n1 ;
else if ((_au2_t2 == _au2_at )|| exact1 ( _au1_a2 , _au2_at ) )
# 959 ""
_au2_rr = _au0_n2 ;
else if (1 < _au0_level ){ 
# 961 ""
if (exact2 ( _au1_a1 , _au2_at ) )
# 962 ""
_au2_rr = _au0_n1 ;
if (exact2 ( _au1_a2 , _au2_at ) ){ 
# 964 ""
if (_au2_rr )return (struct name *)0 ;
_au2_rr = _au0_n2 ;
}
}
else if (1 < _au0_level ){ 
# 969 ""
if (exact3 ( _au1_a1 , _au2_at ) )
# 970 ""
_au2_rr = _au0_n1 ;
if (exact3 ( _au1_a2 , _au2_at ) ){ 
# 972 ""
if (_au2_rr )return (struct name *)0 ;
_au2_rr = _au0_n2 ;
}
}
if (_au2_rr ){ 
# 977 ""
if (_au1_res && (_au1_res != _au2_rr ))return (struct name *)0 ;
_au1_res = _au2_rr ;
continue ;
}
}
}
}

# 982 ""
if (_au1_e ){ 
# 983 ""
int _au2_k1 ;
int _au2_k2 ;

# 983 ""
_au2_k1 = (_au1_f1 -> _fct_nargs_known != 155 );
_au2_k2 = (_au1_f2 -> _fct_nargs_known != 155 );
if (_au1_a1 && (_type_check ( _au1_a1 -> _expr__O4.__C4_tp , _au1_e -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp , (unsigned char )70 ) == 0 ))return _au0_n1 ;
# 985 ""

# 986 ""
if (_au1_a2 && (_type_check ( _au1_a2 -> _expr__O4.__C4_tp , _au1_e -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp , (unsigned char )70 ) == 0 ))return _au0_n2 ;
# 986 ""

# 987 ""
if (_au2_k1 && _au2_k2 )return (struct name *)0 ;
}
if (((_au1_a1 == 0 )&& _au1_a2 )&& (_au1_a2 -> _expr__O6.__C6_n_initializer == 0 ))return (struct name *)0 ;
if (((_au1_a2 == 0 )&& _au1_a1 )&& (_au1_a1 -> _expr__O6.__C6_n_initializer == 0 ))return (struct name *)0 ;
if (_au1_res == 0 )
# 992 ""
if (_au0_const_obj ){ 
# 993 ""
if (_au1_f1 -> _fct_f_const && (_au1_f2 -> _fct_f_const == 0 ))return _au0_n1 ;
if (_au1_f2 -> _fct_f_const && (_au1_f1 -> _fct_f_const == 0 ))return _au0_n2 ;
}
else { 
# 997 ""
if ((_au1_f1 -> _fct_f_const == 0 )&& _au1_f2 -> _fct_f_const )return _au0_n1 ;
if ((_au1_f2 -> _fct_f_const == 0 )&& _au1_f1 -> _fct_f_const )return _au0_n2 ;
}
return _au1_res ;
}
;

# 1002 ""
Pname Ntmp ;
static int refd ;
extern struct loc no_where ;
extern Pname make_tmp (_au0_c , _au0_t , _au0_tbl )char _au0_c ;

# 1005 ""
Ptype _au0_t ;

# 1005 ""
Ptable _au0_tbl ;
{ 
# 1007 ""
Pname _au1_tn ;

# 1021 ""
Pname _au1_tmpx ;

# 1029 ""
Pname _au1_tmp ;

# 1007 ""
_au1_tn = _au0_tbl -> _table_t_name ;
if (_au1_tn && _au1_tn -> _expr__O4.__C4_tp )errorFI_PC__ ( (int )'s' , (char *)"defaultA too complicated") ;
if (Ntmp == 0 ){ 
# 1010 ""
Pname _au2_cn ;

# 1010 ""
_au2_cn = _type_is_cl_obj ( _au0_t ) ;
if (_au2_cn && ( (((struct classdef *)_au2_cn -> _expr__O4.__C4_tp ))-> _classdef_c_dtor ) )Ntmp = _au2_cn ;
}
if (Cstmt ){ 
# 1014 ""
if (Cstmt -> _stmt_memtbl == 0 )Cstmt -> _stmt_memtbl = (struct table *)_table__ctor ( (struct table *)0 , (short )4 , _au0_tbl ,
# 1014 ""
(struct name *)0 ) ;
_au0_tbl = Cstmt -> _stmt_memtbl ;
}
else if (_au0_tbl == gtbl ){ 
# 1018 ""
if (sti_tbl == 0 )sti_tbl = (struct table *)_table__ctor ( (struct table *)0 , (short )8 , gtbl ,
# 1018 ""
(struct name *)0 ) ;
_au0_tbl = sti_tbl ;
}
_au1_tmpx = (struct name *)_name__ctor ( (struct name *)0 , make_name ( (unsigned char )_au0_c ) ) ;
_au1_tmpx -> _name_where = no_where ;
_au1_tmpx -> _expr__O4.__C4_tp = _au0_t ;
(_type_tsizeof ( _au0_t ) );
if (_au0_t -> _node_base == 119 ){ 
# 1026 ""
Pclass _au2_cl ;

# 1026 ""
_au2_cl = (((struct classdef *)(((struct basetype *)_au0_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
if (_au2_cl -> _classdef_lex_level )_au1_tmpx -> _name_lex_level = _au2_cl -> _classdef_lex_level ;
}
_au1_tmp = _name_dcl ( _au1_tmpx , _au0_tbl , (unsigned char )136 ) ;
_name__dtor ( _au1_tmpx , 1) ;
_au1_tmp -> _name_n_scope = 108 ;
return _au1_tmp ;
}
;

# 1034 ""
extern Pexpr init_tmp (_au0_tmp , _au0_init , _au0_tbl )Pname _au0_tmp ;

# 1034 ""
Pexpr _au0_init ;

# 1034 ""
Ptable _au0_tbl ;
{ 
# 1036 ""
Pname _au1_cn ;
Pname _au1_ct ;

# 1055 ""
Pexpr _au1_ass ;

# 1036 ""
_au1_cn = _type_is_cl_obj ( _au0_tmp -> _expr__O4.__C4_tp ) ;
_au1_ct = (_au1_cn ? ( (((struct classdef *)_au1_cn -> _expr__O4.__C4_tp ))-> _classdef_c_itor ) : (((struct name *)0 )));
_au0_tmp -> _name_n_assigned_to = 1 ;
if (_au1_ct ){ 
# 1040 ""
if (refd ){ 
# 1041 ""
switch (_au0_init -> _expr__O5.__C5_e1 -> _node_base ){ 
# 1042 ""
case 85 : 
# 1043 ""
case 44 : 
# 1044 ""
case 111 :
# 1044 ""

# 1045 ""
if (_type_is_ptr ( _au0_init -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ) )
# 1046 ""
_au0_init = _au0_init -> _expr__O5.__C5_e1 ;
else 
# 1048 ""
_au0_init = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )147 , _au0_init , _expr_address ( _au0_init -> _expr__O5.__C5_e1 ) )
# 1048 ""
;
}
if (_au1_ct -> _expr__O4.__C4_tp -> _node_base == 76 )_au1_ct = (((struct gen *)_au1_ct -> _expr__O4.__C4_tp ))-> _gen_fct_list -> _name_list_f ;
_au0_tbl = 0 ;
}
return call_ctor ( _au0_tbl , (struct expr *)_au0_tmp , (struct expr *)_au1_ct , _au0_init , 45 , (struct expr *)0 ) ;
}
_au1_ass = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au0_tmp , _au0_init ) ;
_au1_ass -> _expr__O4.__C4_tp = _au0_tmp -> _expr__O4.__C4_tp ;
return _au1_ass ;
}
;

# 1059 ""
static int exact3 (_au0_nn , _au0_at )Pname _au0_nn ;

# 1059 ""
Ptype _au0_at ;
{ 
# 1062 ""
Ptype _au1_nt ;

# 1061 ""
if (_au0_nn == 0 )return (int )0 ;
_au1_nt = _au0_nn -> _expr__O4.__C4_tp ;
if (_au0_at == _au1_nt )return 1 ;
return (_type_check ( _au1_nt , _au0_at , (unsigned char )70 ) == 0 );
}
;

# 1066 ""
static int exact1 (_au0_nn , _au0_at )Pname _au0_nn ;

# 1066 ""
Ptype _au0_at ;
{ 
# 1069 ""
Ptype _au1_nt ;

# 1068 ""
if (_au0_nn == 0 )return (int )0 ;
_au1_nt = _au0_nn -> _expr__O4.__C4_tp ;
if (_au0_at == _au1_nt )return 1 ;
if (_type_check ( _au1_nt , _au0_at , (unsigned char )0 ) ){ 
# 1072 ""
if (const_problem )return 1 ;
{ Pptr _au2_rt ;

# 1075 ""
Pptr _au2_art ;

# 1073 ""
_au2_rt = _type_is_ref ( _au1_nt ) ;
if (_au2_rt && ((_type_check ( _au0_at , (((struct ptr *)_au2_rt ))-> _pvtyp_typ , (unsigned char )0 ) == 0 )|| const_problem ))return 1 ;
# 1074 ""

# 1075 ""
_au2_art = _type_is_ptr ( _au0_at ) ;
if (_au2_rt && _au2_art )return (int )0 ;
if (_au2_rt || (_au2_rt = _type_is_ptr ( _au1_nt ) )){ 
# 1078 ""
if (_au2_art == 0 )_au2_art = _type_is_ref ( _au0_at ) ;
if (_au2_art ){ 
# 1080 ""
if (_type_check ( _au2_art -> _pvtyp_typ , _au2_rt -> _pvtyp_typ , (unsigned char )0 ) ){ 
# 1081 ""
if (const_problem )return
# 1081 ""
1 ;
}
else 
# 1084 ""
return 1 ;
}
}
return (int )0 ;
}
}

# 1089 ""
return 1 ;
}
;

# 1091 ""
Pexpr Ninit ;
int Nstd = 0 ;
bit exact_match (_au0_n , _au0_arg )Pname _au0_n ;

# 1093 ""
Pexpr _au0_arg ;
{ 
# 1095 ""
Pfct _au1_f ;
register Pexpr _au1_e ;
register Pname _au1_nn ;

# 1095 ""
_au1_f = (((struct fct *)_au0_n -> _expr__O4.__C4_tp ));

# 1098 ""
for(( (_au1_e = _au0_arg ), (_au1_nn = _au1_f -> _fct_argtype )) ;_au1_e ;( (_au1_e = _au1_e -> _expr__O6.__C6_e2 ), (_au1_nn = _au1_nn -> _name_n_list )) )
# 1098 ""
{ 
# 1099 ""
Pexpr _au2_a ;
Ptype _au2_at ;

# 1099 ""
_au2_a = _au1_e -> _expr__O5.__C5_e1 ;
_au2_at = _au2_a -> _expr__O4.__C4_tp ;
if (_au2_at -> _node_base == 141 )return (unsigned char )0 ;
if (_au2_at -> _node_base == 138 )_au2_at = (struct type *)int_type ;
if (exact1 ( _au1_nn , _au2_at ) == 0 )return (unsigned char )0 ;
}
if (_au1_nn ){ 
# 1106 ""
Ninit = _au1_nn -> _expr__O6.__C6_n_initializer ;
return (unsigned char )(Ninit != 0 );
}
return (unsigned char )1 ;
}
;

# 1111 ""
static int exact2 (_au0_nn , _au0_at )Pname _au0_nn ;

# 1111 ""
Ptype _au0_at ;
{ 
# 1113 ""
atat :
# 1114 ""
switch (_au0_at -> _node_base ){ 
# 1115 ""
case 97 : 
# 1116 ""
_au0_at = (((struct basetype *)_au0_at ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto atat ;
case 121 : 
# 1119 ""
_au0_at = (struct type *)(((struct enumdef *)(((struct basetype *)_au0_at ))-> _basetype_b_name -> _expr__O4.__C4_tp ))-> _enumdef_e_type ;
break ;
case 138 : 
# 1122 ""
_au0_at = (struct type *)int_type ;
break ;
case 5 : 
# 1125 ""
case 29 : 
# 1126 ""
_au0_at = (struct type *)(((((struct basetype *)_au0_at ))-> _basetype_b_unsigned && (_type_tsizeof ( _au0_at ) == SZ_INT ))? uint_type :
# 1126 ""
int_type );
break ;
case 15 : 
# 1129 ""
_au0_at = (struct type *)double_type ;
}
if (_au0_nn == 0 )return (int )0 ;
{ Ptype _au1_nt ;

# 1132 ""
_au1_nt = _au0_nn -> _expr__O4.__C4_tp ;
if (_au0_at == _au1_nt )return 1 ;
if (_type_check ( _au1_nt , _au0_at , (unsigned char )0 ) ){ 
# 1135 ""
if (const_problem )return 1 ;
{ Pptr _au2_rt ;

# 1136 ""
_au2_rt = _type_is_ref ( _au1_nt ) ;
if (_au2_rt && ((_type_check ( _au0_at , (((struct ptr *)_au2_rt ))-> _pvtyp_typ , (unsigned char )0 ) == 0 )|| const_problem ))return 1 ;
# 1137 ""

# 1138 ""
{ Pptr _au2_art ;

# 1138 ""
_au2_art = _type_is_ptr ( _au0_at ) ;
if (_au2_rt && _au2_art )return (int )0 ;
if (_au2_rt || (_au2_rt = _type_is_ptr ( _au1_nt ) )){ 
# 1141 ""
if (_au2_art == 0 )_au2_art = _type_is_ref ( _au0_at ) ;
if (_au2_art ){ 
# 1143 ""
if (_type_check ( _au2_art -> _pvtyp_typ , _au2_rt -> _pvtyp_typ , (unsigned char )0 ) ){ 
# 1144 ""
if (const_problem )return
# 1144 ""
1 ;
}
else 
# 1147 ""
return 1 ;
}
}
return (int )0 ;
}
}
}

# 1152 ""
return 1 ;
}
}
;

# 1154 ""
bit prom_match (_au0_n , _au0_arg )Pname _au0_n ;

# 1154 ""
Pexpr _au0_arg ;
{ 
# 1156 ""
Pfct _au1_f ;
register Pexpr _au1_e ;
register Pname _au1_nn ;

# 1156 ""
_au1_f = (((struct fct *)_au0_n -> _expr__O4.__C4_tp ));

# 1159 ""
for(( (_au1_e = _au0_arg ), (_au1_nn = _au1_f -> _fct_argtype )) ;_au1_e ;( (_au1_e = _au1_e -> _expr__O6.__C6_e2 ), (_au1_nn = _au1_nn -> _name_n_list )) )
# 1159 ""
{ 
# 1160 ""
Pexpr _au2_a ;
Ptype _au2_at ;

# 1160 ""
_au2_a = _au1_e -> _expr__O5.__C5_e1 ;
_au2_at = _au2_a -> _expr__O4.__C4_tp ;
if (_au2_at -> _node_base == 141 )return (unsigned char )0 ;
if (exact2 ( _au1_nn , _au2_at ) == 0 )return (unsigned char )0 ;
}
if (_au1_nn ){ 
# 1166 ""
Ninit = _au1_nn -> _expr__O6.__C6_n_initializer ;
return (unsigned char )(Ninit != 0 );
}
return (unsigned char )1 ;
}
;

# 1171 ""
bit std_match (_au0_n , _au0_arg )Pname _au0_n ;

# 1171 ""
Pexpr _au0_arg ;
{ 
# 1173 ""
Pfct _au1_f ;
register Pexpr _au1_e ;
register Pname _au1_nn ;

# 1173 ""
_au1_f = (((struct fct *)_au0_n -> _expr__O4.__C4_tp ));

# 1176 ""
for(( (_au1_e = _au0_arg ), (_au1_nn = _au1_f -> _fct_argtype )) ;_au1_e ;( (_au1_e = _au1_e -> _expr__O6.__C6_e2 ), (_au1_nn = _au1_nn -> _name_n_list )) )
# 1176 ""
{ 
# 1177 ""
Pexpr _au2_a ;
Ptype _au2_at ;

# 1181 ""
Ptype _au2_nt ;

# 1177 ""
_au2_a = _au1_e -> _expr__O5.__C5_e1 ;
_au2_at = _au2_a -> _expr__O4.__C4_tp ;
if (_au2_at -> _node_base == 141 )return (unsigned char )0 ;
if (_au1_nn == 0 )return (unsigned char )0 ;
_au2_nt = _au1_nn -> _expr__O4.__C4_tp ;
tptp :
# 1183 ""
switch (_au2_nt -> _node_base ){ 
# 1184 ""
case 97 : 
# 1185 ""
_au2_nt = (((struct basetype *)_au2_nt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto tptp ;
case 158 : 
# 1188 ""
if ((_au2_at == (struct type *)zero_type )&& (_type_is_ptr ( (((struct ptr *)_au2_nt ))-> _pvtyp_typ ) == 0 ))return (unsigned char
# 1188 ""
)0 ;
if (_type_check ( _au2_nt , _au2_at , (unsigned char )78 ) ){ 
# 1190 ""
Pptr _au4_pt ;

# 1191 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1190 ""
_au4_pt = ( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr))) ),
# 1190 ""
( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = _au2_at ), ((_au0__Xthis__ctor_ptr ))) ) ) )
# 1190 ""
))) ;
_au2_nt -> _node_base = 125 ;
if (_type_check ( _au2_nt , (struct type *)_au4_pt , (unsigned char )78 ) ){ 
# 1193 ""
_au2_nt -> _node_base = 158 ;
_delete ( (char *)_au4_pt ) ;
return (unsigned char )0 ;
}
_au2_nt -> _node_base = 158 ;
_delete ( (char *)_au4_pt ) ;
}
break ;
default : 
# 1202 ""
switch (_au2_at -> _node_base ){ 
# 1203 ""
default : 
# 1204 ""
if (_type_check ( _au2_nt , _au2_at , (unsigned char )78 )
# 1204 ""
)return (unsigned char )0 ;
break ;
case 76 : 
# 1207 ""
{ 
# 1208 ""
register Plist _au5_gl ;
int _au5_no_match ;

# 1209 ""
_au5_no_match = 1 ;
for(_au5_gl = (((struct gen *)_au2_at ))-> _gen_fct_list ;_au5_gl ;_au5_gl = _au5_gl -> _name_list_l ) { 
# 1211 ""
if (_type_check ( _au2_nt , _au5_gl -> _name_list_f -> _expr__O4.__C4_tp , (unsigned
# 1211 ""
char )78 ) == 0 ){ 
# 1212 ""
_au5_no_match = 0 ;
break ;
}
}
if (_au5_no_match )return (unsigned char )0 ;
}
}
}
}
if (_au1_nn ){ 
# 1222 ""
Ninit = _au1_nn -> _expr__O6.__C6_n_initializer ;
return (unsigned char )(Ninit != 0 );
}
return (unsigned char )1 ;
}
;

# 1227 ""
Pname Ncoerce ;
int ref_cast = 0 ;
extern bit can_coerce (_au0_t1 , _au0_t2 )Ptype _au0_t1 ;

# 1229 ""
Ptype _au0_t2 ;
{ 
# 1231 ""
int _au1_zz ;

# 1231 ""
_au1_zz = 0 ;
Ncoerce = 0 ;
if (_au0_t2 -> _node_base == 141 )return (unsigned char )0 ;
tptp :
# 1235 ""
switch (_au0_t1 -> _node_base ){ 
# 1236 ""
case 97 : 
# 1237 ""
_au0_t1 = (((struct basetype *)_au0_t1 ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto tptp ;
case 158 : 
# 1240 ""
rloop :
# 1241 ""
switch (_au0_t2 -> _node_base ){ 
# 1242 ""
case 97 : 
# 1243 ""
_au0_t2 = (((struct basetype *)_au0_t2 ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto rloop ;
default : 
# 1246 ""
{ Ptype _au4_tt2 ;

# 1247 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1246 ""
_au4_tt2 = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr)))
# 1246 ""
), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = _au0_t2 ), ((_au0__Xthis__ctor_ptr ))) ) )
# 1246 ""
) ))) ;
if (_type_check ( _au0_t1 , _au4_tt2 , (unsigned char )78 ) == 0 )return (unsigned char )1 ;
if (ref_cast )break ;
{ Ptype _au4_tt1 ;

# 1249 ""
_au4_tt1 = (((struct ptr *)_au0_t1 ))-> _pvtyp_typ ;
while (_au4_tt1 -> _node_base == 97 )_au4_tt1 = (((struct basetype *)_au4_tt1 ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
{ int _au4_bc ;

# 1251 ""
_au4_bc = (((struct basetype *)_au4_tt1 ))-> _basetype_b_const ;
(((struct basetype *)_au4_tt1 ))-> _basetype_b_const = 0 ;
{ int _au4_i ;

# 1253 ""
_au4_i = can_coerce ( _au4_tt1 , _au0_t2 ) ;
(((struct basetype *)_au4_tt1 ))-> _basetype_b_const = _au4_bc ;
if (_au4_i )return (unsigned char )_au4_i ;
_au1_zz = 1 ;
}
}
}
}
}
}

# 1260 ""
{ Pname _au1_c1 ;
Pname _au1_c2 ;
int _au1_val ;

# 1260 ""
_au1_c1 = _type_is_cl_obj ( _au0_t1 ) ;
_au1_c2 = _type_is_cl_obj ( _au0_t2 ) ;
_au1_val = 0 ;
if (ref_cast || _au1_zz )goto oper_coerce ;
if (_au1_c1 ){ 
# 1265 ""
Pclass _au2_cl ;

# 1265 ""
_au2_cl = (((struct classdef *)_au1_c1 -> _expr__O4.__C4_tp ));
if (_au1_c2 && (_au1_c2 -> _expr__O4.__C4_tp == (struct type *)_au2_cl ))return (unsigned char )1 ;
{ Pname _au2_ctor ;

# 1267 ""
_au2_ctor = ( _au2_cl -> _classdef_c_ctor ) ;
if (_au2_ctor == 0 )goto oper_coerce ;
{ register Pfct _au2_f ;

# 1269 ""
_au2_f = (((struct fct *)_au2_ctor -> _expr__O4.__C4_tp ));
switch (_au2_f -> _node_base ){ 
# 1271 ""
case 108 : 
# 1272 ""
switch (_au2_f -> _fct_nargs ){ 
# 1273 ""
case 1 : 
# 1274 ""
one :
# 1275 ""
{ Ptype _au5_tt ;

# 1275 ""
_au5_tt = _au2_f -> _fct_argtype -> _expr__O4.__C4_tp ;
if (_type_check ( _au5_tt , _au0_t2 , (unsigned char )78 ) == 0 )
# 1277 ""
_au1_val = 1 ;
else if (const_problem ){ 
# 1279 ""
Pptr _au6_p1 ;

# 1279 ""
_au6_p1 = _type_is_ptr_or_ref ( _au5_tt ) ;
if ((_au6_p1 == 0 )|| _type_tconst ( _au6_p1 -> _pvtyp_typ ) )_au1_val = 1 ;
}
if (_au5_tt = (struct type *)_type_is_ref ( _au5_tt ) ){ 
# 1283 ""
Pptr _au6_pt ;

# 1284 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1283 ""
_au6_pt = ( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr))) ),
# 1283 ""
( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = _au0_t2 ), ((_au0__Xthis__ctor_ptr ))) ) ) )
# 1283 ""
))) ;
_au5_tt -> _node_base = 125 ;
if (_type_check ( _au5_tt , (struct type *)_au6_pt , (unsigned char )78 ) == 0 )_au1_val = 1 ;
_au5_tt -> _node_base = 158 ;
_delete ( (char *)_au6_pt ) ;
}
goto oper_coerce ;
}
default : 
# 1292 ""
if (_au2_f -> _fct_argtype -> _name_n_list -> _expr__O6.__C6_n_initializer )goto one ;
case 0 : 
# 1294 ""
goto oper_coerce ;
}
case 76 : 
# 1297 ""
{ register Plist _au4_gl ;
for(_au4_gl = (((struct gen *)_au2_f ))-> _gen_fct_list ;_au4_gl ;_au4_gl = _au4_gl -> _name_list_l ) { 
# 1299 ""
Pname _au5_nn ;
Pfct _au5_ff ;

# 1299 ""
_au5_nn = _au4_gl -> _name_list_f ;
_au5_ff = (((struct fct *)_au5_nn -> _expr__O4.__C4_tp ));
switch (_au5_ff -> _fct_nargs ){ 
# 1302 ""
case 0 : 
# 1303 ""
break ;
case 1 : 
# 1305 ""
over_one :
# 1306 ""
{ Ptype _au7_tt ;

# 1306 ""
_au7_tt = _au5_ff -> _fct_argtype -> _expr__O4.__C4_tp ;
if (_type_check ( _au7_tt , _au0_t2 , (unsigned char )78 ) == 0 )
# 1308 ""
_au1_val = 1 ;
else if (const_problem ){ 
# 1310 ""
Pptr _au8_p1 ;

# 1310 ""
_au8_p1 = _type_is_ptr_or_ref ( _au7_tt ) ;
if ((_au8_p1 == 0 )|| _type_tconst ( _au8_p1 -> _pvtyp_typ ) )_au1_val = 1 ;
}
if (_au7_tt = (struct type *)_type_is_ref ( _au7_tt ) ){ 
# 1314 ""
Pptr _au8_pt ;

# 1315 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1314 ""
_au8_pt = ( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr))) ),
# 1314 ""
( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = _au0_t2 ), ((_au0__Xthis__ctor_ptr ))) ) ) )
# 1314 ""
))) ;
_au7_tt -> _node_base = 125 ;
if (_type_check ( _au7_tt , (struct type *)_au8_pt , (unsigned char )78 ) == 0 ){ 
# 1317 ""
_au7_tt -> _node_base = 158 ;
_delete ( (char *)_au8_pt ) ;
_au1_val = 1 ;
goto oper_coerce ;
}
_au7_tt -> _node_base = 158 ;
_delete ( (char *)_au8_pt ) ;
}
break ;
}
default : 
# 1328 ""
if (_au5_ff -> _fct_argtype -> _name_n_list -> _expr__O6.__C6_n_initializer )goto over_one ;
}
}
goto oper_coerce ;
}
default : 
# 1334 ""
{ 
# 1394 ""
struct ea _au0__V12 ;

# 1334 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"cannot_coerce(%k)\n", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))-> _ea__O1.__C1_i = ((long )_au2_f ->
# 1334 ""
_node_base )), ((((struct ea *)(& _au0__V12 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
}
}

# 1337 ""
oper_coerce :
# 1338 ""
if (_au1_c2 ){ 
# 1339 ""
Pclass _au2_cl ;
int _au2_std ;
int _au2_oval ;
extern Pname conv_dominates ();

# 1339 ""
_au2_cl = (((struct classdef *)_au1_c2 -> _expr__O4.__C4_tp ));
_au2_std = 0 ;
_au2_oval = _au1_val ;

# 1343 ""
{ Pname _au2_ox ;

# 1343 ""
Pname _au2_on ;

# 1343 ""
_au2_on = _au2_cl -> _classdef_conv ;

# 1343 ""
for(;_au2_on ;_au2_on = _au2_ox ) { 
# 1344 ""
Pfct _au3_f ;

# 1344 ""
_au3_f = (((struct fct *)_au2_on -> _expr__O4.__C4_tp ));
_au2_ox = _au2_on -> _name_n_list ;
Nstd = 0 ;
if (_type_check ( _au0_t1 , _au3_f -> _fct_returns , (unsigned char )78 ) == 0 ){ 
# 1348 ""
if (Nstd == 0 ){ 
# 1349 ""
Pname _au5_old ;
# 1349 ""
_au5_old = Ncoerce ;
if (_au2_std ){ 
# 1351 ""
_au1_val = (_au2_oval + 1 );
_au2_std = 0 ;
Ncoerce = _au2_on ;
}
else if (Ncoerce == 0 ){ 
# 1356 ""
_au1_val ++ ;
Ncoerce = _au2_on ;
}
else if ((Ncoerce = conv_dominates ( Ncoerce , _au2_on ) )== 0 ){ 
# 1360 ""
if (_au1_val == 1 ){ 
# 1361 ""
Ptype _au7_ton ;
Ptype _au7_tco ;

# 1361 ""
_au7_ton = (((struct fct *)_au2_on -> _expr__O4.__C4_tp ))-> _fct_returns ;
_au7_tco = (((struct fct *)_au5_old -> _expr__O4.__C4_tp ))-> _fct_returns ;
if (_type_check ( _au0_t1 , _au7_ton , (unsigned char )0 ) == 0 )
# 1364 ""
;
else if (_type_check ( _au0_t1 , _au7_tco , (unsigned char )0 ) == 0 )
# 1366 ""
_au2_on = _au5_old ;
else 
# 1368 ""
_au1_val ++ ;
}
else 
# 1371 ""
_au1_val ++ ;
Ncoerce = _au2_on ;
}
}
else { 
# 1376 ""
if ((Ncoerce == 0 )|| _type_check ( _au2_on -> _expr__O4.__C4_tp , Ncoerce -> _expr__O4.__C4_tp , (unsigned char )0 ) ){
# 1376 ""

# 1377 ""
if ((_au1_val == 0 )|| _au2_std ){ 
# 1378 ""
if (Ncoerce )Ncoerce = conv_dominates ( Ncoerce , _au2_on ) ;
if (Ncoerce == 0 ){ 
# 1380 ""
Ncoerce = _au2_on ;
_au1_val ++ ;
_au2_std = 1 ;
}
}
}
}
}
}
}
}

# 1390 ""
if (_au1_val )return (unsigned char )_au1_val ;
if (_au1_c1 && ( (((struct classdef *)_au1_c1 -> _expr__O4.__C4_tp ))-> _classdef_c_itor ) )return (unsigned char )0 ;
if (_type_check ( _au0_t1 , _au0_t2 , (unsigned char )78 ) )return (unsigned char )0 ;
return (unsigned char )1 ;
}
}
;

# 1395 ""
int gen_coerce (_au0_n , _au0_arg )Pname _au0_n ;

# 1395 ""
Pexpr _au0_arg ;
{ 
# 1397 ""
Pfct _au1_f ;
register Pexpr _au1_e ;
register Pname _au1_nn ;

# 1397 ""
_au1_f = (((struct fct *)_au0_n -> _expr__O4.__C4_tp ));

# 1400 ""
for(( (_au1_e = _au0_arg ), (_au1_nn = _au1_f -> _fct_argtype )) ;_au1_e ;( (_au1_e = _au1_e -> _expr__O6.__C6_e2 ), (_au1_nn = _au1_nn -> _name_n_list )) )
# 1400 ""
{ 
# 1401 ""
if (_au1_nn == 0 )return (_au1_f -> _fct_nargs_known == 155 );
{ Pexpr _au2_a ;
Ptype _au2_at ;
int _au2_i ;

# 1402 ""
_au2_a = _au1_e -> _expr__O5.__C5_e1 ;
_au2_at = _au2_a -> _expr__O4.__C4_tp ;
_au2_i = can_coerce ( _au1_nn -> _expr__O4.__C4_tp , _au2_at ) ;
if (_au2_i != 1 )return (int )0 ;
}
}

# 1407 ""
if (_au1_nn && (_au1_nn -> _expr__O6.__C6_n_initializer == 0 ))return (int )0 ;
return 1 ;
}
;

# 1410 ""
Pname Nover ;
extern int over_call (_au0_n , _au0_arg )Pname _au0_n ;

# 1411 ""
Pexpr _au0_arg ;
{ 
# 1413 ""
register Plist _au1_gl ;
Pgen _au1_g ;

# 1416 ""
extern int suppress_error ;

# 1432 ""
Pname _au1_exact ;
int _au1_no_exact ;
int _au1_ret ;
Pname _au1_nret ;

# 1414 ""
_au1_g = (((struct gen *)_au0_n -> _expr__O4.__C4_tp ));
if (_au0_arg && (_au0_arg -> _node_base != 140 ))errorFI_PC__ ( (int )'i' , (char *)"ALX") ;
;
suppress_error = 1 ;
Nstd = 0 ;
switch (_au1_g -> _node_base ){ 
# 1420 ""
default : { 
# 1464 ""
struct ea _au0__V13 ;

# 1420 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"over_call(%t)\n", (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_p = ((char *)_au1_g )),
# 1420 ""
((((struct ea *)(& _au0__V13 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 76 : break ;
case 108 : 
# 1423 ""
Nover = _au0_n ;
Ninit = 0 ;
if (exact_match ( _au0_n , _au0_arg ) ){ suppress_error = 0 ;

# 1425 ""
return 4 ;
}

# 1426 ""
if (prom_match ( _au0_n , _au0_arg ) ){ suppress_error = 0 ;

# 1426 ""
return 3 ;
}

# 1427 ""
if (std_match ( _au0_n , _au0_arg ) && (Ninit == 0 )){ suppress_error = 0 ;

# 1427 ""
return 2 ;
}

# 1428 ""
Nstd = 0 ;
suppress_error = 0 ;
return gen_coerce ( _au0_n , _au0_arg ) ;
} }
_au1_exact = 0 ;

# 1432 ""
_au1_no_exact = 0 ;

# 1432 ""
_au1_ret = 0 ;

# 1432 ""
;

# 1436 ""
for(_au1_gl = _au1_g -> _gen_fct_list ;_au1_gl ;_au1_gl = _au1_gl -> _name_list_l ) { 
# 1437 ""
Nover = _au1_gl -> _name_list_f ;
Ninit = 0 ;
Nstd = 0 ;
if (exact_match ( Nover , _au0_arg ) ){ suppress_error = 0 ;

# 1440 ""
return 4 ;
}

# 1441 ""
if ((_au1_ret < 3 )&& prom_match ( Nover , _au0_arg ) ){ 
# 1442 ""
_au1_nret = Nover ;
_au1_ret = 3 ;
}
if (((_au1_ret < 2 )&& std_match ( Nover , _au0_arg ) )&& (Ninit == 0 )){ 
# 1446 ""
_au1_nret = Nover ;
_au1_ret = 2 ;
}
}
suppress_error = 0 ;
if (_au1_ret ){ 
# 1452 ""
Nover = _au1_nret ;
return _au1_ret ;
}
Nover = 0 ;
for(_au1_gl = _au1_g -> _gen_fct_list ;_au1_gl ;_au1_gl = _au1_gl -> _name_list_l ) { 
# 1457 ""
Pname _au2_nn ;

# 1457 ""
_au2_nn = _au1_gl -> _name_list_f ;
if (gen_coerce ( _au2_nn , _au0_arg ) ){ 
# 1459 ""
Nover = _au2_nn ;
return 1 ;
}
}
return (int )0 ;
}
;

# 1465 ""
Ptype _expr_call_fct (_au0_this , _au0_tbl )
# 557 ""
struct expr *_au0_this ;

# 1465 ""
Ptable _au0_tbl ;
{ 
# 1467 ""
Pfct _au1_f ;
Pname _au1_fn ;
int _au1_x ;
int _au1_k ;
Pname _au1_nn ;
Pexpr _au1_e ;
Ptype _au1_t ;
Pexpr _au1_arg ;
Ptype _au1_t1 ;
int _au1_argno ;
Pexpr _au1_etail ;
Pname _au1_no_virt ;
Pname _au1_chk ;
int _au1_const_obj ;

# 1474 ""
_au1_arg = _au0_this -> _expr__O6.__C6_e2 ;
_au1_t1 = (_au0_this -> _expr__O5.__C5_e1 ? _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp : (((struct type *)0 )));

# 1477 ""
_au1_etail = 0 ;
_au1_no_virt = 0 ;
_au1_chk = 0 ;
_au1_const_obj = 0 ;
if (_au1_t1 == (struct type *)any_type )return (struct type *)any_type ;
switch (_au0_this -> _node_base ){ 
# 1483 ""
case 109 : 
# 1484 ""
case 146 : break ;
default : { 
# 1956 ""
struct ea _au0__V14 ;

# 1485 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"call_fct(%k)", (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1485 ""
_node_base )), ((((struct ea *)(& _au0__V14 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
if (_au1_t1 == 0 ){ 
# 1956 ""
struct ea _au0__V15 ;

# 1956 ""
struct ea _au0__V16 ;

# 1487 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"call_fct(e1=%d,e1->tp=%t)", (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_p = ((char *)_au0_this ->
# 1487 ""
_expr__O5.__C5_e1 )), ((((struct ea *)(& _au0__V15 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V16 ))-> _ea__O1.__C1_p = ((char
# 1487 ""
*)_au1_t1 )), ((((struct ea *)(& _au0__V16 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au1_arg && (_au1_arg -> _node_base != 140 )){ 
# 1956 ""
struct ea _au0__V17 ;

# 1956 ""
struct ea _au0__V18 ;

# 1488 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"badAL%d%k", (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_p = ((char *)_au1_arg )),
# 1488 ""
((((struct ea *)(& _au0__V17 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V18 ))-> _ea__O1.__C1_i = ((long )_au1_arg ->
# 1488 ""
_node_base )), ((((struct ea *)(& _au0__V18 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} switch (_au0_this -> _expr__O5.__C5_e1 -> _node_base ){ 
# 1490 ""
case 85 : 
# 1491 ""
_au1_fn = (((struct name *)_au0_this -> _expr__O5.__C5_e1 ));
switch (_au1_fn -> _name_n_oper ){ 
# 1493 ""
case 0 : 
# 1494 ""
case 161 : 
# 1495 ""
case 162 : 
# 1496 ""
case 97 : 
# 1497 ""
case 23 : 
# 1498 ""
case
# 1498 ""
9 : 
# 1499 ""
break ;
default : 
# 1501 ""
if (_au1_arg == 0 )break ;
{ Pexpr _au3_a ;

# 1502 ""
_au3_a = _au1_arg -> _expr__O5.__C5_e1 ;
if (((((struct fct *)_au1_fn -> _expr__O4.__C4_tp ))-> _fct_memof || _type_is_cl_obj ( _au3_a -> _expr__O4.__C4_tp ) )|| _type_is_ref ( _au3_a -> _expr__O4.__C4_tp ) )
# 1505 ""
break ;
# 1505 ""

# 1506 ""
_au3_a = _au1_arg -> _expr__O6.__C6_e2 ;
if (_au3_a == 0 )
# 1508 ""
{ 
# 1956 ""
struct ea _au0__V19 ;

# 1508 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%k of basicT", (struct ea *)( ( (((struct ea *)(& _au0__V19 ))-> _ea__O1.__C1_i = ((long )_au1_fn -> _name_n_oper )), ((((struct
# 1508 ""
ea *)(& _au0__V19 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
# 1510 ""
_au3_a = _au3_a -> _expr__O5.__C5_e1 ;
if (_type_is_cl_obj ( _au3_a -> _expr__O4.__C4_tp ) || _type_is_ref ( _au3_a -> _expr__O4.__C4_tp ) )break ;
{ 
# 1956 ""
struct ea _au0__V20 ;

# 1512 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%k of basicTs", (struct ea *)( ( (((struct ea *)(& _au0__V20 ))-> _ea__O1.__C1_i = ((long )_au1_fn -> _name_n_oper )), ((((struct
# 1512 ""
ea *)(& _au0__V20 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
break ;
}
}

# 1516 ""
break ;
case 44 : 
# 1518 ""
case 45 : 
# 1519 ""
_au1_no_virt = (((struct name *)_au0_this -> _expr__O5.__C5_e1 -> _expr__O6.__C6_n_initializer ));
_au0_this -> _expr__O5.__C5_e1 -> _expr__O6.__C6_n_initializer = 0 ;
if (_au0_this -> _expr__O5.__C5_e1 && _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 ){ 
# 1522 ""
Ptype _au3_t ;
Pptr _au3_tt ;

# 1522 ""
_au3_t = _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
_au3_tt = _type_is_ptr_or_ref ( _au3_t ) ;
_au1_const_obj = _type_tconst ( _au3_tt ? _au3_tt -> _pvtyp_typ : _au3_t ) ;
}
case 177 : 
# 1527 ""
{ Pexpr _au3_n ;

# 1527 ""
_au3_n = _au0_this -> _expr__O5.__C5_e1 -> _expr__O7.__C7_mem ;
lxlx :
# 1529 ""
switch (_au3_n -> _node_base ){ 
# 1530 ""
case 177 : 
# 1531 ""
{ 
# 1532 ""
Pexpr _au5_r ;
Pexpr _au5_p ;

# 1532 ""
_au5_r = _au0_this -> _expr__O5.__C5_e1 ;
_au5_p = _au5_r -> _expr__O5.__C5_e1 ;
{ Pexpr _au5_m ;

# 1535 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 1534 ""
_au5_m = _au5_r -> _expr__O7.__C7_mem ;

# 1534 ""
for(;_au5_m -> _node_base == 177 ;_au5_m = _au5_r -> _expr__O7.__C7_mem ) { 
# 1535 ""
_au5_p = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot =
# 1535 ""
0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ), (unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) ))
# 1535 ""
, ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = _au5_m -> _expr__O6.__C6_string2 ), ( (_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au5_p ), ((_au0__Xthis__ctor_mdot ))) ) ) )
# 1535 ""
;
_au5_p -> _expr__O5.__C5_i1 = (_au5_m -> _expr__O5.__C5_i1 + 2 );
_au5_p -> _expr__O4.__C4_tp = _au5_p -> _expr__O7.__C7_mem -> _expr__O4.__C4_tp ;
_au5_r -> _expr__O7.__C7_mem = _au5_m -> _expr__O7.__C7_mem ;
_au5_r -> _expr__O5.__C5_e1 = _au5_p ;
}
}
}

# 1542 ""
case 44 : 
# 1543 ""
case 45 : 
# 1544 ""
_au3_n = _au3_n -> _expr__O7.__C7_mem ;
goto lxlx ;
case 85 : 
# 1547 ""
break ;
default : 
# 1549 ""
{ 
# 1956 ""
struct ea _au0__V21 ;

# 1549 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"ref %k", (struct ea *)( ( (((struct ea *)(& _au0__V21 ))-> _ea__O1.__C1_i = ((long )_au3_n ->
# 1549 ""
_node_base )), ((((struct ea *)(& _au0__V21 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
_au1_fn = (((struct name *)_au3_n ));
break ;
}
case 173 : 
# 1555 ""
default : 
# 1556 ""
_au1_fn = 0 ;
}

# 1557 ""
;
lll :
# 1559 ""
switch (_au1_t1 -> _node_base ){ 
# 1560 ""
case 97 : 
# 1561 ""
_au1_t1 = (((struct basetype *)_au1_t1 ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto lll ;
case 125 : 
# 1564 ""
switch ((((struct ptr *)_au1_t1 ))-> _pvtyp_typ -> _node_base ){ 
# 1565 ""
case 108 : 
# 1566 ""
case 76 : 
# 1567 ""
if ((((struct ptr *)_au1_t1 ))->
# 1567 ""
_ptr_memof )error ( (char *)"O missing in call throughP toMF") ;
_au1_t1 = (((struct ptr *)_au1_t1 ))-> _pvtyp_typ ;
_au1_fn = 0 ;
goto lll ;
}
default : 
# 1573 ""
if (_au1_fn )
# 1574 ""
{ 
# 1956 ""
struct ea _au0__V22 ;

# 1956 ""
struct ea _au0__V23 ;

# 1956 ""
struct ea _au0__V24 ;

# 1574 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"call of%n;%n is a%t", (struct ea *)( ( (((struct ea *)(& _au0__V22 ))-> _ea__O1.__C1_p = ((char *)_au1_fn )), ((((struct ea *)(&
# 1574 ""
_au0__V22 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V23 ))-> _ea__O1.__C1_p = ((char *)_au1_fn )), ((((struct ea *)(&
# 1574 ""
_au0__V23 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V24 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp )),
# 1574 ""
((((struct ea *)(& _au0__V24 ))))) ) , (struct ea *)ea0 ) ;
} else 
# 1576 ""
{ 
# 1956 ""
struct ea _au0__V25 ;

# 1956 ""
struct ea _au0__V26 ;

# 1576 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"call of%kE ofT%t", (struct ea *)( ( (((struct ea *)(& _au0__V25 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _expr__O5.__C5_e1 -> _node_base )),
# 1576 ""
((((struct ea *)(& _au0__V25 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V26 ))-> _ea__O1.__C1_p = ((char *)_au0_this ->
# 1576 ""
_expr__O5.__C5_e1 -> _expr__O4.__C4_tp )), ((((struct ea *)(& _au0__V26 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} case 141 : 
# 1578 ""
return (struct type *)any_type ;
case 76 : 
# 1580 ""
{ register Plist _au3_gl ;
Pgen _au3_g ;
Pname _au3_found ;
Pname _au3_exact ;
int _au3_no_exact ;

# 1581 ""
_au3_g = (((struct gen *)_au1_t1 ));
_au3_found = 0 ;
_au3_exact = 0 ;
_au3_no_exact = 0 ;
for(_au3_gl = _au3_g -> _gen_fct_list ;_au3_gl ;_au3_gl = _au3_gl -> _name_list_l ) { 
# 1586 ""
register Pname _au4_nn ;

# 1586 ""
_au4_nn = _au3_gl -> _name_list_f ;
if (exact_match ( _au4_nn , _au1_arg ) ){ 
# 1588 ""
if (_au3_found ){ 
# 1589 ""
Pname _au6_d ;

# 1589 ""
_au6_d = dominate ( _au3_found , _au4_nn , _au1_arg , _au1_const_obj , (int )0 ) ;
if (_au6_d )
# 1591 ""
_au4_nn = _au6_d ;
else 
# 1593 ""
{ 
# 1956 ""
struct ea _au0__V27 ;

# 1956 ""
struct ea _au0__V28 ;

# 1956 ""
struct ea _au0__V29 ;

# 1593 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"two exact matches for%n:%t and%t", (struct ea *)( ( (((struct ea *)(& _au0__V27 ))-> _ea__O1.__C1_p = ((char *)_au4_nn )), ((((struct ea *)(&
# 1593 ""
_au0__V27 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V28 ))-> _ea__O1.__C1_p = ((char *)_au4_nn -> _expr__O4.__C4_tp )), ((((struct
# 1593 ""
ea *)(& _au0__V28 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V29 ))-> _ea__O1.__C1_p = ((char *)_au3_found -> _expr__O4.__C4_tp )),
# 1593 ""
((((struct ea *)(& _au0__V29 ))))) ) , (struct ea *)ea0 ) ;
} }
_au3_found = _au4_nn ;
}
}
if (_au3_found )goto fnd ;
for(_au3_gl = _au3_g -> _gen_fct_list ;_au3_gl ;_au3_gl = _au3_gl -> _name_list_l ) { 
# 1600 ""
register Pname _au4_nn ;

# 1600 ""
_au4_nn = _au3_gl -> _name_list_f ;
if (prom_match ( _au4_nn , _au1_arg ) ){ 
# 1602 ""
if (_au3_found ){ 
# 1603 ""
Pname _au6_d ;

# 1603 ""
_au6_d = dominate ( _au3_found , _au4_nn , _au1_arg , _au1_const_obj , 1 ) ;
if (_au6_d )
# 1605 ""
_au4_nn = _au6_d ;
else 
# 1607 ""
{ 
# 1956 ""
struct ea _au0__V30 ;

# 1956 ""
struct ea _au0__V31 ;

# 1956 ""
struct ea _au0__V32 ;

# 1607 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"two exact matches (after integral promotions) for%n:%t and%t", (struct ea *)( ( (((struct ea *)(& _au0__V30 ))-> _ea__O1.__C1_p = ((char *)_au4_nn )), ((((struct ea *)(&
# 1607 ""
_au0__V30 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V31 ))-> _ea__O1.__C1_p = ((char *)_au4_nn -> _expr__O4.__C4_tp )), ((((struct
# 1607 ""
ea *)(& _au0__V31 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V32 ))-> _ea__O1.__C1_p = ((char *)_au3_found -> _expr__O4.__C4_tp )),
# 1607 ""
((((struct ea *)(& _au0__V32 ))))) ) , (struct ea *)ea0 ) ;
} }
_au3_found = _au4_nn ;
}
}
if (_au3_found )goto fnd ;
{ Pname _au3_mvec [10];
for(_au3_gl = _au3_g -> _gen_fct_list ;_au3_gl ;_au3_gl = _au3_gl -> _name_list_l ) { 
# 1615 ""
register Pname _au4_nn ;

# 1615 ""
_au4_nn = _au3_gl -> _name_list_f ;
Ninit = 0 ;
Nstd = 0 ;
if (std_match ( _au4_nn , _au1_arg ) ){ 
# 1619 ""
if (_au3_exact ){ 
# 1620 ""
Pname _au6_d ;

# 1620 ""
_au6_d = dominate ( _au3_exact , _au4_nn , _au1_arg , _au1_const_obj , 2 ) ;
if (_au6_d == 0 ){ 
# 1622 ""
(_au3_mvec [_au3_no_exact ++ ])= _au4_nn ;
}
else 
# 1625 ""
_au3_exact = _au6_d ;
}
else 
# 1628 ""
_au3_exact = _au4_nn ;
}
}
if (_au3_exact ){ 
# 1632 ""
if (_au3_no_exact ){ 
# 1633 ""
while (_au3_no_exact ){ 
# 1634 ""
Pname _au6_d ;

# 1634 ""
_au6_d = dominate ( _au3_exact , _au3_mvec [-- _au3_no_exact ], _au1_arg , _au1_const_obj , 2 ) ;
if (_au6_d )
# 1636 ""
_au3_exact = _au6_d ;
else 
# 1638 ""
{ 
# 1956 ""
struct ea _au0__V33 ;

# 1956 ""
struct ea _au0__V34 ;

# 1956 ""
struct ea _au0__V35 ;

# 1638 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"two standard conversions possible for%n: %t and %t", (struct ea *)( ( (((struct ea *)(& _au0__V33 ))-> _ea__O1.__C1_p = ((char *)_au1_fn )), ((((struct ea *)(&
# 1638 ""
_au0__V33 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V34 ))-> _ea__O1.__C1_p = ((char *)_au3_exact -> _expr__O4.__C4_tp )), ((((struct
# 1638 ""
ea *)(& _au0__V34 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V35 ))-> _ea__O1.__C1_p = ((char *)(_au3_mvec [_au3_no_exact ])-> _expr__O4.__C4_tp )),
# 1638 ""
((((struct ea *)(& _au0__V35 ))))) ) , (struct ea *)ea0 ) ;
} }
}
_au3_found = _au3_exact ;
goto fnd ;
}
for(_au3_gl = _au3_g -> _gen_fct_list ;_au3_gl ;_au3_gl = _au3_gl -> _name_list_l ) { 
# 1645 ""
register Pname _au4_nn ;

# 1645 ""
_au4_nn = _au3_gl -> _name_list_f ;
if (gen_coerce ( _au4_nn , _au1_arg ) ){ 
# 1647 ""
if (_au3_found ){ 
# 1648 ""
Pname _au6_d ;

# 1648 ""
_au6_d = dominate ( _au3_found , _au4_nn , _au1_arg , _au1_const_obj , 3 ) ;
if (_au6_d == 0 )_au6_d = user_dominate ( _au3_found , _au4_nn ) ;
if (_au6_d == 0 ){ 
# 1651 ""
{ 
# 1956 ""
struct ea _au0__V36 ;

# 1956 ""
struct ea _au0__V37 ;

# 1956 ""
struct ea _au0__V38 ;

# 1651 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ambiguousA for%n: %t and %t", (struct ea *)( ( (((struct ea *)(& _au0__V36 ))-> _ea__O1.__C1_p = ((char *)_au1_fn )), ((((struct ea *)(&
# 1651 ""
_au0__V36 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V37 ))-> _ea__O1.__C1_p = ((char *)_au3_found -> _expr__O4.__C4_tp )), ((((struct
# 1651 ""
ea *)(& _au0__V37 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V38 ))-> _ea__O1.__C1_p = ((char *)_au4_nn -> _expr__O4.__C4_tp )),
# 1651 ""
((((struct ea *)(& _au0__V38 ))))) ) , (struct ea *)ea0 ) ;
goto fnd ;
} }
else 
# 1655 ""
_au3_found = _au6_d ;
}
else 
# 1658 ""
_au3_found = _au4_nn ;
}
}
fnd :
# 1662 ""
if (_au3_found ){ 
# 1663 ""
_au1_chk = (_au1_fn = _au3_found );
_au1_f = (((struct fct *)_au1_fn -> _expr__O4.__C4_tp ));
}
else { 
# 1667 ""
{ 
# 1956 ""
struct ea _au0__V39 ;

# 1956 ""
struct ea _au0__V40 ;

# 1667 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badAL for%n (no match against any %n)", (struct ea *)( ( (((struct ea *)(& _au0__V39 ))-> _ea__O1.__C1_p = ((char *)_au1_fn )), ((((struct ea *)(&
# 1667 ""
_au0__V39 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V40 ))-> _ea__O1.__C1_p = ((char *)_au1_fn )), ((((struct ea *)(&
# 1667 ""
_au0__V40 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (struct type *)any_type ;
} }
break ;
}
}

# 1672 ""
case 108 : 
# 1673 ""
_au1_f = (((struct fct *)_au1_t1 ));
if (_au1_fn ){ 
# 1675 ""
switch (_au1_fn -> _name_n_oper ){ 
# 1676 ""
case 161 : 
# 1677 ""
case 97 : 
# 1678 ""
_au1_chk = _au1_fn ;
}
}
}
if (_au1_chk ){ 
# 1683 ""
Ptype _au2_t ;
Pexpr _au2_ee ;

# 1683 ""
_au2_t = 0 ;
_au2_ee = _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 ;
switch (_au0_this -> _expr__O5.__C5_e1 -> _node_base ){ 
# 1686 ""
case 44 : 
# 1687 ""
if (_au2_ee == 0 ){ 
# 1688 ""
check_visibility ( _au1_chk , _au1_no_virt , ((struct classdef *)_au1_chk ->
# 1688 ""
_expr__O7.__C7_n_table -> _table_t_name -> _expr__O4.__C4_tp ), _au0_tbl , cc -> _dcl_context_nof ) ;
break ;
}

# 1690 ""
;
_au2_t = _au2_ee -> _expr__O4.__C4_tp ;
while (_au2_t -> _node_base == 97 )_au2_t = (((struct basetype *)_au2_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
_au2_t = (((struct ptr *)_au2_t ))-> _pvtyp_typ ;
break ;
case 45 : 
# 1696 ""
_au2_t = _au2_ee -> _expr__O4.__C4_tp ;
}
{ Pname _au2_cn ;
Pclass _au2_cl ;

# 1698 ""
_au2_cn = (_au2_t ? _type_is_cl_obj ( _au2_t ) : (((struct name *)0 )));
_au2_cl = (_au2_cn ? (((struct classdef *)_au2_cn -> _expr__O4.__C4_tp )): (((struct classdef *)0 )));
if (_au2_cl ){ 
# 1701 ""
if ((((_au1_chk -> _name_n_oper == 161 )&& _au1_chk -> _name_n_protect )&& cc -> _dcl_context_nof )&& (cc -> _dcl_context_nof -> _name_n_oper == 161 ))
# 1705 ""
;
# 1705 ""
else 
# 1706 ""
{ 
# 1707 ""
check_visibility ( _au1_chk , _au1_no_virt , _au2_cl , _au0_tbl , cc -> _dcl_context_nof ) ;
}
}
}
}

# 1711 ""
if (_au1_fn && (_au1_f -> _fct_f_result == 0 )){ 
# 1712 ""
make_res ( _au1_f ) ;
_type_tsizeof ( _au1_f -> _fct_returns ) ;
}
if (_au1_fn && (_au1_fn -> _name_n_dcl_printed == 0 )){ 
# 1716 ""
if ((_au1_f -> _fct_f_inline == 0 )&& _au1_f -> _fct_f_imeasure ){ 
# 1717 ""
extern char uninline ();
# 1717 ""

# 1718 ""
uninline ( _au1_fn ) ;
}
{ Pname _au2_nn ;

# 1720 ""
_au2_nn = _au1_f -> _fct_argtype ;

# 1720 ""
for(;_au2_nn ;_au2_nn = _au2_nn -> _name_n_list ) 
# 1721 ""
if (_type_is_cl_obj ( _au2_nn -> _expr__O4.__C4_tp ) )(_type_tsizeof ( _au2_nn -> _expr__O4.__C4_tp ) );
_name_dcl_print ( _au1_fn , (unsigned char )0 ) ;
}
}

# 1724 ""
if (_au1_no_virt && (_au1_f -> _fct_f_static == 0 )){ 
# 1725 ""
if ((_au0_this -> _expr__O5.__C5_e1 -> _node_base == 44 )|| (_au0_this -> _expr__O5.__C5_e1 -> _node_base == 45 ))_au0_this ->
# 1725 ""
_expr__O5.__C5_e1 -> _expr__O6.__C6_n_initializer = (struct expr *)_au1_fn ;
}
else 
# 1728 ""
_au0_this -> _expr__O7.__C7_fct_name = _au1_fn ;
if (_au1_f -> _fct_f_this ){ 
# 1730 ""
switch (_au0_this -> _expr__O5.__C5_e1 -> _node_base ){ 
# 1731 ""
case 173 : 
# 1732 ""
case 44 : 
# 1733 ""
case 45 : 
# 1734 ""
break
# 1734 ""
;
default : 
# 1736 ""
{ 
# 1956 ""
struct ea _au0__V41 ;

# 1956 ""
struct ea _au0__V42 ;

# 1736 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"O orP missing for%n ofT %t", (struct ea *)( ( (((struct ea *)(& _au0__V41 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O7.__C7_fct_name )), ((((struct
# 1736 ""
ea *)(& _au0__V41 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V42 ))-> _ea__O1.__C1_p = ((char *)_au1_f )), ((((struct
# 1736 ""
ea *)(& _au0__V42 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
else if (_au1_fn ){ 
# 1740 ""
sss :
# 1741 ""
switch (_au0_this -> _expr__O5.__C5_e1 -> _node_base ){ 
# 1742 ""
case 44 : 
# 1743 ""
case 45 : 
# 1744 ""
_au0_this -> _expr__O5.__C5_e1 =
# 1744 ""
_au0_this -> _expr__O5.__C5_e1 -> _expr__O7.__C7_mem ;
goto sss ;
}
}
if (_au1_fn )( (_au1_fn -> _name_n_used ++ )) ;
if ((_au1_f -> _fct_f_const == 0 )&& ((_au1_fn == 0 )|| ((_au1_fn -> _name_n_oper != 161 )&& (_au1_fn -> _name_n_oper != 162 ))))
# 1750 ""
{ 
# 1751 ""
Pexpr _au2_ee ;

# 1751 ""
_au2_ee = _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 ;
if (_au2_ee ){ 
# 1753 ""
Ptype _au3_tt ;

# 1753 ""
_au3_tt = _au2_ee -> _expr__O4.__C4_tp ;
switch (_au0_this -> _expr__O5.__C5_e1 -> _node_base ){ 
# 1755 ""
case 44 : 
# 1756 ""
{ Pptr _au5_p ;

# 1756 ""
_au5_p = (_au3_tt ? _type_is_ptr ( _au3_tt ) : (((struct ptr *)0 )));
if (_au5_p && _type_tconst ( _au5_p -> _pvtyp_typ ) )
# 1758 ""
{ 
# 1956 ""
struct ea _au0__V43 ;

# 1758 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( strict_opt ? 0: 119, (char *)"non-constMF%n called for constO", (struct ea *)( ( (((struct ea *)(& _au0__V43 ))-> _ea__O1.__C1_p = ((char
# 1758 ""
*)_au1_fn )), ((((struct ea *)(& _au0__V43 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} break ;
}
case 45 : 
# 1762 ""
if (_au3_tt && _type_tconst ( _au3_tt ) )
# 1763 ""
{ 
# 1956 ""
struct ea _au0__V44 ;

# 1763 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( strict_opt ? 0: 119, (char *)"non-constMF%n called for constO", (struct ea *)( ( (((struct ea *)(& _au0__V44 ))-> _ea__O1.__C1_p = ((char
# 1763 ""
*)_au1_fn )), ((((struct ea *)(& _au0__V44 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
}
_au1_t = _au1_f -> _fct_returns ;
_au1_x = _au1_f -> _fct_nargs ;
_au1_k = _au1_f -> _fct_nargs_known ;
_au1_e = _au1_arg ;
if (_au1_k == 0 )goto rlab ;
for(( (_au1_nn = _au1_f -> _fct_argtype ), (_au1_argno = 1 )) ;_au1_e || _au1_nn ;( ( (_au1_nn = _au1_nn -> _name_n_list ), (_au1_e = _au1_etail ->
# 1772 ""
_expr__O6.__C6_e2 )) , (_au1_argno ++ )) ) { 
# 1773 ""
Pexpr _au2_a ;
if (_au1_e ){ 
# 1775 ""
_au2_a = _au1_e -> _expr__O5.__C5_e1 ;
_au1_etail = _au1_e ;
if (_au1_nn ){ 
# 1778 ""
Ptype _au4_t1 ;

# 1778 ""
_au4_t1 = _au1_nn -> _expr__O4.__C4_tp ;
lx :
# 1780 ""
switch (_au4_t1 -> _node_base ){ 
# 1781 ""
case 97 : 
# 1782 ""
_au4_t1 = (((struct basetype *)_au4_t1 ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto lx ;
case 158 : 
# 1785 ""
{ Ptype _au6_pt ;

# 1785 ""
_au6_pt = (((struct ptr *)_au4_t1 ))-> _pvtyp_typ ;
if ((_au6_pt -> _node_base != 108 )|| ((_au6_pt -> _node_base == 108 )&& _type_check ( _au6_pt , _au2_a -> _expr__O4.__C4_tp , (unsigned char )0 )
# 1786 ""
))
# 1789 ""
_au2_a = ref_init ( ((struct ptr *)_au1_nn -> _expr__O4.__C4_tp ), _au2_a , _au0_tbl ) ;
goto cbcb ;
}
case 119 : 
# 1793 ""
if ((_au2_a -> _node_base != 147 )|| _type_check ( _au1_nn -> _expr__O4.__C4_tp , _au2_a -> _expr__O4.__C4_tp , (unsigned char )70 )
# 1793 ""
)
# 1795 ""
_au2_a = class_init ( (struct expr *)0 , _au4_t1 , _au2_a , _au0_tbl ) ;
if (_au1_nn -> _name_n_xref ){ 
# 1797 ""
_au2_a = _expr_address ( _au2_a ) ;
}
else { 
# 1800 ""
Pname _au6_cln ;

# 1800 ""
_au6_cln = (((struct basetype *)_au4_t1 ))-> _basetype_b_name ;
if (_au6_cln && ( (((struct classdef *)_au6_cln -> _expr__O4.__C4_tp ))-> _classdef_c_itor ) ){ 
# 1802 ""
_au1_nn -> _name_n_xref = 1 ;
_au2_a = _expr_address ( _au2_a ) ;
}
}
cbcb :
# 1807 ""
if (_au2_a -> _node_base == 147 ){ 
# 1808 ""
if (_au2_a -> _expr__O5.__C5_e1 -> _node_base == 111 )_au2_a -> _expr__O5.__C5_e1 = _au2_a -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 ;
if ((((_au2_a -> _expr__O5.__C5_e1 -> _node_base == 146 )&& (((struct name *)_au2_a -> _expr__O5.__C5_e1 -> _expr__O7.__C7_fct_name )))&& ((((struct name *)_au2_a -> _expr__O5.__C5_e1 -> _expr__O7.__C7_fct_name ))-> _name_n_oper ==
# 1809 ""
161 ))&& ((_au2_a -> _expr__O6.__C6_e2 -> _node_base == 145 )|| (_au2_a -> _expr__O6.__C6_e2 -> _node_base == 112 )))
# 1812 ""
{ 
# 1813 ""
_au2_a = _au2_a -> _expr__O5.__C5_e1 ;
goto cccc ;
}
else if ((_au2_a -> _expr__O6.__C6_e2 -> _node_base == 145 )&& (_au2_a -> _expr__O6.__C6_e2 -> _expr__O6.__C6_e2 -> _node_base == 85 ))
# 1817 ""
{ 
# 1818 ""
cccc :
# 1819 ""
if ((_au4_t1 -> _node_base ==
# 1819 ""
158 )&& (_type_tconst ( (((struct ptr *)_au4_t1 ))-> _pvtyp_typ ) == 0 ))
# 1820 ""
{ 
# 1821 ""
if (warning_opt )
# 1822 ""
{ 
# 1956 ""
struct ea _au0__V45 ;

# 1822 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"temporary used for non-const%tA", (struct ea *)( ( (((struct ea *)(& _au0__V45 ))-> _ea__O1.__C1_p = ((char *)_au1_nn ->
# 1822 ""
_expr__O4.__C4_tp )), ((((struct ea *)(& _au0__V45 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
# 1824 ""
Ptype _au9_atp ;

# 1824 ""
_au9_atp = _au2_a -> _expr__O4.__C4_tp ;
if (((_au9_atp == (struct type *)void_type )&& (_au2_a -> _node_base == 146 ))&& (_au2_a -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp -> _node_base == 108 ))
# 1828 ""
_au9_atp = (((struct fct *)_au2_a ->
# 1828 ""
_expr__O5.__C5_e1 -> _expr__O4.__C4_tp ))-> _fct_s_returns ;
{ Ptype _au9_tt ;

# 1829 ""
_au9_tt = (struct type *)_type_is_ref ( _au4_t1 ) ;
if (_au9_tt ){ 
# 1831 ""
if (_type_tsizeof ( (((struct ptr *)_au9_tt ))-> _pvtyp_typ ) != _type_tsizeof ( _au9_atp ) ){ 
# 1832 ""
Ptype _au11_aat ;

# 1832 ""
_au11_aat = (struct type *)_type_is_ptr_or_ref ( _au9_atp ) ;
if ((_au11_aat == 0 )|| (_type_tsizeof ( (((struct ptr *)_au9_tt ))-> _pvtyp_typ ) != _type_tsizeof ( (((struct ptr *)_au11_aat ))-> _pvtyp_typ ) ))
# 1835 ""
{ 
# 1956 ""
struct
# 1956 ""
ea _au0__V46 ;

# 1835 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"temporary used for non-const%tA", (struct ea *)( ( (((struct ea *)(& _au0__V46 ))-> _ea__O1.__C1_p = ((char *)_au1_nn ->
# 1835 ""
_expr__O4.__C4_tp )), ((((struct ea *)(& _au0__V46 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
else if (_type_tsizeof ( _au4_t1 ) != _type_tsizeof ( _au9_atp ) )
# 1839 ""
{ 
# 1956 ""
struct ea _au0__V47 ;

# 1839 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"temporary used for non-const%tA", (struct ea *)( ( (((struct ea *)(& _au0__V47 ))-> _ea__O1.__C1_p = ((char *)_au1_nn ->
# 1839 ""
_expr__O4.__C4_tp )), ((((struct ea *)(& _au0__V47 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
}
}
}

# 1844 ""
_au1_e -> _expr__O5.__C5_e1 = _au2_a ;
break ;
case 141 : 
# 1847 ""
goto rlab ;
case 125 : 
# 1849 ""
{ 
# 1850 ""
_au1_e -> _expr__O5.__C5_e1 = ptr_init ( ((struct ptr *)_au4_t1 ), _au2_a , _au0_tbl ) ;
if (Pchecked == 0 )goto def ;
break ;
}
case 5 : 
# 1855 ""
case 29 : 
# 1856 ""
case 21 : 
# 1857 ""
{ Ptype _au6_t ;

# 1857 ""
_au6_t = _au2_a -> _expr__O4.__C4_tp ;
csi :
# 1859 ""
switch (_au6_t -> _node_base ){ 
# 1860 ""
case 97 : 
# 1861 ""
_au6_t = (((struct basetype *)_au6_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 1861 ""
goto csi ;
case 22 : 
# 1863 ""
case 15 : 
# 1864 ""
case 11 : 
# 1865 ""
case 181 : 
# 1866 ""
{ 
# 1956 ""
struct ea _au0__V48 ;

# 1956 ""
struct ea _au0__V49 ;

# 1866 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%t passed as %t", (struct ea *)( ( (((struct ea *)(& _au0__V48 ))-> _ea__O1.__C1_p = ((char *)_au2_a ->
# 1866 ""
_expr__O4.__C4_tp )), ((((struct ea *)(& _au0__V48 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V49 ))-> _ea__O1.__C1_p = ((char
# 1866 ""
*)_au4_t1 )), ((((struct ea *)(& _au0__V49 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
case 22 : 
# 1870 ""
if (((((struct basetype *)_au4_t1 ))-> _basetype_b_unsigned && (_au2_a -> _node_base == 107 ))&& (_au2_a -> _expr__O6.__C6_e2 -> _node_base == 82 ))
# 1873 ""
{
# 1873 ""

# 1956 ""
struct ea _au0__V50 ;

# 1873 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"negativeA for%n, unsignedX", (struct ea *)( ( (((struct ea *)(& _au0__V50 ))-> _ea__O1.__C1_p = ((char *)_au1_fn )),
# 1873 ""
((((struct ea *)(& _au0__V50 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} default : 
# 1875 ""
def :
# 1876 ""
{ Pexpr _au6_x ;

# 1876 ""
_au6_x = try_to_coerce ( _au4_t1 , _au2_a , "argument", _au0_tbl ) ;
if (_au6_x )
# 1878 ""
_au1_e -> _expr__O5.__C5_e1 = _au6_x ;
else if (_type_check ( _au1_nn -> _expr__O4.__C4_tp , _au2_a -> _expr__O4.__C4_tp , (unsigned char )136 ) ){ 
# 1880 ""
{ 
# 1956 ""
struct ea _au0__V51 ;
# 1956 ""
struct ea _au0__V52 ;

# 1956 ""
struct ea _au0__V53 ;

# 1956 ""
struct ea _au0__V54 ;

# 1880 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badA %dT for%n:%t (%tX)", (struct ea *)( ( (((struct ea *)(& _au0__V51 ))-> _ea__O1.__C1_i = ((long )_au1_argno )), ((((struct ea *)(&
# 1880 ""
_au0__V51 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V52 ))-> _ea__O1.__C1_p = ((char *)_au1_fn )), ((((struct ea *)(&
# 1880 ""
_au0__V52 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V53 ))-> _ea__O1.__C1_p = ((char *)_au2_a -> _expr__O4.__C4_tp )), ((((struct
# 1880 ""
ea *)(& _au0__V53 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V54 ))-> _ea__O1.__C1_p = ((char *)_au1_nn -> _expr__O4.__C4_tp )),
# 1880 ""
((((struct ea *)(& _au0__V54 ))))) ) ) ;
return (struct type *)any_type ;
} }
}
}
{ Pexpr _au4_tt ;

# 1885 ""
_au4_tt = _au1_e -> _expr__O5.__C5_e1 ;
while (_au4_tt -> _node_base == 113 )
# 1887 ""
_au4_tt = _au4_tt -> _expr__O5.__C5_e1 ;
if (_au4_tt -> _node_base == 124 )
# 1889 ""
_au1_e -> _expr__O5.__C5_e1 = _au4_tt ;
if (_au1_e -> _expr__O5.__C5_e1 -> _node_base == 124 ){ 
# 1891 ""
extern Pbase mptr_type ;
extern Pexpr mptr_assign ();
Pname _au5_temp ;

# 1893 ""
_au5_temp = make_tmp ( 'A' , (struct type *)mptr_type , _au0_tbl ) ;
_au1_e -> _expr__O5.__C5_e1 = mptr_assign ( (struct expr *)_au5_temp , _au1_e -> _expr__O5.__C5_e1 ) ;
_au1_e -> _expr__O5.__C5_e1 = (_au2_a = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )147 , _au1_e -> _expr__O5.__C5_e1 , (struct expr *)_au5_temp )
# 1895 ""
);
_au2_a -> _expr__O4.__C4_tp = _au5_temp -> _expr__O4.__C4_tp ;
}
}
}
else 
# 1899 ""
{ 
# 1900 ""
if (_au1_k != 155 ){ 
# 1901 ""
{ 
# 1956 ""
struct ea _au0__V55 ;

# 1956 ""
struct ea _au0__V56 ;

# 1901 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"unexpected %dA for%n", (struct ea *)( ( (((struct ea *)(& _au0__V55 ))-> _ea__O1.__C1_i = ((long )_au1_argno )), ((((struct ea *)(&
# 1901 ""
_au0__V55 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V56 ))-> _ea__O1.__C1_p = ((char *)_au1_fn )), ((((struct ea *)(&
# 1901 ""
_au0__V56 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (struct type *)any_type ;
} }
goto rlab ;
}
}
else { 
# 1908 ""
_au2_a = _au1_nn -> _expr__O6.__C6_n_initializer ;
if (_au2_a == 0 ){ 
# 1910 ""
{ 
# 1956 ""
struct ea _au0__V57 ;

# 1956 ""
struct ea _au0__V58 ;

# 1956 ""
struct ea _au0__V59 ;

# 1910 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"A %d ofT%tX for%n", (struct ea *)( ( (((struct ea *)(& _au0__V57 ))-> _ea__O1.__C1_i = ((long )_au1_argno )), ((((struct ea *)(&
# 1910 ""
_au0__V57 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V58 ))-> _ea__O1.__C1_p = ((char *)_au1_nn -> _expr__O4.__C4_tp )), ((((struct
# 1910 ""
ea *)(& _au0__V58 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V59 ))-> _ea__O1.__C1_p = ((char *)_au1_fn )), ((((struct
# 1910 ""
ea *)(& _au0__V59 ))))) ) , (struct ea *)ea0 ) ;
return (struct type *)any_type ;
} }
if (_au2_a -> _node_base == 124 ){ 
# 1914 ""
extern Pbase mptr_type ;
extern Pexpr mptr_assign ();
Pname _au4_temp ;

# 1916 ""
_au4_temp = make_tmp ( 'A' , (struct type *)mptr_type , _au0_tbl ) ;
_au2_a = mptr_assign ( (struct expr *)_au4_temp , _au2_a ) ;
_au2_a = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )147 , _au2_a , (struct expr *)_au4_temp ) ;
_au2_a -> _expr__O4.__C4_tp = _au4_temp -> _expr__O4.__C4_tp ;
}
_au2_a -> _node_permanent = 2 ;
_au1_e = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au2_a , (struct expr *)0 ) ;
if (_au1_etail )
# 1924 ""
_au1_etail -> _expr__O6.__C6_e2 = _au1_e ;
else 
# 1926 ""
_au0_this -> _expr__O6.__C6_e2 = _au1_e ;
_au1_etail = _au1_e ;
}
}
rlab :
# 1931 ""
for(;_au1_e ;_au1_e = _au1_e -> _expr__O6.__C6_e2 ) { 
# 1932 ""
Pexpr _au2_a ;
Pname _au2_cn ;

# 1932 ""
_au2_a = _au1_e -> _expr__O5.__C5_e1 ;

# 1934 ""
if ((_au2_a -> _node_base == 85 )&& (_au2_a -> _expr__O4.__C4_tp -> _node_base == 108 )){ 
# 1935 ""
_expr_lval ( _au2_a , (unsigned char )112 ) ;
# 1935 ""
}
else 
# 1937 ""
if (_au2_cn = _type_is_cl_obj ( _au2_a -> _expr__O4.__C4_tp ) ){ 
# 1938 ""
Pclass _au3_cl ;

# 1938 ""
_au3_cl = (((struct classdef *)_au2_cn -> _expr__O4.__C4_tp ));
if (( _au3_cl -> _classdef_c_ctor ) || _table_look ( _au3_cl -> _classdef_memtbl , "__as", (unsigned char )0 ) )
# 1940 ""
{ 
# 1956 ""
struct
# 1956 ""
ea _au0__V60 ;

# 1940 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"O ofC%t withK or = copied", (struct ea *)( ( (((struct ea *)(& _au0__V60 ))-> _ea__O1.__C1_p = ((char *)_au3_cl )), ((((struct ea *)(&
# 1940 ""
_au0__V60 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else if (_type_is_ref ( _au2_a -> _expr__O4.__C4_tp ) )
# 1943 ""
_au1_e -> _expr__O5.__C5_e1 = _expr_contents ( _au2_a ) ;
}
if (_au1_f -> _fct_f_result ){ 
# 1946 ""
Pname _au2_tn ;

# 1946 ""
_au2_tn = make_tmp ( 'R' , _au1_f -> _fct_returns , _au0_tbl ) ;
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _expr_address ( (struct expr *)_au2_tn ) , _au0_this ->
# 1947 ""
_expr__O6.__C6_e2 ) ;
{ Pexpr _au2_ee ;

# 1948 ""
_au2_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )0 , (struct expr *)0 , (struct expr *)0 ) ;
(*_au2_ee )= (*_au0_this );
_au0_this -> _node_base = 147 ;
_au0_this -> _expr__O5.__C5_e1 = _au2_ee ;
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)_au2_tn ;
_au0_this -> _expr__O4.__C4_tp = _au2_tn -> _expr__O4.__C4_tp ;
}
}

# 1955 ""
return _au1_t ;
}
;

# 1957 ""
extern Pexpr ref_init (_au0_p , _au0_init , _au0_tbl )Pptr _au0_p ;

# 1957 ""
Pexpr _au0_init ;

# 1957 ""
Ptable _au0_tbl ;
{ 
# 1959 ""
register Ptype _au1_it ;
Pptr _au1_px ;

# 1962 ""
Ptype _au1_p1 ;
Pname _au1_c1 ;

# 1959 ""
_au1_it = _au0_init -> _expr__O4.__C4_tp ;
_au1_px = _au0_p ;
while (_au1_px -> _node_base == 97 )_au1_px = (((struct ptr *)(((struct basetype *)_au1_px ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
_au1_p1 = _au1_px -> _pvtyp_typ ;

# 1962 ""
_au1_c1 = _type_is_cl_obj ( _au1_p1 ) ;

# 1964 ""
if (_au0_init -> _node_base == 124 )error ( (char *)"IrL as RIr") ;
if (((_au0_init -> _node_base == 85 )&& ((((struct name *)_au0_init ))-> _name_n_scope == 136 ))&& (_au0_init -> _expr__O4.__C4_tp -> _node_base == 15 ))
# 1968 ""
errorFI_PC__ ( (int )'w' ,
# 1968 ""
(char *)"initializing a float& with floatA is non-portable") ;
rloop :
# 1970 ""
switch (_au1_it -> _node_base ){ 
# 1971 ""
case 97 : 
# 1972 ""
_au1_it = (((struct basetype *)_au1_it ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 1972 ""
goto rloop ;
default : 
# 1974 ""
{ Ptype _au3_tt ;

# 1975 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1974 ""
_au3_tt = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr)))
# 1974 ""
), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = _au1_it ), ((_au0__Xthis__ctor_ptr ))) ) )
# 1974 ""
) ))) ;
_au1_px -> _node_base = 125 ;
{ int _au3_x ;

# 1984 ""
extern int ignore_const ;

# 1976 ""
_au3_x = _type_check ( (struct type *)_au1_px , _au3_tt , (unsigned char )78 ) ;
if (_au3_x == 0 ){ 
# 1978 ""
if ((_type_tconst ( _au0_init -> _expr__O4.__C4_tp ) && (vec_const == 0 ))&& (fct_const == 0 ))
# 1980 ""
{ 
# 1981 ""
if (_au0_init ->
# 1981 ""
_node_base == 140 )_au0_init = _au0_init -> _expr__O5.__C5_e1 ;
if (_type_tconst ( _au1_px -> _pvtyp_typ ) == 0 )error ( (char *)"R to constO") ;
_au1_px -> _node_base = 158 ;
;
ignore_const ++ ;
if (_expr_lval ( _au0_init , (unsigned char )0 ) ){ 
# 1987 ""
_expr_lval ( _au0_init , (unsigned char )112 ) ;
ignore_const -- ;
return ptr_init ( _au1_px , _expr_address ( _au0_init ) , _au0_tbl ) ;
}
ignore_const -- ;
goto xxx ;
}
_au1_px -> _node_base = 158 ;
if (_expr_lval ( _au0_init , (unsigned char )0 ) ){ 
# 1996 ""
_expr_lval ( _au0_init , (unsigned char )112 ) ;
return ptr_init ( _au1_px , _expr_address ( _au0_init ) , _au0_tbl ) ;
}
goto xxx ;
}
_au1_px -> _node_base = 158 ;
}
}
}

# 2004 ""
if (_au1_c1 ){ 
# 2005 ""
ref_cast ++ ;
{ Pexpr _au2_x ;

# 2006 ""
_au2_x = try_to_coerce ( (struct type *)_au0_p , _au0_init , "reference initialization", _au0_tbl ) ;
ref_cast -- ;
if (_au2_x ){ 
# 2009 ""
_au0_init = _au2_x ;
goto xxx ;
}
while (_au1_p1 -> _node_base == 97 )_au1_p1 = (((struct basetype *)_au1_p1 ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
{ int _au2_bc ;

# 2013 ""
_au2_bc = (((struct basetype *)_au1_p1 ))-> _basetype_b_const ;
(((struct basetype *)_au1_p1 ))-> _basetype_b_const = 0 ;
refd = 1 ;
{ Pexpr _au2_a ;

# 2016 ""
_au2_a = class_init ( (struct expr *)0 , _au1_p1 , _au0_init , _au0_tbl ) ;
(((struct basetype *)_au1_p1 ))-> _basetype_b_const = _au2_bc ;
refd = 0 ;
if ((_au2_a == _au0_init )&& (_au0_init -> _expr__O4.__C4_tp != (struct type *)any_type ))goto xxx ;
switch (_au2_a -> _node_base ){ 
# 2021 ""
case 146 : 
# 2022 ""
_au0_init = _au2_a ;
goto xxx ;
}
_au2_a = _expr_address ( _au2_a ) ;
_au2_a = ptr_init ( _au1_px , _au2_a , _au0_tbl ) ;
return _au2_a ;
}
}
}
}

# 2029 ""
if (_type_check ( _au1_p1 , _au1_it , (unsigned char )0 ) ){ 
# 2030 ""
if (_type_check ( _au1_p1 , _au1_it , (unsigned char
# 2030 ""
)70 ) == 0 ){ 
# 2031 ""
if (_expr_lval ( _au0_init , (unsigned char )0 ) && (_type_tconst ( _au1_p1 ) == 0 ))errorFI_PC__ (
# 2031 ""
(int )'w' , (char *)"conversion of lvalue needed: temporary used toI reference") ;
goto def ;
}
{ Pexpr _au2_x ;

# 2034 ""
_au2_x = try_to_coerce ( _au1_p1 , _au0_init , "reference", _au0_tbl ) ;
if (_au2_x == 0 )_au2_x = try_to_coerce ( (struct type *)_au1_px , _au0_init , "reference", _au0_tbl ) ;
if (_au2_x ){ 
# 2037 ""
_au0_init = _au2_x ;
goto def ;
}
{ 
# 2097 ""
struct ea _au0__V61 ;

# 2097 ""
struct ea _au0__V62 ;

# 2040 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badIrT:%t (%tX)", (struct ea *)( ( (((struct ea *)(& _au0__V61 ))-> _ea__O1.__C1_p = ((char *)_au1_it )), ((((struct ea *)(&
# 2040 ""
_au0__V61 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V62 ))-> _ea__O1.__C1_p = ((char *)_au0_p )), ((((struct ea *)(&
# 2040 ""
_au0__V62 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
if (_au0_init -> _node_base != 85 )_au0_init -> _expr__O4.__C4_tp = (struct type *)any_type ;
return _au0_init ;
} }
}

# 2044 ""
xxx :
# 2045 ""
switch (_au0_init -> _node_base ){ 
# 2046 ""
case 85 : 
# 2047 ""
case 111 : 
# 2048 ""
case 44 : 
# 2049 ""
case 45 : 
# 2050 ""
if ((_type_tconst (
# 2050 ""
_au1_it ) && (vec_const == 0 ))&& (fct_const == 0 ))goto def ;
_expr_lval ( _au0_init , (unsigned char )112 ) ;
if (vec_const )return _au0_init ;
if (fct_const && _type_is_ptr ( _au1_p1 ) )goto def ;
case 71 : 
# 2055 ""
case 147 : 
# 2056 ""
return ptr_init ( _au1_px , _expr_address ( _au0_init ) , _au0_tbl ) ;
default : 
# 2058 ""
def :
# 2059 ""
{ 
# 2060 ""
if (_au0_tbl == gtbl )error ( (char *)"Ir for staticR not an lvalue") ;
{ Pname _au3_n ;
Pexpr _au3_a ;
Pname _au3_ic ;

# 2064 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 2061 ""
_au3_n = make_tmp ( 'I' , _au1_p1 , _au0_tbl ) ;

# 2063 ""
_au3_ic = _type_is_cl_obj ( _au0_init -> _expr__O4.__C4_tp ) ;
if (((_type_tconst ( _au1_p1 ) == 0 )&& ((_type_tconst ( _au0_init -> _expr__O4.__C4_tp ) && (vec_const == 0 ))&& (fct_const == 0 )))&& (_type_check (
# 2064 ""
_au1_p1 , _au1_it , (unsigned char )70 ) == 0 ))
# 2067 ""
errorFI_PC__ ( (int )'w' , (char *)"constIr: temporary used toI reference") ;
switch (_au1_p1 -> _node_base ){ 
# 2069 ""
case 21 : 
# 2070 ""
case 5 : 
# 2071 ""
case 29 : 
# 2072 ""
switch (_au1_it -> _node_base ){ 
# 2073 ""
case 22 :
# 2073 ""

# 2074 ""
case 15 : 
# 2075 ""
case 11 : 
# 2076 ""
case 181 : 
# 2077 ""
{ 
# 2097 ""
struct ea _au0__V63 ;

# 2097 ""
struct ea _au0__V64 ;

# 2077 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%t assigned to %t inRIr", (struct ea *)( ( (((struct ea *)(& _au0__V63 ))-> _ea__O1.__C1_p = ((char *)_au1_it )),
# 2077 ""
((((struct ea *)(& _au0__V63 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V64 ))-> _ea__O1.__C1_p = ((char *)_au1_p1 )),
# 2077 ""
((((struct ea *)(& _au0__V64 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
if ((_au3_ic != _au1_c1 )&& ((((struct classdef *)_au3_ic -> _expr__O4.__C4_tp ))!= (((struct classdef *)_au1_c1 -> _expr__O4.__C4_tp )))){ 
# 2081 ""
_au3_n -> _expr__O4.__C4_tp = _au0_init -> _expr__O4.__C4_tp ;
# 2081 ""

# 2082 ""
_au3_a = ptr_init ( _au1_px , _expr_address ( (struct expr *)_au3_n ) , _au0_tbl ) ;
_au0_p -> _node_permanent = 1 ;
_au3_a = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 2084 ""
((unsigned char )113 ), _au3_a , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = ((struct type *)_au0_p )), ((_au0__Xthis__ctor_texpr )))
# 2084 ""
) ) ;
_au3_a -> _expr__O4.__C4_tp = (struct type *)_au0_p ;
}
else 
# 2088 ""
_au3_a = _expr_address ( (struct expr *)_au3_n ) ;
refd = 1 ;
{ Pexpr _au3_as ;

# 2090 ""
_au3_as = init_tmp ( _au3_n , _au0_init , _au0_tbl ) ;
refd = 0 ;
_au3_a = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )147 , _au3_as , _au3_a ) ;
_au3_a -> _expr__O4.__C4_tp = _au3_a -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp ;
return _au3_a ;
}
}
}
}
}
;

# 2098 ""
extern Pexpr class_init (_au0_nn , _au0_tt , _au0_init , _au0_tbl )Pexpr _au0_nn ;

# 2098 ""
Ptype _au0_tt ;

# 2098 ""
Pexpr _au0_init ;

# 2098 ""
Ptable _au0_tbl ;
{ 
# 2101 ""
Pname _au1_c1 ;

# 2100 ""
if (_au0_init == dummy )return (struct expr *)0 ;
_au1_c1 = _type_is_cl_obj ( _au0_tt ) ;
if (_au0_init == 0 ){ 
# 2103 ""
error ( (char *)"emptyIr") ;
return dummy ;
}
if (_au1_c1 ){ 
# 2107 ""
Pclass _au2_cl ;
Pname _au2_c2 ;

# 2107 ""
_au2_cl = (((struct classdef *)_au1_c1 -> _expr__O4.__C4_tp ));
_au2_c2 = _type_is_cl_obj ( _au0_init -> _expr__O4.__C4_tp ) ;
if ((_au1_c1 != _au2_c2 )|| ((refd == 0 )&& ( _au2_cl -> _classdef_c_itor ) )){ 
# 2110 ""
int _au3_i ;

# 2110 ""
_au3_i = can_coerce ( _au0_tt , _au0_init -> _expr__O4.__C4_tp ) ;
switch (_au3_i ){ 
# 2112 ""
default : 
# 2113 ""
{ 
# 2185 ""
struct ea _au0__V65 ;

# 2185 ""
struct ea _au0__V66 ;

# 2185 ""
struct ea _au0__V67 ;

# 2113 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%d ways of making a%n from a%t", (struct ea *)( ( (((struct ea *)(& _au0__V65 ))-> _ea__O1.__C1_i = ((long )_au3_i )), ((((struct ea *)(&
# 2113 ""
_au0__V65 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V66 ))-> _ea__O1.__C1_p = ((char *)_au1_c1 )), ((((struct ea *)(&
# 2113 ""
_au0__V66 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V67 ))-> _ea__O1.__C1_p = ((char *)_au0_init -> _expr__O4.__C4_tp )), ((((struct
# 2113 ""
ea *)(& _au0__V67 ))))) ) , (struct ea *)ea0 ) ;
_au0_init -> _expr__O4.__C4_tp = (struct type *)any_type ;
return _au0_init ;
case 0 : 
# 2117 ""
if (_au2_c2 && _classdef_has_base ( ((struct classdef *)_au2_c2 -> _expr__O4.__C4_tp ), _au2_cl ) ){ 
# 2118 ""
_au0_init = _expr_address ( _au0_init ) ;
# 2118 ""

# 2119 ""
{ Pexpr _au5_x ;

# 2119 ""
_au5_x = cast_cptr ( _au2_cl , _au0_init , _au0_tbl , (int )0 ) ;
if (_au5_x == _au0_init ){ 
# 2121 ""
Ptype _au6_pt ;

# 2122 ""
struct cast *_au0__Xthis__ctor_cast ;

# 2122 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 2121 ""
_au6_pt = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr)))
# 2121 ""
), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = _au0_tt ), ((_au0__Xthis__ctor_ptr ))) ) )
# 2121 ""
) ))) ;
_au6_pt -> _node_permanent = 1 ;
_au5_x = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ),
# 2123 ""
(unsigned char )113 , _au0_init , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = _au6_pt )),
# 2123 ""
((_au0__Xthis__ctor_cast ))) ) ) ;
}
return _expr_contents ( _au5_x ) ;
}
}

# 2127 ""
{ 
# 2185 ""
struct ea _au0__V68 ;

# 2185 ""
struct ea _au0__V69 ;

# 2127 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"cannot make a%n from a%t", (struct ea *)( ( (((struct ea *)(& _au0__V68 ))-> _ea__O1.__C1_p = ((char *)_au1_c1 )), ((((struct ea *)(&
# 2127 ""
_au0__V68 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V69 ))-> _ea__O1.__C1_p = ((char *)_au0_init -> _expr__O4.__C4_tp )), ((((struct
# 2127 ""
ea *)(& _au0__V69 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_init -> _expr__O4.__C4_tp = (struct type *)any_type ;
return _au0_init ;
case 1 : 
# 2131 ""
if (Ncoerce == 0 ){ 
# 2132 ""
Pexpr _au5_a ;

# 2133 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 2132 ""
_au5_a = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au0_init , (struct expr *)0 ) ;
_au5_a = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 2133 ""
((unsigned char )157 ), _au5_a , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au0_tt ), ((_au0__Xthis__ctor_texpr ))) )
# 2133 ""
) ;
_au5_a -> _expr__O6.__C6_e2 = _au0_nn ;
_au5_a = _expr_typ ( _au5_a , _au0_tbl ) ;
return _au5_a ;
}
switch (_au0_init -> _node_base ){ 
# 2139 ""
case 71 : 
# 2140 ""
case 147 : 
# 2141 ""
case 85 : 
# 2142 ""
case 111 : 
# 2143 ""
{ Pref _au6_r ;
Pexpr _au6_rr ;

# 2145 ""
struct ref *_au0__Xthis__ctor_ref ;

# 2143 ""
_au6_r = (struct ref *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 2143 ""
((unsigned char )45 ), _au0_init , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)Ncoerce )), ((_au0__Xthis__ctor_ref )))
# 2143 ""
) ) ;
_au6_rr = _expr_typ ( (struct expr *)_au6_r , _au0_tbl ) ;
_au0_init = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )146 , _au6_rr , (struct expr *)0 ) ;
_au0_init -> _expr__O7.__C7_fct_name = Ncoerce ;
break ;
}
default : 
# 2150 ""
{ Pname _au6_tmp ;
int _au6_x ;

# 2153 ""
Pexpr _au6_ass ;

# 2155 ""
Pref _au6_r ;
Pexpr _au6_rr ;
Pexpr _au6_c ;

# 2158 ""
struct ref *_au0__Xthis__ctor_ref ;

# 2150 ""
_au6_tmp = make_tmp ( 'U' , _au0_init -> _expr__O4.__C4_tp , _au0_tbl ) ;
_au6_x = refd ;
refd = 0 ;
_au6_ass = init_tmp ( _au6_tmp , _au0_init , _au0_tbl ) ;
refd = _au6_x ;
_au6_r = (struct ref *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 2155 ""
((unsigned char )45 ), ((struct expr *)_au6_tmp ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)Ncoerce )),
# 2155 ""
((_au0__Xthis__ctor_ref ))) ) ) ;

# 2155 ""
_au6_rr = _expr_typ ( (struct expr *)_au6_r , _au0_tbl ) ;

# 2155 ""
_au6_c = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )146 , _au6_rr , (struct expr *)0 ) ;

# 2158 ""
_au6_c -> _expr__O7.__C7_fct_name = Ncoerce ;
_au6_c = _expr_typ ( _au6_c , _au0_tbl ) ;
_au0_init = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au6_ass , _au6_c ) ;
_au0_init -> _expr__O4.__C4_tp = _au6_c -> _expr__O4.__C4_tp ;
if (refd ){ 
# 2163 ""
Pname _au7_tmp2 ;

# 2163 ""
_au7_tmp2 = make_tmp ( 'L' , _au6_c -> _expr__O4.__C4_tp , _au0_tbl ) ;
_au6_ass = init_tmp ( _au7_tmp2 , _au0_init , _au0_tbl ) ;
_au0_init = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )147 , _au6_ass , (struct expr *)_au7_tmp2 ) ;
}
}
}
if (_au0_nn ){ 
# 2170 ""
Pexpr _au5_a ;

# 2171 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 2170 ""
_au5_a = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au0_init , (struct expr *)0 ) ;
_au5_a = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 2171 ""
((unsigned char )157 ), _au5_a , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au0_tt ), ((_au0__Xthis__ctor_texpr ))) )
# 2171 ""
) ;
_au5_a -> _expr__O6.__C6_e2 = _au0_nn ;
return _expr_typ ( _au5_a , _au0_tbl ) ;
}
} } }
return _expr_typ ( _au0_init , _au0_tbl ) ;
}
return _au0_init ;
}
if (_type_check ( _au0_tt , _au0_init -> _expr__O4.__C4_tp , (unsigned char )70 ) && (refd == 0 )){ 
# 2181 ""
{ 
# 2185 ""
struct ea _au0__V70 ;
# 2185 ""
struct ea _au0__V71 ;

# 2181 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badIrT:%t (%tX)", (struct ea *)( ( (((struct ea *)(& _au0__V70 ))-> _ea__O1.__C1_p = ((char *)_au0_init -> _expr__O4.__C4_tp )), ((((struct
# 2181 ""
ea *)(& _au0__V70 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V71 ))-> _ea__O1.__C1_p = ((char *)_au0_tt )), ((((struct
# 2181 ""
ea *)(& _au0__V71 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_init -> _expr__O4.__C4_tp = (struct type *)any_type ;
} }
return _au0_init ;
}
;

# 2186 ""
extern int bound ;
Pexpr _expr_docast (_au0_this , _au0_tbl )
# 557 ""
struct expr *_au0_this ;

# 2187 ""
Ptable _au0_tbl ;
{ 
# 2194 ""
int _au1_pmf ;
int _au1_ptom_cast ;
Pexpr _au1_ee ;

# 2189 ""
if (_au0_this -> _expr__O5.__C5_e1 == dummy ){ 
# 2190 ""
error ( (char *)"E missing for cast") ;
_au0_this -> _expr__O4.__C4_tp = (struct type *)any_type ;
return _au0_this ;
}
_au1_pmf = 0 ;

# 2194 ""
_au1_ptom_cast = 0 ;

# 2194 ""
_au1_ee = _au0_this -> _expr__O5.__C5_e1 ;

# 2197 ""
switch (_au1_ee -> _node_base ){ 
# 2198 ""
case 112 : 
# 2199 ""
_au1_ee = _au1_ee -> _expr__O6.__C6_e2 ;
switch (_au1_ee -> _node_base ){ 
# 2201 ""
case 85 : goto nm ;
case 44 : goto rf ;
}
break ;
case 85 : 
# 2206 ""
nm :
# 2207 ""
if ((((struct name *)_au1_ee ))-> _name__O8.__C8_n_qualifier )_au1_pmf = 1 ;
break ;
case 44 : 
# 2210 ""
rf :
# 2211 ""
if (_au1_ee -> _expr__O5.__C5_e1 -> _node_base == 34 )bound = 1 ;
break ;
}
_au0_this -> _expr__O5.__C5_e1 = _expr_typ ( _au0_this -> _expr__O5.__C5_e1 , _au0_tbl ) ;
{ int _au1_b ;

# 2215 ""
_au1_b = bound ;
bound = 0 ;
_au1_pmf = (_au1_pmf && (_au0_this -> _expr__O5.__C5_e1 -> _node_base == 113 ));
{ Ptype _au1_etp ;
Ptype _au1_tt ;
Ptype _au1_t ;

# 2218 ""
_au1_etp = _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
_au1_tt = _au0_this -> _expr__O7.__C7_tp2 ;
_au1_t = _au1_tt ;
_type_dcl ( _au1_tt , _au0_tbl ) ;
while (_au1_etp -> _node_base == 97 )_au1_etp = (((struct basetype *)_au1_etp ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
while (_au1_tt -> _node_base == 97 )_au1_tt = (((struct basetype *)_au1_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
switch (_au1_etp -> _node_base ){ 
# 2225 ""
case 125 : 
# 2226 ""
case 158 : 
# 2227 ""
if ((((struct ptr *)_au1_etp ))-> _pvtyp_typ -> _node_base == 76 )goto over ;
# 2227 ""

# 2228 ""
if ((warning_opt && (_au0_this -> _expr__O6.__C6_i2 == 0 ))&& _type_tconst ( (((struct ptr *)_au1_etp ))-> _pvtyp_typ ) ){ 
# 2229 ""
switch (_au1_tt -> _node_base ){ 
# 2230 ""
case
# 2230 ""
108 : 
# 2231 ""
break ;
case 125 : 
# 2233 ""
case 158 : 
# 2234 ""
if (_type_tconst ( (((struct ptr *)_au1_tt ))-> _pvtyp_typ ) )break ;
default : 
# 2236 ""
{ 
# 2421 ""
struct ea _au0__V72 ;

# 2421 ""
struct ea _au0__V73 ;

# 2236 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"const cast away:%t->%t", (struct ea *)( ( (((struct ea *)(& _au0__V72 ))-> _ea__O1.__C1_p = ((char *)_au0_this ->
# 2236 ""
_expr__O5.__C5_e1 -> _expr__O4.__C4_tp )), ((((struct ea *)(& _au0__V72 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V73 ))-> _ea__O1.__C1_p =
# 2236 ""
((char *)_au0_this -> _expr__O7.__C7_tp2 )), ((((struct ea *)(& _au0__V73 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
else 
# 2240 ""
_au0_this -> _expr__O6.__C6_i2 = 0 ;
break ;
case 119 : 
# 2243 ""
{ ref_cast = 1 ;
{ Pexpr _au3_x ;

# 2245 ""
struct cast *_au0__Xthis__ctor_cast ;

# 2244 ""
_au3_x = try_to_coerce ( _au1_tt , _au0_this -> _expr__O5.__C5_e1 , "cast", _au0_tbl ) ;
ref_cast = 0 ;
if (_au3_x ){ 
# 2247 ""
if (((_au3_x != _au0_this -> _expr__O5.__C5_e1 )&& (_au3_x -> _node_base == 111 ))&& _type_is_ref ( _au1_tt ) )_au3_x = _au3_x -> _expr__O5.__C5_e1 ;
# 2247 ""

# 2248 ""
if (((_au1_tt == _au3_x -> _expr__O4.__C4_tp )|| (_type_check ( _au1_tt , _au3_x -> _expr__O4.__C4_tp , (unsigned char )0 ) == 0 ))|| const_problem )
# 2249 ""
return
# 2249 ""
_au3_x ;
else 
# 2251 ""
return (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct
# 2251 ""
expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , _au3_x , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 =
# 2251 ""
_au1_tt )), ((_au0__Xthis__ctor_cast ))) ) ) ;
}
break ;
}
}

# 2255 ""
case 38 : 
# 2256 ""
if (_au1_tt -> _node_base == 38 ){ 
# 2257 ""
_au0_this -> _expr__O4.__C4_tp = _au1_t ;
return _au0_this ;
}
error ( (char *)"cast of void value") ;
case 141 : 
# 2262 ""
any :
# 2263 ""
_au0_this -> _expr__O4.__C4_tp = (struct type *)any_type ;
return _au0_this ;
case 108 : 
# 2266 ""
if ((_au1_tt -> _node_base == 125 )&& ((((struct ptr *)_au1_tt ))-> _pvtyp_typ -> _node_base != 108 ))
# 2267 ""
errorFI_PC__ ( (int )'w' , (char
# 2267 ""
*)"P toF cast toP to nonF") ;
break ;
case 76 : 
# 2270 ""
over :
# 2271 ""
error ( (char *)"cast of overloaded") ;
goto any ;
}
switch (_au1_tt -> _node_base ){ 
# 2275 ""
case 125 : 
# 2276 ""
if (((((struct ptr *)_au1_tt ))-> _pvtyp_typ -> _node_base == 108 )&& (((struct ptr *)_au1_tt ))-> _ptr_memof ){
# 2276 ""

# 2277 ""
if (((_au1_etp -> _node_base != 125 )|| ((((struct ptr *)_au1_etp ))-> _pvtyp_typ -> _node_base != 108 ))|| ((((struct ptr *)_au1_etp ))-> _ptr_memof == 0 ))
# 2280 ""
{ 
# 2421 ""
struct
# 2421 ""
ea _au0__V74 ;

# 2280 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"cast toP toM %t", (struct ea *)( ( (((struct ea *)(& _au0__V74 ))-> _ea__O1.__C1_p = ((char *)_au1_tt )), ((((struct ea *)(&
# 2280 ""
_au0__V74 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
# 2282 ""
_au1_ptom_cast = 1 ;
_au0_this -> _expr__O7.__C7_tp2 = (struct type *)void_type ;
}
}
switch (_au1_etp -> _node_base ){ 
# 2287 ""
case 119 : 
# 2288 ""
error ( (char *)"cannot castCO toP") ;
break ;
case 108 : 
# 2291 ""
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )145 , (struct expr *)0 , _au0_this ->
# 2291 ""
_expr__O5.__C5_e1 ) ;
bound = _au1_b ;
_au0_this -> _expr__O5.__C5_e1 = _expr_typ ( _au0_this -> _expr__O5.__C5_e1 , _au0_tbl ) ;
bound = 0 ;
if (_au0_this -> _expr__O5.__C5_e1 -> _node_base == 113 )
# 2296 ""
_au1_pmf = 1 ;
else 
# 2298 ""
break ;
case 125 : 
# 2300 ""
{ Pname _au4_cn ;

# 2300 ""
_au4_cn = _type_is_cl_obj ( (((struct ptr *)_au1_tt ))-> _pvtyp_typ ) ;
if (_au4_cn ){ 
# 2302 ""
Pexpr _au5_x ;

# 2303 ""
struct cast *_au0__Xthis__ctor_cast ;

# 2302 ""
_au5_x = cast_cptr ( ((struct classdef *)_au4_cn -> _expr__O4.__C4_tp ), _au0_this -> _expr__O5.__C5_e1 , _au0_tbl , 1 ) ;
if (_au5_x == _au0_this -> _expr__O5.__C5_e1 ){ 
# 2304 ""
_au1_tt -> _node_permanent = 1 ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct
# 2305 ""
expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , _au0_this -> _expr__O5.__C5_e1 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast ->
# 2305 ""
_expr__O7.__C7_tp2 = _au1_tt )), ((_au0__Xthis__ctor_cast ))) ) ) ;
_au0_this -> _expr__O5.__C5_e1 -> _expr__O6.__C6_i2 = _au0_this -> _expr__O6.__C6_i2 ;
}
else 
# 2309 ""
_au0_this -> _expr__O5.__C5_e1 = _au5_x ;
}
if (_au1_pmf ){ 
# 2312 ""
zaqq :
# 2313 ""
switch (_au1_tt -> _node_base ){ 
# 2314 ""
case 97 : 
# 2315 ""
_au1_tt = (((struct basetype *)_au1_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 2315 ""
goto zaqq ;
case 125 : 
# 2317 ""
if ((((struct ptr *)_au1_tt ))-> _ptr_memof )break ;
default : 
# 2319 ""
{ 
# 2421 ""
struct ea _au0__V75 ;

# 2421 ""
struct ea _au0__V76 ;

# 2421 ""
struct ea _au0__V77 ;

# 2319 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%t cast to%t (%t is not aP toM)", (struct ea *)( ( (((struct ea *)(& _au0__V75 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp )),
# 2319 ""
((((struct ea *)(& _au0__V75 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V76 ))-> _ea__O1.__C1_p = ((char *)_au0_this ->
# 2319 ""
_expr__O7.__C7_tp2 )), ((((struct ea *)(& _au0__V76 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V77 ))-> _ea__O1.__C1_p = ((char
# 2319 ""
*)_au0_this -> _expr__O7.__C7_tp2 )), ((((struct ea *)(& _au0__V77 ))))) ) , (struct ea *)ea0 ) ;
} }
}
}
}
break ;
case 158 : 
# 2326 ""
{ Ptype _au3_er ;
Ptype _au3_cr ;

# 2326 ""
_au3_er = _au1_etp ;
_au3_cr = _au1_tt ;
do { 
# 2329 ""
if (_au3_er = (struct type *)_type_is_ptr_or_ref ( _au3_er ) )_au3_er = (((struct ptr *)_au3_er ))-> _pvtyp_typ ;
if (_au3_cr = (struct type *)_type_is_ptr_or_ref ( _au3_cr ) )_au3_cr = (((struct ptr *)_au3_cr ))-> _pvtyp_typ ;
}
while (_au3_er && _au3_cr );

# 2332 ""
{ int _au3_pp ;

# 2332 ""
_au3_pp = (_au3_er != 0 );
if ((((_au0_this -> _expr__O5.__C5_e1 -> _node_base == 147 )|| (_au0_this -> _expr__O5.__C5_e1 -> _node_base == 109 ))|| (_au0_this -> _expr__O5.__C5_e1 -> _node_base == 146 ))|| _expr_lval (
# 2333 ""
_au0_this -> _expr__O5.__C5_e1 , (unsigned char )0 ) )
# 2337 ""
;
else if (_type_tconst ( _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ) ){ 
# 2339 ""
if (warning_opt && (_type_tconst ( (((struct ptr *)_au1_tt ))-> _pvtyp_typ ) ==
# 2339 ""
0 ))
# 2340 ""
{ 
# 2421 ""
struct ea _au0__V78 ;

# 2421 ""
struct ea _au0__V79 ;

# 2340 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"const cast away:%t->%t", (struct ea *)( ( (((struct ea *)(& _au0__V78 ))-> _ea__O1.__C1_p = ((char *)_au0_this ->
# 2340 ""
_expr__O5.__C5_e1 -> _expr__O4.__C4_tp )), ((((struct ea *)(& _au0__V78 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V79 ))-> _ea__O1.__C1_p =
# 2340 ""
((char *)_au0_this -> _expr__O7.__C7_tp2 )), ((((struct ea *)(& _au0__V79 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else 
# 2343 ""
{ 
# 2421 ""
struct ea _au0__V80 ;

# 2421 ""
struct ea _au0__V81 ;

# 2343 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"cannot cast%t to%t", (struct ea *)( ( (((struct ea *)(& _au0__V80 ))-> _ea__O1.__C1_p = ((char *)_au1_etp )), ((((struct ea *)(&
# 2343 ""
_au0__V80 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V81 ))-> _ea__O1.__C1_p = ((char *)_au1_t )), ((((struct ea *)(&
# 2343 ""
_au0__V81 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au3_pp == 0 )_au0_this -> _expr__O5.__C5_e1 = _expr_address ( _au0_this -> _expr__O5.__C5_e1 ) ;
_au0_this -> _expr__O4.__C4_tp = _au1_t ;
{ Pname _au3_cn ;

# 2346 ""
_au3_cn = _type_is_cl_obj ( (((struct ptr *)_au1_tt ))-> _pvtyp_typ ) ;
if (_au3_cn ){ 
# 2348 ""
Pexpr _au4_x ;

# 2349 ""
struct cast *_au0__Xthis__ctor_cast ;

# 2348 ""
_au4_x = cast_cptr ( ((struct classdef *)_au3_cn -> _expr__O4.__C4_tp ), _au0_this -> _expr__O5.__C5_e1 , _au0_tbl , 1 ) ;
if (_au4_x == _au0_this -> _expr__O5.__C5_e1 ){ 
# 2350 ""
_au1_tt -> _node_permanent = 1 ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct
# 2351 ""
expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , _au0_this -> _expr__O5.__C5_e1 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast ->
# 2351 ""
_expr__O7.__C7_tp2 = _au1_tt )), ((_au0__Xthis__ctor_cast ))) ) ) ;
_au0_this -> _expr__O5.__C5_e1 -> _expr__O6.__C6_i2 = _au0_this -> _expr__O6.__C6_i2 ;
}
else 
# 2355 ""
_au0_this -> _expr__O5.__C5_e1 = _au4_x ;
}
return (_au3_pp ? _au0_this : _expr_contents ( _au0_this ) );
}
}
}

# 2359 ""
case 119 : 
# 2360 ""
_au0_this -> _node_base = 157 ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au0_this -> _expr__O5.__C5_e1 , (struct expr *)0 ) ;
# 2361 ""

# 2362 ""
return _expr_typ ( _au0_this , _au0_tbl ) ;
case 5 : 
# 2364 ""
case 21 : 
# 2365 ""
case 29 : 
# 2366 ""
case 22 : 
# 2367 ""
case 15 : 
# 2368 ""
case 11 : 
# 2369 ""
case 181 :
# 2369 ""

# 2370 ""
switch (_au1_etp -> _node_base ){ 
# 2371 ""
case 108 : 
# 2372 ""
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )112 ,
# 2372 ""
(struct expr *)0 , _au0_this -> _expr__O5.__C5_e1 ) ;
_au0_this -> _expr__O5.__C5_e1 = _expr_typ ( _au0_this -> _expr__O5.__C5_e1 , _au0_tbl ) ;
break ;
case 119 : 
# 2376 ""
{ 
# 2421 ""
struct ea _au0__V82 ;

# 2376 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"cannot castCO to%k", (struct ea *)( ( (((struct ea *)(& _au0__V82 ))-> _ea__O1.__C1_i = ((long )_au1_tt -> _node_base )), ((((struct
# 2376 ""
ea *)(& _au0__V82 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
} }
break ;
}
_au0_this -> _expr__O4.__C4_tp = _au1_t ;
if ((_au0_this -> _expr__O5.__C5_e1 -> _node_base == 124 )&& (_au1_ptom_cast == 0 )){ 
# 2383 ""
Pexpr _au2_ee ;
int _au2_i ;

# 2383 ""
_au2_ee = _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 ;

# 2385 ""
switch (_au2_ee -> _expr__O6.__C6_e2 -> _node_base ){ 
# 2386 ""
case 150 : 
# 2387 ""
_au2_i = (((int )_au2_ee -> _expr__O6.__C6_e2 -> _expr__O5.__C5_i1 ));
break ;
case 86 : 
# 2390 ""
_au2_i = 0 ;
}
if (_au2_i < 0 )
# 2393 ""
_au0_this -> _expr__O5.__C5_e1 = _au0_this -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 ;
else 
# 2395 ""
_au0_this -> _expr__O5.__C5_e1 = _au2_ee -> _expr__O6.__C6_e2 ;
return _au0_this ;
}
if (((_au1_etp -> _node_base == 125 )&& (((struct ptr *)_au1_etp ))-> _ptr_memof )&& ((((struct ptr *)_au1_etp ))-> _pvtyp_typ -> _node_base == 108 )){ 
# 2399 ""
Pclass _au2_cl ;

# 2399 ""
_au2_cl = (((struct ptr *)_au1_etp ))-> _ptr_memof ;
if (((((struct ptr *)_au1_tt ))-> _ptr_memof == 0 )&& (_au1_b == 0 )){ 
# 2401 ""
Pexpr _au3_y ;

# 2402 ""
struct cast *_au0__Xthis__ctor_cast ;

# 2402 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 2401 ""
_au3_y = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 2401 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "f"), (
# 2401 ""
(_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au0_this -> _expr__O5.__C5_e1 ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au3_y -> _expr__O5.__C5_i1 = 9 ;
_au3_y = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ),
# 2403 ""
(unsigned char )113 , _au3_y , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = _au1_tt )),
# 2403 ""
((_au0__Xthis__ctor_cast ))) ) ) ;
if (_au2_cl -> _classdef_virt_count && (_au1_b == 0 )){ 
# 2405 ""
Pexpr _au4_z ;
Pexpr _au4_x ;

# 2407 ""
struct cast *_au0__Xthis__ctor_cast ;

# 2407 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 2405 ""
_au4_z = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 2405 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "i"), (
# 2405 ""
(_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au0_this -> _expr__O5.__C5_e1 ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au4_x = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 2406 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "i"), (
# 2406 ""
(_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au0_this -> _expr__O5.__C5_e1 ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au4_x -> _expr__O5.__C5_i1 = 9 ;
_au4_x = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ),
# 2408 ""
(unsigned char )113 , _au4_x , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = _au1_tt )),
# 2408 ""
((_au0__Xthis__ctor_cast ))) ) ) ;
_au4_z -> _expr__O5.__C5_i1 = 9 ;
{ Pexpr _au4_q ;

# 2410 ""
_au4_q = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )68 , _au4_x , _au3_y ) ;
_au4_q -> _expr__O7.__C7_cond = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )59 , zero , _au4_z ) ;
_au4_q -> _expr__O4.__C4_tp = _au1_tt ;
_expr__dtor ( _au0_this , 1) ;
return _au4_q ;
}
}

# 2416 ""
_expr__dtor ( _au0_this , 1) ;
return _au3_y ;
}
}
return _au0_this ;
}
}
}
;

# 2422 ""
Pexpr _expr_dovalue (_au0_this , _au0_tbl )
# 557 ""
struct expr *_au0_this ;

# 2422 ""
Ptable _au0_tbl ;
{ 
# 2424 ""
Ptype _au1_tt ;
Pclass _au1_cl ;
Pname _au1_cn ;

# 2424 ""
_au1_tt = _au0_this -> _expr__O7.__C7_tp2 ;

# 2427 ""
_type_dcl ( _au1_tt , _au0_tbl ) ;
vv :
# 2429 ""
switch (_au1_tt -> _node_base ){ 
# 2430 ""
case 97 : 
# 2431 ""
_au1_tt = (((struct basetype *)_au1_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto vv ;
case 121 : 
# 2434 ""
default : 
# 2435 ""
if (_au0_this -> _expr__O5.__C5_e1 == 0 ){ 
# 2436 ""
{ 
# 2510 ""
struct ea _au0__V83 ;

# 2436 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"value missing in conversion to%t", (struct ea *)( ( (((struct ea *)(& _au0__V83 ))-> _ea__O1.__C1_p = ((char *)_au1_tt )), ((((struct ea *)(&
# 2436 ""
_au0__V83 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return dummy ;
} }
_au0_this -> _node_base = 113 ;
_au0_this -> _expr__O5.__C5_e1 = _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 ;
return _expr_typ ( _au0_this , _au0_tbl ) ;
case 6 : 
# 2443 ""
_au1_cl = (((struct classdef *)_au1_tt ));
_au0_this -> _expr__O7.__C7_tp2 = (((struct ptr *)_au1_cl -> _classdef_this_type ))-> _pvtyp_typ ;
break ;
case 119 : 
# 2447 ""
_au1_cn = (((struct basetype *)_au1_tt ))-> _basetype_b_name ;
_au1_cl = (((struct classdef *)_au1_cn -> _expr__O4.__C4_tp ));
}
if (_au0_this -> _expr__O5.__C5_e1 && (_au0_this -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 == 0 )){ 
# 2451 ""
if (_au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 -> _node_base == 140 )_au0_this -> _expr__O5.__C5_e1 ->
# 2451 ""
_expr__O5.__C5_e1 = _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 ;
_au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 = _expr_typ ( _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 , _au0_tbl ) ;
if (_au1_tt -> _node_base == 119 ){ 
# 2454 ""
Pexpr _au3_x ;

# 2454 ""
_au3_x = try_to_coerce ( _au1_tt , _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 , "type conversion", _au0_tbl ) ;
if (_au3_x )return _au3_x ;
}
{ Pname _au2_acn ;

# 2457 ""
_au2_acn = _type_is_cl_obj ( _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ) ;
if (_au2_acn && (( _au1_cl -> _classdef_c_itor ) == 0 )){ 
# 2459 ""
Pclass _au3_acl ;
int _au3_hb ;

# 2459 ""
_au3_acl = (((struct classdef *)_au2_acn -> _expr__O4.__C4_tp ));
_au3_hb = _classdef_has_base ( _au3_acl , _au1_cl ) ;
if ((_au3_acl == _au1_cl )|| _au3_hb ){ 
# 2462 ""
_clist_clear ( vcllist ) ;
vcllist = 0 ;
if (1 < is_unique_base ( _au3_acl , _au1_cl -> _classdef_string , (int )0 , (int )0 ) ){ 
# 2510 ""
struct ea _au0__V84 ;

# 2464 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ambiguous assignment to base %t", (struct ea *)( ( (((struct ea *)(& _au0__V84 ))-> _ea__O1.__C1_p = ((char *)_au1_cl )), ((((struct ea *)(&
# 2464 ""
_au0__V84 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} { Pexpr _au4_ee ;

# 2466 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 2466 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 2466 ""
Ptype _au1__Xtt__ctor_texpr ;

# 2465 ""
_au4_ee = _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 ;
if (_au4_ee -> _node_base == 140 )_au4_ee = _au4_ee -> _expr__O5.__C5_e1 ;
if (_au3_hb ){ 
# 2468 ""
if (_expr_lval ( _au4_ee , (unsigned char )0 ) == 0 ){ 
# 2469 ""
Pname _au6_tmp ;

# 2469 ""
_au6_tmp = make_tmp ( 'T' , _au4_ee -> _expr__O4.__C4_tp , _au0_tbl ) ;
_au4_ee = init_tmp ( _au6_tmp , _au4_ee , _au0_tbl ) ;
_au4_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )147 , _au4_ee , _expr_address ( (struct expr *)_au6_tmp ) ) ;
# 2471 ""
}
else 
# 2474 ""
_au4_ee = _expr_address ( _au4_ee ) ;
_au4_ee = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( (_au1__Xtt__ctor_texpr = (struct type *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct
# 2475 ""
ptr *)_new ( (long )(sizeof (struct ptr))) ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ =
# 2475 ""
_au0_this -> _expr__O7.__C7_tp2 ), ((_au0__Xthis__ctor_ptr ))) ) ) ) ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor (
# 2475 ""
((struct expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )113 ), _au4_ee , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au1__Xtt__ctor_texpr ),
# 2475 ""
((_au0__Xthis__ctor_texpr ))) ) ) ) ;
_au4_ee = _expr_contents ( _au4_ee ) ;
_expr_typ ( _au4_ee , _au0_tbl ) ;
}
if (_au0_this -> _expr__O6.__C6_e2 ){ 
# 2480 ""
_au0_this -> _node_base = 70 ;
_au0_this -> _expr__O5.__C5_e1 = _au0_this -> _expr__O6.__C6_e2 ;
_au0_this -> _expr__O6.__C6_e2 = _au4_ee ;
_au0_this -> _expr__O4.__C4_tp = _au0_this -> _expr__O7.__C7_tp2 ;
return _au0_this ;
}
return _au4_ee ;
}
}
}
}
}

# 2490 ""
{ Pname _au1_ctor ;

# 2490 ""
_au1_ctor = ( _au1_cl -> _classdef_c_ctor ) ;
if (_au1_ctor == 0 ){ 
# 2492 ""
{ 
# 2510 ""
struct ea _au0__V85 ;

# 2492 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"cannot make a%t", (struct ea *)( ( (((struct ea *)(& _au0__V85 ))-> _ea__O1.__C1_p = ((char *)_au1_cl )), ((((struct ea *)(&
# 2492 ""
_au0__V85 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return dummy ;
} }
if (_au0_this -> _expr__O6.__C6_e2 == 0 ){ 
# 2496 ""
Pname _au2_n ;

# 2496 ""
_au2_n = make_tmp ( 'V' , _au0_this -> _expr__O7.__C7_tp2 , _au0_tbl ) ;
_name_assign ( _au2_n ) ;
if (_au0_tbl == gtbl )_name_dcl_print ( _au2_n , (unsigned char )0 ) ;
{ Pexpr _au2_c ;

# 2499 ""
_au2_c = call_ctor ( _au0_tbl , (struct expr *)_au2_n , (struct expr *)_au1_ctor , _au0_this -> _expr__O5.__C5_e1 , 45 , (struct expr *)0 ) ;
_au2_c = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )147 , _au2_c , (struct expr *)_au2_n ) ;
_au2_c -> _expr__O4.__C4_tp = _au2_n -> _expr__O4.__C4_tp ;
return _au2_c ;
}
}
else 
# 2504 ""
{ 
# 2505 ""
Pexpr _au2_c ;

# 2505 ""
_au2_c = call_ctor ( _au0_tbl , _au0_this -> _expr__O6.__C6_e2 , (struct expr *)_au1_ctor , _au0_this -> _expr__O5.__C5_e1 , 45 , (struct expr *)0 ) ;
_au2_c = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )111 , _au2_c , (struct expr *)0 ) ;
_au2_c -> _expr__O4.__C4_tp = _au2_c -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
return _au2_c ;
}
}
}
;

/* the end */
