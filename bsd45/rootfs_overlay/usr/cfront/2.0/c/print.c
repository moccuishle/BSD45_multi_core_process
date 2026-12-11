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
extern struct _iobuf *out_file ;
extern bit Cast ;
extern int last_ll ;
static int addrof_cm ;
char puttok ();
extern char Eprint (_au0_e )Pexpr _au0_e ;
{ 
# 810 ""
switch (_au0_e -> _node_base ){ 
# 811 ""
case 44 : 
# 812 ""
if (((((struct ref *)_au0_e ))-> _expr__O7.__C7_mem && (((struct ref *)_au0_e ))-> _expr__O7.__C7_mem -> _expr__O4.__C4_tp )&&
# 812 ""
((((struct ref *)_au0_e ))-> _expr__O7.__C7_mem -> _expr__O4.__C4_tp -> _node_base == 108 )){ 
# 813 ""
_expr_print ( (((struct ref *)_au0_e ))-> _expr__O7.__C7_mem ) ;
break ;
}
case 85 : 
# 817 ""
case 177 : 
# 818 ""
case 80 : 
# 819 ""
case 86 : 
# 820 ""
case 82 : 
# 821 ""
case 84 : 
# 822 ""
case 83 :
# 822 ""

# 823 ""
case 81 : 
# 824 ""
case 150 : 
# 825 ""
case 165 : 
# 826 ""
case 71 : 
# 827 ""
case 147 : 
# 828 ""
case 140 : 
# 829 ""
case 69 :
# 829 ""

# 830 ""
case 124 : 
# 831 ""
case 45 : 
# 832 ""
case 34 : 
# 833 ""
case 109 : 
# 834 ""
case 146 : 
# 835 ""
case 168 : 
# 836 ""
case 169 :
# 836 ""

# 837 ""
_expr_print ( _au0_e ) ;
case 144 : 
# 839 ""
break ;
default : 
# 841 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf (
# 841 ""
((unsigned int )'(' ), out_file ) ;
_expr_print ( _au0_e ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 843 ""
)')' ), out_file ) ;
}
}
;

# 846 ""
char _expr_print (_au0_this )
# 557 ""
struct expr *_au0_this ;

# 847 ""
{ 
# 1056 ""
extern int ntok ;

# 848 ""
if (_au0_this == 0 )errorFI_PC__ ( (int )'i' , (char *)"0->E::print()") ;
if ((_au0_this == _au0_this -> _expr__O5.__C5_e1 )|| (_au0_this == _au0_this -> _expr__O6.__C6_e2 )){ 
# 1418 ""
struct ea _au0__V12 ;

# 1418 ""
struct ea _au0__V13 ;

# 1418 ""
struct ea _au0__V14 ;

# 1418 ""
struct ea _au0__V15 ;

# 849 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"(%p%k)->E::print(%p %p)", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))-> _ea__O1.__C1_p = ((char *)_au0_this )),
# 849 ""
((((struct ea *)(& _au0__V12 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 849 ""
_node_base )), ((((struct ea *)(& _au0__V13 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_p = ((char
# 849 ""
*)_au0_this -> _expr__O5.__C5_e1 )), ((((struct ea *)(& _au0__V14 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_p =
# 849 ""
((char *)_au0_this -> _expr__O6.__C6_e2 )), ((((struct ea *)(& _au0__V15 ))))) ) ) ;
} switch (_au0_this -> _node_base ){ 
# 851 ""
case 177 : 
# 852 ""
switch (_au0_this -> _expr__O5.__C5_i1 ){ 
# 853 ""
case 0 : 
# 854 ""
( (((-- out_file ->
# 854 ""
__iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'O' ))))): _flsbuf ( ((unsigned int )'O' ), out_file )
# 854 ""
), fputs ( (char *)_au0_this -> _expr__O6.__C6_string2 , out_file ) ) ;
puttok ( (unsigned char )45 ) ;
_expr_print ( _au0_this -> _expr__O7.__C7_mem ) ;
break ;
case 1 : 
# 859 ""
( (((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'P' ))))):
# 859 ""
_flsbuf ( ((unsigned int )'P' ), out_file ) ), fputs ( (char *)_au0_this -> _expr__O6.__C6_string2 , out_file ) ) ;
puttok ( (unsigned char )44 ) ;
_expr_print ( _au0_this -> _expr__O7.__C7_mem ) ;
break ;
case 2 : 
# 864 ""
if (_type_is_ptr_or_ref ( _au0_this -> _expr__O7.__C7_mem -> _expr__O4.__C4_tp ) == 0 ){ 
# 865 ""
_expr_print ( _au0_this -> _expr__O7.__C7_mem ) ;
puttok ( (unsigned char )45 ) ;
( (((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'O' ))))): _flsbuf ( ((unsigned
# 867 ""
int )'O' ), out_file ) ), fputs ( (char *)_au0_this -> _expr__O6.__C6_string2 , out_file ) ) ;
}
else 
# 870 ""
{ 
# 871 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf (
# 871 ""
((unsigned int )'(' ), out_file ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'&' ))))): _flsbuf ( ((unsigned int
# 872 ""
)'&' ), out_file ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int
# 873 ""
)'(' ), out_file ) ;
if (_au0_this -> _expr__O7.__C7_mem )Eprint ( _au0_this -> _expr__O7.__C7_mem ) ;
puttok ( (unsigned char )44 ) ;
( (((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'O' ))))): _flsbuf ( ((unsigned
# 876 ""
int )'O' ), out_file ) ), fputs ( (char *)_au0_this -> _expr__O6.__C6_string2 , out_file ) ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 877 ""
)')' ), out_file ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 878 ""
)')' ), out_file ) ;
}
break ;
case 3 : 
# 882 ""
if (_type_is_ptr_or_ref ( _au0_this -> _expr__O7.__C7_mem -> _expr__O4.__C4_tp ) == 0 ){ 
# 883 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int
# 883 ""
)((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int )'(' ), out_file ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'*' ))))): _flsbuf ( ((unsigned int
# 884 ""
)'*' ), out_file ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int
# 885 ""
)'(' ), out_file ) ;
if (_au0_this -> _expr__O7.__C7_mem )Eprint ( _au0_this -> _expr__O7.__C7_mem ) ;
puttok ( (unsigned char )45 ) ;
( (((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'P' ))))): _flsbuf ( ((unsigned
# 888 ""
int )'P' ), out_file ) ), fputs ( (char *)_au0_this -> _expr__O6.__C6_string2 , out_file ) ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 889 ""
)')' ), out_file ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 890 ""
)')' ), out_file ) ;
}
else { 
# 893 ""
if (_au0_this -> _expr__O7.__C7_mem )Eprint ( _au0_this -> _expr__O7.__C7_mem ) ;
puttok ( (unsigned char )44 ) ;
( (((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'P' ))))): _flsbuf ( ((unsigned
# 895 ""
int )'P' ), out_file ) ), fputs ( (char *)_au0_this -> _expr__O6.__C6_string2 , out_file ) ) ;
}
break ;
case 9 : 
# 899 ""
if (_au0_this -> _expr__O7.__C7_mem )Eprint ( _au0_this -> _expr__O7.__C7_mem ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'.' ))))): _flsbuf ( ((unsigned int
# 900 ""
)'.' ), out_file ) ;
fputs ( (char *)_au0_this -> _expr__O6.__C6_string2 , out_file ) ;
}
break ;
case 85 : 
# 905 ""
{ Pname _au3_n ;

# 905 ""
_au3_n = (((struct name *)_au0_this ));
if (_au3_n -> _name_n_evaluated && (_au3_n -> _name_n_scope != 136 ))
# 907 ""
{ 
# 908 ""
Ptype _au4_t ;

# 908 ""
_au4_t = _au0_this -> _expr__O4.__C4_tp ;
while (_au4_t -> _node_base == 97 )_au4_t = (((struct basetype *)_au4_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if (_au4_t -> _node_base == 121 )_au4_t = (struct type *)(((struct enumdef *)(((struct basetype *)_au4_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ))-> _enumdef_e_type ;
if ((_au4_t -> _node_base != 21 )|| _type_is_unsigned ( _au4_t ) ){ 
# 912 ""
fputs ( (char *)"((", out_file ) ;
{ bit _au5_oc ;

# 913 ""
_au5_oc = Cast ;
Cast = 1 ;
_type_print ( _au4_t ) ;
Cast = _au5_oc ;
fprintf ( out_file , (char *)")%d)", _au3_n -> _name_n_val ) ;
}
}
else fprintf ( out_file , (char *)"%d", _au3_n -> _name_n_val ) ;
}
else 
# 923 ""
_name_print ( _au3_n ) ;
break ;
}
case 169 : 
# 927 ""
if (curr_icall ){ 
# 928 ""
Pname _au3_n ;
int _au3_argno ;
Pin _au3_il ;

# 928 ""
_au3_n = (((struct name *)_au0_this ));
_au3_argno = (((int )_au3_n -> _name_n_val ));
for(_au3_il = curr_icall ;_au3_il ;_au3_il = _au3_il -> _iline_i_next ) 
# 931 ""
if (_au3_n -> _expr__O7.__C7_n_table == _au3_il -> _iline_i_table )goto aok ;
goto bok ;
aok :
# 934 ""
if (_au3_n = (_au3_il -> _iline_i_args [_au3_argno ]). _ia_local ){ 
# 935 ""
_name_print ( _au3_n ) ;
}
else { 
# 938 ""
Pexpr _au4_ee ;
Ptype _au4_t ;

# 938 ""
_au4_ee = (_au3_il -> _iline_i_args [_au3_argno ]). _ia_arg ;
_au4_t = (_au3_il -> _iline_i_args [_au3_argno ]). _ia_tp ;
if ((_au4_ee == 0 )|| (_au4_ee == _au0_this )){ 
# 1418 ""
struct ea _au0__V16 ;

# 1418 ""
struct ea _au0__V17 ;

# 940 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"%p->E::print(A %p)", (struct ea *)( ( (((struct ea *)(& _au0__V16 ))-> _ea__O1.__C1_p = ((char *)_au0_this )),
# 940 ""
((((struct ea *)(& _au0__V16 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_p = ((char *)_au4_ee )),
# 940 ""
((((struct ea *)(& _au0__V17 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if ((_au4_ee -> _expr__O4.__C4_tp == 0 )|| (((_au4_t != _au4_ee -> _expr__O4.__C4_tp )&& _type_check ( _au4_t , _au4_ee -> _expr__O4.__C4_tp , (unsigned char
# 941 ""
)0 ) )&& (_type_is_cl_obj ( _au4_t ) == 0 )))
# 946 ""
{ 
# 947 ""
fputs ( (char *)"((", out_file ) ;
{ bit _au5_oc ;

# 948 ""
_au5_oc = Cast ;
Cast = 1 ;
_type_print ( _au4_t ) ;
Cast = _au5_oc ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 952 ""
)')' ), out_file ) ;
if (_au4_ee )Eprint ( _au4_ee ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 954 ""
)')' ), out_file ) ;
}
}
else if (_au4_ee )Eprint ( _au4_ee ) ;
}
}
else { 
# 961 ""
bok :
# 962 ""
_name_print ( ((struct name *)_au0_this )) ;
}
break ;
case 168 : 
# 966 ""
{ _au0_this -> _expr__O7.__C7_il -> _iline_i_next = curr_icall ;
curr_icall = _au0_this -> _expr__O7.__C7_il ;
if (_au0_this -> _expr__O7.__C7_il == 0 )errorFI_PC__ ( (int )'i' , (char *)"E::print: iline missing") ;
{ Pexpr _au3_a0 ;
int _au3_val ;

# 969 ""
_au3_a0 = (_au0_this -> _expr__O7.__C7_il -> _iline_i_args [0 ]). _ia_arg ;
_au3_val = 68 ;
if (_au0_this -> _expr__O7.__C7_il -> _iline_fct_name -> _name_n_oper != 161 )goto dumb ;
switch (_au3_a0 -> _node_base ){ 
# 973 ""
case 86 : 
# 974 ""
_au3_val = 0 ;
break ;
case 112 : 
# 977 ""
case 145 : 
# 978 ""
_au3_val = 1 ;
break ;
case 113 : 
# 981 ""
if ((_au3_a0 -> _expr__O5.__C5_e1 -> _node_base == 169 )|| (_au3_a0 -> _expr__O5.__C5_e1 -> _node_base == 85 )){ 
# 982 ""
Pname _au5_a ;

# 982 ""
_au5_a = (((struct name *)_au3_a0 -> _expr__O5.__C5_e1 ));
if (_au5_a -> _name_n_assigned_to == 11111 )_au3_val = 11111 ;
}
}
if (_au3_val == 68 )goto dumb ;
dumb :
# 988 ""
if (_au0_this -> _expr__O5.__C5_e1 )Eprint ( _au0_this -> _expr__O5.__C5_e1 ) ;
if (_au0_this -> _expr__O6.__C6_e2 )_stmt_print ( ((struct stmt *)_au0_this -> _expr__O6.__C6_e2 )) ;
curr_icall = _au0_this -> _expr__O7.__C7_il -> _iline_i_next ;
break ;
}
}

# 993 ""
case 44 : 
# 994 ""
case 45 : 
# 995 ""
if (_au0_this -> _expr__O5.__C5_e1 )Eprint ( _au0_this -> _expr__O5.__C5_e1 ) ;
puttok ( _au0_this -> _node_base ) ;
if (_au0_this -> _expr__O7.__C7_mem == 0 ){ 
# 998 ""
fprintf ( out_file , (char *)"MEM0") ;
break ;
}
if (_au0_this -> _expr__O7.__C7_mem -> _node_base == 85 )
# 1002 ""
_name_print ( ((struct name *)_au0_this -> _expr__O7.__C7_mem )) ;
else 
# 1004 ""
_expr_print ( _au0_this -> _expr__O7.__C7_mem ) ;
break ;
case 173 : 
# 1007 ""
error ( (char *)"P toMF not called") ;
break ;
case 157 : 
# 1010 ""
_type_print ( _au0_this -> _expr__O7.__C7_tp2 ) ;
puttok ( (unsigned char )40 ) ;
if (_au0_this -> _expr__O5.__C5_e1 )_expr_print ( _au0_this -> _expr__O5.__C5_e1 ) ;
puttok ( (unsigned char )41 ) ;
break ;
case 30 : 
# 1016 ""
puttok ( (unsigned char )30 ) ;
if (_au0_this -> _expr__O5.__C5_e1 && (_au0_this -> _expr__O5.__C5_e1 != dummy )){ 
# 1018 ""
if (_au0_this -> _expr__O5.__C5_e1 )Eprint ( _au0_this -> _expr__O5.__C5_e1 ) ;
}
else if (_au0_this -> _expr__O7.__C7_tp2 ){ 
# 1021 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int
# 1021 ""
)'(' ))))): _flsbuf ( ((unsigned int )'(' ), out_file ) ;
if (_au0_this -> _expr__O7.__C7_tp2 -> _node_base == 6 ){ 
# 1023 ""
Pclass _au4_cl ;

# 1023 ""
_au4_cl = (((struct classdef *)_au0_this -> _expr__O7.__C7_tp2 ));
fputs ( (char *)((_au4_cl -> _classdef_csu == 36 )? "union ": "struct "), out_file ) ;
{ char *_au4_str ;
extern char *make_local_name ();

# 1025 ""
_au4_str = 0 ;

# 1027 ""
if (_au4_cl -> _classdef_lex_level )_au4_str = make_local_name ( _au4_cl , (int )0 ) ;
fputs ( (char *)(_au4_str ? _au4_str : _au4_cl -> _classdef_string ), out_file ) ;
_delete ( (char *)_au4_str ) ;
}
}
else _type_print ( _au0_this -> _expr__O7.__C7_tp2 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 1033 ""
)')' ), out_file ) ;
}
break ;
case 113 : 
# 1037 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf (
# 1037 ""
((unsigned int )'(' ), out_file ) ;
if ((_au0_this -> _expr__O7.__C7_tp2 -> _node_base != 38 )&& (_type_memptr ( _au0_this -> _expr__O7.__C7_tp2 ) == 0 )){ 
# 1039 ""
((-- out_file -> __iobuf__cnt )>= 0 )?
# 1039 ""
(((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int )'(' ), out_file ) ;
{ bit _au3_oc ;

# 1040 ""
_au3_oc = Cast ;
Cast = 1 ;
_type_print ( _au0_this -> _expr__O7.__C7_tp2 ) ;
Cast = _au3_oc ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 1044 ""
)')' ), out_file ) ;
}
}

# 1046 ""
if (_au0_this -> _expr__O5.__C5_e1 )Eprint ( _au0_this -> _expr__O5.__C5_e1 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 1047 ""
)')' ), out_file ) ;
break ;
case 82 : 
# 1050 ""
case 83 : 
# 1051 ""
case 84 : 
# 1052 ""
case 80 : 
# 1053 ""
if (_au0_this -> _expr__O5.__C5_string )( fputs ( (char *)_au0_this ->
# 1053 ""
_expr__O5.__C5_string , out_file ) , (((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )' ' ))))):
# 1053 ""
_flsbuf ( ((unsigned int )' ' ), out_file ) )) ;
break ;
case 81 : 
# 1056 ""
;
ntok += 4 ;
fprintf ( out_file , (char *)"\"%s\"", _au0_this -> _expr__O5.__C5_string ) ;
break ;
case 34 : 
# 1061 ""
case 86 : 
# 1062 ""
fputs ( (char *)"0 ", out_file ) ;
break ;
case 150 : 
# 1065 ""
fprintf ( out_file , (char *)"%d", _au0_this -> _expr__O5.__C5_i1 ) ;
break ;
case 165 : 
# 1068 ""
{ 
# 1069 ""
int _au3_oo ;

# 1069 ""
_au3_oo = vtbl_opt ;
vtbl_opt = -1;
{ char *_au3_s ;

# 1071 ""
_au3_s = vtbl_name ( _au0_this -> _expr__O5.__C5_string , _au0_this -> _expr__O6.__C6_string2 ) ;
vtbl_opt = _au3_oo ;
(_au3_s [2 ])= 'p' ;
fprintf ( out_file , (char *)" %s", _au3_s ) ;
_delete ( (char *)_au3_s ) ;
}
}

# 1077 ""
case 144 : 
# 1078 ""
break ;
case 146 : 
# 1080 ""
case 109 : 
# 1081 ""
{ Pname _au3_fn ;
Pname _au3_at ;
int _au3_m_ptr ;

# 1081 ""
_au3_fn = _au0_this -> _expr__O7.__C7_fct_name ;

# 1083 ""
_au3_m_ptr = 0 ;
if (_au3_fn ){ 
# 1085 ""
Pfct _au4_f ;

# 1085 ""
_au4_f = (((struct fct *)_au3_fn -> _expr__O4.__C4_tp ));
if (_au4_f -> _node_base == 76 ){ 
# 1087 ""
_au0_this -> _expr__O7.__C7_fct_name = (_au3_fn = (((struct gen *)_au4_f ))-> _gen_fct_list -> _name_list_f );
_au4_f = (((struct fct *)_au3_fn -> _expr__O4.__C4_tp ));
}
_name_print ( _au3_fn ) ;
_au3_at = _au4_f -> _fct_f_args ;
}
else { 
# 1094 ""
Pfct _au4_f ;

# 1094 ""
_au4_f = (((struct fct *)_au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ));
if (_au4_f ){ 
# 1096 ""
Pexpr _au5_exex ;

# 1096 ""
_au5_exex = _au0_this -> _expr__O5.__C5_e1 ;
if (_au5_exex -> _node_base == 111 ){ 
# 1098 ""
_au5_exex = _au5_exex -> _expr__O5.__C5_e1 ;
while (_au5_exex -> _node_base == 113 )
# 1100 ""
_au5_exex = _au5_exex -> _expr__O5.__C5_e1 ;
if (_au5_exex -> _node_base == 177 )
# 1102 ""
_au3_m_ptr = 1 ;
}
if (_au4_f -> _node_base == 76 ){ 
# 1105 ""
_au0_this -> _expr__O7.__C7_fct_name = (_au3_fn = (((struct gen *)_au4_f ))-> _gen_fct_list -> _name_list_f );
_au4_f = (((struct fct *)_au3_fn -> _expr__O4.__C4_tp ));
}
while (_au4_f -> _node_base == 97 )_au4_f = (((struct fct *)(((struct basetype *)_au4_f ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
if (_au4_f -> _node_base == 125 ){ 
# 1110 ""
fputs ( (char *)"(*", out_file ) ;
_expr_print ( _au0_this -> _expr__O5.__C5_e1 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 1112 ""
)')' ), out_file ) ;
_au4_f = (((struct fct *)(((struct ptr *)_au4_f ))-> _pvtyp_typ ));
while (_au4_f -> _node_base == 97 )_au4_f = (((struct fct *)(((struct basetype *)_au4_f ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
}
else 
# 1117 ""
if (_au0_this -> _expr__O5.__C5_e1 )Eprint ( _au0_this -> _expr__O5.__C5_e1 ) ;
_au3_at = _au4_f -> _fct_f_args ;
}
else { 
# 1121 ""
_au3_at = ((_au0_this -> _expr__O5.__C5_e1 -> _node_base == 68 )? (((struct name *)_au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 -> _expr__O7.__C7_tp2 )): (((struct name *)_au0_this ->
# 1121 ""
_expr__O5.__C5_e1 -> _expr__O7.__C7_tp2 )));
if (_au0_this -> _expr__O5.__C5_e1 )Eprint ( _au0_this -> _expr__O5.__C5_e1 ) ;
}
}
puttok ( (unsigned char )40 ) ;
if (_au0_this -> _expr__O6.__C6_e2 ){ 
# 1127 ""
if (_au3_at ){ 
# 1128 ""
Pexpr _au5_e ;

# 1128 ""
_au5_e = _au0_this -> _expr__O6.__C6_e2 ;
while (_au3_at ){ 
# 1130 ""
Pexpr _au6_ex ;
Ptype _au6_t ;

# 1141 ""
extern Pclass Mptr ;

# 1131 ""
_au6_t = _au3_at -> _expr__O4.__C4_tp ;
if (_au6_t == 0 ){ 
# 1418 ""
struct ea _au0__V18 ;

# 1132 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"T ofA missing for%n", (struct ea *)( ( (((struct ea *)(& _au0__V18 ))-> _ea__O1.__C1_p = ((char *)_au3_fn )),
# 1132 ""
((((struct ea *)(& _au0__V18 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au5_e == 0 ){ 
# 1418 ""
struct ea _au0__V19 ;

# 1418 ""
struct ea _au0__V20 ;

# 1133 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"%tA missing for%n", (struct ea *)( ( (((struct ea *)(& _au0__V19 ))-> _ea__O1.__C1_p = ((char *)_au6_t )),
# 1133 ""
((((struct ea *)(& _au0__V19 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V20 ))-> _ea__O1.__C1_p = ((char *)_au3_fn )),
# 1133 ""
((((struct ea *)(& _au0__V20 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au5_e -> _node_base == 140 ){ 
# 1135 ""
_au6_ex = _au5_e -> _expr__O5.__C5_e1 ;
_au5_e = _au5_e -> _expr__O6.__C6_e2 ;
}
else 
# 1139 ""
_au6_ex = _au5_e ;
if (_au6_ex == 0 ){ 
# 1418 ""
struct ea _au0__V21 ;

# 1140 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"A ofT%t missing", (struct ea *)( ( (((struct ea *)(& _au0__V21 ))-> _ea__O1.__C1_p = ((char *)_au6_t )),
# 1140 ""
((((struct ea *)(& _au0__V21 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} ;
if (((((((_au6_t != _au6_ex -> _expr__O4.__C4_tp )&& _au6_ex -> _expr__O4.__C4_tp )&& _type_check ( _au6_t , _au6_ex -> _expr__O4.__C4_tp , (unsigned char )0 ) )&&
# 1142 ""
(_type_is_cl_obj ( _au6_t ) == 0 ))&& (eobj == 0 ))&& (_au3_m_ptr == 0 ))&& ((_type_is_ptr ( _au6_t ) == 0 )|| (Mptr == 0 )))
# 1148 ""
{
# 1148 ""

# 1149 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int
# 1149 ""
)'(' ), out_file ) ;
{ bit _au7_oc ;

# 1150 ""
_au7_oc = Cast ;
Cast = 1 ;
_type_print ( _au6_t ) ;
Cast = _au7_oc ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 1154 ""
)')' ), out_file ) ;
if (_au6_ex )Eprint ( _au6_ex ) ;
}
}
else _expr_print ( _au6_ex ) ;
if (_au3_m_ptr ){ 
# 1160 ""
_au3_m_ptr = 0 ;
if (_au3_at )puttok ( (unsigned char )71 ) ;
continue ;
}
_au3_at = _au3_at -> _name_n_list ;
if (_au3_at )puttok ( (unsigned char )71 ) ;
}
if (_au5_e ){ 
# 1168 ""
puttok ( (unsigned char )71 ) ;
_expr_print ( _au5_e ) ;
}
}
else 
# 1173 ""
_expr_print ( _au0_this -> _expr__O6.__C6_e2 ) ;
}
puttok ( (unsigned char )41 ) ;
break ;
}
case 70 : 
# 1179 ""
if ((_au0_this -> _expr__O5.__C5_e1 -> _node_base == 169 )&& ((((struct name *)_au0_this -> _expr__O5.__C5_e1 ))-> _name_n_assigned_to == 11111 )){ 
# 1180 ""
Pname _au3_n ;
int _au3_argno ;

# 1180 ""
_au3_n = (((struct name *)_au0_this -> _expr__O5.__C5_e1 ));
_au3_argno = (((int )_au3_n -> _name_n_val ));
{ Pin _au3_il ;

# 1182 ""
_au3_il = curr_icall ;

# 1182 ""
for(;_au3_il ;_au3_il = _au3_il -> _iline_i_next ) 
# 1183 ""
if (_au3_il -> _iline_i_table == _au3_n -> _expr__O7.__C7_n_table )goto akk ;
goto bkk ;
akk :
# 1186 ""
if ((_au3_il -> _iline_i_args [_au3_argno ]). _ia_local == 0 ){ 
# 1187 ""
_expr_print ( _au0_this -> _expr__O6.__C6_e2 ) ;
break ;
}
}
}

# 1191 ""
case 62 : 
# 1192 ""
case 63 : 
# 1193 ""
case 60 : 
# 1194 ""
case 61 : 
# 1195 ""
case 59 : 
# 1196 ""
case 58 : 
# 1197 ""
bkk :
# 1198 ""
{ Ptype _au3_t1 ;
# 1198 ""

# 1199 ""
Ptype _au3_t2 ;

# 1198 ""
_au3_t1 = _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
_au3_t2 = _au0_this -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp ;
if (_au0_this -> _node_base != 70 ){ 
# 1201 ""
if (_au0_this -> _expr__O5.__C5_e1 )Eprint ( _au0_this -> _expr__O5.__C5_e1 ) ;
}
else 
# 1204 ""
if (_au0_this -> _expr__O5.__C5_e1 )Eprint ( _au0_this -> _expr__O5.__C5_e1 ) ;
puttok ( _au0_this -> _node_base ) ;
if ((_au3_t1 && (_au3_t1 != _au3_t2 ))&& (_au0_this -> _expr__O6.__C6_e2 -> _node_base != 86 )){ 
# 1207 ""
cmp :
# 1208 ""
switch (_au3_t1 -> _node_base ){ 
# 1209 ""
case 97 : 
# 1210 ""
_au3_t1 =
# 1210 ""
(((struct basetype *)_au3_t1 ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto cmp ;
default : 
# 1213 ""
break ;
case 125 : 
# 1215 ""
case 158 : 
# 1216 ""
case 110 : 
# 1217 ""
if (_au3_t2 )
# 1218 ""
while (_au3_t2 -> _node_base == 97 )
# 1219 ""
_au3_t2 = (((struct basetype *)_au3_t2 ))-> _basetype_b_name ->
# 1219 ""
_expr__O4.__C4_tp ;
if ((_au0_this -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp == 0 )|| (((((struct ptr *)_au3_t1 ))-> _pvtyp_typ != (((struct ptr *)_au3_t2 ))-> _pvtyp_typ )&& _type_check ( _au3_t1 , _au3_t2 ,
# 1220 ""
(unsigned char )0 ) ))
# 1221 ""
{ 
# 1222 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int
# 1222 ""
)'(' ))))): _flsbuf ( ((unsigned int )'(' ), out_file ) ;
{ bit _au6_oc ;

# 1223 ""
_au6_oc = Cast ;
Cast = 1 ;
_type_print ( _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ) ;
Cast = _au6_oc ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 1227 ""
)')' ), out_file ) ;
}
}
}
}

# 1231 ""
if (_au0_this -> _expr__O6.__C6_e2 )Eprint ( _au0_this -> _expr__O6.__C6_e2 ) ;
break ;
}
case 111 : 
# 1235 ""
if (_au0_this -> _expr__O6.__C6_e2 ){ 
# 1236 ""
if (_au0_this -> _expr__O5.__C5_e1 )Eprint ( _au0_this -> _expr__O5.__C5_e1 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'[' ))))): _flsbuf ( ((unsigned int
# 1237 ""
)'[' ), out_file ) ;
if (_au0_this -> _expr__O6.__C6_e2 )Eprint ( _au0_this -> _expr__O6.__C6_e2 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )']' ))))): _flsbuf ( ((unsigned int
# 1239 ""
)']' ), out_file ) ;
}
else { 
# 1242 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf (
# 1242 ""
((unsigned int )'(' ), out_file ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'*' ))))): _flsbuf ( ((unsigned int
# 1243 ""
)'*' ), out_file ) ;
if (_au0_this -> _expr__O5.__C5_e1 )Eprint ( _au0_this -> _expr__O5.__C5_e1 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 1245 ""
)')' ), out_file ) ;
}
break ;
case 124 : 
# 1249 ""
puttok ( (unsigned char )73 ) ;
if (_au0_this -> _expr__O5.__C5_e1 )_expr_print ( _au0_this -> _expr__O5.__C5_e1 ) ;
if (_au0_this -> _expr__O6.__C6_e2 ){ 
# 1252 ""
puttok ( (unsigned char )71 ) ;
_expr_print ( _au0_this -> _expr__O6.__C6_e2 ) ;
}
puttok ( (unsigned char )74 ) ;
break ;
case 140 : 
# 1258 ""
{ Pexpr _au3_e ;

# 1258 ""
_au3_e = _au0_this ;
for(;;) { 
# 1260 ""
if (_au3_e -> _node_base == 140 ){ 
# 1261 ""
_expr_print ( _au3_e -> _expr__O5.__C5_e1 ) ;
if (_au3_e = _au3_e -> _expr__O6.__C6_e2 ){ 
# 1263 ""
extern int ntok ;
puttok ( (unsigned char )71 ) ;
}
else 
# 1267 ""
return ;
}
else { 
# 1270 ""
_expr_print ( _au3_e ) ;
return ;
}
}
}
case 68 : 
# 1276 ""
{ 
# 1277 ""
extern bit binary_val ;
Neval = 0 ;
binary_val = 1 ;
{ long _au3_i ;

# 1280 ""
_au3_i = _expr_eval ( _au0_this -> _expr__O7.__C7_cond ) ;
binary_val = 0 ;
if (Neval == 0 )
# 1283 ""
_expr_print ( _au3_i ? _au0_this -> _expr__O5.__C5_e1 : _au0_this -> _expr__O6.__C6_e2 ) ;
else { 
# 1285 ""
if (_au0_this -> _expr__O7.__C7_cond )Eprint ( _au0_this -> _expr__O7.__C7_cond ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'?' ))))): _flsbuf ( ((unsigned int
# 1286 ""
)'?' ), out_file ) ;
if (_au0_this -> _expr__O5.__C5_e1 )Eprint ( _au0_this -> _expr__O5.__C5_e1 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )':' ))))): _flsbuf ( ((unsigned int
# 1288 ""
)':' ), out_file ) ;
if (_au0_this -> _expr__O6.__C6_e2 )Eprint ( _au0_this -> _expr__O6.__C6_e2 ) ;
}
break ;
}
}

# 1293 ""
case 71 : 
# 1294 ""
case 147 : 
# 1295 ""
puttok ( (unsigned char )40 ) ;
switch (_au0_this -> _expr__O5.__C5_e1 -> _node_base ){ 
# 1297 ""
case 86 : 
# 1298 ""
case 150 : 
# 1299 ""
case 82 : 
# 1300 ""
case 85 : 
# 1301 ""
case 177 :
# 1301 ""

# 1302 ""
case 45 : 
# 1303 ""
case 44 : 
# 1304 ""
case 83 : 
# 1305 ""
case 151 : 
# 1306 ""
case 81 : 
# 1307 ""
goto le2 ;
default : 
# 1309 ""
{ int _au4_oo ;

# 1309 ""
_au4_oo = addrof_cm ;
addrof_cm = 0 ;
if (_au0_this -> _expr__O5.__C5_e1 )Eprint ( _au0_this -> _expr__O5.__C5_e1 ) ;
addrof_cm = _au4_oo ;
}
puttok ( (unsigned char )71 ) ;
le2 :
# 1316 ""
if (addrof_cm ){ 
# 1317 ""
switch (_au0_this -> _expr__O6.__C6_e2 -> _node_base ){ 
# 1318 ""
case 113 : 
# 1319 ""
if (_au0_this -> _expr__O6.__C6_e2 -> _expr__O6.__C6_e2 )
# 1320 ""
switch (_au0_this -> _expr__O6.__C6_e2 ->
# 1320 ""
_expr__O6.__C6_e2 -> _node_base ){ 
# 1321 ""
case 71 : 
# 1322 ""
case 147 : 
# 1323 ""
case 168 : goto ec ;
}
case 85 : 
# 1326 ""
case 177 : 
# 1327 ""
case 45 : 
# 1328 ""
case 111 : 
# 1329 ""
case 44 : 
# 1330 ""
case 169 : 
# 1331 ""
puttok ( (unsigned
# 1331 ""
char )112 ) ;
addrof_cm -- ;
if (_au0_this -> _expr__O6.__C6_e2 )Eprint ( _au0_this -> _expr__O6.__C6_e2 ) ;
addrof_cm ++ ;
break ;
case 168 : 
# 1337 ""
case 71 : 
# 1338 ""
case 147 : 
# 1339 ""
ec :
# 1340 ""
if (_au0_this -> _expr__O6.__C6_e2 )Eprint ( _au0_this -> _expr__O6.__C6_e2 ) ;
break ;
case 146 : 
# 1343 ""
if (_au0_this -> _expr__O6.__C6_e2 -> _expr__O7.__C7_fct_name && (_au0_this -> _expr__O6.__C6_e2 -> _expr__O7.__C7_fct_name -> _name_n_oper == 161 ))
# 1344 ""
{ 
# 1345 ""
addrof_cm -- ;
if (_au0_this -> _expr__O6.__C6_e2 )Eprint ( _au0_this -> _expr__O6.__C6_e2 ) ;
addrof_cm ++ ;
break ;
}
default : 
# 1351 ""
{ 
# 1418 ""
struct ea _au0__V22 ;

# 1351 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"& inlineF call (%k)", (struct ea *)( ( (((struct ea *)(& _au0__V22 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1351 ""
_expr__O6.__C6_e2 -> _node_base )), ((((struct ea *)(& _au0__V22 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
# 1351 ""
} }
}
else 
# 1355 ""
if (_au0_this -> _expr__O6.__C6_e2 )Eprint ( _au0_this -> _expr__O6.__C6_e2 ) ;
puttok ( (unsigned char )41 ) ;
}
break ;
case 107 : 
# 1360 ""
case 46 : 
# 1361 ""
case 47 : 
# 1362 ""
goto op2 ;
case 112 : 
# 1364 ""
case 145 : 
# 1365 ""
switch (_au0_this -> _expr__O6.__C6_e2 -> _node_base ){ 
# 1366 ""
case 111 : 
# 1367 ""
if (_au0_this -> _expr__O6.__C6_e2 -> _expr__O6.__C6_e2 ==
# 1367 ""
0 ){ 
# 1368 ""
_expr_print ( _au0_this -> _expr__O6.__C6_e2 -> _expr__O5.__C5_e1 ) ;
return ;
}
break ;
case 168 : 
# 1373 ""
addrof_cm ++ ;
if (_au0_this -> _expr__O6.__C6_e2 )Eprint ( _au0_this -> _expr__O6.__C6_e2 ) ;
addrof_cm -- ;
return ;
case 70 : 
# 1378 ""
if (_au0_this -> _expr__O6.__C6_e2 )Eprint ( _au0_this -> _expr__O6.__C6_e2 ) ;
return ;
}
if ((_au0_this -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp == 0 )|| (_au0_this -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp -> _node_base != 108 ))puttok ( (unsigned char )112 ) ;
# 1381 ""

# 1382 ""
if (_au0_this -> _expr__O6.__C6_e2 )Eprint ( _au0_this -> _expr__O6.__C6_e2 ) ;
break ;
case 54 : 
# 1385 ""
case 55 : 
# 1386 ""
case 50 : 
# 1387 ""
case 51 : 
# 1388 ""
case 53 : 
# 1389 ""
case 56 : 
# 1390 ""
case 57 :
# 1390 ""

# 1391 ""
case 52 : 
# 1392 ""
case 65 : 
# 1393 ""
case 64 : 
# 1394 ""
case 66 : 
# 1395 ""
case 67 : 
# 1396 ""
case 49 : 
# 1397 ""
case 48 :
# 1397 ""

# 1398 ""
if (_au0_this -> _expr__O5.__C5_e1 )Eprint ( _au0_this -> _expr__O5.__C5_e1 ) ;
op2 :
# 1400 ""
puttok ( _au0_this -> _node_base ) ;
if (_au0_this -> _expr__O6.__C6_e2 )Eprint ( _au0_this -> _expr__O6.__C6_e2 ) ;
break ;
case 132 : 
# 1404 ""
case 133 : 
# 1405 ""
case 131 : 
# 1406 ""
case 126 : 
# 1407 ""
case 127 : 
# 1408 ""
case 128 : 
# 1409 ""
case 130 :
# 1409 ""

# 1410 ""
case 129 : 
# 1411 ""
case 134 : 
# 1412 ""
case 135 : 
# 1413 ""
if (_au0_this -> _expr__O5.__C5_e1 )Eprint ( _au0_this -> _expr__O5.__C5_e1 ) ;
goto op2 ;
default : 
# 1416 ""
{ 
# 1418 ""
struct ea _au0__V23 ;

# 1418 ""
struct ea _au0__V24 ;

# 1416 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"%p->E::print%k", (struct ea *)( ( (((struct ea *)(& _au0__V23 ))-> _ea__O1.__C1_p = ((char *)_au0_this )),
# 1416 ""
((((struct ea *)(& _au0__V23 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V24 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1416 ""
_node_base )), ((((struct ea *)(& _au0__V24 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
;

# 1419 ""
Pexpr aval (_au0_a )Pname _au0_a ;
{ 
# 1421 ""
int _au1_argno ;
Pin _au1_il ;

# 1421 ""
_au1_argno = (((int )_au0_a -> _name_n_val ));

# 1423 ""
for(_au1_il = curr_icall ;_au1_il ;_au1_il = _au1_il -> _iline_i_next ) 
# 1424 ""
if (_au1_il -> _iline_i_table == _au0_a -> _expr__O7.__C7_n_table )goto aok ;
return (struct expr *)0 ;
aok :
# 1427 ""
{ Pexpr _au1_aa ;

# 1427 ""
_au1_aa = (_au1_il -> _iline_i_args [_au1_argno ]). _ia_arg ;
ll :
# 1429 ""
switch (_au1_aa -> _node_base ){ 
# 1430 ""
case 113 : _au1_aa = _au1_aa -> _expr__O5.__C5_e1 ;

# 1430 ""
goto ll ;
case 169 : return aval ( ((struct name *)_au1_aa )) ;
default : return _au1_aa ;
}
}
}
;

# 1435 ""
char _stmt_print (_au0_this )
# 675 ""
struct stmt *_au0_this ;

# 1436 ""
{ 
# 1437 ""
if (_au0_this -> _stmt_where . _loc_line && (_au0_this -> _stmt_where . _loc_line != last_line . _loc_line ))
# 1438 ""
if (last_ll = _au0_this -> _stmt_where . _loc_line )
# 1439 ""
_loc_putline (
# 1439 ""
& _au0_this -> _stmt_where ) ;
else 
# 1441 ""
_loc_putline ( & last_line ) ;
if (_au0_this -> _stmt_memtbl && (_au0_this -> _node_base != 116 )){ 
# 1443 ""
puttok ( (unsigned char )73 ) ;
{ Ptable _au2_tbl ;

# 1446 ""
int _au2_i ;
int _au2_bl ;
Pname _au2_n ;

# 1444 ""
_au2_tbl = _au0_this -> _stmt_memtbl ;
_au0_this -> _stmt_memtbl = 0 ;
;

# 1446 ""
_au2_bl = 1 ;

# 1448 ""
for(_au2_n = _table_get_mem ( _au2_tbl , _au2_i = 1 ) ;_au2_n ;_au2_n = _table_get_mem ( _au2_tbl , ++ _au2_i ) ) { 
# 1449 ""
if (_au2_n ->
# 1449 ""
_expr__O4.__C4_tp == (struct type *)any_type )continue ;
{ char *_au3_s ;

# 1455 ""
Pname _au3_cn ;

# 1450 ""
_au3_s = _au2_n -> _expr__O5.__C5_string ;
if ((((_au3_s [0 ])!= '_' )|| ((_au3_s [1 ])!= '_' ))|| ((_au3_s [2 ])!= 'X' )){ 
# 1452 ""
_name_dcl_print ( _au2_n , (unsigned char )0 ) ;
_au2_bl = 0 ;
}
;
if ((_au2_bl && (_au3_cn = _type_is_cl_obj ( _au2_n -> _expr__O4.__C4_tp ) ))&& ( (((struct classdef *)_au3_cn -> _expr__O4.__C4_tp ))-> _classdef_c_dtor ) )
# 1458 ""
_au2_bl = 0 ;
# 1458 ""
}
}
if (_au2_bl ){ 
# 1461 ""
Pstmt _au3_sl ;

# 1461 ""
_au3_sl = _au0_this -> _stmt_s_list ;
_au0_this -> _stmt_s_list = 0 ;
_stmt_print ( _au0_this ) ;
_au0_this -> _stmt_memtbl = _au2_tbl ;
puttok ( (unsigned char )74 ) ;
if (_au3_sl ){ 
# 1467 ""
_au0_this -> _stmt_s_list = _au3_sl ;
_stmt_print ( _au3_sl ) ;
}
}
else { 
# 1472 ""
_stmt_print ( _au0_this ) ;
_au0_this -> _stmt_memtbl = _au2_tbl ;
puttok ( (unsigned char )74 ) ;
}
return ;
}
}

# 1478 ""
switch (_au0_this -> _node_base ){ 
# 1479 ""
default : 
# 1480 ""
{ 
# 1682 ""
struct ea _au0__V25 ;

# 1480 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"S::print(base=%k)", (struct ea *)( ( (((struct ea *)(& _au0__V25 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1480 ""
_node_base )), ((((struct ea *)(& _au0__V25 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 1 : 
# 1482 ""
fprintf ( out_file , (char *)"asm(\"%s\");\n", ((char *)_au0_this -> _stmt__O10.__C10_e )) ;
break ;
case 118 : 
# 1485 ""
_name_dcl_print ( _au0_this -> _stmt__O9.__C9_d , (unsigned char )72 ) ;
break ;
case 3 : 
# 1488 ""
case 7 : 
# 1489 ""
puttok ( _au0_this -> _node_base ) ;
puttok ( (unsigned char )72 ) ;
break ;
case 8 : 
# 1493 ""
puttok ( _au0_this -> _node_base ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )':' ))))): _flsbuf ( ((unsigned int
# 1494 ""
)':' ), out_file ) ;
_stmt_print ( _au0_this -> _stmt_s ) ;
break ;
case 72 : 
# 1498 ""
if (_au0_this -> _stmt__O10.__C10_e ){ 
# 1499 ""
_expr_print ( _au0_this -> _stmt__O10.__C10_e ) ;
if ((_au0_this -> _stmt__O10.__C10_e -> _node_base == 168 )&& _au0_this -> _stmt__O10.__C10_e -> _expr__O6.__C6_e2 )break ;
}
puttok ( (unsigned char )72 ) ;
break ;
case 39 : 
# 1505 ""
puttok ( (unsigned char )39 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int
# 1506 ""
)'(' ), out_file ) ;

# 1506 ""
_expr_print ( _au0_this -> _stmt__O10.__C10_e ) ;

# 1506 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 1506 ""
)')' ), out_file ) ;
if (_au0_this -> _stmt_s -> _stmt_s_list ){ 
# 1508 ""
puttok ( (unsigned char )73 ) ;
_stmt_print ( _au0_this -> _stmt_s ) ;
puttok ( (unsigned char )74 ) ;
}
else 
# 1513 ""
_stmt_print ( _au0_this -> _stmt_s ) ;
break ;
case 10 : 
# 1516 ""
puttok ( (unsigned char )10 ) ;
_stmt_print ( _au0_this -> _stmt_s ) ;
puttok ( (unsigned char )39 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int
# 1519 ""
)'(' ), out_file ) ;

# 1519 ""
_expr_print ( _au0_this -> _stmt__O10.__C10_e ) ;

# 1519 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 1519 ""
)')' ), out_file ) ;
puttok ( (unsigned char )72 ) ;
break ;
case 33 : 
# 1523 ""
puttok ( (unsigned char )33 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int
# 1524 ""
)'(' ), out_file ) ;

# 1524 ""
_expr_print ( _au0_this -> _stmt__O10.__C10_e ) ;

# 1524 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 1524 ""
)')' ), out_file ) ;
_stmt_print ( _au0_this -> _stmt_s ) ;
break ;
case 28 : 
# 1528 ""
{ 
# 1529 ""
puttok ( (unsigned char )28 ) ;
if (_au0_this -> _stmt__O10.__C10_e ){ 
# 1531 ""
if (_au0_this -> _stmt__O9.__C9_ret_tp && (_au0_this -> _stmt__O9.__C9_ret_tp != _au0_this -> _stmt__O10.__C10_e -> _expr__O4.__C4_tp )){ 
# 1532 ""
Ptype _au5_tt ;

# 1532 ""
_au5_tt = _au0_this -> _stmt__O9.__C9_ret_tp ;
gook :
# 1534 ""
switch (_au5_tt -> _node_base ){ 
# 1535 ""
case 97 : 
# 1536 ""
_au5_tt = (((struct basetype *)_au5_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto gook ;
case 119 : 
# 1539 ""
break ;
case 158 : 
# 1541 ""
case 125 : 
# 1542 ""
if ((((struct ptr *)_au5_tt ))-> _pvtyp_typ == (((struct ptr *)_au0_this -> _stmt__O10.__C10_e -> _expr__O4.__C4_tp ))-> _pvtyp_typ )break ;
# 1542 ""

# 1543 ""
if ((((struct ptr *)_au5_tt ))-> _ptr_memof )break ;
default : 
# 1545 ""
if ((_au0_this -> _stmt__O10.__C10_e -> _expr__O4.__C4_tp == 0 )|| _type_check ( _au0_this -> _stmt__O9.__C9_ret_tp , _au0_this -> _stmt__O10.__C10_e -> _expr__O4.__C4_tp , (unsigned
# 1545 ""
char )0 ) ){ 
# 1546 ""
int _au7_oc ;

# 1546 ""
_au7_oc = Cast ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int
# 1547 ""
)'(' ), out_file ) ;
Cast = 1 ;
_type_print ( _au0_this -> _stmt__O9.__C9_ret_tp ) ;
Cast = _au7_oc ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 1551 ""
)')' ), out_file ) ;
}
}
}
if (_au0_this -> _stmt__O10.__C10_e )Eprint ( _au0_this -> _stmt__O10.__C10_e ) ;
}
puttok ( (unsigned char )72 ) ;
}
while (_au0_this -> _stmt_s_list && (_au0_this -> _stmt_s_list -> _node_base == 72 ))_au0_this -> _stmt_s_list = _au0_this -> _stmt_s_list -> _stmt_s_list ;
break ;
case 4 : 
# 1562 ""
puttok ( (unsigned char )4 ) ;
if (_au0_this -> _stmt__O10.__C10_e )Eprint ( _au0_this -> _stmt__O10.__C10_e ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )':' ))))): _flsbuf ( ((unsigned int
# 1564 ""
)':' ), out_file ) ;
_stmt_print ( _au0_this -> _stmt_s ) ;
break ;
case 19 : 
# 1568 ""
puttok ( (unsigned char )19 ) ;
_name_print ( _au0_this -> _stmt__O9.__C9_d ) ;
puttok ( (unsigned char )72 ) ;
break ;
case 115 : 
# 1573 ""
_name_print ( _au0_this -> _stmt__O9.__C9_d ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )':' ))))): _flsbuf ( ((unsigned int
# 1574 ""
)':' ), out_file ) ;
_stmt_print ( _au0_this -> _stmt_s ) ;
break ;
case 20 : 
# 1578 ""
{ int _au3_val ;

# 1578 ""
_au3_val = 68 ;
if (_au0_this -> _stmt__O10.__C10_e -> _node_base == 169 ){ 
# 1580 ""
Pname _au4_a ;
Pexpr _au4_arg ;

# 1580 ""
_au4_a = (((struct name *)_au0_this -> _stmt__O10.__C10_e ));
_au4_arg = aval ( _au4_a ) ;
if (_au4_arg )
# 1583 ""
switch (_au4_arg -> _node_base ){ 
# 1584 ""
case 86 : _au3_val = 0 ;

# 1584 ""
break ;
case 112 : 
# 1586 ""
case 145 : _au3_val = 1 ;

# 1586 ""
break ;
case 150 : _au3_val = (_au4_arg -> _expr__O5.__C5_i1 != 0 );
}
}
switch (_au3_val ){ 
# 1591 ""
case 1 : 
# 1592 ""
_stmt_print ( _au0_this -> _stmt_s ) ;
break ;
case 0 : 
# 1595 ""
if (_au0_this -> _stmt__O11.__C11_else_stmt )
# 1596 ""
_stmt_print ( _au0_this -> _stmt__O11.__C11_else_stmt ) ;
else 
# 1598 ""
puttok ( (unsigned char )72 ) ;
break ;
default : 
# 1601 ""
puttok ( (unsigned char )20 ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int
# 1602 ""
)'(' ), out_file ) ;

# 1602 ""
_expr_print ( _au0_this -> _stmt__O10.__C10_e ) ;

# 1602 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 1602 ""
)')' ), out_file ) ;
if (_au0_this -> _stmt_s -> _stmt_s_list ){ 
# 1604 ""
puttok ( (unsigned char )73 ) ;
_stmt_print ( _au0_this -> _stmt_s ) ;
puttok ( (unsigned char )74 ) ;
}
else 
# 1609 ""
_stmt_print ( _au0_this -> _stmt_s ) ;
if (_au0_this -> _stmt__O11.__C11_else_stmt ){ 
# 1611 ""
puttok ( (unsigned char )12 ) ;
if (_au0_this -> _stmt__O11.__C11_else_stmt -> _stmt_s_list ){ 
# 1613 ""
puttok ( (unsigned char )73 ) ;
_stmt_print ( _au0_this -> _stmt__O11.__C11_else_stmt ) ;
puttok ( (unsigned char )74 ) ;
}
else 
# 1618 ""
_stmt_print ( _au0_this -> _stmt__O11.__C11_else_stmt ) ;
}
}
break ;
}
case 16 : 
# 1624 ""
{ 
# 1625 ""
int _au3_fi ;

# 1625 ""
_au3_fi = 0 ;
if (_au0_this -> _stmt__O11.__C11_for_init ){ 
# 1627 ""
_au3_fi = 1 ;
if ((_au0_this -> _stmt__O11.__C11_for_init -> _stmt_memtbl == 0 )&& (_au0_this -> _stmt__O11.__C11_for_init -> _stmt_s_list == 0 ))
# 1629 ""
if (_au0_this -> _stmt__O11.__C11_for_init -> _node_base == 72 )
# 1630 ""
if ((_au0_this ->
# 1630 ""
_stmt__O11.__C11_for_init -> _stmt__O10.__C10_e -> _node_base != 168 )|| _au0_this -> _stmt__O11.__C11_for_init -> _stmt__O10.__C10_e -> _expr__O5.__C5_e1 )
# 1631 ""
_au3_fi = 0 ;
}
if (_au3_fi ){ 
# 1634 ""
puttok ( (unsigned char )73 ) ;
_stmt_print ( _au0_this -> _stmt__O11.__C11_for_init ) ;
}
fputs ( (char *)"for(", out_file ) ;
if ((_au3_fi == 0 )&& _au0_this -> _stmt__O11.__C11_for_init )_expr_print ( _au0_this -> _stmt__O11.__C11_for_init -> _stmt__O10.__C10_e ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )';' ))))): _flsbuf ( ((unsigned int
# 1639 ""
)';' ), out_file ) ;
if (_au0_this -> _stmt__O10.__C10_e )_expr_print ( _au0_this -> _stmt__O10.__C10_e ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )';' ))))): _flsbuf ( ((unsigned int
# 1641 ""
)';' ), out_file ) ;
if (_au0_this -> _stmt__O9.__C9_e2 )_expr_print ( _au0_this -> _stmt__O9.__C9_e2 ) ;
puttok ( (unsigned char )41 ) ;
_stmt_print ( _au0_this -> _stmt_s ) ;
if (_au3_fi )puttok ( (unsigned char )74 ) ;
break ;
}
case 166 : 
# 1649 ""
if (_au0_this -> _stmt_s && _au0_this -> _stmt__O10.__C10_s2 ){ 
# 1650 ""
puttok ( (unsigned char )73 ) ;
_stmt_print ( _au0_this -> _stmt_s ) ;
_stmt_print ( _au0_this -> _stmt__O10.__C10_s2 ) ;
puttok ( (unsigned char )74 ) ;
}
else { 
# 1656 ""
if (_au0_this -> _stmt_s )_stmt_print ( _au0_this -> _stmt_s ) ;
if (_au0_this -> _stmt__O10.__C10_s2 )_stmt_print ( _au0_this -> _stmt__O10.__C10_s2 ) ;
}
break ;
case 116 : 
# 1661 ""
puttok ( (unsigned char )73 ) ;
if (_au0_this -> _stmt__O9.__C9_d )_name_dcl_print ( _au0_this -> _stmt__O9.__C9_d , (unsigned char )72 ) ;
if (_au0_this -> _stmt_memtbl && _au0_this -> _stmt__O10.__C10_own_tbl ){ 
# 1664 ""
Pname _au3_n ;
int _au3_i ;
for(_au3_n = _table_get_mem ( _au0_this -> _stmt_memtbl , _au3_i = 1 ) ;_au3_n ;_au3_n = _table_get_mem ( _au0_this -> _stmt_memtbl , ++ _au3_i ) ) {
# 1666 ""

# 1667 ""
if ((_au3_n -> _expr__O4.__C4_tp && (_au3_n -> _name_n_union == 0 ))&& (_au3_n -> _expr__O4.__C4_tp != (struct type *)any_type ))
# 1668 ""
switch (_au3_n -> _name_n_scope ){ 
# 1669 ""
case 139 :
# 1669 ""

# 1670 ""
case 136 : 
# 1671 ""
break ;
default : 
# 1673 ""
_name_dcl_print ( _au3_n , (unsigned char )0 ) ;
}
}
}
if (_au0_this -> _stmt_s )_stmt_print ( _au0_this -> _stmt_s ) ;
fputs ( (char *)"}\n", out_file ) ;
if (last_ll && _au0_this -> _stmt_where . _loc_line )last_line . _loc_line ++ ;
} }
if (_au0_this -> _stmt_s_list )_stmt_print ( _au0_this -> _stmt_s_list ) ;
}
;

/* the end */
