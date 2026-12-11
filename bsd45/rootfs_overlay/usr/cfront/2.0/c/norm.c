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
char syn_init ()
# 832 ""
{ 
# 833 ""
any_type = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )141 , (struct name *)0 ) ;
any_type -> _node_permanent = 1 ;
dummy = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )144 , (struct expr *)0 , (struct expr *)0 ) ;
dummy -> _node_permanent = 1 ;
dummy -> _expr__O4.__C4_tp = (struct type *)any_type ;
zero = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )86 , (struct expr *)0 , (struct expr *)0 ) ;
zero -> _node_permanent = 1 ;
}
;

# 841 ""
int stcount = 0 ;
extern char *make_name (_au0_c )TOK _au0_c ;
{ 
# 844 ""
char *_au1_s ;

# 849 ""
int _au1_count ;
int _au1_i ;

# 844 ""
_au1_s = (((char *)_new ( (long )((sizeof (char ))* 8 )) ));
if (15000 <= (++ stcount ))errorFI_PC__ ( (int )'i' , (char *)"too many generatedNs") ;
(_au1_s [0 ])= '_' ;
(_au1_s [1 ])= '_' ;
(_au1_s [2 ])= _au0_c ;
_au1_count = stcount ;

# 849 ""
_au1_i = 3 ;

# 851 ""
if (10000 <= _au1_count ){ 
# 852 ""
(_au1_s [_au1_i ++ ])= ('0' + (_au1_count / 10000 ));
_au1_count %= 10000 ;
}
if (1000 <= _au1_count ){ 
# 856 ""
(_au1_s [_au1_i ++ ])= ('0' + (_au1_count / 1000 ));
_au1_count %= 1000 ;
}
else if (3 < _au1_i )(_au1_s [_au1_i ++ ])= '0' ;
if (100 <= _au1_count ){ 
# 861 ""
(_au1_s [_au1_i ++ ])= ('0' + (_au1_count / 100 ));
_au1_count %= 100 ;
}
else if (3 < _au1_i )(_au1_s [_au1_i ++ ])= '0' ;
if (10 <= _au1_count ){ 
# 866 ""
(_au1_s [_au1_i ++ ])= ('0' + (_au1_count / 10 ));
_au1_count %= 10 ;
}
else if (3 < _au1_i )(_au1_s [_au1_i ++ ])= '0' ;
(_au1_s [_au1_i ++ ])= ('0' + _au1_count );
(_au1_s [_au1_i ])= 0 ;
return _au1_s ;
}
;

# 874 ""
Pbase _basetype_type_adj (_au0_this , _au0_t )
# 434 ""
struct basetype *_au0_this ;

# 874 ""
TOK _au0_t ;
{ 
# 876 ""
switch (_au0_this -> _node_base ){ 
# 877 ""
case 119 : 
# 878 ""
case 121 : 
# 879 ""
{ Pbase _au3_bt ;

# 879 ""
_au3_bt = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )0 , (struct name *)0 ) ;
(*_au3_bt )= (*_au0_this );
if (_au0_this && (_au0_this -> _node_permanent == 0 ))_type_del ( (struct type *)_au0_this ) ;
_au0_this = _au3_bt ;
}
}
if (_au0_this -> _basetype_b_xname ){ 
# 886 ""
if (_au0_this -> _node_base )
# 887 ""
{ 
# 941 ""
struct ea _au0__V12 ;

# 941 ""
struct ea _au0__V13 ;

# 887 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badBT:%n%k", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_xname )), ((((struct
# 887 ""
ea *)(& _au0__V12 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_i = ((long )_au0_t )), ((((struct
# 887 ""
ea *)(& _au0__V13 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
# 889 ""
_au0_this -> _node_base = 97 ;
_au0_this -> _basetype_b_name = _au0_this -> _basetype_b_xname ;
}
_au0_this -> _basetype_b_xname = 0 ;
}
switch (_au0_t ){ 
# 895 ""
case 35 : _au0_this -> _basetype_b_typedef = 1 ;

# 895 ""
break ;
case 75 : _au0_this -> _basetype_b_inline = 1 ;

# 896 ""
break ;
case 77 : _au0_this -> _basetype_b_virtual = 1 ;

# 897 ""
break ;
case 26 : if (_au0_this -> _basetype_b_const )errorFI_PC__ ( (int )'w' , (char *)"two const declarators") ;
_au0_this -> _basetype_b_const = 1 ;

# 899 ""
break ;
case 37 : _au0_this -> _basetype_b_unsigned = 1 ;

# 900 ""
break ;
case 29 : _au0_this -> _basetype_b_short = 1 ;

# 901 ""
break ;
case 22 : if (_au0_this -> _basetype_b_long )errorFI_PC__ ( (int )'w' , (char *)"two long declarators") ;
if (_au0_this -> _node_base == 11 )
# 904 ""
_au0_this -> _node_base = 181 ;
else 
# 906 ""
_au0_this -> _basetype_b_long = 1 ;
break ;
case 18 : 
# 909 ""
case 76 : 
# 910 ""
case 14 : 
# 911 ""
case 31 : 
# 912 ""
case 2 : 
# 913 ""
case 27 : 
# 914 ""
if (_au0_this ->
# 914 ""
_basetype_b_sto )
# 915 ""
{ 
# 941 ""
struct ea _au0__V14 ;

# 941 ""
struct ea _au0__V15 ;

# 915 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badBT:%k%k", (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _basetype_b_sto )), ((((struct
# 915 ""
ea *)(& _au0__V14 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_i = ((long )_au0_t )), ((((struct
# 915 ""
ea *)(& _au0__V15 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
# 917 ""
_au0_this -> _basetype_b_sto = _au0_t ;
break ;
case 11 : 
# 920 ""
if (_au0_this -> _basetype_b_long ){ 
# 921 ""
_au0_t = 181 ;
_au0_this -> _basetype_b_long = 0 ;
}
case 38 : 
# 925 ""
case 5 : 
# 926 ""
case 21 : 
# 927 ""
case 15 : 
# 928 ""
if (_au0_this -> _node_base )
# 929 ""
{ 
# 941 ""
struct ea _au0__V16 ;

# 941 ""
struct ea _au0__V17 ;

# 929 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badBT:%k%k", (struct ea *)( ( (((struct ea *)(& _au0__V16 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _node_base )), ((((struct
# 929 ""
ea *)(& _au0__V16 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_i = ((long )_au0_t )), ((((struct
# 929 ""
ea *)(& _au0__V17 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
# 931 ""
_au0_this -> _node_base = _au0_t ;
break ;
case 171 : 
# 934 ""
case 170 : 
# 935 ""
{ 
# 941 ""
struct ea _au0__V18 ;

# 935 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"\"%k\" not implemented (ignored)", (struct ea *)( ( (((struct ea *)(& _au0__V18 ))-> _ea__O1.__C1_i = ((long )_au0_t )),
# 935 ""
((((struct ea *)(& _au0__V18 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
default : 
# 938 ""
{ 
# 941 ""
struct ea _au0__V19 ;

# 938 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"BT::type_adj(%k)", (struct ea *)( ( (((struct ea *)(& _au0__V19 ))-> _ea__O1.__C1_i = ((long )_au0_t )),
# 938 ""
((((struct ea *)(& _au0__V19 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} } }
return _au0_this ;
}
;

# 942 ""
extern int in_arg_list ;
Pbase _basetype_name_adj (_au0_this , _au0_n )
# 434 ""
struct basetype *_au0_this ;

# 943 ""
Pname _au0_n ;
{ 
# 945 ""
if (_au0_this -> _basetype_b_xname ){ 
# 946 ""
if (_au0_this -> _node_base )
# 947 ""
{ 
# 963 ""
struct ea _au0__V20 ;

# 963 ""
struct ea _au0__V21 ;

# 947 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badBT:%n%n", (struct ea *)( ( (((struct ea *)(& _au0__V20 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_xname )), ((((struct
# 947 ""
ea *)(& _au0__V20 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V21 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct
# 947 ""
ea *)(& _au0__V21 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
# 949 ""
_au0_this -> _node_base = 97 ;
_au0_this -> _basetype_b_name = _au0_this -> _basetype_b_xname ;
}
_au0_this -> _basetype_b_xname = 0 ;
}
if (((_au0_this -> _node_base == 0 )&& (_au0_n -> _node_base == 123 ))&& ((_au0_n -> _expr__O4.__C4_tp -> _node_base != 119 )|| in_arg_list ))
# 956 ""
{ 
# 957 ""
_au0_this -> _node_base =
# 957 ""
97 ;
_au0_this -> _basetype_b_name = _au0_n ;
}
else 
# 961 ""
_au0_this -> _basetype_b_xname = _au0_n ;
return _au0_this ;
}
;

# 964 ""
TOK type_set (_au0_b )Pbase _au0_b ;

# 964 ""
{ 
# 965 ""
TOK _au1_t ;

# 965 ""
_au1_t = 0 ;
if (_au0_b -> _basetype_b_long )_au1_t = 22 ;
else if (_au0_b -> _basetype_b_short )_au1_t = 29 ;
else if (_au0_b -> _basetype_b_unsigned )_au1_t = 37 ;
else if (_au0_b -> _basetype_b_inline )_au1_t = 75 ;
else if (_au0_b -> _basetype_b_virtual )_au1_t = 77 ;
else if (_au0_b -> _basetype_b_sto == 76 )_au1_t = 76 ;
return _au1_t ;
}
;

# 974 ""
int declTag = 1 ;
Pbase _basetype_base_adj (_au0_this , _au0_b )
# 434 ""
struct basetype *_au0_this ;

# 975 ""
Pbase _au0_b ;
{ 
# 977 ""
Pname _au1_bn ;

# 984 ""
TOK _au1_t ;

# 977 ""
_au1_bn = _au0_b -> _basetype_b_name ;
switch (_au0_this -> _node_base ){ 
# 979 ""
case 119 : 
# 980 ""
case 121 : 
# 981 ""
{ 
# 1005 ""
struct ea _au0__V22 ;

# 1005 ""
struct ea _au0__V23 ;

# 981 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"NX after%k%n", (struct ea *)( ( (((struct ea *)(& _au0__V22 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _node_base )), ((((struct
# 981 ""
ea *)(& _au0__V22 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V23 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_name )),
# 981 ""
((((struct ea *)(& _au0__V23 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return _au0_this ;
} }
;
if (_au0_this -> _node_base ){ 
# 986 ""
if (_au0_this -> _basetype_b_name )
# 987 ""
{ 
# 1005 ""
struct ea _au0__V24 ;

# 1005 ""
struct ea _au0__V25 ;

# 1005 ""
struct ea _au0__V26 ;

# 1005 ""
struct ea _au0__V27 ;

# 987 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badBT:%k%n%k%n", (struct ea *)( ( (((struct ea *)(& _au0__V24 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _node_base )), ((((struct
# 987 ""
ea *)(& _au0__V24 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V25 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_name )),
# 987 ""
((((struct ea *)(& _au0__V25 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V26 ))-> _ea__O1.__C1_i = ((long )_au0_b ->
# 987 ""
_node_base )), ((((struct ea *)(& _au0__V26 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V27 ))-> _ea__O1.__C1_p = ((char
# 987 ""
*)_au1_bn )), ((((struct ea *)(& _au0__V27 ))))) ) ) ;
} else 
# 989 ""
{ 
# 1005 ""
struct ea _au0__V28 ;

# 1005 ""
struct ea _au0__V29 ;

# 1005 ""
struct ea _au0__V30 ;

# 989 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badBT:%k%k%n", (struct ea *)( ( (((struct ea *)(& _au0__V28 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _node_base )), ((((struct
# 989 ""
ea *)(& _au0__V28 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V29 ))-> _ea__O1.__C1_i = ((long )_au0_b -> _node_base )),
# 989 ""
((((struct ea *)(& _au0__V29 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V30 ))-> _ea__O1.__C1_p = ((char *)_au1_bn )),
# 989 ""
((((struct ea *)(& _au0__V30 ))))) ) , (struct ea *)ea0 ) ;
} }
else if (_au1_t = type_set ( _au0_this ) ){ 
# 992 ""
if (_au0_this -> _basetype_b_name )
# 993 ""
{ 
# 1005 ""
struct ea _au0__V31 ;

# 1005 ""
struct ea _au0__V32 ;

# 1005 ""
struct ea _au0__V33 ;

# 1005 ""
struct ea _au0__V34 ;

# 993 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badBT:%k%n%k%n", (struct ea *)( ( (((struct ea *)(& _au0__V31 ))-> _ea__O1.__C1_i = ((long )_au1_t )), ((((struct ea *)(&
# 993 ""
_au0__V31 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V32 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_name )), ((((struct
# 993 ""
ea *)(& _au0__V32 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V33 ))-> _ea__O1.__C1_i = ((long )_au0_b -> _node_base )),
# 993 ""
((((struct ea *)(& _au0__V33 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V34 ))-> _ea__O1.__C1_p = ((char *)_au1_bn )),
# 993 ""
((((struct ea *)(& _au0__V34 ))))) ) ) ;
} else { 
# 995 ""
if (declTag ++ ){ 
# 1005 ""
struct ea _au0__V35 ;

# 1005 ""
struct ea _au0__V36 ;

# 1005 ""
struct ea _au0__V37 ;

# 995 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badBT:%k%k%n", (struct ea *)( ( (((struct ea *)(& _au0__V35 ))-> _ea__O1.__C1_i = ((long )_au1_t )), ((((struct ea *)(&
# 995 ""
_au0__V35 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V36 ))-> _ea__O1.__C1_i = ((long )_au0_b -> _node_base )), ((((struct
# 995 ""
ea *)(& _au0__V36 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V37 ))-> _ea__O1.__C1_p = ((char *)_au1_bn )), ((((struct
# 995 ""
ea *)(& _au0__V37 ))))) ) , (struct ea *)ea0 ) ;
} _au0_this -> _node_base = _au0_b -> _node_base ;

# 996 ""
_au0_this -> _basetype_b_name = _au1_bn ;
}
}
else { 
# 1000 ""
_au0_this -> _node_base = _au0_b -> _node_base ;
_au0_this -> _basetype_b_name = _au1_bn ;
_au0_this -> _basetype_b_table = _au0_b -> _basetype_b_table ;
}
return _au0_this ;
}
;

# 1006 ""
Pbase _basetype_check (_au0_this , _au0_n )
# 434 ""
struct basetype *_au0_this ;

# 1006 ""
Pname _au0_n ;
{ 
# 1036 ""
int _au1_defa ;

# 1008 ""
_au0_this -> _basetype_b_inline = 0 ;
_au0_this -> _basetype_b_virtual = 0 ;
if (_au0_this -> _basetype_b_xname && (_au0_n -> _expr__O4.__C4_tp || _au0_n -> _expr__O5.__C5_string )){ 
# 1011 ""
if (_au0_this -> _node_base )
# 1012 ""
{ 
# 1130 ""
struct ea _au0__V38 ;

# 1130 ""
struct ea _au0__V39 ;

# 1012 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badBT:%k%n", (struct ea *)( ( (((struct ea *)(& _au0__V38 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _node_base )), ((((struct
# 1012 ""
ea *)(& _au0__V38 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V39 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_xname )),
# 1012 ""
((((struct ea *)(& _au0__V39 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
# 1014 ""
_au0_this -> _node_base = 97 ;
_au0_this -> _basetype_b_name = _au0_this -> _basetype_b_xname ;
}
_au0_this -> _basetype_b_xname = 0 ;
}
if (_au0_this -> _basetype_b_xname ){ 
# 1020 ""
if (_au0_n -> _expr__O5.__C5_string )
# 1021 ""
{ 
# 1130 ""
struct ea _au0__V40 ;

# 1130 ""
struct ea _au0__V41 ;

# 1021 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"twoNs inD:%n%n", (struct ea *)( ( (((struct ea *)(& _au0__V40 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_xname )), ((((struct
# 1021 ""
ea *)(& _au0__V40 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V41 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct
# 1021 ""
ea *)(& _au0__V41 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
# 1023 ""
_au0_n -> _expr__O5.__C5_string = _au0_this -> _basetype_b_xname -> _expr__O5.__C5_string ;
_name_hide ( _au0_this -> _basetype_b_xname ) ;
}
_au0_this -> _basetype_b_xname = 0 ;
}
if (((((ccl == 0 )&& _au0_n )&& (_au0_n -> _name_n_oper == 123 ))&& (_au0_n -> _name__O8.__C8_n_qualifier == 0 ))&& _au0_n -> _expr__O5.__C5_string )
# 1032 ""
{ 
# 1033 ""
Pname _au2_nx ;

# 1033 ""
_au2_nx = _table_look ( ktbl , _au0_n -> _expr__O5.__C5_string , (unsigned char )0 ) ;
if (_au2_nx )_name_hide ( _au2_nx ) ;
}
_au1_defa = 0 ;
switch (_au0_this -> _node_base ){ 
# 1038 ""
case 0 : 
# 1039 ""
_au1_defa = 1 ;
_au0_this -> _node_base = 21 ;
break ;
case 121 : 
# 1043 ""
case 119 : 
# 1044 ""
if (_au0_this -> _basetype_b_name -> _node_base == 123 ){ 
# 1130 ""
struct ea _au0__V42 ;

# 1130 ""
struct ea _au0__V43 ;

# 1044 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"TN%n inCO %p", (struct ea *)( ( (((struct ea *)(& _au0__V42 ))-> _ea__O1.__C1_p = ((char *)_au0_this ->
# 1044 ""
_basetype_b_name )), ((((struct ea *)(& _au0__V42 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V43 ))-> _ea__O1.__C1_p = ((char
# 1044 ""
*)_au0_this )), ((((struct ea *)(& _au0__V43 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
if (_au0_this -> _basetype_b_long || _au0_this -> _basetype_b_short ){ 
# 1047 ""
TOK _au2_sl ;

# 1047 ""
_au2_sl = (_au0_this -> _basetype_b_short ? 29 : 22 );
if (_au0_this -> _basetype_b_long && _au0_this -> _basetype_b_short ){ 
# 1130 ""
struct ea _au0__V44 ;

# 1130 ""
struct ea _au0__V45 ;

# 1048 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badBT:long short%k%n", (struct ea *)( ( (((struct ea *)(& _au0__V44 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _node_base )), ((((struct
# 1048 ""
ea *)(& _au0__V44 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V45 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct
# 1048 ""
ea *)(& _au0__V45 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_this -> _node_base != 21 )
# 1050 ""
{ 
# 1130 ""
struct ea _au0__V46 ;

# 1130 ""
struct ea _au0__V47 ;

# 1130 ""
struct ea _au0__V48 ;

# 1050 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badBT:%k%k%n", (struct ea *)( ( (((struct ea *)(& _au0__V46 ))-> _ea__O1.__C1_i = ((long )_au2_sl )), ((((struct ea *)(&
# 1050 ""
_au0__V46 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V47 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _node_base )), ((((struct
# 1050 ""
ea *)(& _au0__V47 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V48 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct
# 1050 ""
ea *)(& _au0__V48 ))))) ) , (struct ea *)ea0 ) ;
} else 
# 1052 ""
_au0_this -> _node_base = _au2_sl ;
_au0_this -> _basetype_b_short = (_au0_this -> _basetype_b_long = 0 );
}
if (_au0_this -> _basetype_b_typedef && _au0_this -> _basetype_b_sto ){ 
# 1130 ""
struct ea _au0__V49 ;

# 1130 ""
struct ea _au0__V50 ;

# 1055 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badBT:Tdef%k%n", (struct ea *)( ( (((struct ea *)(& _au0__V49 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _basetype_b_sto )), ((((struct
# 1055 ""
ea *)(& _au0__V49 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V50 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct
# 1055 ""
ea *)(& _au0__V50 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au0_this -> _basetype_b_typedef = (_au0_this -> _basetype_b_sto = 0 );
if (_au0_this -> _basetype__O3.__C3_b_linkage ){ 
# 1058 ""
if (1 <= bl_level )error ( (char *)"local linkage directive") ;
}
if (Pfctvec_type == 0 )return _au0_this ;
if (_au0_this -> _basetype_b_const ){ 
# 1062 ""
if (_au0_this -> _basetype_b_unsigned ){ 
# 1063 ""
switch (_au0_this -> _node_base ){ 
# 1064 ""
default : 
# 1065 ""
{ 
# 1130 ""
struct ea _au0__V51 ;
# 1130 ""
struct ea _au0__V52 ;

# 1065 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badBT: unsigned const %k%n", (struct ea *)( ( (((struct ea *)(& _au0__V51 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _node_base )), ((((struct
# 1065 ""
ea *)(& _au0__V51 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V52 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct
# 1065 ""
ea *)(& _au0__V52 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _basetype_b_unsigned = 0 ;
case 22 : 
# 1068 ""
case 29 : 
# 1069 ""
case 21 : 
# 1070 ""
case 5 : 
# 1071 ""
return _au0_this ;
} }
}
return _au0_this ;
}
else if (_au0_this -> _basetype_b_unsigned ){ 
# 1077 ""
switch (_au0_this -> _node_base ){ 
# 1078 ""
case 22 : 
# 1079 ""
_delete ( (char *)_au0_this ) ;
return ulong_type ;
case 29 : 
# 1082 ""
_delete ( (char *)_au0_this ) ;
return ushort_type ;
case 21 : 
# 1085 ""
_delete ( (char *)_au0_this ) ;
return uint_type ;
case 5 : 
# 1088 ""
_delete ( (char *)_au0_this ) ;
return uchar_type ;
default : 
# 1091 ""
{ 
# 1130 ""
struct ea _au0__V53 ;

# 1130 ""
struct ea _au0__V54 ;

# 1091 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badBT: unsigned%k%n", (struct ea *)( ( (((struct ea *)(& _au0__V53 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _node_base )), ((((struct
# 1091 ""
ea *)(& _au0__V53 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V54 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct
# 1091 ""
ea *)(& _au0__V54 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _basetype_b_unsigned = 0 ;
return _au0_this ;
} }
}
else { 
# 1097 ""
switch (_au0_this -> _node_base ){ 
# 1098 ""
case 22 : 
# 1099 ""
_delete ( (char *)_au0_this ) ;
return long_type ;
case 29 : 
# 1102 ""
_delete ( (char *)_au0_this ) ;
return short_type ;
case 21 : 
# 1105 ""
if ((_au0_this == int_type )|| (_au0_this == defa_type ))return _au0_this ;
_delete ( (char *)_au0_this ) ;
if (_au1_defa )return defa_type ;
return int_type ;
case 5 : 
# 1110 ""
_delete ( (char *)_au0_this ) ;
return char_type ;
case 38 : 
# 1113 ""
_delete ( (char *)_au0_this ) ;
return void_type ;
case 97 : 
# 1116 ""
if (_au0_this -> _basetype_b_name -> _name__O8.__C8_n_qualifier ){ 
# 1117 ""
Pbase _au4_rv ;

# 1117 ""
_au4_rv = (((struct basetype *)_au0_this -> _basetype_b_name -> _name__O8.__C8_n_qualifier ));
_delete ( (char *)_au0_this ) ;
return _au4_rv ;
}
else { 
# 1122 ""
_au0_this -> _node_permanent = 1 ;
_au0_this -> _basetype_b_name -> _name__O8.__C8_n_qualifier = (((struct name *)_au0_this ));
return _au0_this ;
}
default : 
# 1127 ""
return _au0_this ;
}
}
}
;

# 1131 ""
Pname _basetype_aggr (_au0_this )
# 434 ""
struct basetype *_au0_this ;

# 1132 ""
{ 
# 1133 ""
if (_au0_this -> _basetype_b_xname ){ 
# 1134 ""
if (_au0_this -> _node_base ){ 
# 1135 ""
Pname _au3_n ;

# 1135 ""
_au3_n = (struct name *)_name__ctor ( (struct name *)0 , _au0_this -> _basetype_b_xname -> _expr__O5.__C5_string ) ;
_name_hide ( _au0_this -> _basetype_b_xname ) ;
_au0_this -> _basetype_b_xname = 0 ;
return _name_normalize ( _au3_n , _au0_this , (struct block *)0 , (unsigned char )0 ) ;
}
else { 
# 1141 ""
_au0_this -> _node_base = 97 ;
_au0_this -> _basetype_b_name = _au0_this -> _basetype_b_xname ;
_au0_this -> _basetype_b_xname = 0 ;
}
}
switch (_au0_this -> _node_base ){ 
# 1147 ""
case 119 : 
# 1148 ""
{ Pclass _au3_cl ;
char *_au3_s ;

# 1148 ""
_au3_cl = (((struct classdef *)_au0_this -> _basetype_b_name -> _expr__O4.__C4_tp ));
_au3_s = _au3_cl -> _classdef_string ;
if (_au0_this -> _basetype_b_name -> _node_base == 123 ){ 
# 1213 ""
struct ea _au0__V55 ;

# 1150 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"TN%n inCO", (struct ea *)( ( (((struct ea *)(& _au0__V55 ))-> _ea__O1.__C1_p = ((char *)_au0_this ->
# 1150 ""
_basetype_b_name )), ((((struct ea *)(& _au0__V55 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_this -> _basetype_b_const ){ 
# 1213 ""
struct ea _au0__V56 ;

# 1213 ""
struct ea _au0__V57 ;

# 1151 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"const%k%n", (struct ea *)( ( (((struct ea *)(& _au0__V56 ))-> _ea__O1.__C1_i = ((long )_au3_cl -> _classdef_csu )), ((((struct
# 1151 ""
ea *)(& _au0__V56 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V57 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_name )),
# 1151 ""
((((struct ea *)(& _au0__V57 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au3_cl -> _classdef_c_body == 2 ){ 
# 1153 ""
if ((((_au3_s [0 ])== '_' )&& ((_au3_s [1 ])== '_' ))&& ((_au3_s [2 ])== 'C' ))
# 1155 ""
{ 
# 1156 ""
char *_au5_ss ;
# 1156 ""

# 1157 ""
Pname _au5_obj ;

# 1156 ""
_au5_ss = (((char *)_new ( (long )((sizeof (char ))* 8 )) ));
_au5_obj = (struct name *)_name__ctor ( (struct name *)0 , _au5_ss ) ;
strcpy ( _au5_ss , (char *)_au3_s ) ;
if (_au3_cl -> _classdef_csu == 36 ){ 
# 1160 ""
(_au5_ss [2 ])= 'O' ;
_au3_cl -> _classdef_csu = 167 ;
return _name_normalize ( _au5_obj , _au0_this , (struct block *)0 , (unsigned char )0 ) ;
}
{ 
# 1213 ""
struct ea _au0__V58 ;

# 1164 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"unusable%k ignored", (struct ea *)( ( (((struct ea *)(& _au0__V58 ))-> _ea__O1.__C1_i = ((long )_au3_cl ->
# 1164 ""
_classdef_csu )), ((((struct ea *)(& _au0__V58 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
_au3_cl -> _classdef_c_body = 1 ;
return _au0_this -> _basetype_b_name ;
}
else { 
# 1170 ""
if (_au0_this -> _basetype_b_sto == 18 )goto frr ;
if (ansi_opt )printf ( (char *)"struct %s;\n", _au3_s ) ;
return (struct name *)0 ;
}
}
case 121 : 
# 1176 ""
{ Penum _au3_en ;

# 1176 ""
_au3_en = (((struct enumdef *)_au0_this -> _basetype_b_name -> _expr__O4.__C4_tp ));
if (_au0_this -> _basetype_b_name -> _node_base == 123 ){ 
# 1213 ""
struct ea _au0__V59 ;

# 1177 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"TN%n in enumO", (struct ea *)( ( (((struct ea *)(& _au0__V59 ))-> _ea__O1.__C1_p = ((char *)_au0_this ->
# 1177 ""
_basetype_b_name )), ((((struct ea *)(& _au0__V59 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_this -> _basetype_b_const ){ 
# 1213 ""
struct ea _au0__V60 ;

# 1178 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"const enum%n", (struct ea *)( ( (((struct ea *)(& _au0__V60 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_name )), ((((struct
# 1178 ""
ea *)(& _au0__V60 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au3_en -> _enumdef_e_body == 2 ){ 
# 1180 ""
_au3_en -> _enumdef_e_body = 1 ;
return _au0_this -> _basetype_b_name ;
}
else { 
# 1184 ""
{ 
# 1213 ""
struct ea _au0__V61 ;

# 1184 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"forward declaration of enum%n", (struct ea *)( ( (((struct ea *)(& _au0__V61 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _basetype_b_name )), ((((struct
# 1184 ""
ea *)(& _au0__V61 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au3_en -> _enumdef_e_type = int_type ;
} }
return (struct name *)0 ;
}
case 0 : 
# 1190 ""
{ Pname _au3_n ;

# 1190 ""
_au3_n = (struct name *)_name__ctor ( (struct name *)0 , make_name ( (unsigned char )'D' ) ) ;
_au3_n -> _expr__O4.__C4_tp = (struct type *)defa_type ;
error ( (char *)"NX inDL") ;
return _au3_n ;
}
default : 
# 1196 ""
if (_au0_this -> _basetype_b_typedef )errorFI_PC__ ( (int )'w' , (char *)"illegalTdef ignored") ;
if ((_au0_this -> _basetype_b_sto == 18 )&& _au0_this -> _basetype_b_name ){ 
# 1198 ""
frr :
# 1199 ""
{ Pname _au3_fr ;

# 1199 ""
_au3_fr = _table_look ( ktbl , _au0_this -> _basetype_b_name -> _expr__O5.__C5_string , (unsigned char )0 ) ;
if (_au3_fr == 0 ){ 
# 1213 ""
struct ea _au0__V62 ;

# 1200 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"cannot find friend%n", (struct ea *)( ( (((struct ea *)(& _au0__V62 ))-> _ea__O1.__C1_p = ((char *)_au0_this ->
# 1200 ""
_basetype_b_name )), ((((struct ea *)(& _au0__V62 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} { Pname _au3_n ;

# 1201 ""
_au3_n = (struct name *)_name__ctor ( (struct name *)0 , _au0_this -> _basetype_b_name -> _expr__O5.__C5_string ) ;
_au3_n -> _name_n_sto = 18 ;
_au3_n -> _expr__O4.__C4_tp = _au3_fr -> _expr__O4.__C4_tp ;
return _au3_n ;
}
}
}
else 
# 1206 ""
{ 
# 1207 ""
Pname _au3_n ;

# 1207 ""
_au3_n = (struct name *)_name__ctor ( (struct name *)0 , make_name ( (unsigned char )'D' ) ) ;
_au3_n -> _expr__O4.__C4_tp = (struct type *)_au0_this ;
errorFI_PC__ ( (int )'w' , (char *)"NX inDL") ;
return _au3_n ;
}
}
}
;

# 1214 ""
extern char local_restore ();
extern Plist local_blk ;
char local_name ()
# 1217 ""
{ 
# 1218 ""
Plist _au1_l ;

# 1218 ""
for(_au1_l = local_blk ;_au1_l ;_au1_l = _au1_l -> _name_list_l ) { 
# 1219 ""
Pname _au2_n ;

# 1222 ""
Pname _au2_bn ;

# 1224 ""
Pclass _au2_cl ;

# 1219 ""
_au2_n = _au1_l -> _name_list_f ;
if (_au2_n -> _expr__O4.__C4_tp == 0 )errorFI_PC__ ( (int )'i' , (char *)"no tp yet: #0 local_name") ;
if ((((struct basetype *)_au2_n -> _expr__O4.__C4_tp ))-> _basetype_b_name == 0 )errorFI_PC__ ( (int )'i' , (char *)"no tp yet: #1 local_name") ;
_au2_bn = (((struct basetype *)_au2_n -> _expr__O4.__C4_tp ))-> _basetype_b_name ;
if (_au2_bn -> _expr__O4.__C4_tp == 0 )errorFI_PC__ ( (int )'i' , (char *)"no tp yet#2: local_name") ;
_au2_cl = (((struct classdef *)_au2_bn -> _expr__O4.__C4_tp ));
_au2_cl -> _classdef_lcl = make_name ( (unsigned char )'L' ) ;
}
}
;

# 1228 ""
extern char local_restore ()
# 1229 ""
{ 
# 1230 ""
Plist _au1_l ;

# 1230 ""
for(_au1_l = local_tn ;_au1_l ;_au1_l = _au1_l -> _name_list_l ) { 
# 1231 ""
Pname _au2_n ;

# 1231 ""
_au2_n = _au1_l -> _name_list_f ;
_au2_n -> _node_n_key = ((_au2_n -> _name_lex_level == 0 )? 0: ((_au2_n -> _name_lex_level && (_au2_n -> _name_lex_level <= bl_level ))? 183 : 159 ));
}
}
;

# 1235 ""
char local_hide (_au0_n )Pname _au0_n ;
{ 
# 1236 ""
struct name_list *_au0__Xthis__ctor_name_list ;

# 1237 ""
if (_au0_n -> _node_base != 123 )return ;
if (_au0_n -> _node_n_key == 0 )
# 1239 ""
{ 
# 1240 ""
local_tn = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long
# 1240 ""
)(sizeof (struct name_list))) ), ( (_au0__Xthis__ctor_name_list -> _name_list_f = _au0_n ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = local_tn ), ((_au0__Xthis__ctor_name_list ))) ) )
# 1240 ""
) ;
_au0_n -> _node_n_key = 159 ;
}
}
;

# 1244 ""
extern int defer_check ;
int defer_check = 0 ;

# 1245 ""
extern Ptype in_typedef ;
extern Pname in_tag ;
extern Pname statStat ;
Pname statStat = 0 ;

# 1248 ""
char _name_hide (_au0_this )
# 641 ""
struct name *_au0_this ;

# 1249 ""
{ 
# 1249 ""
struct name_list *_au0__Xthis__ctor_name_list ;

# 1250 ""
if (_au0_this -> _node_base != 123 )return ;
if (_au0_this -> _node_n_key == 0 ){ 
# 1252 ""
if ((_au0_this -> _name_lex_level == bl_level )&& (in_arg_list == 0 )){ 
# 1253 ""
if (_au0_this -> _expr__O4.__C4_tp -> _node_base !=
# 1253 ""
119 ){ 
# 1254 ""
if (! in_typedef )
# 1255 ""
{ 
# 1281 ""
struct ea _au0__V63 ;

# 1255 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%nredefined: typedef and identifier", (struct ea *)( ( (((struct ea *)(& _au0__V63 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1255 ""
_au0__V63 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if ((in_typedef -> _node_base && (_au0_this -> _expr__O4.__C4_tp -> _node_base != type_set ( ((struct basetype *)in_typedef )) ))&& _type_check ( in_typedef ,
# 1256 ""
_au0_this -> _expr__O4.__C4_tp , (unsigned char )0 ) )
# 1258 ""
{ 
# 1259 ""
if (defer_check == 0 )
# 1260 ""
{ 
# 1281 ""
struct ea _au0__V64 ;

# 1281 ""
struct ea _au0__V65 ;

# 1281 ""
struct ea _au0__V66 ;

# 1260 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%nredefined: previous: %t now: %t", (struct ea *)( ( (((struct ea *)(& _au0__V64 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1260 ""
_au0__V64 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V65 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O4.__C4_tp )), ((((struct
# 1260 ""
ea *)(& _au0__V65 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V66 ))-> _ea__O1.__C1_p = ((char *)in_typedef )), ((((struct
# 1260 ""
ea *)(& _au0__V66 ))))) ) , (struct ea *)ea0 ) ;
} }
}
else { 
# 1264 ""
if (((in_typedef && in_typedef -> _node_base )&& _type_check ( in_typedef , _au0_this -> _expr__O4.__C4_tp , (unsigned char )0 )
# 1264 ""
)&& (defer_check == 0 ))
# 1267 ""
{ 
# 1268 ""
{ 
# 1281 ""
struct ea _au0__V67 ;

# 1281 ""
struct ea _au0__V68 ;

# 1281 ""
struct ea _au0__V69 ;

# 1268 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%nredefined: previous: %t now: %t", (struct ea *)( ( (((struct ea *)(& _au0__V67 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1268 ""
_au0__V67 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V68 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O4.__C4_tp )), ((((struct
# 1268 ""
ea *)(& _au0__V68 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V69 ))-> _ea__O1.__C1_p = ((char *)in_typedef )), ((((struct
# 1268 ""
ea *)(& _au0__V69 ))))) ) , (struct ea *)ea0 ) ;
} }
else { 
# 1271 ""
Pname _au5_nn ;
Pclass _au5_cl ;

# 1271 ""
_au5_nn = (((struct basetype *)_au0_this -> _expr__O4.__C4_tp ))-> _basetype_b_name ;
_au5_cl = (((struct classdef *)_au5_nn -> _expr__O4.__C4_tp ));
if (( _au5_cl -> _classdef_c_ctor ) )
# 1274 ""
{ 
# 1281 ""
struct ea _au0__V70 ;

# 1274 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%nredefined: both aCN with constructor and an identifier", (struct ea *)( ( (((struct ea *)(& _au0__V70 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1274 ""
_au0__V70 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
}
modified_tn = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list))) ),
# 1278 ""
( (_au0__Xthis__ctor_name_list -> _name_list_f = _au0_this ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = modified_tn ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
_au0_this -> _node_n_key = 159 ;
}
}
;

# 1282 ""
Pname Ntncheck ;
extern char set_scope (_au0_tn )Pname _au0_tn ;
{ 
# 1285 ""
Pbase _au1_b ;

# 1287 ""
Pclass _au1_cl ;

# 1301 ""
Plist _au1_l ;

# 1285 ""
_au1_b = (((struct basetype *)_au0_tn -> _expr__O4.__C4_tp ));
if ((_au1_b -> _basetype_b_name == 0 )|| (_au1_b -> _basetype_b_name -> _expr__O4.__C4_tp -> _node_base != 6 ))return ;
_au1_cl = (((struct classdef *)_au1_b -> _basetype_b_name -> _expr__O4.__C4_tp ));
if ((! Ntncheck )|| strcmp ( (char *)_au0_tn -> _expr__O5.__C5_string , (char *)Ntncheck -> _expr__O5.__C5_string ) ){ 
# 1289 ""
int _au2_i ;
Plist _au2_ll ;
Pname _au2_nn ;

# 1289 ""
_au2_i = 1 ;
_au2_ll = 0 ;
for(_au2_nn = _table_get_mem ( _au1_cl -> _classdef_memtbl , _au2_i ) ;_au2_nn ;_au2_nn = _table_get_mem ( _au1_cl -> _classdef_memtbl , ++ _au2_i ) ) { 
# 1292 ""
if
# 1292 ""
(_au2_nn -> _expr__O4.__C4_tp -> _node_base == 6 )continue ;
if (_au2_nn -> _expr__O4.__C4_tp -> _node_base == 13 )continue ;
if (_au2_nn -> _node_base == 123 )continue ;
{ Pname _au3_n ;

# 1296 ""
struct name_list *_au0__Xthis__ctor_name_list ;

# 1295 ""
_au3_n = _table_look ( ktbl , _au2_nn -> _expr__O5.__C5_string , (unsigned char )0 ) ;
if (_au3_n )_au2_ll = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list))) ),
# 1296 ""
( (_au0__Xthis__ctor_name_list -> _name_list_f = _au3_n ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = _au2_ll ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
}
}

# 1298 ""
if (_au2_ll )_au1_cl -> _classdef_tn_list = _au2_ll ;
Ntncheck = _au0_tn ;
}
for(_au1_l = _au1_cl -> _classdef_tn_list ;_au1_l ;_au1_l = _au1_l -> _name_list_l ) { 
# 1302 ""
Pname _au2_n ;

# 1303 ""
struct name_list *_au0__Xthis__ctor_name_list ;

# 1302 ""
_au2_n = _au1_l -> _name_list_f ;
_au2_n -> _node_n_key = (_au2_n -> _name_lex_level ? 0: 159 );
modified_tn = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list))) ), (
# 1304 ""
(_au0__Xthis__ctor_name_list -> _name_list_f = _au2_n ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = modified_tn ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
}
}
;

# 1307 ""
extern char restore ()
# 1308 ""
{ 
# 1309 ""
Plist _au1_l ;

# 1309 ""
for(_au1_l = modified_tn ;_au1_l ;_au1_l = _au1_l -> _name_list_l ) { 
# 1310 ""
Pname _au2_n ;

# 1310 ""
_au2_n = _au1_l -> _name_list_f ;
_au2_n -> _node_n_key = (((_au2_n -> _name_lex_level == 0 )|| (_au2_n -> _name_lex_level && (_au2_n -> _name_lex_level <= bl_level )))? 0: 159 );
if ((_au2_n -> _name_lex_level == 0 )&& ((_au2_n -> _expr__O4.__C4_tp -> _node_base == 119 )|| (_au2_n -> _expr__O4.__C4_tp -> _node_base == 121 )))
# 1313 ""
{ 
# 1314 ""
Pname _au3_nn ;

# 1314 ""
_au3_nn = _table_look ( gtbl , _au2_n -> _expr__O5.__C5_string , (unsigned char )0 ) ;
if (_au3_nn )_au2_n -> _node_n_key = 159 ;
}
}
}
;

# 1319 ""
extern Pbase start_cl (_au0_t , _au0_c , _au0_b )TOK _au0_t ;

# 1319 ""
Pname _au0_c ;

# 1319 ""
Pbcl _au0_b ;
{ 
# 1321 ""
int _au1_mk_local ;

# 1331 ""
Pclass _au1_tc ;

# 1338 ""
Pname _au1_n ;

# 1341 ""
extern Plist local_blk ;

# 1341 ""
extern Plist local_class ;

# 1347 ""
Pbase _au1_bt ;

# 1352 ""
Pclass _au1_occl ;

# 1353 ""
struct name_list *_au0__Xthis__ctor_name_list ;

# 1321 ""
_au1_mk_local = 0 ;
if (_au0_c == 0 )
# 1323 ""
{ 
# 1324 ""
extern int in_class_decl ;
_au0_c = (struct name *)_name__ctor ( (struct name *)0 , make_name ( (unsigned char )'C' ) ) ;
_au0_c -> _name_lex_level -= (in_class_decl + 1 );
if (in_typedef && _au0_c -> _name_lex_level )
# 1328 ""
_au1_mk_local = 1 ;
else _au0_c -> _name_lex_level = 0 ;
}
for(_au1_tc = ccl ;_au1_tc ;_au1_tc = _au1_tc -> _classdef_in_class ) 
# 1332 ""
if ((_au1_tc -> _classdef_lex_level == _au0_c -> _name_lex_level )&& (strcmp ( (char *)_au1_tc -> _classdef_string , (char
# 1332 ""
*)_au0_c -> _expr__O5.__C5_string ) == 0 ))
# 1333 ""
{ 
# 1334 ""
{ 
# 1388 ""
struct ea _au0__V71 ;

# 1334 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"C %s redefined", (struct ea *)( ( (((struct ea *)(& _au0__V71 ))-> _ea__O1.__C1_p = ((char *)_au0_c -> _expr__O5.__C5_string )), ((((struct
# 1334 ""
ea *)(& _au0__V71 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_c -> _expr__O4.__C4_tp = (struct type *)any_type ;
return (((struct basetype *)any_type ));
} }
_au1_n = _name_tname ( _au0_c , _au0_t ) ;
if (_au1_mk_local ){ 
# 1340 ""
_au1_n -> _node_n_key = 183 ;
;

# 1341 ""
;
local_class = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list))) ), (
# 1342 ""
(_au0__Xthis__ctor_name_list -> _name_list_f = _au1_n ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = local_class ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
local_blk = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list))) ), (
# 1343 ""
(_au0__Xthis__ctor_name_list -> _name_list_f = _au1_n ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = local_blk ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
modified_tn = modified_tn -> _name_list_l ;
}
_au1_n -> _name_where = curloc ;
_au1_bt = (((struct basetype *)_au1_n -> _expr__O4.__C4_tp ));
if (_au1_bt -> _node_base != 119 ){ 
# 1349 ""
{ 
# 1388 ""
struct ea _au0__V72 ;

# 1388 ""
struct ea _au0__V73 ;

# 1349 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"twoDs of%n:%t andC", (struct ea *)( ( (((struct ea *)(& _au0__V72 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1349 ""
_au0__V72 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V73 ))-> _ea__O1.__C1_p = ((char *)_au1_bt )), ((((struct ea *)(&
# 1349 ""
_au0__V73 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
errorFI_PC__ ( (int )'i' , (char *)"can't recover from previous errors") ;
} }
_au1_occl = ccl ;
ccl = (((struct classdef *)_au1_bt -> _basetype_b_name -> _expr__O4.__C4_tp ));
if (ccl -> _type_defined )ccl -> _type_defined |= 010 ;
ccl -> _type_defined |= 04 ;
if (ccl -> _classdef_in_class = _au1_occl ){ 
# 1357 ""
_au1_occl -> _classdef_tn_list = modified_tn ;
modified_tn = 0 ;
}
Ntncheck = 0 ;
ccl -> _classdef_string = _au1_n -> _expr__O5.__C5_string ;
ccl -> _classdef_csu = _au0_t ;
if (_au0_b ){ 
# 1364 ""
{ Pbcl _au2_bx ;

# 1364 ""
Pbcl _au2_bb ;

# 1364 ""
Pbcl _au2_l ;

# 1364 ""
_au2_bb = _au0_b ;

# 1364 ""
_au2_l = 0 ;

# 1364 ""
for(;_au2_bb ;_au2_bb = _au2_bx ) { 
# 1365 ""
_au2_bx = _au2_bb -> _basecl_next ;
_au2_bb -> _basecl_next = 0 ;
if (_au2_l == 0 )
# 1368 ""
_au2_l = _au2_bb ;
else { 
# 1370 ""
{ Pbcl _au4_ll ;

# 1370 ""
_au4_ll = _au2_l ;

# 1370 ""
for(;;) { 
# 1371 ""
if (_au2_bb -> _basecl_bclass && (_au4_ll -> _basecl_bclass == _au2_bb -> _basecl_bclass )){ 
# 1372 ""
{ 
# 1388 ""
struct ea _au0__V74 ;

# 1388 ""
struct ea _au0__V75 ;

# 1372 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%s has %s asB twice", (struct ea *)( ( (((struct ea *)(& _au0__V74 ))-> _ea__O1.__C1_p = ((char *)ccl -> _classdef_string )), ((((struct
# 1372 ""
ea *)(& _au0__V74 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V75 ))-> _ea__O1.__C1_p = ((char *)_au2_bb -> _basecl_bclass ->
# 1372 ""
_classdef_string )), ((((struct ea *)(& _au0__V75 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
} }
if (_au4_ll -> _basecl_next )
# 1376 ""
_au4_ll = _au4_ll -> _basecl_next ;
else { 
# 1378 ""
_au2_bb -> _basecl_next = _au2_l ;
_au2_l = _au2_bb ;
break ;
}
}
}
}
}

# 1385 ""
ccl -> _classdef_baselist = _au2_l ;
}
}

# 1387 ""
return _au1_bt ;
}
;

# 1389 ""
extern char end_cl ()
# 1390 ""
{ 
# 1391 ""
Pclass _au1_occl ;
Plist _au1_ol ;

# 1391 ""
_au1_occl = ccl -> _classdef_in_class ;
_au1_ol = (_au1_occl ? _au1_occl -> _classdef_tn_list : (((struct name_list *)0 )));
ccl -> _classdef_c_body = 2 ;
if (modified_tn ){ 
# 1395 ""
Plist _au2_local ;
Plist _au2_l ;

# 1396 ""
Plist _au2_nl ;

# 1395 ""
_au2_local = 0 ;
{ _au2_l = modified_tn ;

# 1396 ""
_au2_nl = 0 ;
for(;_au2_l ;_au2_l = _au2_nl ) 
# 1396 ""
{ 
# 1397 ""
_au2_nl = _au2_l -> _name_list_l ;
{ Pname _au3_n ;

# 1398 ""
_au3_n = _au2_l -> _name_list_f ;
if (_table_look ( ktbl , _au3_n -> _expr__O5.__C5_string , (unsigned char )0 ) ){ 
# 1400 ""
_au2_l -> _name_list_l = _au1_ol ;
_au1_ol = _au2_l ;
}
else { 
# 1404 ""
_au2_l -> _name_list_l = _au2_local ;
_au2_local = _au2_l ;
}
}
}
} 
# 1408 ""
if (ccl -> _classdef_tn_list = (modified_tn = _au2_local ))restore ( ) ;
}
modified_tn = _au1_ol ;
ccl = _au1_occl ;
}
;

# 1413 ""
extern int in_class_decl ;
extern Pbase end_enum (_au0_n , _au0_b )Pname _au0_n ;

# 1414 ""
Pname _au0_b ;
{ 
# 1418 ""
Pbase _au1_bt ;

# 1423 ""
Penum _au1_en ;

# 1416 ""
if (_au0_n == 0 )_au0_n = (struct name *)_name__ctor ( (struct name *)0 , make_name ( (unsigned char )'E' ) ) ;
_au0_n = _name_tname ( _au0_n , (unsigned char )13 ) ;
_au1_bt = (((struct basetype *)_au0_n -> _expr__O4.__C4_tp ));
if (_au1_bt -> _node_base != 121 ){ 
# 1420 ""
{ 
# 1433 ""
struct ea _au0__V76 ;

# 1433 ""
struct ea _au0__V77 ;

# 1420 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"twoDs of%n:%t and enum", (struct ea *)( ( (((struct ea *)(& _au0__V76 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 1420 ""
_au0__V76 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V77 ))-> _ea__O1.__C1_p = ((char *)_au1_bt )), ((((struct ea *)(&
# 1420 ""
_au0__V77 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
errorFI_PC__ ( (int )'i' , (char *)"can't recover from previous errors") ;
} }
_au1_en = (((struct enumdef *)_au1_bt -> _basetype_b_name -> _expr__O4.__C4_tp ));
_au1_en -> _enumdef_e_body = 2 ;
_au1_en -> _enumdef_mem = name_unlist ( ((struct nlist *)_au0_b )) ;
if (_au1_en -> _type_defined ){ 
# 1427 ""
if (in_class_decl )
# 1428 ""
{ 
# 1433 ""
struct ea _au0__V78 ;

# 1428 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%nredefined, enum tag not local to class", (struct ea *)( ( (((struct ea *)(& _au0__V78 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 1428 ""
_au0__V78 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_en -> _type_defined |= 010 ;
}
_au1_en -> _type_defined |= 04 ;
return _au1_bt ;
}
;

# 1434 ""
Pname _name_tdef (_au0_this )
# 641 ""
struct name *_au0_this ;

# 1435 ""
{ 
# 1436 ""
int _au1_anon_cl ;

# 1442 ""
Pname _au1_n ;

# 1443 ""
struct name_list *_au0__Xthis__ctor_name_list ;

# 1436 ""
_au1_anon_cl = 0 ;
if (_au0_this -> _name__O8.__C8_n_qualifier ){ 
# 1438 ""
{ 
# 1478 ""
struct ea _au0__V79 ;

# 1438 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"QdN in typedef", (struct ea *)( ( (((struct ea *)(& _au0__V79 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1438 ""
_au0__V79 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _name__O8.__C8_n_qualifier = 0 ;
} }
_au0_this -> _name_lex_level = (bl_level - in_class_decl );
_au1_n = _table_insert ( ktbl , _au0_this , (unsigned char )0 ) ;
if (_au0_this -> _expr__O4.__C4_tp == 0 ){ 
# 1478 ""
struct ea _au0__V80 ;

# 1443 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"Tdef%n tp==0", (struct ea *)( ( (((struct ea *)(& _au0__V80 ))-> _ea__O1.__C1_p = ((char *)_au0_this )),
# 1443 ""
((((struct ea *)(& _au0__V80 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_n -> _node_base = (_au0_this -> _node_base = 123 );
_au1_n -> _node_permanent = 1 ;
_au0_this -> _expr__O4.__C4_tp -> _node_permanent = 1 ;
if ((_au0_this -> _expr__O4.__C4_tp -> _node_base == 119 )|| (_au0_this -> _expr__O4.__C4_tp -> _node_base == 121 ))
# 1448 ""
{ 
# 1449 ""
Pname _au2_b ;

# 1449 ""
_au2_b = (((struct basetype *)_au0_this -> _expr__O4.__C4_tp ))-> _basetype_b_name ;
if (((_au2_b -> _expr__O5.__C5_string [0 ])== '_' )&& ((_au2_b -> _expr__O5.__C5_string [1 ])== '_' ))
# 1451 ""
switch (_au0_this -> _expr__O4.__C4_tp -> _node_base ){ 
# 1452 ""
case 119 : { 
# 1453 ""
if
# 1453 ""
((_au2_b -> _expr__O5.__C5_string [2 ])== 'C' ){ 
# 1454 ""
Pclass _au5_cl ;

# 1454 ""
_au5_cl = (((struct classdef *)_au2_b -> _expr__O4.__C4_tp ));
_au2_b -> _expr__O5.__C5_string = _au1_n -> _expr__O5.__C5_string ;
_au5_cl -> _classdef_string = _au1_n -> _expr__O5.__C5_string ;
_au5_cl -> _classdef_strlen = strlen ( (char *)_au5_cl -> _classdef_string ) ;
if (_au0_this -> _name_lex_level ){ 
# 1459 ""
_au1_anon_cl = 1 ;
_au1_n -> _node_n_key = 183 ;
}
}
break ;
}
case 121 : { 
# 1466 ""
if ((_au2_b -> _expr__O5.__C5_string [2 ])== 'E' ){ 
# 1467 ""
Penum _au5_en ;

# 1467 ""
_au5_en = (((struct enumdef *)_au2_b -> _expr__O4.__C4_tp ));
_au2_b -> _expr__O5.__C5_string = _au1_n -> _expr__O5.__C5_string ;
_au5_en -> _enumdef_string = _au1_n -> _expr__O5.__C5_string ;
_au5_en -> _enumdef_strlen = strlen ( (char *)_au5_en -> _enumdef_string ) ;
}
}
}
}
if (_au1_anon_cl == 0 )
# 1476 ""
modified_tn = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list)))
# 1476 ""
), ( (_au0__Xthis__ctor_name_list -> _name_list_f = _au1_n ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = modified_tn ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
# 1476 ""

# 1477 ""
return _au1_n ;
}
;

# 1479 ""
Pname _name_tname (_au0_this , _au0_csu )
# 641 ""
struct name *_au0_this ;

# 1479 ""
TOK _au0_csu ;
{ 
# 1481 ""
switch (_au0_this -> _node_base ){ 
# 1482 ""
case 123 : 
# 1483 ""
return _au0_this ;
case 85 : 
# 1485 ""
{ Pname _au3_tn ;
Pname _au3_on ;

# 1487 ""
struct name_list *_au0__Xthis__ctor_name_list ;

# 1487 ""
struct enumdef *_au0__Xthis__ctor_enumdef ;

# 1485 ""
_au3_tn = _table_insert ( ktbl , _au0_this , (unsigned char )0 ) ;
_au3_on = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au3_tn -> _node_base = 123 ;
_au3_tn -> _name_lex_level = _au0_this -> _name_lex_level ;
modified_tn = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list))) ), (
# 1489 ""
(_au0__Xthis__ctor_name_list -> _name_list_f = _au3_tn ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = modified_tn ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
_au3_tn -> _name_n_list = (_au0_this -> _name_n_list = 0 );
_au0_this -> _expr__O5.__C5_string = _au3_tn -> _expr__O5.__C5_string ;
(*_au3_on )= (*_au0_this );
switch (_au0_csu ){ 
# 1494 ""
case 13 : 
# 1495 ""
_au3_tn -> _expr__O4.__C4_tp = (struct type *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )121 , _au3_on )
# 1495 ""
;
_au3_on -> _expr__O4.__C4_tp = (struct type *)( (_au0__Xthis__ctor_enumdef = 0 ), ( (_au0__Xthis__ctor_enumdef = (struct enumdef *)_new ( (long )(sizeof (struct enumdef))) ),
# 1496 ""
( (_au0__Xthis__ctor_enumdef -> _node_base = 13 ), ( (_au0__Xthis__ctor_enumdef -> _enumdef_mem = ((struct name *)0 )), ((_au0__Xthis__ctor_enumdef ))) ) ) ) ;
# 1496 ""

# 1497 ""
(((struct enumdef *)_au3_on -> _expr__O4.__C4_tp ))-> _enumdef_string = _au3_tn -> _expr__O5.__C5_string ;
break ;
default : 
# 1500 ""
_au3_on -> _expr__O4.__C4_tp = (struct type *)_classdef__ctor ( (struct classdef *)0 , _au0_csu ) ;
(((struct classdef *)_au3_on -> _expr__O4.__C4_tp ))-> _classdef_string = _au3_tn -> _expr__O5.__C5_string ;
(((struct classdef *)_au3_on -> _expr__O4.__C4_tp ))-> _classdef_lex_level = _au0_this -> _name_lex_level ;
_au3_tn -> _expr__O4.__C4_tp = (struct type *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )119 , _au3_on ) ;
(((struct basetype *)_au3_tn -> _expr__O4.__C4_tp ))-> _basetype_b_table = (((struct classdef *)_au3_on -> _expr__O4.__C4_tp ))-> _classdef_memtbl ;
}
_au3_tn -> _node_permanent = 1 ;
_au3_tn -> _expr__O4.__C4_tp -> _node_permanent = 1 ;
_au3_on -> _node_permanent = 1 ;
_au3_on -> _expr__O4.__C4_tp -> _node_permanent = 1 ;
return _au3_tn ;
}
default : 
# 1513 ""
{ 
# 1515 ""
struct ea _au0__V81 ;

# 1515 ""
struct ea _au0__V82 ;

# 1515 ""
struct ea _au0__V83 ;

# 1513 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"tname(%s %d %k)", (struct ea *)( ( (((struct ea *)(& _au0__V81 ))-> _ea__O1.__C1_p = ((char *)_au0_this ->
# 1513 ""
_expr__O5.__C5_string )), ((((struct ea *)(& _au0__V81 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V82 ))-> _ea__O1.__C1_p = ((char
# 1513 ""
*)_au0_this )), ((((struct ea *)(& _au0__V82 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V83 ))-> _ea__O1.__C1_i = ((long
# 1513 ""
)_au0_this -> _node_base )), ((((struct ea *)(& _au0__V83 ))))) ) , (struct ea *)ea0 ) ;
} }
}
;

# 1516 ""
int co_hack = 0 ;
Pname _name_normalize (_au0_this , _au0_b , _au0_bl , _au0_Cast )
# 641 ""
struct name *_au0_this ;

# 1517 ""
Pbase _au0_b ;

# 1517 ""
Pblock _au0_bl ;

# 1517 ""
bit _au0_Cast ;
{ 
# 1519 ""
Pname _au1_n ;
Pname _au1_nn ;
TOK _au1_stc ;
bit _au1_tpdf ;
bit _au1_inli ;
bit _au1_virt ;
char *_au1_lnkg ;

# 1668 ""
Pname _au1_nx ;

# 1526 ""
if (_au0_b ){ 
# 1527 ""
_au1_stc = _au0_b -> _basetype_b_sto ;
_au1_tpdf = _au0_b -> _basetype_b_typedef ;
_au1_inli = _au0_b -> _basetype_b_inline ;
_au1_virt = _au0_b -> _basetype_b_virtual ;
_au1_lnkg = _au0_b -> _basetype__O3.__C3_b_linkage ;
}
else { 
# 1534 ""
_au1_stc = 0 ;
_au1_tpdf = 0 ;
_au1_inli = 0 ;
_au1_virt = 0 ;
_au1_lnkg = 0 ;
}
if (_au1_inli && (_au1_stc == 14 )){ 
# 1541 ""
error ( (char *)"both extern and inline") ;
_au1_inli = 0 ;
}
if ((_au1_stc == 18 )&& (_au0_this -> _expr__O4.__C4_tp == 0 )){ 
# 1545 ""
if (_au0_b && ((_au0_b -> _node_base || _au0_b -> _basetype_b_name )|| _au0_b -> _basetype_b_xname ))goto
# 1545 ""
ccc ;
if (_au0_this -> _name_n_list ){ 
# 1547 ""
error ( (char *)"L of friends") ;
_au0_this -> _name_n_list = 0 ;
}
if (! _au0_Cast ){ 
# 1551 ""
Pname _au3_nn ;

# 1551 ""
_au3_nn = _table_look ( gtbl , _au0_this -> _expr__O5.__C5_string , (unsigned char )0 ) ;
if (_au3_nn ){ 
# 1553 ""
if (_au3_nn -> _expr__O4.__C4_tp -> _node_base == 108 )
# 1554 ""
{ 
# 1794 ""
struct ea _au0__V84 ;

# 1554 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"friendF must include signature:%n", (struct ea *)( ( (((struct ea *)(& _au0__V84 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1554 ""
_au0__V84 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
# 1556 ""
{ 
# 1794 ""
struct ea _au0__V85 ;

# 1556 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"illegal friend declaration:%n", (struct ea *)( ( (((struct ea *)(& _au0__V85 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1556 ""
_au0__V85 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
_au0_this -> _name_lex_level = ccl -> _classdef_lex_level ;
{ Pname _au2_nx ;

# 1560 ""
_au2_nx = _name_tname ( _au0_this , (unsigned char )6 ) ;
modified_tn = modified_tn -> _name_list_l ;
_au0_this -> _name_n_sto = 18 ;
_au0_this -> _expr__O4.__C4_tp = _au2_nx -> _expr__O4.__C4_tp ;
return _au0_this ;
}
}

# 1566 ""
ccc :
# 1567 ""
if ((_au0_this -> _expr__O4.__C4_tp && (_au0_this -> _expr__O4.__C4_tp -> _node_base == 108 ))&& ((_au0_this -> _name_n_oper == 123 )|| (((struct fct *)_au0_this -> _expr__O4.__C4_tp ))-> _fct_returns ))
# 1569 ""
{
# 1569 ""

# 1570 ""
Pfct _au2_f ;
Pfct _au2_f2 ;

# 1570 ""
_au2_f = (((struct fct *)_au0_this -> _expr__O4.__C4_tp ));
_au2_f2 = (((struct fct *)_au2_f -> _fct_returns ));
if (_au2_f2 ){ 
# 1573 ""
Ptype _au3_pt ;
Ptype _au3_t ;

# 1574 ""
_au3_t = (struct type *)_au2_f2 ;
lxlx :
# 1576 ""
switch (_au3_t -> _node_base ){ 
# 1577 ""
case 125 : 
# 1578 ""
case 110 : 
# 1579 ""
if (_au3_pt = (((struct ptr *)_au3_t ))-> _pvtyp_typ ){ 
# 1580 ""
if (_au3_pt ->
# 1580 ""
_node_base == 97 ){ 
# 1581 ""
(((struct ptr *)_au3_t ))-> _pvtyp_typ = 0 ;
_au0_b = (((struct basetype *)_au3_pt ));
}
else { 
# 1585 ""
_au3_t = _au3_pt ;
goto lxlx ;
}
}
goto zse1 ;
case 108 : 
# 1591 ""
{ 
# 1592 ""
Pexpr _au5_e ;

# 1592 ""
_au5_e = (struct expr *)(((struct fct *)_au2_f ))-> _fct_argtype ;
if (_au5_e && (_au5_e -> _node_base == 140 )){ 
# 1594 ""
if (_au5_e -> _expr__O6.__C6_e2 || (_au5_e -> _expr__O5.__C5_e1 -> _node_base != 111 ))goto zse1 ;
{ Pexpr _au6_ee ;
Ptype _au6_t ;
Ptype _au6_tpx ;

# 1595 ""
_au6_ee = _au5_e -> _expr__O5.__C5_e1 ;
_au6_t = 0 ;

# 1598 ""
ldld :
# 1599 ""
switch (_au6_ee -> _node_base ){ 
# 1600 ""
case 111 : 
# 1601 ""
{ Ptype _au8_tt ;

# 1602 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1602 ""
struct vec *_au0__Xthis__ctor_vec ;

# 1601 ""
_au8_tt = (_au6_ee -> _expr__O6.__C6_e2 ? (((struct type *)( (_au0__Xthis__ctor_vec = 0 ), ( (_au0__Xthis__ctor_vec = (struct vec *)_new ( (long )(sizeof (struct vec)))
# 1601 ""
), ( (_au0__Xthis__ctor_vec -> _node_base = 110 ), ( (_au0__Xthis__ctor_vec -> _pvtyp_typ = ((struct type *)0 )), ( (_au0__Xthis__ctor_vec -> _vec_dim = _au6_ee ->
# 1601 ""
_expr__O6.__C6_e2 ), ((_au0__Xthis__ctor_vec ))) ) ) ) ) )): (((struct type *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct
# 1601 ""
ptr *)_new ( (long )(sizeof (struct ptr))) ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ =
# 1601 ""
((struct type *)0 )), ((_au0__Xthis__ctor_ptr ))) ) ) ) )));
if (_au6_t )
# 1603 ""
(((struct ptr *)_au6_t ))-> _pvtyp_typ = _au8_tt ;
else 
# 1605 ""
_au6_tpx = _au8_tt ;
_au6_t = _au8_tt ;
_au6_ee = _au6_ee -> _expr__O5.__C5_e1 ;
goto ldld ;
}
case 85 : 
# 1611 ""
{ Pname _au8_rn ;

# 1611 ""
_au8_rn = (((struct name *)_au6_ee ));
_au0_b = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )97 , _table_look ( ktbl , _au0_this -> _expr__O5.__C5_string , (unsigned char
# 1612 ""
)0 ) ) ;
_au2_f -> _fct_returns = _au6_tpx ;
_au0_this -> _name_n_oper = 0 ;
_au0_this -> _expr__O5.__C5_string = _au8_rn -> _expr__O5.__C5_string ;
_au0_this -> _node_base = 85 ;
}
}
}
}
}
}
}
}

# 1624 ""
zse1 :
# 1625 ""
if (_au0_b == 0 ){ 
# 1626 ""
{ 
# 1794 ""
struct ea _au0__V86 ;

# 1626 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"BTX for %s", (struct ea *)( ( (((struct ea *)(& _au0__V86 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O5.__C5_string )), ((((struct
# 1626 ""
ea *)(& _au0__V86 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_b = (((struct basetype *)defa_type ));
} }
if (_au0_Cast )_au0_this -> _expr__O5.__C5_string = "";
_au0_b = _basetype_check ( _au0_b , _au0_this ) ;
switch (_au0_b -> _node_base ){ 
# 1632 ""
case 119 : 
# 1633 ""
_au1_nn = _au0_b -> _basetype_b_name ;
if ((((struct classdef *)_au1_nn -> _expr__O4.__C4_tp ))-> _classdef_c_body == 2 ){ 
# 1635 ""
if ((_au0_this -> _expr__O4.__C4_tp && (_au0_this -> _expr__O4.__C4_tp -> _node_base == 108 ))&& (co_hack ==
# 1635 ""
0 )){ 
# 1636 ""
{ 
# 1794 ""
struct ea _au0__V87 ;

# 1794 ""
struct ea _au0__V88 ;

# 1794 ""
struct ea _au0__V89 ;

# 1636 ""
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & _au0_this -> _name_where , (char *)"%k%n defined as returnT for%n (did you forget a ';' after '}' ?)", (struct ea *)( ( (((struct ea *)(& _au0__V87 ))-> _ea__O1.__C1_i = ((long
# 1636 ""
)(((struct classdef *)_au1_nn -> _expr__O4.__C4_tp ))-> _classdef_csu )), ((((struct ea *)(& _au0__V87 ))))) ) , (struct ea *)( ( (((struct ea *)(&
# 1636 ""
_au0__V88 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )), ((((struct ea *)(& _au0__V88 ))))) ) , (struct ea *)( ( (((struct ea *)(&
# 1636 ""
_au0__V89 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(& _au0__V89 ))))) ) , (struct ea *)ea0 ) ;
_au1_nn = _au0_this ;
break ;
} }
_au1_nn -> _name_n_list = _au0_this ;
(((struct classdef *)_au1_nn -> _expr__O4.__C4_tp ))-> _classdef_c_body = 1 ;
}
else 
# 1644 ""
_au1_nn = _au0_this ;
break ;
case 121 : 
# 1647 ""
_au1_nn = _au0_b -> _basetype_b_name ;
if ((((struct enumdef *)_au1_nn -> _expr__O4.__C4_tp ))-> _enumdef_e_body == 2 ){ 
# 1649 ""
if (_au0_this -> _expr__O4.__C4_tp && (_au0_this -> _expr__O4.__C4_tp -> _node_base == 108 )){ 
# 1650 ""
{
# 1650 ""

# 1794 ""
struct ea _au0__V90 ;

# 1794 ""
struct ea _au0__V91 ;

# 1650 ""
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & _au0_this -> _name_where , (char *)"enum%n defined as returnT for%n (did you forget a ';'?)", (struct ea *)( ( (((struct ea *)(& _au0__V90 ))-> _ea__O1.__C1_p = ((char
# 1650 ""
*)_au1_nn )), ((((struct ea *)(& _au0__V90 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V91 ))-> _ea__O1.__C1_p = ((char
# 1650 ""
*)_au0_this )), ((((struct ea *)(& _au0__V91 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au1_nn = _au0_this ;
break ;
} }
_au1_nn -> _name_n_list = _au0_this ;
(((struct enumdef *)_au1_nn -> _expr__O4.__C4_tp ))-> _enumdef_e_body = 1 ;
}
else { 
# 1658 ""
Penum _au3_en ;

# 1658 ""
_au3_en = (((struct enumdef *)_au1_nn -> _expr__O4.__C4_tp ));
if (_au3_en -> _type_defined == 0 )
# 1660 ""
{ 
# 1794 ""
struct ea _au0__V92 ;

# 1660 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"forward declaration of enum%n", (struct ea *)( ( (((struct ea *)(& _au0__V92 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )), ((((struct ea *)(&
# 1660 ""
_au0__V92 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au3_en -> _enumdef_e_type = int_type ;
_au1_nn = _au0_this ;
}
break ;
default : 
# 1666 ""
_au1_nn = _au0_this ;
}
;
for(_au1_n = _au0_this ;_au1_n ;_au1_n = _au1_nx ) { 
# 1670 ""
Ptype _au2_t ;

# 1670 ""
_au2_t = _au1_n -> _expr__O4.__C4_tp ;
_au1_nx = _au1_n -> _name_n_list ;
_au1_n -> _name_n_sto = _au1_stc ;
if (_au1_n -> _node_base == 123 ){ 
# 1794 ""
struct ea _au0__V93 ;

# 1673 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"redefinition ofTN%n", (struct ea *)( ( (((struct ea *)(& _au0__V93 ))-> _ea__O1.__C1_p = ((char *)_au1_n )),
# 1673 ""
((((struct ea *)(& _au0__V93 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au2_t == 0 ){ 
# 1675 ""
if (_au0_bl == 0 )
# 1676 ""
_au1_n -> _expr__O4.__C4_tp = (_au2_t = (struct type *)_au0_b );
else { 
# 1678 ""
{ 
# 1794 ""
struct ea _au0__V94 ;

# 1678 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"body of nonF%n", (struct ea *)( ( (((struct ea *)(& _au0__V94 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1678 ""
_au0__V94 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au2_t = (struct type *)_fct__ctor ( (struct fct *)0 , (struct type *)defa_type , (struct name *)0 , (unsigned char )0 ) ;
} }
}
switch (_au2_t -> _node_base ){ 
# 1683 ""
case 125 : 
# 1684 ""
case 158 : 
# 1685 ""
_au1_n -> _expr__O4.__C4_tp = _ptr_normalize ( ((struct ptr *)_au2_t ), (struct
# 1685 ""
type *)_au0_b ) ;
break ;
case 110 : 
# 1688 ""
_au1_n -> _expr__O4.__C4_tp = _vec_normalize ( ((struct vec *)_au2_t ), (struct type *)_au0_b ) ;
break ;
case 108 : 
# 1691 ""
_au1_n -> _expr__O4.__C4_tp = _fct_normalize ( ((struct fct *)_au2_t ), (struct type *)_au0_b ) ;
break ;
case 114 : 
# 1694 ""
if (_au1_n -> _expr__O5.__C5_string == 0 )_au1_n -> _expr__O5.__C5_string = make_name ( (unsigned char )'F' ) ;
_au1_n -> _expr__O4.__C4_tp = _au2_t ;
{ Pbase _au3_tb ;

# 1696 ""
_au3_tb = _au0_b ;
flatten :
# 1698 ""
switch (_au3_tb -> _node_base ){ 
# 1699 ""
case 97 : 
# 1700 ""
_au3_tb = (((struct basetype *)_au3_tb -> _basetype_b_name -> _expr__O4.__C4_tp ));
goto flatten ;
case 5 : 
# 1703 ""
case 29 : 
# 1704 ""
case 121 : 
# 1705 ""
case 21 : 
# 1706 ""
(((struct basetype *)_au2_t ))-> _basetype__O3.__C3_b_fieldtype = (struct type *)((_au0_b -> _basetype_b_unsigned ||
# 1706 ""
_au3_tb -> _basetype_b_unsigned )? uint_type : int_type );
(((struct basetype *)_au2_t ))-> _basetype_b_unsigned = (_au0_b -> _basetype_b_unsigned ? _au0_b -> _basetype_b_unsigned : _au3_tb -> _basetype_b_unsigned );
(((struct basetype *)_au2_t ))-> _basetype_b_const = (_au0_b -> _basetype_b_const ? _au0_b -> _basetype_b_const : _au3_tb -> _basetype_b_const );
break ;
default : 
# 1711 ""
error ( (char *)"non-int field") ;
_au1_n -> _expr__O4.__C4_tp = (struct type *)defa_type ;
}
break ;
}
}

# 1716 ""
{ Pfct _au2_f ;

# 1744 ""
extern int vcounter ;

# 1716 ""
_au2_f = (((struct fct *)_au1_n -> _expr__O4.__C4_tp ));
if (_au2_f -> _node_base != 108 ){ 
# 1718 ""
if (_au0_bl ){ 
# 1719 ""
{ 
# 1794 ""
struct ea _au0__V95 ;

# 1719 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"body for nonF%n", (struct ea *)( ( (((struct ea *)(& _au0__V95 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1719 ""
_au0__V95 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au1_n -> _expr__O4.__C4_tp = (struct type *)(_au2_f = (struct fct *)_fct__ctor ( (struct fct *)0 , (struct type *)defa_type , (struct name *)0 , (unsigned char
# 1720 ""
)0 ) );
continue ;
} }
if (_au1_inli ){ 
# 1794 ""
struct ea _au0__V96 ;

# 1723 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"inline nonF%n", (struct ea *)( ( (((struct ea *)(& _au0__V96 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1723 ""
_au0__V96 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au1_virt ){ 
# 1794 ""
struct ea _au0__V97 ;

# 1724 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"virtual nonF%n", (struct ea *)( ( (((struct ea *)(& _au0__V97 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1724 ""
_au0__V97 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au1_tpdf ){ 
# 1726 ""
if (_au1_n -> _expr__O6.__C6_n_initializer ){ 
# 1727 ""
{ 
# 1794 ""
struct ea _au0__V98 ;

# 1727 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"Ir forTdefN%n", (struct ea *)( ( (((struct ea *)(& _au0__V98 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1727 ""
_au0__V98 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au1_n -> _expr__O6.__C6_n_initializer = 0 ;
} }
_name_tdef ( _au1_n ) ;
}
continue ;
}
if (_au1_lnkg ){ 
# 1735 ""
extern int linkage ;
set_linkage ( _au1_lnkg ) ;
if (linkage )
# 1738 ""
_au2_f -> _fct_f_signature = "";
else 
# 1740 ""
_fct_sign ( _au2_f ) ;
set_linkage ( (char *)0 ) ;
}
_au2_f -> _fct_f_inline = _au1_inli ;
;
_au2_f -> _fct_f_virtual = (_au1_virt ? ( (vcounter ++ ), 22222 ) : 0);
if (_au1_tpdf ){ 
# 1747 ""
if (_au2_f -> _fct_body = _au0_bl ){ 
# 1794 ""
struct ea _au0__V99 ;

# 1747 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"Tdef%n { ... }", (struct ea *)( ( (((struct ea *)(& _au0__V99 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1747 ""
_au0__V99 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au1_n -> _name__O8.__C8_n_qualifier ){ 
# 1749 ""
_au2_f -> _fct_memof = (((struct classdef *)(((struct basetype *)_au1_n -> _name__O8.__C8_n_qualifier -> _expr__O4.__C4_tp ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
_au1_n -> _name__O8.__C8_n_qualifier = 0 ;
}
_name_tdef ( _au1_n ) ;
continue ;
}
if (_au2_f -> _fct_body = _au0_bl )continue ;
{ Pname _au3_cn ;
bit _au3_clob ;

# 1756 ""
_au3_cn = _type_is_cl_obj ( _au2_f -> _fct_returns ) ;
_au3_clob = (_au3_cn || cl_obj_vec );
if (_au2_f -> _fct_argtype ){ 
# 1759 ""
Pname _au4_nn ;

# 1760 ""
struct texpr *_au0__Xthis__ctor_texpr ;
for(_au4_nn = _au2_f -> _fct_argtype ;_au4_nn ;_au4_nn = _au4_nn -> _name_n_list ) { 
# 1761 ""
if (_au4_nn -> _node_base != 85 ){ 
# 1762 ""
if (! _au3_clob ){ 
# 1763 ""
{
# 1763 ""

# 1794 ""
struct ea _au0__V100 ;

# 1763 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ATX for%n", (struct ea *)( ( (((struct ea *)(& _au0__V100 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1763 ""
_au0__V100 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
goto zzz ;
} }
goto is_obj ;
}
if (_au4_nn -> _expr__O4.__C4_tp )goto ok ;
}
if (! _au3_clob ){ 
# 1771 ""
error ( (char *)"FALX") ;
goto zzz ;
}
is_obj :
# 1775 ""
_au1_n -> _expr__O4.__C4_tp = _au2_f -> _fct_returns ;
if (_au2_f -> _fct_argtype -> _node_base != 140 )_au2_f -> _fct_f_args = (_au2_f -> _fct_argtype = (((struct name *)_expr__ctor ( (struct expr *)0 , (unsigned char
# 1776 ""
)140 , ((struct expr *)_au2_f -> _fct_argtype ), (struct expr *)0 ) )));
_au1_n -> _expr__O6.__C6_n_initializer = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct
# 1777 ""
expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )157 ), (((struct expr *)_au2_f -> _fct_argtype )), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 =
# 1777 ""
_au3_cn -> _expr__O4.__C4_tp ), ((_au0__Xthis__ctor_texpr ))) ) ) ;
goto ok ;
zzz :
# 1780 ""
if (_au2_f -> _fct_argtype ){ 
# 1781 ""
if (_au2_f -> _fct_argtype && (_au2_f -> _fct_argtype -> _node_permanent == 0 ))_name_del ( _au2_f -> _fct_argtype ) ;
_au2_f -> _fct_argtype = 0 ;
_au2_f -> _fct_nargs = 0 ;
_au2_f -> _fct_nargs_known = 1 ;
}
}
else { }

# 1789 ""
ok :
# 1790 ""
;
}
}
}

# 1793 ""
return _au1_nn ;
}
;

# 1795 ""
Ptype _vec_normalize (_au0_this , _au0_vecof )
# 494 ""
struct vec *_au0_this ;

# 1795 ""
Ptype _au0_vecof ;
{ 
# 1797 ""
Ptype _au1_t ;

# 1797 ""
_au1_t = _au0_this -> _pvtyp_typ ;
_au0_this -> _pvtyp_typ = _au0_vecof ;
if (_au1_t == 0 )return (struct type *)_au0_this ;
xx :
# 1801 ""
switch (_au1_t -> _node_base ){ 
# 1802 ""
case 97 : _au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto xx ;
case 125 : 
# 1805 ""
case 158 : return _ptr_normalize ( ((struct ptr *)_au1_t ), (struct type *)_au0_this ) ;
case 110 : return _vec_normalize ( ((struct vec *)_au1_t ), (struct type *)_au0_this ) ;
case 108 : return _fct_normalize ( ((struct fct *)_au1_t ), (struct type *)_au0_this ) ;
default : { 
# 1810 ""
struct ea _au0__V101 ;

# 1808 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"bad arrayT(%d)", (struct ea *)( ( (((struct ea *)(& _au0__V101 ))-> _ea__O1.__C1_i = ((long )_au1_t ->
# 1808 ""
_node_base )), ((((struct ea *)(& _au0__V101 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
;

# 1811 ""
Ptype _ptr_normalize (_au0_this , _au0_ptrto )
# 501 ""
struct ptr *_au0_this ;

# 1811 ""
Ptype _au0_ptrto ;
{ 
# 1813 ""
Ptype _au1_t ;

# 1815 ""
int _au1_bc ;

# 1813 ""
_au1_t = _au0_this -> _pvtyp_typ ;
_au0_this -> _pvtyp_typ = _au0_ptrto ;
_au1_bc = 0 ;
while (_au0_ptrto -> _node_base == 97 ){ 
# 1817 ""
_au1_bc += (((struct basetype *)_au0_ptrto ))-> _basetype_b_const ;
_au0_ptrto = (((struct basetype *)_au0_ptrto ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
}
switch (_au0_ptrto -> _node_base ){ 
# 1821 ""
case 108 : 
# 1822 ""
if (_au0_this -> _ptr_memof )
# 1823 ""
if ((((struct fct *)_au0_ptrto ))-> _fct_memof ){ 
# 1824 ""
if (_au0_this -> _ptr_memof !=
# 1824 ""
(((struct fct *)_au0_ptrto ))-> _fct_memof ){ 
# 1866 ""
struct ea _au0__V102 ;

# 1866 ""
struct ea _au0__V103 ;

# 1824 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"P toMF mismatch: %s and %s", (struct ea *)( ( (((struct ea *)(& _au0__V102 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _ptr_memof -> _classdef_string )),
# 1824 ""
((((struct ea *)(& _au0__V102 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V103 ))-> _ea__O1.__C1_p = ((char *)(((struct
# 1824 ""
fct *)_au0_ptrto ))-> _fct_memof -> _classdef_string )), ((((struct ea *)(& _au0__V103 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else 
# 1827 ""
(((struct fct *)_au0_ptrto ))-> _fct_memof = _au0_this -> _ptr_memof ;
else 
# 1829 ""
_au0_this -> _ptr_memof = (((struct fct *)_au0_ptrto ))-> _fct_memof ;
break ;
case 158 : 
# 1832 ""
switch (_au0_this -> _node_base ){ 
# 1833 ""
case 125 : error ( (char *)"P toR") ;

# 1833 ""
break ;
case 158 : error ( (char *)"R toR") ;

# 1834 ""
break ;
}
}
if (_au1_t == 0 ){ 
# 1838 ""
Pbase _au2_b ;

# 1838 ""
_au2_b = (((struct basetype *)_au0_ptrto ));
if ((((((Pfctvec_type && (_au0_this -> _ptr_rdo == 0 ))&& (_au2_b -> _basetype_b_unsigned == 0 ))&& (_au2_b -> _basetype_b_const == 0 ))&& (_au1_bc == 0 ))&& (_au0_this ->
# 1839 ""
_ptr_memof == 0 ))&& (_au0_this -> _node_base == 125 ))
# 1845 ""
{ 
# 1846 ""
switch (_au2_b -> _node_base ){ 
# 1847 ""
case 21 : _delete ( (char *)_au0_this ) ;
# 1847 ""
return Pint_type ;
case 5 : _delete ( (char *)_au0_this ) ;

# 1848 ""
return Pchar_type ;
case 38 : _delete ( (char *)_au0_this ) ;

# 1849 ""
return Pvoid_type ;
}
}
if ((_au0_this -> _node_base == 158 )&& (_au2_b -> _node_base == 38 ))error ( (char *)"void& is not a validT") ;
return (struct type *)_au0_this ;
}
xx :
# 1856 ""
switch (_au1_t -> _node_base ){ 
# 1857 ""
case 97 : _au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto xx ;
case 125 : 
# 1860 ""
case 158 : return _ptr_normalize ( ((struct ptr *)_au1_t ), (struct type *)_au0_this ) ;
case 110 : if (_au0_this -> _node_base == 158 )error ( (char *)"array ofRs") ;
return _vec_normalize ( ((struct vec *)_au1_t ), (struct type *)_au0_this ) ;
case 108 : return _fct_normalize ( ((struct fct *)_au1_t ), (struct type *)_au0_this ) ;
default : { 
# 1866 ""
struct ea _au0__V104 ;

# 1864 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"badPT(%k)", (struct ea *)( ( (((struct ea *)(& _au0__V104 ))-> _ea__O1.__C1_i = ((long )_au1_t ->
# 1864 ""
_node_base )), ((((struct ea *)(& _au0__V104 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
;

# 1867 ""
Ptype _fct_normalize (_au0_this , _au0_ret )
# 472 ""
struct fct *_au0_this ;

# 1867 ""
Ptype _au0_ret ;
{ 
# 1869 ""
register Ptype _au1_t ;

# 1869 ""
_au1_t = _au0_this -> _fct_returns ;
_au0_this -> _fct_returns = _au0_ret ;
if ((_au0_this -> _fct_argtype && (_au0_this -> _fct_argtype -> _node_base == 85 ))&& _au0_this -> _fct_argtype -> _name__O8.__C8_n_qualifier ){ 
# 1872 ""
error ( (char *)"syntax: ANX") ;
# 1872 ""

# 1873 ""
_au0_this -> _fct_argtype = 0 ;
_au0_this -> _fct_nargs = 0 ;
_au0_this -> _fct_nargs_known = 0 ;
}
if (_au1_t == 0 )return (struct type *)_au0_this ;
xx :
# 1879 ""
switch (_au1_t -> _node_base ){ 
# 1880 ""
case 125 : 
# 1881 ""
case 158 : return _ptr_normalize ( ((struct ptr *)_au1_t ), (struct type *)_au0_this ) ;
# 1881 ""

# 1882 ""
case 110 : error ( (char *)"array ofFs") ;
return _vec_normalize ( ((struct vec *)_au1_t ), (struct type *)_au0_this ) ;
case 108 : return _fct_normalize ( ((struct fct *)_au1_t ), (struct type *)_au0_this ) ;
case 97 : _au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 1885 ""
goto xx ;
default : { 
# 1888 ""
struct ea _au0__V105 ;

# 1886 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"badFT:%k", (struct ea *)( ( (((struct ea *)(& _au0__V105 ))-> _ea__O1.__C1_i = ((long )_au1_t ->
# 1886 ""
_node_base )), ((((struct ea *)(& _au0__V105 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
;

# 1889 ""
char _fct_argdcl (_au0_this , _au0_dcl , _au0_fn )
# 472 ""
struct fct *_au0_this ;

# 1889 ""
Pname _au0_dcl ;

# 1889 ""
Pname _au0_fn ;
{ 
# 1891 ""
Pname _au1_n ;
switch (_au0_this -> _node_base ){ 
# 1893 ""
case 108 : break ;
case 141 : return ;
default : { 
# 1984 ""
struct ea _au0__V106 ;

# 1895 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"fct::argdcl(%d)", (struct ea *)( ( (((struct ea *)(& _au0__V106 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1895 ""
_node_base )), ((((struct ea *)(& _au0__V106 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
if (_au0_this -> _fct_argtype ){ 
# 1898 ""
switch (_au0_this -> _fct_argtype -> _node_base ){ 
# 1899 ""
case 85 : 
# 1900 ""
if (_au0_dcl )error ( (char *)"badF definition syntax")
# 1900 ""
;
for(_au1_n = _au0_this -> _fct_argtype ;_au1_n ;_au1_n = _au1_n -> _name_n_list ) { 
# 1902 ""
if (_au1_n -> _expr__O5.__C5_string == 0 )_au1_n -> _expr__O5.__C5_string = make_name ( (unsigned char
# 1902 ""
)'A' ) ;
}
return ;
case 140 : 
# 1906 ""
{ 
# 1907 ""
Pname _au4_tail ;

# 1910 ""
Pexpr _au4_e ;

# 1907 ""
_au4_tail = 0 ;
_au1_n = 0 ;
{ 
# 1984 ""
struct ea _au0__V107 ;

# 1909 ""
errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( strict_opt ? 0: 119, & _au0_fn -> _name_where , (char *)"old style definition of%n", (struct ea *)( ( (((struct ea *)(&
# 1909 ""
_au0__V107 ))-> _ea__O1.__C1_p = ((char *)_au0_fn )), ((((struct ea *)(& _au0__V107 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct
# 1909 ""
ea *)ea0 ) ;
for(_au4_e = (((struct expr *)_au0_this -> _fct_argtype ));_au4_e ;_au4_e = _au4_e -> _expr__O6.__C6_e2 ) { 
# 1911 ""
Pexpr _au5_id ;

# 1918 ""
Pname _au5_nn ;

# 1911 ""
_au5_id = _au4_e -> _expr__O5.__C5_e1 ;
if (_au5_id -> _node_base != 85 ){ 
# 1913 ""
error ( (char *)"NX inAL") ;
_au0_this -> _fct_argtype = 0 ;
_au0_dcl = 0 ;
break ;
}
_au5_nn = (struct name *)_name__ctor ( (struct name *)0 , _au5_id -> _expr__O5.__C5_string ) ;
if (_au1_n )
# 1920 ""
_au4_tail = (_au4_tail -> _name_n_list = _au5_nn );
else 
# 1922 ""
_au4_tail = (_au1_n = _au5_nn );
}
_au0_this -> _fct_f_args = (_au0_this -> _fct_argtype = _au1_n );
break ;
} }
default : 
# 1928 ""
{ 
# 1984 ""
struct ea _au0__V108 ;

# 1928 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ALX(%d)", (struct ea *)( ( (((struct ea *)(& _au0__V108 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _fct_argtype -> _node_base )),
# 1928 ""
((((struct ea *)(& _au0__V108 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _fct_argtype = 0 ;
_au0_dcl = 0 ;
} }
}
else { 
# 1934 ""
_au0_this -> _fct_nargs_known = 1 ;
_au0_this -> _fct_nargs = 0 ;
if (_au0_dcl )error ( (char *)"ADL forFWoutAs") ;
return ;
}
if (_au0_dcl ){ 
# 1940 ""
Pname _au2_d ;
Pname _au2_dx ;
for(_au1_n = _au0_this -> _fct_argtype ;_au1_n ;_au1_n = _au1_n -> _name_n_list ) { 
# 1943 ""
char *_au3_s ;

# 1943 ""
_au3_s = _au1_n -> _expr__O5.__C5_string ;
if (_au3_s == 0 ){ 
# 1945 ""
error ( (char *)"AN missing inF definition") ;
_au1_n -> _expr__O5.__C5_string = (_au3_s = make_name ( (unsigned char )'A' ) );
}
else if (_au1_n -> _expr__O4.__C4_tp ){ 
# 1984 ""
struct ea _au0__V109 ;

# 1948 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"twoTs forA %s", (struct ea *)( ( (((struct ea *)(& _au0__V109 ))-> _ea__O1.__C1_p = ((char *)_au1_n -> _expr__O5.__C5_string )), ((((struct
# 1948 ""
ea *)(& _au0__V109 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} for(_au2_d = _au0_dcl ;_au2_d ;_au2_d = _au2_d -> _name_n_list ) { 
# 1950 ""
if (strcmp ( (char *)_au3_s , (char *)_au2_d -> _expr__O5.__C5_string ) ==
# 1950 ""
0 ){ 
# 1951 ""
if (_au2_d -> _expr__O4.__C4_tp -> _node_base == 38 ){ 
# 1952 ""
{ 
# 1984 ""
struct ea _au0__V110 ;

# 1952 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"voidA%n", (struct ea *)( ( (((struct ea *)(& _au0__V110 ))-> _ea__O1.__C1_p = ((char *)_au2_d )), ((((struct ea *)(&
# 1952 ""
_au0__V110 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au2_d -> _expr__O4.__C4_tp = (struct type *)any_type ;
} }
_au1_n -> _expr__O4.__C4_tp = _au2_d -> _expr__O4.__C4_tp ;
_au1_n -> _name_n_sto = _au2_d -> _name_n_sto ;
_au2_d -> _expr__O4.__C4_tp = 0 ;
goto xx ;
}
}
_au1_n -> _expr__O4.__C4_tp = (struct type *)defa_type ;
xx :;
if (_au1_n -> _expr__O4.__C4_tp == 0 ){ 
# 1984 ""
struct ea _au0__V111 ;

# 1963 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"noT for %s", (struct ea *)( ( (((struct ea *)(& _au0__V111 ))-> _ea__O1.__C1_p = ((char *)_au1_n ->
# 1963 ""
_expr__O5.__C5_string )), ((((struct ea *)(& _au0__V111 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
for(_au2_d = _au0_dcl ;_au2_d ;_au2_d = _au2_dx ) { 
# 1966 ""
_au2_dx = _au2_d -> _name_n_list ;
if (_au2_d -> _expr__O4.__C4_tp ){ 
# 1968 ""
switch (_au2_d -> _expr__O4.__C4_tp -> _node_base ){ 
# 1969 ""
case 6 : 
# 1970 ""
case 13 : 
# 1971 ""
_au2_d -> _name_n_list = _au0_this ->
# 1971 ""
_fct_argtype ;
_au0_this -> _fct_f_args = (_au0_this -> _fct_argtype = _au2_d );
break ;
default : 
# 1975 ""
{ 
# 1984 ""
struct ea _au0__V112 ;

# 1975 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n inADL not inAL", (struct ea *)( ( (((struct ea *)(& _au0__V112 ))-> _ea__O1.__C1_p = ((char *)_au2_d )), ((((struct ea *)(&
# 1975 ""
_au0__V112 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
}
}
for(_au1_n = _au0_this -> _fct_argtype ;_au1_n ;_au1_n = _au1_n -> _name_n_list ) { 
# 1981 ""
if (_au1_n -> _expr__O4.__C4_tp == 0 )_au1_n -> _expr__O4.__C4_tp = (struct type *)defa_type ;
# 1981 ""

# 1982 ""
_au0_this -> _fct_nargs ++ ;
}
}
;

# 1985 ""
Pname cl_obj_vec ;
Pname eobj ;
Pname _type_is_cl_obj (_au0_this )
# 289 ""
struct type *_au0_this ;

# 1988 ""
{ 
# 1989 ""
bit _au1_v ;
register Ptype _au1_t ;

# 1989 ""
_au1_v = 0 ;
_au1_t = _au0_this ;
if (_au1_t == 0 )return (struct name *)0 ;
eobj = 0 ;
cl_obj_vec = 0 ;
xx :
# 1995 ""
switch (_au1_t -> _node_base ){ 
# 1996 ""
case 97 : 
# 1997 ""
_au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto xx ;
case 119 : 
# 2000 ""
if (_au1_v ){ 
# 2001 ""
cl_obj_vec = (((struct basetype *)_au1_t ))-> _basetype_b_name ;
return (struct name *)0 ;
}
else 
# 2005 ""
return (((struct basetype *)_au1_t ))-> _basetype_b_name ;
case 110 : 
# 2007 ""
_au1_t = (((struct vec *)_au1_t ))-> _pvtyp_typ ;
_au1_v = 1 ;
goto xx ;
case 121 : 
# 2011 ""
eobj = (((struct basetype *)_au1_t ))-> _basetype_b_name ;
default : 
# 2013 ""
return (struct name *)0 ;
}
}
;

/* the end */
