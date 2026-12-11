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

# 832 ""

# 833 ""

# 834 ""
struct fct *_fct__ctor (_au0_this , _au0_t , _au0_arg , _au0_known )
# 472 ""
struct fct *_au0_this ;

# 834 ""
Ptype _au0_t ;

# 834 ""
Pname _au0_arg ;

# 834 ""
TOK _au0_known ;
{ 
# 841 ""
register Pname _au1_n ;
Pname _au1_pn ;

# 835 ""
if (_au0_this == 0 )_au0_this = (struct fct *)_new ( (long )(sizeof (struct fct))) ;
_au0_this -> _node_base = 108 ;
_au0_this -> _fct_nargs_known = _au0_known ;
_au0_this -> _fct_returns = _au0_t ;
_au0_this -> _fct_argtype = _au0_arg ;
if ((_au0_arg == 0 )|| (_au0_arg -> _node_base == 140 ))return _au0_this ;
;

# 841 ""
_au1_pn = 0 ;

# 843 ""
for(_au1_n = _au0_arg ;_au1_n ;( (_au1_pn = _au1_n ), (_au1_n = _au1_n -> _name_n_list )) ) { 
# 844 ""
switch (_au1_n -> _expr__O4.__C4_tp -> _node_base ){ 
# 845 ""
case
# 845 ""
38 : 
# 846 ""
_au0_this -> _fct_argtype = 0 ;
_au0_this -> _fct_nargs_known = 1 ;
if (_au1_n -> _expr__O5.__C5_string )
# 849 ""
{ 
# 868 ""
struct ea _au0__V12 ;

# 849 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"voidFA%n", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 849 ""
_au0__V12 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if (_au0_this -> _fct_nargs || _au1_n -> _name_n_list ){ 
# 851 ""
error ( (char *)"voidFA") ;
_au0_this -> _fct_nargs_known = 0 ;
}
_au0_this -> _fct_nargs = 0 ;
break ;
case 6 : 
# 857 ""
case 13 : 
# 858 ""
{ 
# 868 ""
struct ea _au0__V13 ;

# 858 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%k defined inAL (will not be in scope at point of call)", (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_i = ((long )_au1_n -> _expr__O4.__C4_tp -> _node_base )),
# 858 ""
((((struct ea *)(& _au0__V13 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
if (_au1_n == _au0_this -> _fct_argtype )
# 860 ""
_au0_this -> _fct_argtype = _au1_n -> _name_n_list ;
else 
# 862 ""
_au1_pn -> _name_n_list = _au1_n -> _name_n_list ;
break ;
default : 
# 865 ""
_au0_this -> _fct_nargs ++ ;
} }
}
return _au0_this ;
}
;

# 869 ""
Pexpr expr_free ;
struct expr *_expr__ctor (_au0_this , _au0_ba , _au0_a , _au0_b )
# 557 ""
struct expr *_au0_this ;

# 870 ""
TOK _au0_ba ;

# 870 ""
Pexpr _au0_a ;

# 870 ""
Pexpr _au0_b ;
{ 
# 872 ""
register Pexpr _au1_p ;
if (_au0_this )goto ret ;
if ((_au1_p = expr_free )== 0 ){ 
# 875 ""
register Pexpr _au2_q ;

# 875 ""
_au2_q = (((struct expr *)chunk ( 1 ) ));
for(_au1_p = (expr_free = (& (_au2_q [407])));_au2_q < _au1_p ;_au1_p -- ) _au1_p -> _expr__O5.__C5_e1 = (_au1_p - 1 );
(_au1_p + 1 )-> _expr__O5.__C5_e1 = 0 ;
}
else 
# 880 ""
expr_free = _au1_p -> _expr__O5.__C5_e1 ;
_au0_this = _au1_p ;
_au0_this -> _node_permanent = 0 ;
_au0_this -> _expr__O4.__C4_tp = 0 ;
_au0_this -> _expr__O7.__C7_tp2 = 0 ;
ret :
# 886 ""
_au0_this -> _node_base = _au0_ba ;
_au0_this -> _expr__O5.__C5_e1 = _au0_a ;
_au0_this -> _expr__O6.__C6_e2 = _au0_b ;
return _au0_this ;
}
;

# 890 ""
char _expr__dtor (_au0_this , _au0__free )
# 557 ""
struct expr *_au0_this ;

# 895 ""
int _au0__free ;

# 891 ""
{ if (_au0_this ){ 
# 892 ""
_au0_this -> _expr__O5.__C5_e1 = expr_free ;
expr_free = _au0_this ;
_au0_this = 0 ;
if (_au0_this )if (_au0__free )_delete ( (char *)_au0_this ) ;
} }
;

# 896 ""
Pstmt stmt_free ;
struct stmt *_stmt__ctor (_au0_this , _au0_ba , _au0_ll , _au0_a )
# 675 ""
struct stmt *_au0_this ;

# 897 ""
TOK _au0_ba ;

# 897 ""
struct loc _au0_ll ;

# 897 ""
Pstmt _au0_a ;
{ 
# 899 ""
register Pstmt _au1_p ;
if ((_au1_p = stmt_free )== 0 ){ 
# 901 ""
register Pstmt _au2_q ;

# 901 ""
_au2_q = (((struct stmt *)chunk ( 1 ) ));
for(_au1_p = (stmt_free = (& (_au2_q [253])));_au2_q < _au1_p ;_au1_p -- ) _au1_p -> _stmt_s_list = (_au1_p - 1 );
(_au1_p + 1 )-> _stmt_s_list = 0 ;
}
else 
# 906 ""
stmt_free = _au1_p -> _stmt_s_list ;
_au0_this = _au1_p ;
_au0_this -> _node_permanent = 0 ;
_au0_this -> _stmt__O10.__C10_e = (_au0_this -> _stmt__O9.__C9_e2 = 0 );
_au0_this -> _stmt_memtbl = 0 ;
_au0_this -> _stmt__O11.__C11_else_stmt = 0 ;
_au0_this -> _stmt_s_list = 0 ;
_au0_this -> _node_base = _au0_ba ;
_au0_this -> _stmt_where = _au0_ll ;
_au0_this -> _stmt_s = _au0_a ;
return _au0_this ;
}
;

# 917 ""
char _stmt__dtor (_au0_this , _au0__free )
# 675 ""
struct stmt *_au0_this ;

# 922 ""
int _au0__free ;

# 918 ""
{ if (_au0_this ){ 
# 919 ""
_au0_this -> _stmt_s_list = stmt_free ;
stmt_free = _au0_this ;
_au0_this = 0 ;
if (_au0_this )if (_au0__free )_delete ( (char *)_au0_this ) ;
} }
;

# 923 ""
struct classdef *_classdef__ctor (_au0_this , _au0_b )
# 378 ""
struct classdef *_au0_this ;

# 923 ""
TOK _au0_b ;
{ if (_au0_this == 0 )_au0_this = (struct classdef *)_new ( (long )(sizeof (struct classdef))) ;
_au0_this -> _node_base = 6 ;
_au0_this -> _classdef_csu = _au0_b ;
_au0_this -> _classdef_memtbl = (struct table *)_table__ctor ( (struct table *)0 , (short )12 , (struct table *)0 , (struct name *)0 ) ;
return _au0_this ;
}
;

# 929 ""
struct basetype *_basetype__ctor (_au0_this , _au0_b , _au0_n )
# 434 ""
struct basetype *_au0_this ;

# 929 ""
TOK _au0_b ;

# 929 ""
Pname _au0_n ;
{ if (_au0_this == 0 )_au0_this = (struct basetype *)_new ( (long )(sizeof (struct basetype))) ;
switch (_au0_b ){ 
# 932 ""
case 0 : break ;
case 35 : _au0_this -> _basetype_b_typedef = 1 ;

# 933 ""
break ;
case 75 : _au0_this -> _basetype_b_inline = 1 ;

# 934 ""
break ;
case 77 : _au0_this -> _basetype_b_virtual = 1 ;

# 935 ""
break ;
case 26 : _au0_this -> _basetype_b_const = 1 ;

# 936 ""
break ;
case 37 : _au0_this -> _basetype_b_unsigned = 1 ;

# 937 ""
break ;
case 18 : 
# 939 ""
case 76 : 
# 940 ""
case 14 : 
# 941 ""
case 31 : 
# 942 ""
case 2 : 
# 943 ""
case 27 : _au0_this -> _basetype_b_sto =
# 943 ""
_au0_b ;

# 943 ""
break ;
case 29 : _au0_this -> _basetype_b_short = 1 ;

# 944 ""
break ;
case 22 : _au0_this -> _basetype_b_long = 1 ;

# 945 ""
break ;
case 141 : 
# 947 ""
case 138 : 
# 948 ""
case 38 : 
# 949 ""
case 5 : 
# 950 ""
case 21 : 
# 951 ""
case 15 : 
# 952 ""
case 181 :
# 952 ""

# 953 ""
case 11 : _au0_this -> _node_base = _au0_b ;

# 953 ""
break ;
case 97 : 
# 955 ""
case 119 : 
# 956 ""
case 121 : 
# 957 ""
case 114 : 
# 958 ""
case 1 : 
# 959 ""
_au0_this -> _node_base = _au0_b ;
_au0_this -> _basetype_b_name = _au0_n ;
break ;
case 171 : 
# 963 ""
case 170 : 
# 964 ""
{ 
# 969 ""
struct ea _au0__V14 ;

# 964 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"\"%k\" not implemented (ignored)", (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_i = ((long )_au0_b )),
# 964 ""
((((struct ea *)(& _au0__V14 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
default : 
# 967 ""
{ 
# 969 ""
struct ea _au0__V15 ;

# 967 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"badBT:%k", (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_i = ((long )_au0_b )),
# 967 ""
((((struct ea *)(& _au0__V15 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} } }
return _au0_this ;
}
;

# 970 ""
Pname name_free ;
struct name *_name__ctor (_au0_this , _au0_s )
# 641 ""
struct name *_au0_this ;

# 971 ""
char *_au0_s ;
{ 
# 973 ""
register Pname _au1_p ;
if ((_au1_p = name_free )== 0 ){ 
# 975 ""
register Pname _au2_q ;

# 975 ""
_au2_q = (((struct name *)chunk ( 1 ) ));
for(_au1_p = (name_free = (& (_au2_q [118])));_au2_q < _au1_p ;_au1_p -- ) _au1_p -> _name_n_tbl_list = (_au1_p - 1 );
(_au1_p + 1 )-> _name_n_tbl_list = 0 ;
}
else 
# 980 ""
name_free = _au1_p -> _name_n_tbl_list ;
( (_au0_this = _au1_p ), (_au0_this = (struct name *)_expr__ctor ( ((struct expr *)_au0_this ), (unsigned char )85 , (struct expr *)0 , (struct
# 981 ""
expr *)0 ) )) ;
_au0_this -> _expr__O5.__C5_string = _au0_s ;
_au0_this -> _name_where = curloc ;
_au0_this -> _name_lex_level = bl_level ;
_au0_this -> _expr__O4.__C4_tp = 0 ;
_au0_this -> _expr__O6.__C6_n_initializer = 0 ;
_au0_this -> _expr__O7.__C7_n_table = 0 ;
_au0_this -> _name_n_oper = 0 ;
_au0_this -> _name_n_sto = 0 ;
_au0_this -> _name_n_stclass = 0 ;
_au0_this -> _name_n_scope = 0 ;
_au0_this -> _name_n_union = 0 ;
_au0_this -> _name_n_evaluated = 0 ;
_au0_this -> _name_n_xref = 0 ;
_au0_this -> _name_n_protect = 0 ;
_au0_this -> _name_n_dcl_printed = 0 ;
_au0_this -> _name_n_addr_taken = 0 ;
_au0_this -> _name_n_used = 0 ;
_au0_this -> _name_n_assigned_to = 0 ;
_au0_this -> _name_n_val = 0 ;
_au0_this -> _name_n_offset = 0 ;
_au0_this -> _name_n_list = 0 ;
_au0_this -> _name_n_tbl_list = 0 ;
_au0_this -> _name__O8.__C8_n_qualifier = 0 ;
_au0_this -> _node_n_key = 0 ;
_au0_this -> _name_n_anon = 0 ;
return _au0_this ;
}
;

# 1008 ""
char _name__dtor (_au0_this , _au0__free )
# 641 ""
struct name *_au0_this ;

# 1013 ""
int _au0__free ;

# 1009 ""
{ if (_au0_this ){ 
# 1010 ""
_au0_this -> _name_n_tbl_list = name_free ;
name_free = _au0_this ;
_au0_this = 0 ;
if (_au0_this )_expr__dtor ( (struct expr *)_au0_this , _au0__free ) ;
} }
;

# 1014 ""
struct nlist *_nlist__ctor (_au0_this , _au0_n )
# 711 ""
struct nlist *_au0_this ;

# 1014 ""
Pname _au0_n ;
{ 
# 1017 ""
Pname _au1_nn ;

# 1015 ""
if (_au0_this == 0 )_au0_this = (struct nlist *)_new ( (long )(sizeof (struct nlist))) ;
_au0_this -> _nlist_head = _au0_n ;
for(_au1_nn = _au0_n ;_au1_nn -> _name_n_list ;_au1_nn = _au1_nn -> _name_n_list ) ;
_au0_this -> _nlist_tail = _au1_nn ;
return _au0_this ;
}
;

# 1020 ""
char _nlist_add_list (_au0_this , _au0_n )
# 711 ""
struct nlist *_au0_this ;

# 1020 ""
Pname _au0_n ;
{ 
# 1024 ""
Pname _au1_nn ;

# 1022 ""
if (_au0_n -> _expr__O4.__C4_tp && (_au0_n -> _expr__O4.__C4_tp -> _type_defined & 010 ))return ;
_au0_this -> _nlist_tail -> _name_n_list = _au0_n ;
for(_au1_nn = _au0_n ;_au1_nn -> _name_n_list ;_au1_nn = _au1_nn -> _name_n_list ) ;
_au0_this -> _nlist_tail = _au1_nn ;
}
;

# 1027 ""
extern Pname name_unlist (_au0_l )Pnlist _au0_l ;
{ 
# 1030 ""
Pname _au1_n ;

# 1029 ""
if (_au0_l == 0 )return (struct name *)0 ;
_au1_n = _au0_l -> _nlist_head ;
_delete ( (char *)_au0_l ) ;
return _au1_n ;
}
;

# 1034 ""
extern Pstmt stmt_unlist (_au0_l )Pslist _au0_l ;
{ 
# 1037 ""
Pstmt _au1_s ;

# 1036 ""
if (_au0_l == 0 )return (struct stmt *)0 ;
_au1_s = _au0_l -> _slist_head ;
_delete ( (char *)_au0_l ) ;
return _au1_s ;
}
;

# 1041 ""
extern Pexpr expr_unlist (_au0_l )Pelist _au0_l ;
{ 
# 1044 ""
Pexpr _au1_e ;

# 1043 ""
if (_au0_l == 0 )return (struct expr *)0 ;
_au1_e = _au0_l -> _elist_head ;
_delete ( (char *)_au0_l ) ;
return _au1_e ;
}
;

# 1048 ""
char sig_name (_au0_n )Pname _au0_n ;
{ 
# 1050 ""
static char _static_buf [256];

# 1055 ""
char *_au1_p ;

# 1051 ""
(_static_buf [0 ])= '_' ;
(_static_buf [1 ])= '_' ;
(_static_buf [2 ])= 'o' ;
(_static_buf [3 ])= 'p' ;
_au1_p = _type_signature ( _au0_n -> _expr__O4.__C4_tp , _static_buf + 4 ) ;
if (255 < (_au1_p - _static_buf ))errorFI_PC__ ( (int )'i' , (char *)"sig_name():N buffer overflow") ;
_au0_n -> _expr__O5.__C5_string = _static_buf ;
_au0_n -> _expr__O4.__C4_tp = 0 ;
}
;

# 1060 ""
Ptype tok_to_type (_au0_b )TOK _au0_b ;
{ 
# 1062 ""
Ptype _au1_t ;
switch (_au0_b ){ 
# 1064 ""
case 5 : _au1_t = (struct type *)char_type ;

# 1064 ""
break ;
case 29 : _au1_t = (struct type *)short_type ;

# 1065 ""
break ;
case 22 : _au1_t = (struct type *)long_type ;

# 1066 ""
break ;
case 37 : _au1_t = (struct type *)uint_type ;

# 1067 ""
break ;
case 15 : _au1_t = (struct type *)float_type ;

# 1068 ""
break ;
case 11 : _au1_t = (struct type *)double_type ;

# 1069 ""
break ;
case 181 : _au1_t = (struct type *)ldouble_type ;

# 1070 ""
break ;
case 38 : _au1_t = (struct type *)void_type ;

# 1071 ""
break ;
default : { 
# 1076 ""
struct ea _au0__V16 ;

# 1072 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"illegalK:%k", (struct ea *)( ( (((struct ea *)(& _au0__V16 ))-> _ea__O1.__C1_i = ((long )_au0_b )), ((((struct ea *)(&
# 1072 ""
_au0__V16 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 21 : _au1_t = (struct type *)int_type ;
} }
return _au1_t ;
}
;

# 1077 ""
Pbase defa_type ;
Pbase moe_type ;
Pexpr dummy ;
Pexpr zero ;
Pclass ccl ;
Plist modified_tn = 0 ;
Plist local_tn = 0 ;
Plist local_blk = 0 ;
Plist local_class = 0 ;
static struct name sta_name_dummy ;
Pname sta_name = (& sta_name_dummy );
TOK back ;
char memptrdcl (_au0_bn , _au0_tn , _au0_ft , _au0_n )Pname _au0_bn ;

# 1089 ""
Pname _au0_tn ;

# 1089 ""
Ptype _au0_ft ;

# 1089 ""
Pname _au0_n ;
{ 
# 1091 ""
Pptr _au1_p ;

# 1093 ""
Pbase _au1_b ;

# 1095 ""
Pfct _au1_f ;
Ptype _au1_t ;

# 1097 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1091 ""
_au1_p = (struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr))) ), (
# 1091 ""
(_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)0 )), ((_au0__Xthis__ctor_ptr ))) ) ) )
# 1091 ""
;
_au1_p -> _ptr_memof = (((struct classdef *)(((struct basetype *)_au0_bn -> _expr__O4.__C4_tp ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
_au1_b = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )97 , _au0_tn ) ;
_au1_p -> _node_permanent = 1 ;
_au1_f = (((struct fct *)_au0_ft ));

# 1095 ""
_au1_t = _au0_n -> _expr__O4.__C4_tp ;

# 1097 ""
if (_au1_t ){ 
# 1098 ""
_au1_p -> _pvtyp_typ = _au1_t ;
ltlt :
# 1100 ""
switch (_au1_t -> _node_base ){ 
# 1101 ""
case 125 : 
# 1102 ""
case 158 : 
# 1103 ""
case 110 : 
# 1104 ""
if ((((struct ptr *)_au1_t ))-> _pvtyp_typ == 0 ){
# 1104 ""

# 1105 ""
(((struct ptr *)_au1_t ))-> _pvtyp_typ = (struct type *)_au1_b ;
break ;
}
_au1_t = (((struct ptr *)_au1_t ))-> _pvtyp_typ ;
goto ltlt ;
default : 
# 1111 ""
errorFI_PC__ ( (int )'s' , (char *)"P toMFT too complicated") ;
}
}
else 
# 1115 ""
_au1_p -> _pvtyp_typ = (struct type *)_au1_b ;
_au1_f -> _fct_returns = (struct type *)_au1_p ;
_au0_n -> _expr__O4.__C4_tp = (struct type *)_au1_f ;
}
;

# 1119 ""
extern char _STI_ ()
# 1086 ""
{ _name__ctor ( & sta_name_dummy , (char *)0 ) ;
}
;

# 1119 ""
extern char _STD_ ()
# 1086 ""
{ _name__dtor ( & sta_name_dummy , (int )0 ) ;
}
;

/* the end */
